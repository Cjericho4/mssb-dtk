# game/game/minigame/wall_ball  (.text 100.00%, 29/29 functions matched)

Status: complete

## Open questions
- AI state values 0-9 for `wallBallAISwitchVar` and throw types 0-3 (perfect, overcharge, charge, curveBall) are used as raw numbers. The log only has Ghidra's names for them. Check whether an enum exists before adding one.
- Wall state byte `_28` takes 0, 3 (standing) and 4 (broken) as raw numbers; no enum exists.
- `callSfx(0x2E1)` / `callSfx(0x2F4)`: no SFX enum exists.
- The special wall positions at 0x1A7C and 0x1A7D behave as an array. The shared header still exposes two scalars. Check the other consumers before adding an array view.
- Struct byte 0x2B (`pad` in `WallBallWallStruct`) has no observed access in this file. Field names in that struct are working names, not confirmed.
