# game/game/baserunning/runner  (.text 99.996%, 77/78 functions matched)
readability pass pending: not recorded per function; check each 100% function before relying on it
| function | status | pct | what is left (one line) |
|---|---|---|---|
| running_triggerSlideOrBodyCheck | pending | 99.85 | fielder table and body check probability loads use different registers |

## running_triggerSlideOrBodyCheck
worked:
- Read the weight table before writing the result. Reload the destination base from the runner after that byte store.
dead ends:
- A helper for the fielder at a base leaves six register differences.
- A local fielder pointer leaves sixteen differences. A second helper for the weight lookup does not fix the register swap.
next: Check the shape of the body-check probability table and its row type.

## Open questions
- Identify baseRoundingState values 1 and 2. The overrun stage uses a separate enum.
- The `#pragma dont_inline on`/`reset` bracket around the chain-chomp and force-out helpers (old names running_chainChompSprintRelated, running_ForceOutStateRelated) is kept by measurement. Without it MWCC inlines both into their callers. The original source shape is unknown.
- Identify the signed byte at g_RunningLogic +0x1F. The runner sets it to -1 at the start of a play.
- GameScoresControlsStruct 0x9C is an s16 RBI counter, reached through `_pad_50[0x4C]`. Not modelled.
- tagUpInd is compared against 3 in four places, but TAG_UP_TYPE defines only 0..2. The enum is incomplete. No value invented.
- Session 1 note: running_transferRunnerToNextIndex writes order[4] on a four-int array. Later logs do not revisit this.
