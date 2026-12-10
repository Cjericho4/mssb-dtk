# menus/menus/text_8782C  (.text 95.79%, 6/17 functions matched)
readability pass pending: fn_2_8782C, fn_2_89F70, fn_2_8ABFC, fn_2_8AC84, fn_2_8ACB0, fn_2_8ACDC

| function | status | pct | what is left |
|---|---|---|---|
| fn_2_87998 | pending | 93.84 | fh + i add order |
| fn_2_87FB0 | pending | 96.66 | fh + i add order |
| fn_2_88250 | pending | 96.12 | fh + i add order (target firstHandle + slot) |
| fn_2_883C8 | pending | 99.25 | fh + i add order |
| fn_2_887F8 | pending | 94.25 | fh + i add order |
| fn_2_88D90 | pending | 92.28 | one 3*i induction variable with offsets |
| fn_2_89038 | pending | 94.04 | 3*i + j offsets |
| fn_2_895F8 | pending | 94.78 | schedule of `li r3, 0` and `lis menuCursors` |
| fn_2_8975C | pending | 99.81 | fh + i add order |
| fn_2_8A008 | pending | 92.57 | j-loop and sel registers; 3*i + C |
| fn_2_8A824 | pending | 97.17 | fh + i add order |

## fn_2_87998
worked:
- digit split: `rem = value - d0 * 100; d1 = rem / 10; d2 = rem - d1 * 10` (s32 and u8 arrays)
next: no untried lead logged; the fh + i add order is the residual (see Open questions).

## fn_2_87FB0
worked:
- `rec(slot + 0x42)->flags &= ~2` (the draft had ~3; a real bug)
- `sceneRecord(node, idx)` and `isEqual` helpers (shared step-callback shape)
next: no untried lead logged; the fh + i add order is the residual.

## fn_2_88250
worked:
- `sceneRecord(node, idx)` and `isEqual` helpers (shared step-callback shape)
next: the residual is the add order (target `firstHandle + slot`, ours `slot + firstHandle`).

## fn_2_883C8
next: only the fh + i add order (see Open questions).

## fn_2_887F8
worked:
- digit split as in fn_2_87998
- wait pass checks the partner record for the selected slot too (two ifs, not else-if)
next: the fh + i add order is the residual.

## fn_2_88D90
worked:
- `sceneRecord` and `isEqual` helpers, and `done == TRUE`
next: the target keeps one 3*i induction variable with offsets; ours keeps three (0xE, 0xF, 0x10). The forms already tried are listed in Open questions.

## fn_2_89038
worked:
- partner-icon block moved inside the "can play" test
- digits: `(s8)digits[0]` in d1, unsigned digits in d2
- "can play" test as `(s8)b1606 == 0 || ((s8)b1606 != 0 && b441B != 0)` (double extsb)
next: 3*i + j offsets (see Open questions).

## fn_2_895F8
worked:
- both loads unconditional: `sel = cursor; alt = bss; if (useLocal) sel = alt;`
- `ret = N; break;` in each case, `ret = 0` after the if (one exit)
dead ends:
- s32 types, declaration swaps, `!= FALSE`, empty-then if: no gain
next: the target schedules `li r3, 0` between the loads and the beq, and emits `lis menuCursors` first. No attempt logged.

## fn_2_8975C
worked:
- no cached `lbl` pointer; the target re-materialises the global's address
- reset test as `isEqual(maybeCheckAndResetGrapicsElement(...) != 0, TRUE)`
- `n` left uninitialised: the switch on lbl[5] covers 0..3 only, as in the original
next: the fh + i add order is the residual.

## fn_2_8A008
worked:
- flags cleared with ~2 (UI_FLAG_VISIBLE), not ~3 (bug fix, shared with fn_2_8A824)
- original quirks reproduced: memset of an unused u8[3]; `sel` uninitialised when CHAR_ID is not in lbl_2_data_2F964; table[0x441D] written back to itself
next: j-loop and sel registers.

## fn_2_8A824
worked:
- flags cleared with ~2 (bug fix, shared with fn_2_8A008)
- case 0x4D inlines fn_2_88250
next: the add operand order is the residual (see Open questions).

## Open questions
- fh + i add order: the target emits `add rD, fh, i`, ours `add rD, i, fh`. Residual in fn_2_88250, fn_2_883C8, fn_2_8975C, fn_2_8A824. Tried with no gain: REC_OBJ macro vs inline, `idx + fh`, (s32) and (u16) casts on fh, `(&arr[fh])[idx]` (-30 points), REC_AT(slot, off) macro (-20 points).
- 3*i + C: the target keeps one 3*i induction variable with offsets; ours keeps one per constant (fn_2_8A008, fn_2_88D90, fn_2_87998, fn_2_89038). Tried without a match: `i*3`, `C + 3*i`, `(3*i+j)+C`, `j+(3*i+C)` (fn_2_89038 +0.36 only), literal left-assoc, `0xE + 3*i` and `+0+1+2` forms (no change).
- Shared step-callback helpers: `idx` as int, u32 or s16, pointer arithmetic, a handle-arg helper, and a (slot, off) helper gave no gain or lower scores (fn_2_88250, fn_2_87FB0, fn_2_88D90).
- No struct yet for lbl_2_bss_33FBCC, menuCursors or lbl_80354768. The 100% functions still use raw offsets, so their readability pass is pending.
