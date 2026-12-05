## sta_c5 (stadium objects: spot objects, path walkers, drift objects, heat haze)

Matched 2026-12-05 (fable-2): fn_3_F22FC, EEB94, EEFD4, F2FFC, F2724, F2448, F66C8, F6C60, EE100, EE67C, F3EFC,
F42A0, F0FA4, F6084, EFB54, F0224, F56CC (17). Lessons: `.agent/lessons/2026-12-05-fable-2-sta_c5.md`.

What the pieces are:
* `lbl_3_bss_B260[7]` holds the control points of a degree-6 Bezier path (fn_3_F2FFC builds it, fn_3_F38D4
  the binomials in `lbl_3_bss_B244`). fn_3_F2FFC has no `bl` caller: it is inlined in fn_3_F2938 / F31E0.
* fn_3_F2448 / F2724 test a 6-by-3.5 box in an object's rotated frame; the same block (unused sin/cos pair,
  four cos/sin/sin/cos temps, `fabsInline`) should appear in the larger stubs.
* fn_3_EE67C draws a display object with fn_3_EE100 as its material callback (projected distortion texture);
  fn_3_EE96C / EECF4 / EE388 feed the texture and matrix from `lbl_3_bss_AEE0`.
* `playStadiumSound(n)`, `resetSpotObj`, `appendDriftObjects`, `appendPairObjects`, `fabsInline`, `signOf`
  are the file's static inlines; `#pragma auto_inline on` regions cover F3EFC..F42A0 and F5E78..F6084.

Near-misses / blocked:
* fn_3_EECF4 (10 lines), fn_3_EE96C, fn_3_EE388: all need "first field at off(base), other fields through a
  pointer to the object" for objects inside `lbl_3_bss_AEE0` / `lbl_3_data_1B820` (indMtx at +0x23C, Vec at
  bss+0x2C, Vecs at data+0x250 / +0x25C). That is what real file statics addressed off one base produce; the
  overlay struct folds every offset. Tried for EECF4: row pointer local, `Mtx23*` local, `f32*` local,
  `static inline` setters, direct `lbl.field` mixed with the base local. Layout notes for EE388: data+0x24D /
  +0x24E u8 flags, data+0x250 Vec offset (= `lbl_3_data_1BA70`), data+0x25C Vec velocity, bss+0x20 f32 step,
  bss+0x24 f32 scale (= `lbl_3_bss_AF04`), bss+0x28 f32 target, bss+0x2C Vec target; bss+0x38 u8[0x200]
  directions (`lbl_3_bss_AF18`), bss+0x238 u8* texture (`lbl_3_bss_B118`), bss+0x23C Mtx23, bss+0x254 GXTexObj.
* fn_3_EF55C: see `.agent/attempts/fn_3_EF55C.c` (not retried).
* fn_3_F6A94 keeps its own body: as a wrapper around `appendPairObjects` it is 22 register lines off.
* fn_3_F082C (23 lines, `.agent/attempts/fn_3_F082C.c`): blocked on the same pattern, `lbl_3_data_1B9A4` read as
  `addi r6, r31, 0x184; lfsx f2, r6, r0` inside the inlined fn_3_EF408. Now that `emitSpotDust(obj, d)` and
  `isOutsideQuad` exist in the file the attempt's emitDustX / outsideX are those.
* fn_3_F4FBC (80 register lines, `.agent/attempts/fn_3_F4FBC.c`): obj must share r30 with the inlined
  fn_3_F4DAC's `i`; every spelling tried gives obj r29.
* fn_3_F193C (22 lines, `.agent/attempts/fn_3_F193C.c`): one register pair in the sound inline and the argument
  order of the inlined fn_3_F22FC's PSVECSubtract.
* fn_3_F1E2C: not written; uses `addi r30, r28, 0x22c; lfs f2, 4(r30); lfs f3, 0x22c(r28)` (pairs of floats at
  data+0x22C), so it is blocked on pooled statics as well. fn_3_F46A0 (`addi r5, r30, 0x64`), F2938 and F31E0
  (`addi r29, r28, 0x348`) show the same pattern.
* Object kinds: the lbl_3_bss_B21B range are "spot" objects (`StaC5SpotObj`, states 0..2 walking in their
  quad, state 3 carried = `StaC5HeldObj`, 4 thrown (fn_3_EF930), 5/6 flattened and blinking); the lbl_3_bss_B21F
  range are drift objects (`StaC5DriftObj`) with a path-walking partner (`StaC5PlacedObj`). `StaC5PlacedObj`
  is also used for thrown spot objects (unkB8 / unkBC as angle and vertical speed); for a partner +0xBC is a
  pointer to the angle it follows.
* Not started: F2938, F31E0, F46A0, F6FDC.
