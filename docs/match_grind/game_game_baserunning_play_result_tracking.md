# game/game/baserunning/play_result_tracking  (.text 100.00%, 8/8 functions matched)
Status: complete

## Open questions
- runnersTargetedWhileBatterForceable == 4 has no Ghidra name. update_... sets it when the targeted runner is safe, the batter is safe and unforced. On its next call, the same function records a fielder's-choice error.
