"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import re
from pathlib import Path
from types import SimpleNamespace

import numpy as np
import pytest

from openpilot.cereal import log
from openpilot.selfdrive.modeld import modeld as stock_modeld
from openpilot.sunnypilot.modeld_v2.modeld import ModelState

ROOT = Path(__file__).resolve().parents[4]
FLOOR = re.compile(r"desired_curvature = model_output\['action'\]\[0, ?0\] / \(max\(([\d.]+), v_ego\)\)\*\*2")

ACTION_FLOOR = 2.5  # m/s


# stock modeld runs the default model and Jetlink's large one, modeld_v2 a model picked in the model manager
@pytest.mark.parametrize('path', ['openpilot/selfdrive/modeld/modeld.py', 'openpilot/sunnypilot/modeld_v2/modeld.py'])
def test_action_curvature_floor_is_the_chosen_one(path):
  """Both modeld paths take upstream's 2.5 (comma #39182, sunnypilot #2091) by choice since Dec 28 2026; we held 1.0
  from Nov 2026.

  A sync can move either one without a conflict, so a new floor has to be a choice: change it here with the reason.
  """
  assert FLOOR.findall((ROOT / path).read_text()) == [str(ACTION_FLOOR)]


def _stock(output, prev, v_ego):
  return stock_modeld.get_action_from_model(output, prev, 0.3, 0.3, v_ego, 0.0)


def _modeld_v2(output, prev, v_ego):
  state = SimpleNamespace(generation=12, LAT_SMOOTH_SECONDS=0.0, LONG_SMOOTH_SECONDS=0.3, MIN_LAT_CONTROL_SPEED=0.3,
                          PLANPLUS_CONTROL=1.0, mlsim=False, constants=None)
  return ModelState.get_action_from_model(state, output, prev, 0.3, 0.3, v_ego)


@pytest.mark.parametrize('action', [_stock, _modeld_v2])
@pytest.mark.parametrize('v_ego', [0.5, 1.0, 2.0, 2.5, 5.0, 20.0])
def test_curvature_is_reduced_only_below_the_floor(action, v_ego):
  lat_accel = 0.05  # the model's action is a lateral acceleration: curvature * v^2
  output = {'action': np.array([[lat_accel, 0.0]], dtype=np.float32)}
  prev = log.ModelDataV2.Action(desiredCurvature=0.0, desiredAcceleration=0.0)
  assert action(output, prev, v_ego).desiredCurvature == pytest.approx(lat_accel / max(ACTION_FLOOR, v_ego) ** 2, rel=1e-4)
