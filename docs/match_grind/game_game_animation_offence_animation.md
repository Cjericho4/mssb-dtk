# game/game/animation/offence_animation  (.text 99.52%, 5/6 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| animateOffence | exhausted | 99.42 | main loop: i and runnerObj are swapped (r23 and r24) |

## animateOffence
dead ends:
- runnerObj reuses a function-scope obj; runnerObj at function scope in each declaration position; i and obj declaration order: no change.
- s32 i: no change.
- runnerObj assigned after runner: 99.06.
- `!i` instead of `i == 0`: no change.
- The three hide loops as a static inline helper, with and without reset and AnimBlr: 98.66. The helper's loop unrolls with a different base register.
- `g_Runners[i].field` instead of a runner pointer; dropping the s8 animation local: no change.
next: none logged.

## Open questions
- None recorded.
