# game/game/stadium/sta_c5  (.text 97.67%, 47/73 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| loadDKJungle | pending | 91.25 | register numbering; target reaches .bss/.data through one base |
| updateDKJungleControl | pending | 99.34 | register numbering in the size expression and inlined F6A94 loop |
| fn_3_F6A94 | pending | 95.65 | rodata names; register numbering (r7 vs r8) |
| updateDKJungleObjBoundingBoxes | pending | 97.56 | corner reads: target uses lfs 0x10 + addi, ours lfsu |
| processJungleObjectCollisions | pending | 96.54 | 12 bytes short; view pinned in r3 in the target |
| dkJungleBarrelCannonUpdate | pending | 97.83 | inlined F5C30 copies set up hugeAnimStruct too early |
| handleBarrelFiring | pending | 98.54 | ours keeps a second base register for bss |
| dkJungleBarrelCannonCutsceneUpdate | pending | 98.89 | barrelLauncherDataStruct should come off the tune base |
| dkBarrelLaunch | pending | 98.69 | control-point setup: target keeps a second base (addi 0x380) |
| dkBarrelAdvanceMotion | pending | 97.00 | bezier sum: target unrolls seven terms off pointer bases |
| fn_3_F2FFC | pending | 99.79 | sweep found nothing; hand work |
| fn_3_F2724 | pending | 99.85 | sweep found nothing; hand work |
| dkBarrel_collisionWithFielder | pending | 99.78 | fielder pointer lifetime across the sound call |
| dkBarrelSpawnGroundDust | pending | 98.94 | wheel-offset pointer temps (addi 0x22c) |
| handleDKJungleBarrel | pending | 99.22 | GPR numbering (stadiumID r27 vs r28) |
| fn_3_F1750 | pending | 97.52 | sweep found nothing; hand work |
| dkKlaptrapRoamUpdate | pending | 95.88 | 12 bytes short; pasted copy of jungleStadiumObjectRelated still inside |
| dkKlaptrapChaseUpdate | pending | 97.40 | prologue tune-base hoist for inlined fn_3_EF21C |
| fn_3_EFB54 | pending | 97.79 | 12 bytes long; carrier search loop not diagnosed |
| isPosOutsideKlaptrapZone | pending | 99.55 | sweep found nothing; hand work |
| klaptrapHitAnimation | pending | 98.38 | not diagnosed |
| fn_3_EECF4 | pending | 95.41 | target hoists li r3,1 above the stores |
| fn_3_EE96C | pending | 92.86 | fcmpu operand order |
| fn_3_EE67C | pending | 96.78 | switch tree: target tests case 3 first |
| fn_3_EE388 | pending | 97.80 | 12 bytes short; reroll block register allocation |
| fn_3_EDFAC | pending | 97.56 | sweep found nothing; hand work |

## loadDKJungle
dead ends:
- Routing lbl_3_bss_B154 slots through DKJungleBss in the loader: 86.74 (extra spill), reverted.
- Chained `_34` alloc: -0.02, not applied.
worked:
- Moved .data 0x1B820-0x1BA88 into the unit (DKJungleBarrelLauncherTable, KlaptrapTable, DrawHooks types): 83.70 -> 87.41.
next: `u8* base` only for the placement tables; read barrelAnim back from B218 to stop CSE.

## updateDKJungleControl
dead ends:
- Flat natural-order size expression: 98.58 (the factored form gives 99.34).
next: none untried.

## fn_3_F6A94
dead ends:
- `int count = maybeObjectCount` hoisted before the vertexOffsets statement: the loop unrolls, 0%.
- Permuter search: nothing.
next: none untried.

## updateDKJungleObjBoundingBoxes
dead ends:
- `q = &c[j]` pointer local in the corner loop: identical output.
- `q++` for corner 3: -0.7.
- Dropping the `obj` local for objects[k]._9C: identical.
next: none untried.

## processJungleObjectCollisions
dead ends:
- `int last = objectCount - 1` feeding both i and obj: 94.94.
- Other declaration orders: 95.05, 94.84.
next: none untried.

## dkJungleBarrelCannonUpdate
dead ends:
- `switch (status)` in place of the if-chain: 88.85 (wrong compare tree).
- Flags through named statics instead of the DKJungleBss local: 92.40.
next: none untried.

## handleBarrelFiring
dead ends:
- `lbl_3_bss_AEE0[1]` used directly: 96.58.
- `u8* base` local with fn_3_F4DAC pasted: 90.66.
- Named statics for the flags: 97.62 (from 97.91).
- StadiumObject* parameter: -0.8.
next: none untried.

## dkJungleBarrelCannonCutsceneUpdate
dead ends:
- Pasting the F5C30, F3AE0/F3BB0 and F4BA0 bodies with tune->launchers[i]: 83.40.
- Same paste with a launchers pointer local: 82.36.
- Swapping bss and tune declaration order: identical.
worked (pool only, not a function score change):
- Dead local `Vec up = {0,1,0}` reproduces the second pooled vector that follows `forward`.
next: none untried. The gap needs a shared layout for barrelRollSfxEmitterId and barrelLauncherDataStruct.

## dkBarrelLaunch
dead ends:
- Pasted copies of the fn_3_F2FFC and fn_3_F3EFC bodies: 75.39, against 97.73 with plain calls.
- `Vec* pts` local, or a flat `f32* pts` index: identical.
next: mix named bezierControlPoints[k] into the particle loop, with bss->points in the control-point half.

## dkBarrelAdvanceMotion
dead ends:
- Permuter search: nothing.
next: write the seven bezier terms explicitly; try `0.0f != PSVECMag(&vel)`.

## fn_3_F2FFC
dead ends:
- Sweep: declaration order, int types, abs idioms, compound assignment, casts, loop form: none helped.
- `Vec* cp` base pointer for bezierControlPoints: 73.6 (indexing the global directly gave 98.56).
- `f32 diff` reuse: +0.2 alone, but it flips MWCC auto-inline and drops dkBarrelLaunch and the cannon functions.
next: hand work. The target reuses one stack slot for the int-to-double conversions (frame 0x50, ours 0x60).

## fn_3_F2724
dead ends:
- Sweep: declaration order, int types, abs idioms, compound assignment, casts, loop form: none helped.
next: hand work; no untried lead recorded.

## dkBarrel_collisionWithFielder
dead ends:
- Shared static inline sound helper: MWCC auto-inlines this function into handleDKJungleBarrel (98 -> 45). Keep the expanded block.
next: keep the fielder pointer live past the sound call; try `fielderOrder` as a walking u8*.

## dkBarrelSpawnGroundDust
dead ends:
- Tune overlay swapped for lbl_3_data_1B974: 98.81 -> 87.91.
next: local `f32* off = tune->dustOffset[0]` variants.

## handleDKJungleBarrel
dead ends:
- Permuter search: nothing.
next: none untried.

## fn_3_F1750
dead ends:
- Sweep: declaration order, int types, abs idioms, compound assignment, casts, loop form: none helped.
- Swapping the pos store and load order: no gain.
next: a pos temp.

## dkKlaptrapRoamUpdate
dead ends:
- Calling jungleStadiumObjectRelated instead of the pasted body: about -1.4.
- StadiumObject* parameter: -0.6.
- Permuter search: nothing.
next: none untried.

## dkKlaptrapChaseUpdate
dead ends:
- `base + 0x274` replaced by lbl_3_bss_B154.animBank[0]: -1.2.
next: force an early use of `tune` so the prologue base matches the target.

## fn_3_EFB54
worked (pool only, not a function score change):
- Declarations swapped so the pooled order is {0,0,0} then axisX {1,0,0}.
next: the unrolled 9-entry carrier search; the target has a dead induction variable (`addi r4,r4,2`).

## isPosOutsideKlaptrapZone
dead ends:
- Sweep: declaration order, int types, abs idioms, compound assignment, casts, loop form: none helped.
- Pointer locals a and b: 68.7.
- `(s8)(i*2-1)` index: subi plus extsb.
next: hand work.

## klaptrapHitAnimation
dead ends:
- Permuter search: nothing.
next: none recorded.

## fn_3_EECF4
dead ends:
- Pointer-held indMtx stores: no change.
- Removing the held base local in favour of named statics: -9 to -10.
next: hoist `li r3,1` above the stores.

## fn_3_EE96C
worked (pool only, not a function score change):
- Target literal 3e4ccccc is one ulp below 0.2f; written as 0.19999999f.
dead ends:
- Pointer-held indMtx stores: no change.
- Removing the held base local in favour of named statics: -7 to -11.
next: fcmpu operand order (target uses mag, 0.0).

## fn_3_EE67C
dead ends:
- Flat 13-trip vertex-descriptor loop (not unrolled): 69.27.
- Switch cases in 3, 1, 2 order: -10. `case 1: break;` alone: -0.6.
next: none recorded; no case order found that changes the tree.

## fn_3_EE388
dead ends:
- `Vec* t = &bss->target` local: 75.6.
- Vec* pos, vel and target locals: 72.7.
- `0.0f != mag`, chained `pos.x = pos.y = 0`, and a sinY temp: lower, rejected.
- Permuter search: nothing.
next: none recorded.

## fn_3_EDFAC
dead ends:
- Sweep: declaration order, int types, abs idioms, compound assignment, casts, loop form: none helped.
- Named statics in place of the held base locals: 67.19.
next: hand work.

## Open questions
- Data layout: the .bss statics at AEE0..B21A and the .data block at barrelRollSfxEmitterId are one object in the target, reached through one base register. Named statics and a held base pointer each win in different functions.
