"""Fork: the bridge subscribes to Rivian's vehicle data only with RiView (OpviewEnabled) on."""
import types

from openpilot.selfdrive.navigation import rivian_bridge


def _params(value):
  def get_bool(key):
    assert key == "OpviewEnabled"
    if isinstance(value, Exception):
      raise value
    return value
  return types.SimpleNamespace(get_bool=get_bool)


def test_riview_on_follows_opview_enabled():
  assert rivian_bridge.riview_on(_params(True))
  assert not rivian_bridge.riview_on(_params(False))


def test_unknown_key_counts_as_off():
  assert not rivian_bridge.riview_on(_params(KeyError("OpviewEnabled")))


def _run_main(mocker, opview_on):
  made = {}

  class FakeBridge:
    def __init__(self, session, params, log, status, vehicle=None, speed=None, **kw):
      made["vehicle"], made["speed"] = vehicle, speed

    def run(self):
      pass

  mocker.patch.object(rivian_bridge, "Bridge", FakeBridge)
  mocker.patch.object(rivian_bridge, "StatusFile", lambda: object())
  mocker.patch.object(rivian_bridge, "load_session", return_value={"user_session_token": "t", "vehicle_id": "v"})
  mocker.patch.object(rivian_bridge, "riview_on", return_value=opview_on)
  mocker.patch("openpilot.common.params.Params", lambda: object())
  rivian_bridge.main()
  return made


def test_riview_off_keeps_navigation_only(mocker):
  made = _run_main(mocker, False)
  assert made["vehicle"] is None and made["speed"] is None


def test_riview_on_adds_the_vehicle_data(mocker):
  mocker.patch("openpilot.cereal.messaging.SubMaster", create=True)
  made = _run_main(mocker, True)
  assert isinstance(made["vehicle"], rivian_bridge.VehicleState) and made["speed"] is not None
