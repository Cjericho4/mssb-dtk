# game/game/minigame/wall_ball  (.text 99.65%, 28/29 functions matched)
readability pass pending: wallBallUpdateWallWobble, wallBallBounceBallOffWall, wallBallCompareWalls, wallBallHandleWallHit

| function | status | pct | what is left (one line) |
|---|---|---|---|
| wallBallInitializeValues | pending | 96.08 | No attempts recorded in the log. |

## Open questions
- AI state values 0-9 for `wallBallAISwitchVar` and throw types 0-3 (perfect, overcharge, charge, curveBall) are used as raw numbers. The log only has Ghidra's names for them. Check whether an enum exists before adding one.
- Struct byte 0x2B (`pad` in `WallBallWallStruct`) has no observed access in this file. Field names in that struct are working names, not confirmed.
- Log name `wallBallSomething2` is not in report.json. It is taken to be `wallBallHandleWallHit` (0x113F14), inferred from the log's description.
- The log records no readability pass for the other 22 functions at 100%. Their status is unknown.
