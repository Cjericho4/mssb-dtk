# Sweep log: game/game/minigame/minigame_models

Written by tools/match_sweep.py. One line per variant it built; the id in
brackets is what stops a later run repeating it. Hand-made attempts belong in
the unit's checkpoint, not here.

## mm_SetBarrelColour (2026-12-18): no improvement
baseline: 99.57% [REG:gv]
  [sweep 42c82492] decl: swap declarations `const u8* colour = &g_M...` / `ActorObjectEntry* e = (...` -> 85.83% (worse)
  [sweep 44209adc] decl: swap declarations `ActorObjectEntry* e = (...` / `PMMeshC* c;` -> 99.57% (same)
  [sweep 8df1db12] decl: reverse all declarations -> 84.97% (worse)
  [sweep 6714c144] decl: move `const u8* colour = &g_M...` last -> 84.97% (worse)
  [sweep 99a642a0] decl: move `PMMeshC* c;` first -> 98.71% (worse)
  [sweep 4302262c] deinit: L2: `e` initialiser -> assignment after the declarations -> 99.57% (same)
  [sweep d42a3173] compound: L6: e += ... -> = e + ... -> 99.57% (same)
