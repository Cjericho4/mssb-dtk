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
next: Check whether the input loop keeps the minigame address live across the pitch selection.

## minigameHudWallBallScoreboard
worked:
- Declare the scene before the score pointer. Keep a pointer to the leader’s displayed points across the loop.
dead ends:
- A second index for the startup icons fixes the register assignment but moves the first six instructions of the update loop.
next: Compare the index and leader pointer lifetimes with minigameHudCcsScoreboard.

## minigameHudCcsScoreboard
worked:
- Keep a pointer to the leader’s displayed points across the loop.
dead ends:
- Reorder declarations. Use a separate loop index or a local score difference.
next: Compare the live ranges of the two scoreboard loops.
