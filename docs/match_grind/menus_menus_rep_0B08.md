# menus/menus/rep_0B08  (.text 99.88%, 127/132 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_2_68E68 | exhausted | 96.95 | exhausted per log; see dead ends |
| fn_2_6F104 | pending | 98.45 | j counter order in r9; idx copy (mr r28) |
| fn_2_6A708 | exhausted | 98.67 | f2/f8 vs f1/f7 register naming |
| fn_2_6A87C | exhausted | 99.13 | inherits the fn_2_6A708 inline |
| fn_2_6E1D0 | pending | 99.50 | row and chosen share a register in the target; naming of n, row, chosen |

## fn_2_68E68
dead ends:
- Declaration order of slot and dst (3 permutations): worse.
- Typed actor struct cast: 79.6.

## fn_2_6F104
dead ends:
- EnableSlot and EnableObj: same score.
next: j counter order in r9, and the idx copy (mr r28).

## fn_2_6A708
dead ends:
- f1/f2 swap of the -1.0 constant vs v.x: `*=`, `-1*v` and comma forms tried, no change.
- `/ -1.0f`: 82.
- Vec types: same score.
worked:
- Input read as `(s8)AtBat_ButtonInput1[(s8)ANIM->unk197863 * 0x20 + 0x10]` with a cached slot pointer.

## fn_2_6A87C
worked:
- Body written as `unkBB = 0; fn_2_6A708(); fn_2_6A628();`, which matches the inlined fn_2_6A708.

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
