# game/game/pitching/pitcher  (.text 99.70%, 41/42 functions matched)
| function | status | pct | what is left (one line) |
|---|---|---|---|
| pitchSetPhysicsConstants | pending | 94.18 | Register numbering on the veloZ/ballZ block; target reloads the 0x4330 bias constants per use |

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

## Open questions
- Enum-shaped values with no enum: ChargePitchType, TypeOfPitch (2 = change-up), nonCaptainStarPitch.
- minigamePlayerSelectedOrder is u8 in include/game/UnknownHomes_Game.h; pitcher.c reads it through a local signed-lvalue macro. An s8 header field needs (u8) casts at 3 fielder.c sites.
- waitingForPitch uses raw offsets ((u8*)&g_Practice)[0x1EC] and hugeAnimStruct[0x2D46/0x2D52/0x2D5E]; no named fields exist for them.
- SetGameStatus, lastPlayStats, practice_startPitchAfter90Frames and pitcherAI_prePitchSetConstants are local externs in pitcher.c, because pitcher_ai.h conflicts on the aiPitchCurveDirection declaration.
- pitchInAirFunction (matched): the plate projection needed deltaX, deltaZ, deltaY and relX locals assigned in that order, with relX read after the deltas; a ballX local or inline deltas put the X product operands and the release X register in the wrong order.
- do{}while(0)+break stays in pitchInAirFunction and waitingForPitch_checkForPickoffs. The structured forms scored lower in both.
