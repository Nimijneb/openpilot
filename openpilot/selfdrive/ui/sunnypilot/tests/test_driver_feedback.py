from types import SimpleNamespace as NS

from openpilot.cereal import log, custom
from openpilot.selfdrive.ui.sunnypilot.driver_feedback import feedback
from openpilot.selfdrive.ui.sunnypilot.post_drive.diagnostics import Diagnostics


class Streams(dict):
  def __init__(self):
    super().__init__(modelV2=log.ModelDataV2(), carState=log.Event.new_message().init("carState"),
                     carControl=log.Event.new_message().init("carControl"), longitudinalPlanSP=custom.LongitudinalPlanSP(),
                     selfdriveState=log.SelfdriveState())
    self.alive = dict.fromkeys(self, True)
    self.valid = dict.fromkeys(self, True)
    self.logMonoTime = dict.fromkeys(self, 1000000000)


def test_status_on_real_messages():
  sm = Streams()
  ui = NS(sm=sm, CP=NS(openpilotLongitudinalControl=True), received_since_started=lambda k: True, link_selected=True,
          chestnut_present=False, show_jetlink_badge=True, is_metric=True, jetlink=None)
  cc = sm['carControl']
  sm.logMonoTime['carControl'] += 10_000_000
  assert feedback(ui).mode == 'MANUAL'
  sm.logMonoTime['carControl'] += 500_000_000
  assert feedback(ui).mode == 'CONTROL UNAVAILABLE'
  sm.logMonoTime['carControl'] = sm.logMonoTime['carState']
  cc.latActive = True
  assert feedback(ui).mode == 'STEER ONLY'
  cc.enabled = cc.longActive = True
  assert feedback(ui).mode == 'STEER + SPEED'
  cc.latActive = False
  assert feedback(ui).mode == 'SPEED ONLY'
  plan = sm['longitudinalPlanSP']
  plan.vTarget = 20.
  a, r = plan.speedLimit.assist, plan.speedLimit.resolver
  a.guarded = a.enabled = r.speedLimitValid = True
  r.speedLimit, a.maximumSpeed = 15., 30.
  assert feedback(ui).speeds == 'LIMIT 54   TARGET 72   MAX 108'
  a.requestedSpeed = 25.
  assert 'accept' not in feedback(ui).prompt
  a.requestReady = True
  assert feedback(ui).prompt == 'Tap down to accept 90'
  a.requestExpired = True
  assert 'review' in feedback(ui).prompt
  sm.valid['longitudinalPlanSP'] = False
  assert not feedback(ui).speeds
  sm.alive['carControl'] = False
  assert feedback(ui).mode == 'CONTROL UNAVAILABLE'


def test_link_and_limit_counters():
  sm = Streams()
  d = Diagnostics()
  speed = sm['longitudinalPlanSP'].speedLimit
  speed.resolver.speedLimitValid = True
  speed.resolver.speedLimit = 20.
  sm['modelV2'].big = True
  d.update(sm, 0., True)
  sm['modelV2'].big = False
  speed.resolver.speedLimit = 30.
  speed.assist.pinnedSpeed = 17.
  speed.assist.declinedCount = 1
  sm['carState'].carFaultedNonCritical = True
  d.update(sm, .25, True)
  d.update(sm, .50, True)
  report = d.report()
  assert report['host_percent'] == 50
  assert report['transitions'] == [(0., 'HOST'), (.2, 'LOCAL')]
  for key in ('exits', 'changes', 'fallbacks', 'pins', 'declines'):
    assert report[key] == 1
  sm.alive['modelV2'] = False
  d.update(sm, .75, True)
  assert d.transitions[-1][1] == 'NO DATA'
  assert len(report['transitions']) == 2
  assert Diagnostics().report()['host_percent'] is None
