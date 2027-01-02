"""Aggregate only. Run with the repo Python environment and local qlog paths. No route identifiers or coordinates."""
import json
import statistics
from collections import Counter


class Stops:
  """Count observed transitions, never infer driver intent or the physical brake release time."""
  def __init__(self):
    self.stats = Counter()
    self.waits = []
    self.brakes = []
    self.reset()

  def reset(self):
    self.last = self.stop = self.depart = self.launch = None
    self.lead = None
    self.peak = 0.
    self.approach = False

  def sample(self, t, active, speed, accel, pedal, track, moving):
    if not active or self.last is None or not 0 < t - self.last <= .5:
      self.reset()
    self.last = t
    if not active:
      return
    if pedal:
      if self.depart is not None:
        self.stats['pedal_after_lead_move'] += 1
      self.reset()
      return
    if speed > 2:
      self.approach = True
    if self.approach:
      self.peak = max(self.peak, -accel)
    if speed < .1:
      if self.stop is None:
        self.stop = t
        if self.approach:
          self.brakes.append(self.peak)
          self.peak, self.approach = 0., False
        if self.launch is not None and t - self.launch < 3:
          self.stats['restop_within_3s'] += 1
        self.launch = None
      if t - self.stop < 1:
        return
      if self.lead is None and track is not None and not moving:
        self.lead = track
        self.stats['stationary_lead_observations'] += 1
      elif self.lead is not None and track != self.lead:
        self.stats['lost' if track is None else 'replaced'] += 1
        self.lead = self.depart = None
      if self.lead is not None and moving and self.depart is None:
        self.depart = t
      if not moving:
        self.depart = None
    elif speed > .3 and self.stop is not None:
      if t - self.stop >= 1:
        self.stats['starts'] += 1
        if self.lead is not None and self.lead == track:
          if self.depart is not None and moving:
            self.waits.append(t - self.depart)
          elif not moving:
            self.stats['starts_with_reported_stationary_lead'] += 1
        self.launch = t
      self.stop = self.lead = self.depart = None

  def report(self):
    def spread(xs):
      return {'n': len(xs), 'median': round(statistics.median(xs), 2), 'max': round(max(xs), 2)} if xs else {'n': 0}
    return {**self.stats, 'observed_departure_to_motion_s': spread(self.waits), 'peak_decel_mss': spread(self.brakes)}


def review(paths, parked=lambda: True):
  from openpilot.tools.lib.logreader import LogReader
  groups = {}
  for path in paths:
    if not parked():
      break
    control = radar = -100.
    active = moving = False
    track = None
    run = None
    for m in LogReader(str(path)):
      t = m.logMonoTime * 1e-9
      kind = m.which()
      if kind == 'initData':
        run = groups.setdefault(m.initData.gitCommit[:9], Stops())
        run.reset()  # no assumed continuity across segments
        run.stats['segments'] += 1
      elif kind == 'carControl':
        active, control = m.valid and m.carControl.longActive, t
      elif kind == 'radarState':
        lead = m.radarState.leadOne
        radar = t
        track = lead.radarTrackId if m.valid and lead.present and lead.radar else None
        moving = lead.vLead > .5
      elif kind == 'carState' and run is not None:
        cs = m.carState
        running = active and m.valid and 0 <= t - control < .35
        if running:
          run.stats['active_samples'] += 1
        run.sample(t, running, cs.vEgo, cs.aEgo, cs.gasPressed or cs.brakePressed, track if 0 <= t - radar < .4 else None, moving)
  return {k: v.report() for k, v in groups.items()}


if __name__ == '__main__':
  import sys
  print(json.dumps(review(sys.argv[1:]), indent=2))
