# main/Unknown/File_0x80058050  (.text 87.90%, 0/2 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| fn_80057CAC | pending | 96.45 | SHOW_FLAGS loop: target reads scoutFlagsAchieved[i] as `addis; lbz -0x3077(rX)`, ours hoists `addis; subi` (3 extra instructions); zero copies `mr r8/r10, r6` from played; CLOSE-case store order (RemoveRequested before StepStarted) |
| scoutFlagMenu | pending | 79.37 | same array-read shape as fn_80057CAC (target one addis for both scoutFlags arrays, ours two subi); home_AwaySetting == 1 compare shape |

## fn_80057CAC
dead ends:
- `(fn(...) != FALSE) == TRUE` test folds to cmpwi r3, 0; the count form `done = 0; done += fn(...) != FALSE; if (done == 1)` gives the target's neg/or/srwi.
- Flag index: every ordering of {firstHandle, j, i * 5, 32} as a direct index and as MENU_RECORD(scene, ...) slot, with and without inner parentheses, and through a static inline record getter; only `firstHandle + 32 + j + i * 5` keeps the target's add order.
- played as BOOL/int (cmpwi instead of clrlwi.), s8, initialised at declaration, `played |= TRUE`, assigned before vs after the record store.
- i or j as int, u32, s16, u16, u8, s8.
- Inner bound as `(s32)` cast, `>` reversed, `*(arr + i)`, `(&arr[0])[i]`, a static inline getter (s8 and s32 return), `scoutFlagsRequired[i + 9]` (diagnostic): all keep the hoisted subi.
- while form of the inner loop: no change. do/while gave 93.68 but runs the body when the count is 0, so it changes behaviour.
- All 6 orders of the three CLOSE-case stores; none gives the target's li r4,1 / li r0,0 order and stb order.
- scene assigned after the declarations; declaration order of the locals.
worked:
- Draft from the asm: switch on scoutFlagMenuState, StepStarted guards, done-count tests: 88.96.
- Flag record index `firstHandle + 32 + j + i * 5` (SCOUT_FLAG_RECORD): 92.24 -> 95.53.
- `played = FALSE` inside the `!StepStarted` block: 95.53 -> 96.41.
next: find the source shape that leaves `g_TeamManagement.scoutFlagsAchieved[i]` as addis plus a load displacement inside the loop (the same shape would fix scoutFlagMenu's two subi); the zero copies may follow from it.

## scoutFlagMenu
worked:
- Draft from the asm: prologue, addGraphicsElementToScene, 9-player loop, slot-4 frame, opponent-captain branch: 39.06.
- SHOW-record block as a macro, duplicated per branch, and if/else instead of ternaries for the slot choice: 39.06 -> 69.14.
- Opponent captain copied to a signed s32 local before the compare (target uses cmpwi): 69.14 -> 70.26.
- SCOUT_FLAG_RECORD index order (`firstHandle + 32 + j + i * 5`), shared with fn_80057CAC: 73.29 -> 79.37.
next: the scoutFlagsRequired/Achieved base shape (see fn_80057CAC next); then the home_AwaySetting == 1 test in the xori-shaped form.

## Open questions
- `teamName[1]` (0x470E in Static_Stats_Tables) is used as `(x % 4) << 16` for the frame of the opponent-captain record. The codegen matches; the field name is a guess from the header and was not renamed.
- `lbl_80107688` is declared `UIRecordDescriptor lbl_80107688[]` in this file's header. The name comes from symbols.txt; the real name is unknown.
- fn_80057CAC was placed in this unit by the default gap rule (docs/splits.md). Nothing in it contradicts that: it is scoutFlagMenu's per-frame callback (scoutFlagMenu stores it in currentDrawingItem->func) and uses the same g_TeamManagement scout-flag fields and flag-record layout. A real name for it needs evidence beyond that.
- Sound id 0x1B1 (vol 0x7F, pan 0x3F) has no name; team_management_screens.c uses the same call.
- extabindex is 91.67%; the entries carry function sizes, so the likely cause is scoutFlagMenu's size (0x344 in the target) not yet matching. Not verified.
