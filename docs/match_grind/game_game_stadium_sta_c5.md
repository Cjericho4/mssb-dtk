# game/game/stadium/sta_c5  (.text 99.69%, 69/73 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| loadDKJungle | pending | 98.45 | The target keeps barrelAnim in r31 and spills one byte fewer; the rest is a register permutation. |
| processJungleObjectCollisions | pending | 96.54 | The type test reads a different object on the first iteration. |
| handleBarrelFiring | pending | 99.60 | The target keeps the cannon in r30. Our code keeps it in r29. |
| dkBarrelAdvanceMotion | pending | 99.86 | The inlined Klaptrap collision block swaps f29 and f30. |

## loadDKJungle
dead ends:
- Access to the B154 slots through DKJungleBss adds a spill. Chaining the _34 allocation does not help.
- No change to the barrelAnim spill from: declaration order of any local, where `barrelAnim = idx` sits, `n` before `done`, init order of the barrel loop counters (chained inits are worse).
- The barrel loop counter `usedAnims` gets `li 0`; the target copies it from `i` (`mr r28, r30`). `usedAnims = i`, `= j`, `= n`, int `usedAnims` and a merged `_C2[0] = j` all give the same code.
- Raw byte store for boneParam measures lower (record only). A helper that also calls updateBoneParam is worse.
worked:
- Use the barrel launcher, Klaptrap and draw hook tables at .data 0x1B820 to 0x1BA88.
- Allocate the object arrays straight into stadiumObjectCollision (no reuse of `o`), so the walking pointer and the typed pointer stay in separate registers.
- One typed pointer (`DKJungleObjSlot` union) for barrels, cannons and Klaptraps; `o` walks the StadiumObject view.
- Typed `hugeAnimStruct.actorTables[3]->entries[...]` access; `int n = 0` at the top; `ids = stadiumObjectCollision._34 = ...`.
- u8 counts counted with `i` loops; `propCount = 2; propCount += barrelCount;`.
- Wario-style `idx++; xAnim = idx;` chain for the cannon, haze, spark and last models.
- Zero-fill loop as `if (count > i) for (; i < count; i++)`.
- `jungleActSetBoneParam` inline helper (like sta_c6 `toyActSetFrame`) for the barrel model boneParam store.
- Barrel loop: model index is its own counter `j`, bumped last (`i++; n++; launcherCfg++; barrelCfg++; usedAnims++; j++;`).
- Klaptrap loop: model index is its own counter `k = klapAnim`, bumped as `i++; klapCfg++; k++; n++;`.
next: Find why barrelAnim is spilled instead of kept in r31. r31 is free in our barrel loop, so look for one extra interference before it (anim chain, propCount loop) rather than in the loop.

## processJungleObjectCollisions
dead ends:
- A shared last index for i and obj does not match. Reordering declarations does not help.
- At +0xD0 the target tests byte 0x9D using the incoming view pointer. The loop sets the next object pointer at +0x16C. The donor reads an uninitialized pointer.
next: Check the first shadow test at the caller. Do not assume a stadium object at the view address.

## handleBarrelFiring
dead ends:
- Direct flag subscripts or a byte pointer and the expanded fn_3_F4DAC body change the register allocation.
- A StadiumObject parameter loses the typed cannon fields.
worked:
- Split the launch lock and chance flags at AEE1 and AEE2. Read the contact position in mode 2 and the landing spot in mode 1.
next: Check the lifetime of the inline sound helper in both launch paths.

## dkBarrelAdvanceMotion
dead ends:
- Reordering the trigonometric locals or passing the combined coordinates directly to fabsInline does not fix the register pair.
worked:
- Assign z and x separately. Test PSVECMag directly. Call fn_3_F3A5C for the position and rotation.
next: Check the two unused trigonometric calls in fn_3_F2724 for an inline rotation helper.

## Open questions
- Identify the enum names for the Klaptrap and cannon states.
