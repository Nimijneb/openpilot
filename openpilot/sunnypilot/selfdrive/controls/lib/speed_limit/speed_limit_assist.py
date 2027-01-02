"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import time

from openpilot.cereal import custom
from opendbc.car.structs import car
from openpilot.common.params import Params
from openpilot.common.constants import CV
from openpilot.common.realtime import DT_MDL
from openpilot.selfdrive.controls.lib.drive_helpers import CONTROL_N
from openpilot.selfdrive.modeld.constants import ModelConstants
from openpilot.sunnypilot import PARAMS_UPDATE_PERIOD
from openpilot.sunnypilot.selfdrive.selfdrived.events import EventsSP
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit import PCM_LONG_REQUIRED_MAX_SET_SPEED, CONFIRM_SPEED_THRESHOLD, \
                                                                     approach_speed
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.common import Mode
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.helpers import compare_cluster_target, set_speed_limit_assist_availability

ButtonType = car.CarState.ButtonEvent.Type
EventNameSP = custom.OnroadEventSP.EventName
SpeedLimitAssistState = custom.LongitudinalPlanSP.SpeedLimit.AssistState
SpeedLimitSource = custom.LongitudinalPlanSP.SpeedLimit.Source

ACTIVE_STATES = (SpeedLimitAssistState.active, SpeedLimitAssistState.adapting)
ENABLED_STATES = (SpeedLimitAssistState.preActive, SpeedLimitAssistState.pending, *ACTIVE_STATES)

DISABLED_GUARD_PERIOD = 0.5  # secs.
# secs. Time to wait after activation before considering temp deactivation signal.
PRE_ACTIVE_GUARD_PERIOD = {
  True: 15,
  False: 5,
}
SPEED_LIMIT_CHANGED_HOLD_PERIOD = 1  # secs. Time to wait after speed limit change before switching to preActive.

LIMIT_MIN_ACC = -1.5  # m/s^2 Maximum deceleration allowed for limit controllers to provide.
LIMIT_MAX_ACC = 1.0   # m/s^2 Maximum acceleration allowed for limit controllers to provide while active.
LIMIT_MIN_SPEED = 8.33  # m/s, Minimum speed limit to provide as solution on limit controllers.
LIMIT_SPEED_OFFSET_TH = -1.  # m/s Maximum offset between speed limit and current speed for adapting state.
V_CRUISE_UNSET = 255.

CRUISE_BUTTONS_PLUS = (ButtonType.accelCruise, ButtonType.resumeCruise)
CRUISE_BUTTONS_MINUS = (ButtonType.decelCruise, ButtonType.setCruise)
CRUISE_BUTTON_CONFIRM_HOLD = 0.5  # secs.

# Fork: deny a new posted limit on a stock-harness Rivian. A stalk-down tap (decelCruise) within
# DENY_WINDOW of a change keeps the previous limit until the posted limit changes again; a
# stalk-up (accelCruise) release takes the denied limit after all. Rivian only: on other
# brands decelCruise is the button that *confirms* a lower limit, so it cannot also deny one.
DENY_WINDOW = 10.  # secs.
# The same for a higher limit, which applies at once (12-28 drive: on a frontage road the camera read the highway's sign,
# 45 -> 65 mph, and two taps to keep 45 did nothing). While a pinned speed (PIN_BUTTONS) is what the truck drives, a tap
# still clears the pin instead.
RAISE_DENY_WINDOW = 10.  # secs.
# Fork: on a stock-harness Rivian a *lower* posted limit waits this long before it applies, so a misread
# (e.g. a frontage-road sign) can be denied before the truck starts slowing. Higher limits apply at once. A lower map limit
# seen coming (the resolver hands it on with a distance) doesn't wait: waiting would only make the truck reach it late, and
# the approach starts gently, so a stalk-down tap within DENY_WINDOW still keeps the previous limit.
DROP_GRACE_PERIOD = 2.5  # secs. Was 5: the truck stayed over a lower limit too long (12-11 drive).
# m/s (0.5 mph). A lower limit that the truck is already at or under (within this) when it changes skips the grace and its
# countdown alert: there is nothing to slow for, so "Speed limit 27 mph in 3 s" while doing 25 only adds noise (12-12 drive).
# The new limit applies at once, and a stalk-down tap within DENY_WINDOW still keeps the previous one.
DROP_UNDER_LIMIT_MARGIN = 0.5 * CV.MPH_TO_MS
# Fork (after EVPilot 707ad752, adapted to the stalk): a drop of at least BIG_DROP_RATIO of the previous limit
# (49 -> 22 or 65 -> 35 mph, not 49 -> 33 or 65 -> 45) doesn't apply on its own. The camera reads school zone signs as
# plain limits, also when they aren't in force. It waits CONFIRM_WINDOW for a stalk-down tap, which takes it at once; with
# no tap the previous limit is kept, and a stalk-down tap any time after that still takes the new one, until a different
# limit is posted. EVPilot asks with the right wheel's + and - buttons, which a stock harness can't see, and it also asks
# for raises; the fork's raises still apply at once. A lower map limit seen coming (with a distance) doesn't ask: the map
# doesn't misread school zone signs, and waiting for a tap would only make the truck brake late.
BIG_DROP_RATIO = 0.4
CONFIRM_WINDOW = 5.  # secs.
# Fork (from EVPilot 707ad752): a limit within this of the one being driven is ignored, without an alert, so a sign that
# reads 1 or 2 mph off the map's doesn't slow or speed the truck by a mile an hour and chime each time.
MIN_LIMIT_CHANGE = {
  True: 3,   # km/h
  False: 2,  # mph
}
DENY_BUTTONS = (ButtonType.decelCruise,)
# Fork (stock-harness Rivian): holding the stalk fully down for 0.5 s while engaged (reported as setCruise) pins the current
# speed. The pin replaces the limit in effect when it was set (a map limit that's too high, or a town limit held onto an
# unmapped road), and after that is a ceiling: a later lower limit still slows the truck, a higher one can't take it past
# the pin. A stalk-down tap clears it and goes back to map and vision limits (within DENY_WINDOW of a new limit the tap
# denies that limit instead, as before). Disengaging clears it too.
PIN_BUTTONS = (ButtonType.setCruise,)
UNDENY_BUTTONS = (ButtonType.accelCruise,)


PAUSE_PARAM = "SpeedLimitAssistPaused"
PAUSE_UPDATE_PERIOD = 0.5


class SpeedLimitAssist:
  _speed_limit_final_last: float
  _distance: float
  v_ego: float
  a_ego: float
  v_offset: float

  def __init__(self, CP: car.CarParams, CP_SP: custom.CarParamsSP):
    self.params = Params()
    self.CP = CP
    self.CP_SP = CP_SP
    self.frame = -1
    self.long_engaged_timer = 0
    self.pre_active_timer = 0
    self.is_metric = self.params.get_bool("IsMetric")
    set_speed_limit_assist_availability(self.CP, self.CP_SP, self.params)
    self._mode_assist = self.params.get("SpeedLimitMode", return_default=True) == Mode.assist
    self._paused = False
    self.accepted_ceiling: float | None = None
    self.guarded = False  # selected by the stock-harness planner only
    self.accept_request = False
    self.enabled = self._mode_assist
    self.long_enabled = False
    self.long_enabled_prev = False
    self.is_enabled = False
    self.is_active = False
    self.output_v_target = V_CRUISE_UNSET
    self.output_a_target = 0.
    self.v_ego = 0.
    self.a_ego = 0.
    self.v_offset = 0.
    self.target_set_speed_conv = 0
    self.prev_target_set_speed_conv = 0
    self.v_cruise_cluster = 0.
    self.v_cruise_cluster_prev = 0.
    self.v_cruise_cluster_conv = 0
    self.prev_v_cruise_cluster_conv = 0
    self._has_speed_limit = False
    self._speed_limit = 0.
    self._speed_limit_final_last = 0.
    self.speed_limit_prev = 0.
    self.speed_limit_final_last_conv = 0
    self.prev_speed_limit_final_last_conv = 0
    self._distance = 0.
    self.state = SpeedLimitAssistState.disabled
    self._state_prev = SpeedLimitAssistState.disabled
    self.pcm_op_long = CP.openpilotLongitudinalControl and CP.pcmCruise

    self._plus_hold = 0.
    self._minus_hold = 0.
    self._release_toggle_prev: int | None = 0

    # Deny state (see DENY_WINDOW)
    self._deny_request = False
    self._undeny_request = False
    self._pin_request = False
    self._raw_limit_prev = 0.
    self._limit_before_change = 0.
    self._limit_change_frame = -1
    self._denied_limit = 0.
    self._held_limit = 0.
    self._applied_limit = 0.       # the limit SLA actually drove to last frame
    self._applied_limit_prev = 0.
    self._pending_limit = 0.       # a lower limit waiting out DROP_GRACE_PERIOD, 0 if none
    self._kept_speed = 0.          # speed pinned by a full stalk-down hold (PIN_BUTTONS), 0 if none
    self._kept_overrides = False   # the pin still replaces the limit it was set over; any limit change ends this
    self._kept_prev = 0.
    self._pending_time_left = 0.
    self._denied_prev = False
    self._pending_prev = False
    self._change_seen_ahead = False  # the last limit change came with a distance (a map limit ahead), so no grace
    self._change_under_limit = False  # the truck was already at or under the last limit when it changed, so no grace
    self._limit_before_approach = 0.  # the limit being driven before the approach to a lower one ahead began
    self._posted_before_approach = 0.
    self._approaching_prev = False
    # Raises (see RAISE_DENY_WINDOW)
    self._raise_from = 0.             # the limit a tap goes back to after a higher one
    self._raise_from_posted = 0.
    self._raise_from_pin = False      # that was a pinned speed, not a limit
    # Big drops (see BIG_DROP_RATIO)
    self._raw_before_change = 0.      # the posted limit (with its offset) before the last change
    self._pending_confirm = False     # the pending limit is a big drop waiting for a stalk-down tap, not a countdown
    self._confirmed_limit = 0.        # a big drop the driver took with a tap
    self._denied_unconfirmed = False  # the denied limit is a big drop nobody tapped for: a tap takes it
    # The same limits as posted, without the speed limit offset, for the alerts and the sign (12-27 drive: the alert said
    # 49 and 33 mph on a 45 and a 30 road, the limits plus a 10% offset)
    self._raw_posted = 0.
    self._posted_before_change = 0.
    self._applied_posted = 0.
    self._held_posted = 0.
    self._pending_posted = 0.
    self._denied_posted = 0.

    # TODO-SP: SLA's own output_a_target for planner
    # Solution functions mapped to respective states
    self.acceleration_solutions = {
      SpeedLimitAssistState.disabled: self.get_current_acceleration_as_target,
      SpeedLimitAssistState.inactive: self.get_current_acceleration_as_target,
      SpeedLimitAssistState.preActive: self.get_current_acceleration_as_target,
      SpeedLimitAssistState.pending: self.get_current_acceleration_as_target,
      SpeedLimitAssistState.adapting: self.get_adapting_state_target_acceleration,
      SpeedLimitAssistState.active: self.get_active_state_target_acceleration,
    }

  @property
  def speed_limit_changed(self) -> bool:
    return self._has_speed_limit and bool(self._speed_limit != self.speed_limit_prev)

  @property
  def v_cruise_cluster_changed(self) -> bool:
    # Fork: on a Rivian the stalk set speed is only a fallback, and a stalk-down tap bumps it to the current speed.
    # That must never read as the driver taking over, or the tap that should keep the held limit switches assist off.
    if self.CP.brand == 'rivian':
      return False
    return bool(self.v_cruise_cluster_conv != self.prev_v_cruise_cluster_conv)

  @property
  def target_set_speed_confirmed(self) -> bool:
    # Fork: on a stock-harness Rivian the comma cannot see the truck's cluster set speed, so skip the
    # driver-confirmation step and apply the speed limit directly.
    if self.CP.brand == 'rivian':
      return True
    return bool(self.v_cruise_cluster_conv == self.target_set_speed_conv)

  @property
  def v_cruise_cluster_below_confirm_speed_threshold(self) -> bool:
    if self.CP.brand == 'rivian':
      return False  # the cluster set speed is not visible; nothing to confirm against
    return bool(self.v_cruise_cluster_conv < CONFIRM_SPEED_THRESHOLD[self.is_metric])

  def update_active_event(self, events_sp: EventsSP) -> None:
    if self.v_cruise_cluster_below_confirm_speed_threshold:
      events_sp.add(EventNameSP.speedLimitChanged)
    else:
      events_sp.add(EventNameSP.speedLimitActive)

  @property
  def approaching(self) -> bool:
    """Slowing ahead of a lower limit that begins `distance` metres on (the resolver hands it on early, with the distance).
    Not while a drop waits out its grace, is denied, or a kept speed replaces the limit: those drive another speed."""
    return self._has_speed_limit and self._distance > 0. and self._limit_before_approach > self._speed_limit_final_last and \
           not (self.speed_limit_pending or self.speed_limit_denied or self.pin_overrides)

  def _target_with_approach(self) -> float:
    # Follow the braking curve down to the new limit so the car is at it (plus offset) where it begins. The curve is never
    # above the limit that was being driven before, so handing a limit on early can't speed the car up.
    if self.approaching:
      return min(self._limit_before_approach, approach_speed(self._speed_limit_final_last, self._distance, self.v_ego))
    return self._speed_limit_final_last

  def _update_limit_before_approach(self) -> None:
    if not (self._has_speed_limit and self._distance > 0.) or self._limit_before_approach <= 0. or \
       self.speed_limit_pending or self.speed_limit_denied or self.pin_overrides:
      self._limit_before_approach = self._speed_limit_final_last if self._has_speed_limit else 0.
      self._posted_before_approach = self._applied_posted

  def get_v_target_from_control(self) -> float:
    if self._has_speed_limit:
      if self.pcm_op_long and self.is_enabled:
        return self._target_with_approach()
      if not self.pcm_op_long and self.is_active:
        return self._target_with_approach()

    # Fallback
    return V_CRUISE_UNSET

  # TODO-SP: SLA's own output_a_target for planner
  def get_a_target_from_control(self) -> float:
    return self.a_ego

  def update_params(self) -> None:
    if self.frame % int(PARAMS_UPDATE_PERIOD / DT_MDL) == 0:
      self.is_metric = self.params.get_bool("IsMetric")
      set_speed_limit_assist_availability(self.CP, self.CP_SP, self.params)
      self._mode_assist = self.params.get("SpeedLimitMode", return_default=True) == Mode.assist
    # Rivian: a tap on the speed limit sign pauses Assist for the rest of the drive (the setting is cleared at the
    # start of every drive). Read more often than the other settings so a tap takes effect within half a second.
    if self.CP.brand == "rivian" and self.CP.openpilotLongitudinalControl and self.frame % int(PAUSE_UPDATE_PERIOD / DT_MDL) == 0:
      self._paused = self.params.get_bool(PAUSE_PARAM)
    self.enabled = self._mode_assist and not self._paused

  def invalidate_buttons(self):
    # A stale stream, or its first snapshot on recovery, cannot authorize a proposed speed.
    self._release_toggle_prev = None
    self._deny_request = self._pin_request = self._undeny_request = False

  def update_buttons(self, release_toggle: int) -> None:
    if self._release_toggle_prev is None:
      self._release_toggle_prev = release_toggle
      return
    released = self._release_toggle_prev ^ release_toggle
    self._release_toggle_prev = release_toggle
    if not released:
      return
    now = time.monotonic()
    if any((released >> b) & 1 for b in CRUISE_BUTTONS_PLUS):
      self._plus_hold = max(self._plus_hold, now + CRUISE_BUTTON_CONFIRM_HOLD)
    if any((released >> b) & 1 for b in CRUISE_BUTTONS_MINUS):
      self._minus_hold = max(self._minus_hold, now + CRUISE_BUTTON_CONFIRM_HOLD)

    # consumed by the next update() (plannerd polls buttons faster than modelV2 arrives)
    if any((released >> b) & 1 for b in DENY_BUTTONS):
      self._deny_request = True
    if any((released >> b) & 1 for b in UNDENY_BUTTONS):
      self._undeny_request = True
    if any((released >> b) & 1 for b in PIN_BUTTONS):
      self._pin_request = True

  @property
  def assist_selected(self) -> bool:
    return self._mode_assist

  @property
  def deny_supported(self) -> bool:
    return self.CP.brand == 'rivian'

  @property
  def speed_limit_denied(self) -> bool:
    return self._denied_limit > 0.

  @property
  def speed_limit_pending(self) -> bool:
    return self._pending_limit > 0.

  @property
  def speed_kept(self) -> bool:
    return self._kept_speed > 0.

  @property
  def pin_overrides(self) -> bool:
    """A pinned speed is replacing the limit it was set over (rather than only capping later limits)."""
    return self.speed_kept and self._kept_overrides

  @property
  def kept_speed(self) -> float:
    return self._kept_speed

  @property
  def pending_limit(self) -> float:
    return self._pending_limit

  @property
  def pending_time_left(self) -> float:
    return self._pending_time_left

  @property
  def held_limit(self) -> float:
    """The limit being driven to instead of the posted one (while a drop is pending or denied), else 0."""
    return self._applied_limit if (self.speed_limit_pending or self.speed_limit_denied) else 0.

  @property
  def confirm(self) -> bool:
    """The pending limit is a big drop waiting for a stalk-down tap, or the denied one is a big drop a tap still takes."""
    return (self.speed_limit_pending and self._pending_confirm) or (self.speed_limit_denied and self._denied_unconfirmed)

  @property
  def posted_limit(self) -> float:
    """The posted limit (without the offset) of the limit being driven, 0 if unknown (a pinned speed)."""
    return self._applied_posted

  @property
  def held_posted_limit(self) -> float:
    """held_limit as posted, without the offset."""
    return self._applied_posted if self.held_limit > 0. else 0.

  @property
  def new_posted_limit(self) -> float:
    """The posted limit that is waiting (pending) or being ignored (denied), without the offset, else 0."""
    if self.speed_limit_pending:
      return self._pending_posted
    if self.speed_limit_denied:
      return self._denied_posted
    return 0.

  def _limit_conv(self, v: float) -> int:
    return round(v * (CV.MS_TO_KPH if self.is_metric else CV.MS_TO_MPH))

  def _apply_deny(self, speed_limit_final_last: float) -> float:
    """Returns the limit SLA should drive to. On a stock-harness Rivian:
    - a lower posted limit is held off for DROP_GRACE_PERIOD (the previous limit is kept meanwhile), unless the truck is
      already at or under it;
    - a stalk-down tap within DENY_WINDOW of a drop, or RAISE_DENY_WINDOW of a raise, keeps the previous limit until a
      different one is posted;
    - a full stalk-down hold pins the current speed (see PIN_BUTTONS); any other stalk-down tap clears the pin."""
    deny, undeny, pin = self._deny_request, self._undeny_request, self._pin_request
    self._deny_request = self._undeny_request = self._pin_request = False
    if self.guarded:
      # The same tap cannot release a pin or accept a big drop AND authorize a higher speed.
      self.accept_request = deny and not (pin or self.speed_kept or self.confirm or self.speed_limit_pending)
      if not self.enabled:
        deny = False
        self._kept_speed, self._kept_overrides = 0., False
        pin = False
    if not self.deny_supported:
      return speed_limit_final_last

    limit = speed_limit_final_last
    # the posted limit (without the offset) that goes with it: the resolver's current one, else the last one it gave
    if self._speed_limit > 0.:
      self._raw_posted = self._speed_limit
    elif limit <= 0.:
      self._raw_posted = 0.

    if not self.long_enabled or (self.guarded and not self.enabled):
      # grace, deny and pin only apply while engaged: on (re-)engage the posted limit applies at once
      self._raw_limit_prev = self._applied_limit = self._limit_before_change = self._raw_before_change = limit
      self._applied_posted = self._posted_before_change = self._raw_posted
      self._limit_change_frame = -1
      self._denied_limit = self._held_limit = 0.
      self._pending_limit, self._pending_time_left = 0., 0.
      self._pending_confirm = self._denied_unconfirmed = False
      self._confirmed_limit = 0.
      self._kept_speed, self._kept_overrides = 0., False
      return limit

    # The raw reading still identifies a sign change. An unaccepted proposal cannot
    # become the reference for a drop, a held-speed alert, an approach or a pin.
    ceiling = self.accepted_ceiling if self.guarded else None
    if ceiling is not None:
      if self._applied_limit > ceiling:
        self._applied_limit, self._applied_posted = ceiling, 0.
      self._limit_before_approach = min(self._limit_before_approach, ceiling)

    if abs(limit - self._raw_limit_prev) > 0.1:
      # measured against what was actually being driven, so a pending or denied limit is never "the previous one"
      self._limit_before_change = self._applied_limit
      self._posted_before_change = self._applied_posted
      # a raise the driver refused was never the road's limit, so the next drop is measured from the one that was kept
      raise_denied = self.speed_limit_denied and self._denied_limit > self._held_limit
      self._raw_before_change = self._held_limit if raise_denied else self._raw_limit_prev
      if ceiling is not None:
        self._raw_before_change = min(self._raw_before_change, ceiling)
      # a raise in the middle of an approach: the truck was still on its way down from the limit before that
      self._raise_from, self._raise_from_posted = self._applied_limit, self._applied_posted
      if self._approaching_prev:
        self._raise_from, self._raise_from_posted = self._limit_before_approach, self._posted_before_approach
      self._raise_from_pin = self.speed_kept and self._raise_from >= self._kept_speed - 0.1
      self._limit_change_frame = self.frame
      self._raw_limit_prev = limit
      self._change_seen_ahead = self._distance > 0.
      self._change_under_limit = self.v_ego <= limit + DROP_UNDER_LIMIT_MARGIN
      self._kept_overrides = False  # a new limit: the pin is only a ceiling from here on
      self._confirmed_limit = 0.

    since_change = (self.frame - self._limit_change_frame) * DT_MDL if self._limit_change_frame >= 0 else float('inf')
    before = self._limit_before_change
    is_change = limit > 0. and before > 0. and abs(limit - before) > 0.1
    # a limit within MIN_LIMIT_CHANGE of the one being driven is left alone (see MIN_LIMIT_CHANGE)
    is_tiny = is_change and abs(self._limit_conv(limit) - self._limit_conv(before)) <= MIN_LIMIT_CHANGE[self.is_metric]
    is_change = is_change and not is_tiny
    is_drop = is_change and limit < before
    # not while a pinned speed is being driven: there the tap clears the pin, as its alert says
    is_raise = is_change and self._limit_conv(limit) - self._limit_conv(self._raise_from) > MIN_LIMIT_CHANGE[self.is_metric] and \
               not self.pin_overrides and not (self.speed_kept and self._raise_from_pin)
    # measured from the previous posted limit, not a pinned speed (a pin over a stuck town limit isn't a limit)
    is_big_drop = is_drop and self._raw_before_change - limit >= BIG_DROP_RATIO * self._raw_before_change and \
                  not self._change_seen_ahead
    confirmed = is_big_drop and abs(limit - self._confirmed_limit) <= 0.1

    # a posted limit other than the denied one ends the deny
    if self.speed_limit_denied and abs(limit - self._denied_limit) > 0.1:
      self._denied_limit = 0.
      self._denied_unconfirmed = False

    asking = is_big_drop and not confirmed and not self.speed_limit_denied

    if self.guarded:
      # On this port a short tap accepts a prompted drop, never rejects one.
      if deny and self.speed_kept and not asking and not self._denied_unconfirmed:
        self._kept_speed, self._kept_overrides = 0., False
      deny = deny and (asking or self._denied_unconfirmed) and self.confirm and not pin and since_change >= 0.5
    if undeny:
      self._denied_limit = 0.
    elif deny and self.is_enabled and (asking or (self.speed_limit_denied and self._denied_unconfirmed)):
      # a stalk-down tap takes a big drop: while it asks, or after it went by without one
      self._denied_limit = 0.
      self._denied_unconfirmed = False
      self._confirmed_limit = limit
      confirmed, asking = True, False
    elif not self.guarded and deny and self.is_enabled and is_drop and since_change <= DENY_WINDOW:
      self._denied_limit = limit
      self._held_limit = before
      self._held_posted = self._posted_before_change
      self._denied_posted = self._raw_posted
      self._denied_unconfirmed = False
      self._confirmed_limit = 0.
    elif not self.guarded and deny and self.is_enabled and is_raise and since_change <= RAISE_DENY_WINDOW:
      self._denied_limit = limit
      self._held_limit = self._raise_from
      self._held_posted = 0. if self._raise_from_pin else self._raise_from_posted
      self._denied_posted = self._raw_posted
    elif deny and not self.guarded:
      # back to map and vision limits
      self._denied_limit = 0.
      self._denied_unconfirmed = False
      self._kept_speed, self._kept_overrides = 0., False
      if is_big_drop:
        self._confirmed_limit = limit  # the tap that lets go of the old limit takes the big drop too
        confirmed, asking = True, False

    if asking and since_change + DT_MDL >= CONFIRM_WINDOW:
      # no tap: keep the previous limit, until a tap takes the new one or a different one is posted
      self._denied_limit = limit
      self._held_limit = before
      self._held_posted = self._posted_before_change
      self._denied_posted = self._raw_posted
      self._denied_unconfirmed = True
      asking = False

    if pin and self.is_enabled and not (self.guarded and asking):
      speed_conv = CV.MS_TO_KPH if self.is_metric else CV.MS_TO_MPH
      v_pin = round(self.v_ego * speed_conv) / speed_conv
      if self.guarded and self._applied_limit > 0.:
        v_pin = min(v_pin, self._applied_limit)
      if ceiling is not None:
        v_pin = min(v_pin, ceiling)
      if v_pin >= LIMIT_MIN_SPEED:
        self._kept_speed, self._kept_overrides = v_pin, True
        self._denied_limit = 0.  # the pin replaces an earlier deny
        self._denied_unconfirmed = False

    self._pending_confirm = False
    if self.speed_limit_denied:
      out, posted = self._held_limit, self._held_posted
      self._pending_limit, self._pending_time_left = 0., 0.
    elif self.pin_overrides:
      out, posted = self._kept_speed, 0.
      self._pending_limit, self._pending_time_left = 0., 0.
    elif asking:
      out, posted = before, self._posted_before_change
      self._pending_limit, self._pending_time_left = limit, CONFIRM_WINDOW - since_change
      self._pending_posted = self._raw_posted
      self._pending_confirm = True
    elif is_drop and not confirmed and since_change < DROP_GRACE_PERIOD and not self._change_seen_ahead and \
         not self._change_under_limit:
      out, posted = before, self._posted_before_change
      self._pending_limit, self._pending_time_left = limit, DROP_GRACE_PERIOD - since_change
      self._pending_posted = self._raw_posted
    elif is_tiny:
      out, posted = before, self._posted_before_change
      self._pending_limit, self._pending_time_left = 0., 0.
    else:
      out, posted = limit, self._raw_posted
      self._pending_limit, self._pending_time_left = 0., 0.

    if self.speed_kept:
      out = min(out, self._kept_speed)  # the pin is a ceiling

    self._applied_limit = out
    self._applied_posted = posted
    return out

  def _get_button_release(self, req_plus: bool, req_minus: bool) -> bool:
    now = time.monotonic()
    if req_plus and now <= self._plus_hold:
      self._plus_hold = 0.
      return True
    elif req_minus and now <= self._minus_hold:
      self._minus_hold = 0.
      return True

    # expired
    if now > self._plus_hold:
      self._plus_hold = 0.
    if now > self._minus_hold:
      self._minus_hold = 0.
    return False

  def update_calculations(self, v_cruise_cluster: float) -> None:
    speed_conv = CV.MS_TO_KPH if self.is_metric else CV.MS_TO_MPH
    self.v_cruise_cluster = v_cruise_cluster

    # Update current velocity offset (error)
    self.v_offset = self._speed_limit_final_last - self.v_ego

    self.speed_limit_final_last_conv = round(self._speed_limit_final_last * speed_conv)
    self.v_cruise_cluster_conv = round(self.v_cruise_cluster * speed_conv)

    cst_low, cst_high = PCM_LONG_REQUIRED_MAX_SET_SPEED[self.is_metric]
    pcm_long_required_max = cst_low if self._has_speed_limit and self.speed_limit_final_last_conv < CONFIRM_SPEED_THRESHOLD[self.is_metric] else \
                            cst_high
    pcm_long_required_max_set_speed_conv = round(pcm_long_required_max * speed_conv)

    self.target_set_speed_conv = pcm_long_required_max_set_speed_conv if self.pcm_op_long else self.speed_limit_final_last_conv

  @property
  def apply_confirm_speed_threshold(self) -> bool:
    if self.CP.brand == 'rivian':
      return False  # no confirmation prompts on a stock-harness Rivian
    # below CST: always require user confirmation
    if self.v_cruise_cluster_below_confirm_speed_threshold:
      return True

    # at/above CST:
    # - new speed limit >= CST: auto change
    # - new speed limit < CST: user confirmation required
    return bool(self.speed_limit_final_last_conv < CONFIRM_SPEED_THRESHOLD[self.is_metric])

  def get_current_acceleration_as_target(self) -> float:
    return self.a_ego

  def get_adapting_state_target_acceleration(self) -> float:
    if self._distance > 0:
      return (self._speed_limit_final_last ** 2 - self.v_ego ** 2) / (2. * self._distance)

    return self.v_offset / float(ModelConstants.T_IDXS[CONTROL_N])

  def get_active_state_target_acceleration(self) -> float:
    return self.v_offset / float(ModelConstants.T_IDXS[CONTROL_N])

  def _update_confirmed_state(self):
    if self._has_speed_limit:
      if self.v_offset < LIMIT_SPEED_OFFSET_TH:
        self.state = SpeedLimitAssistState.adapting
      else:
        self.state = SpeedLimitAssistState.active
    else:
      self.state = SpeedLimitAssistState.pending

  def _update_non_pcm_long_confirmed_state(self) -> bool:
    if self.target_set_speed_confirmed:
      return True

    if self.state != SpeedLimitAssistState.preActive:
      return False

    req_plus, req_minus = compare_cluster_target(self.v_cruise_cluster, self._speed_limit_final_last, self.is_metric)

    return self._get_button_release(req_plus, req_minus)

  def update_state_machine_pcm_op_long(self):
    self.long_engaged_timer = max(0, self.long_engaged_timer - 1)
    self.pre_active_timer = max(0, self.pre_active_timer - 1)

    # ACTIVE, ADAPTING, PENDING, PRE_ACTIVE, INACTIVE
    if self.state != SpeedLimitAssistState.disabled:
      if not self.long_enabled or not self.enabled:
        self.state = SpeedLimitAssistState.disabled

      else:
        # ACTIVE
        if self.state == SpeedLimitAssistState.active:
          if self.v_cruise_cluster_changed:
            self.state = SpeedLimitAssistState.inactive
          elif self.speed_limit_changed and self.apply_confirm_speed_threshold:
            self.state = SpeedLimitAssistState.preActive
            self.pre_active_timer = int(PRE_ACTIVE_GUARD_PERIOD[self.pcm_op_long] / DT_MDL)
          elif self._has_speed_limit and self.v_offset < LIMIT_SPEED_OFFSET_TH:
            self.state = SpeedLimitAssistState.adapting

        # ADAPTING
        elif self.state == SpeedLimitAssistState.adapting:
          if self.v_cruise_cluster_changed:
            self.state = SpeedLimitAssistState.inactive
          elif self.speed_limit_changed and self.apply_confirm_speed_threshold:
            self.state = SpeedLimitAssistState.preActive
            self.pre_active_timer = int(PRE_ACTIVE_GUARD_PERIOD[self.pcm_op_long] / DT_MDL)
          elif self.v_offset >= LIMIT_SPEED_OFFSET_TH:
            self.state = SpeedLimitAssistState.active

        # PENDING
        elif self.state == SpeedLimitAssistState.pending:
          if self.target_set_speed_confirmed:
            self._update_confirmed_state()
          elif self.speed_limit_changed:
            self.state = SpeedLimitAssistState.preActive
            self.pre_active_timer = int(PRE_ACTIVE_GUARD_PERIOD[self.pcm_op_long] / DT_MDL)

        # PRE_ACTIVE
        elif self.state == SpeedLimitAssistState.preActive:
          if self.target_set_speed_confirmed:
            self._update_confirmed_state()
          elif self.pre_active_timer <= 0:
            # Timeout - session ended
            self.state = SpeedLimitAssistState.inactive

        # INACTIVE
        elif self.state == SpeedLimitAssistState.inactive:
          pass

    # DISABLED
    elif self.state == SpeedLimitAssistState.disabled:
      if self.long_enabled and self.enabled:
        # start or reset preActive timer if initially enabled or manual set speed change detected
        if not self.long_enabled_prev or self.v_cruise_cluster_changed:
          self.long_engaged_timer = int(DISABLED_GUARD_PERIOD / DT_MDL)

        elif self.long_engaged_timer <= 0:
          if self.target_set_speed_confirmed:
            self._update_confirmed_state()
          elif self._has_speed_limit:
            self.state = SpeedLimitAssistState.preActive
            self.pre_active_timer = int(PRE_ACTIVE_GUARD_PERIOD[self.pcm_op_long] / DT_MDL)
          else:
            self.state = SpeedLimitAssistState.pending

    enabled = self.state in ENABLED_STATES
    active = self.state in ACTIVE_STATES

    return enabled, active

  def update_state_machine_non_pcm_long(self):
    self.long_engaged_timer = max(0, self.long_engaged_timer - 1)
    self.pre_active_timer = max(0, self.pre_active_timer - 1)

    # ACTIVE, ADAPTING, PENDING, PRE_ACTIVE, INACTIVE
    if self.state != SpeedLimitAssistState.disabled:
      if not self.long_enabled or not self.enabled:
        self.state = SpeedLimitAssistState.disabled

      else:
        # ACTIVE
        if self.state == SpeedLimitAssistState.active:
          if self.v_cruise_cluster_changed:
            self.state = SpeedLimitAssistState.inactive

          elif self.speed_limit_changed and self.apply_confirm_speed_threshold:
            self.state = SpeedLimitAssistState.preActive
            self.pre_active_timer = int(PRE_ACTIVE_GUARD_PERIOD[self.pcm_op_long] / DT_MDL)

        # PRE_ACTIVE
        elif self.state == SpeedLimitAssistState.preActive:
          if self._update_non_pcm_long_confirmed_state():
            self.state = SpeedLimitAssistState.active
          elif self.pre_active_timer <= 0:
            # Timeout - session ended
            self.state = SpeedLimitAssistState.inactive

        # INACTIVE
        elif self.state == SpeedLimitAssistState.inactive:
          if self.speed_limit_changed:
            self.state = SpeedLimitAssistState.preActive
            self.pre_active_timer = int(PRE_ACTIVE_GUARD_PERIOD[self.pcm_op_long] / DT_MDL)
          elif self._update_non_pcm_long_confirmed_state():
            self.state = SpeedLimitAssistState.active

    # DISABLED
    elif self.state == SpeedLimitAssistState.disabled:
      if self.long_enabled and self.enabled:
        # start or reset preActive timer if initially enabled or manual set speed change detected
        if not self.long_enabled_prev or self.v_cruise_cluster_changed:
          self.long_engaged_timer = int(DISABLED_GUARD_PERIOD / DT_MDL)

        elif self.long_engaged_timer <= 0:
          if self._update_non_pcm_long_confirmed_state():
            self.state = SpeedLimitAssistState.active
          elif self._has_speed_limit:
            self.state = SpeedLimitAssistState.preActive
            self.pre_active_timer = int(PRE_ACTIVE_GUARD_PERIOD[self.pcm_op_long] / DT_MDL)
          else:
            self.state = SpeedLimitAssistState.inactive

    enabled = self.state in ENABLED_STATES
    active = self.state in ACTIVE_STATES

    return enabled, active

  def _update_events_deny(self, events_sp: EventsSP) -> None:
    """Rivian: notify on the limit actually applied (not the raw posted one), plus the pending-drop and deny cues."""
    # No speedLimitPending ("Auto adjusting to last speed limit") here: Assist only enters pending with no limit at all, not
    # even a last one, so there is nothing to adjust to (12-20 drive: it showed at an engage, then 38 s passed with no limit).
    # Assist waits in pending silently; when a limit comes, its own "Speed limit" alert says so.

    if self.is_enabled:
      if self.speed_limit_pending:
        events_sp.add(EventNameSP.speedLimitDropConfirm if self._pending_confirm else EventNameSP.speedLimitDropPending)
      if self.speed_limit_denied and not self._denied_prev:
        events_sp.add(EventNameSP.speedLimitDenied)
      if self.speed_kept and abs(self._kept_speed - self._kept_prev) > 0.1:
        events_sp.add(EventNameSP.speedLimitSpeedKept)

    # Higher proposals get their own cue once stable. Retain direct-drop cues,
    # without repeating the countdown or announcing an unaccepted reading.
    if self.guarded and (self.accepted_ceiling is None or self._applied_limit > self.accepted_ceiling):
      return
    if self.is_active and not self.speed_limit_pending and not self.speed_limit_denied and not self.pin_overrides:
      if self._state_prev not in ACTIVE_STATES:
        self.update_active_event(events_sp)
      elif self._applied_limit > 0 and abs(self._applied_limit - self._applied_limit_prev) > 0.1:
        if not self._pending_prev:  # the countdown alert just told the driver, don't repeat it
          self.update_active_event(events_sp)

  def update_events(self, events_sp: EventsSP) -> None:
    if self.deny_supported:
      self._update_events_deny(events_sp)
      return

    if self.state == SpeedLimitAssistState.preActive:
      events_sp.add(EventNameSP.speedLimitPreActive)

    if self.state == SpeedLimitAssistState.pending and self._state_prev != SpeedLimitAssistState.pending:
      events_sp.add(EventNameSP.speedLimitPending)

    if self.is_active:
      if self._state_prev not in ACTIVE_STATES:
        self.update_active_event(events_sp)

      # only notify if we acquire a valid speed limit
      # do not check has_speed_limit here
      elif self._speed_limit != self.speed_limit_prev:
        if self.speed_limit_prev <= 0:
          self.update_active_event(events_sp)
        elif self.speed_limit_prev > 0 and self._speed_limit > 0:
          self.update_active_event(events_sp)

  def update(self, long_enabled: bool, long_override: bool, v_ego: float, a_ego: float, v_cruise_cluster: float, speed_limit: float,
             speed_limit_final_last: float, has_speed_limit: bool, distance: float, events_sp: EventsSP) -> None:
    self.long_enabled = long_enabled
    self.v_ego = v_ego
    self.a_ego = a_ego

    self._has_speed_limit = has_speed_limit
    self._speed_limit = speed_limit
    self._distance = distance

    self.update_params()
    self._speed_limit_final_last = self._apply_deny(speed_limit_final_last)
    self.update_calculations(v_cruise_cluster)

    self._state_prev = self.state
    if self.pcm_op_long:
      self.is_enabled, self.is_active = self.update_state_machine_pcm_op_long()
    else:
      self.is_enabled, self.is_active = self.update_state_machine_non_pcm_long()

    self.update_events(events_sp)

    # Update change tracking variables
    self.speed_limit_prev = self._speed_limit
    self.v_cruise_cluster_prev = self.v_cruise_cluster
    self.long_enabled_prev = self.long_enabled
    self.prev_target_set_speed_conv = self.target_set_speed_conv
    self.prev_v_cruise_cluster_conv = self.v_cruise_cluster_conv
    self.prev_speed_limit_final_last_conv = self.speed_limit_final_last_conv
    self._applied_limit_prev = self._applied_limit
    self._denied_prev = self.speed_limit_denied
    self._pending_prev = self.speed_limit_pending
    self._kept_prev = self._kept_speed

    self.output_v_target = self.get_v_target_from_control()
    self.output_a_target = self.get_a_target_from_control()
    self._approaching_prev = self.approaching
    self._update_limit_before_approach()

    self.frame += 1
