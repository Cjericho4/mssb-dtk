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
- Table shape: `[5][5]`, `[28]` or `[]` indexed `w * 5 + f`, a row struct, a row pointer before or after the index, a table pointer local. All give the same code.
- Locals in the block: no weight local, weight first, probability declared first, s16/u8/s8/int index, int/s32 weight or probability, a fielder-weight local, all three at function scope. No change.
- Probability tested inline in the `if`, read after the two stores, or `>` with the call second: worse (92.96 to 98.31).
- Swapping the two fielder stores: 99.12. `fielder` or `fielders` pointer locals: no change, or 99.64.
- Condition: swapping the `==` operands (99.82), `< 10` (99.83), dropping `!= FALSE`, nesting the fielder test in its own `if`, an inline BOOL or u8 predicate for the held/thrown test. No gain.
- Static inline helpers for the whole body-check block, for the index, weight and stores, or for the table lookup: no change.
- An `int`/`u8` base local for the index: no change.
- Sweep, plain and `--perm` (all 120 orders of the leading locals): no gain.
- Diagnosis: the swap does not move when the code after the block is removed (the force-out tail, the if/else after RandomInt_Game, the camera call), so it is decided inside the block. Removing the base-covered test or the held alternative does change the colouring, so the earlier `g_FieldingLogic` uses feed into it.
- A fielder pointer stepped from g_Fielders or reassigned (99.64), the fielder weight read first into a local (same, or 99.55 with the stores moved up), the index local reassigned from the base (99.76).
- The fielder index reusing framesToBase or frameDiff, and the probability reusing frameDiff, framesToBase, bodyCheckChance or direction (16 combinations): same code. The fielder index in `direction`: 99.37.
next: The live-in values are base in r7 and g_FieldingLogic in r5 from the base-covered test. Try source shapes that change how the base-covered test and the held/thrown alternatives read `runner->baseRunningTowards` and `g_FieldingLogic` (for example a base local read once before the condition for the tests and the index; the target still reloads it for the bodyCheckBase store), measured together with the stores-first order.

## Open questions
- Identify baseRoundingState values 1 and 2. The overrun stage uses a separate enum.
- The `#pragma dont_inline on`/`reset` bracket around the chain-chomp and force-out helpers (old names running_chainChompSprintRelated, running_ForceOutStateRelated) is kept by measurement. Without it MWCC inlines both into their callers. The original source shape is unknown.
- Identify the signed byte at g_RunningLogic +0x1F. The runner sets it to -1 at the start of a play.
- GameScoresControlsStruct 0x9C is an s16 RBI counter, reached through `_pad_50[0x4C]`. Not modelled.
- tagUpInd is compared against 3 in four places, but TAG_UP_TYPE defines only 0..2. The enum is incomplete. No value invented.
- Session 1 note: running_transferRunnerToNextIndex writes order[4] on a four-int array. Later logs do not revisit this.
