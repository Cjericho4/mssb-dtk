# game/game/minigame/minigame_framework  (.text 99.94%, 56/59 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| minigameCharSelectUpdate | pending | 99.85 | Participant comparison at +0x7bc and two control-flow differences in opponent selection. |
| minigames_pickOpponentsAndLoadStats | pending | 99.26 | Register assignments diverge in minigamesAssignOpponents at +0x49c. |
| minigameEndSwitcher | pending | 99.99 | GameSettings difficulty load at +0x874 reverses add operands. |

## minigameCharSelectUpdate
dead ends:
- Reversing the comparison changes the branch but keeps the registers swapped. Splitting the continue tests leaves the branch merged.
- A two-dimensional cast changes the addressing mode. A separate index for the clear loop also changes later code.
next: Check whether the opponent selection loop belongs in an inline helper.

## minigames_pickOpponentsAndLoadStats
dead ends:
- An int loop index enlarges this function. A signed-long cursor does not change the allocation.
next: Test a separate helper for the duplicate check.

## minigameEndSwitcher
dead ends:
- Indexing the raw bytes, caching the level and reusing count each change the register order or the load.
next: Check how the difficulty array maps to the settings struct before changing its type.
