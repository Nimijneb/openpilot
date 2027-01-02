"""Per-trip counters. No location, network addresses, route names or raw vehicle samples."""
from dataclasses import dataclass, field

from openpilot.selfdrive.ui.sunnypilot.driver_feedback import fresh, model_source


@dataclass
class Diagnostics:
  changes: int = 0
  declines: int = 0
  pins: int = 0
  exits: int = 0
  fallbacks: int = 0
  watched: float = 0.
  hosted: float = 0.
  transitions: list = field(default_factory=list)
  _last_limit: int = 0
  _last_pin: float = 0.
  _last_declined: int | None = None
  _denied: bool = False
  _fault: bool = False
  _model: str = ''
  _previous: str = ''
  _last_time: float | None = None

  def parked(self):
    self._last_time = None
    self._model = self._previous = ''

  def update(self, sm, elapsed, linked):
    if not sm.valid['carState']:
      self._last_time = None
      return
    cs = sm['carState']
    # The raw exit flag lasts only one car frame. Also count the corresponding displayed alert.
    alert = fresh(sm, 'selfdriveState') and 'accTurnedOffByCar' in sm['selfdriveState'].alertType
    fault = bool(cs.carFaultedNonCritical or alert)
    if fault and not self._fault:
      self.exits += 1
    self._fault = fault
    if fresh(sm, 'longitudinalPlanSP'):
      speed = sm['longitudinalPlanSP'].speedLimit
      a, r = speed.assist, speed.resolver
      if r.speedLimitValid and 0 < r.speedLimit < 70:
        value = round(r.speedLimit * 3.6)
        if self._last_limit and value != self._last_limit:
          self.changes += 1
        self._last_limit = value
      if a.pinnedSpeed and a.pinnedSpeed != self._last_pin:
        self.pins += 1
      self._last_pin = a.pinnedSpeed
      if a.denied and not self._denied:
        self.declines += 1
      self._denied = a.denied
      if self._last_declined is not None:
        self.declines += max(0, a.declinedCount - self._last_declined)
      self._last_declined = a.declinedCount

    source = model_source(sm, linked)
    if self._last_time is not None and self._previous:
      dt = elapsed - self._last_time
      if 0 < dt <= .5:
        self.watched += dt
        if self._previous == 'HOST':
          self.hosted += dt
    if source != self._previous and source:
      # Save elapsed seconds only. Bound storage even with a flapping link.
      if len(self.transitions) < 128:
        self.transitions.append((round(elapsed, 1), source))
      if source == 'LOCAL' and self._model == 'HOST':
        self.fallbacks += 1
    if source != 'NO DATA':
      self._model = source
    self._previous, self._last_time = source, elapsed

  def report(self):
    return {'changes': self.changes, 'declines': self.declines, 'pins': self.pins, 'exits': self.exits,
            'fallbacks': self.fallbacks, 'host_percent': round(100 * self.hosted / self.watched) if self.watched else None,
            'transitions': list(self.transitions)}
