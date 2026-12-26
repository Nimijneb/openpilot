import sys
import types

import numpy as np
import pytest

# long_mpc needs the compiled acados solver only to run the MPC, not for its constants
_SOLVER = "openpilot.selfdrive.controls.lib.longitudinal_mpc_lib.acados_ocp_solver_pyx"
if _SOLVER not in sys.modules:
  try:
    __import__(_SOLVER)
  except ImportError:
    sys.modules[_SOLVER] = types.SimpleNamespace(AcadosOcpSolverCython=None)  # type: ignore[assignment]

from openpilot.common.constants import CV
from openpilot.selfdrive.controls.lib.longitudinal_mpc_lib.long_mpc import STOP_DISTANCE
from openpilot.sunnypilot.selfdrive.controls.lib import follow_buffer
from openpilot.sunnypilot.selfdrive.controls.lib.follow_buffer import FollowBuffer


@pytest.fixture
def buffer(monkeypatch):
  def make(enabled):
    class _Params:
      def get_bool(self, key):
        assert key == "FollowBufferReduced"
        return enabled
    monkeypatch.setattr(follow_buffer, "Params", _Params)
    return FollowBuffer()
  return make


def kept(fb, mph):
  """The buffer the MPC ends up keeping at this planned speed."""
  return STOP_DISTANCE - fb.update(np.array([mph * CV.MPH_TO_MS]))[0]


def test_off_keeps_the_full_buffer(buffer):
  fb = buffer(False)
  assert np.all(fb.update(np.linspace(0., 35., 33)) == 0.)


@pytest.mark.parametrize("mph, gap", [(0., 3.), (10., 3.), (25., 3.), (35., 1.5), (45., 0.), (75., 0.)])
def test_on_fades_from_3_m_at_stops_to_0_by_45_mph(buffer, mph, gap):
  assert kept(buffer(True), mph) == pytest.approx(gap)


def test_never_adds_distance(buffer):
  removed = buffer(True).update(np.linspace(0., 40., 81))
  assert np.all(removed >= STOP_DISTANCE - 3.) and np.all(removed <= STOP_DISTANCE)
