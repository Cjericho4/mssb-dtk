# game/game/minigame/minigame_winner_spotlight  (.text 99.98%, 6/7 functions matched)
| function | status | pct | what is left (one line) |
| minigameWinnerSpotlight_queue | pending | 99.91 | first overlay pointer lands in r25 (reusing the &sOverlays base) where the target uses r12 |

## minigameWinnerSpotlight_queue
dead ends:
- declaration order of the function locals and of the four per-beam locals (all 24 orders), int/s32 on i
- overlay as block-scoped, initialised in its declaration, reused for the beam base and the addDrawCallback argument
- getOverlay as `sOverlays + i`, as a macro, with a local, with an int-cast index; `&sOverlays[drawBufferIndex]` written out at all three sites
- reading the texture pointer and dimColor into locals before or after `overlay = getOverlay()` (90.80-99.83)
- every ordering of the beamHeight line and the three overlay stores (best equal, rest lower)
- `beamHeight` computed before `overlay = getOverlay()` (92.24)
- first block as a static inline helper taking count or the overlay pointer (92.24-93.91)
- beam base declared before `used`, or assigned after the declarations
worked:
- dropping the oneBeamOffsets/twoBeamOffsets/threeBeamOffsets locals for `&sSettings.coords[k]` in the switch (97.96 -> 99.79)
- writing the beam fields straight from `coords->...` with `coords++` at the end instead of copying x/y/colors into locals first (99.79 -> 99.91)
- dropping the `settings` and `slot` pointer locals (score unchanged, reads as `sSettings.beamHeight` / `sState.dimColor`)
next: find what keeps the sState base (r12) live past the overlay add in our IR
