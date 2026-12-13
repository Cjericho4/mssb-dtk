# Sweep log: menus/menus/text_60F7C

Written by tools/match_sweep.py. One line per variant it built; the id in
brackets is what stops a later run repeating it. Hand-made attempts belong in
the unit's checkpoint, not here.

## fn_2_62A38 (2026-12-13): no improvement
baseline: 98.89% [REG:gv]
  [sweep 1c0cf6c1] type: L1: `s16 result = fn_2_53BC8(rec);` s16 -> int -> 98.86% (worse)
  [sweep a5dd264e] invert: L13: invert if (workS16(0x76FA) == 0) / else -> 86.82% (worse)
  [sweep 2b2b2b2d] deinit: L1: `result` initialiser -> assignment after the declarations -> 98.89% (same)
