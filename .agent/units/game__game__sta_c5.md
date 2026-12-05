## sta_c5 (stadium objects: spot objects, path walkers, drift objects, heat haze)

Matched 2026-12-05 (fable-2): fn_3_F22FC, EEB94, EEFD4, F2FFC, F2724, F2448, F66C8, F6C60, EE100, EE67C, F3EFC,
F42A0, F0FA4, F6084. Lessons: `.agent/lessons/2026-12-05-fable-2-sta_c5.md`.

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
* Not started: EFB54, F0224, F082C (now typed `StaC5SpotObj*`, called from fn_3_F0FA4), F193C, F1E2C, F2938,
  F31E0, F46A0, F4FBC, F56CC, F6FDC. All but EFB54 and F082C use the bss or data base.
