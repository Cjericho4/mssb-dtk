# game/game/minigame/toy_field_hud  (.text 99.996%, 25/26 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_3_EC014 | pending | 99.96 | The first hazard sound keeps the stadium ID in r28 in the target and r24 here. |

## fn_3_EC014
dead ends:
- Changing the stadium index type, expanding the sound helper and passing the stadium as a parameter do not give the target register.
- A local minigame pointer for the reel state, target, event or position either moves more registers or has no effect.
- Moving the symbol local and using separate counters for the three reels do not help.
dead ends:
- Deriving both sound offsets from one ID and changing voice, volume and reverb temporaries left the first call unchanged.
- Extracting helpers for stopping the reels, starting the reels and assigning icons did not change the stadium register.
next: Compare the first sound call with other slot machine states that keep a settings pointer live across the switch.

## Open questions
- The direction codes in `dir` (-1 none, 2/5 + 1/2) and the `4` argument to getAnimRelatedCoordinates have no enum.
