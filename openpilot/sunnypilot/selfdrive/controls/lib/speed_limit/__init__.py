"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
LIMIT_ADAPT_ACC = -1.  # m/s^2 Ideal acceleration for the adapting (braking) phase when approaching speed limits.
LIMIT_MAX_MAP_DATA_AGE = 10.  # s Maximum time to hold to map data, then consider it invalid inside limits controllers.
# s. Slowing for a lower limit ahead starts this much earlier than the braking distance alone needs: the GPS fix and the map
# match trail the car by a few hundred ms, and the planner's cruise law (1 s smoothing, jerk limited) follows a falling
# ceiling about 1 s behind. Starting this far ahead puts the car at the new limit where it begins, not after it.
# Fork: shortened to GeoventurePilot's values (was 1.5 s, 0.7 m/s^2, 25 m). Their road test of 20 approaches with a longer
# 2 s + 35 m arrived 4 to 7 s early; they simulate +1.2 km/h at the sign with these, and +5.8 km/h if the real sign is
# 25 m before the map's change point. Not re-simulated or road tested here: watch for braking harder than before.
LIMIT_APPROACH_LAG = 1.0
# m/s^2. The braking curve Assist follows down to a lower limit ahead (their simulation peaks near 0.85 m/s^2 with this).
LIMIT_APPROACH_DECEL = 0.8
# m. Where the map puts a limit change was 2 to 27 m off the real sign on the devs' recorded drive: aim this far short of it.
LIMIT_APPROACH_MARGIN = 15.


def approach_speed(v_target: float, distance: float, v_ego: float, decel: float = LIMIT_APPROACH_DECEL) -> float:
  """The highest speed from which the car can still slow to v_target LIMIT_APPROACH_MARGIN metres short of `distance`,
  braking at `decel` m/s^2 after LIMIT_APPROACH_LAG at its current speed. Inside that it is v_target itself."""
  d = max(0., distance - LIMIT_APPROACH_MARGIN - v_ego * LIMIT_APPROACH_LAG)
  return float((v_target ** 2 + 2. * decel * d) ** 0.5)


# Speed Limit Assist constants
PCM_LONG_REQUIRED_MAX_SET_SPEED = {
  True: (33.3333, 36.1111),  # km/h, (120, 130)
  False: (31.2928, 35.7632),  # mph, (70, 80)
}

CONFIRM_SPEED_THRESHOLD = {
  True: 80,   # km/h
  False: 50,  # mph
}
