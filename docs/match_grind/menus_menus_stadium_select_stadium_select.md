# menus/menus/stadium_select/stadium_select  (.text 99.96%, 5/6 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| stadiumSelectControls | pending | 99.84 | two spots: input-address register (r5 vs r3) and the right wrap's copy direction (target `mr r4, r6` on ==6, ours `mr r6, r4` on !=6) |

## stadiumSelectControls
remaining differences (objdiff, TARGET | OURS):
- input reads: `add r5, r3, r5` + `lhz r4/r5, 0x4730/0x472e(r5)` | `add r3, r3, r5` + loads through r3. Only the address temp's register differs; the operands match.
- right wrap: target `addi r4, r4, 1; cmpwi r4, 6; bne; mr r4, r6; stw r4` = `v = mc + 1; if (v == 6) v = Z; mc = v;` with Z a register holding 0 (the `li r6, 0` in the dispatch block). Ours `addi r4; cmpwi r4; beq; mr r6, r4; stw r6` (copy on the other arm). The plain `if (v == 6) v = next;` gives the target shape but MWCC folds `next` to `li r4, 0` (one reaching def, constant).
what the tracer showed (mwcc-tools oracle.trace on the current source; object identical to the build):
- Address: idx*6 is the global optimizer's CSE temp @330 (%r50), set in place inside the first read's address. The `add` is a fresh code-generator temp (%r92) coloured early, when only r0 is taken among its neighbours, so it gets r3. %r50 is coloured late beside the lis (r4) and addi (r3) values and gets r5. In `trace.replay`, renumbering %r92 next to %r50 and linking it to the lis and addi values gives the exact target; renumbering alone does not. So in the target one value holds idx*6 and then base + itself (one node with two definitions), and the base's lis/addi are generated before the idx zero-extension.
- Wrap: per-stage listings (`views.stages=listing`) show constant propagation turning `mr v, Z` back into `li v, 0` whenever Z has one reaching `li`, and deletedeadloads then deleting Z's `li`. A plain `if (v == 6) v = 0;` gets `mr v, Z` from the second value numbering only if a `li Z, 0` in the dispatch block still has a use at that point (a temporary zero store there gives exactly `mr r4, r6`). So the target's zero had another use that disappeared after the second value numbering (copy propagation or the allocator's dead-code removal).
worked:
- `s32 v` (the type of menuCursors) puts the incremented cursor in r4 like the target (99.79 -> 99.84). Found by decomp-permuter as `long v`.
- `if ((rerolling = lbl_803CBCD8[0]) != 0)` with the B-press reusing `rerolling`: puts the value in r0 like the target.
- `mode` local for GameModeSelected reused by the R-trigger test.
- A-press: `cursor = &menuCursors[0x11]; if (*cursor < 6)`, the lock test reads `cursorToStadIDMapping[*cursor]`, the success path reads `cursorToStadIDMapping[menuCursors[0x11]]` directly (the target's reload). Case 6 of selectStadiumScreen uses the same `cursor` pointer.
- Wraps as `v = menuCursors[0x11]; v--;` / `v++;` (the gameSettingsControllerInputs twin writes `cursor--` / `cursor++` the same way) (98.11 -> 98.48)
- Right wrap as default-then-override: `next = 0;` just before the input reads, then `if (v != 6) next = v; menuCursors[0x11] = next;`. Gives the target's `li r6, 0` at the dispatch and `mr r4, r6` in the wrap. Found from decomp-permuter's unusable best (which copied a register into the wrap). 98.90 -> 99.79 combined with the twin-style port loop. The position of the `next` declaration makes no difference.
- Declaration order cur, v, mode, flag, input0, input1, cursor, r, i, rerolling (98.48 -> 98.62)
- Port check written like the gameSettingsControllerInputs twin: `PlayerPorts[i] == Static_Stats_Tables.playerNumberByPort[idx]` in an `ARRAY_COUNT` loop, no port pointer or store-back; MWCC emits the store-back itself (98.62 -> 98.76)
- menuCursors and both `cursor` pointers as s32 (captain_select_overlay.c and css_work.h already use s32), with fn_2_15A90 taking `s32 *` (98.76 -> 98.90)
dead ends (current code):
- `if (v == 6) v = next;` with `next = 0` at the dispatch: target shape, but MWCC folds `next` to `li r4, 0` (98.90). Same with `next` as u8/s8/u16/s16/u32/long/char, `next` also used as the left wrap's variable or as the left wrap's lower bound, `cur` or `flag` as the zero, `next = 0` before the mode test or at the top, `idx * 0`. Ternaries on the right wrap: 95.07.
- `next = 0` assigned on both the loop path and the challenge path (two reaching defs): MWCC stops folding and emits `mr r4, r6` like the target, but puts a `li r6, 0` on each path (98.18). So the target's zero needs more than one reaching definition, or a definition MWCC cannot see as constant, while its `li` sits in the join block.
- input address: a `controllerInputStruct *` local (99.22), reads straight from the struct in each test (98.79), reads swapped, `next = 0` after or between the reads, `(int)idx`, every int/u32/s32 mix for input0/input1: none moves the `add` register.
- declaration order with s32 v: moving next, input0, input1 or v to any slot: tie or 99.67.
- pragma probes on the current form and on the `v = next` form (opt_propagation, opt_lifetimes, opt_dead_assignments, opt_strength_reduction, opt_loop_invariants, peephole, opt_unroll_loops, optimization_level 3): none removes either difference, so a function-scoped pragma would not finish this function.
- `static inline s32 wrapNext(s32 v, s32 first)` (++, ==6 -> first) called with `next` or 0: the zero is still folded (98.90).
- matched twins checked: gameSettingsControllerInputs (wraps with a `limit` variable, constant 0), fn_2_15A90 and captain_select's cursor code; none keeps a zero in a register.
- decomp-permuter, about 25 of the 30 minutes used (13 on the old base, 12 on the s32 base, -j 2): only `long v`, nothing after it.
- `v = 0` before the input reads, `int v = 0`, `cur = 0` copied in the wrap: MWCC propagates the constant, same code
- A-press value in `v` or `cur`, cursor declared in the block, `6 > *cursor`, `<= 5`, success path through the pointer: tie or 96.8
- input struct copy like the twin (`controllerInputStruct inputs`, field-wise or whole): 98.46 / 96.26
- 721 declaration orders after the twin loop: none above 98.76 (before the s32 change)
- s32 for cur, r, i: no change
- pragma probes (opt_propagation, opt_lifetimes, opt_dead_assignments, opt_dead_code, opt_strength_reduction, opt_loop_invariants, opt_unroll_loops, peephole, register_coloring, optimization_level 3): none fixes the zero, so the modding exception does not apply yet
- decomp-permuter 5 minutes (before the twin loop): an inline `*port` reader and `(long)6`, both superseded by the twin loop and the s32 typing
- older: the dead ends for the port pointer form, ternary wrap (89.83), `++v == 6` (96.33), in-memory ++/-- (worse), base-pointer caches (88.34)
- zero and input reads copied into both the loop path and the challenge path (so the two tails are identical): MWCC 2.6 does not merge the tails, 93.58. Only the zero on both paths: 98.18 as above.
- single-definition zeros fold in a scratch TU in every form tried: register/const/u8/s8 locals, inline helper parameters, the final value of an unrolled loop counter, a definition in a dead arm, a one-element array (`u32 z[1]`), a local struct field, `do { } while (0)` and `for (;;) { break; }` bodies.
- a global zero store in the join block makes MWCC copy the stored zero (`mr`) as in matchEndGameScreenFunction, but adds a store the target lacks.
- input address, more forms: `idx[Static_Stats_Tables.controllerInputs]`, `(idx + base)->`, `(base + idx)->`, and the twin's field-wise `controllerInputStruct inputs` copy in six declaration positions (field order processed, new: 99.84; with currentHeldInput or new first: 99.67). The `add` stays in r3.
- diagnosis: keeping `idx` live past the reads moves the base to r4 and the `add` still takes r3, so the address takes the lowest free register. The target's r5 means r3 was still in use at register allocation.
- pragma probes, also `opt_common_subs` (82.18 / 84.44) and `global_optimizer`: no change to either difference.
- two-definition address `r = idx * 6; r += (int)&Static_Stats_Tables;` read as `((Static_MSSB_Data *)r)->controllerInputs[0]` (also `r += (int)Static_Stats_Tables.controllerInputs` read through `controllerInputStruct *`, or the base first held in `i`): the target's mulli, add and loads all in r5, but the zero-extension is now generated before the lis, so clrlwi and lis swap r3/r4. Best address form found; the swap costs as much as it gains.
- `r = base; r += idx * 6;`, `r = base + (r = idx * 6)`, one-expression sums: the global optimizer substitutes the base or drops the inner definition as dead, leaving one definition and the add in r3 (with the clrlwi/lis swap).
- first read in the struct form and second through the two-definition `r` (either order): two mulli.
- inline helpers: value accessors and `controllerInputStruct *` accessors on the port; `padAt(off)` / `padAt(base, off)` / `padAt(off, base)` with `off += base`; `padAt(base, port)` with `port *= 6; port += base`: same as base, or an extra `addi 18220` and the swap.
- `int port = idx;` before the reads: same code.
- wrap: `int next[1]` (also s32, u32) with `if (v == 6) v = next[0];` folds like a scalar; `v = next` after the base merge, `next = v; if (v == 6) next = 0;` (extra `mr r0`), plain wrap with `next` stored after: fold or worse. Ternaries on the store or on `v`: branchless, worse.
measured, not kept:
- `v = 0;` before the input reads and `if (menuCursors[0x11] + 1 != 6) v = menuCursors[0x11] + 1;` in the right branch: 99.07 on the old text, gives the hoisted `li r6, 0`; unnatural.
- Using STADIUM_ID_MARIO_STADIUM for zero here still gives a literal load or a copy in the wrong direction.
next: address: a source form where one variable takes idx*6 and then base + itself while the base is generated first, i.e. the base on the left of the expression that assigns idx*6, with that inner assignment kept alive (the global optimizer drops it when the variable is overwritten unread). Wrap: a zero set in the dispatch block whose only other use dies after the second value numbering. The two may be one construct. Permuter time is nearly spent (about 5 minutes left); otherwise needs a fresh reader.

## Open questions
- lbl_803CBCD8[0] is the randomizer-active flag and [1] the remaining re-roll count; no names yet.
