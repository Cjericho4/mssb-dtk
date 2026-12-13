# main/Unknown/File_0x8000ba3c  (.text 71.02%, 5/15 functions matched)
readability pass pending: handleUIAction, fn_8000E030, fn_8000E764, fn_8000E7BC, AddVec2iToQuad

| function | status | pct | what is left (one line) |
|---|---|---|---|
| updateMenuOrBackgroundUI | pending | 50.49 | keyframe search needs a structural rewrite; draft is untouched |
| updateHUDRelatedUI | pending | 51.82 | needs a structural rewrite; no single open change recorded |
| fn_8000CC4C | pending | 94.94 | no open item recorded |
| fn_8000CEF0 | pending | 63.22 | variable-count case 2 loop is unrolled x8 |
| triggerDefaultHUDAction | pending | 70.63 | keyframe search and the draw-op switch |
| fn_8000D8A4 | pending | 78.66 | vertex-fill loop is unrolled x2 |
| fn_8000DC9C | pending | 76.66 | vertex-fill loop is unrolled x2 |
| fn_8000E2D4 | pending | 47.33 | register order of the 3x matrix rows |
| SetSpriteRect | pending | 99.38 | +0x20 folded into the index; target loads +0x20 after base + idx*0x20 |
| fn_8000EC0C | pending | 99.39 | same +0x20 fold as SetSpriteRect |

## updateMenuOrBackgroundUI
next: the keyframe search walks backwards with `lhzu -12`; the target needs a structural rewrite here.

## updateHUDRelatedUI
worked:
- Session 2 (with the file-wide `#pragma opt_unroll_loops off` and the literal .sdata2 pool) took it 41.52 -> 49.13.
next: structural rewrite; no single change is recorded.

## fn_8000CC4C
worked:
- Case 0 falls through into case 1's memcpy.
- Cases 2 and 3 take `start = offset - 4` and `end = start + size` locals.
- Record walk written as separate case 2 and case 3 bodies, result initialised to rec.
next: none recorded.

## fn_8000CEF0
worked:
- Walk runs `remaining - 1` times (`while (--remaining != 0)`). Behaviour fix.
- Case 3 advances `val` before `idx`.
dead ends:
- `while (n--)` loop form: unrolled x8 by the compiler; the target is not unrolled.
- `opt_unroll_instr_count`, `opt_vectorize_loops`, `opt_loop_invariants`, `opt_strength_reduction`: none stops the unroll.
next: a loop form that the target uses; none has matched yet.

## triggerDefaultHUDAction
worked:
- `modulateColors` with one local array per channel (58.46 to 67.94); two `[4][4]` arrays gave 61.70. updateMenuOrBackgroundUI and updateHUDRelatedUI inline the same helper.
- `renderMode`, `drawOp` and the record flags read as bitfields of UIAnimRecord (67.94 to 70.63).
next: the keyframe search, then the draw-op switch.

## fn_8000D8A4
worked:
- Angle form: `s16 angle; angle -= step;`, with the angle-to-radians product in its own float (as fn_8000E030).
dead ends:
- `opt_unroll_instr_count`, `opt_vectorize_loops`, `opt_loop_invariants`, `opt_strength_reduction`: the vertex-fill loop is still unrolled x2.
next: the vertex-fill loop is unrolled x2 and the target is not; no loop form has avoided it.

## fn_8000DC9C
worked:
- Same angle form as fn_8000E030 and fn_8000D8A4.
dead ends:
- Same pragma options as fn_8000D8A4; the vertex-fill loop is still unrolled x2.
next: the vertex-fill loop is unrolled x2 and the target is not; no loop form has avoided it.

## fn_8000E2D4
dead ends:
- Zero-fill as a `for` loop: matches the target's fill but lowers the function score (unrolled for-loop 26%, pointer do-while 47%).
next: register order of the 3x matrix rows.

## SetSpriteRect
dead ends:
- Casts, struct views and `<< 5` on the index: none changed the +0x20 fold.
- Quad stores reordered to the target order: 740 bytes, no change (reverted).
- Nested `if (0x80) { if (0x40) } else { if (0x40) }` branch form: 732 bytes, further from the target's 780 (reverted).
- Size figures above are from the log. The report now has 99.38%.
worked:
- Sprite buffer accessed through `SPRITE_RECT_BUF` with no local; the target re-materialises `lbl_80366188` in every branch.
- Quad built x and y first, then `quad[6] = quad[2]` and `quad[7] = quad[5]`.
- `x + w` with `x` a 0.0f local (a literal `0.0f +` folds away).
- Flag byte read as bitfields (SpriteFlagByte: b80, b40); the target extracts the bit with extrwi/rlwinm 25,31,31.
next: the target forms `base + idx*0x20` and then loads +0x20; this draft folds the +0x20 into the index.

## fn_8000EC0C
worked:
- Same as SetSpriteRect: `SPRITE_RECT_BUF`, quad built x and y first, `x + w` with `x` a 0.0f local, flag bitfields.
dead ends:
- Same index fold as SetSpriteRect; casts, struct views and `<< 5` did not change it.
next: the target forms `base + idx*0x20` and then loads +0x20; this draft folds the +0x20 into the index.

## Open questions
- The record types (UIKeyframe, UIAnimRecord, UIDrawBlock) are now in `File_0x8000a0ac.h`. updateMenuOrBackgroundUI, updateHUDRelatedUI and the disc draw functions still read keyframes and draw blocks as raw bytes; typing them is untried.
- `fn_8000E2D4` reads two float locals (w0/w1) before any write. The draft keeps them uninitialised, as the original game does.
- `.sdata2` pool order depends on function order and first use; compare again after the function bodies settle.
