# Runner animation and slide timing

## fn_3_631AC

This dispatches the four runners’ animation tracks. A normal runner uses model slot `9 + runnerIdx`. Minigames remap it through `g_Minigame._18FC[runnerIdx]`. The state-2 run-to-base branch tests the model family’s unique index (14, 20, 26, or 30). Slide start frames instead use the raw runner character ID.

In action state 8, stage 1, first action frame, game.rel .data+0x7760 has 54 rows of five bytes. The frame passed to `AnimateCharacter` is a signed halfword. Body checks (action codes 2 and 3) use clip 0x33. A forward slide to a non-home base uses 0x32. Both start at `row[2] - runner->actionFrames_countDown`. The remaining back/home case uses clip 0x34 and `row[4] - runner->actionFrames_countDown`.

The original GYQE01 REL has DK (ID 2) [16,22,51,25,51], Blue Toad (29) and Yellow Toad (30) [16,22,44,25,44], and Goomba (40) [16,22,49,25,49]. Petey (ID 38) has different forward and backward frames (40 and 52). Across 54 rows, 0/1/3 are fixed at 16/22/25. Independent readers `fn_3_7F494` and `fn_3_823B4` use 0/1 for action windows and 3 for recovery. Only 2 and 4 feed these animation frame offsets.

Cloner origin/main `df297cf`, `tools/clonemaker/core/src/clone.rs`, copies other timing rows but omits 0x7760. A DK in slot 29 retains slide frames 44/44 instead of 51/51. Apply bytes 2 and 4 from the effective animation source in gameplay patch mode; preserve action-window/recovery bytes. Use ID 38 as a regression for independently selected offsets, as well as an ordinary DK clone. This describes the retail data and binary behavior; a cloned in-game slide has not been tested here.

The complete reconstruction in `.agent/attempts/fn_3_631AC.c` is two scheduled immediate loads from an exact match (r4=0x2E and r5=0 in state 2). Five refinements spent. The local compiler's unnamed switch table has the same layout as the target. For this attempt place the timing/track typedefs above the function.

## fn_3_61228

Each active throw reads `game.rel .data+0x7D24[charID * 5 + animID - 0x1D]`. Model initialization at `fn_8001758C` saves the live character ID at model+0x252. The throw compares this byte to model+0x6A, the elapsed clip counter incremented by `fn_8001C234`. It then sets fielding+0x10A. The field update `fn_3_A9D20` consumes and clears the flag, calling `fn_3_ABDD0` to move the ball to the fielder’s held-ball position and process the throw target.

This function starts clips 0x1D, 0x1E and 0x1F, selecting columns 0, 1 and 2. DK (ID 2) has [6,33,4,18,10]; slots 29/30 have [5,31,6,16,9]; Goomba (40) has [7,40,8,18,10] and Paragoomba (41) [7,40,6,18,10]. Stock Goomba vs Paragoomba isolates clip 0x1F. The checked Cloner revision `df297cf` does not patch this row. To preserve each clip's release timing, copy the proven columns from the effective animation source in gameplay patch mode. Further evidence is needed for columns 3 and 4.

The complete candidate reached one reversed pair of source registers on the commutative add at 0x61384. The archive includes its header prerequisites. Five refinements spent.

## fn_3_60A98

This field boundary probe normalizes ground movement from the animation state to the fielder. For clips 0x1A and 0x1B, the probe distance is `0.01f * (game.rel .data+0x7F10[rawCharID] + 30) * charSizeMultipliers[rawCharID][0]`. Other clips use the fielder-class row at .data+0x476C. The Cloner already copies the 0x7F10 row from the body source. The model slot is remapped in minigames before its bone transforms are reset.

## fn_3_60804 and fn_3_60E90

The fielding animation handoff samples bone ID 4 in world space. When tracking ends, X/Z become the fielder’s new position. When tracking starts, a new sample can become the model position and the saved ground position. The model decides how persistent bone ID 4 maps to its loaded bone table.

The fielding body-check clip start is game.rel .data+0x7E34[character ID][0] for clips 0x21 and 0x23. For state 8 the move starts only when row[1] is at least the fielding body-check countdown. Origin/main already copies these two bytes from the animation source. State 8 may then queue clips 0x24 and 0x25.

## fn_3_61544: catch animation and ability checks

The previous catch clip can hand off to clip 0x1A during a defined time window after the ball is picked up. When the current clip is 0x1B, the code checks fielding abilities 7, 8 and 9 (Magical Catch, Tongue Catch and Suction). Any one prevents this ordinary animation transition. It obtains the actual fielding team and the fielder’s saved roster index +0x178 before each check. It does not use the fielder’s raw character ID here.

The typed candidate is in `.agent/attempts/fn_3_61544.patch`. After four checks the 1,568-byte function differs on 21 lines. Most differences concern grouping of related catch data within the .data pool +0x65F0: the original forms subobject addresses at +0x40, +0x54 and +0x6C. The current C uses combined offsets. The original .data range ends exactly at the present start of the unit's assigned data, +0x6660.

## fn_3_62E70: fielder animation dispatch

The common animation tick reads handedness for all nine fielders from the fielding team and that fielder’s roster index. It dispatches animations by field state and checks holder/receiver by field index. The body-check recovery path preserves scale and handedness. The complete 828-byte candidate is in `.agent/attempts/fn_3_62E70.patch`. Its five checks ended at four different assembly lines. The original sign-extends the copied possession value again before multiplying by the fielder stride.
