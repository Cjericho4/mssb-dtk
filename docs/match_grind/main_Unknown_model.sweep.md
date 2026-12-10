# Sweep log: main/Unknown/model

Written by tools/match_sweep.py. One line per variant it built; the id in
brackets is what stops a later run repeating it. Hand-made attempts belong in
the unit's checkpoint, not here.

## fn_8001F16C (2026-12-10): no improvement
baseline: 99.15% [REG:gs]
  [sweep 4fe12132] decl: swap declarations `ActorObjectTable* table;` / `s32 i;` -> 98.94% (worse)
  [sweep 3e128840] decl: swap declarations `s32 i;` / `u8* obj;` -> 99.15% (same)
  [sweep 81c29548] decl: swap declarations `u8* obj;` / `ActorObjectEntry* entry;` -> 99.15% (same)
  [sweep c6f80401] decl: reverse all declarations -> 98.94% (worse)
  [sweep 021ca1fc] decl: move `ActorObjectTable* table;` last -> 98.94% (worse)
  [sweep 38183276] decl: move `s32 i;` last -> 99.15% (same)
  [sweep 11869650] decl: move `u8* obj;` first -> 99.15% (same)
  [sweep 1c5769bd] decl: move `ActorObjectEntry* entry;` first -> 99.15% (same)
  [sweep 05443508] type: L2: `s32 i;` s32 -> int -> 99.15% (same)
  [sweep 70f5cbb4] type: L2: `s32 i;` s32 -> u32 -> 97.98% (worse)
  [sweep e3807a03] loop: L9: for (i = 0; i < table->count; ...) -> while -> 99.15% (same)
  [sweep bc7f1628] loop: L9: for (i = 0; i < table->count; ...) -> do/while -> 88.94% (worse)
  [sweep 84763303] cast: L10: (u8*)hugeAnimStruct.objects[..] -> ((u8**)hugeAnimStruct.objects)[..] -> 93.70% (worse)

## fn_8001DB74 (2026-12-10): no improvement
baseline: 99.30% [REG:g_vs+gs]
  [sweep b3983f33] decl: swap declarations `ActorObjectEntry* entry;` / `u16 i;` -> 97.98% (worse)
  [sweep dbdd9914] decl: swap declarations `u16 i;` / `u16 mode;` -> 98.88% (worse)
  [sweep 09ef0b37] decl: swap declarations `u16 mode;` / `u8* obj;` -> 98.80% (worse)
  [sweep f1e15284] decl: reverse all declarations -> 97.48% (worse)
  [sweep bff2ef4d] decl: move `ActorObjectEntry* entry;` last -> 97.48% (worse)
  [sweep b20c7663] decl: move `u16 i;` last -> 98.60% (worse)
  [sweep b7b523a7] decl: move `u16 mode;` first -> 97.77% (worse)
  [sweep 07ceeb61] decl: move `u8* obj;` first -> 97.48% (worse)
  [sweep c6aff54a] type: L2: `u16 i;` u16 -> int -> 90.57% (worse)
  [sweep c95f6afc] type: L3: `u16 mode;` u16 -> int -> 91.59% (worse)
  [sweep 057c1856] loop: L35: for (mode = 0; mode < returnSc...; ...) -> while -> 99.30% (same)
  [sweep eeee7790] loop: L35: for (mode = 0; mode < returnSc...; ...) -> do/while -> 98.47% (worse)
  [sweep 22761c7b] compound: L41: entry->boneParam &= ... -> = entry->bo... & ... -> 99.30% (same)
  [sweep 41a7e78c] cast: L8: (u8*)hugeAnimStruct.objects[..] -> ((u8**)hugeAnimStruct.objects)[..] -> 94.21% (worse)

## fn_80011A60 (2026-12-10): no improvement
baseline: 99.00% [REG:gv]
  [sweep c2974520] decl: swap declarations `s32 n;` / `s32 idx;` -> 99.00% (same)
  [sweep 7050a1a9] decl: swap declarations `s32 idx;` / `s32 i;` -> 99.00% (same)
  [sweep d2e9479f] decl: swap declarations `s32 i;` / `u8** slot;` -> 99.00% (same)
  [sweep cac62735] decl: swap declarations `u8** slot;` / `s8* part;` -> 99.00% (same)
  [sweep 06609371] decl: reverse all declarations -> 99.00% (same)
  [sweep 74a09e6c] decl: move `s32 n;` last -> 99.00% (same)
  [sweep 09c3052f] decl: move `s32 idx;` last -> 99.00% (same)
  [sweep f6904cc5] decl: move `s32 i;` first -> 99.00% (same)
  [sweep 17f9fb45] decl: move `s32 i;` last -> 99.00% (same)
  [sweep 7658a281] decl: move `u8** slot;` first -> 99.00% (same)
  [sweep 48cc2318] decl: move `s8* part;` first -> 99.00% (same)
  [sweep e64f5936] type: L1: `s32 n;` s32 -> int -> 99.00% (same)
  [sweep cd7949c0] type: L1: `s32 n;` s32 -> u32 -> 98.08% (worse)
  [sweep 5ca7e5e6] type: L2: `s32 idx;` s32 -> int -> 99.00% (same)
  [sweep ba5f7d38] type: L2: `s32 idx;` s32 -> u32 -> 96.23% (worse)
  [sweep ca6792fe] type: L3: `s32 i;` s32 -> int -> 99.00% (same)
  [sweep e1371c44] type: L3: `s32 i;` s32 -> u32 -> 99.00% (same)
  [sweep eb6bee3c] loop: L8: for (n = 0; n < 4; ...) -> while -> 99.00% (same)
  [sweep fb6af874] loop: L8: for (n = 0; n < 4; ...) -> do/while -> 96.08% (worse)
  [sweep 5c9c4286] loop: L29: for (i = 0; i < 13; ...) -> while -> 99.00% (same)
  [sweep d0cf3eec] loop: L29: for (i = 0; i < 13; ...) -> do/while -> 82.42% (worse)
