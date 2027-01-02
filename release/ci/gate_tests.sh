#!/usr/bin/env bash
# Tests the dev build runs before it publishes (build-prebuilt-arm.yaml, test job). Any failure stops the publish.
# Pull requests run the same gate (gate-tests.yaml).
# Run from the repo root, inside the venv, after:
#   scons --minimal msgq_repo openpilot/common openpilot/cereal openpilot/selfdrive/controls
#
#   1. planner, controls, selfdrived, MADS and Rivian unit tests
#   2. comma four onroad UI tests (HUD placement: the MAX box tap, the Jetlink badge)
#   3. startup smoke test: card, radard, plannerd, selfdrived and controlsd run together on a simulated Rivian for each
#      harness setup, and none may crash or stop publishing (a crash like plannerd's accelBoost one fails here)
#   4. process replay of comma's Rivian CI segment through the same processes (warns and passes if it can't download)
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
cd "$ROOT"
export PYTHONPATH="${ROOT}${PYTHONPATH:+:${PYTHONPATH}}"
export PYTHONUNBUFFERED=1

# pytest is not in uv.lock; pinned to the versions the tests were checked with
uv pip install -q pytest==9.2.0 pytest-xdist==3.9.0 execnet==2.1.2 iniconfig==2.3.1 pluggy==1.7.0 \
  hypothesis==6.173.0 sortedcontainers==2.4.0 parameterized==0.9.0

echo "::group::unit tests"
python -m pytest -n "$(nproc)" -q -p no:cacheprovider \
  tools/rivian/test_stop_review.py \
  openpilot/selfdrive/ui/sunnypilot/tests/test_driver_feedback.py \
  openpilot/selfdrive/ui/sunnypilot/tests/test_post_drive_history.py \
  openpilot/selfdrive/controls/tests \
  openpilot/sunnypilot/selfdrive/controls \
  openpilot/selfdrive/selfdrived/tests \
  openpilot/sunnypilot/selfdrive/selfdrived/tests \
  openpilot/sunnypilot/mads/tests \
  openpilot/sunnypilot/selfdrive/car/tests \
  openpilot/selfdrive/test/longitudinal_maneuvers \
  opendbc_repo/opendbc/car/rivian/tests \
  opendbc_repo/opendbc/sunnypilot/car/rivian/tests \
  openpilot/selfdrive/car/tests/test_car_interfaces.py \
  openpilot/selfdrive/car/tests/test_cruise_speed.py
echo "::endgroup::"

echo "::group::comma four onroad UI tests"
# raylib needs a display to import, even though these tests draw nothing
if command -v xvfb-run > /dev/null; then
  xvfb-run -a -s "-screen 0 1024x768x24" python -m pytest -q -p no:cacheprovider openpilot/selfdrive/ui/sunnypilot/mici/onroad/tests
else
  echo "::warning::xvfb-run not installed, comma four onroad UI tests skipped"
fi
echo "::endgroup::"

echo "::group::startup smoke test"
python openpilot/selfdrive/test/startup_smoke.py --logdir "${RUNNER_TEMP:-/tmp}/startup_smoke"
echo "::endgroup::"

echo "::group::Rivian process replay"
python openpilot/selfdrive/test/process_replay/rivian_replay.py --outdir "${RUNNER_TEMP:-/tmp}/rivian_replay"
echo "::endgroup::"

echo "All gate tests passed."
