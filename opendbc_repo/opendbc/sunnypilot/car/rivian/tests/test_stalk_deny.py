"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from opendbc.car import structs
from opendbc.sunnypilot.car.rivian.carstate_ext import CarStateExt, DENY_TAP_MIN_ACC_FRAMES, PIN_HOLD_FRAMES

ButtonType = structs.CarState.ButtonEvent.Type

IDLE, DOWN_1, DOWN_2 = 0, 3, 4


class _FakeParser:
  def __init__(self):
    self.vl = {"VDM_AdasSts": {"VDM_UserAdasRequest": IDLE}}


class TestStalkDenyTap:
  """A DOWN_1 tap while ACC is already on is reported as a decelCruise press + release (Speed Limit Assist deny)."""

  def setup_method(self):
    # Built without __init__, which reads openpilot Params; only the longitudinal stalk state is needed here.
    cs = CarStateExt.__new__(CarStateExt)
    cs.set_speed = 30.
    cs._resume_enabled = False
    cs.last_active_set_speed = None
    cs._prev_cruise_enabled = False
    cs._resume_eligible = False
    cs._resume_acc_counter = 0
    cs._prev_stalk_down2 = False
    cs._prev_stalk_down = False
    cs._frames_since_acc_on = 0
    cs._deny_tap = False
    cs._pin_hold_frames = 0
    cs._pin_armed = False
    cs._true_v_ego_ui = False  # the set speed snaps to the dash cluster's speed (vEgoCluster)
    self.cs = cs
    self.parser = _FakeParser()

  def _step(self, vdm, cruise=True):
    self.parser.vl["VDM_AdasSts"]["VDM_UserAdasRequest"] = vdm
    ret = structs.CarState()
    ret.cruiseState.enabled = cruise
    ret.vEgoCluster = 25.
    return [(be.type, be.pressed) for be in self.cs._update_longitudinal_stalk(ret, self.parser)]

  def _engaged(self):
    for _ in range(DENY_TAP_MIN_ACC_FRAMES + 1):
      assert self._step(IDLE) == []

  def test_assist_tap_does_not_change_fallback(self):
    self._engaged()
    self.cs._assist_stalk = True
    self.cs.set_speed = 20.
    self._step(DOWN_1)
    assert self._step(IDLE)
    assert self.cs.set_speed == 20.

  def test_shallow_hold_is_not_consent(self):
    self._engaged()
    self.cs._assist_stalk = True
    for _ in range(PIN_HOLD_FRAMES):
      self._step(DOWN_1)
    assert not self._step(IDLE)

  def test_tap_while_engaged_emits_decel_on_release(self):
    self._engaged()
    assert self._step(DOWN_1) == []
    assert self._step(DOWN_1) == []
    assert self._step(IDLE) == [(ButtonType.decelCruise, True), (ButtonType.decelCruise, False)]
    assert self._step(IDLE) == []

  def test_engaging_tap_emits_nothing(self):
    events = []
    for vdm, cruise in ((IDLE, False), (DOWN_1, False), (DOWN_1, True), (IDLE, True), (IDLE, True)):
      events += self._step(vdm, cruise)
    assert events == []

  def test_down_2_is_not_a_tap(self):
    self._engaged()
    events = []
    for vdm in (DOWN_1, DOWN_2, DOWN_2, DOWN_1, IDLE, IDLE):
      events += self._step(vdm)
    assert events == []

  def test_not_engaged_emits_nothing(self):
    events = []
    for _ in range(DENY_TAP_MIN_ACC_FRAMES + 1):
      events += self._step(IDLE, cruise=False)
    for vdm in (DOWN_1, IDLE):
      events += self._step(vdm, cruise=False)
    assert events == []


class TestStalkPinHold(TestStalkDenyTap):
  """Holding DOWN_2 for 0.5 s while ACC has been on is reported once as a setCruise press + release (Assist pins the speed)."""

  def _hold(self, frames, cruise=True):
    events = []
    for _ in range(frames):
      events += self._step(DOWN_2, cruise)
    return events

  def test_hold_pins_once(self):
    self._engaged()
    assert self._hold(PIN_HOLD_FRAMES - 1) == []
    assert self._hold(1) == [(ButtonType.setCruise, True), (ButtonType.setCruise, False)]
    assert self._hold(200) == []  # holding on doesn't pin again
    assert self._step(IDLE) == []  # and the release is not a deny tap

  def test_short_down_2_does_not_pin(self):
    self._engaged()
    events = self._hold(PIN_HOLD_FRAMES - 10)
    events += self._step(IDLE)
    assert events == []

  def test_hold_armed_for_resume_does_not_pin(self):
    self.cs._resume_enabled = True
    events = self._step(IDLE, cruise=False)
    events += self._hold(PIN_HOLD_FRAMES + 5)  # engages with DOWN_2 held: Resume, not a pin
    assert (ButtonType.setCruise, True) not in events

  def test_hold_from_engaging_never_pins(self):
    events = self._step(IDLE, cruise=False)
    events += self._hold(DENY_TAP_MIN_ACC_FRAMES + PIN_HOLD_FRAMES + 100)  # engaged with DOWN_2 and kept holding
    assert (ButtonType.setCruise, True) not in events
