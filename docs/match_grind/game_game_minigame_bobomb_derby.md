# game/game/minigame/bobomb_derby  (.text 99.87%, 25/28 functions matched)
readability pass pending: bOD_AtBat, bOD_HomeRunFireworks, bOD_UpdateBatterAIInputs, minigameClearAIControlled

| function | status | pct | what is left (one line) |
|---|---|---|---|
| bobOmbDerbySwitcher | exhausted | 99.94 | 4 switch accesses use the LICM base (r29); target uses r26 |
| bOD_LoadGame | pending | 98.18 | blocked on cross-TU s8 retype of 0x18F4..0x1904 |
| bOD_PrepareNextBatter | exhausted | 99.55 | one r3/r4 swap: `lis r4,g_Minigame` / `li r3,1` |

## bobOmbDerbySwitcher
dead ends:
- Case bodies in case-value order (MWCC emits them in source order): 47.43.
- Nine case bodies as plain calls, with fn_3_111C5C left as a `bl`: 59.4.
- `inline` keyword on fn_3_111C5C: 91.2, but no out-of-line copy is emitted.
- Base-pointer and helper variants on the same residual (MiniGameStruct *mg in bOD_AI, slot-setup helper, switch-body helper): no gain, or 91.03 to 96.36.
worked:
- Case blocks in the jump table's physical order, not case-value order.
- Case bodies as calls to matched helpers. MWCC inlines all but fn_3_111C5C.
- fn_3_111C5C split into static inline bOD_AI and bOD_clearAIControlled. The second turnOverStatus test calls fn_3_111AC4. The smaller body inlines into the switcher.
- unusedBODFunction matched, and inlined as the LIVE_BALL case.
- static inline bOD_isCurrentRoster(i) for the slot test and the first clear loop. Register numbering then matches.
next: none recorded. Every base-pointer form in the log was tried.

## bOD_LoadGame
dead ends:
- `*(s8 *)&arr[i] = -1` (91.12) and `((s8 *)arr)[i]` (91.19). Pointer casts break induction folding.
- `s8 none = -1` local: folds back to 0xFF, no change.
- _18FC, _1900 and minigameFielderIndex as s8[4] without the 0x18F4 store: 93.15.
- s8 retype of _18FC, _1900, minigameFielderIndex and minigamePlayerSelectedOrder, with the 0x18F4 store as s8: one shared `li -1` like the target, but every register shifts (95.60, below 98.18). Reverted.
worked:
- Solo test written as `multiPlayerInd == 0 && _1A3C == 0`, with each else-if re-testing its own condition.
- Solo-branch statements computing bODRoundStartingNumPitches and pointsReqToWin_challenge before aIStrength[0].
- Random-pitch block emitted before the 9/1 block (if/else flipped).
- `_1900` as a `u8 _1900[4]` header array.
- Inside the solo branch, the 9-or-random pick re-tests `multiPlayerInd == 0 && _1A3C == 0`.
next: retype the region (see Open questions), then find a loop shape that keeps the register numbering. The retype alone gives 95.60.

## bOD_PrepareNextBatter
dead ends:
- if/else-if with the case 1 body first: 60.08 (test order right, block order wrong).
- if/else-if in source order: 84.47 (block order right, test order wrong).
- Swap `pre_PostMiniGameInd = 1` and the rosterID store: 93.18.
- All 120 orders of the five leading case 0 statements: the current order is best.
- Index forms `(&aIStrength[4])[turn]`, `(int)turn + 4`, `*(aIStrength + 4 + turn)`: no change. `(u8)(turn + 4)`: 96.42. `characterIndex[0x14]`: 98.03.
- g_Minigame stores in a static inline helper, rosterID as an inline helper, or MiniGameStruct *mg for every access (91.97): no gain.
worked:
- `switch` with case 0, case 1, then default, in that source order. The switch gives the `==1` test first and the right block order.
- `_125++` before `highLevelSimulationFlag[2] = 0` in case 0.
next: none. Marked exhausted.

## Open questions
- Retype blocker. The minigameControlStruct[2] model of 0x18CC..0x1903 is probably wrong. 0x18E0[4] looks like per-turn roster order, 0x18F0[4] is all 1s, and 0x18F4[4] are s8 slots. The target stores one `li -1` to 0x18F4+i, _18FC[i], _1900[i], minigameFielderIndex[i], minigamePlayerSelectedOrder and rosterID, so those lvalues are s8. Other TUs read 0x18F4 through (s8) casts, and runner.c:4877 and fielder.c:17551 use some of these uncast. Any retype needs every dependent TU checked.
- Width mismatches. minigameAICountDownTillAction is s16 at 0x1DD0 but accessed as one byte in fn_3_111C5C and the switcher. ai_wbThrowType_bbVertAngle is u8 at 0x1DCE but accessed as 2 bytes in bOD_BatterAI and fn_3_111C5C. Raw casts are used. Widening the u8 would overlap wallBallAISwitchVar at 0x1DCF.
- Enum-shaped with no enum: turnOverStatus (0 playing, 1 just ended, 2 fading); pointsTargetReachedInd (0/1 here, 2 in barrel_batter); starPitchType == 1; changeScene args 1, 3, 6; sound IDs 0x1BD and 0x1BE.
- Suspect names: bODPitchType reuses BARREL_BATTER_PITCH_NUM, which is not proven for this mode. bB_bombBarrelHitInd and bB_bombBarrelID hold yaw and pitch here.
- Unknown: lbl_3_common_bss_32220[8] == 4, _1DF4, and the 0x78 memset size of the AI block (no named struct yet).
- mw_version: 1.3.2r through 2.7 give the same object; 1.3 and 3.0a3 are far worse. Not the lever for any residual.
