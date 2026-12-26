"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""

import time

from openpilot.common.parameterized import parameterized

from openpilot.cereal import custom
from opendbc.car.car_helpers import interfaces
from opendbc.car.rivian.values import CAR as RIVIAN
from opendbc.car.structs import car
from opendbc.car.tesla.values import CAR as TESLA
from opendbc.car.toyota.values import CAR as TOYOTA
from openpilot.common.constants import CV
from openpilot.common.params import Params
from openpilot.common.realtime import DT_MDL
from openpilot.selfdrive.car.cruise import V_CRUISE_UNSET
from openpilot.sunnypilot import PARAMS_UPDATE_PERIOD
from openpilot.sunnypilot.selfdrive.car import interfaces as sunnypilot_interfaces
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit import PCM_LONG_REQUIRED_MAX_SET_SPEED, LIMIT_APPROACH_LAG, \
  LIMIT_APPROACH_DECEL, LIMIT_APPROACH_MARGIN, approach_speed
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.common import Mode
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.speed_limit_assist import SpeedLimitAssist, \
  PRE_ACTIVE_GUARD_PERIOD, ACTIVE_STATES, CRUISE_BUTTON_CONFIRM_HOLD, DENY_WINDOW, DROP_GRACE_PERIOD
from openpilot.sunnypilot.selfdrive.selfdrived.button_state_tracker import ButtonStateTracker
from openpilot.sunnypilot.selfdrive.selfdrived.events import EventsSP
from openpilot.common.test import OpenpilotTestCase

ButtonEvent = car.CarState.ButtonEvent
ButtonType = car.CarState.ButtonEvent.Type

SpeedLimitAssistState = custom.LongitudinalPlanSP.SpeedLimit.AssistState
EventNameSP = custom.OnroadEventSP.EventName

ALL_STATES = tuple(SpeedLimitAssistState.schema.enumerants.values())

SPEED_LIMITS = {
  'residential': 25 * CV.MPH_TO_MS,  # 25 mph
  'city': 35 * CV.MPH_TO_MS,         # 35 mph
  'highway': 65 * CV.MPH_TO_MS,      # 65 mph
  'freeway': 80 * CV.MPH_TO_MS,      # 80 mph
}

DEFAULT_CAR = TOYOTA.TOYOTA_RAV4_TSS2


class TestSpeedLimitAssist(OpenpilotTestCase):
  car_name = DEFAULT_CAR

  def setup_method(self):
    self.params = Params()
    self.reset_custom_params()
    self.events_sp = EventsSP()
    CI = self._setup_platform(self.car_name)
    self.sla = SpeedLimitAssist(CI.CP, CI.CP_SP)
    self.sla.pre_active_timer = int(PRE_ACTIVE_GUARD_PERIOD[self.sla.pcm_op_long] / DT_MDL)
    self.pcm_long_max_set_speed = PCM_LONG_REQUIRED_MAX_SET_SPEED[self.sla.is_metric][1]  # use 80 MPH for now
    self.speed_conv = CV.MS_TO_KPH if self.sla.is_metric else CV.MS_TO_MPH

  def teardown_method(self):
    self.reset_state()

  def _setup_platform(self, car_name):
    CarInterface = interfaces[car_name]
    CP = CarInterface.get_non_essential_params(car_name)
    CP_SP = CarInterface.get_non_essential_params_sp(CP, car_name)
    CI = CarInterface(CP, CP_SP)
    CI.CP.openpilotLongitudinalControl = True  # always assume it's openpilot longitudinal
    sunnypilot_interfaces.setup_interfaces(CI, self.params)
    return CI

  def reset_custom_params(self):
    self.params.put("IsReleaseSpBranch", True, block=True)
    self.params.put("SpeedLimitMode", int(Mode.assist), block=True)
    self.params.put_bool("IsMetric", False, block=True)
    self.params.put("SpeedLimitOffsetType", 0, block=True)
    self.params.put("SpeedLimitValueOffset", 0, block=True)

  def reset_state(self):
    self.sla.state = SpeedLimitAssistState.disabled
    self.sla.frame = -1
    self.sla._speed_limit = 0.
    self.sla.speed_limit_prev = 0.
    self.sla._distance = 0.
    self.events_sp.clear()

  def initialize_active_state(self, initialize_v_cruise):
    self.sla.state = SpeedLimitAssistState.active
    self.sla.v_cruise_cluster = initialize_v_cruise
    self.sla.v_cruise_cluster_prev = initialize_v_cruise
    self.sla.prev_v_cruise_cluster_conv = round(initialize_v_cruise * self.speed_conv)

  def test_initial_state(self):
    assert self.sla.state == SpeedLimitAssistState.disabled
    assert not self.sla.is_enabled
    assert not self.sla.is_active
    assert V_CRUISE_UNSET == self.sla.get_v_target_from_control()

  @parameterized.expand([TESLA.TESLA_MODEL_Y], names=["car_name"])
  def test_disallowed_brands(self, car_name):
    """
      Speed Limit Assist is disabled for the following brands and conditions:
      - All Tesla and is a release branch;
      (Fork: Rivian is allowed, see set_speed_limit_assist_availability)
    """
    self.car_name = car_name
    self.openpilot_setup_method()  # rebuild the platform for this brand

    assert not self.sla.enabled

    # stay disallowed even when the param may have changed from somewhere else
    self.params.put("SpeedLimitMode", int(Mode.assist), block=True)
    for _ in range(int(PARAMS_UPDATE_PERIOD / DT_MDL)):
      self.sla.update(True, False, SPEED_LIMITS['city'], 0, SPEED_LIMITS['highway'], SPEED_LIMITS['city'],
                      SPEED_LIMITS['city'], True, 0, self.events_sp)
    assert not self.sla.enabled

  def test_disabled(self):
    self.params.put("SpeedLimitMode", int(Mode.off), block=True)
    for _ in range(int(10. / DT_MDL)):
      self.sla.update(True, False, SPEED_LIMITS['city'], 0, SPEED_LIMITS['highway'], SPEED_LIMITS['city'], SPEED_LIMITS['city'], True, 0, self.events_sp)
    assert self.sla.state == SpeedLimitAssistState.disabled

  def test_transition_disabled_to_preactive(self):
    for _ in range(int(3. / DT_MDL)):
      self.sla.update(True, False, SPEED_LIMITS['city'], 0, SPEED_LIMITS['highway'], SPEED_LIMITS['city'], SPEED_LIMITS['city'], True, 0, self.events_sp)
    assert self.sla.state == SpeedLimitAssistState.preActive
    assert self.sla.is_enabled and not self.sla.is_active

  def test_transition_disabled_to_pending_no_speed_limit_not_max_initial_set_speed(self):
    for _ in range(int(3. / DT_MDL)):
      self.sla.update(True, False, SPEED_LIMITS['highway'], 0, SPEED_LIMITS['city'], 0, 0, False, 0, self.events_sp)
    assert self.sla.state == SpeedLimitAssistState.pending
    assert self.sla.is_enabled and not self.sla.is_active

  def test_preactive_to_active_with_max_speed_confirmation(self):
    self.sla.state = SpeedLimitAssistState.preActive
    self.sla.update(True, False, SPEED_LIMITS['city'], 0, self.pcm_long_max_set_speed, SPEED_LIMITS['highway'],
                    SPEED_LIMITS['highway'], True, 0, self.events_sp)
    assert self.sla.state == SpeedLimitAssistState.active
    assert self.sla.is_enabled and self.sla.is_active
    assert self.sla.output_v_target == SPEED_LIMITS['highway']

  def test_preactive_timeout_to_inactive(self):
    self.sla.state = SpeedLimitAssistState.preActive
    self.sla.update(True, False, SPEED_LIMITS['city'], 0, SPEED_LIMITS['highway'], SPEED_LIMITS['city'], SPEED_LIMITS['city'], True, 0, self.events_sp)

    for _ in range(int(PRE_ACTIVE_GUARD_PERIOD[self.sla.pcm_op_long] / DT_MDL)):
      self.sla.update(True, False, SPEED_LIMITS['city'], 0, SPEED_LIMITS['highway'], SPEED_LIMITS['city'], SPEED_LIMITS['city'], True, 0, self.events_sp)
    assert self.sla.state == SpeedLimitAssistState.inactive

  def test_preactive_to_pending_no_speed_limit(self):
    self.sla.state = SpeedLimitAssistState.preActive
    self.sla.update(True, False, SPEED_LIMITS['highway'], 0, self.pcm_long_max_set_speed, 0, 0, False, 0, self.events_sp)
    assert self.sla.state == SpeedLimitAssistState.pending
    assert self.sla.is_enabled and not self.sla.is_active

  def test_pending_to_active_when_speed_limit_available(self):
    self.sla.state = SpeedLimitAssistState.pending
    self.sla.v_cruise_cluster_prev = self.pcm_long_max_set_speed
    self.sla.prev_v_cruise_cluster_conv = round(self.pcm_long_max_set_speed * self.speed_conv)

    self.sla.update(True, False, SPEED_LIMITS['highway'], 0, self.pcm_long_max_set_speed,
                    SPEED_LIMITS['highway'], SPEED_LIMITS['highway'], True, 0, self.events_sp)
    assert self.sla.state == SpeedLimitAssistState.active

  def test_pending_to_adapting_when_below_speed_limit(self):
    self.sla.state = SpeedLimitAssistState.pending
    self.sla.v_cruise_cluster_prev = self.pcm_long_max_set_speed
    self.sla.prev_v_cruise_cluster_conv = round(self.pcm_long_max_set_speed * self.speed_conv)

    self.sla.update(True, False, SPEED_LIMITS['highway'] + 5, 0, self.pcm_long_max_set_speed,
                    SPEED_LIMITS['highway'], SPEED_LIMITS['highway'], True, 0, self.events_sp)
    assert self.sla.state == SpeedLimitAssistState.adapting
    assert self.sla.is_enabled and self.sla.is_active

  def test_active_to_adapting_transition(self):
    self.initialize_active_state(self.pcm_long_max_set_speed)

    self.sla.update(True, False, SPEED_LIMITS['highway'] + 2, 0, self.pcm_long_max_set_speed, SPEED_LIMITS['highway'],
                    SPEED_LIMITS['highway'], True, 0, self.events_sp)
    assert self.sla.state == SpeedLimitAssistState.adapting

  def test_adapting_to_active_transition(self):
    self.sla.state = SpeedLimitAssistState.adapting
    self.sla.v_cruise_cluster_prev = self.pcm_long_max_set_speed
    self.sla.prev_v_cruise_cluster_conv = round(self.pcm_long_max_set_speed * self.speed_conv)

    self.sla.update(True, False, SPEED_LIMITS['city'], 0, self.pcm_long_max_set_speed, SPEED_LIMITS['highway'],
                    SPEED_LIMITS['highway'], True, 0, self.events_sp)
    assert self.sla.state == SpeedLimitAssistState.active

  def test_manual_cruise_change_detection(self):
    self.sla.state = SpeedLimitAssistState.active
    expected_cruise = SPEED_LIMITS['highway']
    self.sla.v_cruise_cluster_prev = expected_cruise

    different_cruise = SPEED_LIMITS['highway'] + 5
    self.sla.update(True, False, SPEED_LIMITS['city'], 0, different_cruise, SPEED_LIMITS['city'], SPEED_LIMITS['city'], True, 0, self.events_sp)
    assert self.sla.state == SpeedLimitAssistState.inactive

  # TODO-SP: test lower CST cases
  def test_rapid_speed_limit_changes(self):
    self.initialize_active_state(self.pcm_long_max_set_speed)
    speed_limits = [SPEED_LIMITS['highway'], SPEED_LIMITS['freeway']]

    for _, speed_limit in enumerate(speed_limits):
      self.sla.update(True, False, speed_limit, 0, self.pcm_long_max_set_speed, speed_limit, speed_limit, True, 0, self.events_sp)
    assert self.sla.state in ACTIVE_STATES

  def test_invalid_speed_limits_handling(self):
    self.initialize_active_state(self.pcm_long_max_set_speed)

    invalid_limits = [-10, 0, 200 * CV.MPH_TO_MS]

    for invalid_limit in invalid_limits:
      self.sla.update(True, False, SPEED_LIMITS['city'], 0, self.pcm_long_max_set_speed, invalid_limit, SPEED_LIMITS['city'], True, 0, self.events_sp)
      assert isinstance(self.sla.output_v_target, (int, float))
      assert self.sla.output_v_target == V_CRUISE_UNSET or self.sla.output_v_target > 0

  def test_stale_data_handling(self):
    self.initialize_active_state(self.pcm_long_max_set_speed)
    old_speed_limit = SPEED_LIMITS['city']

    self.sla.update(True, False, SPEED_LIMITS['city'], 0, self.pcm_long_max_set_speed, 0, old_speed_limit, True, 0, self.events_sp)
    assert self.sla.state in ACTIVE_STATES
    assert self.sla.output_v_target == old_speed_limit

  def test_distance_based_adapting(self):
    self.sla.state = SpeedLimitAssistState.adapting
    self.sla.v_cruise_cluster_prev = self.pcm_long_max_set_speed
    self.sla.prev_v_cruise_cluster_conv = round(self.pcm_long_max_set_speed * self.speed_conv)

    distance = 100.0
    current_speed = SPEED_LIMITS['freeway']
    target_speed = SPEED_LIMITS['highway']

    self.sla.update(True, False, current_speed, 0, self.pcm_long_max_set_speed, target_speed, target_speed, True, distance, self.events_sp)
    assert self.sla.state == SpeedLimitAssistState.adapting
    assert self.sla.output_v_target == target_speed  # TODO-SP: assert expected accel, need to enable self.acceleration_solutions

  def test_long_disengaged_to_disabled(self):
    self.initialize_active_state(self.pcm_long_max_set_speed)

    self.sla.update(False, False, SPEED_LIMITS['city'], 0, self.pcm_long_max_set_speed, SPEED_LIMITS['city'],
                    SPEED_LIMITS['city'], True, 0, self.events_sp)
    assert self.sla.state == SpeedLimitAssistState.disabled
    assert self.sla.output_v_target == V_CRUISE_UNSET

  def test_maintain_states_with_no_changes(self):
    """Test that states are maintained when no significant changes occur"""
    test_states = [
      SpeedLimitAssistState.preActive,
      SpeedLimitAssistState.pending,
      SpeedLimitAssistState.active,
      SpeedLimitAssistState.adapting
    ]

    for state in test_states:
      self.sla.state = state

      initial_state = state

      self.sla.update(True, False, SPEED_LIMITS['city'], 0, self.pcm_long_max_set_speed, SPEED_LIMITS['city'], SPEED_LIMITS['city'], True, 0, self.events_sp)

      assert self.sla.state in ALL_STATES  # Sanity check

      if initial_state == SpeedLimitAssistState.preActive:
        assert self.sla.state in [SpeedLimitAssistState.preActive, SpeedLimitAssistState.active]
      elif initial_state in ACTIVE_STATES:
        assert self.sla.state in ACTIVE_STATES


class TestButtonStateTrackerSLAIntegration(OpenpilotTestCase):

  def setup_method(self):

    self.tracker = ButtonStateTracker()
    self.params = Params()
    self.params.put("IsReleaseSpBranch", True, block=True)
    self.params.put("SpeedLimitMode", int(Mode.assist), block=True)
    self.params.put_bool("IsMetric", False, block=True)
    self.params.put("SpeedLimitOffsetType", 0, block=True)
    self.params.put("SpeedLimitValueOffset", 0, block=True)

    CarInterface = interfaces[DEFAULT_CAR]
    CP = CarInterface.get_non_essential_params(DEFAULT_CAR)
    CP.openpilotLongitudinalControl = True
    CP_SP = CarInterface.get_non_essential_params_sp(CP, DEFAULT_CAR)
    self.sla = SpeedLimitAssist(CP, CP_SP)

  def _make_cs(self, events=None) -> car.CarState:
    CS = car.CarState()
    CS.buttonEvents = events or []
    return CS

  def _run_ctrl_frames(self, frames: list[car.CarState]) -> None:
    for cs in frames:
      self.tracker.update(cs)

  def test_button_confirm_via_tracker(self) -> None:
    self._run_ctrl_frames([
      self._make_cs([ButtonEvent(type=ButtonType.accelCruise, pressed=True)]),
      self._make_cs(),
      self._make_cs([ButtonEvent(type=ButtonType.accelCruise, pressed=False)]),
      self._make_cs(),
      self._make_cs(),
    ])
    self.sla.update_buttons(self.tracker.release_toggle)
    assert self.sla._get_button_release(req_plus=True, req_minus=False)

  def test_rapid_press_release_between_polls(self) -> None:
    self.sla.update_buttons(self.tracker.release_toggle)

    self._run_ctrl_frames([
      self._make_cs([ButtonEvent(type=ButtonType.decelCruise, pressed=True)]),
      self._make_cs([ButtonEvent(type=ButtonType.decelCruise, pressed=False)]),
      self._make_cs(),
      self._make_cs(),
      self._make_cs(),
    ])
    self.sla.update_buttons(self.tracker.release_toggle)
    assert self.sla._get_button_release(req_plus=False, req_minus=True)

  def test_multiple_releases_between_polls(self) -> None:
    self.sla.update_buttons(self.tracker.release_toggle)

    self._run_ctrl_frames([
      self._make_cs([
        ButtonEvent(type=ButtonType.accelCruise, pressed=True),
        ButtonEvent(type=ButtonType.decelCruise, pressed=True),
      ]),
      self._make_cs([
        ButtonEvent(type=ButtonType.accelCruise, pressed=False),
        ButtonEvent(type=ButtonType.decelCruise, pressed=False),
      ]),
    ])
    self.sla.update_buttons(self.tracker.release_toggle)
    assert self.sla._get_button_release(req_plus=True, req_minus=False)
    assert self.sla._get_button_release(req_plus=False, req_minus=True)

  def test_no_false_positive_same_toggle(self) -> None:
    self.sla.update_buttons(self.tracker.release_toggle)
    self.sla.update_buttons(self.tracker.release_toggle)
    assert not self.sla._get_button_release(req_plus=True, req_minus=False)
    assert not self.sla._get_button_release(req_plus=False, req_minus=True)

  def test_button_confirm_expires(self) -> None:
    self._run_ctrl_frames([
      self._make_cs([ButtonEvent(type=ButtonType.accelCruise, pressed=True)]),
      self._make_cs([ButtonEvent(type=ButtonType.accelCruise, pressed=False)]),
    ])
    self.sla.update_buttons(self.tracker.release_toggle)
    time.sleep(CRUISE_BUTTON_CONFIRM_HOLD + 0.1)
    assert not self.sla._get_button_release(req_plus=True, req_minus=False)

  def test_sla_update_does_not_fake_releases(self) -> None:
    # A real release, consumed by the planner
    self._run_ctrl_frames([
      self._make_cs([ButtonEvent(type=ButtonType.accelCruise, pressed=True)]),
      self._make_cs([ButtonEvent(type=ButtonType.accelCruise, pressed=False)]),
    ])
    self.sla.update_buttons(self.tracker.release_toggle)
    assert self.sla._get_button_release(req_plus=True, req_minus=False)

    # Planner frames run between polls with no new button activity: no phantom release may appear
    events_sp = EventsSP()
    for _ in range(3):
      self.sla.update(True, False, SPEED_LIMITS['city'], 0, SPEED_LIMITS['highway'], SPEED_LIMITS['city'],
                      SPEED_LIMITS['city'], True, 0, events_sp)
      self.sla.update_buttons(self.tracker.release_toggle)
      assert not self.sla._get_button_release(req_plus=True, req_minus=False)
      assert not self.sla._get_button_release(req_plus=False, req_minus=True)


class TestSpeedLimitDenyRivian(OpenpilotTestCase):
  """Fork: a stalk-down tap (decelCruise release) shortly after a posted-limit change keeps the old limit."""

  def setup_method(self):
    self.tracker = ButtonStateTracker()
    self.params = Params()
    self.params.put("SpeedLimitMode", int(Mode.assist), block=True)
    self.params.put_bool("IsMetric", False, block=True)
    self.params.put("SpeedLimitOffsetType", 0, block=True)
    self.params.put("SpeedLimitValueOffset", 0, block=True)
    self.events_sp = EventsSP()

    CarInterface = interfaces[self.car_name]
    CP = CarInterface.get_non_essential_params(self.car_name)
    CP.openpilotLongitudinalControl = True
    CP_SP = CarInterface.get_non_essential_params_sp(CP, self.car_name)
    self.sla = SpeedLimitAssist(CP, CP_SP)
    self.sla.update_buttons(self.tracker.release_toggle)

  car_name = RIVIAN.RIVIAN_R1

  def _step(self, limit, frames=1, v_ego=None):
    v_ego = limit if v_ego is None else v_ego
    for _ in range(frames):
      self.sla.update(True, False, v_ego, 0, SPEED_LIMITS['freeway'], limit, limit, True, 0, self.events_sp)

  def _tap(self, button_type):
    for pressed in (True, False):
      self.tracker.update(car.CarState(buttonEvents=[ButtonEvent(type=button_type, pressed=pressed)]))
    self.sla.update_buttons(self.tracker.release_toggle)

  def _drive_at(self, limit):
    self._step(limit, frames=int(2 / DT_MDL))
    assert self.sla.is_enabled
    assert self.sla.output_v_target == limit

  def _event_names(self):
    return set(self.events_sp.names)

  def _step_events(self, limit, v_ego=None):
    self.events_sp.clear()
    self._step(limit, v_ego=v_ego)
    return self._event_names()

  def test_no_last_limit_alert_without_a_limit(self):
    # 12-20 drive: engaged before any limit was known, "Auto adjusting to last speed limit" showed, then 38 s with no limit
    seen = set()
    for _ in range(int(3 / DT_MDL)):
      self.events_sp.clear()
      self.sla.update(True, False, SPEED_LIMITS['city'], 0, SPEED_LIMITS['freeway'], 0, 0, False, 0, self.events_sp)
      seen |= self._event_names()
    assert self.sla.is_enabled and not self.sla.is_active  # waiting for a limit, silently
    assert EventNameSP.speedLimitPending not in seen

    for _ in range(int(2 / DT_MDL)):  # a limit comes: Assist takes it up, still without the "last limit" alert
      self.events_sp.clear()
      self._step(SPEED_LIMITS['city'])
      seen |= self._event_names()
    assert self.sla.is_enabled
    assert EventNameSP.speedLimitPending not in seen

  def test_lower_limit_waits_out_grace_period(self):
    self._drive_at(SPEED_LIMITS['highway'])
    self._step(SPEED_LIMITS['city'], frames=int((DROP_GRACE_PERIOD - 0.5) / DT_MDL), v_ego=SPEED_LIMITS['highway'])
    assert self.sla.speed_limit_pending
    assert self.sla.pending_limit == SPEED_LIMITS['city']
    assert self.sla.held_limit == SPEED_LIMITS['highway']
    assert 0 < self.sla.pending_time_left <= 0.5 + DT_MDL
    assert self.sla.output_v_target == SPEED_LIMITS['highway']

    self._step(SPEED_LIMITS['city'], frames=int(1 / DT_MDL), v_ego=SPEED_LIMITS['highway'])
    assert not self.sla.speed_limit_pending
    assert self.sla.held_limit == 0.
    assert self.sla.output_v_target == SPEED_LIMITS['city']

  def test_higher_limit_applies_at_once(self):
    self._drive_at(SPEED_LIMITS['city'])
    self._step(SPEED_LIMITS['highway'])
    assert not self.sla.speed_limit_pending
    assert self.sla.output_v_target == SPEED_LIMITS['highway']

  def test_tap_after_higher_limit_does_not_deny(self):
    # 12-22 drive: a stalk-down tap 7 s after 35 -> 45 mph denied the rise and slowed the truck to 38 mph on a 45 road
    self._drive_at(SPEED_LIMITS['city'])
    self._step(SPEED_LIMITS['highway'], frames=int(7 / DT_MDL))
    self._tap(ButtonType.decelCruise)
    names = self._step_events(SPEED_LIMITS['highway'])
    assert not self.sla.speed_limit_denied
    assert EventNameSP.speedLimitDenied not in names
    assert self.sla.held_limit == 0.
    assert self.sla.output_v_target == SPEED_LIMITS['highway']

  def test_first_limit_applies_at_once(self):
    self._step(0., frames=int(2 / DT_MDL), v_ego=SPEED_LIMITS['highway'])
    self._step(SPEED_LIMITS['city'], v_ego=SPEED_LIMITS['highway'])
    assert not self.sla.speed_limit_pending

  def test_lower_limit_already_under_applies_at_once(self):
    # 12-12 drive: "Speed limit 27 mph in 3 s, tap stalk down to keep 44 mph" while already under 27
    v_under = SPEED_LIMITS['city'] - 2 * CV.MPH_TO_MS
    self._drive_at(SPEED_LIMITS['highway'])
    self._step(SPEED_LIMITS['highway'], frames=int(2 / DT_MDL), v_ego=v_under)
    names = self._step_events(SPEED_LIMITS['city'], v_ego=v_under)
    assert not self.sla.speed_limit_pending
    assert EventNameSP.speedLimitDropPending not in names
    assert self.sla.output_v_target == SPEED_LIMITS['city']

    # speeding up after the change doesn't start a countdown late
    self._step(SPEED_LIMITS['city'], frames=int(1 / DT_MDL), v_ego=SPEED_LIMITS['highway'])
    assert not self.sla.speed_limit_pending
    assert self.sla.output_v_target == SPEED_LIMITS['city']

  def test_lower_limit_already_under_can_still_be_denied(self):
    v_under = SPEED_LIMITS['city'] - 2 * CV.MPH_TO_MS
    self._drive_at(SPEED_LIMITS['highway'])
    self._step(SPEED_LIMITS['highway'], frames=int(2 / DT_MDL), v_ego=v_under)
    self._step(SPEED_LIMITS['city'], frames=int(2 / DT_MDL), v_ego=v_under)
    self._tap(ButtonType.decelCruise)
    self._step(SPEED_LIMITS['city'], v_ego=v_under)
    assert self.sla.speed_limit_denied
    assert self.sla.output_v_target == SPEED_LIMITS['highway']

  def test_lower_limit_just_over_still_waits_out_grace(self):
    v_over = SPEED_LIMITS['city'] + 2 * CV.MPH_TO_MS
    self._drive_at(SPEED_LIMITS['highway'])
    self._step(SPEED_LIMITS['highway'], frames=int(2 / DT_MDL), v_ego=v_over)
    names = self._step_events(SPEED_LIMITS['city'], v_ego=v_over)
    assert self.sla.speed_limit_pending
    assert EventNameSP.speedLimitDropPending in names

  def test_flicker_back_cancels_pending_drop(self):
    self._drive_at(SPEED_LIMITS['highway'])
    self._step(SPEED_LIMITS['city'], frames=int(2 / DT_MDL), v_ego=SPEED_LIMITS['highway'])
    assert self.sla.speed_limit_pending
    self._step(SPEED_LIMITS['highway'], frames=int(10 / DT_MDL))
    assert not self.sla.speed_limit_pending
    assert self.sla.output_v_target == SPEED_LIMITS['highway']

  def test_second_drop_restarts_grace_from_driven_limit(self):
    self._drive_at(SPEED_LIMITS['highway'])
    self._step(SPEED_LIMITS['city'], frames=int(0.6 * DROP_GRACE_PERIOD / DT_MDL), v_ego=SPEED_LIMITS['highway'])
    self._step(SPEED_LIMITS['residential'], frames=int(0.6 * DROP_GRACE_PERIOD / DT_MDL), v_ego=SPEED_LIMITS['highway'])
    assert self.sla.speed_limit_pending
    assert self.sla.output_v_target == SPEED_LIMITS['highway']

  def test_deny_during_grace_never_slows(self):
    self._drive_at(SPEED_LIMITS['highway'])
    self._step(SPEED_LIMITS['city'], frames=int(2 / DT_MDL), v_ego=SPEED_LIMITS['highway'])
    self._tap(ButtonType.decelCruise)
    self._step(SPEED_LIMITS['city'], frames=int(30 / DT_MDL), v_ego=SPEED_LIMITS['highway'])
    assert self.sla.speed_limit_denied
    assert not self.sla.speed_limit_pending
    assert self.sla.held_limit == SPEED_LIMITS['highway']
    assert self.sla.output_v_target == SPEED_LIMITS['highway']

  def test_deny_after_grace_restores_previous_limit(self):
    self._drive_at(SPEED_LIMITS['highway'])
    self._step(SPEED_LIMITS['city'], frames=int((DROP_GRACE_PERIOD + 1) / DT_MDL), v_ego=SPEED_LIMITS['highway'])
    assert self.sla.output_v_target == SPEED_LIMITS['city']
    self._tap(ButtonType.decelCruise)
    self._step(SPEED_LIMITS['city'])
    assert self.sla.speed_limit_denied
    assert self.sla.output_v_target == SPEED_LIMITS['highway']

  def test_next_posted_limit_ends_deny(self):
    self._drive_at(SPEED_LIMITS['highway'])
    self._step(SPEED_LIMITS['city'], frames=5)
    self._tap(ButtonType.decelCruise)
    self._step(SPEED_LIMITS['city'])
    assert self.sla.output_v_target == SPEED_LIMITS['highway']

    self._step(SPEED_LIMITS['freeway'])
    assert not self.sla.speed_limit_denied
    assert self.sla.output_v_target == SPEED_LIMITS['freeway']

  def test_accel_undoes_deny(self):
    self._drive_at(SPEED_LIMITS['highway'])
    self._step(SPEED_LIMITS['city'], frames=5)
    self._tap(ButtonType.decelCruise)
    self._step(SPEED_LIMITS['city'])
    assert self.sla.speed_limit_denied

    self._tap(ButtonType.accelCruise)
    self._step(SPEED_LIMITS['city'], frames=int(DROP_GRACE_PERIOD / DT_MDL))
    assert not self.sla.speed_limit_denied
    assert self.sla.output_v_target == SPEED_LIMITS['city']

  def test_tap_after_window_does_nothing(self):
    self._drive_at(SPEED_LIMITS['highway'])
    self._step(SPEED_LIMITS['city'], frames=int((DENY_WINDOW + 1) / DT_MDL))
    self._tap(ButtonType.decelCruise)
    self._step(SPEED_LIMITS['city'])
    assert not self.sla.speed_limit_denied
    assert self.sla.output_v_target == SPEED_LIMITS['city']

  # Pin: a full stalk-down hold (setCruise) pins the current speed; a stalk-down tap clears it

  def _pin_at(self, limit, v_driver):
    self._drive_at(limit)
    self._step(limit, frames=int((DENY_WINDOW + 1) / DT_MDL), v_ego=v_driver)
    self._tap(ButtonType.setCruise)
    self._step(limit, v_ego=v_driver)

  def test_pin_above_a_stuck_limit(self):
    # leaving town onto an unmapped road: the town's 35 is held, the driver throttles to 65 and pins it
    v_driver = SPEED_LIMITS['highway']
    self._pin_at(SPEED_LIMITS['city'], v_driver)
    self._step(SPEED_LIMITS['city'], frames=int(60 / DT_MDL), v_ego=v_driver)
    assert self.sla.speed_kept and self.sla.pin_overrides
    assert abs(self.sla.output_v_target - v_driver) < 0.01

  def test_pin_below_a_limit_that_is_too_high(self):
    # the map says 65 on a road that's really 35: pin 35
    v_driver = SPEED_LIMITS['city']
    self._pin_at(SPEED_LIMITS['highway'], v_driver)
    assert abs(self.sla.output_v_target - v_driver) < 0.01

  def test_pin_caps_a_higher_next_limit(self):
    v_pin = 47 * CV.MPH_TO_MS
    self._pin_at(SPEED_LIMITS['city'], v_pin)
    self._step(SPEED_LIMITS['highway'], v_ego=v_pin)
    assert self.sla.speed_kept and not self.sla.pin_overrides
    assert abs(self.sla.output_v_target - v_pin) < 0.01

  def test_pin_lets_a_lower_next_limit_slow_the_truck(self):
    v_pin = SPEED_LIMITS['highway']
    self._pin_at(SPEED_LIMITS['city'], v_pin)
    self._step(SPEED_LIMITS['residential'], v_ego=v_pin)
    assert self.sla.speed_limit_pending  # the usual grace first
    assert abs(self.sla.output_v_target - v_pin) < 0.01
    self._step(SPEED_LIMITS['residential'], frames=int((DROP_GRACE_PERIOD + 0.5) / DT_MDL), v_ego=v_pin)
    assert self.sla.output_v_target == SPEED_LIMITS['residential']
    # back to the old limit later: the pin still caps it, it doesn't replace it again
    self._step(SPEED_LIMITS['city'], v_ego=SPEED_LIMITS['residential'])
    assert self.sla.output_v_target == SPEED_LIMITS['city']

  def test_tap_clears_the_pin(self):
    v_driver = SPEED_LIMITS['highway']
    self._pin_at(SPEED_LIMITS['city'], v_driver)
    self._tap(ButtonType.decelCruise)
    self._step(SPEED_LIMITS['city'], v_ego=v_driver)
    assert not self.sla.speed_kept
    assert self.sla.output_v_target == SPEED_LIMITS['city']

  def test_tap_without_a_pin_keeps_nothing(self):
    v_driver = 47 * CV.MPH_TO_MS
    self._drive_at(SPEED_LIMITS['city'])
    self._step(SPEED_LIMITS['city'], frames=int((DENY_WINDOW + 1) / DT_MDL), v_ego=v_driver)
    self._tap(ButtonType.decelCruise)
    self._step(SPEED_LIMITS['city'], v_ego=v_driver)
    assert not self.sla.speed_kept
    assert self.sla.output_v_target == SPEED_LIMITS['city']

  def test_pin_clears_on_disengage(self):
    v_driver = SPEED_LIMITS['highway']
    self._pin_at(SPEED_LIMITS['city'], v_driver)
    assert self.sla.speed_kept
    self.sla.update(False, False, v_driver, 0, SPEED_LIMITS['freeway'], SPEED_LIMITS['city'], SPEED_LIMITS['city'], True, 0,
                    self.events_sp)
    assert not self.sla.speed_kept

  def test_pin_below_min_speed_does_nothing(self):
    self._pin_at(SPEED_LIMITS['city'], 10 * CV.MPH_TO_MS)
    assert not self.sla.speed_kept

  def test_pin_event_once(self):
    v_driver = SPEED_LIMITS['highway']
    self._drive_at(SPEED_LIMITS['city'])
    self._step(SPEED_LIMITS['city'], frames=int((DENY_WINDOW + 1) / DT_MDL), v_ego=v_driver)
    self._tap(ButtonType.setCruise)
    names = self._step_events(SPEED_LIMITS['city'], v_ego=v_driver)
    assert EventNameSP.speedLimitSpeedKept in names
    assert EventNameSP.speedLimitActive not in names
    names = self._step_events(SPEED_LIMITS['city'], v_ego=v_driver)
    assert EventNameSP.speedLimitSpeedKept not in names
    self._tap(ButtonType.decelCruise)  # cleared: back to the limit, announced
    names = self._step_events(SPEED_LIMITS['city'], v_ego=v_driver)
    assert EventNameSP.speedLimitActive in names

  def test_tap_at_limit_keeps_nothing(self):
    self._drive_at(SPEED_LIMITS['city'])
    self._step(SPEED_LIMITS['city'], frames=int((DENY_WINDOW + 1) / DT_MDL))
    self._step(SPEED_LIMITS['city'], v_ego=SPEED_LIMITS['city'] + 0.3)  # under the 1 mph margin
    self._tap(ButtonType.decelCruise)
    self._step(SPEED_LIMITS['city'], v_ego=SPEED_LIMITS['city'] + 0.3)
    assert not self.sla.speed_kept
    assert self.sla.output_v_target == SPEED_LIMITS['city']

  def test_tap_below_min_speed_keeps_nothing(self):
    v_driver = 10 * CV.MPH_TO_MS  # under LIMIT_MIN_SPEED
    self._drive_at(SPEED_LIMITS['city'])
    self._step(SPEED_LIMITS['city'], frames=int((DENY_WINDOW + 1) / DT_MDL), v_ego=v_driver)
    self._tap(ButtonType.decelCruise)
    self._step(SPEED_LIMITS['city'], v_ego=v_driver)
    assert not self.sla.speed_kept
    assert self.sla.output_v_target == SPEED_LIMITS['city']

  def test_tap_soon_after_new_sign_still_denies(self):
    self._drive_at(SPEED_LIMITS['highway'])
    self._step(SPEED_LIMITS['city'], frames=int((DROP_GRACE_PERIOD + 1) / DT_MDL), v_ego=SPEED_LIMITS['highway'])
    self._tap(ButtonType.decelCruise)
    self._step(SPEED_LIMITS['city'], v_ego=SPEED_LIMITS['highway'])
    assert self.sla.speed_limit_denied
    assert not self.sla.speed_kept

  def test_events(self):
    self._drive_at(SPEED_LIMITS['highway'])
    names = self._step_events(SPEED_LIMITS['city'], v_ego=SPEED_LIMITS['highway'])
    assert EventNameSP.speedLimitDropPending in names
    assert EventNameSP.speedLimitActive not in names  # no "adjusting" chime for a limit that isn't applied yet

    self._tap(ButtonType.decelCruise)
    names = self._step_events(SPEED_LIMITS['city'], v_ego=SPEED_LIMITS['highway'])
    assert EventNameSP.speedLimitDenied in names
    assert EventNameSP.speedLimitDropPending not in names
    names = self._step_events(SPEED_LIMITS['city'], v_ego=SPEED_LIMITS['highway'])
    assert EventNameSP.speedLimitDenied not in names  # once, on the tap

  def test_no_repeat_alert_when_grace_ends(self):
    self._drive_at(SPEED_LIMITS['highway'])
    seen = set()
    for _ in range(int((DROP_GRACE_PERIOD + 1) / DT_MDL)):
      names = self._step_events(SPEED_LIMITS['city'], v_ego=SPEED_LIMITS['highway'])
      if EventNameSP.speedLimitActive in names:
        assert not self.sla.speed_limit_pending
      seen |= names
    assert EventNameSP.speedLimitDropPending in seen
    assert EventNameSP.speedLimitActive not in seen  # the countdown already told the driver
    assert self.sla.output_v_target == SPEED_LIMITS['city']

  def test_pending_drop_does_not_run_while_disengaged(self):
    self._drive_at(SPEED_LIMITS['highway'])
    self._step(SPEED_LIMITS['city'], frames=int(2 / DT_MDL), v_ego=SPEED_LIMITS['highway'])
    assert self.sla.speed_limit_pending
    for _ in range(int(10 / DT_MDL)):  # driver brakes, openpilot disengages
      self.sla.update(False, False, SPEED_LIMITS['highway'], 0, SPEED_LIMITS['freeway'], SPEED_LIMITS['city'],
                      SPEED_LIMITS['city'], True, 0, self.events_sp)
    assert not self.sla.speed_limit_pending
    self.events_sp.clear()
    self._step(SPEED_LIMITS['city'], frames=int(2 / DT_MDL), v_ego=SPEED_LIMITS['highway'])  # re-engage: no grace
    assert not self.sla.speed_limit_pending
    assert self.sla.output_v_target == SPEED_LIMITS['city']

  def test_stalk_set_speed_change_does_not_switch_assist_off(self):
    # a stalk-down tap bumps the (fallback) stalk set speed to the current speed; that must not read as the driver taking over
    self._drive_at(SPEED_LIMITS['highway'])
    self._step(SPEED_LIMITS['city'], frames=int(2 / DT_MDL), v_ego=SPEED_LIMITS['highway'])
    assert self.sla.speed_limit_pending
    for _ in range(3):
      self.sla.update(True, False, SPEED_LIMITS['highway'], 0, SPEED_LIMITS['freeway'] * 0.5, SPEED_LIMITS['city'],
                      SPEED_LIMITS['city'], True, 0, self.events_sp)
    assert self.sla.is_enabled
    self._tap(ButtonType.decelCruise)
    self._step(SPEED_LIMITS['city'], frames=int(1 / DT_MDL), v_ego=SPEED_LIMITS['highway'])
    assert self.sla.speed_limit_denied
    assert self.sla.output_v_target == SPEED_LIMITS['highway']

  def test_left_blinker_does_not_deny(self):
    self._drive_at(SPEED_LIMITS['highway'])
    self._step(SPEED_LIMITS['city'], frames=5)
    self._tap(ButtonType.leftBlinker)
    self._tap(ButtonType.unknown)
    self._step(SPEED_LIMITS['city'])
    assert not self.sla.speed_limit_denied

  def test_deny_is_rivian_only(self):
    """On other brands decelCruise confirms a lower limit, so it must not deny one."""
    self.car_name = DEFAULT_CAR
    self.openpilot_setup_method()
    self.sla.state = SpeedLimitAssistState.active
    self._step(SPEED_LIMITS['highway'], frames=5)
    self._step(SPEED_LIMITS['city'], frames=5)
    self._tap(ButtonType.decelCruise)
    self._step(SPEED_LIMITS['city'])
    assert not self.sla.speed_limit_denied

  # Approach: the resolver hands a lower map limit on early, with the distance to where it begins

  def _step_ahead(self, limit, distance, frames=1, v_ego=None):
    v_ego = limit if v_ego is None else v_ego
    for _ in range(frames):
      self.sla.update(True, False, v_ego, 0, SPEED_LIMITS['freeway'], limit, limit, True, distance, self.events_sp)

  def test_lower_limit_ahead_skips_grace_and_follows_the_curve(self):
    v_hwy, v_city = SPEED_LIMITS['highway'], SPEED_LIMITS['city']
    self._drive_at(v_hwy)
    distance = (v_hwy ** 2 - v_city ** 2) / (2. * LIMIT_APPROACH_DECEL) + v_hwy * LIMIT_APPROACH_LAG + LIMIT_APPROACH_MARGIN
    self._step_ahead(v_city, distance, v_ego=v_hwy)
    assert not self.sla.speed_limit_pending
    assert self.sla.approaching
    assert abs(self.sla.output_v_target - v_hwy) < 0.05  # curve starts at the current speed

    self._step_ahead(v_city, distance / 2., v_ego=v_hwy)
    assert v_city < self.sla.output_v_target < v_hwy
    assert self.sla.output_v_target == approach_speed(v_city, distance / 2., v_hwy)

    self._step_ahead(v_city, v_city * LIMIT_APPROACH_LAG + LIMIT_APPROACH_MARGIN, v_ego=v_city)
    assert self.sla.output_v_target == v_city

    self._step(v_city)  # the car reaches the new limit: no distance any more
    assert not self.sla.approaching
    assert self.sla.output_v_target == v_city

  def test_approach_never_raises_the_target(self):
    v_hwy, v_city = SPEED_LIMITS['highway'], SPEED_LIMITS['city']
    self._drive_at(v_hwy)
    self._step_ahead(v_city, 5000., v_ego=v_hwy + 5.)  # driving over the limit, sign far ahead
    assert self.sla.output_v_target == v_hwy

  def test_deny_during_approach_keeps_previous_limit(self):
    v_hwy, v_city = SPEED_LIMITS['highway'], SPEED_LIMITS['city']
    self._drive_at(v_hwy)
    self._step_ahead(v_city, 300., frames=int(2 / DT_MDL), v_ego=v_hwy)
    self._tap(ButtonType.decelCruise)
    self._step_ahead(v_city, 100., v_ego=v_hwy)
    assert self.sla.speed_limit_denied
    assert not self.sla.approaching
    assert self.sla.output_v_target == v_hwy

  def test_camera_drop_still_waits_out_grace(self):
    # a drop with no distance (a camera sign, or a map limit the car is already inside) keeps the grace period
    self._drive_at(SPEED_LIMITS['highway'])
    self._step_ahead(SPEED_LIMITS['city'], 0., v_ego=SPEED_LIMITS['highway'])
    assert self.sla.speed_limit_pending
    assert self.sla.output_v_target == SPEED_LIMITS['highway']
