# menus/menus/rep_0B08  (.text 99.92%, 130/132 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_2_6F104 | pending | 98.45 | j counter order in r9; idx copy (mr r28) |
| fn_2_6E1D0 | pending | 99.50 | row and chosen share a register in the target; naming of n, row, chosen |

## fn_2_6F104
dead ends:
- EnableSlot and EnableObj: same score.
next: j counter order in r9, and the idx copy (mr r28).

## fn_2_6E1D0
dead ends:
- Declaration orders: no gain.
- s32 n, chosen and pick: no gain.
- No chosen local: 98.1.
- Compare order: no gain.
next: find the source shape that makes row and chosen share a register. The target coalesces them.

## Open questions
- kind == 5 (bss+0x441C) is enum-shaped, but no enum is proven. fn_80062890's 0/1 argument is bool-shaped, not proven.
- unkC6 and unkCF are s8 sentinels (-1). No named constant yet.
- rep0B08TransitionSlot is the same function as fn_2_72054 in text_71EC4. It is kept as a static helper here, in another unit.
- rep0B08NearestSlotZeroPoint may be fn_2_689CC inlined.
- fn_2_4A1E8 takes two floats (rep_08E8.c). This file corrects its local extern, because include/menus/rep_08E8.h cannot be included here: its `fn_2_46C88(void *self)` conflicts with this file's `fn_2_46C88(s32, s32)`. The one-argument declaration remains in include/menus/rep_0DE0.h and as local externs in rep_0F60.c and rep_1028.c.
