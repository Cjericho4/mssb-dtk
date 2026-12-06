# main/Unknown/File_0x800639bc

Status: in progress (first pass done; every function drafted)

Unit: 16.89% -> 95.24%.  Sections: .text 94.x%, .data 100%, .sdata 100%, .sdata2 100%.

| Function | Size (target/ours) | Before | After | Status |
|---|---|---|---|---|
| fn_800639BC | 2440 / 2432 | 0 | 97.91 | exhausted |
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

## [O2] session 1 (2026-12-02): fn_800639BC 94.10 -> 97.91
- KEY: the two animation-id lists are separate objects. MWCC addresses objects of the same .data section from one base
  register ("...data.0") only when a function references three or more distinct objects there (measured on small
  test files: 2 objects -> named lis/addi each time, 3 -> one section base). The target's fn_800639BC forms
  lbl_80108D30 once in r31 and reaches the template as r31+0x18 and the second list as r31+0xC, so the original had
  listA, listB and the template as three objects. lbl_80108D30 is now s8[12] and the second list lbl_80108D3C s8[12]
  (dtk's lbl_80108D30 is 0x18 because it merged them; objdiff shows that symbol 66.67%, the bytes are identical), the
  `tbl` local is gone and spawnPuff copies &lbl_80108D48 -> 96.19.
- sweep --perm over fielderIndex, obj, splash, ret, i + `int fielderIndex` -> 97.42.
- the single-entry list lbl_803CB8C4 is compared in a one-iteration loop like the other lists (the target loads the
  replacement threshold before the compare and moves it with fmr, the loop idiom) -> 97.89; lbl_803CB8C4 is now s8[1]
  (symbols.txt size 1; .sdata still 100%).
- the still/moving split as one if / else-if / else with a single return (target branches every still-path exit to
  the common epilogue) +0.2; `!PSVECMag(&diff)` (gives fcmpu f1,f0; `0.0f ==` / `== 0.0f` give f0,f1) +0.02.
- tried, no gain: chained `offset.x = offset.y = offset.z = 0.0f` (same), a pointer walk for list A (`*p`, +0.46 before the
  anchor fix), a u8 `state` local with (s8) casts (97.70), the threshold chain as a switch on case 0xD/0x1D..0x20
  (97.70), `<= 0.0f` (97.43), `0.0` double (97.57), the earlier S1 "global at each use" form (90.4 without the third object).
- remaining: prologue scheduling of the first loads (target loads lbl_803CB8C8[0] before forming the lbl_80108D30 base);
  the 5-entry loop's `li` placement; in the threshold section the target re-extends the state byte (extsb) at each of
  the three tests while ours extends once (state register r3 vs list pointer r4 swapped as a result).
- symbols.txt size fix that would make the .data row 100% (not done): lbl_80108D30 0x18 -> 0xC plus a 0xC object at 0x80108D3C.
