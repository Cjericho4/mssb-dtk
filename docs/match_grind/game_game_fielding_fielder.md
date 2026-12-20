# game/game/fielding/fielder  (.text 99.99%, 222/225 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| fielding_setStartingCoordinates | pending | 99.87 | r6/r7 swap in holdRunners stride |
| selectFieldersForShallowPopUp | pending | 99.07 | else-branch g_Fielders base coloured r3 (target r6), shifts g_Ball/t2/t4 |
| wallJumpInitialization | pending | 99.90 | FPR colouring in the apex block: X/dist ratio and c12 swapped (fmadds operand order), ballY/ballZ/2.0 shifted |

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
- lookup spellings (base + holdIndex pointer forms, index swap, `&table[fielderIndex][holdIndex] - 6`, a table accessor
  returning the 2D array): same code; row/element accessors 96.1-97.0; shared `coords` pointer for bunt/hold 94.87
- if/else-if chain with no early returns: same code; pitchTotalTimeCounter local (s16/int, any spot) 99.46;
  getHoldRunnersSlot() inline (3 forms) 98.09, and the swap stays even then
- decomp-permuter, about 2,900 more iterations on the current base (score 20): nothing, not even ties
next: the swap survives every upstream change tried (even moving holdRunnersSlot into r0), so it is decided at the
  lookup: MWCC colours the slwi (holdIndex * 8) product before the mulli (row * 0x18) one. needs a fresh reader.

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
- twin determineSelectedfielderOnIFHit_Dribbler order (far first: int t3, int t2; int t5, s16 t4): 98.96, but every
  register in the if branch is then the target's minus one (g_Ball r6/t3 r7/t2 r8 vs r7/r8/r9), and the else branch
  the same; the one real difference left is the else-branch g_Fielders base (ours r3, target r6), which pushes g_Ball
  off r7. The 99.07 near-first order is a partial cancel of that, not the source. Use twin order as the base for new work; the committed source keeps near-first (99.07) so no score drops.
- with twin order: a `diff` local as in the twin, function-scope t2..t5 (4 orders), a function-scope `future`/`dist`
  for all three lookups, a `g_Fielders` pointer local (84-92), canCatchFlyBall/framesToLandingSpot inline getters
  (all or else only), `g_Fielders[4].framesToGetToBallLandingSpot > 0` in the runner test: no fix
- replacing the whole if branch with one call still leaves the else-branch base in r3, so the cause is inside the else branch
- with twin order: inline setFielderAutoMovement copies taking s32/u8/s16/u32/s8 index (all calls or else only),
  setFielderAutoMovementIfValid in the else branch, the else near test as empty-then/else-if, one && or an early
  return, t4 as int with a (s16) cast, s16 t2/t3/t5, no t3/t4/t5 locals, getBallFuturePath() for the lookups,
  a `fielders` pointer re-assigned at the top and at the else branch (97.1): no fix
- decomp-permuter on the twin-order base (score 370), 7,700 iterations: best 350 is the near-first declaration order again
next: make the else-branch g_Fielders base (lbz 0xb7a) colour after the li 3 / base_MoundCoordinates temps in that
  branch, as the target does; the if branch colours its base first. Look for a source difference between the two
  branches beyond s16 t4 and the runner test (an extra variable or copy that coalesces away).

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
- inVec block: the four inVec stores (dst.y, src.y, src.x, src.z) first, then dx and dz (direction computed after the vector is set up): 99.79 -> 99.85; fixes the pos.z/-c5 spot
- every future-path read through a `static inline CoordAndDist* getBallFuturePath(void)` accessor (permuter find,
  base 100 -> 70): 99.85 -> 99.90; fixes the pos.y/hitbox[3] spot. An indexed accessor returning `&path[i]`: 92.81
- with the accessor: natural backtrack threshold (`dist = path[idx].dist - c12`) 99.85; apex without ball locals 99.85
- decomp-permuter, 6,800 iterations (base 170): only the find above; 3,600 more (base 100): the accessor find above;
  2,300 more on the accessor base (70): nothing
- with the accessor: Y and Z read into any other float local (dx, dz, dxSq, dzSq, magnitude, limit, hitboxZ,
  normOffX/Z; 63 pairs): no change; mulAdd(a, b, c) inline for the apex terms puts the ratio first as in the target
  but colours it f3 (99.88), with any order of the four ball reads; other helper shapes 98.95-99.90
- scoped pragma probes: none helps (opt_lifetimes 99.15, opt_propagation 98.44)
- apex: c12 * ratio, apex + ratio * c12, `+=`, ratios in dx/dz or normOffX/normOffZ locals before or after the
  stores, ball locals as a Vec, dx/dz reused for ballX/ballZ: all compile to the same operand order or worse.
  MWCC orders fmadds operands itself, so the ratio vs c12 order comes from vreg numbering, not the source order.
- probe: c12 in the backtrack changed to [11]: apex order unchanged, so the apex c12 is not a CSE of the backtrack load
next: apex block only. The target colours the X/dist ratio last (f5) and the c12 reload low (f1); look for what makes
  the ratio a later vreg (the hack `ballX = path[idx].dist` matters, so local reuse does).

## Open questions
- Identify the standingStillInd and clamberStatus values used by updateFielderDirectionFacing. The field types are bytes.
- divingCatch shares one dash ownership check across failed attempts. Duplicating that check at each exit scores 92.99%.
- runOffBaseOverride keeps the two shared exits. A loop break followed by a base check scores 25.89%. Testing the mound first scores 80.93%. Inlining only the mound exit scores 81.52%.
- Position codes in battingOrderAndPositionMapping carry +10 and +20 offsets (resetInMemFielders, line ~840 too); enum-shaped, no enum exists.
- Header types read by initFielders were checked against the target (full-build report per change): lockoutDuration u8 (s8 drops 18 matched fielder/fielder_ai functions), teamAIInd u8 (s8 drops 11 across 3 units), home/awayTeamBattingInd int (u32 drops ~20 per field), aiLockoutExtraFramesRange u8 (s8 adds extsb); fielderLockout s8, rosterLoc_skippingCap s8 and range as u8[4], u8[2][2] or a {min,max} struct all compile identically, so they stay as declared.
- fielderAutoMovementCode values (0, 1, 2, 7, 8, 9, 10, 11 in updateSomeAutoMovementAssignments) are enum-shaped; no enum exists.

## Permuter setup for this file
tools/permuter/setup.py cuts non-static functions to prototypes, and decomp-permuter itself drops non-static bodies, so auto-inlined callees (initCatchAnimationState, setFielderActionAngleType) and the header's inline __fpclassifyf/__fpclassifyd vanish. Pass them as helpers and rewrite their definitions and prototypes in base.c to `static inline`; then the base compiles to the target's length. build/.match_grind/pfix.sh does both.
