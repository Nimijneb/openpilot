"""
Fork: the truck's camera reads a "20 when flashing" school zone sign as a plain 20 mph limit at any hour (12-25 drive:
five times on Christmas evening). It can't see whether the zone is in force, so the clock decides.
"""
from datetime import datetime
from zoneinfo import ZoneInfo

# The comma runs on UTC, so the local zone comes from the GPS longitude: the nearest 15 degrees. Zone borders wander a
# few degrees from that, which only moves the school hours by an hour near a border.
US_ZONES = {-5: "America/New_York", -6: "America/Chicago", -7: "America/Denver", -8: "America/Los_Angeles"}


SCHOOL_START_HOUR = 7   # weekdays, from 7:00
SCHOOL_END_HOUR = 17    # up to 5:00 pm


def local_time(utc_timestamp: float, longitude: float) -> datetime | None:
  """The local time at a US longitude, or None where the zone is unknown."""
  zone = US_ZONES.get(round(longitude / 15.))
  return datetime.fromtimestamp(utc_timestamp, ZoneInfo(zone)) if zone else None


def in_school_hours(local: datetime) -> bool:
  """Whether a school zone sign read at this local time should be obeyed."""
  return local.weekday() < 5 and SCHOOL_START_HOUR <= local.hour < SCHOOL_END_HOUR
