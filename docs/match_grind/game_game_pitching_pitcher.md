# game/game/pitching/pitcher  (.text 99.98%, 41/42 functions matched)
| function | status | pct | what is left (one line) |
|---|---|---|---|
| pitchSetPhysicsConstants | pending | 99.69 | Pure FPR permutation: 18.44/dz/veloZ/dy/x-quotient get f8/f11/f10/f6/f7, target f6/f10/f11/f7/f8 |

## pitchSetPhysicsConstants
worked:
- Loop moved into `static inline findFrameWhenUnhittable(f32 ballZ, f32 veloZ)`; with the loop inline in the function the scheduler never loads ballZ early (93.77 -> 99.17)
- dx, dy, dz locals assigned before the velocity.z store; the X/Y products read g_Pitcher.ballVelocity.z (gives dx*vz operand order)
- Store order velocity.z, moundZ, velocity.x, velocity.y, pitchZ, airResistance (velocity.z before pitchZ gives the target's conversion slots and addi constant loads)
- ballZ/veloZ main-function locals assigned right after the velocity.z store and passed to the helper (gives the fmr f11 copy) (99.17 -> 99.69)
dead ends (current code):
- every declaration order of ballZ, veloZ, dx, dy, dz: no change
- all orders of moundZ, velocity.x, velocity.y, pitchZ, airResistance after the velocity.z store: none better
- helper taking no parameters, or only ballZ or veloZ: 99.17; loop written inline with the same statement order: 85.66
- order of the dx/dy/dz/pc assignments and where velocity.z goes among them: no change
- older dead ends (statement orders without the helper, 1750+ random orders, literal forms) were all on the pre-helper code
next: try `f32 mound = 18.44f` style local for moundZ, a local for the velocity.z value, or a parameterised helper for the velocity block (shared shape with fn_3_70838); declaration sweeps inside the helper.

## Open questions
- Enum-shaped values with no enum: ChargePitchType, TypeOfPitch (2 = change-up), nonCaptainStarPitch.
- minigamePlayerSelectedOrder is u8 in include/game/UnknownHomes_Game.h; pitcher.c reads it through a local signed-lvalue macro. An s8 header field needs (u8) casts at 3 fielder.c sites.
- waitingForPitch uses raw offsets ((u8*)&g_Practice)[0x1EC] and hugeAnimStruct[0x2D46/0x2D52/0x2D5E]; no named fields exist for them.
- SetGameStatus, lastPlayStats, practice_startPitchAfter90Frames and pitcherAI_prePitchSetConstants are local externs in pitcher.c, because pitcher_ai.h conflicts on the aiPitchCurveDirection declaration.
- pitchInAirFunction (matched): the plate projection needed deltaX, deltaZ, deltaY and relX locals assigned in that order, with relX read after the deltas; a ballX local or inline deltas put the X product operands and the release X register in the wrong order.
- do{}while(0)+break stays in pitchInAirFunction and waitingForPitch_checkForPickoffs. The structured forms scored lower in both.
