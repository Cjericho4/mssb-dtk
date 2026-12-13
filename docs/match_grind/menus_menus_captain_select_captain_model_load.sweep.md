# Sweep log: menus/menus/captain_select/captain_model_load

Written by tools/match_sweep.py. One line per variant it built; the id in
brackets is what stops a later run repeating it. Hand-made attempts belong in
the unit's checkpoint, not here.

## fn_2_16A98 (2026-12-13): no improvement
baseline: 98.63% [REORDER/OPCODE]
  [sweep af01b15c] decl: swap declarations `CapSlot *obj;` / `ActorObjectEntry *e;` -> 98.63% (same)
  [sweep deb70d04] decl: swap declarations `ActorObjectEntry *e;` / `f32 speed = 0.0f;` -> 98.63% (same)
  [sweep cf62fb77] decl: swap declarations `f32 speed = 0.0f;` / `int boneKind;` -> 98.63% (same)
  [sweep 67457fdd] decl: swap declarations `int boneKind;` / `int animIdx;` -> 98.42% (worse)
  [sweep b1427a51] decl: swap declarations `int animIdx;` / `u8 seq;` -> 98.63% (same)
  [sweep f1ae3c27] decl: reverse all declarations -> 98.08% (worse)
  [sweep 475c3173] decl: move `CapSlot *obj;` last -> 98.01% (worse)
  [sweep f523b387] decl: move `ActorObjectEntry *e;` last -> 98.63% (same)
  [sweep b65d7626] decl: move `f32 speed = 0.0f;` first -> 98.63% (same)
  [sweep 1def961c] decl: move `f32 speed = 0.0f;` last -> 98.63% (same)
  [sweep 9d973e2f] decl: move `int boneKind;` first -> 98.15% (worse)
  [sweep e93ba9ad] decl: move `int boneKind;` last -> 98.42% (worse)
  [sweep 32b689c3] decl: move `int animIdx;` first -> 98.01% (worse)
  [sweep 378a36e8] decl: move `u8 seq;` first -> 98.63% (same)
  [sweep ebef1fd8] type: L4: `int boneKind;` int -> s32 -> 98.63% (same)
  [sweep 26cb2cc8] type: L4: `int boneKind;` int -> u32 -> 98.63% (same)
  [sweep 9a741ab8] type: L5: `int animIdx;` int -> s32 -> 98.63% (same)
  [sweep eb50b1b0] type: L5: `int animIdx;` int -> u32 -> 98.22% (worse)
  [sweep e7912004] type: L6: `u8 seq;` u8 -> int -> 98.63% (same)
  [sweep db9ae467] deinit: L3: `speed` initialiser -> assignment after the declarations -> 98.63% (same)
  [sweep 76c8424c] invert: L15: invert if (obj->_26C == 0) / else -> 98.58% (worse)
  [sweep a9da002b] invert: L49: invert if (loop != 0) / else -> 98.58% (worse)
