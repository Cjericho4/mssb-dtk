# game/game/minigame/toy_field_hud  (.text 100.00%, 25/26 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_3_EC014 | pending | 99.96 | The first hazard sound keeps the stadium ID in r28 in the target and r24 here. |

## fn_3_EC014
dead ends:
- Changing the stadium index type, expanding the sound helper and passing the stadium as a parameter do not give the target register.
- A local minigame pointer for the reel state, target, event or position either moves more registers or has no effect.
- Moving the symbol local and using separate counters for the three reels do not help.
- Deriving both sound offsets from one ID and changing voice, volume and reverb temporaries left the first call unchanged.
- Extracting helpers for stopping the reels, starting the reels and assigning icons did not change the stadium register.
- Helper rewritten in the sta_c2 `palacePlayHazardSfx` if/else shape (`vol` local), with one sound ID (`id * 2` offsets), with a stadium getter, or voice declared first: byte-identical.
- Case 1 voice in a block or function-scope local, `u8` stadium paired with the voice local, and `scene->state` stored first: no help or worse.
- `count` as s32/u16/u8 or declared first, `i`/`count` as int, `frame` at function scope, a second `next` local in the icon loop: same or worse, stadium stays r24.
- `else switch`, nested ifs in the cleanup block and in case 1, cases 7 and 8 merged or `default`, no inner `case 3`, `for` loops in case 0/1/icon loop, `++reelPos >= 7`, reelHudStage store before the `i == 2` stop: same or worse.
- A `&g_Minigame` getter for the turn-end check: byte-identical.
- tools/match_sweep.py plain run: nothing improved.
- One static inline per state, each owning its counters: state 1 alone, state 3 alone or both: same code. State 0: 99.84. Any set that includes state 2 (either declaration order of its counter and count): 99.08; with state 0 as well 98.70.
- Sound helper with the stadium read at each use (96.79, five more functions change), through a `(u8)` or `(s8)` cast (99.83, 98.65), declared and assigned separately in either order, or passed as a parameter to a second copy of the helper used only in case 1; a voice local for the case 1 store: same code. `scene->state = 2` before the sound: 99.00.
- Identity inline `readU8(u8*)` for the stadium read (int or u8 local: 99.73), the turn-end flag or the game mode: same code. Permuter, about 6,600 tries and then about 39,000 more from the current source (base 30): nothing below the base score.
next: Stadium shares r24 with the pre-switch g_Minigame base in ours, r28 with case 2's settings pointer in the target; small test files show case-local values take the colour of values from other cases, so look for a source difference in how g_Minigame is addressed before the switch (turn-end check) or in case 2/3/6.

## Open questions
- The direction codes in `dir` (-1 none, 2/5 + 1/2) and the `4` argument to getAnimRelatedCoordinates have no enum.
