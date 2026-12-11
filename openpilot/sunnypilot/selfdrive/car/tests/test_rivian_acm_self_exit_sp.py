#!/usr/bin/env python3
"""Rivian "ACC turned off by the truck" alert (ported from EVPilot a84cb5f).

carstate sets carFaultedNonCritical on the frame the stock ACM leaves ACC with no driver input in the 0.5 s before.
CarSpecificEventsSP turns that into accTurnedOffByCar, but only while openpilot was engaged, so openpilot's own
spoofed cancel after it disengages doesn't alert.
"""
import pytest

from openpilot.cereal import custom
from opendbc.car import structs
from openpilot.common.constants import CV
from openpilot.selfdrive.selfdrived.events import Events
from openpilot.sunnypilot.selfdrive.car import car_specific
from openpilot.sunnypilot.selfdrive.car.car_specific import CarSpecificEventsSP
from opendbc.sunnypilot.car.rivian.values import RivianFlagsSP

EventNameSP = custom.OnroadEventSP.EventName
GearShifter = structs.CarState.GearShifter


class FakeParams:
  def get(self, key, return_default=False):
    return {"MadsMinEngageSpeed": 0, "MadsSteeringMode": 0}[key]

  def get_bool(self, key):
    return False


def _make(monkeypatch, enhanced=True):
  monkeypatch.setattr(car_specific, "Params", lambda: FakeParams())
  CP = structs.CarParams.new_message()
  CP.brand = 'rivian'
  CP_SP = structs.CarParamsSP()
  if enhanced:
    CP_SP.flags |= RivianFlagsSP.ENHANCED_MADS.value
  return CarSpecificEventsSP(CP, CP_SP)


def _step(ev, enabled, faulted):
  CS = structs.CarState.new_message()
  CS.gearShifter = GearShifter.drive
  CS.vEgo = 67 * CV.MPH_TO_MS
  CS.carFaultedNonCritical = faulted
  return ev.update(CS, Events(), enabled)


@pytest.mark.parametrize("enhanced", [True, False])
def test_alert_while_engaged(monkeypatch, enhanced):
  assert _step(_make(monkeypatch, enhanced), enabled=True, faulted=True).has(EventNameSP.accTurnedOffByCar)


def test_no_alert_when_openpilot_disengaged_first(monkeypatch):
  assert not _step(_make(monkeypatch), enabled=False, faulted=True).has(EventNameSP.accTurnedOffByCar)


def test_no_alert_without_flag(monkeypatch):
  assert not _step(_make(monkeypatch), enabled=True, faulted=False).has(EventNameSP.accTurnedOffByCar)


def test_alert_defined():
  from openpilot.sunnypilot.selfdrive.selfdrived.events import EVENTS_SP, ET
  assert ET.PERMANENT in EVENTS_SP[EventNameSP.accTurnedOffByCar]
