"""
Copyright (c) 2026-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from types import SimpleNamespace

from opendbc.car.car_helpers import interfaces
from opendbc.car.rivian.values import CAR as RIVIAN
from openpilot.cereal import messaging
from openpilot.common.params import Params
from openpilot.sunnypilot.selfdrive.controls.lib.longitudinal_planner import LongitudinalPlannerSP


class _SM(dict):
  logMonoTime = {"modelV2": 1_000_000_000}

  def all_checks(self, **kwargs):
    return True


def _rivian_planner(long: bool):
  """Built through the real constructor: test_rivian_speed_limit_target builds the planner with object.__new__ and sets
  attributes by hand, which hid that update_targets read a self.CP_SP the constructor never kept (plannerd crashed with
  an AttributeError on every Rivian with openpilot long on)."""
  CI = interfaces[RIVIAN.RIVIAN_R1]
  CP = CI.get_non_essential_params(RIVIAN.RIVIAN_R1)
  CP_SP = CI.get_non_essential_params_sp(CP, RIVIAN.RIVIAN_R1)
  CP.openpilotLongitudinalControl = long
  mpc = SimpleNamespace(v_cruise_for_stop_gate=0.)
  planner = LongitudinalPlannerSP(CP, CP_SP, mpc)
  planner.mpc = mpc  # LongitudinalPlanner (the subclass) owns this
  return planner, CP, CP_SP


def test_constructor_keeps_cp_and_cp_sp():
  Params().put("SpeedLimitMode", 3)
  planner, CP, CP_SP = _rivian_planner(long=True)
  assert planner.CP is CP
  assert planner.CP_SP is CP_SP


def test_update_targets_runs_on_rivian_with_long():
  Params().put("SpeedLimitMode", 3)
  planner, _, _ = _rivian_planner(long=True)

  neutral = SimpleNamespace(output_v_target=255., output_a_target=0.)
  planner.scc = SimpleNamespace(update=lambda *a: None, vision=neutral, map=neutral, curve=neutral,
                                governor=SimpleNamespace(output_v_target=255., throttle_scale=lambda: 1.0))
  planner.resolver = SimpleNamespace(update=lambda *a: None, speed_limit=20., speed_limit_last=20., speed_limit_final_last=20.,
                                     speed_limit_valid=True, speed_limit_last_valid=True, distance=0.)

  car_state = messaging.new_message('carState').carState
  car_control = messaging.new_message('carControl').carControl
  car_control.enabled = True
  sm = _SM(carState=car_state, carControl=car_control, controlsState=messaging.new_message('controlsState').controlsState)

  v, _ = planner.update_targets(sm, 25., 0., 30.)
  assert v <= 30.
