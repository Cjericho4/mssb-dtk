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
next: check the actor lookup type. Effect ID locals and changes to the inlined slot release do not fix the register rotation.

## fn_3_C1004
dead ends:
- Open-coding findChargeSlot in this function: 99.65 to 99.08.
- 2-D `chargeTexData[4][16]` indexing in the inlined fn_3_C0D10: this function fell to 84.82.
- `i = (row + 2) * 16` for the second half in fn_3_C0D10: this function rose 1.23, but fn_3_C0D10 fell 10.66 (rejected).
worked:
- fn_3_C0D10 second half uses `int j = i + 0x20;` for the byte stores and copy source only, with destinations still `i + 0x22`, `i + 0x24`, `i + 0x28`: 93.18 to 99.65.
next: caller-side changes: precompute `node->alpha * node->timer / 10` into a local, and `u8* color = chargeColor[slot]`.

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
next: check the declaration of fn_80027674 against its owner. Explicit charge slot and position pointers match the branch but move the saved registers.

## Open questions
- Effect ids 0x17 and 0x18 are raw literals in calls to fn_80027674 and fn_80027918. No enum was checked.
