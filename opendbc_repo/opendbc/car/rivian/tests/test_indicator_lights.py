from opendbc.can import CANPacker, CANParser
from opendbc.car import Bus
from opendbc.car.rivian.values import CAR, DBC


def test_indicator_lights_counter_wrap_and_checksum():
  dbc = DBC[CAR.RIVIAN_R1][Bus.pt]
  packer = CANPacker(dbc)
  parser = CANParser(dbc, [("IndicatorLights", 0)], 1)
  for frame in range(31):
    msg = packer.make_can_msg("IndicatorLights", 1, {"TurnLightLeft": 1})
    assert parser.update([(frame * 10_000_000, [msg])]) == {msg[0]}
    assert parser.vl["IndicatorLights"]["IndicatorLights_Counter"] == frame % 15

  address, data, bus = packer.make_can_msg("IndicatorLights", 1, {"TurnLightLeft": 0})
  bad = bytes([data[0] ^ 1]) + data[1:]
  assert not parser.update([(310_000_000, [(address, bad, bus)])])
  assert parser.vl["IndicatorLights"]["TurnLightLeft"] == 1
