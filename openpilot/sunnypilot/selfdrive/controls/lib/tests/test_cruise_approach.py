"""The cruise ramp coming up to the set speed: it used to taper late and run 1 to 2.6 mph past (about 20 times on the 12-11 drive)."""
import pytest

from openpilot.common.constants import CV
from openpilot.common.realtime import DT_MDL
from openpilot.selfdrive.controls.lib.longitudinal_planner import get_cruise_accel

PLANT_LAG = 0.3  # s the truck takes to follow an accel request


def peak_overshoot_mph(v_cruise, gap, a0, lag=PLANT_LAG):
  v, a, a_cruise = v_cruise - gap, a0, a0
  peak = v
  for _ in range(int(30 / DT_MDL)):
    a_cruise = get_cruise_accel(v_cruise, v, a_cruise, a_cruise, DT_MDL, max_accel=2.0)
    a += (a_cruise - a) * DT_MDL / lag
    v += a * DT_MDL
    peak = max(peak, v)
  return (peak - v_cruise) * CV.MS_TO_MPH


@pytest.mark.parametrize("v_cruise_mph", [25., 38., 55., 75.])
@pytest.mark.parametrize("gap, a0", [(3., 0.5), (5., 1.5), (8., 2.0)])
def test_approach_does_not_overshoot(v_cruise_mph, gap, a0):
  assert peak_overshoot_mph(v_cruise_mph * CV.MPH_TO_MS, gap, a0) < 0.5


def test_still_accelerates_briskly_far_below():
  v_cruise = 38. * CV.MPH_TO_MS
  a = 2.0
  for _ in range(20):
    a = get_cruise_accel(v_cruise, v_cruise - 8., a, a, DT_MDL, max_accel=2.0)
  assert a == pytest.approx(2.0)
