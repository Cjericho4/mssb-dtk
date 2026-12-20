# game/game/fielding/fielder  (.text 99.99%, 224/225 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| selectFieldersForShallowPopUp | pending | 99.07 | else-branch g_Fielders base coloured r3 (target r6), shifts g_Ball/t2/t4 |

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
- scoped pragma probes (opt_propagation, opt_common_subs, opt_lifetimes, scheduling, optimization levels 2 and 3, and others): none helps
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

## Open questions
- Identify the standingStillInd and clamberStatus values used by updateFielderDirectionFacing. The field types are bytes.
- divingCatch shares one dash ownership check across failed attempts. Duplicating that check at each exit scores 92.99%.
- runOffBaseOverride keeps the two shared exits. A loop break followed by a base check scores 25.89%. Testing the mound first scores 80.93%. Inlining only the mound exit scores 81.52%.
- Position codes in battingOrderAndPositionMapping carry +10 and +20 offsets (resetInMemFielders, line ~840 too); enum-shaped, no enum exists.
- Header types read by initFielders were checked against the target (full-build report per change): lockoutDuration u8 (s8 drops 18 matched fielder/fielder_ai functions), teamAIInd u8 (s8 drops 11 across 3 units), home/awayTeamBattingInd int (u32 drops ~20 per field), aiLockoutExtraFramesRange u8 (s8 adds extsb); fielderLockout s8, rosterLoc_skippingCap s8 and range as u8[4], u8[2][2] or a {min,max} struct all compile identically, so they stay as declared.
- fielderAutoMovementCode values (0, 1, 2, 7, 8, 9, 10, 11 in updateSomeAutoMovementAssignments) are enum-shaped; no enum exists.

## Permuter setup for this file
tools/permuter/setup.py cuts non-static functions to prototypes, and decomp-permuter itself drops non-static bodies, so auto-inlined callees (initCatchAnimationState, setFielderActionAngleType) and the header's inline __fpclassifyf/__fpclassifyd vanish. Pass them as helpers and rewrite their definitions and prototypes in base.c to `static inline`; then the base compiles to the target's length. build/.match_grind/pfix.sh does both.
