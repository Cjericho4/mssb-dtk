# Sweep log: main/Unknown/particle_effects

Written by tools/match_sweep.py. One line per variant it built; the id in
brackets is what stops a later run repeating it. Hand-made attempts belong in
the unit's checkpoint, not here.

## fn_8003403C (2026-12-08): no improvement
baseline: 60.33% [REORDER/OPCODE]
  [sweep 7bbedd8c] type: L1: `s32 i;` s32 -> int -> 60.33% (same)
  [sweep e7308c15] type: L1: `s32 i;` s32 -> u32 -> 59.02% (worse)
  [sweep 4c42e909] loop: L16: for (i = 0; i < 4; ...) -> while -> 60.33% (same)
  [sweep 663bc2b9] loop: L16: for (i = 0; i < 4; ...) -> do/while -> 60.33% (same)

## fn_8002F9FC (2026-12-08): no improvement
baseline: 99.39% [REG+reloc]
  [sweep 19b9cdee] type: L6: `s32 k;` s32 -> int -> 99.39% (same)
  [sweep a20890a7] type: L6: `s32 k;` s32 -> u32 -> 99.16% (worse)
  [sweep e741aa83] type: L7: `s32 idx;` s32 -> int -> 99.39% (same)
  [sweep b25e6eb2] type: L7: `s32 idx;` s32 -> u32 -> 99.39% (same)
  [sweep b0355885] decl: swap declarations `GXTexObj texObj;` / `GXTlutObj tlutObj;` -> 99.39% (same)
  [sweep d6d2f23e] decl: swap declarations `GXTlutObj tlutObj;` / `u8* node = *(u8**)(grou...` -> 99.39% (same)
  [sweep 318d4967] decl: swap declarations `u8* node = *(u8**)(grou...` / `u8* base;` -> 99.39% (same)
  [sweep 011e2601] decl: swap declarations `u8* base;` / `u8* tex;` -> 98.89% (worse)
  [sweep cef9c284] decl: swap declarations `u8* tex;` / `s32 k;` -> 99.39% (same)
  [sweep 55a4f612] decl: swap declarations `s32 k;` / `s32 idx;` -> 99.39% (same)
  [sweep 97d453ff] decl: swap declarations `s32 idx;` / `f32 scale = 0.5f;` -> 99.39% (same)
  [sweep 7b34a513] decl: swap declarations `f32 scale = 0.5f;` / `f32 zOff = 0.0f;` -> 99.39% (same)
  [sweep 86458be7] decl: swap declarations `f32 zOff = 0.0f;` / `f32 w;` -> 99.39% (same)
  [sweep fae7ac9e] decl: swap declarations `f32 w;` / `f32 h;` -> 99.39% (same)
  [sweep 700620a1] decl: reverse all declarations -> 99.22% (worse)
  [sweep 1b719657] decl: move `GXTexObj texObj;` last -> 99.39% (same)
  [sweep b98aede3] decl: move `GXTlutObj tlutObj;` last -> 99.39% (same)
  [sweep 56b1414e] decl: move `u8* node = *(u8**)(grou...` first -> 99.39% (same)
  [sweep e79cbc96] decl: move `u8* node = *(u8**)(grou...` last -> 99.39% (same)
  [sweep a352d065] decl: move `u8* base;` first -> 99.39% (same)
  [sweep 57c95c45] decl: move `u8* base;` last -> 98.88% (worse)
  [sweep 6b4a57fb] decl: move `u8* tex;` first -> 98.89% (worse)
  [sweep 2fb6e0a9] decl: move `u8* tex;` last -> 99.39% (same)
  [sweep 375f6064] decl: move `s32 k;` first -> 98.89% (worse)
  [sweep 235955cc] decl: move `s32 k;` last -> 99.39% (same)
  [sweep 903a5c89] decl: move `s32 idx;` first -> 98.89% (worse)
  [sweep cee45560] decl: move `s32 idx;` last -> 99.39% (same)
  [sweep 23ebd50f] decl: move `f32 scale = 0.5f;` first -> 99.39% (same)
  [sweep cffef3d9] decl: move `f32 scale = 0.5f;` last -> 99.39% (same)
  [sweep 44381e2a] decl: move `f32 zOff = 0.0f;` first -> 99.39% (same)
  [sweep 1ab850e6] decl: move `f32 zOff = 0.0f;` last -> 99.39% (same)
  [sweep 57acdbcc] decl: move `f32 w;` first -> 99.39% (same)
  [sweep 25eaaf84] decl: move `f32 h;` first -> 99.39% (same)
  [sweep 5b3bffe1] invert: L34: invert if (node[0x4F] != 0) / else -> 99.36% (worse)
  [sweep e695cdfe] invert: L42: invert if (base == NULL) / else -> 94.33% (worse)
  [sweep ab960402] invert: L47: invert if (*(void**)(tex + 0x4) != NULL) / else -> 90.94% (worse)
  [sweep 43dddc9d] loop: L30: for (k = 0; k < 4; ...) -> while -> 99.39% (same)
  [sweep b0871cab] loop: L30: for (k = 0; k < 4; ...) -> do/while -> 99.39% (same)
  [sweep 71a89721] loop: L59: for (k = 0; k < 4; ...) -> while -> 99.39% (same)
  [sweep 08ee5ea2] loop: L59: for (k = 0; k < 4; ...) -> do/while -> 84.58% (worse)
  [sweep 4adbaddc] deinit: L3: `node` initialiser -> assignment after the declarations -> 99.39% (same)
  [sweep 255e767e] deinit: L8: `scale` initialiser -> assignment after the declarations -> 99.39% (same)
  [sweep 383342b8] deinit: L9: `zOff` initialiser -> assignment after the declarations -> 99.39% (same)
