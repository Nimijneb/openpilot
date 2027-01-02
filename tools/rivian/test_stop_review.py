from tools.rivian.stop_review import Stops


def waiting():
  stops = Stops()
  for tick in range(12):
    stops.sample(tick / 10, True, 0., 0., False, 3, False)
  return stops


def test_same_track_departure_and_restop():
  s = waiting()
  s.sample(1.2, True, 0., 0., False, 3, True)
  s.sample(1.4, True, .4, .1, False, 3, True)
  s.sample(1.6, True, 0., -.2, False, 3, False)
  assert s.report()['observed_departure_to_motion_s']['median'] == .2
  assert s.stats['restop_within_3s'] == 1


def test_no_timing_across_missing_or_changed_track():
  for track, counter in ((None, 'lost'), (4, 'replaced')):
    s = waiting()
    s.sample(1.2, True, 0., 0., False, track, True)
    s.sample(1.4, True, .4, .1, False, 3, True)
    assert not s.waits and s.stats[counter] == 1


def test_gap_and_pedal_reset():
  for t, pedal in [(1.3, True), (2., False)]:
    s = waiting()
    s.sample(1.2, True, 0., 0., False, 3, True)
    s.sample(t, True, .5, 0., pedal, 3, True)
    assert not s.waits


def test_stationary_lead_and_peak_deceleration():
  s = waiting()
  s.sample(1.3, True, .5, .1, False, 3, False)
  assert s.stats['starts_with_reported_stationary_lead'] == 1
  for t, v, accel in [(1.5, 5., 0.), (1.7, 3., -2.), (1.9, 0., -.4)]:
    s.sample(t, True, v, accel, False, 3, False)
  assert s.brakes == [2.]
