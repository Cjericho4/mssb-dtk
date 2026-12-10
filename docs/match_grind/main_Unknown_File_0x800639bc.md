# main/Unknown/File_0x800639bc  (.text 98.55%, 3/4 functions matched)
readability pass pending: handleBallRollInWater, spawnDustPuff

| function | status | pct | what is left |
|---|---|---|---|
| fn_800639BC | exhausted | 97.93 | Prologue: target loads lbl_803CB8C8[0] before it forms the lbl_80108D30 base. Two 10-entry compare loops: target walks a pointer with lbzu, ours uses fixed offsets. Threshold section: target re-extends the state byte at each of three tests, ours extends once. Placement of `li` in the 5-entry loop. |

## fn_800639BC

dead ends:
- Global `lbl_80108D30` indexed at each use: 89.6 (recomputes lis/addi per spawn, +76 bytes). 90.4 without the third object.
- Pointer walk for list A (`*p`): +0.46 before the object split; no gain after the split.
- `*list++` pointer loops: 90.9.
- u8 `state` local with `(s8)` casts: 97.70.
- Threshold chain as a switch on case 0xD and 0x1D-0x20: 97.70.
- `<= 0.0f`: 97.43. `0.0` as a double: 97.57.
- Chained `offset.x = offset.y = offset.z = 0.0f`: no change.

worked:
- `s32 fielderIndex = index;` (the param is s8): +1.7 (earlier pass).
- Tables as separate objects: `lbl_80108D30` (list A) and `lbl_80108D3C` (list B), both s8[12], and the template at `lbl_80108D48`. spawnPuff copies `&lbl_80108D48`: 94.10 to 96.19.
- Perm sweep over fielderIndex, obj, splash, ret, i, with `int fielderIndex`: 96.19 to 97.42.
- `lbl_803CB8C4` (single entry) compared in a one-iteration loop like the other lists. The replacement threshold loads before the compare and moves with fmr: 97.42 to 97.89.
- Still and moving split as one if / else-if / else with a single return: +0.2.
- `!PSVECMag(&diff)` instead of `0.0f ==`: +0.02.

next: Reorder the first loads in the prologue (load lbl_803CB8C8[0] before the lbl_80108D30 base). Not tried yet.

## Open questions
- Names: `lbl_80108D30` (list A: 0.7 and 0.5 scales) and `lbl_80108D3C` (list B: threshold 0.1) are two 12-byte lists of animation ids. `lbl_803CB8BC` (ids with 1.5 and 1.0 scales), `lbl_803CB8C8` (ids that never splash) and `lbl_803CB8C4` (-1). Placeholder names kept.
- Animation ids are raw numbers (0xD, 0x1D-0x20, ...). No enum in the repo for fielder animation states.
- Not done: a symbols.txt size fix would make the .data row 100%. `lbl_80108D30` goes from 0x18 to 0xC, and a 0xC object is added at 0x80108D3C.
- fn_80064534 (resets the mini-game records `lbl_803616CC` from default tables) has no tie to this unit's code: no shared literal pool, and its tables are in the first .data block (0x800E869C-0x800E8AA8), not this unit's .data. Placement here is the default rule only (docs/splits.md, 2026-12-10); it may belong to its own unit or to minigame code.
- `MinigameRecords` is typedef'd both here and in src/game/minigame/minigame_framework.c; it belongs in include/game/minigame/minigame_framework.h.
- extabindex 97.92%: the fn_800639BC entry's length follows that function's size mismatch.
