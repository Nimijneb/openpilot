import numpy as np

from openpilot.common.constants import CV
from openpilot.common.params import Params
from openpilot.common.realtime import DT_MDL

MAX_BOOST = (0.7, 0.5, 0.3)  # m/s^2 above the model, by driving personality: aggressive, standard, relaxed. comma's accel boost counts toward it
MIN_SPEED = LEAD_MIN_SPEED = 5 * CV.MPH_TO_MS  # also the floor for the grace after a lead we braked for leaves, see below
LAT_ACCEL_FADE, MAX_LAT_ACCEL = 0.5, 1.0  # m/s^2, the cap shrinks to 0 through a turn, off above
MODEL_SLOWING, MODEL_BRAKING = -0.1, -0.5  # m/s^2, the cap shrinks from full at a -0.1 model slow-down to 0 at -0.5, braking drops it at once
RAMP_UP, RAMP_DOWN = 0.5, 1.5  # m/s^3
GRACE, GRACE_MARGIN, GRACE_JERK = 3., 0.5, 1.2  # s, m/s^2 of extra model braking it rides through, m/s^3, see below
# m/s the model's plan drops below the truck's speed within its horizon: a red light, a stop sign or traffic ahead. The cap
# shrinks from full at 1.5 to 0 at 3 (about 3 to 7 mph), and past 3 the boost and any grace end at once, so the model's own
# early, gentle slow-down for a light is kept instead of being cancelled until it has to brake hard.
PLAN_SLOWDOWN = (1.5, 3.0)
PLAN_SLOWDOWN_TAU = 0.5  # s the remembered slowdown takes to fade, so a one-frame blip in the plan can't pulse the boost
# A lead only counts as gone once it has stayed gone this long: detection flickers (most under 0.45 s in the 12-11 drive) start
# no grace. Nor does a lead we were closing on faster than LEAD_CLOSING, since that one was most likely lost, not gone.
LEAD_GONE, LEAD_CLOSING = 0.5, -1.0  # s, m/s


class SetSpeedAssist:
  """Raises only the model's accel toward the cruise ramp, which tapers to 0 at the set speed. Lead MPC and cruise stay in the min(), model braking wins."""
  def __init__(self):
    self.params, self.enabled, self.frame, self.boost = Params(), False, 0, 0.
    self.engaged, self.lead, self.grace, self.floor, self.ramp, self.v_min = False, False, 0., 0., 0., MIN_SPEED
    self.plan_slowdown = 0.
    self.lead_gone, self.lead_v_rel, self.lead_left_braking, self.grace_lead = 0., 0., False, False

  def update(self, sm, a_e2e: float, a_cruise: float, limit_dropping: bool = False, boosted: float = 0.) -> float:
    """boosted: the part of a_e2e that comma's personality accel boost already added (EVPilot cf14dea)."""
    if self.frame % int(1. / DT_MDL) == 0:
      self.enabled = self.params.get_bool("SetSpeedAssist")
    self.frame += 1

    cs, action, engaged, lead = sm['carState'], sm['modelV2'].action, sm['selfdriveState'].enabled, sm['radarState'].leadOne.present
    v, a_ego = cs.vEgo, cs.aEgo
    lat_accel = abs(action.desiredCurvature) * v ** 2
    ok = self.enabled and engaged and not action.shouldStop and lat_accel < MAX_LAT_ACCEL
    allowed = ok and v > MIN_SPEED

    # How far the model plans to slow below the truck's speed: kept at its peak and let go slowly
    plan_v = list(getattr(getattr(sm['modelV2'], 'velocity', None), 'x', None) or [])
    slowdown = max(v - min(plan_v), 0.) if plan_v else 0.
    self.plan_slowdown = max(slowdown, self.plan_slowdown * (1. - DT_MDL / PLAN_SLOWDOWN_TAU))
    slowing_ahead = self.plan_slowdown >= PLAN_SLOWDOWN[1] or limit_dropping  # a lower speed limit coming: don't push toward the old one
    cap_max = max(MAX_BOOST[sm['selfdriveState'].personality.raw] - boosted, 0.)  # top up to the cap, don't stack on comma's boost

    # Grace: the model carries a slowdown in progress at an engage, or when a lead we braked for leaves, forward and deepens it
    # at first. For a few seconds a ramp from the truck's accel up to the cruise ramp leads instead, while the model brakes no
    # harder than the truck was then plus a margin; harder braking or a stop hands back at once.
    lead_one = sm['radarState'].leadOne
    if lead:
      self.lead_gone, self.lead_v_rel = 0., getattr(lead_one, 'vRel', 0.)
    elif self.lead:
      self.lead_gone, self.lead_left_braking = DT_MDL, a_ego < MODEL_SLOWING  # just left: start timing the gap
    elif self.lead_gone > 0.:
      self.lead_gone += DT_MDL
    gone_long_enough = self.lead_gone >= LEAD_GONE - 1e-6 > self.lead_gone - DT_MDL  # true on the one frame it passes LEAD_GONE
    lead_left = not lead and self.lead_left_braking and self.lead_v_rel >= LEAD_CLOSING and gone_long_enough
    if (engaged and not self.engaged) or lead_left:
      ramp = max(a_ego, a_e2e + self.boost) if lead_left else a_ego  # a lead leaving mid-boost never steps the accel down
      self.grace, self.floor, self.ramp, self.v_min = GRACE, min(a_e2e, a_ego) - GRACE_MARGIN, ramp, LEAD_MIN_SPEED if lead_left else MIN_SPEED
      self.grace_lead = lead_left  # a grace for a lead that left ends if it comes back
    self.engaged, self.lead = engaged, lead
    self.grace = self.grace - DT_MDL if ok and v > self.v_min and a_e2e >= self.floor and not slowing_ahead and not (lead and self.grace_lead) else 0.
    if self.grace > 0 and a_e2e < MODEL_SLOWING:  # carried as a boost, so it hands back to the model smoothly once the braking fades out
      self.ramp = min(self.ramp + GRACE_JERK * DT_MDL, a_cruise)
      self.boost = float(np.clip(self.ramp - a_e2e, 0., cap_max))  # never more than the personality's usual boost
      return a_e2e + self.boost

    if a_e2e < MODEL_BRAKING or action.shouldStop or slowing_ahead:
      self.boost = 0.
    else:
      # Proportional, not cutoffs: the model slows a little as the boost speeds it past what it wants, and hard gates there and in turns pulsed
      cap = cap_max * float(np.interp(a_e2e, [MODEL_BRAKING, MODEL_SLOWING], [0., 1.]) *
                                                                    np.interp(lat_accel, [LAT_ACCEL_FADE, MAX_LAT_ACCEL], [1., 0.]) *
                                                                    np.interp(self.plan_slowdown, PLAN_SLOWDOWN, [1., 0.]))
      target = float(np.clip(a_cruise - a_e2e, 0., cap)) if allowed else 0.
      self.boost = float(np.clip(target, self.boost - RAMP_DOWN * DT_MDL, self.boost + RAMP_UP * DT_MDL))
    return a_e2e + self.boost
