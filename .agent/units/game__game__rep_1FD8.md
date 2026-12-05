# game/game/rep_1FD8 (stadium effects: lightning, dust emitters, particle bursts, pop-up objects)

State 2026-12-05 (fable-3): 46 of 49 matched. Open: fn_3_C1C18, fn_3_C63D0, fn_3_C8650.

## Types that are views of shared objects
* `DustEmitter` and `struct Struct_800339F0_Result` (rep_3880.h) are the same emitter object. The dust emitters
  (fn_3_C2C80, C30F0, C366C) keep a `Vec origin` by value at 0x18 and a u8 number at 0x24; the burst emitters keep
  `Vec* field_0x18`, an owner at 0x20 and an s32 timer at 0x24. A union in rep_3880.h would merge them.
* `C5CE0Arg` is a view of `StadiumObjectElem` (UnknownHeaders.h), which types 0x9C (u8), 0xB0 (f32) and 0xBC (f32)
  differently from what this file's objects use (Vec pos at 0x9C, state bytes at 0xB0 to 0xB2, u8 at 0xBD).
* `Rep1FD8Bss` overlays the file statics from lbl_3_bss_9D80 for the functions that address them from one base
  register (fn_3_C3C2C, fn_3_C5DDC). fn_3_C8650 uses the same base (0xD0, 0xD4, 0x130, 0x18C).
* fn_80033A24's real last parameter is u8 (issue filed); fn_3_C597C, C5DDC and C7A0C cast the function pointer.

## Near-miss: fn_3_C1C18 (lightning draw, 1580 bytes), 49 lines
The body in the source is complete and the first 200 instructions match. Remaining, all after the glow quad:
* second-loop registers: target `i` r25, `&obj->unk25[i]` base r26, colour r27; ours r26, r27, r25;
* floats: target second `height` f26 and `dy` f28; ours f28 and f26;
* the vertex constants 0 / 1 / -0x100 sit in r11 / r10 / r0 in the target, r10 / r0 / r8 here, and `i++` comes
  before the `unk20` pointer step.
Tried in place (dh check): separate `seg` / `segColor` / `segHeight` variables in several declaration positions
(53 to 68 lines), four float declaration orders (49 to 62). Batch compiles of 744 GPR declaration orders and
1152 statement-order x float-order variants did not agree with in-place results (see lessons), so they prove little.
Untried: the segment loop as an inline function taking (obj, &pos); `GXPosition3f32` arguments through locals.

## Not attempted in depth
* fn_3_C63D0 (3580 bytes): the per-frame update of a lbl_3_data_175FC object (state byte at 0xBD). It contains
  inlined copies of fn_3_C5304's particle setup, fn_3_C625C (ball hit test, result as u8), fn_3_C5CE0's sound
  block, and two particle bursts (C48D0 with a by-value Vec, C444C-like). Expect each inlined burst to need the
  pasted body with its own declaration order, as in fn_3_C597C and fn_3_C5DDC.
* fn_3_C8650 (3372 bytes): stadium init; uses r14 to r31 and the `Rep1FD8Bss` base.
