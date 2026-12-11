# main/Unknown/File_0x80063028  (.text 99.32%, 0/2 functions matched)
| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_80063028 | exhausted | 99.33 | Z-block FPR coloring only (instruction order identical): target m[1][1]*s in f1, ours f7 |
| fn_800633AC | exhausted | 99.32 | same shared Euler block as fn_80063028 |

## fn_80063028
worked:
- Euler block as one `static inline eulerToMatrix(Mtx m, Vec* euler, Mtx out)` shared with fn_800633AC, with angle, s and c declared in that order (this fixes the f30/f31 numbering)
- X block stores in natural order (`m[0][0] = 1.0f` before `m[0][1] = 0.0f`)
- Z block saves the old m[1][1] products first (`f32 m11s = m[1][1] * s; f32 m11c = m[1][1] * c;`). This is the faithful form and must stay.
- Z block row 2 saved through the same two temps (`m11s = out[1][2] * s; m11c = m[1][2] * c;`) between the m[0][1] and m[1][2] statements: puts the `out` load between the 0x12c and 0x140 stores as in the target, 96.51 -> 99.33. Four distinct temps, either order of the pair, or only the out product as a temp all give the same 99.33; only the m[1][2]*c product as a temp stays 96.51.
dead ends:
- dropping the angle temporary: 89
- permuting the declaration order of angle, s and c: no change
- block-scoped angle/s/c in each axis block, f64 angle, no (f32) casts on sin/cos: no gain
- other faithful Z-block temps (single m11 temp, temps for m00/m11/m01/m02, m11 used in one line only): 96.44 or lower. m[0][1] line first with an m01 temp: 95.60. Operands reversed (s * m): 96.36.
- Z block without the saved m[1][1] products: 97.37 (reads the updated m[1][1], so it is not the game code; reverted)
- chained `= 0.0f` in the X block: 97.18
- match_sweep with --with fn_800633AC: 20 declaration variants, none better (sweep only sees the outer function's Mtx decls, not the inline)
- with the row-2 temps: pair-order swaps in every row (32 combos x 2 decl orders): 99.33 max
- all 240 dependency-legal statement orders of the Z block with four temps: best 99.48 (m[0][0] store moved after row 1), but the store order then differs from the target; not kept
- which variable holds each product (angle, t0, t1 reuse, 36 combos), m11s/m11c declared at inline top in all 120 orders with angle/s/c, `register`, two nested blocks per row: all 99.33
- value temps for m00/m01/m02/m12 (80 placements): 99.40 max (m02 value temp only, store/load colors still off); m11 value temp 99.31; row-0 product temps 99.28; result temps 98.40-99.42 (unfaithful); f64 temps 93-95; `- ` as `+ -`: 95.18; m11*-s: 96.84
next: needs a new idea on MWCC FPR coloring order: target colors m[1][1]*s right after the m[1][2] load (f1), ours colors it last (f7). Instruction order already matches.

## fn_800633AC
worked:
- same shared eulerToMatrix inline and Z-block form as fn_80063028
dead ends:
- same as fn_80063028 (the Euler block is shared)
next: same as fn_80063028.

## Open questions
- .sdata2 90.91: values and order match (1.0, -1.0, PI, 0.0, DEG_TO_RAD); the target's last object lbl_803CC8E8 is sized 0x8 in symbols.txt, a 4-byte zero trailing pad before the next unit's 8-aligned .sdata2 at 0x803CC8F0. Fix is in symbols.txt (size:0x8 -> size:0x4 on lbl_803CC8E8), not in source.
- BoneXform and the BONE_* flag names are placeholders inferred from the asm. They may match a Ghidra or Rio structure for animation nodes.
