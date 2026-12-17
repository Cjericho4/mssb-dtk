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

## pitchSetPhysicsConstants (2026-12-17): no improvement
baseline: 99.69% [REG:fv]
  [sweep b0c7bf6b] decl: swap declarations `InputStruct* controls =...` / `s16* pc;` -> 99.46% (worse)
  [sweep 4f5aa4b2] decl: swap declarations `s16* pc;` / `f32 ballZ;` -> 99.69% (same)
  [sweep da18a1ae] decl: swap declarations `f32 ballZ;` / `f32 veloZ;` -> 99.69% (same)
  [sweep d56e8f3e] decl: swap declarations `f32 veloZ;` / `f32 dx;` -> 97.87% (worse)
  [sweep f04be4a5] decl: swap declarations `f32 dx;` / `f32 dy;` -> 98.20% (worse)
  [sweep fd714c70] decl: swap declarations `f32 dy;` / `f32 dz;` -> 99.69% (same)
  [sweep dd573db9] decl: reverse all declarations -> 99.40% (worse)
  [sweep 25f83fd2] decl: move `InputStruct* controls =...` last -> 99.46% (worse)
  [sweep c965b809] decl: move `s16* pc;` last -> 99.69% (same)
  [sweep 4820bbc5] decl: move `f32 ballZ;` first -> 99.69% (same)
  [sweep ed936d43] decl: move `f32 ballZ;` last -> 99.69% (same)
  [sweep d7b87941] decl: move `f32 veloZ;` first -> 99.69% (same)
  [sweep 6adf57a8] decl: move `f32 veloZ;` last -> 97.87% (worse)
  [sweep 219574c4] decl: move `f32 dx;` first -> 97.87% (worse)
  [sweep 3c1970e2] decl: move `f32 dx;` last -> 98.20% (worse)
  [sweep f6cfa90a] decl: move `f32 dy;` first -> 95.29% (worse)
  [sweep 579e84ee] decl: move `f32 dz;` first -> 99.69% (same)
  [sweep dfb83981] deinit: L1: `controls` initialiser -> assignment after the declarations -> 99.69% (same)
  [sweep 39303ae8] compound: L58: g_Pitcher.frameWh... = g_Pitcher... + ... -> += -> 99.69% (same)
