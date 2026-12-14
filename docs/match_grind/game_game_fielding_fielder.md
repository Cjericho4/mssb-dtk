# game/game/fielding/fielder  (.text 99.90%, 217/225 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| initFielders | exhausted | 94.21 | r3/r4 base swap; fmuls dest f1 vs f0 |
| resetInMemFielders | exhausted | 94.42 | tied to initFielders; dead cmpwi/bge guard |
| fielding_setStartingCoordinates | exhausted | 99.87 | r6/r7 swap in holdRunners stride |
| setFielderCatchStrategy_calcFramesToGetToDropSpot | exhausted | 99.30 | scratch FPRs in fielderSqrt expansions |
| updateSomeAutoMovementAssignments | pending | 98.18 | best init chain; block-3 assigned[4] reload |
| selectFieldersForShallowPopUp | pending | 98.96 | GPR numbering from Hit_HorizontalAngle test |
| ballThrownToEmptyBaseCatchAttempt | pending | 98.85 | callee-saved rotation |
| wallJumpInitialization | pending | 98.63 | fielder/idx*4 reg swap; unroll of search loop |

## initFielders
dead ends:
- cache g_GameLogic team value for whole function: extra saved GPR r27
- int-to-float bias as local: pools @NNN, not lbl_3_rodata_B50
- g_Fielders[i] direct (no pointer): 62.79; teamAIInd[team]: 88.45
- lo/hi int locals, f32 scaled temp, value += lo split: no better
- inert (94.21, identical code): operand swap of the product, no (s32) casts, diff inlined, f32 diff, mult local, f32 scaled local at every declaration slot, aiIndex read before fielder, i < 9 / i <= 8, `team = ...` inside teamAIInd index, rosterLoc after team read, no position local, teamAIInd re-read in the if, u8* range local
- static inline lerp helpers: (range) and (range, team) inert; (lo, hi) and (lo, hi, team) 94.04
- ternary or `value /= 2` split for the i <= 1 add: 85.56; lockout assigned in both arms: 66.80
- diff, mult or value computed before the lockout store: 63.20 / 75.83 / 72.11
- team not cached in loop 1: 86.17; row pointer 89.42; pair pointer 92.35
- fielder pointer walk (fielder++): 92.25; sweep (decl, type, loop, invert, compound): no gain
worked:
- team value cached only in first row loop: 87.5 -> 94.04 (older baseline)
next: the hoisted &g_GameLogic and &aiLockoutExtraFramesRange of loop 2 swap colours (target r4/r5, ours r5/r4) and fmuls lands in f0 not f1; no loop-2 spelling moves them, so look at what precedes loop 2 (loop 1 shape, rosterLoc store) or a header-level type of InMemFielder.lockoutDuration / g_AiLogic.

## resetInMemFielders
dead ends:
- do/while tail loop: 91.46 -> 85.44; raw int pointer walk: 76.1
- initFielders() inlined without s32 counter: 91.50
worked:
- s32 loop counter + inlined initFielders(): 91.46 -> 94.42
next: shares initFielders' loop-2 colouring; every initFielders variant moved both by the same amount, so fix initFielders first.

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

## ballThrownToEmptyBaseCatchAttempt
dead ends:
- decl-order walk (80 perms): inert; VecXZ* base pointer: 98.77; int locationThrownTo: 98.03
worked:
- six catch-field inits duplicated into both branches; shared speedFactor: 87.62 -> 94.13
next: none logged; residual is callee-saved rotation (loc r30/r27, fielder r28/r29).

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
