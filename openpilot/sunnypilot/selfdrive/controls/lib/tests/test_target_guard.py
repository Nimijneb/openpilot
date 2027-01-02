from openpilot.sunnypilot.selfdrive.controls.lib.target_guard import TargetGuard


def test_no_stale_acceptance():
  guard = TargetGuard()
  assert guard.update(0, True, 20, 25, 'limit', True) == 20
  assert guard.update(.6, True, 20, 25, 'limit', False) == 20
  assert guard.ready
  assert guard.update(.7, True, 20, 27, 'limit', True) == 20
  assert guard.update(1.4, True, 20, 27, 'limit', False) == 20
  assert guard.update(1.5, True, 20, 27, 'paused', True) == 20
  assert guard.update(2.1, True, 20, 27, 'paused', False) == 20
  assert guard.update(2.2, True, 20, 27, 'paused', True) == 27
  assert guard.update(2.3, True, 20, 17, 'limit', False) == 17
  assert guard.update(2.4, True, 20, 20, 'fallback', False) == 17


def test_rearm_requires_second_release():
  guard = TargetGuard()
  for t in [0, 1, 8, 10]:
    assert guard.update(t, True, 10, 20, 'limit', False) == 10
  assert guard.expired and guard.declined == 1
  assert guard.update(11, True, 10, 20, 'limit', True) == 10
  assert guard.update(12, True, 10, 20, 'limit', False) == 10
  assert guard.update(13, True, 10, 20, 'limit', True) == 20


def test_blocked_or_disengaged():
  guard = TargetGuard()
  for t in [0, 1]:
    guard.update(t, True, 12, 24, 'limit', False)
  assert guard.update(2, True, 12, 24, 'limit', True, blocked=True) == 12
  assert guard.proposal == 0
  guard.update(3, False, 12, 24, 'limit', True)
  assert guard.ceiling is None
  assert guard.update(4, True, 15, 24, 'limit', True) == 15


def test_backup_respects_cap_and_expires_on_return_to_sign():
  guard = TargetGuard(ceiling=10.)
  assert guard.backup(10., 25., 20., False) == 20.
  assert guard.backup(10., None, 20., False) == 20.
  assert guard.backup(10., None, 20., True) == 10.
  assert guard.backup(10., None, 20., False) == 10.
