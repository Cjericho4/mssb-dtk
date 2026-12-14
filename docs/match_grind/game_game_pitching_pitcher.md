# game/game/pitching/pitcher  (.text 99.69%, 40/42 functions matched)
| function | status | pct | what is left (one line) |
|---|---|---|---|
| pitchSetPhysicsConstants | pending | 94.18 | Register numbering on the veloZ/ballZ block; target reloads the 0x4330 bias constants per use |
| pitchInAirFunction | pending | 99.95 | The plate projection exchanges f1 and f3 and reverses the X product. |

## pitchSetPhysicsConstants
dead ends:
- Straight port 70.8; veloZ/ballZ/dz locals 73.8; re-reading ballVelocity.z as a readback 72.7
- Statement-order hill-climbs: best 90.68 (DABCFGEIJHKL); E-before-G 88.54; shared inline helper with fn_3_70838 86.56
- Int literals, named constants (18.44/100/0.001, all 8 combos): no effect
worked:
- horizontalGlobalParabolicVelo = pc[6] after the vertical midpoint calc, bulletBallConstants[bi+n] indexed separately (70.8 -> 81.18)
- minigamePlayerSelectedOrder read as an s8 lvalue via MINIGAME_SELECTED_ORDER (88.27 -> 89.01)
- Use the constant row directly and load ballZ before the X and Y velocity stores (93.77%).
dead ends (current code):
- 1750 random legal orders of the nine pre-loop statements, with and without ballZ in the X/Y denominators: none above the current order (best 92.68)
- orders that follow the target's store order (velo.z, moundZ, pitchZ, velo.x, velo.y, airRes), 291 builds: best 89.01; velocity before pitchZ gives the target's conversion slots (pitchSpeed 0x8, 100-pc[4] 0x10) but scores 87.9
- ballZ after the X/Y stores keeps the fmr (91.27); ballZ first removes it but 85.3
- velo.z written first in the X/Y products: identical code (MWCC canonicalises); veloZ local in the products 86-88; dz local 82-85
next: target multiplies (diff * velo.z readback) where ours has (readback * diff), and loads ballZ straight into the loop variable (no fmr); find what makes the readback vreg rank after the deltas, e.g. a different producer of the frsp.

## pitchInAirFunction
worked:
- Use a pointer to the batter Z coordinate for both the straight estimate and the curve estimate.
- Y-parabola block as `static inline updatePitchYParabola()`, shared with fn_3_70B94 (fixes the t/sinA/cosA stack slots)
- Wall-ball order vel.y, pos.x, pos.z, pos.y; AtBat copy x, y, z; air-resistance vel.z first, then -= for x and y
- Ground bounce `AtBat.y = ground; pos.y = ground; vel.y = -(AtBat.y - past.y)` (98.64 -> 99.74)
- Egg n==2 midpoint statement before t = (f32)frames (-> 97.62); Waluigi f32 sinVal local (-> 96.99)
dead ends:
- Call to fn_3_70B94 in place of the inline y-parabola: 82.70 (MWCC does not inline it)
- Inline block without the loop-shape fix, estimateX auto-inlined: 87.36 (superseded)
- f64 ground 97.57; f64 speed 97.23; X/Y swap in pitchLinearInterpolate 97.59
- Early exit as flag 99.50 or split-if 99.44: the do{}while(0)+break form scores higher
- Linear-interpolation register order: 48 combinations, no gain
- Normalize the bounce Z and X components before scaling. Load deltaY, ballX and deltaPlateZ in that order before the projection (99.94%).
- Reusing the X and Z deltas across the projection products leaves at least eight register or ordering differences.
next: Check whether the release Z operand can stay in f3 through both subtractions. Both coordinates add release X in retail.

## Open questions
- Enum-shaped values with no enum: ChargePitchType, TypeOfPitch (2 = change-up), nonCaptainStarPitch.
- minigamePlayerSelectedOrder is u8 in include/game/UnknownHomes_Game.h; pitcher.c reads it through a local signed-lvalue macro. An s8 header field needs (u8) casts at 3 fielder.c sites.
- waitingForPitch uses raw offsets ((u8*)&g_Practice)[0x1EC] and hugeAnimStruct[0x2D46/0x2D52/0x2D5E]; no named fields exist for them.
- SetGameStatus, lastPlayStats, practice_startPitchAfter90Frames and pitcherAI_prePitchSetConstants are local externs in pitcher.c, because pitcher_ai.h conflicts on the aiPitchCurveDirection declaration.
- do{}while(0)+break stays in pitchInAirFunction and waitingForPitch_checkForPickoffs. The structured forms scored lower in both.
