# game/game/ball/ball_physics  (.text 99.62%, 40/44 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| estimateAndSetFutureCoords | exhausted | 95.94 | only callee-saved numbering differs: target puts the u8 flags notMoving and secondPass in r31 and r30, above mode |
| classifyHitTrajectoryOrHitAnimRelated | exhausted | 99.88 | r7/r8 and r4/r6 register swaps around horizDelta |
| ballCollisionLogic | exhausted | 99.69 | target materializes the 0.005f address (addi then lfs, 4 bytes more); not reproduced |
| handleBallBounceAndRoll | exhausted | 99.93 | angleOffset lands in r6 instead of r0 |

## estimateAndSetFutureCoords

dead ends:
- 62 declaration, initialization and loop-form variants: all tie or lose
- int/s32 and u32/unsigned int type toggles on the remaining functions: tied or worse

worked:
- First-pass distance from VEC_LENGTH_XZ(&futureCoordsAndDist[0].pos), so the just-stored field is re-read
- u8 flags declared first, then initialized by statements after the declarations

next: f32 versus double for the x and z locals (a phase-1 lead). The log does not record this as tried.

## classifyHitTrajectoryOrHitAnimRelated

dead ends:
- Structured forms of the do/while(0) (flattened condition, flag, inline BOOL helper): 97 to 98.6. The do/while(0) stays.
- ABS placement, _13 member placement, horizDelta type: no gain

next: none. The log marks this exhausted.

## ballCollisionLogic

dead ends:
- Three identical velocity-scale blocks as a static inline helper: 97.6. The duplicated blocks match better.
- extern lbl_3_rodata_5A0 for the 0.005f constant: no change to the report
- Operand order, locals, externs and statement order for the 0.005f address: none reproduced the target's address load

worked:
- offset = 0.005f + groundYForBounces as a local, with the AtBat lines written as y, x, z
- The six relatedToGroundRuleDouble copies use the static inline helper deadBallGroundRuleDouble, which writes deadballLastLoc before deadBallReason

next: none untried in the log. The residual is the 0.005f address load.

## handleBallBounceAndRoll

dead ends:
- ballTravelAngle + angleOffset operand swap, dropping the angleOffset local, and an s16 local for the angle: all worse
- speed from manual dx/dy/dz terms: 98.05
- About 30 other variants tie or lose

worked:
- speed = VEC_DISTANCE(&pastCoordinates[1], &pastCoordinates[0])

next: none. The log marks this exhausted.

## Open questions
- include/game/ball/foul_detection.h declares foul_checkIfFoul, foul_isBallWithin3mFair and foul_ifBallConsideredPastTheBases as void(void). They take (f32 x, f32 z) and return int or BOOL. ball_physics.c and fielder.c each carry local externs for them. Fix the header and remove the copies.
- include/game/ball/m_sound.h declares animateThrownBall as void(void). It really takes (int, f32, f32, f32). ball_physics.c has a local extern.
- star_swing_peach_daisy.h declares peachDaisyStarSwingRelated as void. ball_physics.c has a local extern.
- FrameCountOfEntireGame (.data 0x228, u32) has no declaration anywhere in the tree.
- fieldingStartingCoords_regular is file-local to fielder.c and needs a shared header.
- ballBounceConstants (.data 0x4388, 7 stadiums of 0x14 bytes) has no header declaration. Field layout: +0x00 y1stBounceSpeedKept, +0x04 yOtherBouncesSpeedKept, +0x08 x1stBounceSpeedKept, +0x0C xOtherBouncesSpeedKept, +0x10 rollingSpeedKept. lbl_3_data_4414 is one row of the same type.
- g_RunningLogic needs a u8 _13 member, currently padding, for classifyHitTrajectoryOrHitAnimRelated.
- Most remaining residuals come from anonymous @NNN versus lbl_3_rodata_XXXX pool names, not from instructions.
