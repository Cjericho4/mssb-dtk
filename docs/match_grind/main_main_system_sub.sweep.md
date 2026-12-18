# Sweep log: main/main/system/sub

Written by tools/match_sweep.py. One line per variant it built; the id in
brackets is what stops a later run repeating it. Hand-made attempts belong in
the unit's checkpoint, not here.

## byteWiseMultiply (2026-12-10): no improvement
baseline: 89.38% [REORDER/OPCODE]
  [sweep 509b86c1] decl: swap declarations `int s = (u8)scale;` / `f32 f;` -> 89.38% (same)
  [sweep 58fe71a1] decl: swap declarations `f32 f;` / `u32 result;` -> 89.38% (same)
  [sweep bb893212] decl: reverse all declarations -> 89.38% (same)
  [sweep 1ce1ed60] decl: move `int s = (u8)scale;` last -> 89.38% (same)
  [sweep 1ab7c294] decl: move `u32 result;` first -> 89.38% (same)
  [sweep 58fe71a1] perm: order s,result,f -> 89.38% (same)
  [sweep 509b86c1] perm: order f,s,result -> 89.38% (same)
  [sweep 1ce1ed60] perm: order f,result,s -> 89.38% (same)
  [sweep 1ab7c294] perm: order result,s,f -> 89.38% (same)
  [sweep bb893212] perm: order result,f,s -> 89.38% (same)
  [sweep 75ede146] type: L1: `int s = (u8)scale;` int -> s32 -> 89.38% (same)
  [sweep 6928eb0b] type: L1: `int s = (u8)scale;` int -> u32 -> 75.18% (worse)
  [sweep 993bd381] type: L3: `u32 result;` u32 -> s32 -> 89.38% (same)
  [sweep 981b75f3] type: L3: `u32 result;` u32 -> int -> 89.38% (same)
  [sweep 77ed61d6] deinit: L1: `s` initialiser -> assignment after the declarations -> 89.38% (same)
  [sweep aefe1c43] compound: L9: result |= ... -> = result | ... -> 89.38% (same)
  [sweep 27fe57ae] compound: L11: f /= ... -> = f / ... -> 89.38% (same)
  [sweep dfc25a88] compound: L12: result |= ... -> = result | ... -> 89.38% (same)
  [sweep 2d8a3301] compound: L13: result |= ... -> = result | ... -> 89.38% (same)

## byteWiseMultiply (2026-12-10): no improvement
baseline: 95.81% [REORDER/OPCODE]
  [sweep a8e9652c] decl: swap declarations `int s = (u8)scale;` / `f32 f;` -> 95.81% (same)
  [sweep 5d49efa0] decl: swap declarations `f32 f;` / `u32 result;` -> 95.81% (same)
  [sweep 6fcf586b] decl: reverse all declarations -> 95.81% (same)
  [sweep dc1ba39f] decl: move `int s = (u8)scale;` last -> 95.81% (same)
  [sweep 298506c4] decl: move `u32 result;` first -> 95.81% (same)
  [sweep 5d49efa0] perm: order s,result,f -> 95.81% (same)
  [sweep a8e9652c] perm: order f,s,result -> 95.81% (same)
  [sweep dc1ba39f] perm: order f,result,s -> 95.81% (same)
  [sweep 298506c4] perm: order result,s,f -> 95.81% (same)
  [sweep 6fcf586b] perm: order result,f,s -> 95.81% (same)
  [sweep 2abb9d8c] type: L1: `int s = (u8)scale;` int -> s32 -> 95.81% (same)
  [sweep e76a565c] type: L1: `int s = (u8)scale;` int -> u32 -> 83.36% (worse)
  [sweep 773a8028] type: L3: `u32 result;` u32 -> s32 -> 95.81% (same)
  [sweep a348cba6] type: L3: `u32 result;` u32 -> int -> 95.81% (same)
  [sweep 31f3811f] deinit: L1: `s` initialiser -> assignment after the declarations -> 95.81% (same)
  [sweep c113df8a] compound: L9: result |= ... -> = result | ... -> 95.81% (same)
  [sweep d868166e] compound: L11: result |= ... -> = result | ... -> 95.81% (same)
  [sweep b5380c90] compound: L13: f *= ... -> = f * ... -> 95.81% (same)
  [sweep 586d7c7a] compound: L14: result |= ... -> = result | ... -> 95.81% (same)
