# game/game/baserunning/runner  (.text 99.61%, 72/78 functions matched)
readability pass pending: not recorded per function; check each 100% function before relying on it
| function | status | pct | what is left (one line) |
|---|---|---|---|
| running_updatePosition | pending | 95.88 | a second dead-sqrt plus velocity-sqrt block later in the function is unexplained |
| running_triggerSlideOrBodyCheck | pending | 99.04 | none logged |
| running_liveBall_human | pending | 99.06 | none logged |
| running_updateBasesEarned | pending | 99.50 | none logged |
| runnerAI_ballThrownDecision | pending | 99.52 | none logged |
| running_calcSpeedVariables | pending | 99.92 | none logged; goto kept |

## running_updatePosition
dead ends:
- early returns at all 7 sites in place of the shared tail: 88.95 (worse, duplicated tail)
- `do { ... } while (0);` with `break` vs `goto end`: byte-identical (kept the do-while form)
- `baseOfFailedBodyCheck` read through an s8 local: no change
worked:
- Interpolate the X and Z displacement as one VecXZ in running_lerpBetweenBases. The inline copy also improves this function.
- dead `dolsqrtf2(dz*dz + dx*dx)` in the run-to-dugout stage 0 block, placed before `dx = runner->velocity.x`: 89.96 -> 90.18
- explicit `(s8)` casts on both `baseOfFailedBodyCheck` reads: 92.60 -> 92.74 (matches target `lbz; extsb.; blt; extsb`)
next: the target has a second dead-diff plus velocity-sqrt pattern later (fields 0x48/0x50/0x8/0x0, then 0x18/0x20, reusing stored nextBaseCoordinates). Find the source line it corresponds to.

## running_liveBall_human
dead ends:
- `running_setDesiredDirection(i, dir)` calls in place of `if (rosterID >= 0) runningDirectionDesired = X`: 94.92. These checks are hand-written in the target.

## running_updateBasesEarned
worked:
- `_10++` placed after the `_00 |=` store: 95.16 -> 96.83

## running_calcSpeedVariables
dead ends:
- structured lead-off form instead of `goto finish`: 96.41 vs 99.19

## Open questions
- Identify baseRoundingState values 1 and 2. The overrun stage uses a separate enum.
- The `#pragma dont_inline on`/`reset` bracket around the chain-chomp and force-out helpers (old names running_chainChompSprintRelated, running_ForceOutStateRelated) is kept by measurement. Without it MWCC inlines both into their callers. The original source shape is unknown.
- Identify the signed byte at g_RunningLogic +0x1F. The runner sets it to -1 at the start of a play.
- GameScoresControlsStruct 0x9C is an s16 RBI counter, reached through `_pad_50[0x4C]`. Not modelled.
- tagUpInd is compared against 3 in four places, but TAG_UP_TYPE defines only 0..2. The enum is incomplete. No value invented.
- Session 1 note: running_transferRunnerToNextIndex writes order[4] on a four-int array. Later logs do not revisit this.
