# game/game/minigame/minigame_hud  (.text 99.89%, 57/62 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| minigameHudResultsScene | pending | 99.35 | The anchor pointer and stats offset use opposite registers. The final UI frame store differs. |
| minigameHudHighScoreTable | pending | 98.05 | The target loads the frame and icon tables inside each branch. |
| minigameHudBodPitchRoulette | pending | 99.99 | The add at +0x574 uses the saved minigame base in r31. The target uses r3. |
| minigameHudWallBallScoreboard | pending | 99.44 | The scene pointer gets r19 instead of r21. The slot and character registers also differ. |
| minigameHudCcsScoreboard | pending | 99.73 | The score leader pointer and loop index use opposite registers. |

## minigameHudResultsScene
worked:
- Share one index across the two display loops.
dead ends:
- Access all tables through one struct or index the anchors directly.
next: Check how the compiler formed the local data base for the anchor table.

## minigameHudHighScoreTable
dead ends:
- Move the pointer declarations or access the tables through a single descriptor struct.
next: Check the original data split. The descriptor block is in minigame_models.c before its final jump table.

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
