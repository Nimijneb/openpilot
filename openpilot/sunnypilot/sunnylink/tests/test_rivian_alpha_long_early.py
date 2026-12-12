"""
sunnylink offers the alpha long toggle as soon as the Rivian stock-harness opt-in is on.
"""
from opendbc.car.rivian.values import RivianFlags
from opendbc.car.structs import car
from openpilot.cereal import custom
from openpilot.common.params import Params
from openpilot.common.test import OpenpilotTestCase
from openpilot.sunnypilot.sunnylink.capabilities import generate_capabilities


def _put_cp(params, gen2=False):
  CP = car.CarParams.new_message()
  CP.brand = 'rivian'
  CP.flags = int(RivianFlags.GEN2) if gen2 else 0
  CP.alphaLongitudinalAvailable = False
  params.put("CarParamsPersistent", CP.to_bytes())
  CP_SP = custom.CarParamsSP.new_message()
  params.put("CarParamsSPPersistent", CP_SP.to_bytes())


class TestSunnylinkCapability(OpenpilotTestCase):
  def setup_method(self):
    self.params = Params()

  def teardown_method(self):
    for k in ("CarParamsPersistent", "CarParamsSPPersistent", "RivianStockHarnessLong"):
      self.params.remove(k)

  def test_capability_follows_opt_in(self):
    _put_cp(self.params)
    self.params.put_bool("RivianStockHarnessLong", False, block=True)
    assert generate_capabilities(self.params)["alpha_long_available"] is False
    self.params.put_bool("RivianStockHarnessLong", True, block=True)
    assert generate_capabilities(self.params)["alpha_long_available"] is True

  def test_capability_gen2_stays_off(self):
    _put_cp(self.params, gen2=True)
    self.params.put_bool("RivianStockHarnessLong", True, block=True)
    assert generate_capabilities(self.params)["alpha_long_available"] is False

