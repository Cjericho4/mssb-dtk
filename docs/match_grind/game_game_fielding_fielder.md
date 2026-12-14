# game/game/fielding/fielder  (.text 99.92%, 219/225 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| fielding_setStartingCoordinates | exhausted | 99.87 | r6/r7 swap in holdRunners stride |
| setFielderCatchStrategy_calcFramesToGetToDropSpot | exhausted | 99.30 | scratch FPRs in fielderSqrt expansions |
| updateSomeAutoMovementAssignments | pending | 98.18 | best init chain; block-3 assigned[4] reload |
| selectFieldersForShallowPopUp | pending | 99.07 | else-branch g_Fielders base coloured r3 (target r6), shifts g_Ball/t2/t4 |
| ballThrownToEmptyBaseCatchAttempt | pending | 98.85 | callee-saved rotation: fielder not kept in r28 across the inlined initCatchAnimationState |
| wallJumpInitialization | pending | 98.63 | fielder/idx*4 reg swap; unroll of search loop |

## fielding_setStartingCoordinates
dead ends:
- holdRunnersSlot forms: 2-(x!=0) 90.20; (x!=0)?1:2 89.30; 2-(x<1) 94.19
- holdRow pointer 96.14 (88.36 hoisted); int holdRow index 94.26
- flattened VecXZ[12] with manual index: 86.36
worked:
- drop const from six extern coordinate tables: 90.60 -> 99.05
- explicit if (pitchTotalTimeCounter <= 0) slot=1; else slot=2: 99.87
- fielderIndex 2/4 runner check as one || of && terms
next: r6/r7 swap of mulli row stride vs slwi column stride (4 rows).

## setFielderCatchStrategy_calcFramesToGetToDropSpot
dead ends:
- threshold recomputed per iteration: 80.56; bestHeight from pos.y: 81.78
- FMA defusion at second inner loop site: 81.63 (reverted)
worked:
- REAL BUG: framesToGetToBallLandingSpot = frame (dropped + framesSinceHit)
- frame step decode fix (step switch was dead); closeEnough as one ||: 82.74 -> 89.98
- re-read lx/lz and fielder->pos at each use: 80.16 vs cached (older)
next: dump scratch FPRs inside each fielderSqrt expansion; f30/f31 spill (0x60 vs 0x50 frame).

## updateSomeAutoMovementAssignments
dead ends:
- shared release block behind a farEnough flag: 67.78
- best init chain li/mr: no change; static inline assignMoundCoverFielder: 97.06
- code as u8 local in loop 2: 95.31
worked:
- release block duplicated into each arm, guards nested: 67.78 -> 79.23
- six-candidate loop test `code2 == 0 || (u32)(code2 - 8) <= 1`: 79.53
- f32 dist[3] array: 97.26 -> 98.13; code read as fielderAutoMovementCode[i] each test: 95.82
- problemOutfieldBase s32: 95.78 -> 96.54
next: 40 B residual; target re-derives &g_FieldingLogic.fielderAutoMovementCode[i] three times.

## selectFieldersForShallowPopUp
dead ends:
- t2/t3/t5 as s16: no change; t4 as int: 98.81
- angle local: sAng at top 94.12, s16/int before the test 98.96; `!(angle >= 0x400)` no change
- `t2 > t3 - 15` / `t4 > t5 - 15`: 99.05/99.02; mound.z > future.z: 98.07; `&future[t2]->` no change
- no t2..t5 locals (CSE reads): 98.96 (same code as the locals); far-only locals 99.07; near-only 98.96
- one pair of locals shared by both branches (int/s16, int/int, s16/s16, either order): 98.81-99.02
- dead `f = &g_Fielders[n]` before each set call (foulBall twin pattern): no change
- else-path fielder 3/5 check as nested if, with/without local: no change; runner test as `!= || <= 0`: no change
worked:
- near local declared before far (t2 before t3, t4 before t5): 98.96 -> 99.07 (t3/t5 now r8 as in target)
next: target colours the else-branch g_Fielders base after its mound/future temps (r6, mound r3, future r5) but the
  if-branch base first (r3); find what makes the else base a later vreg. Untried: setFielderAutoMovement expanded by
  hand in the else branch, outer if inverted, first-block (fielder 1) respellings.

## ballThrownToEmptyBaseCatchAttempt
dead ends:
- decl-order walk (80 perms) and sweeps on both forms: inert; int locationThrownTo: 98.03; assign loc before fielder: 97.98
- VecXZ* base pointer at top: 96.66 (94.03 initialised at decl); only in the else branch: 96.58; else z before x: no change
- range check split 98.32 (99.21 on helper form), swapped 97.87, `>= 4` no change; `g_Ball.fielderBeingThrownTo != fielderIndex` 98.82
- early return on the hitbox test: 97.57; distance in a local: no change; travelDist before remainingDist: 94.90
- velX/velZ: one expression 96.82, `*= 1.1f` 98.84, interleaved / speed local / 1.1f local: no change; dx /= dist first: 97.82
- separate dx/dz/dist or remainingDist locals per branch: no change
- static inline helpers for ballDistCalculator(base[loc]) (s16/s32/VecXZ*; int 94.76), for distanceToBases - rangeModifier, for setFielderActionAngleType by pointer: no change
- static inline initThrowCatch taking fielderIndex: 98.85; initCatchAnimationState itself rewritten as a wrapper of the pointer helper: drops initCatchAnimationState to 91.43 and 6 others
worked:
- six catch-field inits duplicated into both branches; shared speedFactor: 87.62 -> 94.13
measured, not kept:
- initFielderCatchAnimationState(fielder, ...), a 35-line static inline copy of initCatchAnimationState taking the caller's fielder pointer: 98.85 -> 99.74 (fielder gets r28 as in target). Dropped: a duplicate of an existing function is unlikely to be the original, and the natural original form (initCatchAnimationState as a wrapper of it) breaks initCatchAnimationState. Lead it gives: the gap is in how the auto-inlined initCatchAnimationState rebuilds the fielder pointer from fielderIndex; find what in the caller lets the target keep fielder live in r28 across it.
With the copy, the rest was: target colours locationThrownTo second (r30) after base_MoundCoordinates; ours colours it last. Its live range ends at
  distanceToBases[loc]; look for a form that keeps it in a different vreg order (e.g. the check that reads it first).

## wallJumpInitialization
dead ends:
- BOOL useFarWall flag with nested if/else: 28.30
- conditional override for apex/autoCatch0: 29.78; removed store of wallJumpApexY: 30.05
- k != 0 guard on the 5-iteration loop: tips the 10-iteration loop
worked:
- nearWall falls through; farWall is goto target at end; farWall facing is game_atan2(normOffX, normOffZ)
- wallActionLocation stores X, Z, Y; height-check polarity fixed: 31.21 -> 82.92 (combined)
next: fielder/idx*4 pointer register swap (r26/r25); target fully unrolls the 10-iteration loop.

## Open questions
- Identify the standingStillInd and clamberStatus values used by updateFielderDirectionFacing. The field types are bytes.
- divingCatch shares one dash ownership check across failed attempts. Duplicating that check at each exit scores 92.99%.
- runOffBaseOverride keeps the two shared exits. A loop break followed by a base check scores 25.89%. Testing the mound first scores 80.93%. Inlining only the mound exit scores 81.52%.
- Position codes in battingOrderAndPositionMapping carry +10 and +20 offsets (resetInMemFielders, line ~840 too); enum-shaped, no enum exists.
- Header types read by initFielders were checked against the target (full-build report per change): lockoutDuration u8 (s8 drops 18 matched fielder/fielder_ai functions), teamAIInd u8 (s8 drops 11 across 3 units), home/awayTeamBattingInd int (u32 drops ~20 per field), aiLockoutExtraFramesRange u8 (s8 adds extsb); fielderLockout s8, rosterLoc_skippingCap s8 and range as u8[4], u8[2][2] or a {min,max} struct all compile identically, so they stay as declared.
