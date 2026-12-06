# main/Unknown/File_0x80026134

Status: complete (2026-11-30). Flipped to Object(Matching); sha1 check 4 files OK.

Unit: 0% -> 99.33% (first pass) -> 100% (second pass). Sections: .text 100%, .sdata2 100%, .rodata 85.71% (see below).

| Function | Target / ours size | Before | After | Status |
|---|---|---|---|---|
| fn_80026134 | 712 / 712 | 0 | 100 | matched |

What it is: head look-at. fn_80026134(index, target): finds the animation object (hugeAnimStruct.objects[index], else pool[index]) and its Actor in actorTables[0]; the bone slot is the u16 at obj+0x174 (0xFFFF = none).
Step 1: transform `target` into the bone's inverse forward matrix, take the angle to the reference vector lbl_800E6768 (acos of the dot), clamp to 1.256637 (72 deg), build a quaternion about X (axis.x * sin(half), 0, 0, cos(half)) in a copy of the bone's animation Control, rebuild the matrix, concatenate with the parent's.
Step 2: repeat in the parent frame (clamp 0.94247776 = 54 deg), multiply the quaternions, write the result to the bone's animationCtrl and re-run fn_800B2DD0(actor, bone). Used by rep_0610 (debug) with index 0.

## Log
- [S1] separate `half` / `s` / `c` locals (sin result frsp'd before cos) -> 86.66 -> 96.47.
- [S1] else-branch assigns `data` before `entry` -> 96.47 -> 99.02.
- [S1] slot as int with `(u16)slot == 0xFFFF` -> 99.33 (addis form).
  next: one fmuls operand order in the second `angle * 0.5f` (target f1*f0, ours f0*f1); the angle clamp reuses the constant register differently. Swapping to `0.5f * angle` made no difference.
- [O2] baseline 99.33% (the source had `(u16)slot == 0xFFFF`, which drops the target's `addis r0,r5,0; cmplwi r0,0xffff`; ours was 708 bytes). `slot == 0xFFFF` on the int -> 99.94% (kept); `(u32)slot == 0xFFFF` 99.33%.
- [O2] the second-step `fmuls f31,f1,f0` operand order. Tried: `0.5f * angle`, reusing `angle` (`*=` 99.89, `= angle * 0.5f` 99.94), inlining `angle * 0.5f` into sin/cos 99.94, a separate block-scoped second angle 99.94, acos straight into `half` 99.94, ternary clamp 98.20, `>=` 99.35, `0.94247776f < angle` 99.86, clamping a copy in `half` 99.38/99.94, `* 0.5` (double) 98.76, `half = angle / 2.0f` -> 100% (kept). MWCC turns `/ 2.0f` into a multiply by 0.5f with the operands in the target's order. The first step's `angle *= 0.5f` -> `angle /= 2.0f` is also 100%, so both read the same way.
- [O2] match_sweep.py: 57 variants, none improved (see .sweep.md).
- [O2] lbl_800E6768 now defined here as `const Vec = {0, 0, 1}` (12 bytes). dtk sized it 0x10 by the gap; with the 12-byte Vec the link is sha1-exact, so the last 4 bytes are alignment padding before the next unit's .rodata. objdiff therefore scores .rodata at 85.71%. A `const f32[4] = {0,0,1,0}` read through `*(Vec *)` gets 100% but makes up a fourth element, so it was not kept.
- readability pass: done. The 0xFFFF "no bone" slot sentinel has no named constant in the repo; left as a literal.

## Open questions
- The 0.94247776/1.256637 limits are 54 and 72 degrees in radians; the 0.000001 epsilon guards the axis.
- `lbl_800E6768` (reference Vec {0, 0, 1}) is this unit's .rodata, defined in C.
