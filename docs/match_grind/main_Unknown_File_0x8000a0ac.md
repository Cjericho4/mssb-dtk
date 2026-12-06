# main/Unknown/File_0x8000a0ac  [S1]

Status: in progress (second pass [O2] 2026-12-03: unit 87.17 -> 98.80; not flipped)

Baseline 4.23% (rep_c20), fn_8000A0AC/A3EC/AF1C unowned (0%), interpolatePointsBezier_Vec2s 52.69%.
After [S1]: .text 87.17%, .sdata2 100%, extab 96.9%. All 4 functions drafted; none at 100%.

| function | status | pct (size ours/target) |
|---|---|---|
| fn_8000A0AC | pending | 99.37 -> 99.62 (316/316) |
| interpolatePointsBezier_Vec2s | matched | 52.69 -> 100 (516/516) |
| fn_8000A3EC | pending | 88.31 -> 98.16 (2864/2864) |
| fn_8000AF1C | pending | 91.08 -> 99.16 (2732/2732) |

## Findings
- fn_8000A0AC(out, t, a, b): cubic Bezier between two keyframe records; control points are a[0x14,0x16], a+0x34 [2,3], b+0x34 [0,1], b[0x14,0x16] as s16.
  Both arms of the `a[4]==2` test compile identically, so the source arms were kept identical.
- fn_8000A3EC / fn_8000AF1C: lerp two UI keyframe records (c,d) at t into an output record + transform matrix
  (translate*scale*rotZYX in A3EC; scale/translate/Y-or-Z-rot or quaternion slerp via fn_8000E764 sin/cos in AF1C).
  Output record layouts are raw offsets (u8*), shared with updateMenuOrBackgroundUI/updateHUDRelatedUI callers.
- A3EC quirk kept: the first colour-field test compares u16@c+0x1C with u8@d+0x28 (target does this).
- Prototypes: A3EC and AF1C declared in the header with the argument roles from the asm
  (AF1C: dest Mtx, out buf, c, d, block table, ctx f32*, t). File_0x8000ba3c.c still has its own older declarations
  (void*, u8*, UIAnimRecord*): differing declarations are tolerated in that file (not touched).

## Hypothesis log
[S1] A3EC/AF1C drafted from asm, sizes exactly match (2864 / 2732). Remaining diffs not examined: register allocation / lerp temp order.
  next: check lerp operand order (fmadds f31*a vs b*t), the PSMTX temp matrix order on the stack, and the unrolled 4-row colour loop.
[S1] fn_8000A0AC: p1/p2 pointers land in r10/r11 instead of r9/r10; next: sequencing of the a[4]==2 branches.
[S1] interpolatePointsBezier_Vec2s (pre-existing draft, not touched): target converts each coordinate sequentially (lha;xoris;stw;lfd;fsubs;stfs)
  with `cmplwi r8` (mode unsigned) and 4 stw saves (no stmw); ours hoists the lha loads. next: mode as u32? helper inline?

## [O2] session (2026-12-03): unit 87.17 -> 98.80
- interpolatePointsBezier_Vec2s -> 100: point parameters not `const` (const let MWCC hoist all eight lha loads before
  the conversions; see docs/matching_notes.md const-aliasing) and `mode` u32 (cmplwi). Header prototype updated.
  Readability: TRUE/FALSE already used; mode 0/1/2 has no enum.
- Flag bytes are bitfields: the target tests c[8] bit 4 / bit 2 and c[1] bit 3 / bit 1 with extrwi(.) and compares the
  low nibble of c[0] unsigned (clrlwi; cmplwi) -> local UIFlagByte / UINibbleByte views (UI_FLAGS / UI_NIBBLES).
- fn_8000A3EC 88.31 -> 98.16:
  - the 0x30/0x34/0x36 fields are `out = (c != d) ? lerp : (f32)c;` (the target converts the copied value through
    float at the join);
  - UI_BLEND_U8 is `inv * a + t * b`; matrices declared trans, scale, rot (target stack rot 0xc / scale 0x3c / trans 0x6c);
  - colour stride hoisted into a local, `(bit2 | bit2) << 2` (extrwi, or, slwi);
  - `cc = c + 0x2C; dd = d + 0x2C;` at the end of both arms (target duplicates the addi pair);
  - tx/ty tests as `(a ^ b) != 0` (target xor.);
  - rotation loop: the target only reads rotation entries 2..0 (`i = 3; while (i-- != 0)`, pointer starts at +6 and
    is decremented before the first read), sets `changed |= !!angle` before `if (angle)`, and has no default in the
    axis switch (concat always follows). The S1 draft also read entry 3 and folded it into the return flag, which the
    game does not do;
  - inner colour loop counter `int k` (s32/long gave different strength reduction) -> 98.16.
  remaining: inner colour loop addressing (target `addi r5, cc, 0x1c` per row and lbzx/stbx with k for cc, dd and
  tmp; ours strength-reduces tmp to a pointer and adds 0x1c to k). Tried (cc + 0x1C)[k], cc[k + 0x1C], row pointers
  pc/pd (worse), u32 union for tmp, s16/s8/u32 k, separate cp/dp pointers for this loop (97.95), perm sweep on
  cc,dd,changed,out,stride (no gain).
- fn_8000AF1C 91.08 -> 99.16:
  - `out` taken as a `u8 *` parameter instead of a local cast (fixed r27..r31 order: out, c, d, block, ctx);
  - same ternary forms for 0x30/0x34/0x36/0x20/0x24 (the u32 colours go through __cvt_fp2unsigned at the join);
  - the plain-colour else is one chained store `out[0x20] = out[0x24] = out[0x28] = out[0x2C] = c[8]` (size now exact);
  - `m1[0][0] = ...; m1[0][3] = m1[0][0] * -tx;` (no sx/sy temps), `if (angle)` and `return !!angle` (fcmpu operand
    order), `/ 1024.0f` (MWCC turns it into a multiply with the target's operand order);
  - float locals ordered inv, angle, tx, ty (perm sweep);
  - `f32 sc[4]`: the target frame has quat 0xc, sin/cos buffer 0x1c, rot 0x2c, m1 0x5c, m3 0x8c, i.e. a 0x10 slot
    for the sin/cos buffer (fn_8000E764 only writes two floats; an unused pad local is dropped by MWCC).
  remaining: m1[0][0] store is scheduled after the -tx product in ours; the s16 pair loop's pointer register order
  (target out-ptr r7, cc r5, dd r6); rowC register in the block-colour loop. Tried -tx * m1[0][0] (worse), int i
  (same), indexed c + 0x18 + i * 4 (worse), sweep rules (decl swap only).
- fn_8000A0AC 99.37 -> 99.62 with perm (pts, p2, p1); remaining p1/p2/&pts[1] r9/r10/r11 rotation. Tried arm order
  swaps (99.43), pts + n arguments (same), four separate InterpPoint locals (97.2, 4 bytes short).
- readability: interpolatePointsBezier_Vec2s done (above). The bitfield views use placeholder names (bitN, lo/hi);
  no evidence for the flag meanings yet.
