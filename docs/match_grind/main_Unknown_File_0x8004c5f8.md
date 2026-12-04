# main/Unknown/File_0x8004c5f8

Status: complete (2026-12-03). Flipped to Object(Matching); sha1 check OK.

Unit: 0% -> 90.27% (first pass) -> 100% (second pass); .data now defined in C (lbl_800FC890 shows 32.79% in objdiff only because dtk merged the five objects into its 0x198 size).

| Function | Target / ours size | Before | After | Status |
|---|---|---|---|---|
| fn_8004C5F8 | 1028 / 1028 | 0 | 90.27 -> 100 (report) | matched |

What it is: sibling of fn_8004B284: stadium-coloured landing/slide effect spawner fn_8004C5F8(obj, unused, colorIndex).
Direction from fn_800335EC/fn_800335BC (table sin/cos) of the angle at obj+0x44 scaled 1024/pi.
side = obj[0x276] & 1; obj[0x27A] is a one-shot flag. colorIndex (switch, jumptable_800FCA28): 1,3,7 spawn burst + call fn_8002955C
with the aux record; 4 and 9 nothing; 0,2,5,6,8,10,11,12 only fn_80030D88 bursts. Node ids 0x1E / 0x22 (drawStadiumRelated picks) via getAnimRelatedCoordinates.
Skips when lbl_80366158[0x28] == 1.

## Log
- [S1] switch with explicit case list (no default, no early `> 12` return) -> 89.35 -> 90.27 (kept).
- [S1] locals declared dir then pos (target pos=0x8, dir=0x14) (kept).
- [S1] dropping the `d = &lbl_800FC890` local -> 85.82% (reverted).
  next: pure register allocation: target keeps d in r26 and obj in r27/colorIndex r28/side r29/aux r30/burst r31; ours r27=d, r28=obj, r26=colorIndex, r31=side. Colour-byte load order also differs (lbz 1(r4) before/after lbzx).
- readability pass: not applicable (no 100% function).

## [O2] session (2026-12-03): 90.27 -> 100 (report; objdiff 99.69)
- data split into the objects the target addresses separately (section-base rule, docs/matching_notes.md):
  lbl_800FC890 / 8E0 / 930 (ParticleBurstParams, 0x50) and lbl_800FC980 / 9D4 (SlideAuxParams, 0x54); the
  SlideEffectData struct and its `d` local removed -> 94.92; .data 100%.
- node-owner reads as `((s8*)obj)[0x254]` -> 95.23; sweep --perm reordered locals (dir,pos,burst,aux,side) -> 95.70.
- colours 0,2,5,... case: pos.y / fn_80030D88 duplicated into both drawStadiumRelated branches (as in case 1,3,7)
  -> 98.46, size now 1024.
- case 1,3,7: `burst = obj[0x27A] != 0 ? &lbl_800FC930 : &lbl_800FC8E0;` (gives the target's r5 temp + `mr r31, r5`)
  -> 99.69, size 1028. Tried before: a separate `b` temp (no change), s32/u8 colorIndex (same / worse), sweep --perm
  rounds 3 (no gain).
- the remaining objdiff mismatches are only its R_PPC_NONE data-flow annotations (target names lbl_800FC890+off,
  dtk merged the five objects); the report scores 100 and the linked DOL passes sha1 -> flipped.
- readability pass: done. No enum fits colorIndex (stadium colour row in lbl_800FC0FC), the node ids 0x1E / 0x22,
  or lbl_80366158._28; left as is.
- symbols.txt split proposal (not done): lbl_800FC890 0x198 -> 0x50 plus objects at 0x800FC8E0, 0x800FC930 (0x50),
  0x800FC980, 0x800FC9D4 (0x54).

## Open questions
- Colour table lbl_800FC0FC is the same table fn_8004B284 reaches as lbl_800FBF10+0x1EC (split between units?).
