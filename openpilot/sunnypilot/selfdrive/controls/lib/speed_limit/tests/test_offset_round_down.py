import math

import pytest

from openpilot.common.constants import CV
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.common import OffsetType
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.speed_limit_resolver import SpeedLimitResolver
from openpilot.sunnypilot.selfdrive.selfdrived.events import _limit_str


def final_in_units(limit_units, offset_type, offset_value, metric):
  conv = CV.MS_TO_KPH if metric else CV.MS_TO_MPH
  r = SpeedLimitResolver()
  r.is_metric, r.offset_type, r.offset_value = metric, offset_type, offset_value
  r.speed_limit = limit_units / conv
  r.speed_limit_offset = r._rounded_down_offset(r._get_speed_limit_offset())
  r.update_speed_limit_states()
  return r.speed_limit_final * conv


@pytest.mark.parametrize("limit, pct, metric, want", [
  (35, 10, False, 38),   # 38.5 holds 38
  (45, 10, False, 49),   # 49.5 holds 49
  (25, 10, False, 27),   # 27.5 holds 27
  (40, 10, False, 44),   # exact stays exact
  (65, 5, False, 68),    # 68.25 holds 68
  (35, -10, False, 31),  # 31.5 holds 31
  (50, 10, True, 55),    # km/h
  (35, 0, False, 35),
])
def test_percentage_offset_rounds_down(limit, pct, metric, want):
  final = final_in_units(limit, OffsetType.percentage, pct, metric)
  assert final == pytest.approx(want, abs=1e-6)
  conv = CV.MS_TO_KPH if metric else CV.MS_TO_MPH
  assert _limit_str(final / conv, metric).startswith(f"{want} ")


def test_fixed_offset_unchanged():
  assert final_in_units(35, OffsetType.fixed, 5, False) == pytest.approx(40, abs=1e-6)


def test_display_rounds_down():
  assert _limit_str(38.5 * CV.MPH_TO_MS, False) == "38 mph"
  assert _limit_str(38.0 * CV.MPH_TO_MS, False) == "38 mph"
  assert _limit_str(37.999 * CV.MPH_TO_MS, False) == "38 mph"  # float noise on a whole number stays put
  assert math.floor(38.5 + 0.01) == 38
