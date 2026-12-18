# Sweep log: main/main/frontend/process_code_update

Written by tools/match_sweep.py. One line per variant it built; the id in
brackets is what stops a later run repeating it. Hand-made attempts belong in
the unit's checkpoint, not here.

## updateCharacterSelectProcessCode (2026-12-10): no improvement
baseline: 96.73% [SIZE_DIFF]
  [sweep 56b77644] decl: swap declarations `s32 i;` / `int reportPort = g_d_Ga...` -> 96.73% (same)
  [sweep 04160c79] type: L1: `s32 i;` s32 -> int -> 94.52% (worse)
  [sweep b5e81622] type: L1: `s32 i;` s32 -> u32 -> 94.52% (worse)
  [sweep 4a7d556e] type: L2: `int reportPort = g_d_GameSe...` int -> s32 -> 96.73% (same)
  [sweep ac8d0301] type: L2: `int reportPort = g_d_GameSe...` int -> u32 -> 96.73% (same)
  [sweep b70f92e3] loop: L10: for (i = 0; i < 14; ...) -> while -> 96.73% (same)
  [sweep 0703a0af] loop: L10: for (i = 0; i < 14; ...) -> do/while -> 63.85% (worse)
  [sweep 1fae58a0] deinit: L2: `reportPort` initialiser -> assignment after the declarations -> 96.73% (same)
