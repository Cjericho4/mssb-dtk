# game/game/minigame/minigame_hud  (.text 99.98%, 67/70 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| minigameHudBodPitchRoulette | pending | 99.99 | The add at +0x574 uses the saved minigame base in r31. The target uses r3. |
| minigameHudWallBallScoreboard | pending | 99.44 | The scene pointer gets r19 instead of r21. The slot and character registers also differ. |
| minigameHudCcsScoreboard | pending | 99.73 | The score leader pointer and loop index use opposite registers. |

## minigameHudBodPitchRoulette
worked:
- Use the minigame pointer to index the current AI flag.
dead ends:
- Route the whole input loop through the pointer. Cache the roster ID or human count.
- An inline helper for both AI checks uses r7 for the minigame base. A slot temporary does not restore r3.
next: Check whether the input loop keeps the minigame address live across the pitch selection.

## minigameHudWallBallScoreboard
dead ends:
- Reorder local declarations, hoist the leader pointer or use a separate player index.
next: Try a helper that takes the play-order slot and configures one player icon.

## minigameHudCcsScoreboard
worked:
- Keep a pointer to the leader’s displayed points across the loop.
dead ends:
- Reorder declarations. Use a separate loop index or a local score difference.
next: Compare the live ranges of the two scoreboard loops.
