# Sweep log: game/game/pitching/pitcher

Written by tools/match_sweep.py. One line per variant it built; the id in
brackets is what stops a later run repeating it. Hand-made attempts belong in
the unit's checkpoint, not here.

## pitchSetPhysicsConstants (2026-12-17): no improvement
baseline: 93.77% [SIZE_DIFF]
  [sweep d96ddcb0] decl: swap declarations `InputStruct* controls =...` / `s16* pc;` -> 93.57% (worse)
  [sweep 92b8b722] decl: swap declarations `s16* pc;` / `f32 ballZ;` -> 93.77% (same)
  [sweep 05681ab7] decl: swap declarations `f32 ballZ;` / `f32 veloZ;` -> 93.77% (same)
  [sweep cce1ba02] decl: swap declarations `f32 veloZ;` / `int frame;` -> 93.77% (same)
  [sweep 25963fd7] decl: reverse all declarations -> 93.57% (worse)
  [sweep 837def81] decl: move `InputStruct* controls =...` last -> 93.57% (worse)
  [sweep 2ade1af0] decl: move `s16* pc;` last -> 93.77% (same)
  [sweep 195ebf28] decl: move `f32 ballZ;` first -> 93.77% (same)
  [sweep 3b585077] decl: move `f32 ballZ;` last -> 93.77% (same)
  [sweep 92f4ab5c] decl: move `f32 veloZ;` first -> 93.77% (same)
  [sweep 0f233449] decl: move `int frame;` first -> 93.77% (same)
  [sweep 3d37a73e] type: L5: `int frame;` int -> s32 -> 93.77% (same)
  [sweep 56bc3109] type: L5: `int frame;` int -> u32 -> 76.71% (worse)
  [sweep 46505fac] loop: L27: for (frame = 1; frame < 0xFFFF; ...) -> while -> 93.77% (same)
  [sweep da57e4e6] loop: L27: for (frame = 1; frame < 0xFFFF; ...) -> do/while -> 85.23% (worse)
  [sweep 855ebb82] deinit: L1: `controls` initialiser -> assignment after the declarations -> 93.77% (same)
  [sweep d1ce6298] compound: L41: veloZ = veloZ * ... -> *= -> 93.77% (same)
  [sweep 8cf81146] compound: L42: ballZ = ballZ + ... -> += -> 93.77% (same)
  [sweep 33f449ab] compound: L77: g_Pitcher.frameWh... = g_Pitcher... + ... -> += -> 93.77% (same)
