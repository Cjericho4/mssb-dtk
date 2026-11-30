# main/Unknown/File_0x8004c5f8

Status: in progress (first pass done; the one function drafted)

Unit: 0% -> 90.27%.  .data (lbl_800FC890 burst/aux records, jumptable_800FCA28) left extern/compiler.

| Function | Target / ours size | Before | After | Status |
|---|---|---|---|---|
| fn_8004C5F8 | 1028 / 1028 | 0 | 90.27 | pending |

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

## Open questions
- Colour table lbl_800FC0FC is the same table fn_8004B284 reaches as lbl_800FBF10+0x1EC (split between units?).
