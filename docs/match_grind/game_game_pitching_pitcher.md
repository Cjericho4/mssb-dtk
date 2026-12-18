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
- moundZ store moved to any other point: 98.1-98.3 or worse; pitchZ with the 18.44f literal: no change
- dz, dx or dy as an inline expression instead of a local: 85.9 / 95.3 / 99.64; ballZ in the denominator: 85.7
- operand swaps in the X/Y products, `-dx * vz / dz`, `-g / k` forms of velocity.z, parenthesised (100 - pc[4]) / 100.0f: none better
- inside the helper: compound `*=`/`+=`, newVelo at function scope, split air-resistance product, `!pitchInAirInd`: no change
- ballZ/veloZ in an inner block 97.87; veloZ passed as the readback expression 98.19; ballZ passed as the expression: same 99.69
- match_sweep on the new code: no change
pragmas (modding-priority exception; none raises the score, none committed):
- No change (99.69): opt_propagation, opt_dead_assignments, opt_lifetimes, opt_strength_reduction, global_optimizer, peephole, register_coloring, opt_unroll_loops, opt_dead_code off; scheduling 750; optimization_level 3; propagation+dead_assignments; lifetimes+propagation.
- Worse: opt_common_subs off 80.50, opt_loop_invariants off 98.44, scheduling off 44.86, optimization_level 1/2 21.50/82.08, optimize_for_size on 97.53, fp_contract off 99.24.
- With none/propagation/dead_assignments/lifetimes/common_subs: X/Y velocities through dx/dy temporaries 99.69 (98.20 with lifetimes off); veloZ computed first and stored 87.90; ballZ read before dz 85.65; X/Y products using veloZ 99.69.
- Loop helper frame as s32 99.69, u16 85.72, s16 84.15; velocity X/Y as a static inline helper (like eggPitch_setNextBounce) 99.69. All with none/propagation/lifetimes off.
next: the permutation is in colouring, not order. Untested: velocity block as its own static inline (fn_3_70838 has the same dx/dy/dz shape), and the loop helper declared with s32/u16 frame or returning the frame instead of storing it.

## Open questions
- Enum-shaped values with no enum: ChargePitchType, TypeOfPitch (2 = change-up), nonCaptainStarPitch.
- minigamePlayerSelectedOrder is u8 in include/game/UnknownHomes_Game.h; pitcher.c reads it through a local signed-lvalue macro. An s8 header field needs (u8) casts at 3 fielder.c sites.
- waitingForPitch uses raw offsets ((u8*)&g_Practice)[0x1EC] and hugeAnimStruct[0x2D46/0x2D52/0x2D5E]; no named fields exist for them.
- SetGameStatus, lastPlayStats, practice_startPitchAfter90Frames and pitcherAI_prePitchSetConstants are local externs in pitcher.c, because pitcher_ai.h conflicts on the aiPitchCurveDirection declaration.
- pitchInAirFunction (matched): the plate projection needed deltaX, deltaZ, deltaY and relX locals assigned in that order, with relX read after the deltas; a ballX local or inline deltas put the X product operands and the release X register in the wrong order.
- do{}while(0)+break stays in pitchInAirFunction and waitingForPitch_checkForPickoffs. The structured forms scored lower in both.
