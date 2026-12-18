# Sweep log: main/main/model/actor_draw_table

Written by tools/match_sweep.py. One line per variant it built; the id in
brackets is what stops a later run repeating it. Hand-made attempts belong in
the unit's checkpoint, not here.

## fn_800BD670 (2026-11-30): no improvement
baseline: 98.49% [REG:gs]
  [sweep ab5b9932] decl: swap declarations `u16 i;` / `ActorObjectEntry* entry;` -> 98.49% (same)
  [sweep f92f8e06] type: L1: `u16 i;` u16 -> int -> 92.32% (worse)
