"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import math
import random
import time

from openpilot.common.parameterized import parameterized

from openpilot.cereal import custom
from openpilot.common.constants import CV
from openpilot.common.realtime import DT_MDL
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit import LIMIT_MAX_MAP_DATA_AGE, LIMIT_APPROACH_LAG, \
  LIMIT_APPROACH_DECEL, LIMIT_APPROACH_MARGIN

from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.speed_limit_resolver import SpeedLimitResolver, ALL_SOURCES, \
  RIVIAN_MIN_LIMIT, CAMERA_OVERRIDE_MAP_CHANGE_TIME, RIVIAN_ADVISORY_RATIO, \
  RIVIAN_LIMIT_RELEASE_DISTANCE, TURN_LOOKBACK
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


class TestCameraOverMap(OpenpilotTestCase):
  """On a Rivian with "map data first", a sign the camera has just read that is lower than the map's limit wins."""

  def setup_method(self):
    self.resolver = self._resolver(camera_over_map=True)

  def _resolver(self, **kwargs):
    resolver = SpeedLimitResolver(**kwargs)
    resolver.policy = Policy.map_data_priority
    resolver.offset_type = 0
    resolver.update_params = lambda: None
    return resolver

  def _drive(self, mocker, camera, map_limit, seconds=DT_MDL, resolver=None):
    """Runs the resolver with these limits in mph (0 is none) and returns the limit it resolved, in mph."""
    resolver = resolver or self.resolver
    values = {
      'carStateSP': create_mock({'speedLimit': camera * CV.MPH_TO_MS}, mocker),
      'liveMapDataSP': create_mock({
        'speedLimit': map_limit * CV.MPH_TO_MS, 'speedLimitValid': map_limit > 0,
        'speedLimitAhead': 0., 'speedLimitAheadValid': False, 'speedLimitAheadDistance': 0.,
      }, mocker),
      'gpsLocation': create_mock({}, mocker),
    }
    sm = mocker.MagicMock()
    sm.__getitem__.side_effect = lambda key: values[key]
    for _ in range(max(1, round(seconds / DT_MDL))):
      sm.recv_time = {'gpsLocation': time.monotonic()}
      resolver.update(30., sm)
    return round(resolver.speed_limit * CV.MS_TO_MPH)

  def test_zone_sign_read_during_a_map_gap_survives_the_map_returning(self, mocker):
    # the southbound entry on the 12-12 drive
    assert self._drive(mocker, 75, 75, 60.) == 75
    assert self._drive(mocker, 75, 0, 1.) == 75
    assert self._drive(mocker, 65, 0, 3.) == 65
    assert self._drive(mocker, 65, 75) == 65
    assert self.resolver.source == SpeedLimitSource.car

  def test_holds_for_the_whole_zone(self, mocker):
    self._drive(mocker, 75, 75, 60.)
    assert self._drive(mocker, 65, 75, 600.) == 65  # far longer than a sign stays fresh
    assert self._drive(mocker, 65, 0, 10.) == 65
    assert self._drive(mocker, 65, 75) == 65

  def test_the_next_sign_ends_it(self, mocker):
    self._drive(mocker, 65, 75)
    assert self._drive(mocker, 75, 75) == 75
    assert self.resolver.source == SpeedLimitSource.map

  def test_a_brief_wrong_map_match_does_not_end_it(self, mocker):
    self._drive(mocker, 65, 75, 60.)
    assert self._drive(mocker, 65, 45, 1.) == 45  # a lower map limit still applies
    assert self._drive(mocker, 65, 75) == 65

  def test_a_lasting_new_map_limit_ends_it(self, mocker):
    self._drive(mocker, 65, 75, 60.)
    assert self._drive(mocker, 65, 70, 4.) == 65
    assert self._drive(mocker, 65, 70, 2.) == 70

  def test_a_map_gap_restarts_the_count(self, mocker):
    self._drive(mocker, 65, 75, 60.)
    for _ in range(3):
      assert self._drive(mocker, 65, 70, 3.) == 65
      assert self._drive(mocker, 65, 0, 1.) == 65

  def test_a_sign_far_under_the_map_is_ignored(self, mocker):
    self._drive(mocker, 75, 75)
    assert self._drive(mocker, 45, 75) == 75

  def test_a_twenty_mph_drop_is_taken(self, mocker):
    self._drive(mocker, 75, 75)
    assert self._drive(mocker, 55, 75) == 55

  def test_a_stale_held_sign_does_not_override(self, mocker):
    self._drive(mocker, 65, 0, 31.)
    assert self._drive(mocker, 65, 75) == 75

  def test_never_raises_the_limit(self, mocker):
    assert self._drive(mocker, 75, 65) == 65

  def test_off_unless_asked_for(self, mocker):
    resolver = self._resolver()
    assert self._drive(mocker, 65, 75, resolver=resolver) == 75


def drive_frame(mocker, resolver, camera, map_limit, ahead=0, mph=33., curvature=0.):
  """One frame with these limits in mph (0 is none) at mph (33 by default) on a path of this curvature (1/m); returns the
  limit resolved, in mph."""
  values = {
    'carStateSP': create_mock({'speedLimit': camera * CV.MPH_TO_MS}, mocker),
    'liveMapDataSP': create_mock({
      'speedLimit': map_limit * CV.MPH_TO_MS, 'speedLimitValid': map_limit > 0,
      'speedLimitAhead': ahead * CV.MPH_TO_MS, 'speedLimitAheadValid': ahead > 0, 'speedLimitAheadDistance': 40.,
    }, mocker),
    'gpsLocation': create_mock({}, mocker),
  }
  sm = mocker.MagicMock()
  sm.recv_time = {'gpsLocation': time.monotonic()}
  sm.__getitem__.side_effect = lambda key: values[key]
  resolver.update(mph * CV.MPH_TO_MS, sm, curvature)
  return round(resolver.speed_limit * CV.MS_TO_MPH)


KPH = 1 / 3.6


class TestMinLimit(OpenpilotTestCase):
  """On a Rivian, a map or camera limit under 5 mph is treated as no limit."""

  def setup_method(self):
    self.resolver = SpeedLimitResolver(camera_over_map=True, min_limit=RIVIAN_MIN_LIMIT)
    self.resolver.policy = Policy.map_data_priority
    self.resolver.offset_type = 0
    self.resolver.update_params = lambda: None

  def _drive(self, mocker, camera, map_limit, ahead=0, resolver=None):
    return drive_frame(mocker, resolver or self.resolver, camera, map_limit, ahead)

  def test_a_tiny_limit_ahead_is_not_handed_on(self, mocker):
    assert self._drive(mocker, 0, 45, ahead=4) == 45
    assert self.resolver.distance == 0.

  def test_a_tiny_current_map_limit_falls_back_to_the_camera(self, mocker):
    assert self._drive(mocker, 35, 4) == 35
    assert self.resolver.source == SpeedLimitSource.car

  def test_a_tiny_camera_limit_is_ignored(self, mocker):
    assert self._drive(mocker, 4, 0) == 0

  def test_five_and_up_are_kept(self, mocker):
    for limit in (5, 10, 15):
      assert self._drive(mocker, limit, 0) == limit
      assert self._drive(mocker, 0, limit) == limit

  def test_the_12_13_drive(self, mocker):
    # map 45 with 4 ahead, then the lookup goes blank while the camera reads 15
    assert self._drive(mocker, 15, 45, ahead=4) == 45
    assert self._drive(mocker, 15, 0, ahead=4) == 15  # the camera's 15 still applies, the 4 never does

  def test_no_minimum_unless_asked_for(self, mocker):
    resolver = SpeedLimitResolver()
    resolver.policy = Policy.map_data_priority
    resolver.offset_type = 0
    resolver.update_params = lambda: None
    assert self._drive(mocker, 0, 4, resolver=resolver) == 4


class TestFarUnderMap(TestMinLimit):
  """On a Rivian, a camera reading under half the posted map limit is ignored."""

  def setup_method(self):
    TestMinLimit.openpilot_setup_method(self)  # OpenpilotTestCase renames setup_method, so super() can't reach it
    self.resolver.advisory_ratio = RIVIAN_ADVISORY_RATIO

  def test_the_12_13_drive(self, mocker):
    # a held camera 15 meets a map 45 with 4 ahead: the 15 stays ignored once the lookup goes blank
    assert self._drive(mocker, 15, 45, ahead=4) == 45
    assert self._drive(mocker, 15, 0, ahead=4) == 0

  def test_exactly_half_is_kept(self, mocker):
    assert self._drive(mocker, 15, 30) == 15
    assert self._drive(mocker, 15, 0) == 15

  def test_an_unmapped_road_takes_any_drop(self, mocker):
    assert self._drive(mocker, 55, 0) == 55
    assert self._drive(mocker, 25, 0) == 25

  def test_another_reading_ends_it(self, mocker):
    assert self._drive(mocker, 15, 45) == 45
    assert self._drive(mocker, 35, 0) == 35
    assert self._drive(mocker, 15, 0) == 15

  def test_a_cleared_reading_ends_it(self, mocker):
    assert self._drive(mocker, 15, 45) == 45
    assert self._drive(mocker, 0, 0) == 0
    assert self._drive(mocker, 15, 0) == 15

  def test_the_map_agreeing_ends_it(self, mocker):
    assert self._drive(mocker, 25, 55) == 55
    assert self._drive(mocker, 25, 25) == 25
    assert self._drive(mocker, 25, 0) == 25

  def test_a_brief_wrong_map_match_does_not_end_an_override(self, mocker):
    assert self._drive(mocker, 30, 45) == 30
    assert self._drive(mocker, 30, 75) == 30
    assert self._drive(mocker, 30, 45) == 30

  def test_a_lasting_higher_map_limit_does(self, mocker):
    assert self._drive(mocker, 30, 45) == 30
    for _ in range(int(CAMERA_OVERRIDE_MAP_CHANGE_TIME / DT_MDL) + 2):
      limit = self._drive(mocker, 30, 75)
    assert limit == 75
    assert self._drive(mocker, 30, 0) == 0

  def test_off_unless_asked_for(self, mocker):
    self.resolver.advisory_ratio = 0.
    assert self._drive(mocker, 15, 45) == 45  # too far under for the camera to override the map anyway
    assert self._drive(mocker, 15, 0) == 15


class TestFarUnderMap(TestMinLimit):
  """On a Rivian, a camera reading under half the posted map limit is ignored."""

  def setup_method(self):
    TestMinLimit.openpilot_setup_method(self)  # OpenpilotTestCase renames setup_method, so super() can't reach it
    self.resolver.advisory_ratio = RIVIAN_ADVISORY_RATIO

  def test_the_12_13_drive(self, mocker):
    # a held camera 15 meets a map 45 with 4 ahead: the 15 stays ignored once the lookup goes blank
    assert self._drive(mocker, 15, 45, ahead=4) == 45
    assert self._drive(mocker, 15, 0, ahead=4) == 0

  def test_exactly_half_is_kept(self, mocker):
    assert self._drive(mocker, 15, 30) == 15
    assert self._drive(mocker, 15, 0) == 15

  def test_an_unmapped_road_takes_any_drop(self, mocker):
    assert self._drive(mocker, 55, 0) == 55
    assert self._drive(mocker, 25, 0) == 25

  def test_another_reading_ends_it(self, mocker):
    assert self._drive(mocker, 15, 45) == 45
    assert self._drive(mocker, 35, 0) == 35
    assert self._drive(mocker, 15, 0) == 15

  def test_a_cleared_reading_ends_it(self, mocker):
    assert self._drive(mocker, 15, 45) == 45
    assert self._drive(mocker, 0, 0) == 0
    assert self._drive(mocker, 15, 0) == 15

  def test_the_map_agreeing_ends_it(self, mocker):
    assert self._drive(mocker, 25, 55) == 55
    assert self._drive(mocker, 25, 25) == 25
    assert self._drive(mocker, 25, 0) == 25

  def test_a_brief_wrong_map_match_does_not_end_an_override(self, mocker):
    assert self._drive(mocker, 30, 45) == 30
    assert self._drive(mocker, 30, 75) == 30
    assert self._drive(mocker, 30, 45) == 30

  def test_a_lasting_higher_map_limit_does(self, mocker):
    assert self._drive(mocker, 30, 45) == 30
    for _ in range(int(CAMERA_OVERRIDE_MAP_CHANGE_TIME / DT_MDL) + 2):
      limit = self._drive(mocker, 30, 75)
    assert limit == 75
    assert self._drive(mocker, 30, 0) == 0

  def test_off_unless_asked_for(self, mocker):
    self.resolver.advisory_ratio = 0.
    assert self._drive(mocker, 15, 45) == 45  # too far under for the camera to override the map anyway
    assert self._drive(mocker, 15, 0) == 15


def _frames(seconds):
  return int(seconds / DT_MDL)


class TestLimitRelease(OpenpilotTestCase):
  """On a Rivian, the last limit is let go after RIVIAN_LIMIT_RELEASE_DISTANCE of driving with nothing giving a limit."""

  HIGHWAY_MPH = 65.

  def setup_method(self):
    self.resolver = SpeedLimitResolver(camera_over_map=True, limit_release_distance=RIVIAN_LIMIT_RELEASE_DISTANCE)
    self.resolver.policy = Policy.map_data_priority
    self.resolver.offset_type = 2  # percentage
    self.resolver.offset_value = 10
    self.resolver.update_params = lambda: None

  def _hold(self, mocker, seconds, camera, map_limit, mph=HIGHWAY_MPH):
    for _ in range(_frames(seconds)):
      limit = drive_frame(mocker, self.resolver, camera, map_limit, mph=mph)
    return limit

  def _drive(self, mocker, meters, camera, map_limit, mph=HIGHWAY_MPH):
    return self._hold(mocker, meters / (mph * CV.MPH_TO_MS), camera, map_limit, mph=mph)

  def test_a_stale_limit_is_let_go(self, mocker):
    assert self._hold(mocker, 1, 0, 60) == 60
    assert self._drive(mocker, RIVIAN_LIMIT_RELEASE_DISTANCE - 100, 0, 0) == 0
    assert self.resolver.speed_limit_last_valid and self.resolver.speed_limit_final_last > 0.  # still held
    self._drive(mocker, 200, 0, 0)
    assert not self.resolver.speed_limit_last_valid and self.resolver.speed_limit_final_last == 0.

  def test_a_highway_map_gap_keeps_it(self, mocker):
    # AdventurePilot's tester drive: about 2.8 km with no limit on a 60-65 mph road; the old 10 s hold let go after ~300 m
    assert self._hold(mocker, 1, 0, 65) == 65
    self._drive(mocker, 2800, 0, 0)
    assert self.resolver.speed_limit_last_valid
    assert round(self.resolver.speed_limit_last * CV.MS_TO_MPH) == 65

  def test_the_hold_never_runs_out_while_stopped(self, mocker):
    assert self._hold(mocker, 1, 0, 45) == 45
    self._hold(mocker, 600, 0, 0, mph=0.)  # ten minutes at a light or in traffic
    assert self.resolver.speed_limit_last_valid

  def test_a_short_gap_keeps_it(self, mocker):
    assert self._hold(mocker, 1, 0, 60) == 60
    self._drive(mocker, 3000, 0, 0)
    assert self._hold(mocker, 1, 0, 60) == 60
    self._drive(mocker, 3000, 0, 0)  # the count started over when the limit came back
    assert self.resolver.speed_limit_last_valid

  def test_a_held_camera_reading_never_starts_the_count(self, mocker):
    # a long work zone: the camera's reading stays posted long after the sign, with the map blank
    assert self._hold(mocker, 1, 65, 0) == 65
    assert self._drive(mocker, 2 * RIVIAN_LIMIT_RELEASE_DISTANCE, 65, 0) == 65
    assert self.resolver.speed_limit_last_valid

  def test_a_work_zone_override_holds(self, mocker):
    assert self._hold(mocker, 1, 65, 75) == 65  # camera 65 under the map's 75
    assert self._drive(mocker, 2 * RIVIAN_LIMIT_RELEASE_DISTANCE, 65, 75) == 65
    assert self.resolver.speed_limit_last_valid

  def test_a_new_limit_applies_after_the_release(self, mocker):
    assert self._hold(mocker, 1, 0, 60) == 60
    self._drive(mocker, RIVIAN_LIMIT_RELEASE_DISTANCE + 100, 0, 0)
    assert not self.resolver.speed_limit_last_valid
    assert self._hold(mocker, 1, 0, 45) == 45
    assert self.resolver.speed_limit_last_valid
    assert round(self.resolver.speed_limit_final_last * CV.MS_TO_MPH) == 49  # 45 + 10%, rounded down

  def test_kept_forever_unless_asked_for(self, mocker):
    self.resolver.limit_release_distance = 0.
    assert self._hold(mocker, 1, 0, 60) == 60
    self._drive(mocker, 2 * RIVIAN_LIMIT_RELEASE_DISTANCE, 0, 0)
    assert self.resolver.speed_limit_last_valid



class TestTurnRelease(OpenpilotTestCase):
  """On a Rivian, a turn onto another road lets the last limit go, without waiting out RIVIAN_LIMIT_RELEASE_DISTANCE."""

  TOWN_MPH = 25.
  CORNER_RADIUS = 15.  # m, an intersection turn

  def setup_method(self):
    self.resolver = SpeedLimitResolver(camera_over_map=True, limit_release_distance=RIVIAN_LIMIT_RELEASE_DISTANCE,
                                       release_on_turn=True)
    self.resolver.policy = Policy.map_data_priority
    self.resolver.offset_type = 2  # percentage
    self.resolver.offset_value = 10
    self.resolver.update_params = lambda: None

  def _drive(self, mocker, meters, map_limit, mph=TOWN_MPH, curvature=0.):
    limit = 0
    for _ in range(int(meters / (mph * CV.MPH_TO_MS) / DT_MDL)):
      limit = drive_frame(mocker, self.resolver, 0, map_limit, mph=mph, curvature=curvature)
    return limit

  def _turn(self, mocker, map_limit, degrees=90., radius=CORNER_RADIUS, mph=12.):
    """A turn of this many degrees (left positive) at this radius."""
    return self._drive(mocker, math.radians(abs(degrees)) * radius, map_limit, mph=mph,
                       curvature=math.copysign(1. / radius, degrees))

  def test_a_turn_in_the_gap_lets_it_go(self, mocker):
    # 12-20 drive: the limit stopped, then a left turn into a side road; the truck sped up toward the old 49 mph target
    assert self._drive(mocker, 50, 45) == 45
    self._drive(mocker, 30, 0)
    assert self.resolver.speed_limit_last_valid
    self._turn(mocker, 0, degrees=90.)
    assert not self.resolver.speed_limit_last_valid and self.resolver.speed_limit_final_last == 0.

  def test_a_turn_just_before_the_limit_stops_counts(self, mocker):
    # the map often still gives the old road's limit for a few seconds after the turn
    assert self._drive(mocker, 50, 45) == 45
    self._turn(mocker, 45, degrees=-90.)  # a right turn
    assert self._drive(mocker, TURN_LOOKBACK - 50, 45) == 45  # a limit still posted: nothing is let go
    assert self.resolver.speed_limit_last_valid
    self._drive(mocker, 5, 0)
    assert not self.resolver.speed_limit_last_valid

  def test_an_older_turn_does_not(self, mocker):
    assert self._drive(mocker, 50, 45) == 45
    self._turn(mocker, 45)
    self._drive(mocker, TURN_LOOKBACK + 200, 45)  # the new road gave its own limit well after the turn
    self._drive(mocker, 500, 0)
    assert self.resolver.speed_limit_last_valid
    assert round(self.resolver.speed_limit_last * CV.MS_TO_MPH) == 45

  def test_a_highway_curve_keeps_it(self, mocker):
    # a long 90 degree sweeper at 400 m radius, all of it in a map gap
    assert self._drive(mocker, 100, 65, mph=65.) == 65
    self._turn(mocker, 0, degrees=90., radius=400., mph=65.)
    assert self.resolver.speed_limit_last_valid
    assert round(self.resolver.speed_limit_last * CV.MS_TO_MPH) == 65

  def test_lane_changes_and_wiggles_keep_it(self, mocker):
    assert self._drive(mocker, 100, 45, mph=45.) == 45
    for _ in range(6):  # left and right, a lane change each way, in the gap
      self._turn(mocker, 0, degrees=8., radius=200., mph=45.)
      self._turn(mocker, 0, degrees=-8., radius=200., mph=45.)
    assert self.resolver.speed_limit_last_valid

  def test_off_unless_asked_for(self, mocker):
    self.resolver.release_on_turn = False
    assert self._drive(mocker, 50, 45) == 45
    self._drive(mocker, 30, 0)
    self._turn(mocker, 0)
    assert self.resolver.speed_limit_last_valid

  def test_a_new_limit_after_the_turn_applies(self, mocker):
    assert self._drive(mocker, 50, 45) == 45
    self._drive(mocker, 30, 0)
    self._turn(mocker, 0)
    assert not self.resolver.speed_limit_last_valid
    assert self._drive(mocker, 20, 25) == 25
    assert round(self.resolver.speed_limit_final_last * CV.MS_TO_MPH) == 27  # 25 + 10%, rounded down


def approach_speed_distance(v_target, v_ego):
  """Distance ahead at which approach_speed() equals v_ego."""
  return (v_ego ** 2 - v_target ** 2) / (2. * LIMIT_APPROACH_DECEL) + v_ego * LIMIT_APPROACH_LAG + LIMIT_APPROACH_MARGIN


class TestCustomOffsetInResolver(OpenpilotTestCase):
  def test_custom_offset_applied_in_display_units(self, mocker):
    resolver = SpeedLimitResolver()
    resolver.policy = Policy.map_data_only
    resolver.is_metric = True
    resolver.offset_type = 3
    resolver.custom_offset_increments = [0.] * 4 + [6., 7., 8., 9., 10., 11., 12., 13., 14., 15.]  # 20-50 km/h: none, then +6 up
    resolver.frame = 1
    sm_mock = setup_sm_mock(mocker)
    sm_mock.recv_time = {'gpsLocation': time.monotonic() - 0.5, 'gpsLocationExternal': time.monotonic() - 0.5}
    lmd = sm_mock['liveMapDataSP']
    lmd.speedLimit, lmd.speedLimitValid = 80 * KPH, True
    resolver.update(20., sm_mock)
    assert math.isclose(resolver.speed_limit_final, 88 * KPH)
    lmd.speedLimit = 55 * KPH  # halfway between +0 at 50 and +6 at 60
    resolver.frame = 1
    resolver.update(20., sm_mock)
    assert math.isclose(resolver.speed_limit_final, 58 * KPH)
