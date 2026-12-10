# game/game/minigame/kinoko  (.text 99.45%, 13/15 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| kinoko_updateRibbons | exhausted | 98.64 | register numbering only (shift loop i/dst/src, inlined fn_3_169D00 copies 2-6) |
| kinoko_drawRibbons | exhausted | 99.64 | register numbering only (loop 1 back/q in r30/r29 swapped; draw loop i/base r30/r29 vs r28/r30) |

## kinoko_updateRibbons (fn_3_16A07C)
worked:
- Per-ribbon colour advance written out (`x++; if (x >= 6) x -= 6;`); ribbon state referenced directly, no local pointer.
- fn_3_169D00 index form: loop on `i` only, `if (ribbon->points[i].active) { cur = &ribbon->points[i]; prev = &ribbon->points[i - 1]; ... }`. Kept at 98.63; the inlined fn_3_169D00 stays at 100.
dead ends:
- Keeping the `cur--` pointer with `if (ribbon->points[i].active)`: 97.68, but fn_3_169D00 drops to 93.17.
- Caller argument shapes (`ribbons + k`, `(Ribbon*)&...points[0]`) and a `ribbon->points + 24` init: no change.
- Declaration permutations of count, i and alpha: none better. `u32 i` with `RIBBON_POINTS - 1 - i`: no change. `i > 0`: no gain. Int alpha: 98.59. Alpha after the first memcpy: 97.45. Shift loop in a static inline: 98.60.
next: none; the log marks it exhausted.

## kinoko_drawRibbons (fn_3_169984)
worked:
- Inactive branch first; sort compare `a->z > b->z`.
- Sort loop indexes `order[i]` and `order[j]` directly (no pointers a and b): 95.02.
- front and back initialised just before loop 1, as u32 indices. Back branch stores the index before z.
- Loop 1 sets `q = &ribbonQuads[i]` each iteration (not `q++`).
- Locals declared front, back, i, j, q (99.42 before the count change).
- Loop 1 counts with `j`; sort keeps `i` outer and `j` inner: 99.64.
dead ends:
- No change: draw loop with a j/k/front counter, separate `quad` variable, `ribbonQuads + idx`, init order back/front, for-init comma form, `back -= 1`, `continue` form.
- Worse: struct assignment swap (93.5), active branch first (95.99), post-increment in the subscript (89.6), back or front as a pointer (99.10 / 97.13), `q++` (98.30), int or s32 front/back (97.03).
- Full 120-permutation sweep of front, back, i, j, q: no better than the chosen order.
next: none; the log marks it exhausted.

## Open questions
- `GXEnum.h` has `GX_TG_MTX2X4` = 0 and `GX_TG_MTX3X4` = 1, swapped against the real SDK. kinoko uses the repo's `GX_TG_MTX3X4` (value 1). The header is not changed because many files use it.
- `RibbonState.charID` goes to `getAnimationCollisionOffset` as an animation slot index, so `CHAR_ID` typing is not evidenced.
- `(s8)g_Minigame.playerIDWithPowerup[0] == -1` is left as is. A player index is compared there, not a `CHAR_ID`, and no named "none" sentinel exists.
- The log's last entries for `kinoko_getBonePos` and `kinoko_setRibbonHead` say exhausted at 91.87 and 96.44. The report now shows both at 100%, and the log does not record what closed them. Their dead ends are not kept here.
