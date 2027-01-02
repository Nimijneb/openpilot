"""
Runs the real LongitudinalPlanner, update() and publish() as plannerd calls them, engaged, for a Rivian R1 in its three
setups and all three driving personalities, with Speed Limit Assist (a limit drop, a deny tap and a stalk-hold speed pin),
Set Speed Assist, a lead and forced decel. publish() builds the real messages, so a write to a field the schema doesn't
have (plannerd died on 2026-12-11 writing the deprecated longitudinalPlan.accelBoost) fails here.
"""
import time

import numpy as np
import pytest

from opendbc.car.car_helpers import interfaces
from opendbc.car.rivian.values import CAR as RIVIAN
from opendbc.car.structs import car
from opendbc.sunnypilot.car.interfaces import setup_interfaces
from openpilot.cereal import custom, log, messaging
from openpilot.common.constants import CV
from openpilot.common.params import Params
from openpilot.common.prefix import OpenpilotPrefix
from openpilot.common.realtime import DT_MDL
from openpilot.selfdrive.controls.lib.longcontrol import LongCtrlState
from openpilot.selfdrive.controls.lib.longitudinal_planner import LongitudinalPlanner
from openpilot.selfdrive.modeld.constants import ModelConstants

ButtonType = car.CarState.ButtonEvent.Type
LEAD_STEPS = (np.asarray(ModelConstants.LEAD_T_IDXS) / DT_MDL).astype(int)

SETUPS = {
  'stock harness, stock long': ({}, {}),
  'stock harness, openpilot long': ({'RivianStockHarnessLong': '1', 'AlphaLongitudinalEnabled': '1'}, {}),
  'long harness, openpilot long': ({'AlphaLongitudinalEnabled': '1'}, {1: {0x131a: 8}}),
}


class FakeSM(dict):
  def __init__(self):
    super().__init__()
    self.logMonoTime = {}
    self.updated = {}
    self.frame = 0

  def all_checks(self, service_list=None):
    return True


def rivian_params(params_dict: dict, extra_fp: dict):
  fingerprint = {0: {0x150: 8, 0x162: 8, 0x208: 8, 0x321: 8}, 1: {}, 2: {}} | extra_fp
  CI = interfaces[RIVIAN.RIVIAN_R1]
  alpha_long = params_dict.get('AlphaLongitudinalEnabled') == '1'
  CP = CI.get_params(RIVIAN.RIVIAN_R1, fingerprint, [], alpha_long, False, docs=False)
  CP_SP = CI.get_params_sp(CP, RIVIAN.RIVIAN_R1, fingerprint, [], alpha_long, False, docs=False)
  setup_interfaces(CI, CP, CP_SP, [{k: v} for k, v in params_dict.items()])
  return CP, CP_SP


def messages(i: int, v_ego: float, a_ego: float, personality: int, enabled: bool):
  t = i * DT_MDL
  sm = FakeSM()
  sm.frame = i
  v_cruise = 31.
  limit = 26.8 if t < 5. else 22.4  # 60 then 50 mph: a drop the deny tap can hold off

  lead_on = 10. < t < 22.  # a 40 mph lead closing in, so the truck is well below the limit for the keep-speed tap
  v_lead = 18.
  x_lead = max(25., 80. - (t - 10.) * 6.) if lead_on else 200.
  radar = log.RadarState()
  if lead_on:
    radar.leadOne = log.RadarState.LeadData(dRel=x_lead, vRel=v_lead - v_ego, vLead=v_lead, vLeadK=v_lead, aLeadK=0.,
                                            aLeadTau=1.5, radar=True, modelProb=1., present=True)

  model = log.ModelDataV2()
  model.frameId = i
  for j, lead in enumerate(model.init('leadsV3', len(ModelConstants.LEAD_T_OFFSETS))):
    lead.prob, lead.probTime, lead.t = (0.9 if lead_on else 0.), ModelConstants.LEAD_T_OFFSETS[j], ModelConstants.LEAD_T_IDXS
    lead.x = [x_lead + (v_lead - v_ego) * tt for tt in ModelConstants.LEAD_T_IDXS]
    lead.v, lead.a = [v_lead] * len(LEAD_STEPS), [0.] * len(LEAD_STEPS)
  T = ModelConstants.T_IDXS
  model.velocity.x, model.velocity.t = [v_ego] * len(T), T
  model.position.x, model.position.t = [v_ego * tt for tt in T], T
  zeros = [0.] * len(T)
  for xyzt in (model.velocity, model.position, model.acceleration, model.orientation, model.orientationRate):
    xyzt.y, xyzt.z, xyzt.t = zeros, zeros, T
  model.acceleration.x = model.orientation.x = model.orientationRate.x = zeros
  model.action.desiredAcceleration = 0.3  # below the cruise ramp, so Set Speed Assist has something to add

  cs = car.CarState(vEgo=v_ego, vEgoRaw=v_ego, aEgo=a_ego, standstill=v_ego < 0.01, vCruise=v_cruise * CV.MS_TO_KPH,
                    vCruiseCluster=v_cruise * CV.MS_TO_KPH)
  cs.cruiseState.enabled = cs.cruiseState.available = enabled
  cs.cruiseState.speed = cs.cruiseState.speedCluster = v_cruise
  cc = car.CarControl(enabled=enabled, longActive=enabled)

  sm.update({
    'radarState': radar,
    'modelV2': model,
    'carState': cs,
    'carControl': cc,
    'controlsState': log.ControlsState(longControlState=LongCtrlState.pid if enabled else LongCtrlState.off, forceDecel=t > 24.),
    'selfdriveState': log.SelfdriveState(enabled=enabled, active=enabled, personality=personality),
    'vehicleParameters': log.VehicleParameters(),
    'carStateSP': custom.CarStateSP(speedLimit=limit),
    'liveMapDataSP': custom.LiveMapDataSP(speedLimitValid=True, speedLimit=limit),
    'selfdriveStateSP': custom.SelfdriveStateSP(),
    # the resolver ages map data against time.monotonic()
    'gpsLocation': log.GpsLocationData(unixTimestampMillis=int(time.monotonic() * 1e3), hasFix=True),
    'gpsLocationExternal': log.GpsLocationData(unixTimestampMillis=int(time.monotonic() * 1e3), hasFix=True),
  })
  for k in sm:
    sm.logMonoTime[k] = int(t * 1e9)
    sm.updated[k] = True
  return sm


@pytest.fixture
def prefix():
  with OpenpilotPrefix():
    yield


@pytest.mark.parametrize("setup", list(SETUPS))
@pytest.mark.parametrize("personality", [log.LongitudinalPersonality.aggressive, log.LongitudinalPersonality.standard,
                                         log.LongitudinalPersonality.relaxed])
def test_planner_runs_and_publishes(prefix, setup, personality):
  params = Params()
  # block=True: a plain put() is written to disk by a background thread, and the planner below reads these through its own
  # Params at once. On a slow runner disk it read the defaults instead, so Speed Limit Assist started off (SpeedLimitMode
  # 1), only saw assist at its next 3 s refresh, and the deny tap at 6 s found it disabled.
  params.put('SpeedLimitMode', 3, block=True)  # assist
  params.put_bool('SetSpeedAssist', True, block=True)
  params.put_bool('IsMetric', False, block=True)
  params_dict, extra_fp = SETUPS[setup]
  CP, CP_SP = rivian_params(params_dict, extra_fp)

  planner = LongitudinalPlanner(CP, CP_SP, init_v=26.)
  pm = messaging.PubMaster(['longitudinalPlan', 'longitudinalPlanSP'])
  plan_sock = messaging.sub_sock('longitudinalPlan', conflate=True, timeout=100)

  v_ego, a_ego, toggle, seen = 26., 0., 0, set()
  for i in range(int(28. / DT_MDL)):
    t = i * DT_MDL
    enabled = t > 0.5  # disengaged first, then engaged, as at the start of a drive
    # a stalk-down tap right after the limit drop (deny), a full stalk-down hold later while a lead holds the truck below the
    # limit (pin that speed), then the wheel + (undeny)
    for tap_t, button in ((6., ButtonType.decelCruise), (18., ButtonType.setCruise), (23., ButtonType.accelCruise)):
      if abs(t - tap_t) < DT_MDL / 2:
        toggle ^= 1 << int(button)
    planner.sla.update_buttons(toggle)

    sm = messages(i, v_ego, a_ego, personality, enabled)
    planner.update(sm)
    planner.publish(sm, pm)
    seen |= {name for name, on in (('boost', planner.set_speed_assist.boost > 0.), ('denied', planner.sla.speed_limit_denied),
                                   ('kept', planner.sla.speed_kept), ('pending', planner.sla.speed_limit_pending)) if on}

    a_ego = float(planner.output_a_target) if enabled else 0.
    v_ego = max(0., v_ego + a_ego * DT_MDL)

  plan = messaging.recv_one(plan_sock)
  assert plan is not None, "plannerd's longitudinalPlan never arrived"
  assert np.isfinite(plan.longitudinalPlan.aTarget)
  assert all(np.isfinite(plan.longitudinalPlan.speeds))
  # the drive has to reach the paths it is here for, or it would pass without testing them
  want = {'boost', 'pending'}
  if CP.openpilotLongitudinalControl:
    want.add('kept')
    if planner.sla.guarded:
      assert 'denied' not in seen  # the shallow tap no longer rejects a normal drop
    else:
      want.add('denied')
  assert want <= seen, f"never reached: {sorted(want - seen)}"
