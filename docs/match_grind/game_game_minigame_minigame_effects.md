# game/game/minigame/minigame_effects  (.text 99.96%, 124/125 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| piranhaPanic_updateBombExplosion | pending | 97.33 | The first ramp folds the divisor address into the float load. |

## piranhaPanic_updateBombExplosion
worked:
- Start the lower endpoint row at 10. Set it to 0 for kind 1. Keep `mgFxTableRow(p)` for the upper endpoint. Both ramps now select the lower row first and load the upper endpoint first. The second ramp matches.
- The table holds signed 32-bit integers. The conversion uses the signed bias at `.rodata+0x3940`. Both ramps use the same float divisor at `.rodata+0x3930`.

dead ends:
- Two calls to `mgFxTableRow` reverse the row order. Naming both rows or passing the endpoints to a difference helper changes the loads.
- On the new row order, try literal and local divisors, a pointer to the constant, a divisor argument and a shared scale helper. Mixing the literal and the static constant can add a second float load.
- Pair the row changes with named integer or float endpoints, signed length casts, different alpha temporaries and a helper for both steps. None gives the first ramp's address calculation and one divisor load together.
- Compare `piranhaPanic_initBombExplosion`. It uses both address forms for the same divisor. Its table indices are constant. The release ring also uses constant indices.

next: Compare the two size calculations with scheduling off in a scratch copy. On the current source this folds both bias addresses too. Trace the lifetime of the first alpha row across the size calculation. Retail uses `addi r7,r5,...` at +0x16C and `lfs f3,0(r7)` at +0x190. Our first ramp uses a displacement load. The target is 255 instructions. Ours has 254.
