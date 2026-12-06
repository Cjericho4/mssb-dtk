# menus/menus/text_01254  (.text 98.51%, 9/11 functions matched)
| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_2_1258 | exhausted | 99.44 | one instruction: target `lbzx r0,r4,r3`, ours `lbzx r0,r3,r4`. MWCC canonicalises the operand order. |
| stadiumRandomizer | exhausted | 87.39 | register allocation: target computes hi - lo after the seed load and keeps lo in r8 |

## fn_2_1258
dead ends:
- three spellings (`*(off + p)`, `*(u8 *)(p + off)`, `u32 off`) gave byte-identical output

## stadiumRandomizer
worked:
- `a < b` changed to `a <= b`. This was the only spelling that gained anything.
dead ends:
- inline helper, explicit range local, single-expression fold: no gain
next: compute hi - lo after the seed load, so lo stays in r8.

## Open questions
- stadiumRandomizer is a misnomer. Its body is a generic randRange(lo, hi). Its only call site is captain_select.c:755, `stadiumRandomizer(0, 0x13)`. The name is imprecise rather than wrong, so it was left alone.
- No function in this unit is named. The unit groups generic helpers (saturating adds, a wide-string compare, an insertion sort, an LCG). None of them is called from outside the unit.
