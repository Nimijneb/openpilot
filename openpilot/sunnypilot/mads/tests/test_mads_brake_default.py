"""The brake preference of a new install: disengage on a Rivian, the shared default elsewhere. A saved choice is kept."""
import pytest

from opendbc.car import structs
from opendbc.sunnypilot.car.rivian.values import RivianFlagsSP
from openpilot.sunnypilot.mads.helpers import MadsSteeringModeOnBrake, read_steering_mode_param, set_car_specific_params

KEY = "MadsSteeringMode"


class FakeParams:
  def __init__(self, saved):
    self.values = {} if saved is None else {KEY: saved}

  def get(self, key, return_default=False):
    default = {KEY: MadsSteeringModeOnBrake.REMAIN_ACTIVE}.get(key) if return_default else None
    return self.values.get(key, default)

  def get_bool(self, key):
    return bool(self.values.get(key))

  def put(self, key, value, block=False):
    self.values[key] = value

  put_bool = put

  def remove(self, key):
    self.values.pop(key, None)


def _start(brand, saved, enhanced=True):
  CP, CP_SP = structs.CarParams(brand=brand), structs.CarParamsSP()
  if brand == "rivian" and enhanced:
    CP_SP.flags |= RivianFlagsSP.ENHANCED_MADS.value
  params = FakeParams(saved)
  before = read_steering_mode_param(CP, CP_SP, params)  # card reads it before it seeds the setting
  set_car_specific_params(CP, CP_SP, params)
  assert params.get(KEY) is None or read_steering_mode_param(CP, CP_SP, params) == before
  return before, params.get(KEY)


def test_unset_on_a_rivian_disengages():
  assert _start("rivian", None) == (MadsSteeringModeOnBrake.DISENGAGE, MadsSteeringModeOnBrake.DISENGAGE)


@pytest.mark.parametrize("saved", [MadsSteeringModeOnBrake.REMAIN_ACTIVE, MadsSteeringModeOnBrake.PAUSE, MadsSteeringModeOnBrake.DISENGAGE])
def test_saved_choice_is_kept_on_a_rivian(saved):
  assert _start("rivian", saved) == (saved, saved)


def test_rivian_without_enhanced_mads_only_disengages():
  assert _start("rivian", MadsSteeringModeOnBrake.REMAIN_ACTIVE, enhanced=False) == (MadsSteeringModeOnBrake.DISENGAGE,) * 2


def test_unset_on_another_brand_keeps_the_shared_default():
  assert _start("hyundai", None) == (MadsSteeringModeOnBrake.REMAIN_ACTIVE, MadsSteeringModeOnBrake.REMAIN_ACTIVE)


def test_no_car_recognized_saves_nothing():
  # otherwise a bench start would save the shared default before the truck is known
  assert _start("mock", None)[1] is None
