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
- Probes (not kept): case 0, case 2 or case 6 emptied, or the icon loop removed: the stadium stays in r24 every time, so the colour is decided inside case 1. In case 2 the helper's stadium also takes the lowest free callee-saved register (r27); for case 1 to get r28, r24..r27 would have to be busy there, or the target's stadium is a longer-lived or move-related value.
next: the choice is local to case 1, so look for a case 1 source shape that keeps four more values alive across the first sndFXStartEx (r24..r27), or one that makes the stadium a copy of a longer-lived value; two fresh-reader passes have found none, so a person or another model next

## Open questions
- The direction codes in `dir` (-1 none, 2/5 + 1/2) and the `4` argument to getAnimRelatedCoordinates have no enum.
