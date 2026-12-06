# game/game/pitching/pitcher  (.text 99.44%, 37/42 functions matched)
| function | status | pct | what is left (one line) |
|---|---|---|---|
| pitchSetPhysicsConstants | pending | 91.12 | Register numbering on the veloZ/ballZ block; target reloads the 0x4330 bias constants per use |
| estimateXAndFrameAtBatterZ | pending | 93.94 | FPR numbering: target keeps invariants in f10-f12, ours in f2-f4 |
| adjustPitchCurveSpeedCursedBall | pending | 99.80 | r6/r7 register swap; operand order of the final fmuls |
| pitchInAirFunction | pending | 99.84 | Linear-interpolation register order; FP renumbering (ground f7/speed f6 in target) |
| endAtBatNonHit | pending | 99.91 | mercyThreshold r5/r6 swap |

## pitchSetPhysicsConstants
dead ends:
- Straight port 70.8; veloZ/ballZ/dz locals 73.8; re-reading ballVelocity.z as a readback 72.7
- Statement-order hill-climbs: best 90.68 (DABCFGEIJHKL); E-before-G 88.54; shared inline helper with fn_3_70838 86.56
- Int literals, named constants (18.44/100/0.001, all 8 combos): no effect
worked:
- horizontalGlobalParabolicVelo = pc[6] after the vertical midpoint calc, bulletBallConstants[bi+n] indexed separately (70.8 -> 81.18)
- minigamePlayerSelectedOrder read as an s8 lvalue via MINIGAME_SELECTED_ORDER (88.27 -> 89.01)
next: none logged; the open part is the per-use 0x4330 reload.

## estimateXAndFrameAtBatterZ
worked:
- ballVelocity.y in the air-resistance and deceleration updates; loop tested as !(posZ < z); posZ loaded before the early return (70.19 -> 85.50)
- posZ and posX declared before velX/velY/velZ; final expression split into a temp to avoid fmadds (-> 88.75)
- pitchCurveVeloV1 kept as local `curve` before the early return (-> 93.56)
- Loop written as for (;;) with break so MWCC stops auto-inlining it (score not logged)
dead ends:
- Loop invariants cached in locals up front: 82.69; assigned after the early return: 93.56 (no change)
- do/while loop form: MWCC auto-inlines it; while (!(posZ < z)): 92.02
- VecXYZ struct copies: 17.27
- 72-combination statement-order grid, declaration orders, init styles: identical FPR numbering
next: none logged that is untried; the FPR numbering gap is unresolved.

## adjustPitchCurveSpeedCursedBall
worked:
- ChargePitchType != 0 (slider) branch ahead of the == 0 branch (92.69 -> 99.13)
- pitchSpeed store before the three calced_* = 100 stores (97.69 -> 97.86)
- (maxPitchCharge - pitchChargeUp) with `static const f32 maxPitchCharge = 1.0f` (97.86 -> 99.80)
dead ends:
- Operand-order rewrites of the charge product: no gain
- `f32 remaining = 1.0f - pitchChargeUp` local: 95.12
next: none logged; residual is the r6/r7 swap and the final fmuls order.

## pitchInAirFunction
worked:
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
next: none logged; residual is the t stack slot (0x18 in target, 0x20 in ours) and FP renumbering.

## endAtBatNonHit
worked:
- `!chainBroken` tested first; `-= 1` on framesSinceAtBatEnded (95.09 -> 98.39)
- Strikeout arm calls fn_3_73850(); walk arm uses a static inline copy of fn_3_7372C's body (-> 99.91)
dead ends:
- resetCounter() call, pitcherAITransitionFromPrePitchToWindup() call, int j at block top: no change (99.15)
- fn_3_73850() plus handleHPBORRunnerAdvance() or fn_3_7372C() as plain calls: not inlined by MWCC (83.23)
- Making the two standalone twins wrap advanceForcedRunners(): 96.16
- `inline` on a global function drops its standalone symbol (rejected)
- mercyThreshold nest, reorder and operand-order forms: no change
next: none logged; residual is the mercyThreshold r5/r6 swap.

## Open questions
- report.json has pitchSetPhysicsConstants at 91.12, above the best logged value (90.68 was not kept, 89.01 was kept). The change behind 91.12 is not logged.
- Enum-shaped values with no enum: strikeOutOrWalk (1 strikeout, 2 walk, 3 HBP), ChargePitchType, TypeOfPitch (2 = change-up), nonCaptainStarPitch.
- minigamePlayerSelectedOrder is u8 in include/game/UnknownHomes_Game.h; pitcher.c reads it through a local signed-lvalue macro. An s8 header field needs (u8) casts at 3 fielder.c sites.
- waitingForPitch uses raw offsets ((u8*)&g_Practice)[0x1EC] and hugeAnimStruct[0x2D46/0x2D52/0x2D5E]; no named fields exist for them.
- SetGameStatus, lastPlayStats, practice_startPitchAfter90Frames and pitcherAI_prePitchSetConstants are local externs in pitcher.c, because pitcher_ai.h conflicts on the aiPitchCurveDirection declaration.
- do{}while(0)+break stays in pitchInAirFunction and waitingForPitch_checkForPickoffs. The structured forms scored lower in both.
