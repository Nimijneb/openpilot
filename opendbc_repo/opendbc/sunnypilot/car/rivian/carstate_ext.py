"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import math
from enum import StrEnum

from opendbc.car import Bus, structs
from opendbc.can.parser import CANParser
from opendbc.car.common.conversions import Conversions as CV
from opendbc.car.rivian.values import DBC
from opendbc.safety import ALTERNATIVE_EXPERIENCE
from opendbc.sunnypilot.car.rivian.acc_fault_recorder import AccFaultRecorder
from opendbc.sunnypilot.car.rivian.values import MAX_SET_SPEED, MIN_SET_SPEED, RivianFlagsSP, max_cruise_speed

ButtonType = structs.CarState.ButtonEvent.Type

# A stalk-down tap counts as a decelCruise press (Speed Limit Assist's "deny this limit" button) only once
# ACC has been on this long, so the tap that engages ACC never denies anything. 100 Hz frames.
DENY_TAP_MIN_ACC_FRAMES = 50
# Holding the stalk fully down (DOWN_2) this long while ACC is on, and not to resume, is reported as a setCruise press +
# release: Speed Limit Assist pins the current speed. 100 Hz frames, so 0.5 s.
PIN_HOLD_FRAMES = 50
# ACM_tsrSpdDisClsMain: 1-252 a limit in cluster units, 0 no sign shown, 253 unlimited, 254/255 reserved/invalid.
# Ported from EVPilot (evpilotgo/openpilot f0be6dd).
TSR_SPEED_MAX = 252
TSR_SPEED_UNLIMITED = 253
# ACM_tsrStatus: 0 valid, 1 failure, 2 temporarily unavailable. A held limit is dropped on a failure.
TSR_STATUS_FAILURE = 1
# A held limit is dropped when the wheel turns past this while moving faster than TSR_TURN_MIN_SPEED, as at a junction:
# the truck is most likely on another road. In pmalekian's ~107 drives (AdventurePilot issue 23, Dec 13), of the turns
# after a limit had been read that were followed by a sign, 195 of 275 had a different limit. Without this the stalk set
# speed only acts as a fallback, so a higher limit held from the previous road would carry onto an unmapped side road.
TSR_TURN_STEER_DEG = 90.
TSR_TURN_MIN_SPEED = 2. * CV.MPH_TO_MS


class CarStateExt:
  _assist_stalk = False
  _tap_frames = 0

  def __init__(self, CP: structs.CarParams, CP_SP: structs.CarParamsSP):
    self.CP = CP
    self.CP_SP = CP_SP

    self.set_speed = 10
    self.increase_button = False
    self.decrease_button = False
    self.distance_button = 0
    self.increase_counter = 0
    self.decrease_counter = 0
    self.vdm_user_adas_request = 0
    self._lkas_pending = False
    self.acc_fault_recorder = AccFaultRecorder()
    self.tsr_speed_limit = 0.  # m/s, last posted limit from the truck's sign recognition (held between signs)
    self._tsr_turn_dropped = 0  # the reading a turn dropped, ignored while the dash keeps showing it; 0 if none
    self._tsr_turning = False
    # lazy openpilot import: opendbc must stay importable standalone (safety test suite)
    from openpilot.common.params import Params

    params = Params()
    self._resume_enabled: bool = params.get_bool("RivianResumeEnabled")
    self.last_active_set_speed: float | None = None
    self._prev_cruise_enabled: bool = False
    self._resume_eligible: bool = False
    self._resume_acc_counter: int = 0
    self._prev_stalk_down2: bool = False
    self._prev_stalk_down: bool = False
    self._frames_since_acc_on: int = 0
    self._deny_tap: bool = False
    self._pin_hold_frames: int = 0
    self._pin_armed: bool = False

    # A short press acts on release, so holding the button no longer also nudges the speed by one.
    self._increase_long_pressed: bool = False
    self._decrease_long_pressed: bool = False
    # Shifts the grid a long press snaps to, so it can land on the numbers the driver actually wants.
    self.cruise_button_offset = max(0, min(6, params.get("RivianCruiseButtonOffset", return_default=True)))
    # Stock harness (no longitudinal kit): the driver's own top speed (Maximum Cruise Speed setting), so the stalk can't
    # set a speed above it (engaging faster brings the truck down to it). Off leaves the usual 85 mph.
    self.max_set_speed = MAX_SET_SPEED
    if not (CP_SP.flags & RivianFlagsSP.LONGITUDINAL_HARNESS_UPGRADE):
      self.max_set_speed = max_cruise_speed(params.get("RivianMaxCruiseSpeed", return_default=True), params.get_bool("IsMetric"))

    # What the driver actually sees on the speedometer, mirrored from speed_renderer.py, so the set
    # speed can be snapped to that number rather than to the dash cluster's own.
    self._params = params
    self._speed_pref_counter = 0
    # the comma 4 speedometer always shows the cluster speed, whatever Always Display True Speed says
    try:
      from openpilot.common.hardware import HARDWARE
      self._shows_true_speed_setting = HARDWARE.get_device_type() != "mici"
    except ImportError:  # opendbc on its own (its test suite): no device to ask
      self._shows_true_speed_setting = True
    self._refresh_speed_prefs()

  def _refresh_speed_prefs(self) -> None:
    # Mode 3 is Assist. The same press cannot accept a prompt and silently raise the fallback.
    self._assist_stalk = (not (self.CP_SP.flags & RivianFlagsSP.LONGITUDINAL_HARNESS_UPGRADE) and
                          self._params.get("SpeedLimitMode", return_default=True) == 3)
    self._true_v_ego_ui = self._shows_true_speed_setting and self._params.get_bool("TrueVEgoUI")
    self._live_speed_correction = self._params.get_bool("SPLiveSpeedCorrectionEnabled")
    raw_spd = self._params.get("SPCruiseSpeedOffset", return_default=True)
    self.cruise_speed_offset_ms = max(-5, min(5, raw_spd)) * CV.KPH_TO_MS

  def _display_reference_speed(self, ret: structs.CarState) -> float:
    # The number on the speedometer (see speed_renderer.py), which is what the driver is aiming at.
    if not self._true_v_ego_ui:
      return ret.vEgoCluster
    if self._live_speed_correction:
      return max(0.0, ret.vEgo - self.cruise_speed_offset_ms)
    return ret.vEgo

  def update_stalk_controls(self, ret: structs.CarState, can_parsers: dict[StrEnum, CANParser]) -> list:
    cp = can_parsers[Bus.pt]
    vdm = int(cp.vl["VDM_AdasSts"]["VDM_UserAdasRequest"])

    button_events = []

    # Emit the deferred lkas event only if the current frame is not UP_2.
    # This 1-frame lookahead prevents the CAN transition through UP_1 on the
    # way to UP_2 from accidentally engaging or changing MADS state.
    if self._lkas_pending:
      if vdm != 2:
        button_events.append(structs.CarState.ButtonEvent(pressed=True, type=ButtonType.lkas))
      self._lkas_pending = False

    # UP_1 rising edge (from IDLE or DOWN only, not from UP_2 release).
    # In DISENGAGE mode with ACC active, suppress: UP_1 cancels Rivian ACC natively
    # and pcmDisable is stripped by mads.update_events(), leaving MADS in Mode B.
    # Generating lkas here would also fire manualSteeringRequired and kill MADS.
    # The brake mode comes from alternativeExperience, which card sets after this object is built.
    disengage_on_brake = bool(self.CP.alternativeExperience & ALTERNATIVE_EXPERIENCE.MADS_DISENGAGE_LATERAL_ON_BRAKE)
    if vdm == 1 and self.vdm_user_adas_request not in (1, 2):
      if not (disengage_on_brake and ret.cruiseState.enabled):
        self._lkas_pending = True

    # Signal UP_2 state via altButton2 so car_specific.py can fire lkasDisable
    # and suppress pcmEnable. UP_2 disengages ACC; without this, MADS can persist
    # in Mode B (lateral only) after ACC cancels.
    if vdm == 2 and self.vdm_user_adas_request != 2:
      button_events.append(structs.CarState.ButtonEvent(pressed=True, type=ButtonType.altButton2))
    elif vdm != 2 and self.vdm_user_adas_request == 2:
      button_events.append(structs.CarState.ButtonEvent(pressed=False, type=ButtonType.altButton2))

    self.vdm_user_adas_request = vdm
    return button_events

  def _update_longitudinal_stalk(self, ret: structs.CarState, cp) -> list:
    # VDM_UserAdasRequest: 0=IDLE, 1=UP_1, 2=UP_2, 3=DOWN_1, 4=DOWN_2
    vdm_request = int(cp.vl["VDM_AdasSts"]["VDM_UserAdasRequest"])
    stalk_down2 = vdm_request == 4
    stalk_down = vdm_request in (3, 4)

    # Save set speed on ACC deactivation (before vEgoCluster reset so value is intact)
    if self._resume_enabled:
      if self._prev_cruise_enabled and not ret.cruiseState.enabled:
        self.last_active_set_speed = self.set_speed
        self._resume_eligible = False
        self._resume_acc_counter = 0

    # Arm resume only on ACC rising edge while DOWN_2 is held
    if self._resume_enabled:
      if not self._prev_cruise_enabled and ret.cruiseState.enabled and stalk_down2:
        self._resume_eligible = True
      # Also arm on DOWN_2 rising edge within ~100ms of ACC activation: handles the case
      # where the stalk transitions through DOWN_1 before reaching DOWN_2 (~40-50ms delay
      # observed in logs), so ACC activates while the stalk is still in DOWN_1 detent.
      elif (ret.cruiseState.enabled and not self._prev_stalk_down2 and stalk_down2
            and not self._resume_eligible and self._frames_since_acc_on < 10):
        self._resume_eligible = True
      # Also arm on first DOWN_2 press while ACC is on and speed is below minimum: handles
      # stop-and-go where ACC has been engaged continuously (frames_since_acc_on > 10) and
      # the driver presses DOWN_2 to resume to a previously set higher speed.
      elif (ret.cruiseState.enabled and not self._prev_stalk_down2 and stalk_down2
            and ret.vEgoCluster < MIN_SET_SPEED and not self._resume_eligible):
        self._resume_eligible = True

    if not ret.cruiseState.enabled:
      self.set_speed = self._display_reference_speed(ret)

    if stalk_down and not self._prev_stalk_down and not self._resume_eligible and not self._assist_stalk:
      # Mimic Rivian ACC: tapping stalk down snaps set speed to current speed (never decreases)
      self.set_speed = max(self.set_speed, self._display_reference_speed(ret))

    # A DOWN_1 tap while ACC is already on is reported as a decelCruise press + release on the tap's release,
    # so Assist can process one response. A press that reaches DOWN_2 (resume or pin) is not a tap.
    button_events = []
    if stalk_down and not self._prev_stalk_down:
      self._deny_tap = ret.cruiseState.enabled and self._frames_since_acc_on >= DENY_TAP_MIN_ACC_FRAMES
    self._tap_frames = self._tap_frames + 1 if stalk_down else 0
    if stalk_down2 or not ret.cruiseState.enabled or (self._assist_stalk and self._tap_frames >= PIN_HOLD_FRAMES):
      self._deny_tap = False
    if not stalk_down and self._prev_stalk_down and self._deny_tap and vdm_request == 0:
      button_events.append(structs.CarState.ButtonEvent(pressed=True, type=ButtonType.decelCruise))
      button_events.append(structs.CarState.ButtonEvent(pressed=False, type=ButtonType.decelCruise))
      self._deny_tap = False

    # A DOWN_2 hold while ACC has been on a while pins the speed. One armed for Resume (just after engaging, or below the
    # minimum set speed) stays a resume, and only the first 0.5 s of a hold counts, so a long hold pins once.
    # The hold must start after that, so the press that engages ACC never pins however long it is held.
    if stalk_down2 and not self._prev_stalk_down2:
      self._pin_armed = ret.cruiseState.enabled and self._frames_since_acc_on >= DENY_TAP_MIN_ACC_FRAMES
    if stalk_down2 and ret.cruiseState.enabled and not self._resume_eligible and self._pin_armed:
      self._pin_hold_frames += 1
      if self._pin_hold_frames == PIN_HOLD_FRAMES:
        button_events.append(structs.CarState.ButtonEvent(pressed=True, type=ButtonType.setCruise))
        button_events.append(structs.CarState.ButtonEvent(pressed=False, type=ButtonType.setCruise))
    else:
      self._pin_hold_frames = 0

    self._prev_cruise_enabled = ret.cruiseState.enabled
    self._prev_stalk_down2 = stalk_down2
    self._prev_stalk_down = stalk_down
    self._frames_since_acc_on = (self._frames_since_acc_on + 1) if ret.cruiseState.enabled else 0

    # Resume: count consecutive frames where ACC is on and DOWN_2 is held after arming
    if self._resume_enabled and self._resume_eligible and ret.cruiseState.enabled and stalk_down2:
      self._resume_acc_counter += 1
    else:
      self._resume_acc_counter = 0

    if self._resume_acc_counter == 50 and self.last_active_set_speed is not None:
      self.set_speed = self.last_active_set_speed
      # Forget the remembered speed so a later DOWN_2 hold in the same ACC session cannot
      # re-resume to a stale value; only a fresh ACC deactivation re-stashes a set speed.
      self.last_active_set_speed = None
      self._resume_eligible = False
      self._resume_acc_counter = 0

    return button_events

  def update_harness_controls(self, can_parsers: dict[StrEnum, CANParser]) -> list:
    """Wheel +/− buttons and the distance scroll wheel live on the harness's extra alt bus."""
    cp_park = can_parsers[Bus.alt]
    cp_adas = can_parsers[Bus.adas]
    button_events = []

    prev_increase_button = self.increase_button
    prev_decrease_button = self.decrease_button

    # distance scroll wheel
    right_scroll = cp_park.vl["WheelButtons_Fwd"]["RightButton_Scroll"]
    if right_scroll != 255:
      if self.distance_button != right_scroll:
        button_events.append(structs.CarState.ButtonEvent(pressed=False, type=ButtonType.gapAdjustCruise))
      self.distance_button = right_scroll

    # button logic for set-speed
    self.increase_button = cp_park.vl["WheelButtons_Fwd"]["RightButton_RightClick"] == 2
    self.decrease_button = cp_park.vl["WheelButtons_Fwd"]["RightButton_LeftClick"] == 2

    self.increase_counter = self.increase_counter + 1 if self.increase_button else 0
    self.decrease_counter = self.decrease_counter + 1 if self.decrease_button else 0

    metric = cp_adas.vl["Cluster"]["Cluster_Unit"] == 0
    conversion = CV.KPH_TO_MS if metric else CV.MPH_TO_MS
    long_press_step = 10.0 if metric else 5.0
    set_speed_converted = self.set_speed * (CV.MS_TO_KPH if metric else CV.MS_TO_MPH)

    offset = self.cruise_button_offset
    if self.increase_button:
      if self.increase_counter % 66 == 0:
        self._increase_long_pressed = True
        self.set_speed = (int(math.ceil((set_speed_converted + 1 - offset) / long_press_step)) * long_press_step + offset) * conversion
    elif prev_increase_button:
      # trailing edge: a press that never became a long press is the single-step press
      if not self._increase_long_pressed:
        self.set_speed += conversion
      self._increase_long_pressed = False

    if self.decrease_button:
      if self.decrease_counter % 66 == 0:
        self._decrease_long_pressed = True
        self.set_speed = (int(math.floor((set_speed_converted - 1 - offset) / long_press_step)) * long_press_step + offset) * conversion
    elif prev_decrease_button:
      if not self._decrease_long_pressed:
        self.set_speed -= conversion
      self._decrease_long_pressed = False

    return button_events

  def update_longitudinal_upgrade(self, ret: structs.CarState, can_parsers: dict[StrEnum, CANParser]) -> list:
    """openpilot longitudinal set speed (AdventurePilot's name for it, which its tests call)."""
    if not self.CP.openpilotLongitudinalControl:
      return []

    # pick up a display preference changed while parked without needing a new drive
    self._speed_pref_counter += 1
    if self._speed_pref_counter >= 100:  # ~1 s at the 100 Hz car loop
      self._speed_pref_counter = 0
      self._refresh_speed_prefs()

    # Stalk set/resume handling reads the pt bus, so it works on the stock harness too; only the wheel
    # +/− buttons and the distance scroll wheel need the longitudinal harness's extra alt bus. On the
    # stock harness the stalk only engages cruise -- the longitudinal planner lets the posted limit
    # (map/vision) set the speed, with this stalk speed kept as the fallback when no limit is available.
    button_events = []
    if self.CP_SP.flags & RivianFlagsSP.LONGITUDINAL_HARNESS_UPGRADE:
      button_events.extend(self.update_harness_controls(can_parsers))
    button_events.extend(self._update_longitudinal_stalk(ret, can_parsers[Bus.pt]))
    self.set_speed = max(MIN_SET_SPEED, min(self.set_speed, self.max_set_speed))
    ret.cruiseState.speed = self.set_speed
    return button_events

  def update_speed_limit(self, ret: structs.CarState, ret_sp: structs.CarStateSP, can_parsers: dict[StrEnum, CANParser]) -> None:
    """The truck's forward-camera TSR limit (0x370 ACM_tsrCmd on the adas bus) is the "car"/vision source for Speed
    Limit Assist. ACM_tsrSpdDisClsMain is the limit the cluster shows, in the cluster's units. The ACM shows a sign for
    ~20 s and then sends 0, so the last limit is held until the next sign; it is cleared on 'unlimited', in park, on a
    camera failure and on a turn (see TSR_TURN_STEER_DEG)."""
    if Bus.adas not in can_parsers:
      ret_sp.speedLimit = 0.
      return
    cp_adas = can_parsers[Bus.adas]
    value = int(cp_adas.vl["ACM_tsrCmd"]["ACM_tsrSpdDisClsMain"])
    failed = int(cp_adas.vl["ACM_tsrCmd"]["ACM_tsrStatus"]) == TSR_STATUS_FAILURE
    turning = abs(ret.steeringAngleDeg) > TSR_TURN_STEER_DEG and ret.vEgo > TSR_TURN_MIN_SPEED
    # Only the start of a turn drops anything: a sign read part way through it is the new road's. The dash can keep
    # showing the previous road's sign for a while after the turn, so that reading stays dropped until it changes or blanks.
    turn_started = turning and not self._tsr_turning
    self._tsr_turning = turning
    if value != self._tsr_turn_dropped:
      self._tsr_turn_dropped = 0
    if turn_started:
      self._tsr_turn_dropped = value if 1 <= value <= TSR_SPEED_MAX else 0
      self.tsr_speed_limit = 0.
    elif 1 <= value <= TSR_SPEED_MAX and not failed and value != self._tsr_turn_dropped:
      metric = cp_adas.vl["Cluster"]["Cluster_Unit"] == 0
      self.tsr_speed_limit = value * (CV.KPH_TO_MS if metric else CV.MPH_TO_MS)
    elif value == TSR_SPEED_UNLIMITED or ret.gearShifter == structs.CarState.GearShifter.park or failed:
      self.tsr_speed_limit = 0.
    ret_sp.speedLimit = self.tsr_speed_limit

  def update_ext(self, ret: structs.CarState, ret_sp: structs.CarStateSP, can_parsers: dict[StrEnum, CANParser]) -> None:
    button_events = []

    button_events.extend(self.update_longitudinal_upgrade(ret, can_parsers))

    # Vision-based speed limit from the truck's own TSR camera; feeds Speed Limit Assist's "car" source.
    self.update_speed_limit(ret, ret_sp, can_parsers)

    # Blindspot indicators live on the alt bus, which only exists with the longitudinal harness.
    if self.CP_SP.flags & RivianFlagsSP.LONGITUDINAL_HARNESS_UPGRADE:
      cp_park = can_parsers[Bus.alt]
      ret.leftBlindspot = cp_park.vl["BSM_BlindSpotIndicator_Fwd"]["BSM_BlindSpotIndicator_Left"] != 0
      ret.rightBlindspot = cp_park.vl["BSM_BlindSpotIndicator_Fwd"]["BSM_BlindSpotIndicator_Right"] != 0

    # Watch the ACC command and response channel so a cruise fault leaves a readable record.
    # Silent on a healthy drive; see acc_fault_recorder.py for what it emits and why.
    self.acc_fault_recorder.update(ret, can_parsers[Bus.pt], can_parsers[Bus.cam])

    # The MADS stalk is part of "Use enhanced Rivian MADS". Off, MADS is stock: no stalk toggle.
    if self.CP_SP.flags & RivianFlagsSP.ENHANCED_MADS:
      button_events.extend(self.update_stalk_controls(ret, can_parsers))
    ret.buttonEvents = button_events

  @staticmethod
  def get_parser(CP, CP_SP) -> dict[StrEnum, CANParser]:
    messages = {}

    if CP_SP.flags & RivianFlagsSP.LONGITUDINAL_HARNESS_UPGRADE:
      messages[Bus.alt] = CANParser(DBC[CP.carFingerprint][Bus.alt], [], 1)

    return messages
