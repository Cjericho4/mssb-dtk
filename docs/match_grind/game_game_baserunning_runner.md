# game/game/baserunning/runner  (.text 99.31%, 58/78 functions matched)
readability pass pending: not recorded per function; check each 100% function before relying on it
| function | status | pct | what is left (one line) |
|---|---|---|---|
| runnerAI_checkRunnerAheadBlocking | pending | 95.24 | float-constant address loads hoisted out of the loop; target does not hoist them (session 1 note, not logged as fixed) |
| running_overrunBaseControl | pending | 95.27 | none logged |
| running_updatePosition | pending | 95.91 | a second dead-sqrt plus velocity-sqrt block later in the function is unexplained |
| running_updateEligibleToScore | pending | 97.61 | none logged |
| running_calcFramesToClosestBases | pending | 97.94 | none logged |
| running_lerpBetweenBases | exhausted | 98.41 | every hypothesis tried |
| running_endFrame | pending | 98.43 | none logged |
| running_liveBall_AI | pending | 98.54 | none logged |
| running_setDefaultRunners | pending | 98.79 | stack frame: ours saves r25-r31 (0x40), target r26-r31 (0x30) |
| running_triggerSlideOrBodyCheck | pending | 99.04 | none logged |
| running_updateMovementRestrictions | pending | 99.04 | none logged; goto kept |
| running_liveBall_human | pending | 99.06 | none logged |
| running_updateBasesEarned | pending | 99.50 | none logged |
| runnerAI_ballThrownDecision | pending | 99.52 | none logged |
| running_atBatSteals_checkForPerfect | pending | 99.54 | none logged |
| ccs_running_main | pending | 99.68 | none logged |
| runnerAI_ballHeldDecision | pending | 99.83 | none logged |
| running_updateBaseArrival | pending | 99.91 | r6/r7 numbering and one ble/bge at the groundVelocity[0] compare |
| running_calcSpeedVariables | pending | 99.92 | none logged; goto kept |
| runnerAI_flyBallDecision | pending | 99.92 | none logged |

## runnerAI_checkRunnerAheadBlocking
worked:
- `u8 nextBase` (+0.07)
next: check the float-constant hoist against the target asm (session 1 note)

## running_overrunBaseControl
dead ends:
- removing or moving the denom local: no effect

## running_updatePosition
dead ends:
- early returns at all 7 sites in place of the shared tail: 88.95 (worse, duplicated tail)
- `do { ... } while (0);` with `break` vs `goto end`: byte-identical (kept the do-while form)
- `baseOfFailedBodyCheck` read through an s8 local: no change
worked:
- dead `dolsqrtf2(dz*dz + dx*dx)` in the run-to-dugout stage 0 block, placed before `dx = runner->velocity.x`: 89.96 -> 90.18
- explicit `(s8)` casts on both `baseOfFailedBodyCheck` reads: 92.60 -> 92.74 (matches target `lbz; extsb.; blt; extsb`)
next: the target has a second dead-diff plus velocity-sqrt pattern later (fields 0x48/0x50/0x8/0x0, then 0x18/0x20, reusing stored nextBaseCoordinates). Find the source line it corresponds to.

## running_updateEligibleToScore
dead ends:
- direct field reads in every loop condition (no locals): 77.25
- only `contact` kept as an int local, rest direct: 80.49
- both variants also regress the three auto-inlined callers: ccs_running_main 96.69 -> 92.94/93.78, running_endFrame 97.33 -> 80.96/84.44, running_main 97.72 -> 94.97/95.59
worked:
- int `contactResult` and u8 landingZone/ballZone/infieldFly/ballState hoisted before the loop: 82.94 -> 96.65

## running_endFrame
worked:
- int `contact` local and load order contact, landingZone, ballZone, infieldFly, ballState: 94.38 -> 96.37

## running_calcFramesToClosestBases
worked:
- first half compares the field and assigns `velocity` inside the if: 92.78 -> 95.68

## running_atBatSteals_checkForPerfect
worked:
- both window bounds computed into int locals before the compare: 92.57 -> 99.54

## running_lerpBetweenBases
dead ends:
- `dz` declared before `dx`: 79.09
- row pointer: 34.09
worked:
- `dx *= t; dz *= t;` then separate adds (target has no fmadds): 64.09 -> 98.41
next: none (exhausted)

## running_liveBall_AI
worked:
- `possibleRunnerAIRelated(i, closest)` (old name) and `runnerAI_updateUnusedBaseHoldFlag(i)` calls replace hand copies: 95.42 -> 96.39
- `runnerAI_getFastestFielderToBall(&fielder)` call replaces a hand copy: 95.29 -> 95.42
- `numberOfThrowsDuringPlay >= 1`

## running_setDefaultRunners
dead ends:
- zero/one/slide locals turned into literals: no effect
worked:
- `forcedToAdvanceInd` x3 folded into a loop; `running_placeRunnerOnBase(i, i)` call
- ballX/ballZ/maxStamina locals inlined; chem loop uses `i` and `g_Runners[i]`
- pre-loop g_RunningLogic stores before the g_Runners[0].position stores
- wrong field fixed: 0x12 is nOffensivePlayersAtStartOfPlay
- 0x15 flag written as `x = 0; if (_02 & 0x1000) x = 1;`
next: find the source change that drops the frame from 0x40 to 0x30 (ours keeps r25 live)

## running_updateMovementRestrictions
dead ends:
- structured flag guard instead of `goto next`: 97.70 (session 1), 97.79 (session 2), vs goto 98.92 / 99.02

## running_liveBall_human
dead ends:
- `running_setDesiredDirection(i, dir)` calls in place of `if (rosterID >= 0) runningDirectionDesired = X`: 94.92. These checks are hand-written in the target.

## running_updateBasesEarned
worked:
- `_10++` placed after the `_00 |=` store: 95.16 -> 96.83

## ccs_running_main
worked:
- helper call in place of the inline check; distance split into dx*dx / dz*dz statements: 96.05 -> 96.69 (before later changes)

## running_calcSpeedVariables
dead ends:
- structured lead-off form instead of `goto finish`: 96.41 vs 99.19

## running_updateBaseArrival
dead ends:
- `0.5f < x` and `!(x <= 0.5f)` forms: both worse than `> 0.5f`
worked:
- `wrapAllowed` BOOL declared FALSE at top and set TRUE by `if (mode == SPRINT)`
- actionCode tests written `!= 0` with the newBase assignment in the else (branch polarity)
- compares written in the target operand order; baseStandingOn block reads fractionalBasesRan directly
- combined: 87.35 -> 99.89
next: r6/r7 numbering and one ble/bge at `0.0f == groundVelocity[0] && percent > 0.5f`

## Open questions
- The `#pragma dont_inline on`/`reset` bracket around the chain-chomp and force-out helpers (old names running_chainChompSprintRelated, running_ForceOutStateRelated) is kept by measurement. Without it MWCC inlines both into their callers. The original source shape is unknown.
- Header gaps: g_RunningLogic offsets 0x0E, 0x15 and 0x1F have no named members. Offset 0x12 is nOffensivePlayersAtStartOfPlay.
- GameScoresControlsStruct 0x9C is an s16 RBI counter, reached through `_pad_50[0x4C]`. Not modelled.
- tagUpInd is compared against 3 in four places, but TAG_UP_TYPE defines only 0..2. The enum is incomplete. No value invented.
- Session 1 note: running_transferRunnerToNextIndex writes order[4] on a four-int array. Later logs do not revisit this.
