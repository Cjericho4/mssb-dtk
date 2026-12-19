# menus/menus/stadium_select/stadium_select  (.text 99.87%, 5/6 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| stadiumSelectControls | pending | 99.39 | port loop raw byte/extsb swap (target r5/r6) and port ptr vs mode register; right-wrap phi orientation (target: value r4 = cur+1, `mr r4, r6` from the 0); input-read base and A-press base/value swaps |

## stadiumSelectControls
dead ends:
- Base-pointer cache for g_d_GameSettings plus (gs + 1)[0x50] indexing plus slot removal: 88.34%.
- `(g_d_GameSettings + 1)[0x50]` for the second comparison: tie.
- `rerolling = lbl_803CBCD8[0];` as its own statement (instead of inside the if): 93.73.
- B-press check split into nested ifs: tie.
- `flag = 0` moved into the non-challenge branch: worse.
- Port loop: `int` port value, hand-unrolled compares, `u8 *ports` local, do-while loop, `u8` p and port with an `(s8)` compare, no port pointer (direct `playerNumberByPort[idx]` read and store): all worse or tie.
- A-press value local (`v` or `cur` = menuCursors[0x11] for the `< 6` test and the lock test): tie.
- A-press pointer for all three reads, or assigned at the dispatch entry: 93.79.
- Right-wrap as ternary: 89.83; `++v == 6`: 96.33 (old text); in-memory ++/-- on menuCursors (also through the `cursor` pointer): worse.
- Left/right through a `cursor = &menuCursors[0x11]` pointer per branch: tie.
- A local assigned 0 before the input reads and copied in the right-wrap (`cur = 0; ... if (v == 6) v = cur;`): MWCC propagates the constant, same code as `v = 0`.
- `int v = 0` at the declaration: 94.07.
- Moving each declaration first or last: tie or worse.
- match_sweep (3 rounds on the old text; 1 `--perm` run on the 98.48 text): nothing.
- A 0-holder copied in the right wrap (`if (v == 6) v = z;`, z = 0 at the join): propagated to `li r4, 0` for every z tried (fresh local in each declaration slot, `register`, reused i/flag/cur/r/p, also defined in the B, left or right branch, also defined at the top, used twice, through `*&z` or an inline taking `int *first`). Brute force: one or two `z = 0` statements at every statement position before the dispatch (903 builds): best 98.48. Two defs, one per mode arm, give the target's exact wrap (`mr r4, r6`) but put a `li` in each arm instead of one at the join: 97.8.
- Loops around the dispatch (`do {} while (0)`, `while (TRUE) { ... break; }`, with a def after the use): no change; a real loop hoists the addresses too (69%), so the target's `li` is not loop-invariant motion.
- Default form as a ternary (`menuCursors[0x11] = (v != 6) ? v : next;` or `== 6`): 94.67; `if (v == 6) v = next;` with next the default: 98.29; one-step `v = menuCursors[0x11] + 1`: 99.25.
- Port loop on the 99.37 text: `p == PlayerPorts[i]` 99.32, `*port = p` right after the read 98.50, `BOOL flag` 99.11, while loop tie; every single declaration move (168 builds): only flag last helps.
worked:
- `if ((rerolling = lbl_803CBCD8[0]) != 0)` with the B-press reusing `rerolling`: puts the value in r0 like the target (95.02).
- `port = &Static_Stats_Tables.playerNumberByPort[idx]; p = *port; ... *port = p;` (95.61).
- `mode` local for GameModeSelected reused by the R-trigger test (96.14).
- A-press: `cursor = &menuCursors[0x11]; if (*cursor < 6)`, the lock test reads `cursorToStadIDMapping[*cursor]`, the success path reads `cursorToStadIDMapping[menuCursors[0x11]]` directly. Reproduces the target's reload in the success path (98.11). Case 6 of selectStadiumScreen in this file uses the same `cursor` pointer and `*cursor < 6`.
- Left and right wraps read the cursor into `v` first, then step it (`v = menuCursors[0x11]; v = v - 1;` and `v = v + 1;`); found by decomp-permuter (98.48; either one alone 98.29). `v--`/`v++` or `-=`/`+=` in that form: same.
- Default-then-override for the right wrap: `next = 0;` before the input reads, then `v = menuCursors[0x11]; v = v + 1; if (v != 6) next = v; menuCursors[0x11] = next;` (98.48 -> 99.37). Reproduces the target's `li r6, 0` at the dispatch entry; `v < 6` scores the same. `flag` declared last (99.39).
- Permuter best after ~2.3M tries (score 405 -> 230): add `v = menuCursors[0x11];` after `v = 0;` in the right wrap. Real build 98.48 -> 98.64, but it changes behaviour (the cursor stops at 5 instead of wrapping to 0), so it is not usable. It suggests the target reloads or keeps the cursor value in a register across the wrap; look for an equivalent shape that does that.
measured, not kept:
- `v = 0;` before the input reads and `if (menuCursors[0x11] + 1 != 6) v = menuCursors[0x11] + 1;` in the right branch: 99.07 on top of the A-press pointer (99.25 on the 98.48 text); superseded by the `next` form. The target computes `v = cur + 1; if (v == 6) v = Z;` with Z a separate register holding 0 from the dispatch entry. MWCC propagates Z unless it has two reaching definitions, and every way found to give it two puts extra `li`s elsewhere.
pragmas (modding-priority exception; none raises the score, none committed):
- No change (98.11): opt_propagation, opt_dead_assignments, opt_lifetimes, opt_strength_reduction, global_optimizer, peephole, register_coloring, opt_unroll_loops, opt_dead_code off; optimization_level 3; propagation+dead_assignments; propagation+lifetimes.
- Worse: opt_common_subs off 85.17, opt_loop_invariants off 97.85, scheduling off 76.36, optimization_level 1/2 71.02/88.07, optimize_for_size on 91.49.
- The same switches on the hoisted `v = 0` variant: 99.07 at best (no switch improves it); on `v = rerolling` in the right-wrap: 98.29 at best.
- A 0-valued local (`cur = 0` at the top, before or after the input reads) copied in the right-wrap, under opt_propagation off, propagation+dead_assignments, optimization_level 3 or global_optimizer off: 98.11. The constant is still propagated.
compiler versions (same cflags, whole unit): 2.0, 2.0p1, 2.5, 2.7 = 2.6 (98.11, 5/5 others); 3.0a3 to 3.0a5.2 76.02 (0/5 others). Version is not the lever.
helpers and zero variables:
- a separate 0-valued local of type s32/long/u8/s8/s16/u16/u32/BOOL assigned before the input reads and copied in the right-wrap: 98.11 (the constant is still propagated).
- `nextCursor(int v, T first)` with T s32/long/u8/s8/u32 called with 0: 98.29 (the 0 is folded, the gain is elsewhere); `nextCursor`/`prevCursor` pair 98.11; `nextCursor` with a 0-initialised result local 97.69; one `wrapCursor(v, count)` for both directions 94.58; `stepCursor(&menuCursors[0x11], ±1)` 94.58.
- default-0 forms: `v = 0` before or after the input reads with `if (cur + 1 != 6) v = cur + 1`, or a `next` local tested `!= 6`: 99.07 (gives the target's hoisted li); `v = 0` at the top 96.03; `if (cur < 5)` form 98.52.
- matched twin looked for: fn_2_15A90 in captain_select wraps in memory with a max parameter, a different shape; no other menus file has the `== 6` wrap.
- port pointer through `getPortPlayer(T port)`, T s32/int/u8: 97.17; inputs through `getProcessedInput`/`getNewInput` (s32 or u8): 98.11.
next: the remaining register swaps in the port loop (target gives the port pointer and the raw byte the lower registers) and the input-read base (`add r5` vs `add r3`); for the wrap orientation, a shape where the 0-holder is not a single constant definition but produces one `li` at the join (not found).

## Open questions
- lbl_803CBCD8[0] is the randomizer-active flag and [1] the remaining re-roll count; no names yet.
- Store-back `*port = p` of an unchanged value is in the target (stb after the compares).
