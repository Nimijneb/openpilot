# Rivian stock harness review

With openpilot longitudinal and Speed Limit Assist selected, increases above the accepted cruise request need confirmation. This includes a higher backup speed when a limit disappears or Assist pauses. Temporary curve and lead constraints can still relax up to the accepted speed. MAX shows the configured cap. A dash means no configured cap.

- Wait for the prompt before tapping down through the first detent. A higher request must stabilize for half a second. After eight seconds, the first tap reopens the request and a separate tap confirms it.
- While paused or without a known limit, a shallow tap with no pending request or pin proposes the current vehicle speed as a higher backup. The request can be made with a foot on the accelerator, but the prompt appears after release. Tap again when prompted. An accepted backup lasts until disengagement or a change in car set speed, including after a limit comes and goes. An unanswered request ends when a limit takes over.
- Resume restores the saved car set speed. With stock-harness Assist, a higher backup still needs a separate confirmation tap. The planner cannot distinguish a completed Resume hold from another change to the car set speed.
- A shallow tap can also accept a prompted large drop or clear a pin. Neither action approves an increase on the same tap. Ordinary drops retain their grace period.
- Hold fully down to pin speed. The accepted ceiling and configured maximum still apply. The speed sign pauses or resumes Assist.
- The mode line reports steering and speed separately. HOST and LOCAL reflect the observed model source. An exclamation mark indicates a link problem. NO DATA means the model stream is missing or stale.

The parked summary uses sampled observations. Brief ACC exits can be missed. Declines include expired proposals. Host share uses observed link time outside park, including missing model data. Local history retains up to 128 model transitions per trip with elapsed timestamps.

## Offline stop review

Run from the repository root in its Python environment with local log files in chronological order.

```sh
PYTHONPATH=. python tools/rivian/stop_review.py /path/to/qlog.zst
```

The report groups samples by build. Departure timing needs an assisted stop of at least one second, a continuously observed radar lead and no pedal input. Segment boundaries and gaps break continuity. The measured interval runs from observed lead motion to ego motion. It cannot establish physical brake release timing. Check sample counts and track loss before interpreting the results.
