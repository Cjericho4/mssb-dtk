# game/game/hud/hud_gauges  (.text 99.90%, 14/15 functions matched)
| function | status | pct | what is left (one line) |
| draw_ongoingStarGuageHud | pending | 99.53 | team-star loop: `team` gets volatile r11 and `slot` gets r26; target has slot in r7 and team in r26 (GL/Batter/Ball bases shift by one) |

## draw_ongoingStarGuageHud
dead ends:
- every order of j, stars, team, slot, frame, scene (720 builds); sampled orders of all eleven locals
- int/s32/u32 on every local (sweep `type`); gainTeam/loseTeam/team as s32 alone
- slot block-scoped, as a ternary, as if/else, as `base + j`; stars read before slot; `teamFielding == team`; frame as u16
- `i` reused for the team loop (99.28) or for the j loop (99.53 at every declaration position of `i`)
- star-count search loop as a static inline helper (99.11); search loop indexed by newStars or i (98.56/99.22)
- shared static inline for the 50-record alpha fade (99.53, no change)
- bannerFrame dropped (99.44), block-scoped (99.51), u32 (99.44)
- slot/frame/stars declared in the j-loop block in six orders, or in the team-loop block (99.34-99.53)
- for -> while / do-while on the team, j, i and star-search loops; if/else inversions (sweep)
worked:
- `int j;` declared first and gainTeam as `s32` (99.09 -> 99.53; fixes the scene-walk pointer to r31)
next: start again from the original declaration order (team already r26 there, slot r28, scene-walk r12) and look for a change that gives slot a volatile without moving team
