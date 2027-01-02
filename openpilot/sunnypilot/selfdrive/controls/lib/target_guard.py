"""Rivian stock-harness longitudinal. All speeds in m/s. No actuator or following-distance logic."""
from dataclasses import dataclass


@dataclass
class TargetGuard:
  ceiling: float | None = None
  snap: tuple[float, float] | None = None  # car set speed and proposed backup, this engagement only
  proposal: float = 0.
  source: str = ""
  since: float = 0.
  expired: bool = False
  declined: int = 0
  ready: bool = False

  def backup(self, car_speed: float, requested: float | None, maximum: float, use_limit: bool) -> float:
    """A free tap proposes a temporary backup. A release answering a prompt must never change it."""
    if use_limit:
      self.snap = None
      return car_speed
    if self.snap is not None and abs(car_speed - self.snap[0]) > .1:
      self.snap = None
    if requested is not None and not self.proposal and self.ceiling is not None and car_speed <= self.ceiling < min(requested, maximum):
      self.snap = (car_speed, min(requested, maximum))
    return min(self.snap[1], maximum) if self.snap is not None else car_speed

  def clear(self):
    self.proposal = 0.
    self.source = ""
    self.expired = self.ready = False

  def update(self, now: float, engaged: bool, fallback: float, candidate: float, source: str, tap: bool,
             blocked: bool = False) -> float:
    """Use the last accepted cruise request, never a temporary curve/lead cap, as the reference.
    Require a fresh release after a stable proposal. A timed-out proposal needs a new request first.
    """
    if not engaged:
      self.ceiling = None
      self.clear()
      return candidate
    if self.ceiling is None:
      self.ceiling = fallback
    if candidate <= self.ceiling:
      self.ceiling = candidate
      self.clear()
    elif blocked:
      self.clear()
    elif self.source != source or abs(self.proposal - candidate) > .05:
      self.proposal, self.source, self.since = candidate, source, now
      self.ready = self.expired = False
    elif now - self.since >= 8.:
      if not self.expired:
        self.declined += 1
      self.ready, self.expired = False, True
      if tap:  # only re-open the question, never approve on the same edge
        self.since, self.expired = now, False
    elif tap and self.ready:
      self.ceiling = min(self.proposal, candidate)
      self.clear()
    else:
      self.ready = now - self.since >= .5
    return self.ceiling
