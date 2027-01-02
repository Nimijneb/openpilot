"""Small read-only view of the latest control, speed and model messages. All speeds are m/s."""
from dataclasses import dataclass


def fresh(sm, key):
  return sm.alive[key] and sm.valid[key] and 0 <= sm.logMonoTime['carState'] - sm.logMonoTime[key] < 500_000_000


def model_source(sm, link_enabled):
  if not link_enabled:
    return ''
  if not fresh(sm, 'modelV2'):
    return 'NO DATA'
  return 'HOST' if sm['modelV2'].big else 'LOCAL'


def axes(steer, speed):
  return ('MANUAL', 'STEER ONLY', 'SPEED ONLY', 'STEER + SPEED')[int(steer) + 2 * int(speed)]


@dataclass(frozen=True)
class Feedback:
  mode: str
  model: str
  speeds: str
  prompt: str
  attention: bool


def feedback(ui):
  sm = ui.sm
  if not ui.received_since_started('carState') or not sm.alive['carState'] or not sm.valid['carState']:
    return Feedback('STATE UNAVAILABLE', '', '', '', True)
  if not ui.received_since_started('carControl') or not fresh(sm, 'carControl'):
    return Feedback('CONTROL UNAVAILABLE', '', '', '', True)
  cc = sm['carControl']
  mode = axes(cc.latActive, cc.longActive if ui.CP.openpilotLongitudinalControl else sm['carState'].cruiseState.enabled)
  linked = ui.link_selected and not ui.chestnut_present and ui.show_jetlink_badge
  model = model_source(sm, linked)
  if linked and ui.jetlink is not None and ui.jetlink.phase in ('failed', 'unavailable', 'reconnecting'):
    model += ' !'
  if not cc.enabled or not ui.CP.openpilotLongitudinalControl:
    return Feedback(mode, model, '', '', False)
  if not ui.received_since_started('longitudinalPlanSP') or not fresh(sm, 'longitudinalPlanSP'):
    return Feedback(mode, model, '', 'PLAN UNAVAILABLE', True)
  plan = sm['longitudinalPlanSP']
  a, r = plan.speedLimit.assist, plan.speedLimit.resolver
  if not a.guarded:
    return Feedback(mode, model, '', '', False)

  def number(v):
    return str(int(v * (3.6 if ui.is_metric else 2.236936) + .01)) if 0 < v < 70 else '–'

  limit = number(r.speedLimit) if r.speedLimitValid else '–'
  speeds = f'LIMIT {limit}   TARGET {number(plan.vTarget)}   MAX {number(a.maximumSpeed)}'
  if a.requestedSpeed > 0:
    if a.pausedByDriver or not a.enabled or not (r.speedLimitValid or r.speedLimitLastValid):
      speeds = f'BACKUP {number(a.fallbackSpeed)}   TARGET {number(plan.vTarget)}   MAX {number(a.maximumSpeed)}'
    target = number(a.requestedSpeed)
    if a.requestExpired:
      prompt = f'Held · Tap down to review {target}'
    elif a.requestReady:
      prompt = f'Tap down to accept {target}'
    else:
      prompt = f'Pending {target}'
    return Feedback(mode, model, speeds, prompt, True)
  if a.pausedByDriver:
    prompt = f'Paused · Fallback {number(a.fallbackSpeed)}'
  elif a.confirm:
    prompt = f'Tap down for {number(a.newPostedLimit)}'
  elif a.pendingLimit > 0:
    prompt = f'Lower limit {number(a.newPostedLimit)}'
  elif a.pinnedSpeed > 0:
    prompt = f'Pinned {number(a.pinnedSpeed)} · Tap down to clear'
  elif not a.enabled:
    prompt = 'Manual speed'
  elif not r.speedLimitValid:
    prompt = 'Last limit' if r.speedLimitLastValid else 'No limit'
  else:
    prompt = 'Assist'
  return Feedback(mode, model, speeds, prompt, a.confirm or a.pausedByDriver)
