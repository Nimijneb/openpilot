"""The comma 4 Jetlink 'J' badge sits in the camera's bottom left corner and never overlaps what else is there.

The HUD is built without a window, so nothing is drawn: the badge's rect is checked against the other icons' rects,
and its fade against alerts and the left blind spot icon.
"""
from types import SimpleNamespace

import pytest

pytest.importorskip("raylib_nb")

import raylib_nb as rl

from openpilot.common.filter_simple import FirstOrderFilter
from openpilot.selfdrive.ui.mici.onroad import SIDE_PANEL_WIDTH
from openpilot.selfdrive.ui.mici.onroad.augmented_road_view import LEFT_COLUMN_WIDTH
from openpilot.selfdrive.ui.mici.onroad.hud_renderer import WHEEL_SIZE
from openpilot.selfdrive.ui.mici.onroad.navigation import PANEL_WIDTH
from openpilot.selfdrive.ui.sunnypilot.mici.onroad import hud_renderer as hud_mod
from openpilot.selfdrive.ui.sunnypilot.mici.onroad.hud_renderer import HudRendererSP
from openpilot.selfdrive.ui.ui_state import ChestnutState, ui_state

W, H = 536, 240
CAMERA = rl.Rectangle(SIDE_PANEL_WIDTH, 0, W - SIDE_PANEL_WIDTH, H)  # without navigation
CAMERA_NAV = rl.Rectangle(0, 0, W - PANEL_WIDTH, H)                  # with navigation, the panel on the right


def _hud(inset=0.0, alert=False, chestnut_alpha=0.0, blind_left=0.0):
  hud = HudRendererSP.__new__(HudRendererSP)
  hud._chip_inset = inset
  hud._can_draw_top_icons = not alert
  hud._chestnut_alpha_filter = FirstOrderFilter(chestnut_alpha, 0.1, 0.05)
  hud._jetlink_alpha_filter = FirstOrderFilter(1.0, 0.1, 0.05)
  hud.blind_spot_indicators = SimpleNamespace(_blind_spot_left_alpha_filter=SimpleNamespace(x=blind_left))
  return hud


def _overlap(a, b):
  return a.x < b.x + b.width and b.x < a.x + a.width and a.y < b.y + b.height and b.y < a.y + a.height


def _inside(a, b):
  return a.x >= b.x and a.y >= b.y and a.x + a.width <= b.x + b.width and a.y + a.height <= b.y + b.height


def _model_icon(cam):
  # hud_renderer._draw_model_source: 48 x 36 (61 wide in orange), 14 px in, 10 px off the bottom
  return rl.Rectangle(cam.x + 14, cam.y + cam.height - 10 - 36, 61, 36)


def _torque_bar_top(cam):
  # torque_bar.py: the bar's top at full torque is 26 + 56 px off the bottom, across most of the camera's width
  return rl.Rectangle(cam.x + cam.width * 0.15, cam.y + cam.height - 26 - 56, cam.width * 0.7, 26 + 56)


@pytest.fixture(autouse=True)
def jetlink(monkeypatch):
  monkeypatch.setattr(ui_state, "jetlink", SimpleNamespace(phase='active'), raising=False)
  monkeypatch.setattr(ui_state, "blindspot", True, raising=False)
  monkeypatch.setattr(ui_state, "chestnut_state", ChestnutState.ACTIVE, raising=False)
  monkeypatch.setattr(ui_state, "show_jetlink_badge", True, raising=False)


def test_bottom_left_corner_without_navigation():
  box = _hud().jetlink_badge_rect(CAMERA)
  assert (box.x, box.y, box.width) == (CAMERA.x + 8, H - 8 - WHEEL_SIZE, WHEEL_SIZE)
  assert _inside(box, CAMERA)
  assert box.x + box.width < CAMERA.x + CAMERA.width / 2 - 140, "left of the torque bar"
  # the confidence ball runs down the right edge: nowhere near
  assert box.x + box.width < CAMERA.x + CAMERA.width - 52


def test_moves_above_the_model_icon_while_it_shows():
  rest = _hud().jetlink_badge_rect(CAMERA)
  shown = _hud(chestnut_alpha=1.0).jetlink_badge_rect(CAMERA)
  assert _overlap(rest, _model_icon(CAMERA)), "the icon would cover it without the lift"
  assert not _overlap(shown, _model_icon(CAMERA))
  assert shown.y + shown.height <= _model_icon(CAMERA).y - 6
  assert _inside(shown, CAMERA)


def test_no_lift_once_the_model_icon_is_gone(monkeypatch):
  # the icon's fade stops updating when there is no icon, so a stale value must not keep the badge up
  monkeypatch.setattr(ui_state, "chestnut_state", ChestnutState.READY)
  assert _hud(chestnut_alpha=1.0).jetlink_badge_rect(CAMERA).y == H - 8 - WHEEL_SIZE


def test_with_navigation_clear_of_the_icon_column_and_torque_bar():
  box = _hud(inset=LEFT_COLUMN_WIDTH, chestnut_alpha=1.0).jetlink_badge_rect(CAMERA_NAV)
  column = rl.Rectangle(CAMERA_NAV.x, CAMERA_NAV.y, LEFT_COLUMN_WIDTH, H)
  assert not _overlap(box, column)
  assert not _overlap(box, _torque_bar_top(CAMERA_NAV))
  assert not _overlap(box, _model_icon(CAMERA_NAV))
  assert _inside(box, CAMERA_NAV)


@pytest.mark.parametrize("hud_kwargs", [dict(alert=True), dict(blind_left=1.0)], ids=["alert", "left blind spot"])
def test_fades_under_temporary_ui(hud_kwargs):
  hud = _hud(**hud_kwargs)
  alpha = 1.0
  for _ in range(100):
    alpha = hud._jetlink_alpha()
  assert alpha < 1e-2


def test_shows_otherwise_and_hides_without_jetlink(monkeypatch):
  hud = _hud()
  assert hud._jetlink_alpha() > 0.99
  monkeypatch.setattr(ui_state, "jetlink", None, raising=False)
  for _ in range(100):
    alpha = hud._jetlink_alpha()
  assert alpha < 1e-2


def test_draw_is_skipped_while_faded(monkeypatch):
  calls = []
  monkeypatch.setattr(hud_mod.rl, "draw_circle_v", lambda *a: calls.append(a))
  hud = _hud(alert=True)
  hud._jetlink_alpha_filter.x = 0.0
  hud._draw_jetlink_status(CAMERA)
  assert not calls


def test_hidden_when_the_badge_toggle_is_off(monkeypatch):
  hud = _hud()
  monkeypatch.setattr(ui_state, "show_jetlink_badge", False, raising=False)
  for _ in range(100):
    alpha = hud._jetlink_alpha()
  assert alpha < 1e-2
