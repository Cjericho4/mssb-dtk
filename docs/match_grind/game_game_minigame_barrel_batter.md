# game/game/minigame/barrel_batter  (.text 99.66%, 31/39 functions matched)
readability pass pending: not recorded per function; check each 100% function before relying on it

| function | status | pct | what is left (one line) |
|---|---|---|---|
| bB_LoadGame | pending | 98.98 | one load (soloMinigameDifficulty) is scheduled after the table address |
| bB_AtBat | pending | 98.14 | target keeps &g_Minigame in r25 across calls; ours reloads it |
| barrelBatterLiveBallSubFun | pending | 99.14 | state-check address hoist, shared with fn_3_12EB10 |
| fn_3_12FFD4 | pending | 98.32 | same shared state-check hoist as fn_3_12EB10 |
| bB_checkIfBarrelHitAndCalculateScore | pending | 98.88 | flags-clear zero: target reuses the counter's li 0, ours loads a separate zero |
| fn_3_12EB10 | pending | 99.32 | state-check hoist: ours has one extra addi |
| bB_scoreEachBarrelChoice | pending | 99.04 | no notes logged yet |
| bB_AI_setSwingVariables | pending | 99.94 | no notes logged yet |

## bB_LoadGame
dead ends:
- Loop over the four player groups (72.27). `[0][mode*5+diff]` indexing, a constant table, a row-pointer local and `*(row + diff)` gave no gain.
worked:
- Guard as `if (_125 == TRANSITION_CALCULATION_TYPE_0) { body } else { SetGameStatus(GAME_STATUS_GAME_START_MOVIE); }`.
- `lbl_3_data_2127C` declared `u8 [8][5]`, indexed `[mode][soloMinigameDifficulty]`, value read through an `s8` local.
- The -1 sentinels are stored through s8 casts of the minigame fields.
next: move the soloMinigameDifficulty read ahead of the table address. No variant that moves this read is logged.

## bB_AtBat
dead ends:
- `for` loop over isAIControlled with an s8, char or int counter: the compiler unrolls it (94.93). `[i++]` indexing (94.45).
- Pointer walk instead of base indexing (96.73, below 97.08).
- Tail as a call to bobombDerbyRelated(): not inlined (65.13).
worked:
- Two separate top-level `if (turnOverStatus == 0)` blocks. The target re-tests the flag instead of falling through.
- AI clear as `s8 i; i = 0; do { isAIControlled[i] = 0; i++; } while (i < 4);`.
- Tail is an inline copy of the bobombDerbyRelated else body, with `turnOverStatus = 2;` before `CountdownUntilFade = lbl_3_data_217A4[0];`.
next: copy the bobomb_derby fix (see Open questions): a `MiniGameStruct *mg = &g_Minigame;` local, and the AI clear moved into a static inline helper. Not tried on this file.

## barrelBatterLiveBallSubFun
dead ends:
- Same residual dead ends as fn_3_12EB10 (see there).
worked:
- Expiry body is `if (fn_3_12ED80()) fn_3_12FFD4();`. fn_3_12ED80 returns `E(u8, BOOL)` and the caller tests it directly.
- `turnOverStatus = 2;` before `CountdownUntilFade` is set.
- Bomb-hit and pitches-remaining-is-zero blocks are nested inside the `framesSinceHit >= threshold` block.
next: follows fn_3_12EB10 once its state-check hoist is fixed.

## fn_3_12FFD4
dead ends:
- `fn_3_12EB10();` before the `bombBarrelID = -1` store: 94.06.
- Ternary for the SetGameStatus choice (95.36). The if/else form scored 98.12.
worked:
- `bombBarrelID = -1; fn_3_12EB10();`, then an if/else on `pointsTargetReachedInd` for TRANSITION or DEFAULT.
next: the shared state-check hoist residual (see fn_3_12EB10).

## bB_checkIfBarrelHitAndCalculateScore
dead ends:
- Flags-clear counter as u8 (86.65), u16, s8/s16 (89.75) or u32 (76.06). s32 is the width that matches.
- `ARRAY_COUNT` from mssbTypes.h as the loop bound: 83.61. The macro divides by the element value, so do not use it.
- Counter as `0L`, `(s32)0` or `0U`; flag element types int, s32, u32 or BOOL; a separate s32 index. No gain.
worked:
- Full rewrite from the asm: early-return guards first; contact gate as a two-sided range test on `contactType`.
- Row search as `for (row = 0; row < 3; row++) if (y < base[row].y + c) break;`. Column search as `for (col = 0; col < 15; col += 3)` with the same break form.
- hitBarrelID stored before the flags-clear loop; barrelID re-read from the s8 field.
- `s32 counter;` declared first.
- Points as an if/else on `hits <= 1`.
- `barrelBatterChargeMeter += barrelsHit - 1;`. The x gate is written as `!(x < base.x - c)`.
- bB_connectingBarrels takes an `int` delay (the target passes it without extsh).
next: the target stores the flags' zero from the counter's own `li r4,0`, and ours makes a separate `li r0,0`. No variant for this is logged.

## fn_3_12EB10
dead ends:
- Rotated loop with `while (state == BLOWN_UP)` after the position loop: 67.96.
- `while (TRUE) { if (...) break; ... }`: 73.86.
- Shift helper taking src/dst pointers (64.9), `src[-1]` pointer form (67.44), per-field `bB_getBarrel()` in the helper (52.31).
- Cleanup as `for (i = 2; i < 15; i += 3)`: 87.49. Local pointer for the cleanup: 95.44.
- Residual tries, no gain: volatile load, barrel pointer local, raw byte address, extra `||` in the check, `getBarrel()` in the check, `!(state == x)`, `(int)` cast, `[pos + row*3]`, index local.
worked:
- Shift as `static inline void bB_shiftBarrelDown(int i)`: copies the fields of barrels[i] into barrels[i-1], then sets barrels[i].barrelState to EMPTY. Called as `bB_shiftBarrelDown(row*3 + k)`.
- Re-check loop as `for (;;) { if (state != BLOWN_UP) break; shift; }`.
- Cleanup as `for (row = 0; row < 5; row++)` over `bB_getBarrel(row*3+2)`, with `u8 *state = &bB_getBarrel(row*3+2)->barrelState;`.
- `bB_getBarrel(int)` is a static inline returning `&g_Minigame.barrels[i]`.
next: the target hoists `g + off` and loads the state field at +0x890 from it. Ours folds 0x890 into the hoisted base, which costs one extra addi and shifts every register. No untried lead is logged.

## Open questions
- `g_UnkSimulation_31AC0` (.bss, size 0xC): only bytes 5 and 6 are evidenced (`_05`, `_06`). The rest is padding.
- `minigamePoints_current_Latest[4]` (s32 in UnknownHomes_Game.h): zeroed with two `sth` stores per element, so each element may be a packed `{s16 current; s16 latest;}`. Not retyped. bB_LoadGame uses raw casts. The bytes at 0x18F0-0x18F7 also conflict with MiniGameControlStruct[1].
- MiniGameStruct 0x1DF4: the asm stores 2 bytes (`sth`). The header declares `_1DF4` as u8 and `bODPitchType` at 0x1DF5. Last logged state: the two disagree, not resolved in this log.
- `lbl_3_data_21770`: [0] (Y offset when a barrel drops) and [1] (rise per frame) are known. Ghidra names for [3] (const_4_5_barrelHeight), [4] (const_0_2_bounceInitialVelo) and [5] (const_0_1_bounceVeloAdj) are not applied. [2] is unknown.
- `lbl_3_data_21788`: only the +4 `bombBarrelThreshold` field is read. Offset 0 (4 bytes) is unknown and left as `u8 _00[4]`.
- `lbl_3_data_217A4[5]` and `lbl_3_common_bss_37400[0x20]` are read by raw index. No struct found.
- `GAME_STATUS_MINIGAME_NEW_ROUND` (0x19) is marked `// unsure` in the enum. Used as is.
- `turnOverStatus` and `barrelBatter_scoreCalculatedInd` are set to literal 0. No enum exists.
- `callSfx` in include/game/sound/m_sound.h is declared `void callSfx(void)`, but every call site passes an int. This file uses a local `callSfx(int)` extern. The m_sound.c definition is still a stub.
- `fn_8004C108(VecXYZ *, BOOL)` and `SetGameStatus(GAME_STATUS)` have local externs only. No shared header declares them.
- fn_3_12FAC4, fn_3_12F9D4, fn_3_12F28C, fn_3_1307D0 and fn_3_1312D4 have no `bl` anywhere in this TU. Their callers are outside it.
