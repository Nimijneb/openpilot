"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import math
import openpilot.cereal.messaging as messaging
from openpilot.cereal import log, custom
from opendbc.car.structs import car
from openpilot.common.constants import CV
from openpilot.sunnypilot.selfdrive.selfdrived.events_base import EventsBase, Priority, ET, Alert, \
  NoEntryAlert, EmptyAlert, ImmediateDisableAlert, EngagementAlert, AlertCallbackType, wrong_car_mode_alert
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit import PCM_LONG_REQUIRED_MAX_SET_SPEED, CONFIRM_SPEED_THRESHOLD
from openpilot.common.hardware import HARDWARE

AlertSize = log.SelfdriveState.AlertSize
AlertStatus = log.SelfdriveState.AlertStatus
VisualAlert = car.CarControl.HUDControl.VisualAlert
AudibleAlert = car.CarControl.HUDControl.AudibleAlert
AudibleAlertSP = custom.SelfdriveStateSP.AudibleAlert
EventNameSP = custom.OnroadEventSP.EventName


# get event name from enum
EVENT_NAME_SP = {v: k for k, v in EventNameSP.schema.enumerants.items()}

IS_MICI = HARDWARE.get_device_type() == 'mici'


def speed_limit_adjust_alert(CP: car.CarParams, CS: car.CarState, sm: messaging.SubMaster, metric: bool, soft_disable_time: int, personality) -> Alert:
  speedLimit = sm['longitudinalPlanSP'].speedLimit.resolver.speedLimit
  speed = round(speedLimit * (CV.MS_TO_KPH if metric else CV.MS_TO_MPH))
  message = f'Adjusting to {speed} {"km/h" if metric else "mph"} speed limit'
  return Alert(
    message,
    "",
    AlertStatus.normal, AlertSize.small,
    Priority.LOW, VisualAlert.none, AudibleAlert.none, 4.)


def _limit_str(v: float, metric: bool) -> str:
  # rounds down like the set speed chip, so 38.5 mph reads 38 in both places
  return f"{math.floor(v * (CV.MS_TO_KPH if metric else CV.MS_TO_MPH) + 0.01)} {'km/h' if metric else 'mph'}"


def _posted(posted: float, fallback: float) -> float:
  # Fork: alerts name the posted limit, like the sign, not the limit plus its offset (12-27 drive: "Speed limit 49 mph"
  # and "Keeping 49 mph" on a 45 road with a 10% offset). A plan from before the posted values existed sends 0.
  return posted if posted > 0 else fallback


def speed_limit_active_alert(CP: car.CarParams, CS: car.CarState, sm: messaging.SubMaster, metric: bool, soft_disable_time: int,
                             personality) -> Alert:
  speed_limit = sm['longitudinalPlanSP'].speedLimit
  assist = speed_limit.assist
  if CP.brand != 'rivian':
    text = "Auto adjusting to speed limit"
  else:
    # the limit itself, not Assist's target: that is the limit plus the offset, and part way down the braking curve while
    # slowing for a lower limit ahead
    v = assist.postedLimit if assist.postedLimit > 0 else speed_limit.resolver.speedLimitLast
    ahead = " ahead" if speed_limit.resolver.distToSpeedLimit > 0 else ""
    text = f"Speed limit {_limit_str(v, metric)}{ahead}" if v > 0 else "Auto adjusting to speed limit"
  return Alert(text, "", AlertStatus.normal, AlertSize.small, Priority.LOW, VisualAlert.none, AudibleAlertSP.promptSingleHigh, 5.)


def speed_limit_drop_pending_alert(CP: car.CarParams, CS: car.CarState, sm: messaging.SubMaster, metric: bool, soft_disable_time: int,
                                   personality) -> Alert:
  assist = sm['longitudinalPlanSP'].speedLimit.assist
  secs = max(1, int(assist.pendingTimeLeft + 0.99))
  return Alert(
    f"Speed limit {_limit_str(_posted(assist.newPostedLimit, assist.pendingLimit), metric)} in {secs} s",
    "Lower limit ahead" if getattr(assist, "guarded", False) else
    f"Tap stalk down to keep {_limit_str(_posted(assist.heldPostedLimit, assist.heldLimit), metric)}",
    AlertStatus.normal, AlertSize.mid,
    Priority.LOW, VisualAlert.none, AudibleAlertSP.promptSingleHigh, .2)


def speed_limit_drop_confirm_alert(CP: car.CarParams, CS: car.CarState, sm: messaging.SubMaster, metric: bool, soft_disable_time: int,
                                   personality) -> Alert:
  # Fork (after EVPilot 707ad752): a big drop waits for a stalk-down tap; its chime plays even in Quiet Mode
  assist = sm['longitudinalPlanSP'].speedLimit.assist
  return Alert(
    f"Speed limit {_limit_str(_posted(assist.newPostedLimit, assist.pendingLimit), metric)}: tap stalk down to slow",
    f"Otherwise staying at {_limit_str(_posted(assist.heldPostedLimit, assist.heldLimit), metric)}",
    AlertStatus.normal, AlertSize.mid,
    Priority.LOW, VisualAlert.none, AudibleAlertSP.promptSpeedLimitRaise, .2)


def speed_limit_denied_alert(CP: car.CarParams, CS: car.CarState, sm: messaging.SubMaster, metric: bool, soft_disable_time: int,
                             personality) -> Alert:
  assist = sm['longitudinalPlanSP'].speedLimit.assist
  held = _limit_str(_posted(assist.heldPostedLimit, assist.heldLimit), metric)
  if assist.confirm and assist.newPostedLimit > 0:
    # a big drop nobody tapped for
    return Alert(
      f"Staying at {held}",
      f"Tap stalk down to slow to {_limit_str(assist.newPostedLimit, metric)}",
      AlertStatus.normal, AlertSize.mid,
      Priority.LOW, VisualAlert.none, AudibleAlertSP.promptSingleLow, 4.)
  return Alert(
    f"Keeping {held}",
    "Ignoring the new speed limit",
    AlertStatus.normal, AlertSize.mid,
    Priority.LOW, VisualAlert.none, AudibleAlertSP.promptSingleLow, 4.)


def speed_limit_speed_kept_alert(CP: car.CarParams, CS: car.CarState, sm: messaging.SubMaster, metric: bool, soft_disable_time: int,
                                 personality) -> Alert:
  v = sm['longitudinalPlanSP'].speedLimit.assist.vTarget
  text = f"Holding {_limit_str(v, metric)}" if 0 < v < 250 / 3.6 else "Holding your speed"
  return Alert(
    text,
    "Tap stalk down to follow speed limits",
    AlertStatus.normal, AlertSize.mid,
    Priority.LOW, VisualAlert.none, AudibleAlertSP.promptSingleLow, 4.)


def speed_limit_pre_active_alert(CP: car.CarParams, CS: car.CarState, sm: messaging.SubMaster, metric: bool, soft_disable_time: int, personality) -> Alert:
  speed_conv = CV.MS_TO_KPH if metric else CV.MS_TO_MPH
  v_cruise_cluster = CS.vCruiseCluster
  set_speed = sm['controlsState'].deprecated.vCruise if v_cruise_cluster == 0.0 else v_cruise_cluster
  set_speed_conv = round(set_speed * speed_conv)

  speed_limit_final_last = sm['longitudinalPlanSP'].speedLimit.resolver.speedLimitFinalLast
  speed_limit_final_last_conv = round(speed_limit_final_last * speed_conv)
  alert_1_str = ""
  alert_size = AlertSize.small

  if CP.openpilotLongitudinalControl and CP.pcmCruise:
    # PCM long
    cst_low, cst_high = PCM_LONG_REQUIRED_MAX_SET_SPEED[metric]
    pcm_long_required_max = cst_low if speed_limit_final_last_conv < CONFIRM_SPEED_THRESHOLD[metric] else cst_high
    pcm_long_required_max_set_speed_conv = round(pcm_long_required_max * speed_conv)
    speed_unit = "km/h" if metric else "mph"

    alert_1_str = f"Speed Limit Assist: set to {pcm_long_required_max_set_speed_conv} {speed_unit} to engage"
  else:
    if IS_MICI:
      if set_speed_conv < speed_limit_final_last_conv:
        alert_1_str = "Press + to confirm speed limit"
      elif set_speed_conv > speed_limit_final_last_conv:
        alert_1_str = "Press - to confirm speed limit"
    else:
      alert_size = AlertSize.none

  return Alert(
    alert_1_str,
    "",
    AlertStatus.normal, alert_size,
    Priority.LOW, VisualAlert.none, AudibleAlertSP.promptSingleLow, .1)


class EventsSP(EventsBase):
  def __init__(self):
    super().__init__()
    self.event_counters = dict.fromkeys(EVENTS_SP.keys(), 0)

  def get_events_mapping(self) -> dict[int, dict[str, Alert | AlertCallbackType]]:
    return EVENTS_SP

  def get_event_name(self, event: int):
    return EVENT_NAME_SP[event]

  def get_event_msg_type(self):
    return custom.OnroadEventSP.Event


EVENTS_SP: dict[int, dict[str, Alert | AlertCallbackType]] = {
  # sunnypilot
  EventNameSP.lkasEnable: {
    ET.ENABLE: EngagementAlert(AudibleAlert.engage),
  },

  EventNameSP.lkasDisable: {
    ET.USER_DISABLE: EngagementAlert(AudibleAlert.disengage),
  },

  EventNameSP.manualSteeringRequired: {
    ET.USER_DISABLE: Alert(
      "Automatic Lane Centering is OFF",
      "Manual Steering Required",
      AlertStatus.normal, AlertSize.mid,
      Priority.LOW, VisualAlert.none, AudibleAlert.disengage, 1.),
  },

  EventNameSP.manualLongitudinalRequired: {
    ET.WARNING: Alert(
      "Smart/Adaptive Cruise Control: OFF",
      "Manual Speed Control Required",
      AlertStatus.normal, AlertSize.mid,
      Priority.LOW, VisualAlert.none, AudibleAlert.none, 1.),
  },

  EventNameSP.silentLkasEnable: {
    ET.ENABLE: EngagementAlert(AudibleAlert.none),
  },

  EventNameSP.silentLkasDisable: {
    ET.USER_DISABLE: EngagementAlert(AudibleAlert.none),
  },

  EventNameSP.silentBrakeHold: {
    ET.WARNING: EngagementAlert(AudibleAlert.none),
    ET.NO_ENTRY: NoEntryAlert("Brake Hold Active"),
  },

  EventNameSP.silentWrongGear: {
    ET.WARNING: Alert(
      "",
      "",
      AlertStatus.normal, AlertSize.none,
      Priority.LOWEST, VisualAlert.none, AudibleAlert.none, 0.),
    ET.NO_ENTRY: Alert(
      "Gear not D",
      "openpilot Unavailable",
      AlertStatus.normal, AlertSize.mid,
      Priority.LOW, VisualAlert.none, AudibleAlert.none, 0.),
  },

  EventNameSP.silentReverseGear: {
    ET.PERMANENT: Alert(
      "Reverse\nGear",
      "",
      AlertStatus.normal, AlertSize.full,
      Priority.LOWEST, VisualAlert.none, AudibleAlert.none, .2, creation_delay=0.5),
    ET.NO_ENTRY: NoEntryAlert("Reverse Gear"),
  },

  EventNameSP.silentDoorOpen: {
    ET.WARNING: Alert(
      "",
      "",
      AlertStatus.normal, AlertSize.none,
      Priority.LOWEST, VisualAlert.none, AudibleAlert.none, 0.),
    ET.NO_ENTRY: NoEntryAlert("Door Open"),
  },

  EventNameSP.silentSeatbeltNotLatched: {
    ET.WARNING: Alert(
      "",
      "",
      AlertStatus.normal, AlertSize.none,
      Priority.LOWEST, VisualAlert.none, AudibleAlert.none, 0.),
    ET.NO_ENTRY: NoEntryAlert("Seatbelt Unlatched"),
  },

  EventNameSP.silentParkBrake: {
    ET.WARNING: Alert(
      "",
      "",
      AlertStatus.normal, AlertSize.none,
      Priority.LOWEST, VisualAlert.none, AudibleAlert.none, 0.),
    ET.NO_ENTRY: NoEntryAlert("Parking Brake Engaged"),
  },

  EventNameSP.controlsMismatchLateral: {
    ET.IMMEDIATE_DISABLE: ImmediateDisableAlert("Controls Mismatch: Lateral"),
    ET.NO_ENTRY: NoEntryAlert("Controls Mismatch: Lateral"),
  },

  EventNameSP.wrongCarModeAlertOnly: {
    ET.WARNING: wrong_car_mode_alert,
  },

  EventNameSP.pedalPressedAlertOnly: {
    ET.WARNING: NoEntryAlert("Pedal Pressed")
  },

  EventNameSP.belowMadsMinEngageSpeed: {
    ET.NO_ENTRY: EmptyAlert,
  },

  EventNameSP.laneTurnLeft: {
    ET.WARNING: Alert(
      "Turning Left",
      "",
      AlertStatus.normal, AlertSize.small,
      Priority.LOW, VisualAlert.none, AudibleAlert.none, 1.),
  },

  EventNameSP.laneTurnRight: {
    ET.WARNING: Alert(
      "Turning Right",
      "",
      AlertStatus.normal, AlertSize.small,
      Priority.LOW, VisualAlert.none, AudibleAlert.none, 1.),
  },

  EventNameSP.speedIncreaseReady: {
    ET.WARNING: Alert("Higher speed available", "", AlertStatus.normal, AlertSize.small,
                      Priority.LOW, VisualAlert.none, AudibleAlertSP.promptSpeedLimitRaise, .5),
  },

  EventNameSP.speedLimitActive: {
    ET.WARNING: speed_limit_active_alert,
  },

  EventNameSP.speedLimitChanged: {
    ET.WARNING: Alert(
      "Set speed changed",
      "",
      AlertStatus.normal, AlertSize.small,
      Priority.LOW, VisualAlert.none, AudibleAlertSP.promptSingleHigh, 5.),
  },

  EventNameSP.speedLimitPreActive: {
    ET.WARNING: speed_limit_pre_active_alert,
  },

  EventNameSP.speedLimitDropPending: {
    ET.WARNING: speed_limit_drop_pending_alert,
  },

  EventNameSP.speedLimitDropConfirm: {
    ET.WARNING: speed_limit_drop_confirm_alert,
  },

  EventNameSP.speedLimitDenied: {
    ET.WARNING: speed_limit_denied_alert,
  },

  EventNameSP.speedLimitSpeedKept: {
    ET.WARNING: speed_limit_speed_kept_alert,
  },

  EventNameSP.speedLimitPending: {
    ET.WARNING: Alert(
      "Auto adjusting to last speed limit",
      "",
      AlertStatus.normal, AlertSize.small,
      Priority.LOW, VisualAlert.none, AudibleAlertSP.promptSingleHigh, 5.),
  },

  EventNameSP.e2eChime: {
    ET.PERMANENT: Alert(
      "",
      "",
      AlertStatus.normal, AlertSize.none,
      Priority.MID, VisualAlert.none, AudibleAlert.prompt, 3.),
  },

  # Rivian angle-steering hold-to-confirm toggle. Phase is driven by CarController via a param and
  # mapped to these events in car_specific.py: pending phases are re-emitted every frame; transient
  # phases are emitted once on the edge (their duration controls display). All ET.PERMANENT so they
  # show through any MADS state.
  EventNameSP.rivianAngleDeactivated: {
    ET.PERMANENT: Alert(
      "Angle steering deactivated.",
      "Using only torque steering.",
      AlertStatus.normal, AlertSize.mid,
      Priority.LOW, VisualAlert.none, AudibleAlert.none, 3.),
  },

  EventNameSP.rivianAngleReactivated: {
    ET.PERMANENT: Alert(
      "Angle steering reactivated",
      "",
      AlertStatus.normal, AlertSize.small,
      Priority.LOW, VisualAlert.none, AudibleAlert.none, 1.5),
  },

  EventNameSP.rivianHoldToDeactivate: {
    ET.PERMANENT: Alert(
      "Hold wheel to deactivate angle steering",
      "",
      AlertStatus.userPrompt, AlertSize.mid,
      Priority.MID, VisualAlert.none, AudibleAlert.none, .3),
  },

  EventNameSP.rivianHoldToReactivate: {
    ET.PERMANENT: Alert(
      "Hold wheel to reactivate angle steering",
      "",
      AlertStatus.userPrompt, AlertSize.mid,
      Priority.MID, VisualAlert.none, AudibleAlert.none, .3),
  },

  EventNameSP.rivianDeactivateTimeout: {
    ET.PERMANENT: Alert(
      "Angle steering not deactivated - timeout",
      "",
      AlertStatus.userPrompt, AlertSize.mid,
      Priority.MID, VisualAlert.none, AudibleAlert.refuse, 3.),
  },

  EventNameSP.rivianActivateTimeout: {
    ET.PERMANENT: Alert(
      "Angle steering not activated - timeout",
      "",
      AlertStatus.userPrompt, AlertSize.mid,
      Priority.MID, VisualAlert.none, AudibleAlert.refuse, 3.),
  },

  EventNameSP.rivianDeactivateCanceled: {
    ET.PERMANENT: Alert(
      "Angle steering deactivation canceled",
      "",
      AlertStatus.normal, AlertSize.small,
      Priority.LOW, VisualAlert.none, AudibleAlert.none, 2.),
  },

  EventNameSP.rivianActivateCanceled: {
    ET.PERMANENT: Alert(
      "Angle steering reactivation canceled",
      "",
      AlertStatus.normal, AlertSize.small,
      Priority.LOW, VisualAlert.none, AudibleAlert.none, 2.),
    },

  EventNameSP.laneChangeRoadEdge: {
    ET.WARNING: Alert(
      "Lane Change Unavailable: Road Edge",
      "",
      AlertStatus.userPrompt, AlertSize.small,
      Priority.LOW, VisualAlert.none, AudibleAlert.prompt, 0.1),
  },

  EventNameSP.bigModelReady: {
    ET.PERMANENT: Alert(
      "Big Model Ready",
      "",
      AlertStatus.normal, AlertSize.small,
      Priority.LOW, VisualAlert.none, AudibleAlert.prompt, 2.),
  },

  EventNameSP.jetlinkReady: {
    ET.PERMANENT: Alert(
      "Jetlink Ready",
      "Disengage fully to switch",
      AlertStatus.normal, AlertSize.mid,
      Priority.LOW, VisualAlert.none, AudibleAlert.prompt, 3.),
  },

  EventNameSP.jetlinkLinkLost: {
    ET.PERMANENT: Alert(
      "Jetlink Lost",
      "Small model driving",
      AlertStatus.normal, AlertSize.mid,
      Priority.MID, VisualAlert.none, AudibleAlert.prompt, 5.),
  },

  EventNameSP.jetlinkChime: {
    ET.PERMANENT: Alert(
      "Jetlink Active",
      "",
      AlertStatus.normal, AlertSize.small,
      Priority.LOW, VisualAlert.none, AudibleAlert.prompt, 1.),
  },

  # Rivian: the stock ACM ended ACC by itself (no pedal, stalk or fault flag); the truck shows its own message.
  # PERMANENT, because openpilot has already followed cruise out when this shows
  EventNameSP.accTurnedOffByCar: {
    ET.PERMANENT: Alert(
      "Rivian ACC Turned Off",
      "Ended by the truck, not openpilot",
      AlertStatus.userPrompt, AlertSize.mid,
      Priority.MID, VisualAlert.none, AudibleAlert.prompt, 4.),
  },
}
