"""
Copyright (c) 2026-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import sys
import types
from types import SimpleNamespace

# Params loads a native lib built by scons; stub it before importing the planner.
_params = types.ModuleType('openpilot.common.params')


class _FakeParams:
  def __init__(self, *a, **k):
    pass

  def get(self, *a, **k):
    return None

  def get_bool(self, *a, **k):
    return False


_params.Params = _FakeParams
sys.modules.setdefault('openpilot.common.params', _params)

from opendbc.car import structs
from opendbc.sunnypilot.car.rivian.values import RivianFlagsSP
from openpilot.sunnypilot.selfdrive.controls.lib.longitudinal_planner import LongitudinalPlannerSP

from openpilot.cereal import custom

TargetSource = custom.LongitudinalPlanSP.LongitudinalPlanSource


def _planner(brand='rivian', long=True, harness=False):
  planner = object.__new__(LongitudinalPlannerSP)
  planner.CP = structs.CarParams(brand=brand, openpilotLongitudinalControl=long)
  planner.CP_SP = structs.CarParamsSP()
  from openpilot.sunnypilot.selfdrive.controls.lib.target_guard import TargetGuard
  planner.guard = TargetGuard()
  planner.cruise_speed_offset_ms = 0.0  # Live Learning Speed Correction off
  if harness:
    planner.CP_SP.flags |= RivianFlagsSP.LONGITUDINAL_HARNESS_UPGRADE.value
  planner.mpc = SimpleNamespace(v_cruise_for_stop_gate=0.)
  planner.events_sp = SimpleNamespace()

  planner.scc = SimpleNamespace(
    update=lambda *a: None,
    vision=SimpleNamespace(output_v_target=255., output_a_target=0.),
    map=SimpleNamespace(output_v_target=255., output_a_target=0.),
    curve=SimpleNamespace(output_v_target=255., output_a_target=0.),
    governor=SimpleNamespace(output_v_target=255., throttle_scale=lambda: 1.0),
  )
  planner.resolver = SimpleNamespace(
    update=lambda *a: None, speed_limit=0., speed_limit_last=0., speed_limit_final_last=0.,
    speed_limit_valid=False, speed_limit_last_valid=False, distance=0.,
  )
  planner.sla = SimpleNamespace(
    update=lambda *a: None, output_v_target=255., output_a_target=0., accept_request=False, _paused=False, assist_selected=True,
    confirm=False, speed_limit_pending=False, speed_kept=False,
  )
  return planner


def _run(planner, v_cruise, sla_target, has_limit, forced=False, override=False):
  planner.sla.output_v_target = sla_target
  planner.resolver.speed_limit_valid = has_limit
  planner.resolver.speed_limit_last_valid = has_limit
  car_state = SimpleNamespace(vCruiseCluster=0.)
  car_control = SimpleNamespace(enabled=True, longActive=True, cruiseControl=SimpleNamespace(override=override))
  controls_state = SimpleNamespace(curvature=0., forceDecel=forced)  # the speed limit resolver's turn check reads it

  class Messages:
    logMonoTime = {'modelV2': 1_000_000_000}
    def __getitem__(self, key):
      return {'carState': car_state, 'controlsState': controls_state}.get(key, car_control)

  sm = Messages()
  return planner.update_targets(sm, 25., 0., v_cruise)


def test_stock_harness_limit_becomes_target_even_when_lower_than_stalk():
  # Higher limit requires a fresh confirmation after the prompt stabilizes.
  planner = _planner()
  v, _ = _run(planner, 15.6, 18.8, True)
  assert planner.source == TargetSource.speedLimitAssist
  assert v == 15.6 and planner.guard.proposal == 18.8
  planner.guard.since -= 1
  assert _run(planner, 15.6, 18.8, True)[0] == 15.6
  planner.sla.accept_request = True
  assert _run(planner, 15.6, 18.8, True)[0] == 18.8


def test_stock_harness_limit_caps_above_set_speed():
  # Driving faster than the limit: SLA wins as before (the lower target).
  planner = _planner()
  v, _ = _run(planner, 30., 18.8, True)
  assert planner.source == TargetSource.speedLimitAssist
  assert v == 18.8


def test_stock_harness_no_limit_falls_back_to_stalk():
  planner = _planner()
  v, _ = _run(planner, 15.6, 255., False)
  assert planner.source == TargetSource.cruise
  assert v == 15.6


def test_curve_cap_still_wins_over_limit():
  planner = _planner()
  planner.scc.curve.output_v_target = 12.0
  v, _ = _run(planner, 15.6, 18.8, True)
  assert planner.source == TargetSource.curveSpeed
  assert v == 12.0


def test_harness_truck_keeps_stalk_set_speed():
  planner = _planner(harness=True)
  v, _ = _run(planner, 15.6, 18.8, True)
  assert planner.source == TargetSource.cruise
  assert v == 15.6


def test_non_rivian_unaffected():
  planner = _planner(brand='tesla', long=True)
  v, _ = _run(planner, 15.6, 18.8, True)
  assert planner.source == TargetSource.cruise
  assert v == 15.6


def test_maximum_cruise_speed_caps_the_limit_target():
  # Towing with Maximum Cruise Speed at 60 mph (~26.8 m/s): a 70 mph limit (~31.3 m/s) only brings the truck up to 60
  planner = _planner()
  planner.max_cruise_speed = 26.8
  v, _ = _run(planner, 30., 31.3, True)
  assert planner.source == TargetSource.speedLimitAssist
  assert v == 26.8
  assert planner.sla.output_v_target == 26.8  # what Assist reports, and the ADJUSTED box shows


def test_maximum_cruise_speed_leaves_a_lower_limit_alone():
  planner = _planner()
  planner.max_cruise_speed = 26.8
  v, _ = _run(planner, 26.8, 20.1, True)
  assert v == 20.1


def test_maximum_cruise_speed_leaves_no_limit_to_the_stalk():
  # Assist's no-limit value stays as it is, so the stalk speed (clamped car side) still applies
  planner = _planner()
  planner.max_cruise_speed = 26.8
  v, _ = _run(planner, 15.6, 255., False)
  assert planner.source == TargetSource.cruise
  assert v == 15.6


def test_losing_or_pausing_assist_cannot_raise_target():
  planner = _planner()
  assert _run(planner, 30., 18., True)[0] == 18.
  for paused in (True, False):
    planner.sla._paused = paused
    assert _run(planner, 30., 255., paused)[0] == 18.
    assert planner.guard.proposal == 30.


def test_fallback_is_also_bounded_after_correction():
  planner = _planner()
  planner.max_cruise_speed = 24.
  planner.cruise_speed_offset_ms = 1.
  assert _run(planner, 24., 255., False)[0] == 24.


def test_regular_cruise_without_assist_keeps_manual_control():
  planner = _planner()
  planner.sla.assist_selected = False
  assert _run(planner, 15., 255., False)[0] == 15.
  assert _run(planner, 19., 255., False)[0] == 19.


def test_new_rivian_brake_default_preserves_explicit_zero():
  from openpilot.sunnypilot.mads.helpers import read_steering_mode_param
  planner = _planner()
  planner.CP_SP.flags = RivianFlagsSP.ENHANCED_MADS.value
  for value, expected in [(None, 2), (0, 0), (1, 1), (2, 2)]:
    params = SimpleNamespace(get=lambda *args, v=value, **kw: v)
    assert read_steering_mode_param(planner.CP, planner.CP_SP, params) == expected


def test_guarded_stalk_drop_and_pin(monkeypatch):
  from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit import speed_limit_assist as module
  from opendbc.car.structs import car
  params = SimpleNamespace(get=lambda *a, **k: 3, get_bool=lambda *a, **k: False)
  monkeypatch.setattr(module, 'Params', lambda: params)
  planner = _planner()
  sla = module.SpeedLimitAssist(planner.CP, planner.CP_SP)
  sla.guarded = True
  events = SimpleNamespace(add=lambda event: None)

  def step(limit, count=1):
    for _ in range(count):
      sla.update(True, False, 24., 0., 30., limit, limit, True, 0., events)

  toggle = 0

  def tap(button):
    nonlocal toggle
    toggle ^= 1 << int(button)
    sla.update_buttons(toggle)

  buttons = car.CarState.ButtonEvent.Type
  step(30., 80)
  assert sla.is_enabled
  step(25., 15)
  tap(buttons.decelCruise)
  step(25., 60)
  assert not sla.speed_limit_denied and sla.output_v_target == 25.
  step(13., 20)
  assert sla.confirm
  tap(buttons.decelCruise)
  step(13.)
  assert not sla.accept_request and sla.output_v_target == 13.
  step(27., 25)
  tap(buttons.setCruise)
  step(27.)
  assert 23. < sla.kept_speed < 25.
  tap(buttons.decelCruise)
  step(27.)
  assert not sla.speed_kept and not sla.accept_request
  sla.invalidate_buttons()
  tap(buttons.decelCruise)
  step(27.)
  assert not sla.accept_request


def test_force_decel_and_override_invalidate_confirmation():
  planner = _planner()
  _run(planner, 18., 24., True)
  planner.guard.since -= 1
  _run(planner, 18., 24., True)
  assert planner.guard.ready
  planner.sla.accept_request = True
  assert _run(planner, 18., 24., True, override=True)[0] == 18.
  assert not planner.guard.ready
  assert _run(planner, 18., 24., True, forced=True)[0] == 0.
  assert _run(planner, 18., 24., True)[0] == 18.
