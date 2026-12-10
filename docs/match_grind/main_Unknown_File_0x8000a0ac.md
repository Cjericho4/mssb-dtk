# main/Unknown/File_0x8000a0ac  (.text 98.82%, 2/5 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_8000A0AC | pending | 99.62 | p1, p2 and &pts[1] register rotation (r9, r10, r11) |
| fn_8000A3EC | pending | 98.16 | inner colour loop addressing (cc, dd, tmp); lerp operand order and PSMTX temp order |
| fn_8000AF1C | pending | 99.16 | m1[0][0] store scheduled after the -tx product; s16 pair loop pointer order; rowC register |

## fn_8000A0AC
dead ends:
- Arm order swaps: 99.43, lower than the current 99.62.
- `pts` plus n as arguments: same score.
- Four separate InterpPoint locals: 97.2, and 4 bytes short.
worked:
- Declaration permutation (pts, p2, p1): from 99.37 to 99.62.

## fn_8000A3EC
dead ends:
- Inner colour loop as `(cc + 0x1C)[k]` or `cc[k + 0x1C]`: no gain. Row pointers pc and pd: worse. A u32 union for tmp: no gain. s16, s8 or u32 for k: no gain. Separate cp and dp pointers for this loop: 97.95.
- Declaration permutation sweep over cc, dd, changed, out and stride: no gain.
- Reading rotation entry 3 and folding it into the return flag (first draft): the game does not do this. Removed.
- Angle loop as `for (k = 2; k >= 0; k--)`: 94.90%. The kept form is `for (k = 3; k-- != 0;)` at 95.37%.
- Colour as union{u32, u8[4]}: no change.
worked:
- `out = (c != d) ? lerp : (f32)c` for the 0x30, 0x34 and 0x36 fields.
- UI_BLEND_U8 as `inv * a + t * b`. Matrices declared as trans, scale, rot.
- Colour stride hoisted into a local, built as `(bit2 | bit2) << 2`.
- `cc = c + 0x2C; dd = d + 0x2C;` at the end of both arms.
- tx and ty tests as `(a ^ b) != 0`.
- Rotation loop reads entries 2..0 only, as `i = 3; while (i-- != 0)`. The pointer starts at +6 and is decremented before the first read. `changed |= !!angle` comes before `if (angle)`. The axis switch has no default.
- Inner colour loop counter as `int k`. s32 or long gave different strength reduction.
next: the target uses `addi r5, cc, 0x1c` per row and lbzx/stbx with k for cc, dd and tmp. Ours strength-reduces tmp into a pointer and adds 0x1c to k.

## fn_8000AF1C
dead ends:
- `-tx * m1[0][0]`: worse.
- Indexed `c + 0x18 + i * 4`: worse.
- `int i`: same score.
worked:
- `out` taken as a `u8 *` parameter, not a local cast. This fixes the r27 to r31 order: out, c, d, block, ctx.
- Ternary forms for 0x30, 0x34, 0x36, 0x20 and 0x24.
- Plain-colour else as one chained store: `out[0x20] = out[0x24] = out[0x28] = out[0x2C] = c[8]`. The size is now exact.
- `m1[0][0] = ...; m1[0][3] = m1[0][0] * -tx;`, with no sx or sy temps.
- `if (angle)` and `return !!angle`. `/ 1024.0f`. Float locals ordered inv, angle, tx, ty.
- `f32 sc[4]` for the sin/cos buffer. The target frame has a 0x10 slot there, and an unused pad local is dropped by MWCC.
next: in ours, the m1[0][0] store is scheduled after the -tx product. Match the target's store order. The s16 pair loop pointer order (out-ptr r7, cc r5, dd r6) and the rowC register in the block-colour loop remain.

## Open questions
- File_0x8000ba3c.c keeps its own older declarations of fn_8000A3EC and fn_8000AF1C (void*, u8*, UIAnimRecord*). The differing declarations are tolerated there, and that file was not touched.
- The output record layouts are raw u8* offsets. Callers in updateMenuOrBackgroundUI and updateHUDRelatedUI share them.
- The bitfield views use placeholder names (bitN, lo, hi). There is no evidence yet for the flag meanings.
- fn_8000B9C8 (gap function placed by default) relocates a UILayout (File_0x8000ba3c.h) and is called only from spani_default.c (fn_80035750, diskReadRelated). It shares nothing with the interpolation functions here; the UILayout handlers in File_0x8000ba3c.c, which starts right after it, are a closer fit.
- The word at UILayout+0xC is relocated only when unk6 is 0. UILayout has no field there yet; it is addressed by raw offset.
- File_0x80035838.h declares `void fn_8000B9C8(void *arg0)`; the definition takes `UILayout *`.
