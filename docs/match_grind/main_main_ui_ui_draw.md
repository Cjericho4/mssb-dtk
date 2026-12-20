# main/main/ui/ui_draw  (.text 98.21%, 10/15 functions matched)
readability pass pending: handleUIAction, fn_8000E030, fn_8000E764, fn_8000E7BC, AddVec2iToQuad

| function | status | pct | what is left (one line) |
|---|---|---|---|
| updateMenuOrBackgroundUI | pending | 97.00 | `from`/`to` swapped (target r17/r18) and the modulate loop's volatile registers |
| updateHUDRelatedUI | pending | 98.04 | the modulate loop's product schedule; `&block` set first for two calls |
| fn_8000CC4C | pending | 96.92 | register numbering of the case 2 and case 3 temporaries |
| triggerDefaultHUDAction | pending | 94.02 | target spills `mtx` to the stack; ours keeps it in r14 |
| fn_8000E2D4 | pending | 98.51 | registers |

The three element updaters share one skeleton (key search, then parts from last to second) and the `modulateColors` inline. A change to that inline moves all three, so measure all three.

The two updaters with a keyframe loop write the case 2 and case 3 copies out in the loop. They share function-scope `n`, `values`, `indices`, `val` and `span`, count the loop with `i` from the key search, and copy case 3 through `keys`, which is free after the key search. A reused local's second live range gets its saved register before the other locals, in the order of each local's first use (docs/matching/registers.md, last section). That gives case 3's destination, the loop counter and case 3's count the target's order. `elem`, or `key` set before `i`, works as well as `keys`. fn_8000CEF0 keeps the `applyLayoutWords` and `applyLayoutSpans` inlines.

modulateColors worked: all four colour channels, then all four tint channels, then the products in the order R, B, A, G written `tintR * r`, `b * tintB`, `a * tintA`, `tintG * g` (best of 384 orders and operand spellings, searched again after the case 2 and 3 change with the same winner): +2.24, +0.89, +0.27 over the per-channel order. The loop's walking pointers are created in order of first use in the body, and the target's order is block, r, g, b, a, then the tints, so every colour channel statement comes before the first tint statement. Dead ends: a channel loop over `[4][4]` arrays: 81 to 86; the tints read first: the exact pointer setup in updateHUDRelatedUI but a worse schedule; all four products as `tint * channel` in R, G, B, A order: 94.37, 96.42, 93.23. The three targets give the loop's volatile registers in three orders: updateHUDRelatedUI counter r0, constant r3, block r4 (ours the same); updateMenuOrBackgroundUI constant r0 (built in r17), block r3, counter r12; triggerDefaultHUDAction counter r0, block r3, constant r15 (built in r12).

## updateMenuOrBackgroundUI
worked:
- `&frames[m]` passed straight to the memset and memcpy calls (no `u8* out` local): the walking pointers for `sel` and `frames` are created in the target's order (93.32 to 93.33, and in updateHUDRelatedUI).
- The modulateColors order above: 95.56.
- Declarations: `rec`, `part` and `keys` later (hill climb): 96.39.
- Case 2 and 3 written out with shared locals: 96.60; the keyframe loop counted with `i`: 96.93; case 3 copied through `keys`: 97.00.
dead ends:
- The m loop as `loadUIRecord(...)` calls: 88.79 (updateHUDRelatedUI 90.55); `sel[m]` read into a local first: 91.41.
- Case 2 and 3 through `initLayoutDelta`: 95.38; without the `base` local: 95.44.
- `from` and `to`: declaration order swapped, both declared last, or `to` assigned first: no change or lower (96.48).
next: `from` and `to` take r18/r17 (target r17/r18) and only the declaration order of other locals has moved them so far; then the modulate loop's register order. Permuter not run on it (large).

## updateHUDRelatedUI
dead ends:
- modulateColors with the tint read before the colour channels (the "mB" order): helps triggerDefaultHUDAction and updateMenuOrBackgroundUI, lowers this function because the stack arrays move. The colour channels come first in the target's stack layout, so the current order stays.
- Permuter, 15 minutes at -j 4 from 3530 (best 3290): only a dead pointer to `block`.
- Case 3's copy loop written out in the case with block locals: 97.48; case 2 and 3 through `initLayoutDelta`: 97.33; without the `base` local: 97.36.
- `AddVec2iToQuad` and `SetSpriteRect` argument spellings (`block.corners`, `&block.corners[0].x`, `(MtxPtr)&m1`): no change.
worked:
- Case 1 fills the quad in fn_8000E7BC's order with the constants written out, `b7E` cleared before the vertex copies and `h7C` set before the colours: 95.43 to 96.14 (with the pivot fix).
- Declarations: `part` after `curTime` and `keys` after `i` (a hill climb over single moves, the other functions held): 97.04 to 97.62.
- Case 2 and 3 written out with shared locals: 97.75; the keyframe loop counted with `i`: 97.99; case 3 copied through `keys`: 98.04. Every saved register now matches.
- With case 3 written out and a count used only there, the count loads into r4 and is copied (`mr r21, r4`), and the function grows by 4 bytes; sharing `n` with case 2 removes the copy.
- Case 3's destination recomputed as `(u8*)&frames[i] + 4` at each use: 94.03. A parameter (`frame`, `arg6`) as the destination: 97.50 to 97.67.
- `&block` for `AddVec2iToQuad` and `SetSpriteRect`: a block-scope `s32* vec2i = (s32*)&block;` at the top of case 1, `(void*)&block`, `(s32*)block.corners`, `&block.corners[0].x`: no change.
next: the products in the modulate loop are scheduled in another order (rows 416-448), and the target sets `&block` (r5, r6) before the other address arguments of `AddVec2iToQuad` in case 1 and `SetSpriteRect` in cases 4-7.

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
- Hill climb over single declaration moves after the modulateColors change (94.02): no move helps.
- `next` from `records[remaining - 1]` first: 93.86; both from the records: 92.62.
next: the target spills the `mtx` parameter to 0x8(r1) and keeps `layout` in r14, because its modulate loop uses r15-r19 where ours uses r12. Find the temporary that the target keeps live longer in the inline.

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
