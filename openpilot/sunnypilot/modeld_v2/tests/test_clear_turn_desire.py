"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from types import SimpleNamespace
from typing import cast

import numpy as np
from tinygrad.tensor import Tensor

from openpilot.common.test import OpenpilotTestCase
from openpilot.sunnypilot.modeld_v2.modeld import ModelState, clear_turn_desires


class TestClearTurnDesire(OpenpilotTestCase):
  def test_clears_only_turn_history(self):
    desire_q = Tensor(np.ones((100, 1, 8), np.float32)).contiguous().realize()
    img_q = Tensor(np.ones((10, 8), np.float32)).contiguous().realize()
    model = SimpleNamespace(constants=SimpleNamespace(DESIRE_LEN=8), adapter=SimpleNamespace(input_queues={'desire_q': desire_q, 'img_q': img_q}))
    ModelState.clear_turn_desire(cast(ModelState, model))
    history = desire_q.numpy()
    assert (history[..., 1:3] == 0).all()
    assert (history[..., [0, 3, 4, 5, 6, 7]] == 1).all()
    assert (img_q.numpy() == 1).all()


class _Cleared(ModelState):
  def __init__(self):  # no model loaded: only clear_turn_desire is used
    self.cleared = 0

  def clear_turn_desire(self) -> None:
    self.cleared += 1


class _JoinedWrapper:
  """Stands in for JetLink's joining model: it passes every other name on to the large model, which has no
  clear_turn_desire, so calling it on the wrapper raises AttributeError."""
  def __init__(self, large):
    self._large = large

  def __getattr__(self, name):
    return getattr(self._large, name)


class TestClearTurnDesires(OpenpilotTestCase):
  def test_jetlink_wrapper_is_skipped_and_small_model_cleared(self):
    small = _Cleared()
    joined = _JoinedWrapper(SimpleNamespace())
    with self.assertRaises(AttributeError):
      joined.clear_turn_desire()
    clear_turn_desires(joined, small)  # the end-of-turn call, with the wrapper driving
    assert small.cleared == 1

  def test_small_model_driving_is_cleared_once(self):
    small = _Cleared()
    clear_turn_desires(small, small)
    assert small.cleared == 1

  def test_local_big_and_small_both_cleared(self):
    big, small = _Cleared(), _Cleared()
    clear_turn_desires(big, small)
    assert (big.cleared, small.cleared) == (1, 1)

  def test_no_small_model(self):
    big = _Cleared()
    clear_turn_desires(big, None)
    assert big.cleared == 1
