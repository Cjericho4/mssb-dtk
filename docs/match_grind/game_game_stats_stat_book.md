# game/game/stats/stat_book  (.text 99.45%, 9/11 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| statBook_update | pending | 99.55 | state-4 `done` lives in r30 in the target. The target initialises done to 0 before the first `animRelated[0xD2] = 0` store, then reuses r30 for every constant-0 store in states 0-2. Ours still uses `li r0` for the later zero stores |
| compileStatsForBook | pending | 98.15 | no attempts logged in this file |

## statBook_update
dead ends:
- `done` moved to function scope with an initializer, any declaration position: unchanged (the initializer sinks).
- `animRelated[0xD2] = done = 0;` chained: 99.43. Only the first store uses r30; the later zero stores still use `li r0`. This is the lead, see next.
- `done` and the wrapped flag merged into one top-level variable: 99.07.
- Storing `done` instead of UI_PLAY_STOP: 99.54, no gain.
next: make the later constant-0 stores in states 0-2 reuse the register of the chained init.

## compileStatsForBook
next: none logged.

## Open questions
- None recorded.
