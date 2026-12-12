"""The set speed chip shows the speed limit assist target rounded down, the same way the speed limit alerts do."""
from types import SimpleNamespace

import pytest

pytest.importorskip("raylib_nb")

from openpilot.common.constants import CV
from openpilot.selfdrive.ui.mici.onroad.hud_renderer import HudRenderer, KM_TO_MILE
from openpilot.selfdrive.ui.ui_state import ui_state
from openpilot.sunnypilot.selfdrive.selfdrived.events import _limit_str


class FakeSM:
  def __init__(self, v_target):
    self.plan = SimpleNamespace(speedLimit=SimpleNamespace(assist=SimpleNamespace(enabled=True, vTarget=v_target)))

  def __getitem__(self, key):
    assert key == 'longitudinalPlanSP'
    return self.plan


@pytest.mark.parametrize("mph, want", [(38.5, 38), (38.0, 38), (49.5, 49), (41.6, 41)])
def test_chip_matches_alert_imperial(monkeypatch, mph, want):
  monkeypatch.setattr(ui_state, "CP", SimpleNamespace(brand='rivian', openpilotLongitudinalControl=True))
  monkeypatch.setattr(ui_state, "CP_SP", SimpleNamespace(flags=0))
  monkeypatch.setattr(ui_state, "sm", FakeSM(mph * CV.MPH_TO_MS))
  monkeypatch.setattr(ui_state, "is_metric", False)
  kph = HudRenderer._displayed_set_speed(64.0)
  assert round(kph * KM_TO_MILE) == want  # what the chip draws
  assert _limit_str(mph * CV.MPH_TO_MS, False) == f"{want} mph"


def test_chip_matches_alert_metric(monkeypatch):
  monkeypatch.setattr(ui_state, "CP", SimpleNamespace(brand='rivian', openpilotLongitudinalControl=True))
  monkeypatch.setattr(ui_state, "CP_SP", SimpleNamespace(flags=0))
  monkeypatch.setattr(ui_state, "sm", FakeSM(55.5 / 3.6))
  monkeypatch.setattr(ui_state, "is_metric", True)
  assert round(HudRenderer._displayed_set_speed(64.0)) == 55
  assert _limit_str(55.5 / 3.6, True) == "55 km/h"


def test_cluster_set_speed_untouched(monkeypatch):
  # a set speed that isn't the assist target keeps the usual rounding: 64 kph still reads 40 mph
  monkeypatch.setattr(ui_state, "CP", SimpleNamespace(brand='toyota', openpilotLongitudinalControl=True))
  assert HudRenderer._displayed_set_speed(64.0) == 64.0
