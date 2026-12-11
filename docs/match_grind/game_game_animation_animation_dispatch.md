# game/game/animation/animation_dispatch  (.text 99.92%, 27/29 functions matched)
readability pass pending: not recorded per function; check each 100% function before relying on it
| function | status | pct | what is left (one line) |
|---|---|---|---|
| minigameEndOfGameAnimations | pending | 99.33 | `g_GameLogic` base is r29 in the target and r30 in ours; the 0 / 1 flag and the status byte swap r4 and r5 |
| unsure_updateAnimations | pending | 99.54 | registers in the object loop: the target has the index in r25, slot pointer r24, object r26, frame count r28 |

## minigameEndOfGameAnimations
next: nothing tried yet. The difference is register choice only; start with the declaration order of the locals that hold the flag and the status byte.

## unsure_updateAnimations
next: nothing tried yet. The difference is register choice only; start with the declaration order of the index, slot pointer, object and frame count.

## Open questions
- Enum-shaped values with no enum: the body-check states in `AnimSlot.state` (0, 4, 8, 9) and the animation IDs 0x1A / 0x1B, 0x21 and 0x23..0x25.
