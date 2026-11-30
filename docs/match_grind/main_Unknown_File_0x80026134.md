# main/Unknown/File_0x80026134

Status: in progress (first pass done; the one function drafted)

Unit: 0% -> 99.33%.

| Function | Target / ours size | Before | After | Status |
|---|---|---|---|---|
| fn_80026134 | 712 / 712 | 0 | 99.33 | pending |

What it is: head look-at. fn_80026134(index, target): finds the animation object (hugeAnimStruct.objects[index], else pool[index]) and its Actor in actorTables[0]; the bone slot is the u16 at obj+0x174 (0xFFFF = none).
Step 1: transform `target` into the bone's inverse forward matrix, take the angle to the reference vector lbl_800E6768 (acos of the dot), clamp to 1.256637 (72 deg), build a quaternion about X (axis.x * sin(half), 0, 0, cos(half)) in a copy of the bone's animation Control, rebuild the matrix, concatenate with the parent's.
Step 2: repeat in the parent frame (clamp 0.94247776 = 54 deg), multiply the quaternions, write the result to the bone's animationCtrl and re-run fn_800B2DD0(actor, bone). Used by rep_0610 (debug) with index 0.

## Log
- [S1] separate `half` / `s` / `c` locals (sin result frsp'd before cos) -> 86.66 -> 96.47.
- [S1] else-branch assigns `data` before `entry` -> 96.47 -> 99.02.
- [S1] slot as int with `(u16)slot == 0xFFFF` -> 99.33 (addis form).
  next: one fmuls operand order in the second `angle * 0.5f` (target f1*f0, ours f0*f1); the angle clamp reuses the constant register differently. Swapping to `0.5f * angle` made no difference.
- readability pass: not applicable (not 100%).

## Open questions
- The 0.94247776/1.256637 limits are 54 and 72 degrees in radians; the 0.000001 epsilon guards the axis.
- `lbl_800E6768` (reference Vec, .data of another unit) left extern.
