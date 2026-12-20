from types import SimpleNamespace

import pytest

from openpilot.common.constants import CV
from openpilot.common.params import Params
from openpilot.common.realtime import DT_MDL
from openpilot.sunnypilot.selfdrive.controls.lib.set_speed_assist import GRACE, GRACE_JERK, LEAD_GONE, MAX_BOOST, PLAN_SLOWDOWN, RAMP_DOWN, \
  RAMP_UP, SetSpeedAssist

GAP = round(LEAD_GONE / DT_MDL)  # frames a lead has to stay gone before it counts as gone


def run(ssa, frames, a_e2e=0.1, a_cruise=1.2, v_mph=40., should_stop=False, curvature=0., enabled=True, personality=0, a_ego=0., lead=False,
        plan_drop_mph=0., v_rel=0., limit_dropping=False, boosted=0.):
  v = v_mph * CV.MPH_TO_MS
  plan = [v - plan_drop_mph * CV.MPH_TO_MS * i / 32 for i in range(33)]  # the model's planned speed over its horizon
  sm = {'carState': SimpleNamespace(vEgo=v, aEgo=a_ego),
        'selfdriveState': SimpleNamespace(enabled=enabled, personality=SimpleNamespace(raw=personality)),
        'modelV2': SimpleNamespace(action=SimpleNamespace(shouldStop=should_stop, desiredCurvature=curvature), velocity=SimpleNamespace(x=plan)),
        'radarState': SimpleNamespace(leadOne=SimpleNamespace(present=lead, vRel=v_rel))}
  return [ssa.update(sm, a_e2e, a_cruise, limit_dropping=limit_dropping, boosted=boosted) for _ in range(frames)][-1]


@pytest.mark.parametrize("on, personality", [(True, 0), (True, 1), (True, 2), (False, 0)])
def test_ramps_to_the_personality_cap_under_cruise(on, personality):
  Params().put_bool("SetSpeedAssist", on)
  ssa = SetSpeedAssist()
  assert run(ssa, 1, personality=personality) == pytest.approx(0.1 + RAMP_UP * DT_MDL * on)
  assert run(ssa, 100, personality=personality) == pytest.approx(0.1 + MAX_BOOST[personality] * on)
  assert run(ssa, 100, a_cruise=0.35, personality=personality) == pytest.approx(0.35 if on else 0.1)  # never above the cruise ramp


@pytest.mark.parametrize("boosted, extra", [(0.3, 0.4), (0.7, 0.), (1.0, 0.)])
def test_counts_commas_boost_toward_the_cap(boosted, extra):
  # a_e2e already holds comma's personality boost; SSA only tops up to its aggressive cap of 0.7 above the model (EVPilot cf14dea)
  Params().put_bool("SetSpeedAssist", True)
  a_model = 0.1
  assert run(SetSpeedAssist(), 200, a_e2e=a_model + boosted, a_cruise=2.0, boosted=boosted) == pytest.approx(a_model + boosted + extra)


@pytest.mark.parametrize("kw, at_once", [({"a_e2e": -0.6}, True), ({"a_e2e": -0.5}, False), ({"should_stop": True}, True), ({"v_mph": 4.}, False),
                                         ({"a_cruise": -0.3}, False), ({"curvature": 0.01}, False), ({"enabled": False}, False)])
def test_backs_off(kw, at_once):
  Params().put_bool("SetSpeedAssist", True)
  ssa = SetSpeedAssist()
  run(ssa, 100)
  a_e2e = kw.get("a_e2e", 0.1)
  assert (run(ssa, 1, **kw) == pytest.approx(a_e2e)) == at_once
  assert run(ssa, 100, **kw) == pytest.approx(a_e2e)


@pytest.mark.parametrize("v_mph, active", [(4., False), (6., True), (10., True), (19., True)])
def test_works_down_to_5_mph(v_mph, active):
  Params().put_bool("SetSpeedAssist", True)
  ssa = SetSpeedAssist()
  assert (run(ssa, 100, v_mph=v_mph) > 0.1 + 0.01) == active


@pytest.mark.parametrize("a_e2e, share", [(0.1, 1.), (-0.1, 1.), (-0.2, 0.75), (-0.3, 0.5), (-0.4, 0.25)])
def test_a_model_slow_down_shrinks_the_cap_in_proportion(a_e2e, share):
  Params().put_bool("SetSpeedAssist", True)
  ssa = SetSpeedAssist()
  assert run(ssa, 100, a_e2e=a_e2e, a_cruise=2.0) == pytest.approx(a_e2e + MAX_BOOST[0] * share)


def test_the_model_drifting_past_minus_0_1_trims_the_boost_without_a_drop():
  Params().put_bool("SetSpeedAssist", True)
  ssa = SetSpeedAssist()
  run(ssa, 100, a_e2e=0.1, a_cruise=2.0)
  boosts = []
  for a_e2e in [0.1 - 0.01 * i for i in range(31)]:  # the model eases from +0.1 to -0.2 over 1.5 s, as on route 86a69c7afc58c683/28
    run(ssa, 1, a_e2e=a_e2e, a_cruise=2.0)
    boosts.append(ssa.boost)
  assert boosts[-1] == pytest.approx(MAX_BOOST[0] * 0.75)  # the old gate had it at 0 here
  assert all(b - a > -RAMP_DOWN * DT_MDL / 2 for b, a in zip(boosts[1:], boosts, strict=False))  # never drains at the full rate


@pytest.mark.parametrize("lat_accel, share", [(0.3, 1.), (0.5, 1.), (0.75, 0.5), (1.0, 0.)])
def test_a_turn_shrinks_the_cap_in_proportion(lat_accel, share):
  Params().put_bool("SetSpeedAssist", True)
  ssa = SetSpeedAssist()
  v = 40. * CV.MPH_TO_MS
  assert run(ssa, 100, a_cruise=2.0, curvature=lat_accel / v ** 2) == pytest.approx(0.1 + MAX_BOOST[0] * share)


def test_a_lead_leaving_mid_boost_does_not_step_the_accel_down():
  Params().put_bool("SetSpeedAssist", True)
  ssa = SetSpeedAssist()
  run(ssa, 100, a_e2e=-0.12, a_cruise=2.0, a_ego=-0.2, lead=True)  # boost near the cap, a lead far ahead, the truck easing off
  before = run(ssa, 1, a_e2e=-0.12, a_cruise=2.0, a_ego=-0.2, lead=True)
  assert run(ssa, 1, a_e2e=-0.12, a_cruise=2.0, a_ego=-0.2) >= before  # the lead leaves: grace starts from where we were


SLOWING = {"a_e2e": -0.8, "a_cruise": -0.5, "a_ego": -1.0}  # the model carries the truck's slowdown past the engage


def engaged_ssa():
  Params().put_bool("SetSpeedAssist", True)
  ssa = SetSpeedAssist()
  run(ssa, 1, enabled=False)
  return ssa


@pytest.mark.parametrize("after", [{"a_e2e": -1.6}, {"should_stop": True}, {"v_mph": 4.}])
def test_engage_grace_hands_back_at_once(after):
  ssa = engaged_ssa()
  assert run(ssa, 10, **SLOWING) == -0.5  # a ramp from the truck's accel up to the cruise ramp leads
  assert run(ssa, 10, **(SLOWING | {"a_e2e": -1.4})) == pytest.approx(-1.4 + MAX_BOOST[0])  # deeper: held up by the usual cap at most
  assert run(ssa, 1, **(SLOWING | after)) == after.get("a_e2e", -0.8)  # harder braking, a stop or low speed
  assert run(ssa, 1, **SLOWING) == -0.8  # and it never re-arms


def test_engage_grace_ends_after_the_window_and_fades_out_smoothly():
  ssa = engaged_ssa()
  assert run(ssa, int(GRACE / DT_MDL) - 1, **SLOWING) == -0.5
  assert run(ssa, 2, **SLOWING) == -0.8
  ssa = engaged_ssa()
  run(ssa, 10, **SLOWING)
  assert run(ssa, 1, a_e2e=-0.05, a_cruise=0.5) > -0.5  # braking faded out: no step down


def test_engage_grace_holds_a_slowdown_the_model_starts_after_the_engage():
  ssa = engaged_ssa()
  assert run(ssa, 1, a_e2e=-0.05, a_cruise=0.5) == pytest.approx(-0.05 + RAMP_UP * DT_MDL)  # not slowing yet: the usual ramp
  assert run(ssa, 10, a_e2e=-0.4, a_cruise=0.5, a_ego=-0.5) == pytest.approx(-0.4 + MAX_BOOST[0])


@pytest.mark.parametrize("a_ego, v_mph, grace", [(-1.0, 15., True), (-1.0, 8., True), (-1.0, 4., False), (0., 15., False)])
def test_grace_when_a_lead_we_braked_for_leaves(a_ego, v_mph, grace):
  ssa = engaged_ssa()
  run(ssa, int(GRACE / DT_MDL) + 10, a_e2e=-0.9, a_cruise=2.0, a_ego=a_ego, v_mph=v_mph, lead=True)  # past the engage grace
  assert run(ssa, GAP - 1, a_e2e=-0.6, a_cruise=2.0, a_ego=a_ego, v_mph=v_mph) == -0.6  # not gone long enough yet
  start = max(a_ego, -0.6 + ssa.boost)  # the truck's accel, or the model plus any boost we already had if higher
  out = run(ssa, 10, a_e2e=-0.6, a_cruise=2.0, a_ego=a_ego, v_mph=v_mph)  # the cruise ramp is far up: ramps from there instead
  want = min(start + 10 * GRACE_JERK * DT_MDL, -0.6 + MAX_BOOST[0])
  assert out == (pytest.approx(want) if grace else -0.6)  # below LEAD_MIN_SPEED or not braking: no grace


RED_LIGHT = 40.  # mph the plan drops: the model plans a stop for a light ahead


def test_a_red_light_ahead_keeps_the_models_gentle_slow_down():
  # at the set speed (cruise ramp 0) the model starts easing off for a light. Before, the boost cancelled -0.3 to 0
  Params().put_bool("SetSpeedAssist", True)
  ssa = SetSpeedAssist()
  run(ssa, 100, a_e2e=0.0, a_cruise=0.0)
  assert run(ssa, 100, a_e2e=-0.3, a_cruise=0.0) == pytest.approx(0.0)  # no stop in the plan: still held at the set speed
  assert run(ssa, 1, a_e2e=-0.3, a_cruise=0.0, plan_drop_mph=RED_LIGHT) == pytest.approx(-0.3)  # a stop in the plan: at once


@pytest.mark.parametrize("drop, share", [(0., 1.), (PLAN_SLOWDOWN[0], 1.), (sum(PLAN_SLOWDOWN) / 2, 0.5), (PLAN_SLOWDOWN[1] - 0.01, 0.)])
def test_a_planned_slow_down_shrinks_the_cap(drop, share):
  Params().put_bool("SetSpeedAssist", True)
  ssa = SetSpeedAssist()
  out = run(ssa, 200, a_cruise=2.0, plan_drop_mph=drop * CV.MS_TO_MPH)
  assert out == pytest.approx(0.1 + MAX_BOOST[0] * share, abs=0.01)


def test_a_light_ahead_ends_the_grace_after_a_lead_leaves():
  ssa = engaged_ssa()
  run(ssa, int(GRACE / DT_MDL) + 10, a_e2e=-0.9, a_cruise=2.0, a_ego=-1.0, v_mph=25., lead=True)
  assert run(ssa, GAP + 4, a_e2e=-0.6, a_cruise=2.0, a_ego=-1.0, v_mph=25.) > -0.6  # the lead leaves: grace rides through
  assert run(ssa, 1, a_e2e=-0.6, a_cruise=2.0, a_ego=-1.0, v_mph=25., plan_drop_mph=25.) == pytest.approx(-0.6)  # a stop ahead: model


def test_a_one_frame_blip_in_the_plan_does_not_pulse_the_boost():
  Params().put_bool("SetSpeedAssist", True)
  ssa = SetSpeedAssist()
  run(ssa, 200, a_cruise=2.0)
  run(ssa, 1, a_cruise=2.0, plan_drop_mph=RED_LIGHT)
  outs = [run(ssa, 1, a_cruise=2.0) for _ in range(40)]
  assert all(b >= a - 1e-9 for a, b in zip(outs, outs[1:], strict=False))  # comes back in one smooth climb
  assert outs[0] < 0.1 + 0.05 and outs[-1] > outs[0]


def lead_braked_for(ssa, v_rel=0.):
  run(ssa, int(GRACE / DT_MDL) + 10, a_e2e=-0.9, a_cruise=2.0, a_ego=-1.0, v_mph=25., lead=True, v_rel=v_rel)  # past the engage grace


def test_a_lead_flicker_starts_no_grace():
  # 12 of 18 dropouts on the 12-11 drive came back within 0.45 s, each riding through braking for up to 3 s
  ssa = engaged_ssa()
  lead_braked_for(ssa)
  for _ in range(5):
    assert run(ssa, GAP - 1, a_e2e=-0.9, a_cruise=2.0, a_ego=-1.0, v_mph=25.) == -0.9  # gone 0.45 s
    assert run(ssa, 3, a_e2e=-0.9, a_cruise=2.0, a_ego=-1.0, v_mph=25., lead=True) == -0.9  # back


def test_a_lead_we_were_closing_on_that_vanishes_starts_no_grace():
  # 07:55:27: a lead 116 m ahead closing at -10 m/s dropped out and the boost reached +3.1. It was lost, not gone
  ssa = engaged_ssa()
  lead_braked_for(ssa, v_rel=-10.)
  assert run(ssa, GAP + 20, a_e2e=-0.9, a_cruise=2.0, a_ego=-1.0, v_mph=25.) == -0.9


def test_the_grace_boost_is_capped_and_ends_when_the_lead_comes_back():
  ssa = engaged_ssa()
  lead_braked_for(ssa)
  assert run(ssa, GAP + 40, a_e2e=-2.0, a_cruise=2.0, a_ego=-1.0, v_mph=25.) == pytest.approx(-2.0 + MAX_BOOST[0])  # never +3.1
  assert run(ssa, 1, a_e2e=-2.0, a_cruise=2.0, a_ego=-1.0, v_mph=25., lead=True) == -2.0  # the lead is back: the model again


def test_no_push_toward_the_old_limit_while_a_lower_one_waits():
  # 08:14:36: the sign dropped to 30 and the boost added +0.4 to +0.7 during the 5 s wait, from 44 to 47 mph
  Params().put_bool("SetSpeedAssist", True)
  ssa = SetSpeedAssist()
  run(ssa, 100, a_e2e=-0.2, a_cruise=1.0)
  assert ssa.boost > 0.3
  assert run(ssa, 1, a_e2e=-0.2, a_cruise=1.0, limit_dropping=True) == -0.2
  ssa = engaged_ssa()
  assert run(ssa, 5, limit_dropping=True, **SLOWING) == -0.8  # no grace either
