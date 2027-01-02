from datetime import datetime, UTC

from openpilot.common.constants import CV
from openpilot.common.test import OpenpilotTestCase
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit import speed_limit_resolver
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.school_zone import in_school_hours, local_time
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.speed_limit_resolver import SpeedLimitResolver

DENVER = -105.06


def utc(*args) -> float:
  return datetime(*args, tzinfo=UTC).timestamp()


CHRISTMAS_EVENING = utc(2026, 12, 26, 2, 25)  # Friday 7:25 pm in Colorado
SCHOOL_MORNING = utc(2026, 12, 14, 15, 0)     # Monday 8:00 am in Colorado


class TestSchoolHours(OpenpilotTestCase):
  def test_weekdays_seven_to_five(self):
    monday = 14
    assert not in_school_hours(datetime(2026, 12, monday, 6, 59))
    assert in_school_hours(datetime(2026, 12, monday, 7, 0))
    assert in_school_hours(datetime(2026, 12, monday, 16, 59))
    assert not in_school_hours(datetime(2026, 12, monday, 17, 0))

  def test_never_on_weekends(self):
    assert not in_school_hours(datetime(2026, 12, 12, 10, 0))
    assert not in_school_hours(datetime(2026, 12, 13, 10, 0))

  def test_local_time_follows_daylight_saving(self):
    assert local_time(utc(2026, 12, 14, 15, 0), DENVER).hour == 8
    assert local_time(utc(2026, 7, 14, 15, 0), DENVER).hour == 9

  def test_unknown_longitude(self):
    assert local_time(SCHOOL_MORNING, 10.) is None


class TestSchoolZoneSigns(OpenpilotTestCase):
  def setup_method(self):
    self.resolver = SpeedLimitResolver(school_zone_hours=True)

  def _read(self, mocker, camera, road, now=CHRISTMAS_EVENING, longitude=DENVER) -> float:
    """The camera limit taken, in mph, for a camera reading on a road the map posts at `road` mph."""
    mocker.patch.object(speed_limit_resolver.time, 'time', return_value=now)
    sm = mocker.MagicMock()
    sm.recv_time = {self.resolver._gps_location_service: 1.}
    sm.__getitem__.return_value.speedLimit = camera * CV.MPH_TO_MS
    sm.__getitem__.return_value.longitude = longitude
    self.resolver._posted_map_limit = road * CV.MPH_TO_MS
    self.resolver._get_from_car_state(sm)
    return round(self.resolver.limit_solutions[speed_limit_resolver.SpeedLimitSource.car] * CV.MS_TO_MPH)

  def test_ignored_after_hours(self, mocker):
    assert self._read(mocker, 20, 35) == 0

  def test_obeyed_in_school_hours(self, mocker):
    assert self._read(mocker, 20, 35, now=SCHOOL_MORNING) == 20

  def test_other_limits_are_untouched(self, mocker):
    assert self._read(mocker, 25, 35) == 25

  def test_a_twenty_on_a_slow_road_is_obeyed(self, mocker):
    assert self._read(mocker, 20, 25) == 20

  def test_the_last_limit_stands_in_for_a_missing_map(self, mocker):
    self.resolver.speed_limit_last = 40 * CV.MPH_TO_MS
    assert self._read(mocker, 20, 0) == 0

  def test_obeyed_with_no_road_limit_at_all(self, mocker):
    assert self._read(mocker, 20, 0) == 20

  def test_a_held_reading_does_not_start_to_apply_later(self, mocker):
    assert self._read(mocker, 20, 35) == 0
    assert self._read(mocker, 20, 35, now=SCHOOL_MORNING) == 0

  def test_off_unless_asked_for(self, mocker):
    self.resolver = SpeedLimitResolver()
    assert self._read(mocker, 20, 35) == 20
