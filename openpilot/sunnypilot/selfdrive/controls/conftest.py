import pytest

from openpilot.common.prefix import OpenpilotPrefix


@pytest.fixture(autouse=True)
def _own_params():
  """Each test gets its own params, so a toggle one test turns on (Set Speed Assist, Speed Limit Assist) can't change
  what the next one sees. Before, test_set_speed_assist left SetSpeedAssist on and five planner tests failed after it."""
  with OpenpilotPrefix():
    yield
