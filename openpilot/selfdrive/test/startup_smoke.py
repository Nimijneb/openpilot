#!/usr/bin/env python3
"""Startup smoke test for the onroad control processes, run by the dev build before it publishes.

card, radard, plannerd, selfdrived and controlsd run as real processes, in their own params and msgq prefix,
for a Rivian R1 in three setups: stock harness with stock long, stock harness with openpilot long (opt-in), and the
longitudinal harness with openpilot long. A feeder publishes every other service they read (CAN with the Rivian
fingerprint, pandaStates, a straight-road modelV2, calibration, sensors, ...). The test fails if any process dies,
prints a traceback, or never publishes. On 2026-12-11 plannerd died on its first longitudinalPlan publish (a write to
a deprecated schema field), which this catches.

  python openpilot/selfdrive/test/startup_smoke.py [--seconds 12]
"""
from __future__ import annotations

import argparse
import os
import subprocess
import sys
import tempfile
import time

import numpy as np

import openpilot.cereal.messaging as messaging
from opendbc.car.structs import car
from openpilot.cereal import log
from openpilot.cereal.services import SERVICE_LIST
from openpilot.common.params import Params
from openpilot.common.prefix import OpenpilotPrefix
from openpilot.selfdrive.modeld.constants import ModelConstants

PROCS = {
  'card': 'openpilot.selfdrive.car.card',
  'radard': 'openpilot.selfdrive.controls.radard',
  'plannerd': 'openpilot.selfdrive.controls.plannerd',
  'selfdrived': 'openpilot.selfdrive.selfdrived.selfdrived',
  'controlsd': 'openpilot.selfdrive.controls.controlsd',
}

# what each process must publish at least this often in the run, so a process that only waits never passes
MUST_PUBLISH = {
  'carState': 'card',
  'radarState': 'radard',
  'longitudinalPlan': 'plannerd',
  'longitudinalPlanSP': 'plannerd',
  'selfdriveState': 'selfdrived',
  'controlsState': 'controlsd',
  'carControl': 'controlsd',
}
PUBLISHED = {
  'card': ['sendcan', 'carState', 'carParams', 'carOutput', 'radarTracks', 'carParamsSP', 'carStateSP'],
  'radard': ['radarState'],
  'plannerd': ['longitudinalPlan', 'driverAssistance', 'longitudinalPlanSP'],
  'selfdrived': ['selfdriveState', 'onroadEvents', 'selfdriveStateSP', 'onroadEventsSP'],
  'controlsd': ['carControl', 'controlsState', 'carControlSP', 'controlsStateSP'],
}

# services the feeder publishes: everything these processes read that none of them publishes
FED = ['can', 'pandaStates', 'peripheralState', 'deviceState', 'managerState', 'modelV2', 'modelDataV2SP',
       'extrinsicsCalibration', 'deviceMotion', 'lateralDelay', 'vehicleParameters', 'lateralTorqueParameters',
       'driverMonitoringState', 'lateralManeuverPlan', 'accelerometer', 'gyroscope', 'gpsLocation', 'gpsLocationExternal',
       'roadCameraState', 'wideRoadCameraState', 'driverCameraState', 'narrowRoadCameraState', 'cabinCameraState',
       'liveMapDataSP', 'alertDebug', 'userBookmark']

RIVIAN_FINGERPRINT_BUS0 = [0x150, 0x162, 0x208, 0x321]  # 0x321 SCCM_WheelTouch: Gen 1
LONG_HARNESS_BUS1 = [0x131a]

SETUPS = {
  'stock harness, stock long': dict(params={}, bus1=[], op_long=False),
  'stock harness, openpilot long': dict(params={'RivianStockHarnessLong': True, 'AlphaLongitudinalEnabled': True}, bus1=[], op_long=True),
  'long harness, openpilot long': dict(params={'AlphaLongitudinalEnabled': True}, bus1=LONG_HARNESS_BUS1, op_long=True),
}


def straight_road_model(frame: int, v_ego: float) -> log.Event:
  msg = messaging.new_message('modelV2')
  m = msg.modelV2
  m.frameId = m.frameIdExtra = frame
  t = np.array(ModelConstants.T_IDXS)
  zeros = [0.] * ModelConstants.IDX_N
  for name, x in (('position', (v_ego * t).tolist()), ('velocity', [v_ego] * ModelConstants.IDX_N),
                  ('acceleration', zeros), ('orientation', zeros), ('orientationRate', zeros)):
    xyzt = getattr(m, name)
    xyzt.x, xyzt.y, xyzt.z, xyzt.t = x, zeros, zeros, t.tolist()
    xyzt.xStd, xyzt.yStd, xyzt.zStd = zeros, zeros, zeros
  for i, line in enumerate(m.init('laneLines', 4)):
    line.x, line.y, line.z, line.t = ModelConstants.X_IDXS, [(-5.4, -1.8, 1.8, 5.4)[i]] * ModelConstants.IDX_N, zeros, t.tolist()
  m.laneLineProbs = [0.5, 0.9, 0.9, 0.5]
  m.laneLineStds = [0.1] * 4
  for i, edge in enumerate(m.init('roadEdges', 2)):
    edge.x, edge.y, edge.z, edge.t = ModelConstants.X_IDXS, [(-7.0, 7.0)[i]] * ModelConstants.IDX_N, zeros, t.tolist()
  m.roadEdgeStds = [0.1, 0.1]
  for j, lead in enumerate(m.init('leadsV3', len(ModelConstants.LEAD_T_OFFSETS))):
    lead.prob, lead.probTime = 0., ModelConstants.LEAD_T_OFFSETS[j]
    n = len(ModelConstants.LEAD_T_IDXS)
    lead.t, lead.x, lead.y, lead.v, lead.a = ModelConstants.LEAD_T_IDXS, [100.] * n, [0.] * n, [v_ego] * n, [0.] * n
    lead.xStd, lead.yStd, lead.vStd, lead.aStd = [1.] * n, [1.] * n, [1.] * n, [1.] * n
  m.meta.engagedProb = 1.
  m.meta.desireState = [0.] * 8
  m.meta.desirePrediction = [0.] * 32
  m.meta.disengagePredictions.t = ModelConstants.META_T_IDXS
  for f in ('brakeDisengageProbs', 'gasDisengageProbs', 'steerOverrideProbs', 'brake3MetersPerSecondSquaredProbs',
            'brake4MetersPerSecondSquaredProbs', 'brake5MetersPerSecondSquaredProbs', 'gasPressProbs', 'brakePressProbs'):
    setattr(m.meta.disengagePredictions, f, [0.] * len(ModelConstants.META_T_IDXS))
  m.confidence = log.ModelDataV2.ConfidenceClass.green
  m.action.desiredCurvature, m.action.desiredAcceleration = 0., 0.
  return msg


def fed_message(service: str, frame: int, setup: dict) -> log.Event | None:
  if service == 'can':
    msg = messaging.new_message('can', len(RIVIAN_FINGERPRINT_BUS0) + len(setup['bus1']))
    frames = [(a, 0) for a in RIVIAN_FINGERPRINT_BUS0] + [(a, 1) for a in setup['bus1']]
    for c, (addr, bus) in zip(msg.can, frames, strict=True):
      c.address, c.src, c.dat = addr, bus, b'\x00' * 8
    return msg
  if service == 'modelV2':
    return straight_road_model(frame, 0.)
  msg = messaging.new_message(service, 1) if service == 'pandaStates' else messaging.new_message(service)
  if service == 'pandaStates':
    ps = msg.pandaStates[0]
    ps.ignitionLine, ps.controlsAllowed, ps.pandaType = True, False, log.PandaState.PandaType.redPanda
    ps.safetyModel = car.CarParams.SafetyModel.rivian
  elif service == 'deviceState':
    msg.deviceState.started, msg.deviceState.freeSpacePercent, msg.deviceState.memoryUsagePercent = True, 50., 20.
  elif service == 'extrinsicsCalibration':
    msg.extrinsicsCalibration.calStatus = log.ExtrinsicsCalibration.Status.calibrated
    msg.extrinsicsCalibration.rpyCalib = [0., 0., 0.]
  elif service == 'driverMonitoringState':
    pass  # defaults: no alerts
  elif service == 'deviceMotion':
    dm = msg.deviceMotion
    dm.inputsOK = dm.posenetOK = dm.sensorsOK = True
    for f in ('orientationNED', 'velocityDevice', 'accelerationDevice', 'angularVelocityDevice'):
      xyz = getattr(dm, f)
      xyz.xStd = xyz.yStd = xyz.zStd = 0.1
  return msg


def run_setup(name: str, setup: dict, seconds: float, logdir: str) -> list[str]:
  problems: list[str] = []
  with OpenpilotPrefix():
    params = Params()
    params.put_bool('OpenpilotEnabledToggle', True)
    params.put_bool('IsDriverViewEnabled', False)
    params.put('SpeedLimitMode', 3)  # assist
    params.put_bool('SetSpeedAssist', True)
    for k, v in setup['params'].items():
      params.put_bool(k, v)

    fed = [s for s in FED if s in SERVICE_LIST]
    pm = messaging.PubMaster(fed)
    sm = messaging.SubMaster(list(MUST_PUBLISH))
    # card: the platform is fixed and the FW query skipped (nothing answers it here); the CAN frames still set the flags
    env = {**os.environ, 'NOBOARD': '1', 'SIMULATION': '1', 'FINGERPRINT': 'RIVIAN_R1', 'SKIP_FW_QUERY': '1'}
    procs, logs = {}, {}
    for proc, module in PROCS.items():
      logs[proc] = open(os.path.join(logdir, f"{name.replace(' ', '_').replace(',', '')}_{proc}.log"), 'w+')
      procs[proc] = subprocess.Popen([sys.executable, '-m', module], stdout=logs[proc], stderr=subprocess.STDOUT, env=env)

    counts = dict.fromkeys(MUST_PUBLISH, 0)
    start, frame = time.monotonic(), 0
    try:
      while time.monotonic() - start < seconds:
        for s in fed:
          freq = min(SERVICE_LIST[s].frequency, 100.)
          if freq > 0 and frame % max(1, round(100 / freq)) == 0:
            msg = fed_message(s, frame, setup)
            if msg is not None:
              msg.valid = True
              pm.send(s, msg)
        sm.update(0)
        for s in MUST_PUBLISH:
          counts[s] += int(sm.updated[s])
        dead = [p for p, h in procs.items() if h.poll() is not None]
        if dead:
          break
        frame += 1
        time.sleep(max(0., start + frame * 0.01 - time.monotonic()))
    finally:
      alive = {p: h.poll() is None for p, h in procs.items()}
      for f in logs.values():
        f.flush()
      ran_len = {p: os.path.getsize(f.name) for p, f in logs.items()}
      for h in procs.values():
        if h.poll() is None:
          h.terminate()
      for h in procs.values():
        try:
          h.wait(5)
        except subprocess.TimeoutExpired:
          h.kill()

    for proc, f in logs.items():
      f.seek(0)
      out = f.read(ran_len[proc])
      f.close()
      if not alive[proc]:
        problems.append(f"{name}: {proc} exited with code {procs[proc].returncode}")
      if 'Traceback (most recent call last)' in out:
        tb = out[out.index('Traceback (most recent call last)'):]
        problems.append(f"{name}: {proc} raised:\n" + '\n'.join('    ' + line for line in tb.splitlines()[-25:]))
    cp_bytes = params.get('CarParams')
    if cp_bytes is not None:
      CP = messaging.log_from_bytes(cp_bytes, car.CarParams)
      if CP.carFingerprint != 'RIVIAN_R1' or CP.openpilotLongitudinalControl != setup['op_long']:
        problems.append(f"{name}: card made {CP.carFingerprint} with openpilot long {CP.openpilotLongitudinalControl}, "
                        f"want RIVIAN_R1 with {setup['op_long']}")
    if not problems:
      for s, proc in MUST_PUBLISH.items():
        if counts[s] < 5:
          problems.append(f"{name}: {proc} published {s} {counts[s]} times in {seconds:.0f} s")
    print(f"[{'FAIL' if problems else 'ok'}] {name}: " + ', '.join(f"{s} {n}" for s, n in counts.items()), flush=True)
  return problems


def main() -> int:
  ap = argparse.ArgumentParser()
  ap.add_argument('--seconds', type=float, default=12.)
  ap.add_argument('--logdir', default=None, help='keep each process log here (default: a temp dir)')
  args = ap.parse_args()
  logdir = args.logdir or tempfile.mkdtemp(prefix='startup_smoke_')
  os.makedirs(logdir, exist_ok=True)

  problems = []
  for name, setup in SETUPS.items():
    problems += run_setup(name, setup, args.seconds, logdir)
  if problems:
    print("\nstartup smoke test FAILED:\n" + '\n'.join(problems) + f"\nprocess logs: {logdir}", flush=True)
    return 1
  print(f"startup smoke test passed (process logs: {logdir})", flush=True)
  return 0


if __name__ == '__main__':
  sys.exit(main())
