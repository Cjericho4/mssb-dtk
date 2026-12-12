# game/game/minigame/kinoko  (.text 99.97%, 14/15 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| kinoko_updateRibbons | pending | 99.93 | The five inlined bone lookups after the first use r19 instead of r20. |

## kinoko_updateRibbons
worked:
- Per-ribbon colour advance written out (`x++; if (x >= 6) x -= 6;`); ribbon state referenced directly, no local pointer.
- fn_3_169D00 index form: loop on `i` only, `if (ribbon->points[i].active) { cur = &ribbon->points[i]; prev = &ribbon->points[i - 1]; ... }`. Kept at 98.63; the inlined fn_3_169D00 stays at 100.
dead ends:
- Keeping the `cur--` pointer with `if (ribbon->points[i].active)`: 97.68, but fn_3_169D00 drops to 93.17.
- Caller argument shapes (`ribbons + k`, `(Ribbon*)&...points[0]`) and a `ribbon->points + 24` init: no change.
- Declaration permutations of count, i and alpha: none better. `u32 i` with `RIBBON_POINTS - 1 - i`: no change. `i > 0`: no gain. Int alpha: 98.59. Alpha after the first memcpy: 97.45. Shift loop in a static inline: 98.60.
worked:
- Walk backwards through the flat history. Index the source by the previous point. This matches the shift loop.
- Index the current point in the queue helper. Keep the previous point in a local.
dead ends:
- New pointer scopes, source and destination declaration orders, and pre- or post-decrements did not fix the bone position register.
- A local Vec pointer in kinoko_setRibbonHead changes its output and the caller.
next: Compare the position pointer lifetime in kinoko_initRibbonHistory with the frame update.

## Powerup holder

- Use the signed player slot for the pulse and the ribbon. Star Dash extends the same byte before both calls in sD_UpdateLoosePowerup at +0x3E0 and +0x404.
- Use -1 for an empty holder at g_Minigame + 0x1D74. The ribbon keeps its slot at +0x19DC.
- fn_80011604 accepts slots 0 through 12. It loads the object from hugeAnimStruct + 0x2C50 + 4 * slot. It stores the callback at object + 0x5C if the object exists.
- getAnimationCollisionOffset uses the same object table for the ribbon bones.

## Open questions
- `GXEnum.h` has `GX_TG_MTX2X4` = 0 and `GX_TG_MTX3X4` = 1, swapped against the real SDK. kinoko uses the repo's `GX_TG_MTX3X4` (value 1). The header is not changed because many files use it.
- The log's last entries for `kinoko_getBonePos` and `kinoko_setRibbonHead` say exhausted at 91.87 and 96.44. The report now shows both at 100%, and the log does not record what closed them. Their dead ends are not kept here.
