# game/game/minigame/minigame_hud  (.text 99.99%, 67/70 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| minigameHudBodPitchRoulette | pending | 99.99 | The add at +0x574 uses the saved minigame base in r31. The target uses r3. |
| minigameHudWallBallScoreboard | pending | 99.82 | The score leader pointer and the loop index swap r19 and r22. |
| minigameHudCcsScoreboard | pending | 99.73 | The score leader pointer and loop index use opposite registers. |

## minigameHudBodPitchRoulette
worked:
- Use the minigame pointer to index the current AI flag.
dead ends:
- Route the whole input loop through the pointer. Cache the roster ID or human count.
- An inline helper for both AI checks uses r7 for the minigame base. A slot temporary does not restore r3.
- Reading the AI flag through g_Minigame directly (99.22) gives the target's instructions with the base in r7 and the temporaries one register lower. Every spelling of the direct read compiles to that code: pointer arithmetic, a slots or flag-array pointer, a block-scope minigame pointer, reassigning the pointer, a roster local.
- All eight mixes of pointer and direct access for the human count, AI flag and roster ID: the current one is best. The pointer in the input loop's roster or AI test: 98.12 to 99.00.
next: The target forms the g_Minigame address once in r3 for the condition and reuses it for the roster ID read ahead of the input loop. The direct form does the same but colours that base last. Find what makes it the first register chosen.

## minigameHudWallBallScoreboard
worked:
- Declare the scene before the score pointer. Keep a pointer to the leader’s displayed points across the loop.
dead ends:
- A second index for the startup icons fixes the register assignment but moves the first six instructions of the update loop.
- A second index for either startup loop alone: same code. For both (u32 or int, three declaration positions, block scope): 96.20 to 96.55.
- `--perm` sweep over shown, leader, leaderPoints, flag, slot and i (120 orders): no gain.
next: Compare the index and leader pointer lifetimes with minigameHudCcsScoreboard.

## minigameHudCcsScoreboard
worked:
- Keep a pointer to the leader’s displayed points across the loop.
dead ends:
- Reorder declarations. Use a separate loop index or a local score difference.
- State 1 in a static inline that returns the changed flag (nine declaration orders of its locals), with or without state 0 in a second one: 95.61 to 95.74.
- The three loop counters taken from i, a second u32, flag, n or leader (74 assignments): 99.73 at best, the same as now.
next: Compare the live ranges of the two scoreboard loops.
