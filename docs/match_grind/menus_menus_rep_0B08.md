# menus/menus/rep_0B08  (.text 100.00%, 132/132 functions matched)
Status: complete

## Open questions
- kind == 5 (bss+0x441C) is enum-shaped, but no enum is proven. fn_80062890's 0/1 argument is bool-shaped, not proven.
- unkC6 and unkCF are s8 sentinels (-1). No named constant yet.
- rep0B08TransitionSlot is the same function as fn_2_72054 in text_71EC4. It is kept as a static helper here, in another unit.
- rep0B08NearestSlotZeroPoint may be fn_2_689CC inlined.
- fn_2_4A1E8 takes two floats (rep_08E8.c). This file corrects its local extern, because include/menus/rep_08E8.h cannot be included here: its `fn_2_46C88(void *self)` conflicts with this file's `fn_2_46C88(s32, s32)`. The one-argument declaration remains in include/menus/rep_0DE0.h and as local externs in rep_0F60.c and rep_1028.c.
