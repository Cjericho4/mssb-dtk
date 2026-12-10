# game/game/minigame/minigame_fielder_anim  (.text 99.85%, 8/9 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| minigameUpdateResultsScene | exhausted | 99.66 | best-score loop: the out pointer is r7 in the target and r5 in ours, and the i value is swapped. Later lbz 0x1906 uses r19 in the target and r18 in ours |

## minigameUpdateResultsScene
dead ends:
- `values[count++] = i` indexing: 98.27.
- `count++` before `*out++`; `for (out = values, i = 0 ...)`: same.
- out at function scope, in every declaration position, shared by both loops: 99.56.
- s32 for i, k, participants and count: same.
next: none logged.

## Open questions
- None recorded.
