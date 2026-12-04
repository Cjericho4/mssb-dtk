# main/Unknown/File_0x800521b0

Status: complete (100%, flipped to Matching in configure.py)

Unit: 0% (no percentage) -> 75.27%.  Sections: .text 75.3%, .data (lbl_800FEB08 defined in C, 5x4 s16), .sdata2 literal.

| Function | Target / ours size | Before | After | Status |
|---|---|---|---|---|
| fn_800521B0 | 604 / 604 | 74.75 | 100 | matched |
| fn_8005240C | 552 / 552 | 75.85 | 100 | matched |

What the file is: the actor fade-alpha updater. fn_8005240C(obj, entry) computes the alpha byte obj+0x277 from the animation entry's current frame (entry+0x5C when entry+0x59 is set, else fn_800B4C40(entry->handle)) and a per-animation keyframe row
of lbl_800FEB08 (animation id obj+0x62: 0x47, 0x48, 0x60 and 0x67 pick rows 2, 3, 4 and 0/1; other ids set alpha 0xFF): before keyframe 0 -> 255, 1 -> falls 255 to 0, 2 -> 0, 3 -> rises 0 to 255, after the last -> 255.
fn_800521B0 is the drawing-item task that runs the same body each frame for the actor in item+0x18 / entry in item+0x14, and removes itself when the actor's flag (+0x25C) clears or its state byte differs from item+0x1C.
The game carries the body twice: the task's copy (`updateActorFade`, s32 row index, `slwi`) and fn_8005240C's (`updateActorFadeU16`, u16 row index, `clrlslwi 16,3`); one shared inline cannot produce both.

## Log
- [S1] drafted; the table data (lbl_800FEB08: {-1,-1,30,64},{-1,-1,0,30},{0,15,55,85},{-1,-1,0,60},{36,52,0x7FFF,0x7FFF}) defined in C.
- [S1] alpha as `s32` (a u8 adds clrlwi); idx as `u16` (the `clrlslwi 16,3` mask); the switch's unreachable default `continue`s the loop.
  next: the interpolation arms: the target re-materialises the table base (`lis lbl_800FEB08@ha`) inside each arm and loads t[i-1] from it (replacing t[i-1] by lbl_800FEB08[idx][i - 1] gave +12 bytes instead); the `cmpwi r0,0xe` on obj+0x252 has no extsb in the target (obj[0x252] cast to s32 here); the case order in the target is 2, 0, 1, 3.
- readability pass: not applicable (nothing at 100%).

- [S2 Opus] the alpha switch writes a local and jumps to one shared `obj[0x277] = alpha` store (the loop's fall-out sets 0xFF first);
  case bodies are in the target's order 2, 3, 0, 1 (read off the compare tree: 2 -> 0x374, 3 -> 0x37c, 0 -> 0x3e8, 1 -> 0x3f0).
  The previous keyframe is read as `lbl_800FEB08[idx][i - 1]` (the target re-materialises the table base for it) while t[i] uses the row pointer.
- [S2] fn_800521B0 removes itself up front (`if (!flag || state != item state) { remove; return; }`).
- [S2] two bodies: with one inline, a u16 index gives fn_8005240C 100 / task 99.6 and s32 the reverse; declaration order does not fix
  the plain-function form of fn_8005240C (99.09), so it calls a u16 copy of the inline. Both 100%, unit 100%, flipped.
- readability pass: done; no enum exists for the animation ids (0x47/0x48/0x60/0x67), the actor byte fields (+0x62, +0x252,
  +0x25C, +0x277) have no struct here, and 0xFF is the opaque alpha. Left as is.

## Open questions
- Which animation ids are 0x47 / 0x48 / 0x60 / 0x67 is unknown (no enum). 255.0f scale comes from the pool lbl_803CC860.
