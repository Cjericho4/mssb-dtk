# game/game/pitching/pitcher  (.text 99.99%, 41/42 functions matched)
| function | status | pct | what is left (one line) |
|---|---|---|---|
| pitchSetPhysicsConstants | pending | 99.85 | FPR swap only: dz gets f11 and the loop veloZ copy f10, target f10/f11 |

## pitchSetPhysicsConstants
worked:
- Loop moved into `static inline findFrameWhenUnhittable(f32 ballZ, f32 veloZ)`; with the loop inline in the function the scheduler never loads ballZ early (93.77 -> 99.17)
- dx, dy, dz locals assigned before the velocity.z store
- ballZ/veloZ main-function locals assigned right after the velocity.z store and passed to the helper (gives the fmr copy) (99.17 -> 99.69)
- X/Y products read the veloZ local, and the moundZ store follows them (statement order velocity.z, ballZ, veloZ, velocity.x, velocity.y, moundZ, pitchZ, airResistance): the 18.44 literal is created after the Y quotient and gets f6, and veloZ stays a separate copy (99.69 -> 99.85)
dead ends (current code, products reading veloZ, moundZ after velocity.y):
- every order of dx/dy/dz/velocity.z/ballZ/veloZ ahead of the products (420 orders, also with ballZ passed as an expression): none better
- dz = ballZ - frontOfPlateZ in any order (180): 85.7 at best; dz as an inline expression in one or both quotients: 99.85 / 88.5
- declaration order at function scope (720): only the relative order of veloZ, dx, dy matters; veloZ, dx, dy is best; dz/ballZ/pc order no effect
- dx/dy/dz (or all five locals) declared in an inner block, every declaration order: none better
- helper forms: parameters swapped, only ballZ, only veloZ, none (helper reads both; every helper declaration order), local copy of the parameter, newVelo at helper scope, compound ops, `!pitchInAirInd`, `for (; ...)`, swapped air-resistance product, and pairs of these: all 99.85
- loop written inline in the function (with or without its own block): 85.99
- velocity block (dx..velocity.y) as its own static inline, with moundZ inside, before or after: 94.9-95.0
- frame declared u16/s16/u8/u32: 76-86
- pragma probes (opt_propagation, opt_lifetimes, opt_dead_assignments, opt_strength_reduction, opt_loop_invariants, opt_unroll_loops, scheduling, peephole, register_coloring, optimization_level 3) leave the swap in place, so no pragma fixes it
- decomp-permuter, 5 minutes at -j 4: nothing below the base score
dead ends (old code, products reading g_Pitcher.ballVelocity.z):
- every order of ballZ, veloZ, moundZ, pitchZ (moundZ or 18.44f literal), airResistance, velocity.x/y after the velocity.z store (3780 orders), and the same combined with each helper-argument form (360): none above 99.69
- operand swaps in the X/Y products, `-dx * vz / dz`, `-g / k` forms of velocity.z, `veloZ = velocity.z = ...` chain, veloZ as the stored expression: none better
next: the only colouring knob found is the relative declaration order of veloZ, dx, dy; dz's colour never moved. Untested: a long permuter run (`python3 permuter.py -j 4 --best-only --stop-on-zero ../mssb-dtk/build/.match_grind/permuter/pitchSetPhysicsConstants`, after setup.py with findFrameWhenUnhittable), and a twin of this helper's loop in another file.

## Open questions
- Enum-shaped values with no enum: ChargePitchType, TypeOfPitch (2 = change-up), nonCaptainStarPitch.
- minigamePlayerSelectedOrder is u8 in include/game/UnknownHomes_Game.h; pitcher.c reads it through a local signed-lvalue macro. An s8 header field needs (u8) casts at 3 fielder.c sites.
- waitingForPitch uses raw offsets ((u8*)&g_Practice)[0x1EC] and hugeAnimStruct[0x2D46/0x2D52/0x2D5E]; no named fields exist for them.
- SetGameStatus, lastPlayStats, practice_startPitchAfter90Frames and pitcherAI_prePitchSetConstants are local externs in pitcher.c, because pitcher_ai.h conflicts on the aiPitchCurveDirection declaration.
- pitchInAirFunction (matched): the plate projection needed deltaX, deltaZ, deltaY and relX locals assigned in that order, with relX read after the deltas; a ballX local or inline deltas put the X product operands and the release X register in the wrong order.
- do{}while(0)+break stays in pitchInAirFunction and waitingForPitch_checkForPickoffs. The structured forms scored lower in both.
