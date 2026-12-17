# game/game/fielding/fielder  (.text 99.97%, 220/225 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| fielding_setStartingCoordinates | exhausted | 99.87 | r6/r7 swap in holdRunners stride |
| setFielderCatchStrategy_calcFramesToGetToDropSpot | pending | 99.56 | scratch FPRs in fielderSqrt expansions |
| selectFieldersForShallowPopUp | pending | 99.07 | else-branch g_Fielders base coloured r3 (target r6), shifts g_Ball/t2/t4 |
| ballThrownToEmptyBaseCatchAttempt | pending | 98.85 | callee-saved rotation: fielder not kept in r28 across the inlined initCatchAnimationState |
| wallJumpInitialization | pending | 99.75 | FPR colouring in three spots: pos.z/-c5 in the inVec block, ballX/dist/ballZ in the apex block, pos.y/hitbox[3] in the final height test |

## fielding_setStartingCoordinates
dead ends:
- holdRunnersSlot forms: 2-(x!=0) 90.20; (x!=0)?1:2 89.30; 2-(x<1) 94.19
- holdRow pointer 96.14 (88.36 hoisted); int holdRow index 94.26
- flattened VecXZ[12] with manual index: 86.36
- types: holdRunners declared f32[4][3][2] as in gameplay_tables.c, f32[4][6], or a row struct: no change; holdIndex/holdRunnersSlot as s32/u32 no change, u8/s8/s16/u16 97.2-98.3
- holdIndex at function scope (any declaration order with useBunt/holdRunnersSlot): no change, or 98.09 with holdRunnersSlot first; initialised at declaration 95.67; set after the bunt check 98.52
- useBunt assigned instead of initialised: 95.50; bunt/holdRunners as if/else: no change
- row index local (fielderIndex - 2) at block top 92.72, before the lookup 95.37-96.01; element pointer 96.95; pointer-arithmetic spellings: no change
- outZ stored before outX: 99.79; sweep (7 variants): nothing
worked:
- drop const from six extern coordinate tables: 90.60 -> 99.05
- explicit if (pitchTotalTimeCounter <= 0) slot=1; else slot=2: 99.87
- fielderIndex 2/4 runner check as one || of && terms
next: r6/r7 swap of mulli row stride vs slwi column stride (4 rows); every spelling of the lookup compiles to the same
  colouring, so the cause is earlier (the order holdIndex/holdRunnersSlot/useBunt are created), not the lookup itself.

## setFielderCatchStrategy_calcFramesToGetToDropSpot
dead ends:
- threshold recomputed per iteration: 80.56; bestHeight from pos.y: 81.78
- FMA defusion at second inner loop site: 81.63 (reverted)
worked:
- REAL BUG: framesToGetToBallLandingSpot = frame (dropped + framesSinceHit)
- frame step decode fix (step switch was dead); closeEnough as one ||: 82.74 -> 89.98
- re-read lx/lz and fielder->pos at each use: 80.16 vs cached (older)
- late-catch block: `found == 0` test split into an outer if, with the AI-level/position/frame tests in a nested if; `frame + offset` written at each use instead of a candidateFrame local: 99.30 -> 99.56 (run interrupted by a usage limit before more work; see the sweep log)
next: dump scratch FPRs inside each fielderSqrt expansion; f30/f31 spill (0x60 vs 0x50 frame).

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
- inVec block: every placement of dz/dx among src.x, dst.y, src.y, src.z (30 orders) tops at 99.21; chained `src.y = dst.y =` no change
- 10-iteration loop: idx directly (no j) 98.99; j kept after the loop 98.51; `for (j = idx, ...)` no change; separate threshold local: no change
- 5-iteration loop: k != 0 first 96.21, `k > 0` 99.17, c9 + hitboxZ 99.19; frame declared before idx 99.21 (any later spot 99.45)
- no dxSq/dzSq locals 98.82; no ballX/Y/Z locals 99.44; ball locals in other orders 99.13-99.18; hitbox[3] + c9 in final test 99.20
- f32 declaration order (limit at every spot, ball/dx-dz order): no change; sweep (69 variants) found nothing
worked:
- nearWall falls through; farWall is goto target at end; farWall facing is game_atan2(normOffX, normOffZ)
- wallActionLocation stores X, Z, Y; height-check polarity fixed: 31.21 -> 82.92 (combined)
- inVec block: magnitude from dx * dx + dz * dz, the two y stores before src.x/src.z: 98.60 -> 99.21
- separate `frame` local for the backtracked frame (idx stays the search frame used by farWall): 99.45
- `limit` local for wallAndBallIntersectionDistFromHome - c10 before the search loop: 99.75
next: in all three FPR spots the target gives the value loaded first the lower register and ours the reverse; look for
  one cause (an extra or missing float temporary earlier in the function) rather than three local fixes.

## Open questions
- Identify the standingStillInd and clamberStatus values used by updateFielderDirectionFacing. The field types are bytes.
- divingCatch shares one dash ownership check across failed attempts. Duplicating that check at each exit scores 92.99%.
- runOffBaseOverride keeps the two shared exits. A loop break followed by a base check scores 25.89%. Testing the mound first scores 80.93%. Inlining only the mound exit scores 81.52%.
- Position codes in battingOrderAndPositionMapping carry +10 and +20 offsets (resetInMemFielders, line ~840 too); enum-shaped, no enum exists.
- Header types read by initFielders were checked against the target (full-build report per change): lockoutDuration u8 (s8 drops 18 matched fielder/fielder_ai functions), teamAIInd u8 (s8 drops 11 across 3 units), home/awayTeamBattingInd int (u32 drops ~20 per field), aiLockoutExtraFramesRange u8 (s8 adds extsb); fielderLockout s8, rosterLoc_skippingCap s8 and range as u8[4], u8[2][2] or a {min,max} struct all compile identically, so they stay as declared.
- fielderAutoMovementCode values (0, 1, 2, 7, 8, 9, 10, 11 in updateSomeAutoMovementAssignments) are enum-shaped; no enum exists.
