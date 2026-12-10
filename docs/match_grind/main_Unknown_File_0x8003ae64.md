# main/Unknown/File_0x8003ae64  (.text 85.05%, 5/12 functions matched)
readability pass pending: startMemoryCardCheck, fn_8003BB90

| function | status | pct | what is left |
|---|---|---|---|
| fn_8003E8D8 | pending | 99.73 | no lead logged |
| fn_8004053C | pending | 98.76 | step 5 load order (lbl_800E6910 before lbl_802D4AE0) |
| fn_8003AECC | pending | 94.43 | no lead logged |
| fn_8003B5B0 | pending | 92.02 | no lead logged |
| fn_80040C14 | pending | 91.64 | no lead logged |
| fn_8003F2B8 | pending | 99.24 | base assignment before the fn_8004157C call; register numbering in inlined isSaveImageValid loops |
| sceneDrawingLogic | pending | 67.77 | full redraft |

## fn_8004053C
dead ends:
- casts, pointer arithmetic and `!mode1A` forms of the step 5 call: no change
- `u8` msg parameter in the shared prototype: removes the extra clrlwi before fn_8004A34C, but costs fn_8003BB90 and others
worked:
- ternaries written `mode1A == 0 ? 6 : 0x15` (the target loads 0x15 first)
- step 0xD child-state switch with separate bodies for 1, 2, 8, 5, 9, 7, in that order
next: make the step 5 call load lbl_800E6910 before lbl_802D4AE0 (target order). The argument forms above did not do it.

## fn_8003B5B0
worked:
- `(node->mode1B & 7u) == 7`
next: none logged.

## fn_80040C14
worked:
- `(node->mode1B & 7u) == 7`
- status-to-flag test as `case 0: case 4: flag1D`
next: none logged.

## fn_8003F2B8
dead ends:
- case 13 body as `static inline buildSaveImage(u8 *)`: 97.72, reverted
- fn_8004157C result into a temp before `base`, reusing an unrelated local: 99.15
- isSaveImageValid flag as a ternary (97.86) or `u8 ok` (98.31)
- isSaveImageValid index forms (98.25); flags-only pointer (+0.01, not kept)
- `memcpy(..., 4)` (98.07, 98.29); `&g[0]` or s32 locals: no change
- case 13 as a for-up or for-down loop (96.57, 96.37 to 96.63)
- `for (i = 2; i >= 0; i--)` for the 3x sth loop: 94.39%. The target is a real loop; ours stays unrolled either way.
worked:
- body ported from the standalone draft: case 18 as an inline validity check with early returns, case 2 with separate 7 and 8 bodies, case 20 falling into 21
- `base = lbl_802D4B00` before the fn_8004157C test (the only form that keeps base in r30); every save-image access goes through base
- case 13: the 0x5F4 store before the 0x46 store; loop as `i = 2; do { ... } while (i-- != 0);`
- isSaveImageValid: `ok = ok != 0;` then `if (!ok)`
- case 29 as `switch (state)` with case 1 and default
next: `base` is materialised before the fn_8004157C call (3 extra instructions; the target computes r30 after the call). Lead: type g_d_GameSettings through GameInitVariables (the unit declares it u8[0x58]).

## sceneDrawingLogic
worked:
- `mode1B & 7` kept (scores higher here than the `== 7` form)
next: full redraft; the earlier draft is about 400 bytes short of the target.

## Open questions
- Enum-shaped values with no enum in the repo: SceneNode.step (per-task state machines), result1C (scene result: 1 ok, 2 error, 5, 7, 8, 9, 0xA to 0xD), mcardState.status codes, fn_8004A34C message ids.
- fn_8003AE70 reads three status bytes of the save image (lbl_802D4B00 +0x94, +0x95, +0x96) with no known names.
