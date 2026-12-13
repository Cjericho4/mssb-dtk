# game/game/minigame/minigame_effects  (.text 99.95%, 123/125 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| starDash_stopAllSparks | pending | 94.29 | The target seeds the loop counter with mr r31,r30. C emits two li instructions. |
| piranhaPanic_updateBombExplosion | pending | 97.21 | The first size ramp needs one extra addi before the 100000.0f load. |

## starDash_stopAllSparks
dead ends:
- An explicit life parameter, a while loop and the second stop helper retained both li instructions. Passing a cast in the call lost 8 bytes.
worked:
- A signed byte index local keeps the target loop size.
- An int index with a signed byte test in starDash_stopSparks preserves both functions. The two zero loads remain.
- A signed byte parameter adds an extsb at +0x208 in sD_UpdateStarAndHolder. The target extends the index in starDash_stopSparks at +0x28.
next: Check whether a shared player traversal helper supplies the initial index.

## piranhaPanic_updateBombExplosion
dead ends:
- Naming the divisor in each branch or at function scope made no difference. A table pointer and a per-particle size helper both moved more loads.
- Split the size endpoints into local variables or use a separate alpha target. Neither form restored the missing address calculation.
worked:
- Use the ten-entry row offset separately for each table read.
next: Compare the ramp expression order with the dust and puff updates. Check the first float load at +0x170.
