"""Use the same values and prompts on both Rivian HUDs. No new touch targets."""
import raylib_nb as rl
from openpilot.selfdrive.ui.sunnypilot.driver_feedback import feedback
from openpilot.system.ui.lib.text_measure import measure_text_cached


def draw_feedback(ui, font, rect, compact=False, inset=0.):
  if ui.CP is None or ui.CP.brand != 'rivian' or not ui.started:
    return
  view = feedback(ui)
  title = view.mode + ('  ·  ' + view.model if view.model else '')
  lines = [title] + [s for s in (view.speeds, view.prompt) if s]
  if compact:
    # Below the SLA hit area, clear of the wheel and the confidence indicator.
    width = min(274., rect.width - inset - 52.)
    x, y, size, pitch = rect.x + rect.width - width - 45, rect.y + 92, 18, 20
  else:
    width = min(510., rect.width * .31)
    x, y, size, pitch = rect.x + rect.width - width - max(78., inset), rect.y + 24, 34, 42
  if width < 120:
    return
  box = rl.Rectangle(x, y, width, len(lines) * pitch + 10)
  rl.draw_rectangle_rounded(box, .2, 8, rl.Color(8, 18, 22, 209))
  for i, line in enumerate(lines):
    measured = measure_text_cached(font, line, size)
    scale = min(1., (width - 14) / max(measured.x, 1))
    color = rl.Color(255, 197, 87, 255) if view.attention and i == len(lines) - 1 else rl.WHITE
    rl.draw_text_ex(font, line, rl.Vector2(x + 7, y + 4 + pitch * i), size * scale, 0, color)
