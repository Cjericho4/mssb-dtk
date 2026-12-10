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
