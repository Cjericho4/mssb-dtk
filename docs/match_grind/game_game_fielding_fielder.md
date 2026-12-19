# game/game/fielding/fielder  (.text 99.99%, 221/225 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| fielding_setStartingCoordinates | exhausted | 99.87 | r6/r7 swap in holdRunners stride |
| selectFieldersForShallowPopUp | exhausted | 99.07 | else-branch g_Fielders base coloured r3 (target r6), shifts g_Ball/t2/t4 |
| ballThrownToEmptyBaseCatchAttempt | pending | 99.90 | else branch: joggingSpeed and 1.1f swap f3/f5 |
| wallJumpInitialization | exhausted | 99.79 | FPR colouring in three spots: pos.z/-c5 in the inVec block, ballX/dist/ballZ in the apex block, pos.y/hitbox[3] in the final height test |

## fielding_setStartingCoordinates
dead ends:
- An inline hold-position lookup with signed or unsigned word indices, with the row adjustment inside or outside the helper, leaves the swap or adds instructions.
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
- decomp-permuter, 7,800 iterations (base score 20): nothing
- scoped pragma probes (opt_propagation, opt_common_subs, opt_lifetimes, opt_loop_invariants, opt_strength_reduction, opt_dead_code, opt_dead_assignments, peephole, scheduling, optimization_level 2/3, unroll, global_optimizer off): none fixes the swap, so the modding-priority pragma exception does not help
next: r6/r7 swap of mulli row stride vs slwi column stride (4 rows); every spelling of the lookup compiles to the same
  colouring, so the cause is earlier (the order holdIndex/holdRunnersSlot/useBunt are created), not the lookup itself.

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
- outer if inverted (>= 0x400 first): 92.54
- decomp-permuter, 10,800 iterations (base 330): nothing
- scoped pragma probes (same list as fielding_setStartingCoordinates): none helps
next: target colours the else-branch g_Fielders base after its mound/future temps (r6, mound r3, future r5) but the
  if-branch base first (r3); find what makes the else base a later vreg. Untried: setFielderAutoMovement expanded by
  hand in the else branch, outer if inverted, first-block (fielder 1) respellings.

## ballThrownToEmptyBaseCatchAttempt
dead ends:
- decl-order walk (80 perms) and sweeps on both forms: inert; int locationThrownTo: 98.03; assign loc before fielder: 97.98
- VecXZ* base pointer at top: 96.66 (94.03 initialised at decl); only in the else branch: 96.58; else z before x: no change
- early return on the hitbox test: 97.57; distance in a local: no change; travelDist before remainingDist: 94.90
- static inline helpers for ballDistCalculator(base[loc]), distanceToBases - rangeModifier, setFielderActionAngleType by pointer: no change
- a static inline copy of initCatchAnimationState taking the fielder pointer (99.74 before the range-check fix): a duplicate of an existing function, not kept
- on the 99.90 form, the velX/velZ block: `*= 1.1f` 99.89, one expression 97.86, divide into dx/dz first 98.87, velZ before velX 98.37; interleaved, 1.1f on the right, (dx / dist) * speed: no change
- also on 99.90: a block-local speed, joggingSpeed read into velX or velZ first (97.0-97.5), dx or dz normalised in place (98.8), `*=` on one axis only (99.89-99.90), 1.1f folded into the final multiply (98.0-98.1), dx/dz reused for the velocities (99.84, 98.77), scaleValue() for either multiply (97.6-98.1)
- decomp-permuter on the 99.90 form, 5,500 iterations (base 40): nothing
- scoped pragma probes: none helps (opt_lifetimes 94.41)
worked:
- six catch-field inits duplicated into both branches; shared speedFactor: 87.62 -> 94.13
- range check reads g_FieldingLogic.locationThrownTo, the local is used after it (permuter find): 98.85 -> 99.90; fielder now in r28 and the location in r30 as in target
next: else branch only: target loads joggingSpeed into f3 and 1.1f into f5 and writes velZ over f3; ours the reverse. Try forms where joggingSpeed is read once into a temp that velZ reuses.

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
- Both apex direction ratios computed into dx and dz before the offset is applied: 99.79 on the old base. Not in the source; retry with the ballX change.
- velX/backtrack: `ballX = future[idx].dist; dist = ballX - c12` (permuter find) 99.79, kept. The same value through dx, magnitude, limit or a second dist assignment: 99.67-99.75
- decomp-permuter, 6,800 iterations (base 170): only the find above
- scoped pragma probes: none helps (opt_lifetimes 99.15, opt_propagation 98.44)
next: in all three FPR spots the target gives the value loaded first the lower register and ours the reverse; look for
  one cause (an extra or missing float temporary earlier in the function) rather than three local fixes.

## Open questions
- Identify the standingStillInd and clamberStatus values used by updateFielderDirectionFacing. The field types are bytes.
- divingCatch shares one dash ownership check across failed attempts. Duplicating that check at each exit scores 92.99%.
- runOffBaseOverride keeps the two shared exits. A loop break followed by a base check scores 25.89%. Testing the mound first scores 80.93%. Inlining only the mound exit scores 81.52%.
- Position codes in battingOrderAndPositionMapping carry +10 and +20 offsets (resetInMemFielders, line ~840 too); enum-shaped, no enum exists.
- Header types read by initFielders were checked against the target (full-build report per change): lockoutDuration u8 (s8 drops 18 matched fielder/fielder_ai functions), teamAIInd u8 (s8 drops 11 across 3 units), home/awayTeamBattingInd int (u32 drops ~20 per field), aiLockoutExtraFramesRange u8 (s8 adds extsb); fielderLockout s8, rosterLoc_skippingCap s8 and range as u8[4], u8[2][2] or a {min,max} struct all compile identically, so they stay as declared.
- fielderAutoMovementCode values (0, 1, 2, 7, 8, 9, 10, 11 in updateSomeAutoMovementAssignments) are enum-shaped; no enum exists.

## Permuter setup for this file
tools/permuter/setup.py cuts non-static functions to prototypes, and decomp-permuter itself drops non-static bodies, so auto-inlined callees (initCatchAnimationState, setFielderActionAngleType) and the header's inline __fpclassifyf/__fpclassifyd vanish. Pass them as helpers and rewrite their definitions and prototypes in base.c to `static inline`; then the base compiles to the target's length. build/.match_grind/pfix.sh does both.
