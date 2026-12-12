# game/game/match_setup/match_scene  (.text 99.22%, 13/15 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| pauseOptionList_init | exhausted | 97.68 | The high address of the row table moves before two other loads and the row multiply starts early. |
| pauseOptionList_update | exhausted | 96.03 | The target keeps the option direction in r7 from entry. The current code uses r0 and initializes it after the exit check. |

## pauseOptionList_init
dead ends:
- A typed layout and icon set add an extra copy in the loop. Separate row and icon indices avoid it.
- A u16 row count, explicit mode and options locals or inline row lookups keep or increase the scheduling difference.
- Defining the row and icon tables in this unit does not fix the load order.
next: none

## pauseOptionList_update
dead ends:
- Expanding the direction helper starts the direction at entry but keeps r0.
- Changing the direction width, caching the mode or state, and using explicit per-loop records and frame locals do not give the target allocation.
- Defining the frame and row tables in this unit keeps the register difference.
next: none
