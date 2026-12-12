# main/Unknown/File_0x8000a0ac  (.text 99.19%, 4/5 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_8000A3EC | pending | 98.16 | inner colour loop addressing (cc, dd, tmp); lerp operand order and PSMTX temp order |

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

## Open questions
- File_0x8000ba3c.c keeps its own older declarations of fn_8000A3EC and fn_8000AF1C (void*, u8*, UIAnimRecord*). The differing declarations are tolerated there, and that file was not touched.
- The output record layouts are raw u8* offsets. Callers in updateMenuOrBackgroundUI and updateHUDRelatedUI share them.
- The bitfield views use placeholder names (bitN, lo, hi). There is no evidence yet for the flag meanings.
- fn_8000B9C8 (gap function placed by default) relocates a UILayout (File_0x8000ba3c.h) and is called only from spani_default.c (fn_80035750, diskReadRelated). It shares nothing with the interpolation functions here; the UILayout handlers in File_0x8000ba3c.c, which starts right after it, are a closer fit.
- The word at UILayout+0xC is relocated only when unk6 is 0. UILayout has no field there yet; it is addressed by raw offset.
- File_0x80035838.h declares `void fn_8000B9C8(void *arg0)`; the definition takes `UILayout *`.
