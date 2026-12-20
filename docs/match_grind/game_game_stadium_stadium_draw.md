# game/game/stadium/stadium_draw  (.text 99.96%, 23/24 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| inningScoreDisplayRelated | exhausted | 99.65 | The target forms the g_Scores base before it clears the home-row offset. |

## inningScoreDisplayRelated
dead ends:
- Moving the offset reset into the loop header or the preceding branches preserves the order or changes more instructions.
- A separate offset for the home row, alternate widths, cached score fields, inline getters and a local scores pointer do not resolve the swap.
- Caching the inning positions and changing declaration order do not help.
- The swap is a scheduling tie: in the preheader of the home-row loop (after `addi r18,&bottomInnings`, `lis g_Scores`), the target issues the hoisted `addi r15,g_Scores@l` before `li r27,0`; ours issues the `offset = 0` first.
- lastInning as a ternary (99.44), `!= 0` arms swapped (97.74), `while` loop, `lastInning > firstVisibleInning`, `for (offset = 0; ...)`: same or worse. `offset = 0` before the if (99.24) or straight after the away loop (99.23): worse.
- A g_Scores pointer local for the home section (assigned before or after the reset, or for everything after the away loop): 96.8 to 97.6. A `s16 *pos = bottomInnings[stadium]` row pointer: 97.70.
- outline written as default-FALSE then if (98.74), as a ternary (97.67), with the compares swapped (99.61, 99.57): worse.
- tools/match_sweep.py plain run (120 variants: declaration order, types, compound, loop, invert): nothing improved.
- Small test files: one loop with this shape issues the g_Scores address before the zero (as in the target); with a second stack table whose base is computed in the same preheader, the zero comes first (as in ours). The table base address in the preheader seems to decide it.
- Home loop with `inning` as its offset (set before the loop or in the `for`): same code. `inning` as its counter 97.97; that with firstVisibleInning as the offset 95.96.
- Permuter, about 6,700 tries and then about 28,000 more from the current source (base 60): only ties at the base score.
- `offset = 0` at the start or end of both lastInning arms: 98.77; `for (offset = 0; ...)` on the home loop: same.
worked:
- Use the first visible inning itself for the home loop and s32 for the inning and offset variables.
next: find what keeps the hoisted g_Scores address ahead of the zero when the bottomInnings base is also hoisted into the preheader (for example how topInnings/bottomInnings are declared or indexed). The linked game.rel differs at 0x4F60 and 0x4F64 and in two relocation bytes.
