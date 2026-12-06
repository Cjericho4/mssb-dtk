# game/game/baserunning/play_result_tracking  (.text 99.25%, 4/8 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| runnerResultCd_bunt | exhausted | 99.36 | runner pointer and status byte swapped in r5/r6 |
| pickoff_infieldThrow_related | exhausted | 99.05 | target exits with `cmpwi 3; ble; blr` for >3; ours emits `bgtlr` |
| update_runnersBeingTargetedWhileBatterCanBeForcedOut | pending | 99.12 | one extra `b` in the >= 100 chain; scratch-register differences |
| postPlayTrackStats | pending | 98.77 | stat bump addressing (lbzu vs displacement); result-history load/store interleave; score-copy prologue; g_Scores.Inning lwzu |

## runnerResultCd_bunt
dead ends:
- Declaration order (runner last, runner middle, i first, nForced first): 98.81 to 99.36, reverted.
- `advanced = 0` after the count setup: 99.26, reverted.
- Main loop as i-up or as `while (i--)`: no change.
worked:
- Loop reads runner[1].field off a g_Runners base pointer.
- `runner = &g_Runners[1]` set before the forced count.
- Forced count as `for (i = 0; i < 3; i++) if (runner[i].forceOutCd != 0) nForced++`.

## pickoff_infieldThrow_related
dead ends:
- `target >= 0 && target <= 3` wrap: 98.02, reverted.
- `if (late)` moved outside the range block: 94.91, reverted.
- `locationThrownTo >= 0 && target <= 3` wrap, or `else if (target <= 3)`: no change.
worked:
- g_FieldingLogic.x127_pickoff_0 retyped s8 (the target stores li -1).
- Rest of the body wrapped in `if (target <= 3) { ... }`: 99.05.

## update_runnersBeingTargetedWhileBatterCanBeForcedOut
dead ends:
- Nested-if form of the tens branch: compile error under C89 declaration order. Not pursued.
worked:
- `targeted` declared before the flag, a forced-runner loop over i = 1..3 indexing runnerForcedCd[i - 1], and `% 10` computed inside the second out check. Together: 98.85.
- Status bytes assigned in the out checks and reused in the hundreds and tens branches: 99.12.
next: the extra `b` in the >= 100 chain. The log has no lead for it.

## postPlayTrackStats
dead ends:
- Saturating increments through an inline `incrementStat(u8*)`: no change. The `*stat += 1`, `*stat = *stat + 1` and `stat[0]++` spellings: no change.
- Replacing `goto updatePositions` with a pickoffPlay flag: 89.90, reverted. The same flag defaulting to TRUE and cleared on the other paths: 89.20, reverted. The goto stays. The target reaches the shared stats tail with one jump from the pickoff branch, and both structured forms add a flag test. (Log scale.)
worked:
- Split Static_Stats_Tables into the PitcherStats_P1_P2, BatterStats_P1_P2 and StatsScreenScores symbols.
next: the target bumps each stat with `lbzu off(ptr)`, then reloads `lbz 0(ptr)`. Ours computes the pointer and loads with a displacement. Try the stat pointer as `(u8*)&BatterStats_P1_P2[t][r] + offsetof(...)`, or a StatisticsBatter* row pointer.

## Open questions
- runnersTargetedWhileBatterForceable == 4 has no Ghidra name. update_... sets it when the targeted runner is safe, the batter is safe and unforced. postPlayTrackStats then records a fielder's-choice error.
- liveBallBcOfPickoffOrStealCd values 3 and 4 have no enumerators. runner.c tests 3 and 4. This file skips 4.
