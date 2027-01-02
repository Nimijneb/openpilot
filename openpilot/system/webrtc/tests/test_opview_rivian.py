"""RiView's Rivian data on the opview stream: power split, R1T/R1S and the vehicle data file (EVPilot ee0abd7, fork's opview.py)."""
import json
import types

import pytest

from openpilot.system.webrtc.device import opview
from openpilot.system.webrtc.device.opview import POWER_SPLIT_ADDR, POWER_SPLIT_ZERO, OpviewOutgoingMessageProxy, power_split


def frame(address=POWER_SPLIT_ADDR, src=0, rear=POWER_SPLIT_ZERO, front=POWER_SPLIT_ZERO):
  dat = bytes([0, 0, 0, 0, rear >> 8, rear & 0xFF, front >> 8, front & 0xFF])
  return types.SimpleNamespace(address=address, src=src, dat=dat)


class _Channel:
  def __init__(self):
    self.sent = []

  def is_open(self):
    return True

  def send(self, data):
    self.sent.append(json.loads(data))
    return True


def proxy(car=("rivian", 0, "R1T")):
  p = OpviewOutgoingMessageProxy.__new__(OpviewOutgoingMessageProxy)
  p.channels = [_Channel()]
  p._stats = {"sent": 0, "queued": 0, "closed": 0, "failures": 0, "bytes": 0}
  p._queued_in_row = p._max_queued_in_row = 0
  p._car = car
  p._last_split_sent = 0.
  p._live_mtime = None
  p._can = object()
  return p


def test_power_split_is_relative_to_zero_torque():
  assert power_split([frame(rear=POWER_SPLIT_ZERO + 500, front=POWER_SPLIT_ZERO - 200)]) == {"front": -200, "rear": 500}


@pytest.mark.parametrize("f", [frame(address=0x1E1), frame(src=1), types.SimpleNamespace(address=POWER_SPLIT_ADDR, src=0, dat=b"\x00" * 7)])
def test_power_split_ignores_other_frames(f):
  assert power_split([f]) is None


def test_power_split_only_for_a_rivian(mocker):
  for car, expected in ((("rivian", 0, "R1T"), 1), (("toyota", 0, ""), 0), (None, 0)):
    p = proxy(car)
    msg = types.SimpleNamespace(can=[frame(rear=POWER_SPLIT_ZERO + 10)], logMonoTime=5)
    mocker.patch.object(opview.messaging, "recv_sock", return_value=msg)
    p._send_power_split(1.)
    assert len(p.channels[0].sent) == expected


def test_power_split_at_most_ten_times_a_second(mocker):
  p = proxy()
  mocker.patch.object(opview.messaging, "recv_sock", return_value=types.SimpleNamespace(can=[frame()], logMonoTime=5))
  for now in (1., 1.05, 1.11):
    p._send_power_split(now)
  assert [m["type"] for m in p.channels[0].sent] == ["powerSplit", "powerSplit"]


def test_rivian_state_sent_once_per_change(tmp_path, mocker):
  live = tmp_path / "rivian_live.json"
  live.write_text(json.dumps({"at": 100., "battery": {"charge": 80}}))
  mocker.patch.object(opview, "LIVE_FILE", str(live))
  mocker.patch.object(opview, "read_live", lambda: json.loads(live.read_text()))
  mocker.patch.object(opview.time, "time", return_value=102.5)
  p = proxy()
  p._send_rivian_state()
  p._send_rivian_state()
  sent = p.channels[0].sent
  assert len(sent) == 1 and sent[0]["type"] == "rivianState"
  assert sent[0]["data"]["ageS"] == 2.5 and sent[0]["data"]["battery"] == {"charge": 80}


@pytest.mark.parametrize("dat, src, expected", [(b"\x00\x0a", 0, 10), (b"\x00\xf6", 0, -10), (b"\x00\x0a", 1, None),
                                                 (b"\x00", 0, None), (b"\x00\x7f", 0, None)])
def test_outside_temp(dat, src, expected):
  assert opview.outside_temp([types.SimpleNamespace(address=opview.AMBIENT_ADDR, src=src, dat=dat)]) == expected


def test_outside_temp_goes_with_the_vehicle_data_while_fresh(tmp_path, mocker):
  live = tmp_path / "rivian_live.json"
  live.write_text("{}")
  mocker.patch.object(opview, "LIVE_FILE", str(live))
  mocker.patch.object(opview, "read_live", lambda: {"at": 100.})
  clock = mocker.patch.object(opview.time, "monotonic", return_value=1.)
  msg = types.SimpleNamespace(can=[types.SimpleNamespace(address=opview.AMBIENT_ADDR, src=0, dat=b"\x00\x0a")], logMonoTime=5)
  mocker.patch.object(opview.messaging, "recv_sock", return_value=msg)
  p = proxy()
  p._send_power_split(1.)
  p._send_rivian_state()
  p._live_mtime, clock.return_value = None, 1. + opview.AMBIENT_FRESH_S
  p._send_rivian_state()
  assert [m["data"].get("outsideC") for m in p.channels[0].sent] == [10, None]


def test_no_vehicle_file_sends_nothing(tmp_path, mocker):
  mocker.patch.object(opview, "LIVE_FILE", str(tmp_path / "missing.json"))
  p = proxy()
  p._send_rivian_state()
  assert p.channels[0].sent == []


@pytest.mark.parametrize("vin, brand, model", [("7FCTGAAL0NN000000", "rivian", "R1T"), ("7PDSGABL0NN000000", "rivian", "R1S"),
                                                ("7FCXGAAL0NN000000", "rivian", ""), ("JTDKN3DU0A0000000", "toyota", "")])
def test_car_model_from_the_vin_line_never_the_vin(mocker, vin, brand, model):
  p = proxy(car=None)
  p.params = types.SimpleNamespace(get=lambda key: b"cp")
  cp = types.SimpleNamespace(brand=brand, flags=3, carVin=vin)
  mocker.patch.object(opview.messaging, "log_from_bytes", return_value=cp)
  assert p._car_brand_flags() == (brand, 3, model)
