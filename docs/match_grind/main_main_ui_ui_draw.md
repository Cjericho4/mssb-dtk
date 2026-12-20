# main/main/ui/ui_draw  (.text 97.01%, 8/15 functions matched)
readability pass pending: handleUIAction, fn_8000E030, fn_8000E764, fn_8000E7BC, AddVec2iToQuad

| function | status | pct | what is left (one line) |
|---|---|---|---|
| updateMenuOrBackgroundUI | pending | 93.32 | registers in the inlined modulateColors loop and the part loop |
| updateHUDRelatedUI | pending | 95.43 | registers in the inlined modulateColors loop |
| fn_8000CC4C | pending | 96.92 | register numbering of the case 2 and case 3 temporaries |
| triggerDefaultHUDAction | pending | 93.75 | target spills `mtx` to the stack; ours keeps it in r14 |
| fn_8000D8A4 | pending | 98.03 | saved registers one lower than the target's; segment count loaded through r0 and copied |
| fn_8000DC9C | pending | 99.63 | loop counter and angle registers (k r20, angle r21, second k r19 in the target) |
| fn_8000E2D4 | pending | 98.51 | registers |

The three element updaters share one skeleton (key search, then parts from last to second) and the `modulateColors` inline. A change to that inline moves all three, so measure all three.

modulateColors worked: each channel read, tinted and multiplied in turn (r, tintR, r * tintR, then g ...), with the colour operand first in the multiply: +0.31, +0.28, +0.52. Dead ends: the old order (all colour channels, all tints, all products) with any order of the tint and product statements, or one declaration line, gives the same code; a channel loop over `[4][4]` arrays: 81 to 86. The target sets up the eight stack pointers in r, g, b, a, tint order (ours now interleaves them) and keeps the 255 magic number in r0.

## updateMenuOrBackgroundUI
dead ends:
- The m loop as `loadUIRecord(...)` calls: 88.79 (updateHUDRelatedUI 90.55); `sel[m]` read into a local first: 91.41.
next: the modulate loop's pointer setup order (target r, g, b, a, then tints) and the part-loop registers; permuter not run on it (large).

## updateHUDRelatedUI
dead ends:
- modulateColors with the tint read before the colour channels (the "mB" order): helps triggerDefaultHUDAction and updateMenuOrBackgroundUI, lowers this function because the stack arrays move. The colour channels come first in the target's stack layout, so the current order stays.
- Permuter, 15 minutes at -j 4 from 3530 (best 3290): only a dead pointer to `block`.
next: register order in the modulate loop.

## fn_8000CC4C
dead ends:
- Permuter, about 15 minutes: the best (650 to 485) needed a dead `int` local. The readable part of it (`n = end - word` ahead of the compare) is applied.
- Byte offset shared in a local across the two span-copy branches: 94.47.
- nlopez99/mssb-decomp's body (srcEnd and end computed at the top, the record step written out): 95.92.
worked:
- The data parameter used directly as `src` (no `const u8* src = data;` copy), with `(const u8*)` casts at the pointer sums: the parameters now sit in r27-r31 as in the target (96.33 to 96.92).
- Permuter, 8 minutes after the parameter change (485 to 350): only dead copies of `word` or `size` tests.
next: register numbering of the case 2 and case 3 locals; needs a fresh reader.

## triggerDefaultHUDAction
dead ends:
- Declaration order: moves nothing above 91.41.
- Permuter, 10 minutes: only a dead `HUDSprite*` local.
- First-part setup orders (`idx = remaining = count`, `next` from the records, `idx` first): within 0.05 either way.
worked:
- `colorTable = layout->colorTable` read after the key pointer is set, just before `*arg6 = 0` (permuter): 91.93 to 93.70.
- `remaining = idx = part->count` (permuter): 93.75.
- Permuter, 21 minutes after the colorTable move (best 2960): only dead copies (`flags = arg4` passed in place of arg4 scores 94.08, `UIColor* = block.colors`), which all add one more live value; not applied.
next: the target spills the `mtx` parameter to 0x8(r1) and keeps `layout` in r14, because its modulate loop uses r15-r19 where ours uses r12. Find the temporary that the target keeps live longer in the inline.

## fn_8000D8A4
dead ends:
- Fill loop counters as `s16`, `u16`, `u8`, `s32`, `u32` or `int` with a flat body: `s16` stays a compare loop, the wider ones unroll x2 (with pointers or indices, `while`, `SetVertexPos`).
- `#pragma opt_unroll_loops off`, `opt_unroll_count`, even `optimization_level 3` (probes only): the flat body still unrolls x2.
- Inner `for (kk < 2)` loop over the vertex pair with an if/else: outer loop right, inner keeps its branches (89.33).
- Closing-copy as a 3-step `c` loop: 94.63.
- `segments = cond ? a : b`, `segments = arc; if (segments == 0)`: lower; `step` computed first: 92.58.
- colorA/colorB declaration order swapped: -0.06 here (helps fn_8000DC9C).
worked:
- Arrays as `f32 [257][3]` and the fill loop's xyz copy as an inner `for (c = 0; c < 3; c++)` loop: the inner loop keeps the outer one from unrolling, and gives the target's ctr loop and x,x,y,y,z,z order (93.01 to 97.93).
- Permuter, 10 minutes (525 to 490): declaration-order ties and dead locals only. `step`/`columns` or `segments` declared elsewhere: no change.
next: the segment count goes through r0 and an `mr`; the target loads `discArcSegments` straight into its own saved register (ours shares r28 with the first k-loop walker over `v`).

## fn_8000DC9C
worked:
- Same fill loop as fn_8000D8A4 (93.38 to 98.84); colorB declared before colorA (98.97).
- The flag test at the top reads the bit into `segments` first (from the permuter): 99.52. A separate `BOOL arc` local scores 98.97, and using it for all three tests 96.83. The same change does nothing in fn_8000D8A4.
- `angle` declared after `pt` (permuter): 99.63; the same in fn_8000D8A4 gives 98.03.
dead ends:
- Same segment-count and closing-copy forms as fn_8000D8A4: lower.
- Permuter, 23 minutes in all: the best left is the closing copy ordered A0, A1, B0, B1, A2, B2 (99.67, not applied: reads as a typo).
next: the first and second `k` loops get different registers in the target; try a second counter variable for the ring loop.

## fn_8000E2D4
worked:
- Ported from nlopez99/mssb-decomp (src/static/static_8000BA3C.c): `Vec center, pt` with a `MultVecRound` inline (the old w0/w1 are the never-set `z` of each Vec), the loop indexing `verts[i]` and `colors[i]` from the top down (80.61 to 87.50).
- `MultVecRound(&center)` before pt is set (87.58).
- Parameters typed `Mtx mtx, UIDrawBlock* block` in place of `void*` and a cast local: the matrix rows load in the target's order (98.30). The same retyping in fn_8000D8A4 and fn_8000DC9C changes nothing there.
- With the typed parameters, pt set before `MultVecRound(&center)` again (nlopez's order): 98.51; step before colors[1] 93.30.
dead ends:
- (old draft, before the port) zero-fill as count-up `for` or do/while: only the count-down `for` with a walking pointer is exact.
- MultVecRound writing `dst->x = (s32)(...)` directly, or each result stored before the next is computed: 57.01. Separate declarations or the src fields read into locals first: no change.
- Caller orders: angle first or last, pt.y before pt.x: no change; center.y before center.x 85.81; step before colors[1] 86.20.
- Permuter, 19 minutes in all: found the pt order above, then nothing below it.
- Reading the flag into n, i or step, or `flag && arc == 0`: same code.
next: angle and loop counter registers swapped (target i r23, angle r25); needs a fresh reader.

## Open questions
- `fn_8000E2D4` reads `center.z` and `pt.z` before any write. The source keeps them unset, as the original game does.
- `.sdata2` pool order depends on function order and first use; compare again after the function bodies settle.
