# game/game/match_setup/match_flow  (.text 99.79%, 28/30 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| newPitch | exhausted | 99.00 | GPR numbering shifted by one in the g_Scores block: base r7 vs r8, and li 999 in r8 vs r3 |
| processScoreChanges | exhausted | 98.07 | target reloads g_BallsStrikesOuts.outs for `outs + runnersOut >= 3`. Ours reuses the earlier load: one instruction and one fewer saved register |

## newPitch
dead ends:
- s32 difference: same. Difference computed just before the clamp: 99.06, registers still shifted, not kept.
next: none logged.

## processScoreChanges
dead ends:
- Operand order, `+=`, `> 2`, or an (s32) cast: same. A (u32) cast: 97.9.
- `if (outs < 3) {...} else {...}` inverted: 95.9. `runnersOut += outs` inside a block: 98.05.
next: none logged. The target's second read of g_BallsStrikesOuts.outs is the thing to match.

## Open questions
- Same pattern as startChallengeModeMatch in game/game/match_setup/match_end: the target does not reuse an available global value or address in a later conditional block.
