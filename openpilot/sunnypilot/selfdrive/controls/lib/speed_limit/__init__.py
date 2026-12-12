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
LIMIT_APPROACH_LAG = 1.5


def approach_speed(v_target: float, distance: float, v_ego: float, decel: float = -LIMIT_ADAPT_ACC) -> float:
  """The highest speed from which the car can still slow to v_target by `distance` metres ahead, braking at `decel` m/s^2
  after LIMIT_APPROACH_LAG at its current speed. At or inside the lag distance this is v_target itself."""
  d = max(0., distance - v_ego * LIMIT_APPROACH_LAG)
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
