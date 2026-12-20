# game/game/stadium/stadium_draw  (.text 99.96%, 23/24 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| inningScoreDisplayRelated | pending | 99.65 | A copy of the shared byInning pointer in the home-row preheader puts `li r27,0` ahead of `addi r15,g_Scores@l`. |

## inningScoreDisplayRelated
dead ends:
- Moving the offset reset into the loop header or the preceding branches preserves the order or changes more instructions.
- A separate offset for the home row, alternate widths, cached score fields, inline getters and a local scores pointer do not resolve the swap.
- Caching the inning positions and changing declaration order do not help.
- lastInning as a ternary (99.44), `!= 0` arms swapped (97.74), `while` loop, `lastInning > firstVisibleInning`, `for (offset = 0; ...)`: same or worse. `offset = 0` before the if (99.24) or straight after the away loop (99.23): worse.
- A g_Scores pointer local for the home section (assigned before or after the reset, or for everything after the away loop): 96.8 to 97.6. A `s16 *pos = bottomInnings[stadium]` row pointer: 97.70.
- outline written as default-FALSE then if (98.74), as a ternary (97.67), with the compares swapped (99.61, 99.57): worse.
- tools/match_sweep.py plain run (120 variants: declaration order, types, compound, loop, invert): nothing improved.
- Home loop with `inning` as its offset (set before the loop or in the `for`): same code. `inning` as its counter 97.97; that with firstVisibleInning as the offset 95.96.
- Permuter, about 6,700 tries and then about 28,000 more from the current source (base 60): only ties at the base score.
- `offset = 0` at the start or end of both lastInning arms: 98.77; `for (offset = 0; ...)` on the home loop: same.
- nlopez99/mssb-decomp `fn_3_4A38` (CC0) built in this unit: 99.65%, the same residual.
- Explicit home pointer `s16* homeRuns; homeRuns = (s16*)&g_Scores + firstVisibleInning;` set before `lastInning = g_Scores.Inning;` (or after `offset = 0;`), read as `homeRuns[21]` at both home sites, stepped by `homeRuns++, firstVisibleInning++` in the `for` or `homeRuns++` at the end of the body: every instruction in the target's order, but as a user local it takes r15 and the target's r15..r22 move up one (54 rows differ, registers only). `firstVisibleInning++, homeRuns++` or `homeRuns++` mid-body: 2 more rows out of order. Declared first: r14 (62 rows). `register`, `u8*`, index form, block scope, set in the `for` init: same register problem.
- homeRuns set in the home preheader (any spelling): the shared start breaks and only `firstVisibleInning << 1` is shared, 76 to 302 rows. An extra `hr2 = homeRuns` copy in the home preheader gives ours again (copy in the third slot).
- firstVisibleInning as a ternary or an if/else: 144 rows (extra `mr r14,r5`). Total and byInning reads as index forms, pointer arithmetic or `->`: same 2 rows. Away loop on firstVisibleInning with the home loop on a saved inning: 151 rows.
- `inning` read after the home loop or in the home preheader moves it into the low registers; read straight after the away loop it keeps its place.
- Probes only: `-opt noprop` or `-opt nocse` stop the sharing, and the home preheader computes its own start; `-schedule off` gives Z L S A B on both sides.
worked:
- Use the first visible inning itself for the home loop and s32 for the inning and offset variables.
next: both loops' strength-reduced byInning walkers start at `&g_Scores + firstVisibleInning*2`, computed once in the away preheader (r23; the away walker is the copy `mr r16,r23`). Ours starts the home walker with a second copy of r23 in the home preheader; allocation removes it, but the first scheduling pass sees it and gives A L Z S B where the target has A L S Z B (A `addi r18,r1,0x94`, L `lis g_Scores`, S `addi r15,g_Scores@l`, Z `li r27,0`, B `add r18,r18,r21`). Find a source shape where the home walker is a compiler temporary that starts as r23 with no copy in that preheader (see docs/matching/loops.md, "Second loop's walker starts as a copy of a shared start"). The linked game.rel differs at 0x4F60 and 0x4F64 and in two relocation bytes.
