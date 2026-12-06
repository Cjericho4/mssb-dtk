# main/Unknown/File_0x800b0a14  (.text 99.25%, 4/6 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| removeCurrentDrawingItem | exhausted | 99.33 | Target loads ->prev into r4 and ->next into r3, then stores `stw r3, 0x8(r4)`; ours has the mirror assignment |
| resetAllDrawingStructs_tonop | exhausted | 97.55 | 3-way register rotation inside the inlined helper (target: list pointer r5, zero r3, &p[1] r7; ours r7, r5, r3) |

## removeCurrentDrawingItem
dead ends:
- Single prev local; two locals (prev, next); `static inline` helper holding both unlink stores and the func = NULL store: no gain.
- First unlink rewritten as `cdi->prev->next = cdi->prev->next->next`: 94.17.
- Swapped order of the two unlink statements: 92.89.
- File-wide flag and mw_version sweep: no gain for this function.
worked:
- Two plain statements: `cdi->prev->next = cdi->next; cdi->next->prev = cdi->prev;` (99.33).
next: None logged.

## resetAllDrawingStructs_tonop
dead ends:
- Body written out textually in place of the call: 0%. Same instructions, different registers.
- Body in a plain `static void` helper: 97.23, but the object gets a stray unreferenced symbol.
- Helper variants that did not change 97.55: `u32 i`; a `DrawingSceneStruct *head` parameter; init order `i = 3` before `p`; `while (--i)` in place of `while (--i != 0)`; counter assignments moved to the caller; explicit `q = &p[1]`.
- Nop loop folded into the helper through a callback parameter: 90.43. Helper cut down to the first loop only: 90.43.
worked:
- Body in `static inline void resetDrawingStructLists(void)` called from _tonop, with helper declarations `DrawingSceneStruct *p; int i;` (97.55).
next: None logged. The register rotation is open.

## Open questions
- DrawingStructArray_Count2 is not a count. It only selects which list insert appends to (DSS_Head1[Count2 * 2]). Reset sets it to 0, and nothing in this file increments it. Find the writer before renaming it (proposed: DrawingStructArray_ActiveList).
- DSS_Head1 names the whole 64-entry array. The DrawingStructArray_* sibling names suggest the array was DrawingStructArray. Not applied.
- lbl_80111300 (.data, 0x40 bytes) is a dummy DrawingSceneStruct used as the field-0x0C value of the sentinels. This file is its only observed use.
- Struct field 0x0C is named currentDrawingItem, the same as the global. Insert stores the creator's item there, and src/menus/yd_step.c reads `currentDrawingItem->currentDrawingItem->state`. parent or owner would be clearer. The rename touches the 100% yd_step.c and needs its own verified pass.
- File rename proposal, not applied: src/drawing/drawing_scene.c and include/drawing/drawing_scene.h. Deferred while the unit is still NonMatching.
