# game/game/batting/charge_effects  (.text 99.35%, 10/13 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_3_C0854 | pending | 99.47 | register rotation of slot*32, -1 and effectId in the inlined release |
| fn_3_C1004 | pending | 99.65 | r29/r30 swap from the inlined fn_3_C0D10 row base |
| applyChargeAnimationEffect | pending | 97.64 | effectId arg compiles branchless; target branches before the fn_80027674 args |

## fn_3_C0854
dead ends:
- Open-coding the release with `effectId = getChargeEffectId(slot)` before the `actorIndex = -1` store: 83.62.
- `u8 effectId` local in fn_3_C11CC: C0854 98.03.
- Explicit `int effectId` local or declaration reorder in fn_3_C11CC: no change.
- Pointer-form actor lookup in a shared helper written as array index `((T**)(h + 0x2C50))[i]`: C0854 83.59 (base hoisted out of the loop).
- Open-coding the findChargeSlot loop in this function: no change.
worked:
- findChargeSlot as `int i = 1; do { ... } while (i-- != 0);`.
- fn_3_C11CC auto-inlines into this loop through the extern struct view `hugeAnimStruct.actors[i]`.
- In chargeEffect_end, the effect id as a ternary in the call (five spellings), as an if/else around two calls, or with the call before the slot store: fn_3_C0854 77.80 to 91.05 and chargeEffect_end itself 85.11 to 93.93. The id assigned to slot, actorIndex or immediate before the call: same code. getChargeEffectId as an if/else, with two returns or reusing its parameter: C0854 85.74, C1004 90.53, chargeEffect_end 87.23.
- getChargeEffectId return type u8/u32, local u32/s32, parameter s32: no change; parameter u32 or s16: C0854 98.56/93.39 and regresses chargeEffect_end.
- loop forms: `s16`/`int actorIndex` local before the test (99.47/98.56), `ChargeSlot* s` local (98.83), do/while, s32 i: no change.
next: check the actor lookup type. Effect ID locals and changes to the inlined slot release do not fix the register rotation. decomp-permuter 15 min at -j 2 (chargeEffect_end made static inline in base.c, base 75): no candidate below base. Neither chargeTex_setRowColor parameter types (u32/s32 row, s8 or int colours) nor s32 in findChargeSlot help. needs a fresh reader.

## fn_3_C1004
dead ends:
- Open-coding findChargeSlot in this function: 99.65 to 99.08.
- 2-D `chargeTexData[4][16]` indexing in the inlined fn_3_C0D10: this function fell to 84.82.
- `i = (row + 2) * 16` for the second half in fn_3_C0D10: this function rose 1.23, but fn_3_C0D10 fell 10.66 (rejected).
worked:
- fn_3_C0D10 second half uses `int j = i + 0x20;` for the byte stores and copy source only, with destinations still `i + 0x22`, `i + 0x24`, `i + 0x28`: 93.18 to 99.65.
- caller-side locals: `u8`/`int alpha` local and `int row = slot`: no change; `u8* color = chargeColor[slot]`: 88.63.
- chargeTex_setRowColor first-half spellings (`1 + row`, `(chargeTexData + 1)[row]`, pointer form, `row + 0`): identical code; storing r before a or a `u8* p` row pointer breaks chargeTex_setRowColor itself.
- match_sweep plain: nothing.
- decomp-permuter, 15 min at -j 2 (chargeTex_setRowColor made static inline in base.c, base 100): no candidate below base.
next: the swap is between row*16 and &chargeTexData[1] inside the inlined chargeTex_setRowColor, and applyChargeAnimationEffect has the same swap; a body change that keeps chargeTex_setRowColor at 100 and fixes both is the lead. needs a fresh reader.

## applyChargeAnimationEffect
dead ends:
- `getChargeEffectId(slot)` as the last argument: 90.91 (branch moves before all args).
- `f32 scale` local plus the helper: 93.99.
- Static inline wrapper `startChargeBurst(...)` around fn_80027674: 95.79.
- Other ternary spellings (`s8`, `u16`, `U` suffix, `slot != 0 ? ...`, `(u32)slot`): 91.25 to 93.03, all branchless.
- `if (slot == 0) call(0x18) else call(0x17)`: 86.36 (call is duplicated).
- `effectId` two-statement branch idiom before the call: 82.88 to 89.88 across variants.
- `ChargeSlot* entry` or `VecXYZ* pos` local pointers: tie or -0.15.
worked:
- Effect id argument as `slot <= 0 ? 0x18 : 0x17`: 92.00 to 96.40.
- fn_3_C0D10 inline: `row *= 16;` reusing the parameter instead of `int i = row * 16;`: 96.40 to 97.45.
- fn_3_C0D10 second-half body as in fn_3_C1004 above: 86.84 to 91.89.
- Config data labels split at object boundaries (see lessons): 91.89 to 92.00.
- the effect-id ternary as `slot < 1`, `slot > 0`, `!slot`, `slot >= 1`, `slot != 1`, `(u8)` arms or a `(u8)` cast, nested, `0x18 - 1`, int/u8 locals as arms, expression-inline helpers (`return slot == 0 ? 0x18 : 0x17;`): all branchless (91.25-97.45). MWCC turns every if/else diamond of two adjacent constants into cntlzw or subfic; only the if-without-else triangle in getChargeEffectId keeps the branch.
- the triangle helper as the last argument (90.91), as a non-inline static helper defined after use (90.91): branch hoisted before all arguments.
- static inline wrappers around fn_80027674 taking (origin, pos, [params,] scale, slot), (entry, params, scale, slot) or (slot, params), with or without the burstTimer store inside: 93.99-95.79. In the best (95.79) the float argument is computed before the branch as in the target, but the three pointer arguments are rematerialised after the join.
- `getBurstScale()` inline for the float argument plus getChargeEffectId: 95.79, same shape.
next: the target evaluates all five arguments in order and branches only for the last (li 0x18; beq; li 0x17; clrlwi), so the last argument is a triangle whose earlier arguments were already in r3-r5; find a construct that keeps the pointer arguments in registers across the branch. Check the declaration of fn_80027674 against its owner. needs a fresh reader.

## Open questions
- Effect ids 0x17 and 0x18 are raw literals in calls to fn_80027674 and fn_80027918. No enum was checked.
