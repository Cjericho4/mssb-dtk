# main/main/model/model  (unit 97.31%, .text 97.08%, 96/108 functions matched)
readability pass: done for the six functions matched on 2026-12-10 (fn_8001196C, fn_80011BE4, fn_80014A18,
fn_80015468, fn_800177B4, fn_8001F16C) and for fn_80011140, fn_800111B4, getAnimObjectActor, fn_80011358, LoadModel,
applyOrClearCharacterAnimation, applyCharacterAnimation, updateModelAnimations, loadCharacterHandItemSets,
resetGameStadiumStateOnExit, animateModelArmsGlovesBats and fn_8001F8A4. Older matches are not recorded per function.

| function | status | pct | what is left |
|---|---|---|---|
| fn_80011CA8 | exhausted | 66.51 | 472 bytes short; copy-in recomputes the record base; write-back through 28 stacked addresses |
| fn_8001500C | pending | 97.90 | r30/r31 registers; the effect search compares `(u8)typeId` in the target and keeps one copy of the table base |
| practice_loadAllGraphics | exhausted | 97.25 | typeId re-zero-extended; base registers; release-loop address order |
| fn_80016344 | exhausted | 98.56 | saved registers and effect address order |
| fn_80016710 | exhausted | 99.11 | r29/r30 swap and effect address order |
| setupAnimationModelMemory | exhausted | 85.74 | target sets the zero register once before the toy-field branch; source-order stores |
| animationInitializationRunnerRelated | pending | 85.32 | target unrolls the 13-slot clear and the 9-slot carve; ours keeps loops |
| fn_80018B74 | exhausted | 97.72 | scan registers |
| fn_80018DEC | exhausted | 90.37 | 108 bytes short: the one-pass first carve loop stays unfolded in the target |
| loadAndAnimateCharacter | pending | 99.70 | charObj/offset swap |
| setupStadiumLights | exhausted | 97.94 | 4 bytes over: light pointer copied through r3 |
| somethingFileHandlingLoadingRelated | exhausted | 95.51 | archive pointer reloads |

## fn_80011CA8
dead ends:
- First draft with a loop over snap pointers: 49.61%. Replaced by unrolled copies.
next: owner-form copy-in and write-back, with scalar reads via a recomputed record base.

2026-12-10: record address recomputed from obj[0x254] in the copy-ins (51.7-61.7), copy-ins as a 6-iteration loop
(45.5). Descriptor 0 alone addressed directly +0.36, worse at all six sites, not kept. Exhausted.
## fn_8001500C
dead ends: (u32) compare: 96.31.
worked: effect step with goto done: 94.67; HA(index*MODEL_RECORD_SIZE) form: 96.83.
worked: the found effect block written as `((ModelSlotBlock*)lbl_80118220)[i].field` at each store, with no `entry` pointer local: 96.83 to 97.90. The same change in the STEP_PRACTICE_EFFECTS macro leaves its users unchanged.
dead ends (with the indexed block): unsigned typeId compare 97.37, `i` stepped before `p` 97.54, both 97.01, `p = q` before `i = 0` with either: same.
next: the target zero-extends typeId for the compare (`clrlwi`) and has one `mr` of the table base before the loop where ours has `extsb` and two copies.

2026-12-10: unsigned typeId compare (96.29/95.95), HA_OBJ(slot) (95.32), `i` stepped before `p` (96.47).
## practice_loadAllGraphics
dead ends:
- Shared tail block for the 0x2D7C==0 / !=0 branches instead of a duplicated tail: about 48%.
next: zero-extend typeId before match loop.

2026-12-10: the effect search as `static inline findPracticeEffect` 94.86. Exhausted.
## fn_80016344
The results screen loads the MVP or captain. The modelData address lands in r26 instead of r30, shifting the three saved arguments.
dead ends:
- No exact twin. Compared fn_80016710 and loadPracticeEffect. Both share the busy flag, but the practice helper also clears a byte in the effect.
- Tested ModelLoadObject, ModelSlotBlock and a typed model header. Expanded loadSlotEffect and split the attach call into its own inline.
- Paired early and late object declarations with a cached file table or effect pointer. Passing the object from the caller also moves address calculation before the file check.
- Index-0 copy as its own inline (measured with fn_80016710): effect pointer as the first local and used for the
  loader argument and the final store 95.30; `slot`/`objIndex` stores swapped 98.57 here, 99.07 there; modelData or
  modelData[4] read into a local before the stores 97.71-97.84; `_04` copy first 97.74.
- The mulli result and the modelData field address are both compiler temporaries: dropping `slotOffset` for a direct
  `poolObjects[slot].effect` store, or passing the effect pointer as an inline parameter, gives identical code.
  A user pointer to the object or to the modelData field (declared first, last, or assigned in the condition)
  93.20-97.78; pool-view or HA() addressing of modelData 96.76-97.78; slotOffset assigned in the final block 98.52.
next: what makes the modelData field address the first saved temporary (r30) ahead of the slot offset; the late
effect address (lis through r3) follows from the same allocation order.

## fn_80016710
Only the practice branch differs. The target keeps the slot offset in r29 and the modelData address in r30. The effect address loads before the modelData reload.
dead ends:
- No exact twin. Compared fn_80016344 and loadPracticeEffect. The non-practice branch matches with slotOffset calculated after the missing-file check.
- Tested typed pool, file header and effect accesses, expanded loadSlotEffect, and separate inline helpers for the two paths.
- Paired slotOffset with reuse of the effect pointer and a narrower file index. Moving the offset ahead of the mode test and passing a local zero index lost the non-practice match.
- The index-0 variants listed under fn_80016344 were measured on both callers; none raised this function.
next: review how the compiler treats the constant effect index across actRelated. Check both callers together.

## setupAnimationModelMemory
dead ends:
- Unsigned loop variables (`u32 i` / `entry`): 63.01%, no gain (reverted).
- Byte-offset `off` with `(u8*)lbl + off + k`: 63.07% (superseded).
next: zero stores in source order.

2026-12-10: the four record clears as one loop (84.93, same). Exhausted.
## animationInitializationRunnerRelated
dead ends:
- Three 54-record max scans rewritten as pointer-walk helpers with the 9/6 fields unrolled per group: 44.41% (reverted; the draft was 68.82%).
next: unroll shape (nine-slot carve, 13-slot clear).

2026-12-10: the 13-slot clear with a second counter `t` (85.10 -> 85.32). Second counter on the carve loop
77.50, on both 80.16, `u8 t` 84.77.
## fn_80018B74
worked: total sizeD + (sizeA + (sizeB + sizeC + sizeE)) * 4: 96.30; declaration orders: 97.50.

2026-12-10: chained or separate zeroing of the five maxima (97.50-97.56); the sweep's maxD-initialiser win (97.59)
treats one of five identical maxima differently, so its sweep_wins.json entry must not be applied. Exhausted.
worked: maxima and mode declared maxD, maxE, mode, maxB, maxC, maxA: 97.72, the best of 437 of the 720 orders of
the five maxima and mode (the rest unmeasured; the size declarations were not permuted).
## fn_80018DEC
dead ends: first loop for (n = 15; n > 14; n--): 81.03 (folded).
worked: do/while (j-- != 0) first loop and for (; n > K; n--): 80.09; *(u32*)(HA(n*4) + 0x2CA8): 84.18.
next: first one-pass carve loop shape.

2026-12-10: the one-pass loop as while / for / do-while, `n = 15` moved: the compiler folds every plain form
(87.11); do-while 89.99. Exhausted.
## loadAndAnimateCharacter
dead ends: structured duplicated block: 88.88.
worked: goto attach: 98.52.
next: charObj/offset swap.

2026-12-10: float reset reordered (95.9/96.2), declaration order (98.37), bone-track inline (96.78), threshold
read directly (93.67). Exhausted.
worked: literal 0.0f instead of lbl_803CC4B8 for the reset store: 99.70 (the load moves above the byte stores).
dead ends: charObj, actor, firstBoneExtra and i declared at block top in all 24 orders, threshold inside or
outside (no change before or after the literal); loop as while, `int i`, threshold declared first (99.70);
`u32 i` 99.35; walking bone pointer 98.71.
## setupStadiumLights
dead ends: lbl_80367318[i]: 97.38.
worked: else-if dispatch and overlay addressing: 97.94.
next: light pointer straight into r26.
dead ends: literal 0.0f for lbl_803CC4B8 in the LITInitAttn calls (no change).

2026-12-10: light loop as an inline (97.06/96.86); direct or `light[i]` indexing (97.38/97.53); `light++` before
`i++` 97.89. Exhausted.
## somethingFileHandlingLoadingRelated
dead ends:
- Effect count as a variable in both the alloc and loop 2 bound: 20.21%. The count in the alloc only gave 27.15%.
- First draft with literal 30 and inline computed sources: 22.71%, superseded.
next: table offset copied from i.

2026-12-10: source setup as an inline, two shapes (94.37). Exhausted.
## Address-order reorder (2026-12-10, user-approved)
model.c is built with `-inline auto`, so functions are emitted in source order; all 102 are now defined in ascending
address order after the file's types, data, macros and helpers, with a forward-declaration block. Function-scoped
macro views are re-applied around each function; single-definition macros are defined once. extab 78.20 -> 99.70,
extabindex 0 -> 95.02, .sdata2 77.88 -> 73.08 (about 6 of 120 bytes; pool layout), .data and every function
unchanged. The pre-reorder source is in build/.match_grind/model.c.prereorder (local only).

## Open questions
- `objdiff-cli diff -u` scores fn_800196D8, challengeMapRelated, fn_8001B35C, getAnimRelatedCoordinates and
  challengeMapMaybe at 99.74-99.98 (.sdata2 floats shown as @3230/@3780, not lbl_803CC4B8/lbl_803CC4D0); `report
  generate` scores all five 100. Use the report for these.
- fn_80011000, fn_80011140 and fn_800111B4 touch only screenTextArray / TextBank (font-page textures, block and channel
  clear, TextBank relocation called from menus text code); they read like text_init.c code (text_init.c ends at
  0x80011000), not model code. The split was moved on hugeAnimStruct evidence, which only the other three show.
- hugeAnimStruct+0x64 is now `actorTables[1]` (25 entries, BALL_MODEL_COUNT); fn_80011358 uses entries 21 + hand
  (hand 0-3, 4 = clear): the 21 is enum-shaped, no enum exists.
- screenTextArray+0x780..0x797 is now unk780 (file of four offsets), unk784[4], unk794; TextBank+0 is `u16 count`.
- HA_SLOTS.flags is s8 now (every read was already cast to s8; stores write -1). fn_8001196C and fn_80011BE4 matched.
- .data 45.09% was not moved by the reorder, so the jump tables are not only an ordering problem. .sdata2 is now 88.89%. The retail shadow callback has two translation calls, one per mode.
- The byte at `*HA(0x307A)` is compared with 0, 3 and 5 (a mode value); no enum exists.
- lbl_800EEA58: symbols.txt size 0x54, but fn_8001F8A4 reads 25 entries. One table or two is not provable.
- Literals left: 13 object slots, 54 characters, 19 files per character, lbl_80118220 sentinels.
- setupStadiumLights and fn_8001E488 share one body in the original; sharing drops fn_8001E488 to 94.47.
