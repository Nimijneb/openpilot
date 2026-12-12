"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import random
import time

from openpilot.common.parameterized import parameterized

from openpilot.cereal import custom
from openpilot.common.realtime import DT_MDL
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit import LIMIT_MAX_MAP_DATA_AGE, LIMIT_APPROACH_LAG, \
  LIMIT_APPROACH_DECEL, LIMIT_APPROACH_MARGIN

from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.speed_limit_resolver import SpeedLimitResolver, ALL_SOURCES
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.common import Policy
from openpilot.common.test import OpenpilotTestCase

SpeedLimitSource = custom.LongitudinalPlanSP.SpeedLimit.Source


def create_mock(properties, mocker):
  mock = mocker.MagicMock()
  for _property, value in properties.items():
    setattr(mock, _property, value)
  return mock


def setup_sm_mock(mocker):
  cruise_speed_limit = random.uniform(0, 120)
  live_map_data_limit = random.uniform(0, 120)

  car_state = create_mock({
    'gasPressed': False,
    'brakePressed': False,
    'standstill': False,
  }, mocker)
  car_state_sp = create_mock({
    'speedLimit': cruise_speed_limit,
  }, mocker)
  live_map_data = create_mock({
    'speedLimit': live_map_data_limit,
    'speedLimitValid': True,
    'speedLimitAhead': 0.,
    'speedLimitAheadValid': 0.,
    'speedLimitAheadDistance': 0.,
  }, mocker)
  gps_data = create_mock({
    'unixTimestampMillis': time.monotonic() * 1e3,  # not read any more: the fix's age comes from sm.recv_time
  }, mocker)
  sm_mock = mocker.MagicMock()
  sm_mock.recv_time = {'gpsLocation': time.monotonic()}
  sm_mock.__getitem__.side_effect = lambda key: {
    'carState': car_state,
    'liveMapDataSP': live_map_data,
    'carStateSP': car_state_sp,
    'gpsLocation': gps_data,
  }[key]
  return sm_mock


parametrized_policies = parameterized.expand(
  [
    (Policy.car_state_only, 'carStateSP', SpeedLimitSource.car),
    (Policy.car_state_priority, 'carStateSP', SpeedLimitSource.car),
    (Policy.map_data_only, 'liveMapDataSP', SpeedLimitSource.map),
    (Policy.map_data_priority, 'liveMapDataSP', SpeedLimitSource.map),
  ],
  names=["policy", "sm_key", "function_key"]
)


def resolver_class():
  return SpeedLimitResolver


class TestSpeedLimitResolverValidation(OpenpilotTestCase):

  @parameterized.expand(list(Policy), names=["policy"])
  def test_initial_state(self, resolver_class, policy):
    resolver = resolver_class()
    resolver.policy = policy
    for source in ALL_SOURCES:
      if source in resolver.limit_solutions:
        assert resolver.limit_solutions[source] == 0.
        assert resolver.distance_solutions[source] == 0.

  @parametrized_policies
  def test_resolver(self, resolver_class, policy, sm_key, function_key, mocker):
    resolver = resolver_class()
    resolver.policy = policy
    sm_mock = setup_sm_mock(mocker)
    source_speed_limit = sm_mock[sm_key].speedLimit

    # Assert the resolver
    resolver.update(source_speed_limit, sm_mock)
    assert resolver.speed_limit == source_speed_limit
    assert resolver.source == ALL_SOURCES[function_key]

  def test_resolver_combined(self, resolver_class, mocker):
    resolver = resolver_class()
    resolver.policy = Policy.combined
    sm_mock = setup_sm_mock(mocker)
    socket_to_source = {'carStateSP': SpeedLimitSource.car, 'liveMapDataSP': SpeedLimitSource.map}
    minimum_key, minimum_speed_limit = min(
      ((key, sm_mock[key].speedLimit) for key in
       socket_to_source.keys()), key=lambda x: x[1])

    # Assert the resolver
    resolver.update(minimum_speed_limit, sm_mock)
    assert resolver.speed_limit == minimum_speed_limit
    assert resolver.source == socket_to_source[minimum_key]

  def test_stale_car_limit_defers_to_map_in_combined(self, resolver_class, mocker):
    resolver = resolver_class()
    resolver.policy = Policy.combined
    resolver.update_params = lambda: None  # keep the policy set above
    sm_mock = setup_sm_mock(mocker)
    sm_mock['carStateSP'].speedLimit = 20.   # held camera sign, lower than the map
    sm_mock['liveMapDataSP'].speedLimit = 33.
    resolver.update(10., sm_mock)
    assert resolver.source == SpeedLimitSource.car and resolver.speed_limit == 20.   # fresh sign: lower of the two
    for _ in range(int(31 / DT_MDL)):
      resolver.update(10., sm_mock)
    assert resolver.source == SpeedLimitSource.map and resolver.speed_limit == 33.   # stale sign: trust the map
    sm_mock['carStateSP'].speedLimit = 25.   # a new sign is trusted again
    resolver.update(10., sm_mock)
    assert resolver.source == SpeedLimitSource.car and resolver.speed_limit == 25.

  @parametrized_policies
  def test_parser(self, resolver_class, policy, sm_key, function_key, mocker):
    resolver = resolver_class()
    resolver.policy = policy
    sm_mock = setup_sm_mock(mocker)
    source_speed_limit = sm_mock[sm_key].speedLimit

    # Assert the parsing
    resolver.update(source_speed_limit, sm_mock)
    assert resolver.limit_solutions[ALL_SOURCES[function_key]] == source_speed_limit
    assert resolver.distance_solutions[ALL_SOURCES[function_key]] == 0.

  @parameterized.expand(list(Policy), names=["policy"])
  def test_resolve_interaction_in_update(self, resolver_class, policy, mocker):
    v_ego = 50
    resolver = resolver_class()
    resolver.policy = policy

    sm_mock = setup_sm_mock(mocker)
    resolver.update(v_ego, sm_mock)

    # After resolution
    assert resolver.speed_limit is not None
    assert resolver.distance is not None
    assert resolver.source is not None

  @parameterized.expand(list(Policy), names=["policy"])
  def test_old_map_data_ignored(self, resolver_class, policy, mocker):
    resolver = resolver_class()
    resolver.policy = policy
    sm_mock = mocker.MagicMock()
    sm_mock.recv_time = {'gpsLocation': time.monotonic() - 2 * LIMIT_MAX_MAP_DATA_AGE}
    resolver._get_from_map_data(sm_mock)
    assert resolver.limit_solutions[SpeedLimitSource.map] == 0.
    assert resolver.distance_solutions[SpeedLimitSource.map] == 0.


class TestSpeedLimitAhead(OpenpilotTestCase):
  """A lower map limit ahead is handed on with its distance once the braking curve to it reaches the current speed."""

  def setup_method(self):
    self.resolver = SpeedLimitResolver()
    self.resolver.policy = Policy.map_data_only
    self.resolver.offset_type = 0
    self.resolver.update_params = lambda: None

  def _sm(self, mocker, limit, ahead, distance, fix_age=0.):
    live_map_data = create_mock({
      'speedLimit': limit, 'speedLimitValid': limit > 0.,
      'speedLimitAhead': ahead, 'speedLimitAheadValid': ahead > 0., 'speedLimitAheadDistance': distance,
    }, mocker)
    sm = mocker.MagicMock()
    sm.recv_time = {'gpsLocation': time.monotonic() - fix_age}
    sm.__getitem__.side_effect = lambda key: {
      'liveMapDataSP': live_map_data,
      'carStateSP': create_mock({'speedLimit': 0.}, mocker),
      'gpsLocation': create_mock({}, mocker),
    }[key]
    return sm

  def test_no_fix_ignores_map(self, mocker):
    sm = self._sm(mocker, 29., 0., 0.)
    sm.recv_time = {'gpsLocation': 0.}
    self.resolver.update(29., sm)
    assert self.resolver.speed_limit == 0.

  def test_handed_on_at_the_curve_not_before(self, mocker):
    v, ahead = 29., 15.6
    start = approach_speed_distance(ahead, v)
    self.resolver.update(v, self._sm(mocker, v, ahead, start + 100.))
    assert self.resolver.speed_limit == v and self.resolver.distance == 0.
    self.resolver.update(v, self._sm(mocker, v, ahead, start - 1.))
    assert self.resolver.speed_limit == ahead
    assert abs(self.resolver.distance - (start - 1.)) < 0.5  # less the few ms since the fix

  def test_distance_counts_travel_since_fix(self, mocker):
    v, ahead = 29., 15.6
    self.resolver.update(v, self._sm(mocker, v, ahead, 200., fix_age=1.))
    assert self.resolver.speed_limit == ahead
    assert abs(self.resolver.distance - (200. - v)) < 0.5  # 1 s at 29 m/s, give or take the test's own runtime

  def test_stays_handed_on_when_slowed_by_a_lead(self, mocker):
    v, ahead = 29., 15.6
    self.resolver.update(v, self._sm(mocker, v, ahead, 200.))
    assert self.resolver.speed_limit == ahead
    self.resolver.update(16., self._sm(mocker, v, ahead, 190.))  # a lead slowed the car far below the curve
    assert self.resolver.speed_limit == ahead

  def test_higher_limit_ahead_waits_for_the_sign(self, mocker):
    self.resolver.update(15.6, self._sm(mocker, 15.6, 29., 10.))
    assert self.resolver.speed_limit == 15.6 and self.resolver.distance == 0.


def approach_speed_distance(v_target, v_ego):
  """Distance ahead at which approach_speed() equals v_ego."""
  return (v_ego ** 2 - v_target ** 2) / (2. * LIMIT_APPROACH_DECEL) + v_ego * LIMIT_APPROACH_LAG + LIMIT_APPROACH_MARGIN
