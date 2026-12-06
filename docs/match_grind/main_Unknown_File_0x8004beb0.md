# main/Unknown/File_0x8004beb0

Status: complete (2026-12-04). Flipped to Object(Matching); sha1 check OK.

Unit: 0% -> 80.61%.  .data (lbl_800FC488 pointer table, lbl_800FC494 zero table) defined in C.

| Function | Target / ours size | Before | After | Status |
|---|---|---|---|---|
| fn_8004BEB0 | 484 / 484 | 0 | 80.61 -> 100 | matched |

What it is: sibling of fn_8004B284 (impact effect): fn_8004BEB0(obj, frame) skips when lbl_80366158[0x28] == 1 or when `frame` is outside the per-character window [lbl_800FBCA8, lbl_800FBD14] (character = (s8)obj[0x252]); reads a fixed-point offset (x,y,z / 100000) from lbl_800FC494 (all zero in the data), lets getAnimationCollisionOffset((s8)obj[0x254], 4, &offset) overwrite it, builds a rotation matrix from the actor's Euler angles (obj+0x40..0x48), rotates (0,0,1) into dir, sets the texture of the three burst blocks (lbl_800FC398/3E8/438 via the pointer table lbl_800FC488) and fires fn_80030D88 for each.

## Log
- [S1] `texture` local so lbl_803CBD0C is loaded once -> 78.0 -> 79.8.
- [S1] `entry = &offset[(s8)obj[0x252]]` for y/z (matches the target's second index reload) -> 79.8 -> 80.6.
- [S1] `!(frame <= hi)` tried for the target's `ble ok; b end` form: emits `cror`/`bne` -> reverted.
  next: target `bge/ble ok; b end` pair for the hi check (same open issue as fn_8004B284); target converts x immediately after its load (xoris/stw before the entry pointer is formed) and keeps `character` in r5 (lbz r5; extsb r5,r5); ours keeps it in r4 with an r0 temp.
- readability pass: not applicable (not 100%).

## [O2] session (2026-12-04): 80.61 -> 100
- frame window as one test: `if (frame < lo[character] || frame > hi[character]) return;` (the target's
  `blt end; ... ble ok; b end` shape) -> 81.52.
- the character bytes read as `((s8*)obj)[0x252]` / `((s8*)obj)[0x254]` instead of `(s8)obj[...]`: the target loads
  the byte straight into its register and reloads 0x252 for the entry pointer after the x store -> 100.
  (A `Vec* pos` alias for the stores made no difference.)
- readability pass: done; no enum fits the frame window tables, the node id 4 or lbl_80366158._28.

## Open questions
- lbl_800FC494 is 163 words of zeros (modelled as 54 EffectOffset entries plus one pad word), forced into .data with __declspec(section).
- fn_8004BEB0 has no caller by name; likely reached through a function-pointer table.

## [O3] session (2026-12-04): .data extended to 0x800FC398
- The three 0x50-byte ParticleBurstParams lbl_800FC398 / lbl_800FC3E8 / lbl_800FC438 (read only through this unit's
  pointer table lbl_800FC488) are now defined in C from the target bytes (no relocations; texture NULL, filled at run
  time) and the split's .data starts at 0x800FC398 (was 0x800FC488). .data 664 -> 904 bytes at 100%, sha1 check OK,
  fn_8004BEB0 still 100. auto_08_800FC388_data keeps only specialBatAttachSlots.
