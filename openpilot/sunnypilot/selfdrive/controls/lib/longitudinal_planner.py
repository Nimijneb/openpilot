"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""

from openpilot.cereal import messaging, custom
from openpilot.sunnypilot.selfdrive.controls.lib.target_guard import TargetGuard
from opendbc.car import structs
from openpilot.common.constants import CV
from openpilot.common.gps import get_gps_location_service
from openpilot.common.params import Params
from openpilot.selfdrive.car.cruise import V_CRUISE_MAX, V_CRUISE_UNSET
from openpilot.selfdrive.controls.lib.curve_speed import CurveSpeed
from opendbc.sunnypilot.car.rivian.values import RivianFlagsSP, max_cruise_speed
from openpilot.sunnypilot.selfdrive.controls.lib.e2e_alerts_helper import E2EAlertsHelper
from openpilot.sunnypilot.selfdrive.controls.lib.follow_buffer import FollowBuffer
from openpilot.sunnypilot.selfdrive.controls.lib.smart_cruise_control.smart_cruise_control import SmartCruiseControl
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.speed_limit_assist import SpeedLimitAssist
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.speed_limit_resolver import SpeedLimitResolver, RIVIAN_MIN_LIMIT, \
  RIVIAN_ADVISORY_RATIO, RIVIAN_LIMIT_RELEASE_DISTANCE
from openpilot.sunnypilot.selfdrive.controls.lib.stop_hold import StopHold
from openpilot.sunnypilot.selfdrive.selfdrived.events import EventsSP
from openpilot.sunnypilot.models.helpers import get_active_bundle

LongitudinalPlanSource = custom.LongitudinalPlanSP.LongitudinalPlanSource


class NoCurveSpeed:
  def reset(self):
    pass

  def update(self, model, roll) -> float:
    return 0.0


class LongitudinalPlannerSP:
  dt: float
  # Stock-harness Rivian: the driver's Maximum Cruise Speed (AdventurePilot e09b25040); the limit never takes the truck
  # above it. None = off (also for planners built without __init__ in tests). The stalk speed is clamped car side.
  max_cruise_speed: float | None = None

  def __init__(self, CP: structs.CarParams, CP_SP: structs.CarParamsSP, mpc):
    # update_targets reads both (the Rivian stock-harness check); the parent planner only keeps CP
    self.CP = CP
    self.CP_SP = CP_SP
    self.events_sp = EventsSP()
    self.scc = SmartCruiseControl()
    # a Rivian's "car" limit is a sign its camera read, which may be newer than the map
    rivian = CP.brand == 'rivian'
    self.resolver = SpeedLimitResolver(camera_over_map=rivian, min_limit=RIVIAN_MIN_LIMIT if rivian else 0.,
                                       advisory_ratio=RIVIAN_ADVISORY_RATIO if rivian else 0.,
                                       limit_release_distance=RIVIAN_LIMIT_RELEASE_DISTANCE if rivian else 0.,
                                       release_on_turn=rivian, school_zone_hours=rivian)
    self.sla = SpeedLimitAssist(CP, CP_SP)
    self.sla.guarded = self._rivian_stock_harness_long()
    if self.sla.guarded:
      self.sla.invalidate_buttons()
    self.guard = TargetGuard()
    self.fallback_speed = 0.
    self.generation = int(model_bundle.generation) if (model_bundle := get_active_bundle()) else None
    self.source = LongitudinalPlanSource.cruise
    self.e2e_alerts_helper = E2EAlertsHelper()
    self.openpilot_longitudinal = CP.openpilotLongitudinalControl

    self.output_v_target = 0.
    self.output_a_target = 0.
    self.stop_hold = StopHold()
    self.follow_buffer = FollowBuffer()  # Closer Following Gap (EVPilot), off by default

    self.live_speed_correction = False
    self.cruise_speed_offset_ms = 0.0
    self._spd_ewa = 0.0
    self._spd_samples = 0
    self._gps_service = 'gpsLocation'

    if CP.openpilotLongitudinalControl:
      _params = Params()
      raw_stop = _params.get("SPStopDistance", return_default=True)
      mpc.stop_distance = max(30, min(60, raw_stop)) / 10.0
      mpc.personality_linked = _params.get_bool("SPStopDistancePersonality")
      raw_offset = _params.get("SPFollowingTimeOffset", return_default=True)
      mpc.t_follow_offset_pct = max(-20, min(20, raw_offset))
      self.live_speed_correction = _params.get_bool("SPLiveSpeedCorrectionEnabled")
      raw_spd = _params.get("SPCruiseSpeedOffset", return_default=True)
      # the stored offset only applies with the setting on, as on the speedometer: switched off, cruise aims at the wheel speed
      self.cruise_speed_offset_ms = max(-5, min(5, raw_spd)) * CV.KPH_TO_MS if self.live_speed_correction else 0.0
      self._spd_ewa = float(raw_spd)
      self._gps_service = get_gps_location_service(_params)
      self._params = _params
      max_setting = _params.get("RivianMaxCruiseSpeed", return_default=True)
      if self._rivian_stock_harness_long() and max_setting and max_setting > 0:
        self.max_cruise_speed = max_cruise_speed(max_setting, _params.get_bool("IsMetric"))

  def _rivian_stock_harness_long(self) -> bool:
    return (self.CP.brand == 'rivian' and self.CP.openpilotLongitudinalControl and
            not (self.CP_SP.flags & RivianFlagsSP.LONGITUDINAL_HARNESS_UPGRADE))

  # LongitudinalPlanner assigns this every frame: a release shorter than the debounce keeps the stop
  @property
  def output_should_stop(self) -> bool:
    return self.stop_hold.should_stop

  @output_should_stop.setter
  def output_should_stop(self, should_stop: bool) -> None:
    self.stop_hold.update(should_stop)

  def update_targets(self, sm: messaging.SubMaster, v_ego: float, a_ego: float, v_cruise: float) -> tuple[float, float]:
    # Aim at the set speed as GPS measures it, not as the wheels report it.
    v_cruise = max(0.0, v_cruise + self.cruise_speed_offset_ms)

    CS = sm['carState']
    v_cruise_cluster_kph = min(CS.vCruiseCluster, V_CRUISE_MAX)
    v_cruise_cluster = v_cruise_cluster_kph * CV.KPH_TO_MS

    long_enabled = sm['carControl'].enabled
    long_override = sm['carControl'].cruiseControl.override

    if self._rivian_stock_harness_long() and self.max_cruise_speed is not None:
      v_cruise = min(v_cruise, self.max_cruise_speed)
    self.fallback_speed = v_cruise

    # Smart Cruise Control
    self.scc.update(sm, long_enabled, long_override, v_ego, a_ego, v_cruise)

    # Speed Limit Resolver
    self.resolver.update(v_ego, sm, sm['controlsState'].curvature)

    # Speed Limit Assist
    has_speed_limit = self.resolver.speed_limit_valid or self.resolver.speed_limit_last_valid
    if self._rivian_stock_harness_long():
      self.sla.accepted_ceiling = self.guard.ceiling if long_enabled else None
    self.sla.update(long_enabled, long_override, v_ego, a_ego, v_cruise_cluster, self.resolver.speed_limit,
                    self.resolver.speed_limit_final_last, has_speed_limit, self.resolver.distance, self.events_sp)
    if self.max_cruise_speed is not None and self.sla.output_v_target < V_CRUISE_UNSET:
      # Capped here rather than inside Assist, so the speed it reports (and the ADJUSTED box shows) is the one held.
      # Assist's no-limit value is left alone, so with no limit the (clamped) stalk speed still applies.
      self.sla.output_v_target = min(self.sla.output_v_target, self.max_cruise_speed)

    # Curve-aware longitudinal: feedforward profile, with the reactive lateral-load governor folded in as a
    # tighter speed cap (whichever wants the lower speed). Both return UNSET when not constraining.
    curve_v, curve_a = self.scc.curve.output_v_target, self.scc.curve.output_a_target
    if self.scc.governor.output_v_target < curve_v:
      curve_v, curve_a = self.scc.governor.output_v_target, min(curve_a, 0.0)

    targets = {
      LongitudinalPlanSource.cruise: (v_cruise, a_ego),
      LongitudinalPlanSource.sccVision: (self.scc.vision.output_v_target, self.scc.vision.output_a_target),
      LongitudinalPlanSource.sccMap: (self.scc.map.output_v_target, self.scc.map.output_a_target),
      LongitudinalPlanSource.speedLimitAssist: (self.sla.output_v_target, self.sla.output_a_target),
      LongitudinalPlanSource.curveSpeed: (curve_v, curve_a),
    }

    if self._rivian_stock_harness_long():
      use_limit = has_speed_limit and 0 < self.sla.output_v_target < V_CRUISE_UNSET
      source = "limit" if use_limit else ("paused" if self.sla._paused else "fallback")
      # Force decel is authoritative. Never latch a temporary zero as a new driver-selected speed.
      forced = sm['controlsState'].forceDecel
      if not long_enabled:
        self.guard.clear_backup()
        self.guard.ceiling = None
        self.guard.clear()
      if forced:
        self.guard.clear()
        targets[LongitudinalPlanSource.cruise] = (0., a_ego)
      else:
        protect = self.sla.assist_selected or self.guard.ceiling is not None
        now = sm.logMonoTime['modelV2'] * 1e-9
        assist_busy = self.sla.confirm or self.sla.speed_limit_pending or self.sla.speed_kept
        blocked = long_override or assist_busy or not sm['carControl'].longActive
        # A tap with a foot on the accelerator may request a backup. It is proposed, and can be accepted, only after release.
        can_snap = (long_enabled and self.sla.assist_selected and self.sla.accept_request and not assist_busy and
                    (not has_speed_limit or self.sla._paused) and not use_limit)
        maximum = min(V_CRUISE_MAX * CV.KPH_TO_MS, self.max_cruise_speed or float('inf'))
        self.fallback_speed = self.guard.backup(v_cruise, CS.vEgo if can_snap else None, maximum, use_limit)
        candidate = self.sla.output_v_target if use_limit else self.fallback_speed
        was_ready = self.guard.ready
        held = self.guard.update(now, long_enabled and protect, v_cruise, candidate, source, self.sla.accept_request, blocked)
        if self.guard.ready and not was_ready:
          self.events_sp.add(custom.OnroadEventSP.EventName.speedIncreaseReady)
        if use_limit:
          del targets[LongitudinalPlanSource.cruise]
          self.sla.output_v_target = held
          targets[LongitudinalPlanSource.speedLimitAssist] = (held, self.sla.output_a_target)
        else:
          del targets[LongitudinalPlanSource.speedLimitAssist]
          targets[LongitudinalPlanSource.cruise] = (held, a_ego)

    self.source = min(targets, key=lambda k: targets[k][0])
    self.output_v_target, self.output_a_target = targets[self.source]

    # A source wins on the lowest SPEED target, but the a_target we hand back is assigned straight into the
    # planner's `a_desired` - its acceleration continuity state, which seeds the MPC's initial state and is
    # integrated into v_desired_filter. So a source that wins the speed contest while wanting to ACCELERATE
    # (curve control holding a cap we're already below, because a lead is braking us under it) would inject an
    # acceleration the car is not producing: v_desired_filter drifts above the true speed and the MPC then plans
    # braking for a car going several m/s faster than it really is. Observed: +4.3 m/s of drift, over-braking to a
    # standstill ~20 m short of the lead.
    #
    # These are speed-CAP controllers: they may only ever ask for less acceleration, never more. Clamping to the
    # incoming state keeps every capping source able to slow us (curve control's own decel still passes through)
    # while leaving the accelerate-out to the MPC, which is the only thing tracking the real vehicle.
    self.output_a_target = min(self.output_a_target, a_ego)

    # Throttle-fade interlock: don't add throttle while the steering is near/at its lateral limit.
    if self.output_a_target > 0.0:
      self.output_a_target *= self.scc.governor.throttle_scale()

    # Hand the winning cruise target to the MPC, which gates the reduced stop distance on it. The MPC
    # used to read this straight off its own v_cruise argument; upstream removed that argument along
    # with the cruise obstacle, so it is forwarded from here instead. This is the same number that
    # used to be passed down, so a speed-limit or curve cap still brings the shorter gap in as before.
    # The threshold itself stays in the MPC, beside the stop distance constants it belongs with.
    self.mpc.v_cruise_for_stop_gate = self.output_v_target

    return self.output_v_target, self.output_a_target

  def _update_curve_speed(self) -> None:
    # with Smart Cruise Control vision on, curve slowdown is its job, not upstream's e2e curve offset
    scc_curves = self.scc.vision.enabled and self.openpilot_longitudinal
    if scc_curves != isinstance(self.curve_speed, NoCurveSpeed):
      self.curve_speed = NoCurveSpeed() if scc_curves else CurveSpeed(self.dt)

  def update(self, sm: messaging.SubMaster) -> None:
    self._update_curve_speed()

    self.events_sp.clear()
    self.e2e_alerts_helper.update(sm, self.events_sp)

    # full buffer while the lead brakes hard at speed or the last solve predicted a collision (see follow_buffer.py)
    self.mpc.follow_buffer_removed = self.follow_buffer.update(self.mpc.x_sol[:, 1], sm['carState'].vEgo,
                                                               sm['radarState'].leadOne, self.mpc.crash_cnt > 0)
    if self.live_speed_correction:
      self._update_speed_learner(sm)

  def _update_speed_learner(self, sm: messaging.SubMaster) -> None:
    """Learn any steady bias between wheel speed and GPS speed.

    Only samples during unremarkable cruising: healthy GPS fix, well above the speed where GPS
    gets noisy, no meaningful acceleration, near enough straight, and openpilot doing the driving.
    The average is deliberately slow (alpha 0.005, so roughly 200 qualifying samples to converge)
    because this is a property of the tires, not of the drive.
    """
    CS = sm['carState']
    if not sm.valid[self._gps_service]:
      return
    gps = sm[self._gps_service]
    if gps.speed <= 0:
      return

    gps_speed_ms = gps.speed
    gps_accuracy_ms = gps.speedAccuracy

    if (gps_accuracy_ms > 0.5 or
        gps_speed_ms < 8.0 or
        abs(CS.aEgo) > 0.3 or
        abs(CS.steeringAngleDeg) > 5.0 or
        not sm['carControl'].enabled):
      return

    wheel_offset_kph = (CS.vEgo - gps_speed_ms) * CV.MS_TO_KPH

    alpha = 0.005
    self._spd_ewa = (1 - alpha) * self._spd_ewa + alpha * wheel_offset_kph
    self._spd_samples += 1

    if self._spd_samples % 50 == 0:
      learned_offset = int(round(self._spd_ewa))
      learned_offset = max(-5, min(5, learned_offset))
      self._params.put("SPCruiseSpeedOffset", learned_offset)
      self.cruise_speed_offset_ms = learned_offset * CV.KPH_TO_MS

  def publish_longitudinal_plan_sp(self, sm: messaging.SubMaster, pm: messaging.PubMaster, model_speed_off: bool = False) -> None:
    plan_sp_send = messaging.new_message('longitudinalPlanSP')

    plan_sp_send.valid = sm.all_checks(service_list=['carState', 'controlsState'])

    longitudinalPlanSP = plan_sp_send.longitudinalPlanSP
    longitudinalPlanSP.modelSpeedOff = bool(model_speed_off)
    longitudinalPlanSP.longitudinalPlanSource = self.source
    longitudinalPlanSP.vTarget = float(self.output_v_target)
    longitudinalPlanSP.aTarget = float(self.output_a_target)
    longitudinalPlanSP.events = self.events_sp.to_msg()

    # Smart Cruise Control
    smartCruiseControl = longitudinalPlanSP.smartCruiseControl
    # Vision Control
    sccVision = smartCruiseControl.vision
    sccVision.state = self.scc.vision.state
    sccVision.vTarget = float(self.scc.vision.output_v_target)
    sccVision.aTarget = float(self.scc.vision.output_a_target)
    sccVision.currentLateralAccel = float(self.scc.vision.current_lat_acc)
    sccVision.maxPredictedLateralAccel = float(self.scc.vision.max_pred_lat_acc)
    sccVision.enabled = self.scc.vision.is_enabled
    sccVision.active = self.scc.vision.is_active
    # Map Control
    sccMap = smartCruiseControl.map
    sccMap.state = self.scc.map.state
    sccMap.vTarget = float(self.scc.map.output_v_target)
    sccMap.aTarget = float(self.scc.map.output_a_target)
    sccMap.enabled = self.scc.map.is_enabled
    sccMap.active = self.scc.map.is_active
    # Curve Speed Control (feedforward profile + reactive lateral-load governor)
    curve = smartCruiseControl.curve
    curve.state = self.scc.curve.state
    curve.vTarget = float(self.scc.curve.output_v_target)
    curve.aTarget = float(self.scc.curve.output_a_target)
    curve.latAccelTarget = float(self.scc.curve.lat_accel_target)
    curve.latAccelMeasured = float(self.scc.governor.load * self.scc.governor.ceiling)
    curve.governorActive = self.scc.governor.is_active
    curve.enabled = self.scc.curve.is_enabled
    curve.active = self.scc.curve.is_active

    # Speed Limit
    speedLimit = longitudinalPlanSP.speedLimit
    resolver = speedLimit.resolver
    resolver.speedLimit = float(self.resolver.speed_limit)
    resolver.speedLimitLast = float(self.resolver.speed_limit_last)
    resolver.speedLimitFinal = float(self.resolver.speed_limit_final)
    resolver.speedLimitFinalLast = float(self.resolver.speed_limit_final_last)
    resolver.speedLimitValid = self.resolver.speed_limit_valid
    resolver.speedLimitLastValid = self.resolver.speed_limit_last_valid
    resolver.speedLimitOffset = float(self.resolver.speed_limit_offset)
    resolver.distToSpeedLimit = float(self.resolver.distance)
    resolver.source = self.resolver.source
    assist = speedLimit.assist
    assist.state = self.sla.state
    assist.enabled = self.sla.is_enabled
    assist.active = self.sla.is_active
    assist.vTarget = float(self.sla.output_v_target)
    assist.aTarget = float(self.sla.output_a_target)
    assist.pendingLimit = float(self.sla.pending_limit)
    assist.pendingTimeLeft = float(self.sla.pending_time_left)
    assist.heldLimit = float(self.sla.held_limit)
    assist.denied = self.sla.speed_limit_denied
    assist.postedLimit = float(self.sla.posted_limit)
    assist.heldPostedLimit = float(self.sla.held_posted_limit)
    assist.newPostedLimit = float(self.sla.new_posted_limit)
    assist.confirm = self.sla.confirm
    if self.sla.guarded:
      assist.guarded = True
      assist.fallbackSpeed = float(self.fallback_speed)
      assist.maximumSpeed = float(self.max_cruise_speed or 0.)
      assist.pinnedSpeed = float(self.sla.kept_speed)
      assist.requestedSpeed = float(self.guard.proposal)
      assist.requestReady = self.guard.ready
      assist.requestExpired = self.guard.expired
      assist.declinedCount = self.guard.declined
      assist.pausedByDriver = self.sla._paused

    # E2E Alerts
    e2eAlerts = longitudinalPlanSP.e2eAlerts
    e2eAlerts.greenLightAlert = self.e2e_alerts_helper.green_light_alert
    e2eAlerts.leadDepartAlert = self.e2e_alerts_helper.lead_depart_alert

    pm.send('longitudinalPlanSP', plan_sp_send)
