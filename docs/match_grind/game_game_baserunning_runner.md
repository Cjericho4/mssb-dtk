# game/game/baserunning/runner  (.text 99.998%, 77/78 functions matched)
readability pass pending: not recorded per function; check each 100% function before relying on it
| function | status | pct | what is left (one line) |
|---|---|---|---|
| running_triggerSlideOrBodyCheck | pending | 99.94 | under the committed pragma: bodyCheckProbabiliities lis (r7 vs r6) and `* 0x268` mulli (r6 vs r9) |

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
- Base local read once (int/u8/s32) with the base-covered and held/thrown test in a nested `if`: no change; s8: 98.95. Without the index reuse: 99.67.
- Index local typed u32/long/s32/cast: no change; u8/s8/u16: 99.37 (extra clrlwi). Index stored in an existing local (frameDiff, framesToBase, bodyCheckChance), initialised index, `(void)fielderIdx`, self-assignment, do/while(0) or `{}` around the stores: no change.
- Operand-order spellings: `(g_Fielders + i)`, `(i + g_Fielders)`, `i[g_Fielders]`, flat `[0][w * 5 + f]`, `f[row]`: no change.
- `s16*` pointer into fielderAssignedLocationIndex: no change; `&...[base]` then `*p`: 96.20. A `g_FieldingLogic_s*` local for all, forward-block or body references: 93.54 to 99.85.
- Inline helpers: index getter (int param 99.67, s16/u8 param 99.85), probability getter by weights, by runner+fielder pointer or by runner+index: no change.
- Probability read after the stores with a weight local: 98.31; in the `if`: 92.96 (fielder weight load moves after the byte store).
- Diagnosis (temporary pragmas, not committed): `#pragma opt_dead_assignments off` or `opt_propagation off` around this function fixes the g_FieldingLogic/g_Fielders swap and leaves only the probability-table/`* 0x268` pair (bodyCheckProbabiliities lis r6 vs r7, mulli r9 vs r6; 99.94). `optimization_level 3` gives the same 99.94. A `InMemFielder*` local under the same pragma does not fix it. So the target keeps `fielderIdx = g_FieldingLogic.fielderAssignedLocationIndex[...]` as its own assignment, created before the table row and the g_Fielders address, where our build copy-propagates it into `g_Fielders[...]` and the g_Fielders address is numbered first. No source shape tried so far stops that propagation without changing code.
pragmas (modding-priority exception; committed: `#pragma opt_dead_assignments off`, push/pop around the function, 99.85 -> 99.94):
- Alone: opt_dead_assignments off 99.94, optimization_level 3 99.94, opt_propagation off 99.91; no change: opt_lifetimes, opt_strength_reduction, opt_loop_invariants, global_optimizer, peephole off, opt_dead_code off, optimization_level 4; worse: opt_common_subs off 91.52, scheduling off 69.98, optimization_level 0/1/2 62.13/70.81/92.53.
- With opt_dead_assignments off: opt_lifetimes, register_coloring off, opt_dead_code, opt_loop_invariants, peephole, global_optimizer, optimization_level 3, opt_strength_reduction(_strict), opt_unroll_loops, scheduling 750/7400 all stay 99.94; optimize_for_size on 97.75; scheduling 601/603/604 82 to 88; optimization_level 4 99.85; + opt_propagation off 99.91.
- Source shapes under dead/prop/O3: no weight local, int probability, s16 index, row pointer, separate declarations, weight declared first: 99.94. Fielder pointer local 99.64 to 99.70, fielder-weight local 99.61 (99.94 under O3), probability after the stores 98.31, probability before the index 99.79, no index local 95.03, base local 99.13.
- match_sweep plain and --perm with the pragma in place: no gain.
- Also under dead/O3 (99.94, prop 99.91): fielder pointer local after the probability read, reversed separate declarations, flat `(&tbl[0][0])[w * 5 + f]`, int weight local, TRUE for bodyCheckResult. An s8 base local read after the probability: 96.76.
next: Find a natural shape that keeps the index assignment alive (not copy-propagated): a use the optimizer cannot substitute, such as the index being live into another block, or a store between the assignment and a use that may alias g_FieldingLogic or runner. Measure each against the remaining probability-table/`* 0x268` pair seen under the pragma probe.

## Open questions
- Identify baseRoundingState values 1 and 2. The overrun stage uses a separate enum.
- The `#pragma dont_inline on`/`reset` bracket around the chain-chomp and force-out helpers (old names running_chainChompSprintRelated, running_ForceOutStateRelated) is kept by measurement. Without it MWCC inlines both into their callers. The original source shape is unknown.
- Identify the signed byte at g_RunningLogic +0x1F. The runner sets it to -1 at the start of a play.
- GameScoresControlsStruct 0x9C is an s16 RBI counter, reached through `_pad_50[0x4C]`. Not modelled.
- tagUpInd is compared against 3 in four places, but TAG_UP_TYPE defines only 0..2. The enum is incomplete. No value invented.
- Session 1 note: running_transferRunnerToNextIndex writes order[4] on a four-int array. Later logs do not revisit this.
