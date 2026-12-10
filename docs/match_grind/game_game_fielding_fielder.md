# game/game/fielding/fielder  (.text 99.77%, 189/225 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| initFielders | exhausted | 94.21 | r3/r4 base swap; fmuls dest f1 vs f0 |
| resetInMemFielders | exhausted | 94.42 | tied to initFielders; dead cmpwi/bge guard |
| fielding_setStartingCoordinates | exhausted | 99.87 | r6/r7 swap in holdRunners stride |
| setDefaultInMemFielder | exhausted | 99.47 | one 0xc0 store one block off |
| updateFielderDirectionFacing | exhausted | 99.11 | lfsx/address-add order in body-check |
| minigameFieldingRelated_collisions | exhausted | 99.15 | FPR colour of cx/cz, normal, frac |
| updateFielderPositionAndVelocityForSpecialActions | exhausted | 99.97 | lockout load reg swap |
| adjustPlayerPosOutsideFoulLine | pending | 99.70 | CSE'd -x in f5 vs f1 (last block) |
| fielderMovement_adjustPlaceToStandForBallBouncingOffWall | exhausted | 99.27 | FP register colour, 16 rows |
| setFielderCatchStrategy_calcFramesToGetToDropSpot | exhausted | 99.30 | scratch FPRs in fielderSqrt expansions |
| setCatcherCatchStrategy_distToLandingSpot | pending | 99.84 | loop element ptr r4/r5; final cmp order |
| calcKnockoutCatchStrategy | pending | 99.94 | final cmp: cmpw/branch order |
| bobbleDirection | pending | 98.83 | getComponentsFromSAng arg setup |
| updateSomeAutoMovementAssignments | pending | 98.18 | best init chain; block-3 assigned[4] reload |
| setIntendedLocationAheadOfBallPath | pending | 99.56 | mr r4,r5 and late addi in in-air block |
| checkIfCutoffIsntAtThrowDestination | exhausted | 99.71 | FPR numbering; twin of PlayerNeeds |
| aITeam_selectInitialFielders_byLandingSpot | pending | 99.96 | no log entries |
| selectFieldersForShallowPopUp | pending | 98.96 | GPR numbering from Hit_HorizontalAngle test |
| knockoutRelated_FlyBall | pending | 99.48 | base reuse after inlined loop; dead guard |
| knockoutRelated_Grounder_Liner | pending | 99.65 | same as FlyBall |
| runOffBaseOverride | exhausted | 97.43 | five f32 consts hoisted out of loop |
| checkIfPlayerNeedsToMoveToCatchBall | exhausted | 99.71 | ball.x load vs fdivs; dz in dead reg |
| updateFielderMovementIfNoBall | exhausted | 98.82 | blt+b vs bge fallthrough (4 B) |
| setInitialFielderMovements_generalCase | pending | 99.83 | GPR numbering in sf3/sf5 blocks |
| chooseSecondaryFielderFromClosestOutfielder | pending | 98.28 | g_Fielders base in r31, 0x20 frame |
| minigameDashUpdateFieldingVariables | pending | 98.37 | g_FieldingLogic/g_Minigame base rematerialised |
| minigameReadFielderInputs | pending | 99.88 | no log entries |
| toyFieldCpuWanderInput | pending | 99.94 | no log entries |
| evaluateFlyBallCatch | pending | 97.94 | shared exit li/stb 0x256 between arms |
| checkIfCatchOccurs | pending | 99.92 | cmpwi-vs-extsh on angleDiff > 0 |
| catchThrownBallFun | pending | 99.97 | tail-merge through r4; NaN branch |
| ballThrownToEmptyBaseCatchAttempt | pending | 98.85 | callee-saved rotation |
| divingCatch | pending | 98.85 | fail label structured form; camera_zoomIn block |
| wallJumpInitialization | pending | 98.63 | fielder/idx*4 reg swap; unroll of search loop |
| updateVariablesPostCatch | exhausted | 99.99 | lis g_Batter r5 vs r6 |
| mag_BirdoSlidingCatchSetCoordinates | exhausted | 99.86 | coords f4/f5, diffX f6/f4 |

## initFielders
dead ends:
- cache g_GameLogic team value for whole function: extra saved GPR r27
- int-to-float bias as local: pools @NNN, not lbl_3_rodata_B50
- g_Fielders[i] direct (no pointer): 62.79; teamAIInd[team]: 88.45
- lo/hi int locals, f32 scaled temp, value += lo split: no better
worked:
- team value cached only in first row loop: 87.5 -> 94.04 (older baseline)

## resetInMemFielders
dead ends:
- do/while tail loop: 91.46 -> 85.44; raw int pointer walk: 76.1
- initFielders() inlined without s32 counter: 91.50
worked:
- s32 loop counter + inlined initFielders(): 91.46 -> 94.42
next: target matches inlined initFielders except for the base share.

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

## setDefaultInMemFielder
dead ends:
- plain for over 3 dash ports (branchy); manual unroll same score
- extern const on lbl_3_rodata_B20: 85.65 -> 76.06
worked:
- sel>=0 / else-if slot[0] fall-through fixed; s8 retypes: 87.38
- s32 history loop counter: 96.86
- fielderAutoMovementCode[i] = 0 moved to top of block: 99.41
- dash loop before someFrameCounter store: 99.47
- added missing 4th FielderDash record init (old baseline)
next: source variable behind dead cmpwi r4,0x14 / bge before fielderControlStick zero block.

## updateFielderDirectionFacing
dead ends:
- nested if/else, no goto: 83.71; goto into shared tail from animating branch: 83.61
- structured cascade vs goto cascade: 97.58 vs 98.65
worked:
- shared g_Ball.ballState / pickOffLoc tail hoisted above cascade: 89.28
- runner pointer local for atan2: 99.09; bare fielder->currentVelocity && : 99.11

## minigameFieldingRelated_collisions
dead ends:
- BOOL handled flag for collision tail: 86.38 (goto 93.15)
- structured skipPush goto: 96.95 -> 76.56; outerIdx hoisted: 94.90 -> 89.11
- in-place dx *= dx: 94.29; decl-order walk (60 iters): 97.77
worked:
- star-dash team-match paths continue: 97.70
- collisionPoint as f32 cx, cz: 97.95; cx = frac*(inner-outer)+outer: 98.36
- normal divided in place (dx /= dist): 99.15
- flat *((s8*)&g_Minigame + 0x18f2 + i) read: 96.85

## updateFielderPositionAndVelocityForSpecialActions
dead ends:
- operand order, int lockout, s16 frames, !(<=) forms: no change
- (u32)(a-b)>>31: 99.16; g_Fielders[idx].lockoutDuration: 97.90
worked:
- &fielder->currentVelocity replaced by local VecXYZ scratch: 85.26 -> 92.87 (older baseline)
- (f32)specialActionCountdown computed inline twice: 95.25 -> 99.97
next: audit other call-site arguments against the target setup.

## adjustPlayerPosOutsideFoulLine
dead ends:
- structured form of skipAdjust goto: 95.30 -> 93.01
- drop const on lbl_3_rodata_B20: no change; split initializers: 94.16
- x/2.0f forms: 99.34; the 81 combos best at 99.70 (kept)
worked:
- int ret status local (li r3 at entry and exits): 74.71 -> 92.95
- named f32 temp for half product (defuses fmadds): 66.58 -> 74.34
- (-x - d) / 2.0f with * 0.5f in the other halves: 99.70
next: volatile-FPR family residual (no untried lead logged).

## fielderMovement_adjustPlaceToStandForBallBouncingOffWall
dead ends:
- named f32 locals for pos.x, dist, pos.z in target load order: 98.78 -> 91.78
- z delta declared first: inert
- (x,z) helper params: worse; static inline with out pointers: 99.27 (kept)
next: FPR request-order idea other than named locals or decl order.

## setFielderCatchStrategy_calcFramesToGetToDropSpot
dead ends:
- threshold recomputed per iteration: 80.56; bestHeight from pos.y: 81.78
- FMA defusion at second inner loop site: 81.63 (reverted)
worked:
- REAL BUG: framesToGetToBallLandingSpot = frame (dropped + framesSinceHit)
- frame step decode fix (step switch was dead); closeEnough as one ||: 82.74 -> 89.98
- re-read lx/lz and fielder->pos at each use: 80.16 vs cached (older)
next: dump scratch FPRs inside each fielderSqrt expansion; f30/f31 spill (0x60 vs 0x50 frame).

## setCatcherCatchStrategy_distToLandingSpot
dead ends:
- || fusion defused at one, two or three sites: 83.60, 83.30, 82.83 (reverted)
- landing block as inline helper: 93.84; hand body reusing dx/dz: 92.44
worked:
- REAL BUG: framesToGetToBallLandingSpot = frame; fRunningTimeToDestinationPlus7 call: 89.16 -> 91.33
- landingFrame local indexes lx/lz (copied from calcKnockoutCatchStrategy): 95.01 -> 99.84
- De Morgan flip removes cror; ddx/ddz split: 84.08 -> 87.16 (older)
next: target saves r27-r31 (stmw r27); ours r28-r31.

## calcKnockoutCatchStrategy
dead ends:
- + 60 folded into arrival, no local, est-only local, - forms: worse
- arrival + 60 < runner + 30: regs right, cmpw/branch reversed (99.955, not kept)

## bobbleDirection
dead ends:
- explicit (s16) casts: same; s16 elevationAngle: 96.9
worked:
- normalizeAngleBetween_2048And2047 in each of the 3 branches; branchy booleans: 85.67 -> 92.86 (older)
next: residual is the two getComponentsFromSAng arg setups (target addi r5 before extsh r3).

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

## setIntendedLocationAheadOfBallPath
dead ends:
- fielder->pos.x cached before equality compare: no change
- CoordAndDist* for in-air block: 98.2; &future->pos: 98.4
worked:
- prototype void(int fielderIndex, f32*, f32*)
- named squares at first two fielderSqrt sites; speed load after sqrt: 84.91 -> 91.65
- pos.x and pos.z in f32 locals before && compare: 95.62

## checkIfCutoffIsntAtThrowDestination
dead ends:
- sqx + sqz order: 97.82; 16 operand orders of vel*t + pos: 97.75 to 97.82
- decl-order permutations: 97.65 to 97.82; predX as VecXZ local: 97.73
- static inline distance or prediction helpers: 97.73 to 97.82
- no sq locals, dist = sqrt(sum): 96.75
worked:
- twin fix shared with PlayerNeeds (predX `p = pos; p += vel*t`, predZ `vel*t + pos`, dx before dz): 99.71
next: only a new idea about MWCC FPR colouring; fixing it here should fix the twin too.

## aITeam_selectInitialFielders_byLandingSpot
no log entries.

## selectFieldersForShallowPopUp
dead ends:
- t2/t3/t5 as s16: no change; t4 as int: 98.81

## knockoutRelated_FlyBall
dead ends:
- persistent InMemFielder *g for covering loop: 83.24 (plain index 84.02)
- fielder = &g_Fielders[best] before maybeMovementState store: 97.5 / 96.6
- pointer-increment loop: 90.6 / 91.8
worked:
- f = &g_Fielders[best] hoisted above best != -1 guard: 79.78 -> 82.03
- targetX/targetZ float locals read once before loop: 84.46
- helper calls and hoisted half-maxAcc: 84.46 -> 85.75 (older)
next: dead cmpwi rX,0x9 / bge guard after the 9-fielder reset loop; no change reproduces it.

## knockoutRelated_Grounder_Liner
dead ends:
- nested scoped j-loop for reset loop: 81.29 (wash); loop bound != 9: identical
worked:
- f = &g_Fielders[best] above guard: 78.99 -> 80.69
- targetX/targetZ float locals before loop: 82.38 -> 84.92
next: same dead cmpwi/bge guard as knockoutRelated_FlyBall.

## runOffBaseOverride
dead ends:
- BOOL-flag structured form of the gotos: 84.96 (goto form 96.38)
- int ballHolder local: 92.25
worked:
- `if (fielderIndex != 0 || !(dist < 18) || !(vel < 0.15))` found test; margin 5 on i==1 / i==3 arms: 97.40
- three `result = 0; goto end;` sites into one shared return 0; !(a < b) forms: 87.29 -> 96.38 (older)
next: a source form that stops MWCC hoisting lbl_3_rodata_B60/B68/C10/C14/B64 out of the loop.

## checkIfPlayerNeedsToMoveToCatchBall
dead ends:
- sqx/sqz order, operand order, top-of-function decl order: no-op
- sqx/sqz removed to refuse FMA: 96.89 to 97.26; SQ() macro: 97.80
worked:
- `if (animationRelatedInd != 0) return;` (bne to epilogue): 98.01
- predX `p = pos; p += vel*t;` with predZ `vel*t + pos`: 99.59; dx before dz decl: 99.66; twin fix: 99.71
next: none; residual is ball.x load before the fdivs and dz in a dead register.

## updateFielderMovementIfNoBall
dead ends:
- else-if vs nested; binding getDifferenceInAngle result: byte-identical
- flipped operand order: 98.71; swapped arms with inverted guard: 90.22
- one OR condition: 95.0; ternary select: 90.22; duplicated set tail: 95.59
- whole runAngle test as one !(...): 88.12
worked:
- full draft: static s16 currentStickDirection before continuousAngleHistory: 1.08 -> 98.82 (368 vs 372 B)
next: none at source level; target blt to store block plus b to epilogue.

## setInitialFielderMovements_generalCase
dead ends:
- widen spread/lo/hi/angle to int: 30.2 (+743 instructions)
- ternary secondaryFielder = cond ? 5 : 3: about 14 points worse
worked:
- sqx/sqz named before fielderSqrt; f = &g_Fielders[index] before index != -1 guard: 97.38 -> 99.58
- polarity swap oldSecondary < 0 in tertiary block; avg = a + (b - a) / 2
- selectedFielder = 0 store moved: 99.77 (regressed, not kept)
next: none untried; 42 rows left are DIFF_ARG_MISMATCH in fielderSqrt FPR block.

## chooseSecondaryFielderFromClosestOutfielder
dead ends:
- abs() call: 85.90 (real bl abs); int frame local: 93.64
- direct g_Fielders[7] or [otherFielderIndex]: 84.5 to 88.4
worked:
- cached f7 except first access; if (a && b) / else if (a) / else: 89.76 -> 98.28
next: target keeps g_Fielders base in callee-saved r31 with 0x20 frame; ours 0x10.

## minigameDashUpdateFieldingVariables
dead ends:
- separate int counter per 20-trip loop: no change
- flag form of updateEachFielder exit: 90.03 (goto form 90.48 kept)
worked:
- fielder = &g_Fielders[fielderIndex] right after reading the index: 97.70 -> 98.37
- s32 loop counter: 90.48 -> 95.29
- De Morgan stick-history select (hist[1] >= 0 && hist[2] != 0), arms swapped
next: target re-materialises g_FieldingLogic and g_Minigame bases at jumpDiveStruct block.

## minigameReadFielderInputs
no log entries.

## toyFieldCpuWanderInput
no log entries.

## evaluateFlyBallCatch
dead ends:
- CoordAndDist* local: 97.30; dz first: 97.83; fielderDistSqToPoint helper: identical
worked:
- re-read field at the use instead of a dist local: 93.73 -> 95.18 (older)
next: share one copy of li r0,1; stb r0,0x256(r4) exit between arms.

## checkIfCatchOccurs
dead ends:
- if / else-if chain for ball-state guards: misread of target
worked:
- one || guard with shared canAttempt = 0: 86.44 -> 87.35
- isRunningApproach set after normalizeAngle; named travelAngle/coordAngle: 87.35 -> 90.76
- decode bug: else if (angleDiff < 0), not <= 0; !(x < y) form removes cror
next: cmpwi-vs-extsh on final angleDiff > 0 test; anonymous @5710 vs lbl_3_rodata_B50 in loop 2.

## catchThrownBallFun
dead ends:
- named loop bounds upperIdx/lowerIdx: 84.57; BOOL found replacing gotos: 91.27 (goto 92.10 kept)
- all angle locals s16: 90.5; all int: 92.10
- guard-polarity inversion at checkIfCatchOccurs site: 92.88
worked:
- named dxSq/dzSq at all three sqrt sites: 84.79
- dx/dz as named locals before normalizeAngle: 89.9
next: none cheap; residual is MWCC tail-merge through r4 and NaN branch in fielderSqrt.

## ballThrownToEmptyBaseCatchAttempt
dead ends:
- decl-order walk (80 perms): inert; VecXZ* base pointer: 98.77; int locationThrownTo: 98.03
worked:
- six catch-field inits duplicated into both branches; shared speedFactor: 87.62 -> 94.13
next: none logged; residual is callee-saved rotation (loc r30/r27, fielder r28/r29).

## divingCatch
dead ends:
- runningCatch body moved inside searchBackward loop: 97.80
- BOOL hasSuction and integer width flips: no change
worked:
- int diveFrame; successCommon tail duplicated; if (diveFrame <= 0) ... else ...
- block order foundFrame, fail, successCommon, beginBackwardSearch, finalizeBackward
- rodata: 0.07f must be first used before 15.0f
next: structured form of the fail label (13 gotos); residual is a 32 B camera_zoomIn block.

## wallJumpInitialization
dead ends:
- BOOL useFarWall flag with nested if/else: 28.30
- conditional override for apex/autoCatch0: 29.78; removed store of wallJumpApexY: 30.05
- k != 0 guard on the 5-iteration loop: tips the 10-iteration loop
worked:
- nearWall falls through; farWall is goto target at end; farWall facing is game_atan2(normOffX, normOffZ)
- wallActionLocation stores X, Z, Y; height-check polarity fixed: 31.21 -> 82.92 (combined)
next: fielder/idx*4 pointer register swap (r26/r25); target fully unrolls the 10-iteration loop.

## updateVariablesPostCatch
dead ends:
- delete oldBallZoneWhenCaught, locationIdx, stadiumID locals: no change or worse (94.02)
- g_Batter store first in block: 99.49; g_Batter/g_Minigame swap: 99.91
worked:
- REAL BUG: big-play blocks chained under caught && throws == 0; bigPlay==1 awards STAR_MISSION_EVENT_BIG_PLAY
- REAL BUG: location/runner text block nested inside isResponsibleForCoveringALocation == 1: 99.987
- Toy Field sound as playStadiumHazardSound shape: 99.90
next: check whether residual is a uniform register offset (MWCC free-list artifact); r25 source cause unknown.

## mag_BirdoSlidingCatchSetCoordinates
dead ends:
- dx *= ratio in place: 95.15; diffs before ratio: 96.91; off = ratio * off: 96.79
- lerp inline helper: 98.62
worked:
- scaled offsets as separate statements (unfused fmuls/fadds): 94.39 -> 98.47
- ratio, then diffs, then off *= ratio, then stores: 99.86
- dive-branch y store after x/z; total = countDown = const: 99.09
next: two raw (s8*) casts into g_Minigame at +0x18CC and +0x18F2 can be named minigameControlStruct fields (same code).

## Open questions
- divingCatch: the fail goto (13 gotos) has not been measured against a structured form.
- setCatcherCatchStrategy_distToLandingSpot: the landingDist sqrt site. Session 35 says it matches; session 36 shows fmadds/fmuls. Unresolved which is current.
- divingCatch: the log gives 83.16 (session 48); report.json reads 98.85 and is used above.
