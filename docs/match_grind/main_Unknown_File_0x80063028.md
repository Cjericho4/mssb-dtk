# main/Unknown/File_0x80063028  (.text 96.46%, 0/2 functions matched)
| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_80063028 | exhausted | 96.51 | shared Euler block: Z-block load order and FPR numbering (target loads [1][1], [0][0], [1][2] first; c in f8) |
| fn_800633AC | exhausted | 96.42 | same shared Euler block as fn_80063028 |

## fn_80063028
worked:
- Euler block as one `static inline eulerToMatrix(Mtx m, Vec* euler, Mtx out)` shared with fn_800633AC, with angle, s and c declared in that order (this fixes the f30/f31 numbering)
- X block stores in natural order (`m[0][0] = 1.0f` before `m[0][1] = 0.0f`)
- Z block saves the old m[1][1] products first (`f32 m11s = m[1][1] * s; f32 m11c = m[1][1] * c;`). This is the faithful form and must stay.
dead ends:
- dropping the angle temporary: 89
- permuting the declaration order of angle, s and c: no change
- block-scoped angle/s/c in each axis block, f64 angle, no (f32) casts on sin/cos: no gain
- other faithful Z-block temps (single m11 temp, temps for m00/m11/m01/m02, m11 used in one line only): 96.44 or lower. m[0][1] line first with an m01 temp: 95.60. Operands reversed (s * m): 96.36.
- Z block without the saved m[1][1] products: 97.37 (reads the updated m[1][1], so it is not the game code; reverted)
- chained `= 0.0f` in the X block: 97.18
- match_sweep with --with fn_800633AC: 20 declaration variants, none better
next: the Z block's load order and FPR numbering. Target loads [1][1], [0][0], [1][2] first, with c in f8.

## fn_800633AC
worked:
- same shared eulerToMatrix inline and faithful Z-block form as fn_80063028
dead ends:
- same as fn_80063028 (the Euler block is shared)
next: same as fn_80063028.

## Open questions
- BoneXform and the BONE_* flag names are placeholders inferred from the asm. They may match a Ghidra or Rio structure for animation nodes.
