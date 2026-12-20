# main/main/ui/ui_draw  (.text 94.35%, 8/15 functions matched)
readability pass pending: handleUIAction, fn_8000E030, fn_8000E764, fn_8000E7BC, AddVec2iToQuad

| function | status | pct | what is left (one line) |
|---|---|---|---|
| updateMenuOrBackgroundUI | pending | 93.32 | registers in the inlined modulateColors loop and the part loop |
| updateHUDRelatedUI | pending | 95.43 | registers in the inlined modulateColors loop |
| fn_8000CC4C | pending | 96.33 | register numbering only |
| triggerDefaultHUDAction | pending | 91.93 | target spills `mtx` to the stack; ours keeps it in r14 |
| fn_8000D8A4 | pending | 97.93 | saved-register numbering; segment count loaded through r0 and copied |
| fn_8000DC9C | pending | 98.97 | same as fn_8000D8A4 |
| fn_8000E2D4 | pending | 80.61 | float register order (w1 against px/py) and placement of hoisted addresses |

The three element updaters share one skeleton (key search, then parts from last to second) and the `modulateColors` inline. A change to that inline moves all three, so measure all three.

modulateColors worked: each channel read, tinted and multiplied in turn (r, tintR, r * tintR, then g ...), with the colour operand first in the multiply: +0.31, +0.28, +0.52. Dead ends: the old order (all colour channels, all tints, all products) with any order of the tint and product statements, or one declaration line, gives the same code; a channel loop over `[4][4]` arrays: 81 to 86. The target sets up the eight stack pointers in r, g, b, a, tint order (ours now interleaves them) and keeps the 255 magic number in r0.

## updateMenuOrBackgroundUI
next: the diff is in the inlined `modulateColors` loop (stores and `mullw` order) and the part-loop registers. Try the permuter.

## updateHUDRelatedUI
dead ends:
- modulateColors with the tint read before the colour channels (the "mB" order): helps triggerDefaultHUDAction and updateMenuOrBackgroundUI, lowers this function because the stack arrays move. The colour channels come first in the target's stack layout, so the current order stays.
- Permuter, 15 minutes at -j 4 from 3530 (best 3290): only a dead pointer to `block`.
next: register order in the modulate loop.

## fn_8000CC4C
dead ends:
- Permuter, about 15 minutes: the best (650 to 485) needed a dead `int` local. The readable part of it (`n = end - word` ahead of the compare) is applied.
- Byte offset shared in a local across the two span-copy branches: 94.47.
next: register numbering of part/size/src in the record loop.

## triggerDefaultHUDAction
dead ends:
- Declaration order: moves nothing above 91.41.
- Permuter, 10 minutes: only a dead `HUDSprite*` local.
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
next: the segment count goes through r0 and an `mr`; the target loads `discArcSegments` straight into the saved register. Then the permuter for register numbering.

## fn_8000DC9C
worked:
- Same fill loop as fn_8000D8A4 (93.38 to 98.84); colorB declared before colorA (98.97).
dead ends:
- Same segment-count and closing-copy forms as fn_8000D8A4: lower.
next: same as fn_8000D8A4.

## fn_8000E2D4
dead ends:
- Zero-fill as count-up `for` (unrolled x16), `do/while (--i)`, `do/while (++i < 257)`: the count-down `for` with a walking pointer is the only exact loop.
- `pts[1]` stores and `colors[1]` in other orders: only the current one (x stored first, then colors[1] and step, then y and z) reaches 80.
- `angle = 0` at the top, or in its declaration: lower.
- `s16 step`, `u16 step`: lower.
- Declaration order: px/py declared before w0/w1 is kept (+0.22); no other order helps.
- Permuter, 17 minutes from 7445 (best 3975): only `m[1]`/`m[4]` loads hoisted into extra locals.
next: the target holds w0/w1 in f26/f27 and px/py in f29/f28; ours gives w1 f29. It also hoists `0x10000`, `&colors[1]`, `&pts[1]` and `angle = 0` to just after the zero-fill.

## Open questions
- `fn_8000E2D4` reads two float locals (w0/w1) before any write. The draft keeps them uninitialised, as the original game does.
- `.sdata2` pool order depends on function order and first use; compare again after the function bodies settle.
