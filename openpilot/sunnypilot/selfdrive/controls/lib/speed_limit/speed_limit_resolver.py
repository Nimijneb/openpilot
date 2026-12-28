"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import math
import time
from collections import deque

import openpilot.cereal.messaging as messaging
from openpilot.cereal import custom
from openpilot.common.constants import CV
from openpilot.common.gps import get_gps_location_service
from openpilot.common.params import Params
from openpilot.common.realtime import DT_MDL
from openpilot.sunnypilot import PARAMS_UPDATE_PERIOD, get_sanitize_int_param
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit import LIMIT_MAX_MAP_DATA_AGE, approach_speed
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.common import Policy, OffsetType
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.custom_offset import load_increments, offset_for, table_limits
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.school_zone import in_school_hours, local_time

SpeedLimitSource = custom.LongitudinalPlanSP.SpeedLimit.Source

CAR_LIMIT_STALE_TIME = 30.  # s
# m/s. A lower limit ahead is handed on a little before its approach curve dips under the current speed, so Speed Limit
# Assist has it in hand when the slow-down starts. Until the curve reaches the current speed, the ceiling it gives is
# still above it, so handing it on early changes nothing about the speed.
LIMIT_AHEAD_HANDOFF_MARGIN = 1.
# Fork: with camera_over_map (Rivian, "map data first"), a sign the camera has just read that is lower than the map's limit
# wins over the map, e.g. a construction zone the map doesn't know about (12-12 drive: camera 65, map 75). It holds until
# the camera reads another value, or the map posts a different limit for CAMERA_OVERRIDE_MAP_CHANGE_TIME, long enough to
# ride out a brief match to the wrong road. A sign further under the map than CAMERA_OVER_MAP_MAX_DROP is ignored: it is
# more likely a ramp or side-road sign.
CAMERA_OVER_MAP_MAX_DROP = 20. * CV.MPH_TO_MS
CAMERA_OVERRIDE_MAP_CHANGE_TIME = 5.  # s
# Fork: the lowest limit a Rivian takes from the map or the camera, anything lower is treated as no limit. The map once
# handed on 4 mph on a 45 road and Speed Limit Assist brought the truck to a stop (12-13 drive). 5 mph (8 km/h) is low
# enough to keep real 10 mph signs; 5 itself is kept, and the margin absorbs unit rounding.
RIVIAN_MIN_LIMIT = 5. * CV.MPH_TO_MS - 0.1
# Fork (from GeoventurePilot): a Rivian camera reading under this fraction of the posted map limit is ignored, e.g. a sign
# for a parking lot or side road. Exactly half still counts. It stays ignored until the camera reads something else or
# the map agrees with it. Only the map is compared with, never an earlier camera reading, so an unmapped road still
# takes every sign. A sign already overriding the map is left to CAMERA_OVERRIDE_MAP_CHANGE_TIME.
RIVIAN_ADVISORY_RATIO = 0.5
# Fork (from GeoventurePilot): the last limit is let go after this much driving with no limit (no map limit and no camera
# reading either), so a stale one, e.g. a town limit carried onto an unmapped 60 road, stops capping the truck and the
# stalk's own set speed applies again. A camera reading still held (a long work zone) is a limit, so it never starts this
# count. A distance, not a time (AdventurePilot da7c02ae9): the old 10 s let go within about 300 m at highway speed, so a
# short map gap dropped the truck to the stalk speed; measured in distance it also never runs out while stopped.
RIVIAN_LIMIT_RELEASE_DISTANCE = 5000.  # m
# Fork: a turn onto another road lets the last limit go at once, ahead of RIVIAN_LIMIT_RELEASE_DISTANCE. The 5 km hold is
# for gaps in the map along one road; after a turn the old road's limit no longer applies (12-20 drive: a left turn into a
# side road lost the limit, and the truck sped up toward the old 49 mph target until the driver braked). A turn is the
# heading changing by TURN_ANGLE within TURN_WINDOW of driving: an intersection or a ramp loop does, a highway curve
# (radius 300 m and up, under 20 degrees per 100 m) does not. The map often still reports the old road for a few seconds
# after the turn, so a turn up to TURN_LOOKBACK before the limit stopped counts too.
TURN_ANGLE = math.radians(60.)
TURN_WINDOW = 100.  # m
TURN_LOOKBACK = 150.  # m
TURN_SAMPLE_DISTANCE = 5.  # m between the heading samples the window is measured over
# Fork: outside school hours (see school_zone.py) a Rivian ignores a camera 20 on a road posted 30 or more, going by the
# map's limit, else the last limit. With neither there is nothing to say it is a school zone, so it is taken.
SCHOOL_ZONE_LIMIT = 20. * CV.MPH_TO_MS
SCHOOL_ZONE_MIN_ROAD_LIMIT = 30. * CV.MPH_TO_MS
ALL_SOURCES = tuple(SpeedLimitSource.schema.enumerants.values())


class SpeedLimitResolver:
  limit_solutions: dict[custom.LongitudinalPlanSP.SpeedLimit.Source, float]
  distance_solutions: dict[custom.LongitudinalPlanSP.SpeedLimit.Source, float]
  v_ego: float
  speed_limit: float
  speed_limit_last: float
  speed_limit_final: float
  speed_limit_final_last: float
  distance: float
  source: custom.LongitudinalPlanSP.SpeedLimit.Source
  speed_limit_offset: float

  def __init__(self, camera_over_map: bool = False, min_limit: float = 0., advisory_ratio: float = 0.,
               limit_release_distance: float = 0., release_on_turn: bool = False, school_zone_hours: bool = False):
    self.params = Params()
    self.frame = -1
    self.camera_over_map = camera_over_map
    self.min_limit = min_limit  # m/s, limits below this are ignored
    self.advisory_ratio = advisory_ratio  # camera readings below this fraction of the map limit are ignored, 0 = off
    self.limit_release_distance = limit_release_distance  # m with no limit before the last one is let go, 0 = never
    self.release_on_turn = release_on_turn  # a turn lets the last limit go too, see TURN_ANGLE
    self.school_zone_hours = school_zone_hours  # a camera school zone 20 counts only in school hours
    self._school_zone_reading = 0.  # the camera reading last judged by the school zone rule
    self._school_zone_ignored = False
    self._no_limit_distance = 0.
    self._odometer = 0.  # m driven, for the turn window
    self._heading = 0.  # rad, integrated from the path curvature: only its changes matter
    self._heading_samples: deque[tuple[float, float]] = deque()  # (odometer, heading), the last TURN_WINDOW
    self._last_turn_odometer = -math.inf
    self._no_limit_start_odometer = 0.  # where the limit last stopped
    self._posted_map_limit = 0.  # the map's limit where the car is now, not one ahead
    self._ignored_car_limit = 0.  # the camera reading being ignored as too far under the map, 0 if none
    self._override_limit = 0.  # the camera limit overriding the map, 0 if none
    self._overridden_map_limit = 0.  # the map limit it was lower than
    self._map_changed_frames = 0  # frames in a row the map has posted some other limit

    self._gps_location_service = get_gps_location_service(self.params)
    self.limit_solutions = {}  # Store for speed limit solutions from different sources
    self.distance_solutions = {}  # Store for distance to current speed limit start for different sources

    self.policy = self.params.get("SpeedLimitPolicy", return_default=True)
    self.policy = get_sanitize_int_param(
      "SpeedLimitPolicy",
      Policy.min().value,
      Policy.max().value,
      self.params
    )
    self._policy_to_sources_map = {
      Policy.car_state_only: [SpeedLimitSource.car],
      Policy.map_data_only: [SpeedLimitSource.map],
      Policy.car_state_priority: [SpeedLimitSource.car, SpeedLimitSource.map],
      Policy.map_data_priority: [SpeedLimitSource.map, SpeedLimitSource.car],
      Policy.combined: [SpeedLimitSource.car, SpeedLimitSource.map],
    }
    self.source = SpeedLimitSource.none
    self._car_limit = 0.
    self._car_limit_frame = 0  # frame the car's limit last changed
    self._ahead_handed_on = 0.  # the lower limit ahead already handed on, kept until it changes or the car reaches it
    for source in ALL_SOURCES:
      self._reset_limit_sources(source)

    self.is_metric = self.params.get_bool("IsMetric")
    self.offset_type = get_sanitize_int_param(
      "SpeedLimitOffsetType",
      OffsetType.min().value,
      OffsetType.max().value,
      self.params
    )
    self.offset_value = self.params.get("SpeedLimitValueOffset", return_default=True)
    self.custom_offset_increments = load_increments(self.params, self.is_metric) if self.offset_type == OffsetType.custom else []

    self.speed_limit = 0.
    self.speed_limit_last = 0.
    self.speed_limit_final = 0.
    self.speed_limit_final_last = 0.
    self.speed_limit_offset = 0.

  def update_speed_limit_states(self) -> None:
    self.speed_limit_final = self.speed_limit + self.speed_limit_offset

    if self.speed_limit > 0.:
      self.speed_limit_last = self.speed_limit
      self.speed_limit_final_last = self.speed_limit_final
      self._no_limit_distance = 0.
      self._no_limit_start_odometer = self._odometer
    else:
      self._no_limit_distance += max(self.v_ego, 0.) * DT_MDL
      released_by_distance = self.limit_release_distance > 0. and self._no_limit_distance >= self.limit_release_distance
      if released_by_distance or self._turned_since_limit_stopped:
        self.speed_limit_last = 0.
        self.speed_limit_final_last = 0.

  def _update_heading(self, curvature: float) -> None:
    """Track the heading over the last TURN_WINDOW of driving and note where the last turn was."""
    step = max(self.v_ego, 0.) * DT_MDL
    self._odometer += step
    self._heading += curvature * step
    if not self._heading_samples or self._odometer - self._heading_samples[-1][0] >= TURN_SAMPLE_DISTANCE:
      self._heading_samples.append((self._odometer, self._heading))
    while self._heading_samples and self._odometer - self._heading_samples[0][0] > TURN_WINDOW:
      self._heading_samples.popleft()
    if any(abs(self._heading - heading) >= TURN_ANGLE for _, heading in self._heading_samples):
      # noted once, where it crossed TURN_ANGLE: the window starts over, so the samples from before the turn don't keep
      # moving the turn forward for another TURN_WINDOW, and TURN_LOOKBACK means what it says
      self._last_turn_odometer = self._odometer
      self._heading_samples.clear()
      self._heading_samples.append((self._odometer, self._heading))

  @property
  def _turned_since_limit_stopped(self) -> bool:
    return self.release_on_turn and self._last_turn_odometer >= self._no_limit_start_odometer - TURN_LOOKBACK

  @property
  def speed_limit_valid(self) -> bool:
    return self.speed_limit > 0.

  @property
  def speed_limit_last_valid(self) -> bool:
    return self.speed_limit_last > 0.

  def update_params(self):
    if self.frame % int(PARAMS_UPDATE_PERIOD / DT_MDL) == 0:
      self.policy = self.params.get("SpeedLimitPolicy", return_default=True)
      self.is_metric = self.params.get_bool("IsMetric")
      self.offset_type = self.params.get("SpeedLimitOffsetType", return_default=True)
      self.offset_value = self.params.get("SpeedLimitValueOffset", return_default=True)
      if self.offset_type == OffsetType.custom:
        self.custom_offset_increments = load_increments(self.params, self.is_metric)

  def _get_speed_limit_offset(self) -> float:
    if self.offset_type == OffsetType.off:
      return 0
    elif self.offset_type == OffsetType.fixed:
      return float(self.offset_value * (CV.KPH_TO_MS if self.is_metric else CV.MPH_TO_MS))
    elif self.offset_type == OffsetType.percentage:
      return float(self.offset_value * 0.01 * self.speed_limit)
    elif self.offset_type == OffsetType.custom:
      # AdventurePilot 41fc1dbe: a drive-at speed per common limit; rounded down by _rounded_down_offset like the others
      to_display = CV.MS_TO_KPH if self.is_metric else CV.MS_TO_MPH
      offset = offset_for(self.speed_limit * to_display, self.custom_offset_increments, table_limits(self.is_metric))
      return float(offset / to_display)
    else:
      raise NotImplementedError("Offset not supported")

  def _rounded_down_offset(self, offset: float) -> float:
    # The limit plus its offset lands on a whole mph (or km/h), rounded down: a 35 mph limit with a 10% offset holds 38,
    # not 38.5, so the speed held and the set speed chip agree on 38 (the alerts name the posted 35, like the sign).
    if offset == 0. or self.speed_limit <= 0.:
      return offset
    conv = CV.MS_TO_KPH if self.is_metric else CV.MS_TO_MPH
    final = math.floor((self.speed_limit + offset) * conv + 0.01) / conv
    return float(final - self.speed_limit)

  def _reset_limit_sources(self, source: custom.LongitudinalPlanSP.SpeedLimit.Source) -> None:
    self.limit_solutions[source] = 0.
    self.distance_solutions[source] = 0.

  def _usable(self, limit: float) -> float:
    """The limit, or 0 (none) if it is too low to believe."""
    return limit if limit >= self.min_limit else 0.

  def _is_far_under_map(self, car_limit: float) -> bool:
    """Whether the camera's reading is to be ignored (see RIVIAN_ADVISORY_RATIO)."""
    map_limit = self._posted_map_limit
    unit = CV.KPH_TO_MS if self.is_metric else CV.MPH_TO_MS
    map_agrees = map_limit > 0. and abs(map_limit - car_limit) < unit
    if car_limit <= 0. or map_agrees or abs(car_limit - self._override_limit) < 0.1:
      self._ignored_car_limit = 0.
    elif car_limit < self.advisory_ratio * map_limit - 0.01:
      self._ignored_car_limit = car_limit
    elif abs(car_limit - self._ignored_car_limit) > 0.1:
      self._ignored_car_limit = 0.
    return self._ignored_car_limit > 0.

  def _is_school_zone_after_hours(self, sm: messaging.SubMaster, car_limit: float) -> bool:
    """Whether the camera's reading is a school zone sign to ignore. Judged once, when the reading appears: the truck
    holds it long after the sign, and it must not start to apply just because school hours began."""
    if abs(car_limit - self._school_zone_reading) <= 0.1:
      return self._school_zone_ignored
    self._school_zone_reading = car_limit
    self._school_zone_ignored = False
    road_limit = self._posted_map_limit or self.speed_limit_last
    if abs(car_limit - SCHOOL_ZONE_LIMIT) <= 0.1 and road_limit >= SCHOOL_ZONE_MIN_ROAD_LIMIT - 0.1 and \
       getattr(sm, 'recv_time', {}).get(self._gps_location_service, 0.) > 0.:
      local = local_time(time.time(), sm[self._gps_location_service].longitude)  # noqa: TID251 (needs the wall clock)
      self._school_zone_ignored = local is not None and not in_school_hours(local)
    return self._school_zone_ignored

  def _get_from_car_state(self, sm: messaging.SubMaster) -> None:
    self._reset_limit_sources(SpeedLimitSource.car)
    car_limit = self._usable(sm['carStateSP'].speedLimit)
    ignored = self._is_far_under_map(car_limit)
    if self.school_zone_hours:
      ignored = self._is_school_zone_after_hours(sm, car_limit) or ignored
    self.limit_solutions[SpeedLimitSource.car] = 0. if ignored else car_limit
    if abs(self.limit_solutions[SpeedLimitSource.car] - self._car_limit) > 0.01:
      self._car_limit = self.limit_solutions[SpeedLimitSource.car]
      self._car_limit_frame = self.frame
    self.distance_solutions[SpeedLimitSource.car] = 0.

  def _get_from_map_data(self, sm: messaging.SubMaster) -> None:
    self._reset_limit_sources(SpeedLimitSource.map)
    self._posted_map_limit = 0.
    self._process_map_data(sm)

  def _gps_fix_age(self, sm: messaging.SubMaster) -> float:
    # How long ago the GPS fix arrived, on the same monotonic clock the SubMaster stamps it with. Upstream subtracted the
    # fix's calendar time (unixTimestampMillis) from time.monotonic(), a clock that counts from boot: the result was
    # hugely negative, so map data never looked stale and the distance travelled since the fix came out negative, which
    # made every limit ahead look far away and the slow-down for it never start.
    recv_time = getattr(sm, 'recv_time', {}).get(self._gps_location_service, 0.)
    if recv_time <= 0.:
      return float('inf')  # no fix received yet
    return max(0., time.monotonic() - recv_time)

  def _process_map_data(self, sm: messaging.SubMaster) -> None:
    map_data = sm['liveMapDataSP']

    gps_fix_age = self._gps_fix_age(sm)
    if gps_fix_age > LIMIT_MAX_MAP_DATA_AGE:
      return

    speed_limit = self._usable(map_data.speedLimit) if map_data.speedLimitValid else 0.
    next_speed_limit = self._usable(map_data.speedLimitAhead) if map_data.speedLimitAheadValid else 0.

    self._posted_map_limit = speed_limit
    self._calculate_map_data_limits(sm, speed_limit, next_speed_limit, gps_fix_age)

  def _final_limit(self, limit: float) -> float:
    """The speed a limit is driven at once its offset is added (as update() would add it, were it the current limit)."""
    current = self.speed_limit
    self.speed_limit = limit
    try:
      return limit + self._rounded_down_offset(self._get_speed_limit_offset())
    finally:
      self.speed_limit = current

  def _calculate_map_data_limits(self, sm: messaging.SubMaster, speed_limit: float, next_speed_limit: float,
                                 gps_fix_age: float = 0.) -> None:
    map_data = sm['liveMapDataSP']

    # mapd measures the distance from the position of the last fix; the car has moved on since then
    distance_since_fix = self.v_ego * gps_fix_age
    distance_to_speed_limit_ahead = max(0., map_data.speedLimitAheadDistance - distance_since_fix)

    self.limit_solutions[SpeedLimitSource.map] = speed_limit
    self.distance_solutions[SpeedLimitSource.map] = 0.

    # A lower limit ahead: hand it on, with the distance to where it starts, once slowing at LIMIT_APPROACH_DECEL (allowing
    # LIMIT_APPROACH_LAG for GPS, map and the car's response, and LIMIT_APPROACH_MARGIN for map error) is about to need the
    # car under its current speed. Speed Limit Assist then follows that curve down so the car reaches the new limit (plus
    # offset) where it begins, not after it.
    # Once handed on it stays handed on until the limit ahead changes or the car reaches it, so a lead that slows the car
    # faster than the curve doesn't flick it back and forth. A higher limit ahead is left alone: speeding up still waits
    # until the car is past the sign.
    is_lower_ahead = 0. < next_speed_limit and distance_to_speed_limit_ahead > 0. and \
                     (speed_limit <= 0. or next_speed_limit < speed_limit)
    if not is_lower_ahead or abs(next_speed_limit - self._ahead_handed_on) > 0.1:
      self._ahead_handed_on = 0.

    if is_lower_ahead and not self._ahead_handed_on:
      v_target = self._final_limit(next_speed_limit)
      if v_target < self.v_ego and approach_speed(v_target, distance_to_speed_limit_ahead, self.v_ego) <= \
         self.v_ego + LIMIT_AHEAD_HANDOFF_MARGIN:
        self._ahead_handed_on = next_speed_limit

    if self._ahead_handed_on:
      self.limit_solutions[SpeedLimitSource.map] = next_speed_limit
      self.distance_solutions[SpeedLimitSource.map] = distance_to_speed_limit_ahead

  def _get_source_solution_according_to_policy(self) -> custom.LongitudinalPlanSP.SpeedLimit.Source:
    sources_for_policy = self._policy_to_sources_map[Policy(self.policy)]

    if Policy(self.policy) != Policy.combined:
      # They are ordered in the order of preference, so we pick the first that's non-zero
      for source in sources_for_policy:
        if self.limit_solutions[source] > 0.:
          return source
      return SpeedLimitSource.none

    # a camera sign that hasn't changed for a long time may be stale (held across a merge or a long unsigned road):
    # when the map has a limit, trust the map over it
    car_age = (self.frame - self._car_limit_frame) * DT_MDL
    if car_age > CAR_LIMIT_STALE_TIME and self.limit_solutions[SpeedLimitSource.car] > 0. and self.limit_solutions[SpeedLimitSource.map] > 0.:
      return SpeedLimitSource.map

    sources_with_limits = [(s, limit) for s, limit in [(s, self.limit_solutions[s]) for s in sources_for_policy] if limit > 0.]
    if sources_with_limits:
      return min(sources_with_limits, key=lambda x: x[1])[0]

    return SpeedLimitSource.none

  def _camera_overrides_map(self) -> bool:
    """Whether a lower camera sign replaces the map's limit this frame (see CAMERA_OVER_MAP_MAX_DROP). A map limit
    lower than the camera's still applies, so this never makes the car faster than "map data first" would."""
    if not self.camera_over_map or Policy(self.policy) != Policy.map_data_priority:
      self._override_limit = 0.
      return False

    car_limit = self.limit_solutions[SpeedLimitSource.car]
    map_limit = self.limit_solutions[SpeedLimitSource.map]

    if self._override_limit:
      # no map limit at all is a gap in the lookup, not a change
      map_changed = map_limit > 0. and abs(map_limit - self._overridden_map_limit) > 0.1
      self._map_changed_frames = self._map_changed_frames + 1 if map_changed else 0
      if abs(car_limit - self._override_limit) > 0.1 or self._map_changed_frames * DT_MDL >= CAMERA_OVERRIDE_MAP_CHANGE_TIME:
        self._override_limit = 0.

    if not self._override_limit:
      # only a fresh sign can start one: the car holds the last sign long after passing it
      is_fresh = (self.frame - self._car_limit_frame) * DT_MDL <= CAR_LIMIT_STALE_TIME
      if is_fresh and 0. < car_limit < map_limit - 0.1 and map_limit - car_limit <= CAMERA_OVER_MAP_MAX_DROP + 0.1:
        self._override_limit, self._overridden_map_limit = car_limit, map_limit
        self._map_changed_frames = 0

    return self._override_limit > 0. and (map_limit <= 0. or self._override_limit < map_limit)

  def _resolve_limit_sources(self, sm: messaging.SubMaster) -> tuple[float, float, custom.LongitudinalPlanSP.SpeedLimit.Source]:
    """Get limit solutions from each data source"""
    self._get_from_map_data(sm)
    self._get_from_car_state(sm)  # after the map: the camera's reading is compared with it

    source = self._get_source_solution_according_to_policy()
    if self._camera_overrides_map():
      source = SpeedLimitSource.car
    speed_limit = self.limit_solutions[source] if source else 0.
    distance = self.distance_solutions[source] if source else 0.

    return speed_limit, distance, source

  def update(self, v_ego: float, sm: messaging.SubMaster, curvature: float = 0.) -> None:
    """curvature: the path the car is actually driving (1/m), for the turn release."""
    self.v_ego = v_ego
    self.update_params()
    self._update_heading(curvature)

    self.speed_limit, self.distance, self.source = self._resolve_limit_sources(sm)
    self.speed_limit_offset = self._rounded_down_offset(self._get_speed_limit_offset())

    self.update_speed_limit_states()

    self.frame += 1
