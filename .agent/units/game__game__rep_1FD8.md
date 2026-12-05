# game/game/rep_1FD8 (stadium effects: lightning, dust emitters, particle bursts, pop-up objects)

State 2026-12-05 (fable-3): 47 of 49 matched. Open: fn_3_C63D0, fn_3_C8650.

## Types that are views of shared objects
* `DustEmitter` and `struct Struct_800339F0_Result` (rep_3880.h) are the same emitter object. The dust emitters
  (fn_3_C2C80, C30F0, C366C) keep a `Vec origin` by value at 0x18 and a u8 number at 0x24; the burst emitters keep
  `Vec* field_0x18`, an owner at 0x20 and an s32 timer at 0x24. A union in rep_3880.h would merge them.
* `C5CE0Arg` is a view of `StadiumObjectElem` (UnknownHeaders.h), which types 0x9C (u8), 0xB0 (f32) and 0xBC (f32)
  differently from what this file's objects use (Vec pos at 0x9C, state bytes at 0xB0 to 0xB2, u8 at 0xBD).
* `Rep1FD8Bss` overlays the file statics from lbl_3_bss_9D80 for the functions that address them from one base
  register (fn_3_C3C2C, fn_3_C5DDC). fn_3_C8650 uses the same base (0xD0, 0xD4, 0x130, 0x18C).
* fn_80033A24's real last parameter is u8 (issue filed); fn_3_C597C, C5DDC and C7A0C cast the function pointer.

## Near-miss: fn_3_C63D0 (launched-object update, 3580 bytes), 9 register-only lines
The body in the source is complete. Two saved registers differ: the `hit` flag (target r25, the register the
case-0 fielder loop counter also uses; ours r27) and `stadium` in the launch sound block (target r24; ours r26).
Everything else matches, including the two pasted particle bursts (their float declaration orders came from two
720-permutation in-place runs: `speed x z y pitch yaw` and `pitch yaw z y speed x`) and the inlined
fn_3_C5304 / fn_3_C625C (auto_inline).
Tried in place without any change to those two registers: all orders of `burst, i, stadium, hit` (before and after
`vid, vol, pan`); a separate burst variable per site; the sound block as a static inline and as a block with its own
locals; `stadium` s32; `hit` as s32 / u32 / int with (u8) casts; `hit = 0` as a statement, after the early return,
and inside case 1 (10 lines). Sharing one variable for `hit` and the loop counter is worse (24 or more).
Untried: `hit` as the result of a static inline wrapping the collision and ball tests; case bodies as inlines.

## Not attempted in depth
* fn_3_C8650 (3372 bytes): stadium init; uses r14 to r31 and the `Rep1FD8Bss` base.
