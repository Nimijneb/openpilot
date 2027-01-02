"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from openpilot.sunnypilot.sunnylink.athena import sunnylinkd
from openpilot.common.test import OpenpilotTestCase


class TestSunnylinkdMethods(OpenpilotTestCase):
  def setup_method(self):
    self.saved_params = []

    self.original_save = sunnylinkd.save_param_from_base64_encoded_string

    def mock_save_param(key, value, compression=False):
      self.saved_params.append((key, value, compression))

    sunnylinkd.save_param_from_base64_encoded_string = mock_save_param  # ty: ignore[invalid-assignment]

  def teardown_method(self):
    sunnylinkd.save_param_from_base64_encoded_string = self.original_save  # ty: ignore[invalid-assignment]

  def test_saveParams_blocked(self):
    blocked_params = {
      "GithubUsername": "attacker",
      "GithubSshKeys": "ssh-rsa attacker_key",
    }

    sunnylinkd.saveParams(blocked_params)

    assert len(self.saved_params) == 0

  def test_saveParams_allowed(self):
    allowed_params = {
      "SpeedLimitOffset": "5",
      "MyCustomParam": "123"
    }

    sunnylinkd.saveParams(allowed_params)

    # verify content
    assert len(self.saved_params) == 2
    keys_saved = [p[0] for p in self.saved_params]
    assert "SpeedLimitOffset" in keys_saved
    assert "MyCustomParam" in keys_saved

  def test_saveParams_mixed(self):
    mixed_params = {
      "GithubUsername": "attacker",
      "SpeedLimitOffset": "10"
    }

    sunnylinkd.saveParams(mixed_params)

    # should save allowed one
    assert len(self.saved_params) == 1
    assert self.saved_params[0][0] == "SpeedLimitOffset"
    assert self.saved_params[0][1] == "10"

  def _set_onroad(self, onroad):
    sunnylinkd.params.put_bool("IsOffroad", not onroad, block=True)

  def test_saveParams_parked_only_refused_while_driving(self):
    self._set_onroad(True)
    sunnylinkd.saveParams({"Mads": "1", "SpeedLimitOffset": "5"})
    assert [p[0] for p in self.saved_params] == ["SpeedLimitOffset"]

  def test_saveParams_parked_only_allowed_while_parked(self):
    self._set_onroad(False)
    sunnylinkd.saveParams({"Mads": "1"})
    assert [p[0] for p in self.saved_params] == ["Mads"]

  def test_saveParams_no_version_bump_when_everything_was_refused(self):
    self._set_onroad(True)
    sunnylinkd.params.remove("ParamsVersion")
    sunnylinkd.saveParams({"Mads": "1"})
    assert sunnylinkd.params.get("ParamsVersion") is None
    sunnylinkd.saveParams({"SpeedLimitOffset": "6"})
    assert int(sunnylinkd.params.get("ParamsVersion")) == 1

  def test_saveParams_parked_only_refused_when_the_device_has_not_said(self):
    sunnylinkd.params.remove("IsOffroad")  # unset reads as driving
    sunnylinkd.saveParams({"Mads": "1"})
    assert self.saved_params == []

  def test_parked_only_list_comes_from_the_schema(self):
    for key in ("Mads", "SPStopDistance", "RivianResumeEnabled", "RivianStockHarnessLong"):
      assert key in sunnylinkd.OFFROAD_ONLY_PARAMS, key
    # settings meant to change while driving, and the live torque override values, are not parked-only
    for key in ("SpeedLimitPolicy", "SpeedLimitOffsetType", "SetSpeedAssist", "TorqueParamsOverrideLatAccelFactor"):
      assert key not in sunnylinkd.OFFROAD_ONLY_PARAMS, key

  def test_saveParams_refuses_local_and_bluetooth_params(self):
    sunnylinkd.saveParams({
      "SunnylinkLocalBleGrants": "e30=",
      "SunnylinkLocalConnectPhoneRequest": "e30=",
      "AthenadUploadQueue": "W10=",
      "BluetoothAllowed": "MQ==",
      "BluetoothEnabled": "MQ==",
      "SpeedLimitOffset": "5",
    })

    assert [p[0] for p in self.saved_params] == ["SpeedLimitOffset"]

  def test_local_params_are_hidden(self, mocker):
    params = mocker.patch.object(sunnylinkd, "Params").return_value
    params.all_keys.return_value = [b"SunnylinkEnabled", b"SunnylinkLocalBleGrants", b"SunnylinkLocalConnectPhoneWindow"]
    mocker.patch.object(sunnylinkd, "get_param_as_byte", return_value=b"1")

    assert sunnylinkd.getParamsAllKeys() == ["SunnylinkEnabled"]
    response = sunnylinkd.getParams(["SunnylinkEnabled", "SunnylinkLocalBleGrants", "SunnylinkLocalConnectPhoneWindow"])
    assert set(response) == {"SunnylinkEnabled", "params"}
    assert "SunnylinkLocal" not in response["params"]

  def test_toggleLogUpload_survives_session_process(self):
    sunnylinkd.DISALLOW_LOG_UPLOAD.clear()
    session = sunnylinkd.fork(sunnylinkd.toggleLogUpload, False)
    session.join()
    assert sunnylinkd.DISALLOW_LOG_UPLOAD.is_set()
    sunnylinkd.DISALLOW_LOG_UPLOAD.clear()


class TestSaveParamsReal:
  """The real decode path (no mock): sunnylink's map download sends OsmLocationTitle unencoded."""

  def test_map_download_payload_is_saved(self):
    from openpilot.common.params import Params
    from openpilot.system.athena.rpc import dispatcher
    payload = {"OsmLocationName": "VVM=", "OsmLocationTitle": "United States", "OsmLocal": "MQ==",
               "OsmDbUpdatesCheck": "MQ==", "OsmStateName": "VFg=", "OsmStateTitle": "VGV4YXM="}
    dispatcher["saveParams"](payload, False)  # through the RPC validator, as sunnylink calls it
    p = Params()
    assert p.get("OsmLocationName") == "US"
    assert p.get("OsmLocationTitle") == "United States"  # plain text kept for a STRING param
    assert p.get("OsmStateName") == "TX" and p.get("OsmStateTitle") == "Texas"
    assert p.get_bool("OsmLocal") and p.get_bool("OsmDbUpdatesCheck")

  def test_a_plain_text_save_counts_as_a_write_and_bumps_the_version(self):
    from openpilot.common.params import Params
    from openpilot.system.athena.rpc import dispatcher
    p = Params()
    p.put_bool("IsOffroad", False)
    p.remove("ParamsVersion")
    dispatcher["saveParams"]({"OsmLocationTitle": "United States"}, False)
    assert p.get("OsmLocationTitle") == "United States"
    assert int(p.get("ParamsVersion")) == 1

  def test_plain_text_for_a_non_text_param_is_skipped(self):
    from openpilot.common.params import Params
    p = Params()
    p.put_bool("OsmLocal", False, block=True)
    sunnylinkd.saveParams({"OsmLocal": "not base64!", "OsmStateName": "VFg="})
    assert p.get_bool("OsmLocal") is False  # BOOL: skipped, not guessed
    assert p.get("OsmStateName") == "TX"  # the rest of the save still lands
