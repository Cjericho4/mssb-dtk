# main/Unknown/File_0x800639bc

Status: in progress (first pass done; every function drafted)

Unit: 16.89% -> 95.24%.  Sections: .text 94.x%, .data 100%, .sdata 100%, .sdata2 100%.

| Function | Size (target/ours) | Before | After | Status |
|---|---|---|---|---|
| fn_800639BC | 2440 / 2436 | 0 | 94.27 | pending |
| handleBallRollInWater | 236 | 100 | 100 | matched (not touched) |
| spawnDustPuff | 260 | 100 | 100 | matched (not touched) |

What the file is: fielder water-splash effects. fn_800639BC(fielderIndex, currentPos, prevFramePos) is called from the fielder
terrain update (src/game/fielding/fielder.c) when a fielder stands in water. It reads the fielder's actor (hugeAnimStruct.objects[i];
animation state at +0x252, action flags at +0x276), skips a few states (lbl_803CB8C8 list) and off-screen fielders, and picks
size/height scales from two animation-id lists. If the fielder did not move it spawns a pair of still puffs every 15 frames
(returns 1); while running/diving it spawns splashes when a foot node (0x23 / 0x1F, via getAnimationCollisionOffset) crosses the
water plane (returns 3). Per-fielder state lbl_802E4BC0[i] (0x20 bytes): last foot positions, spawn counter, previous action flags.
The spawn body is spawnDustPuff inlined (kept as a static inline `spawnPuff` that is declared before the function so MWCC inlines it; the
real spawnDustPuff stays further down because of text order).

## Log
- [S1] fn_800639BC from asm: loops over the three tables written as `for` loops (they unroll to the target's pointer-walk compare chains), data
  (lbl_80108D30 id lists, lbl_80108D48 effect template, sdata floats/id tables) defined in C from the target bytes -> 87.9%, .data/.sdata/.sdata2 100%.
- [S1] `s32 fielderIndex = index;` (param s8) -> +1.7%; hoisting the table base into a local `s8 *tbl = lbl_80108D30` and passing it into spawnPuff (template read as tbl + 0x18) -> 94.27%.
  next: the two 10-entry compare loops: target walks a pointer with lbzu (lbl_80108D30 and lbl_80108D30 + 0xC); ours uses fixed offsets from the base. Pointer loops `*list++` scored worse (90.9%). Also scheduling of the first lis/addi of lbl_802E4BC0 / lbl_80108D30.
- Tried and rejected: indexing `lbl_80108D30` as a global at each use (recomputes lis/addi per spawn, +76 bytes, 89.6%).

## Open questions
- Names: lbl_80108D30 (two 12-byte lists of animation ids, last 2 bytes padding; list A = ids that use the 0.7/0.5 scales, list B = ids with threshold 0.1), lbl_803CB8BC (ids with 1.5/1.0 scales), lbl_803CB8C8 (ids that never splash), lbl_803CB8C4 (-1). Placeholder names kept.
- Animation ids are raw numbers (0xD, 0x1D..0x20 ...); no enum in the repo for fielder animation states.
- readability pass: not applicable (nothing new at 100%).
