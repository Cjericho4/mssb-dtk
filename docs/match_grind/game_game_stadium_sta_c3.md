# game/game/stadium/sta_c3  (.text 96.84%, 21/32 functions matched)
| function | status | pct | what is left (one line) |
|---|---|---|---|
| loadYoshiPark | pending | 86.52 | register allocation: target keeps a plant-pointer copy in r16 (placement loop) and 180.0f in f30; ours spills *animTable; frame 0x10 larger |
| fn_3_E4EF4 | pending | 95.96 | size-sum add operand order: target does (2c+4c)+24c, then 4c+... |
| processYoshiParkPlantBoundingBoxes | pending | 98.97 | register numbering (cfg, off*4, counters); same class as the bowser twin functions |
| fn_3_E4BE8 | pending | 94.98 | r30/r31 swap between offset*0xE8 and the plant pointer |
| controlYoshiParkPlants | pending | 96.30 | plant in r31, target uses r30 (target keeps &g_Ball in r31); inherited nadoRelated residual |
| tryPlantCatchAndBeginSpitAim | pending | 99.54 | acos result: target compares in f1 then fmr to f31; ours does frsp straight into f31 |
| nadoRelated | pending | 92.31 | target computes y/z after the x store; f0/f2 swap |
| updatePlantCatchState | pending | 99.25 | inherited fn_3_E29B4 plant->actor reload |
| fn_3_E29B4 | pending | 98.69 | target has one plant->actor load for both speed stores |
| advancePlantInteractionPhase | pending | 99.94 | fcmpu operand order |
| fn_3_E2324 | pending | 98.98 | register numbering (stadiumID, loop counters) |

## loadYoshiPark
dead ends:
- no ACTActor* local for the idle actor -> 83.24 (reverted)
worked:
- plant-count loop on an int counter, narrowed to u8 (target fully unrolls it)
- chained _34 alloc in the .data move (84.08 -> 84.55)
next: give the placement loop its own plant-pointer local, so it lives in r16 like the target.

## fn_3_E4EF4
dead ends:
- size terms reordered as u16, s32, VecSrcDst, f32 -> 95.38 (reverted)
worked:
- processYoshiParkPlantBoundingBoxes is no longer an empty inlined stub (80.13 -> 95.96)
next: size-sum add operand order, (2c+4c)+24c then 4c+...

## processYoshiParkPlantBoundingBoxes
dead ends:
- f32 x/y/z locals for the box position -> 94.23
worked:
- bowser stadiumObjCollision_Castle skeleton: objects indexed by *count; two offset boxes from a stack copy of YoshiObjControl
- `Vec pos` with &pos.x / &pos.y / &pos.z (target keeps &y/&z hoisted in registers) -> 98.97
next: compare register numbering with the bowser twin function (cfg, off*4, counters).

## fn_3_E4BE8
dead ends:
- Mtx joint declared before the plant local -> 94.98 (no change)
- no plant local, objects[offset] indexed at each use -> 86.12 (reverted)
worked:
- initial version mirroring bowser fn_3_C823C -> 94.98
next: the r30/r31 swap between offset*0xE8 and the plant pointer.

## controlYoshiParkPlants
worked:
- held ball pinned to root->+0x18->+0x44 (YoshiJointList.holdNode); `Vec held = {0}` scoped inside the holdingBall block -> 96.30
- switch(state) dispatch with advancePlantInteractionPhase and the fn_3_E2324 bite check as the common tail
next: target keeps &g_Ball in r31 and the plant in r30; ours is swapped. Part of the gap is inherited from nadoRelated.

## tryPlantCatchAndBeginSpitAim
dead ends:
- local acosf wrapper -> no change (reverted)
- ternary for the sign flip -> 99.06 (reverted)
worked:
- positive `<= reach` success block; float-to-u32 then (s16) cast for rng's argument
- locals declared in reverse order (m, joint, mouth, down, cross, facing, aimDir) so stack slots match
- placement pointer local
- `ang = spitAngleBase;` then `spitAngle = ang + ...`
- `if (!(PSVECDotProduct(&cross, &down) > 0.0f))` (fcmpo dot,0; bgt skip)
- returns E(u8, BOOL)
next: the target compares the acos result in f1 and then fmr's it to f31; ours does frsp straight into f31.

## nadoRelated
dead ends:
- cos hoisted into a local -> 85.86 (reverted)
- static inline setBallPosition(x, y, z) -> 92.21 (reverted; it added about 0.07 only)
worked:
- ang split into two statements, x/z written to g_Ball together -> 92.14
- `frame` declared before `speed` -> 92.31
next: the target computes y/z after the x store. Try that store order; f0/f2 are also swapped.

## updatePlantCatchState
dead ends:
- stationary branch tested first -> 52.68
worked:
- `if (0.0f != mag) return fn_3_E29B4(plant); return fn_3_E28DC(plant);` -> 98.04
- fn_3_E28DC and fn_3_E29B4 return E(u8, BOOL), so no clrlwi on the inlined returns -> 99.25
next: the gap is inherited from fn_3_E29B4 (plant->actor reload); fix that first.

## fn_3_E29B4
dead ends:
- ACTActor* local for the two speed stores -> 93.42 (reverted)
- speed staged through a local -> 98.69 (no change, reverted)
worked:
- eat-range test (radius 5.5*scale, height band 1.5..8.5*scale); low/high catch anim 4/5 via inlined fn_3_E25D0; speed from a function-local static const {0.8f, 1.0f, 1.2f} -> 98.69
next: the target has one plant->actor load for both speed stores. The ACTActor local was not the way to get it.

## advancePlantInteractionPhase
dead ends:
- `0.0f == scanBoneAttachmentData(...)` -> no change (reverted)
worked:
- switch on curAnim (case 1 goes idle when SHRINK/IDLE, else falls into 4/5); 7 -> face -spitAngle, anim 8; 8 -> anim 9 and PLANT_SHRINK; default anim 0; then AnimateActorBones and animFrame = fn_800B4C40(actor) -> 99.94
next: fcmpu operand order only.

## fn_3_E2324
worked:
- InMemFielder* local for the fielder loop (94.79 -> 98.63)
- angle through an int local before processFielderKnockout (the target extsh's it) -> 98.98
next: register numbering for stadiumID and the loop counters.

## Open questions
- deadBallReason values 1 and 3 (Ghidra: home run, ground-rule double) are enum-shaped, but no enum exists in the headers.
- 0xC8 is named plantType here; Ghidra calls it activePlantType.
- fn_800B4C40 is declared here as f32(void* actor). Its prototype lives outside this unit, and it has no other callers.
