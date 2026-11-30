# Sweep log: main/Unknown/File_0x800211f0

Written by tools/match_sweep.py. One line per variant it built; the id in
brackets is what stops a later run repeating it. Hand-made attempts belong in
the unit's checkpoint, not here.

## fn_80021650 (2026-11-30): no improvement
baseline: 89.88% [REORDER/OPCODE]
  [sweep f778b3c6] deinit: L1: `slot` initialiser -> assignment after the declarations -> 89.88% (same)

## audioFileLoaderTask (2026-11-30): no improvement
baseline: 99.76% [REG:gv]
  [sweep f3e0f889] decl: swap declarations `DrawingSceneStruct* ite...` / `u8* it = (u8*)item;` -> - (build failed)
  [sweep f5f3b67e] decl: swap declarations `u8* it = (u8*)item;` / `AudioGroupHeader* header;` -> 99.76% (same)
  [sweep 281017b6] decl: reverse all declarations -> - (build failed)
  [sweep 991fa96e] decl: move `DrawingSceneStruct* ite...` last -> - (build failed)
  [sweep 94eb6f95] decl: move `AudioGroupHeader* header;` first -> 99.76% (same)
  [sweep bbaaa393] deinit: L1: `item` initialiser -> assignment after the declarations -> 95.39% (worse)
  [sweep 716e0d2f] deinit: L2: `it` initialiser -> assignment after the declarations -> 99.76% (same)
  [sweep c6a69a62] invert: L8: invert if (it[0x19] == 1) / else -> 84.43% (worse)
  [sweep b6ce583b] invert: L9: invert if (audioFileDescriptors._399[0...) / else -> 92.82% (worse)
