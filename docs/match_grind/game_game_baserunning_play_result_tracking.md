# game/game/baserunning/play_result_tracking  (.text 100.00%, 8/8 functions matched)
Status: complete

## Open questions
- The value 4 of `runnersTargetedWhileBatterForceable` has no name. `update_runnersBeingTargetedWhileBatterCanBeForcedOut` sets it when the targeted runner is safe or has scored and the batter is safe and unforced. A later call can change `REACHED_BASE_TBD` to `REACHED_BASE_FIELDERS_CHOICE_ERROR`.
