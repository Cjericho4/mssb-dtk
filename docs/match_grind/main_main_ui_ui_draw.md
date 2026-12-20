# main/main/ui/ui_draw  (.text 94.35%, 8/15 functions matched)
readability pass pending: handleUIAction, fn_8000E030, fn_8000E764, fn_8000E7BC, AddVec2iToQuad

| function | status | pct | what is left (one line) |
|---|---|---|---|
| updateMenuOrBackgroundUI | pending | 93.01 | registers in the inlined modulateColors loop and the part loop |
| updateHUDRelatedUI | pending | 95.17 | registers in the inlined modulateColors loop |
| fn_8000CC4C | pending | 96.33 | register numbering only |
| triggerDefaultHUDAction | pending | 91.41 | target spills `mtx` to the stack; ours keeps it in r14 |
| fn_8000D8A4 | pending | 93.01 | fill loop is a compare loop, target uses ctr; registers |
| fn_8000DC9C | pending | 93.38 | same as fn_8000D8A4 |
| fn_8000E2D4 | pending | 80.61 | float register order (w1 against px/py) and placement of hoisted addresses |

The three element updaters share one skeleton (key search, then parts from last to second) and the `modulateColors` inline. A change to that inline moves all three, so measure all three.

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
- Fill loop counters as `s32`, `u32` or `int` (any form): unrolled x2. `u16` 87.52, `u8` 86.60, `s16` 89.31 (kept).
- Fill loop by `n / 2` index, `while`, pointer to the pair, `n++` twice in the body: none better than the s16 form.
- Closing-copy index in `columns` (89.46) instead of `segments`.
- `segments = block->discArcSegments; if (segments == 0) ...` form: 92.76.
- Declaration order: best +0.10.
- As a diagnostic only, `#pragma opt_unroll_loops off` on the function with `s32` counters: 81.05, so the gap is not only the unroll.
next: the target's fill loop is `mtctr (columns + 1) >> 1` with no unroll; ours is a compare loop on an `s16`.

## fn_8000DC9C
next: same as fn_8000D8A4; it has the same body with its own matrix copy.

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
