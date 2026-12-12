#!/usr/bin/env python3
"""Replays the Rivian CI segment through card, radard, plannerd, selfdrived and controlsd, run by the dev build before
it publishes. A process that raises, publishes too few valid messages, or leaves out a message it should publish fails
the build.

The outputs are not compared against reference logs: sunnypilot's references come from its own master, which drives
differently from this fork on purpose, so every comparison would differ. The outputs are saved (--outdir) so two
builds can be compared by hand.

If the segment can't be downloaded (commadataci is down), this warns and passes rather than blocking the build; the
startup smoke test and the unit tests still gate it.
"""
import argparse
import os
import sys
import traceback

from openpilot.selfdrive.test.process_replay.process_replay import check_most_messages_valid, get_process_config, replay_process
from openpilot.selfdrive.test.process_replay.test_processes import segments
from openpilot.tools.lib.filereader import FileReader
from openpilot.tools.lib.logreader import LogReader, save_log
from openpilot.tools.lib.openpilotci import get_url

PROCS = ['card', 'radard', 'plannerd', 'selfdrived', 'controlsd']
# plannerd and controlsd again with the toggles this truck drives with: Speed Limit Assist and Set Speed Assist
TOGGLES = {'SpeedLimitMode': 3, 'SetSpeedAssist': True}


def main() -> int:
  ap = argparse.ArgumentParser()
  ap.add_argument('--outdir', default='/tmp/rivian_replay')
  args = ap.parse_args()
  os.makedirs(args.outdir, exist_ok=True)

  segment = dict(segments)['RIVIAN']
  route, n = segment.rsplit('--', 1)
  try:
    with FileReader(get_url(route, n, 'rlog.zst')) as f:
      lr = list(LogReader.from_bytes(f.read()))
  except Exception:
    print(f"::warning::Rivian replay skipped, could not download {segment}:\n{traceback.format_exc()}", flush=True)
    return 0

  runs = [(p, None) for p in PROCS] + [(p, TOGGLES) for p in ('plannerd', 'controlsd')]
  failures = []
  for proc, custom_params in runs:
    label = proc + (' (SLA + SSA on)' if custom_params else '')
    cfg = get_process_config(proc)
    try:
      out = replay_process(cfg, lr, custom_params=custom_params, disable_progress=True)
    except Exception:
      failures.append(f"{label} raised:\n{traceback.format_exc()}")
      print(f"[FAIL] {label}: raised", flush=True)
      continue

    problem = None
    if not check_most_messages_valid(out):
      problem = "fewer than 90% of its messages were valid"
    else:
      missing = set(cfg.subs) - {m.which() for m in out}
      if missing:
        problem = f"never published {sorted(missing)}"
    if problem:
      failures.append(f"{label}: {problem}")
    save_log(os.path.join(args.outdir, f"{proc}{'_toggles' if custom_params else ''}.zst"), out)
    print(f"[{'FAIL' if problem else 'ok'}] {label}: {len(out)} messages" + (f", {problem}" if problem else ''), flush=True)

  if failures:
    print("\nRivian replay FAILED:\n" + '\n'.join(failures), flush=True)
    return 1
  print(f"Rivian replay passed ({segment}, outputs in {args.outdir})", flush=True)
  return 0


if __name__ == '__main__':
  sys.exit(main())
