"""
The alpha long toggle shows up as soon as the Rivian stock-harness opt-in is on,
without waiting for one more drive to refresh CarParams.
"""
from opendbc.car import structs
from opendbc.car.rivian.values import RivianFlags
from opendbc.sunnypilot.car.interfaces import alpha_long_available
from opendbc.sunnypilot.car.rivian.values import RivianFlagsSP


def rivian_cp(gen2=False, alpha=False):
  CP = structs.CarParams()
  CP.brand = 'rivian'
  CP.flags = int(RivianFlags.GEN2) if gen2 else 0
  CP.alphaLongitudinalAvailable = alpha
  return CP


def rivian_cp_sp(upgrade=False):
  CP_SP = structs.CarParamsSP()
  CP_SP.flags = int(RivianFlagsSP.LONGITUDINAL_HARNESS_UPGRADE) if upgrade else 0
  return CP_SP


class TestAlphaLongAvailable:
  def test_gen1_opt_in_offers_toggle_before_a_drive(self):
    assert alpha_long_available(rivian_cp(), rivian_cp_sp(), True)

  def test_gen1_without_opt_in_hides_toggle(self):
    assert not alpha_long_available(rivian_cp(), rivian_cp_sp(), False)

  def test_gen2_stays_hidden(self):
    assert not alpha_long_available(rivian_cp(gen2=True), rivian_cp_sp(), True)

  def test_long_harness_not_affected(self):
    assert not alpha_long_available(rivian_cp(), rivian_cp_sp(upgrade=True), True)

  def test_other_brand_not_affected(self):
    CP = structs.CarParams()
    CP.brand = 'toyota'
    assert not alpha_long_available(CP, None, True)

  def test_car_params_already_available(self):
    CP = structs.CarParams()
    CP.brand = 'toyota'
    CP.alphaLongitudinalAvailable = True
    assert alpha_long_available(CP, None, False)

  def test_no_car_params(self):
    assert not alpha_long_available(None, None, True)
