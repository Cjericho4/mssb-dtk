# game/game/minigame/wall_ball  (.text 99.98%, 28/29 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| wallBallInitializeValues | pending | 99.78 | participant loop: j and fielderIndex swap registers (target j r11, fielderIndex r9; ours the reverse). All else matches |

## wallBallInitializeValues
dead ends:
- Coin loop as while, with j, with a pointer local, with `!=`, as a static inline helper, with a block-scoped s32 counter.
- `s32` for both i and j, or j declared after i (lower).
- Participant body: no fielderIndex temp (91.2), temp initialised at declaration (same), stores reordered (96.3), `playOrder[j++]` (95.3-97.0), `j = fielderIndex - 1` (89.9), s8/s32/u32 fielderIndex (same), `2 + j` (same), j counting from 2 (90.3), `continue` form (same), fielder pointer local like piranha_panic/star_dash (99.28), fielderIndex declared at function scope (99.59-99.78).
- j as u8 (90.1), s8 (95.6), u32 after i (99.59).
- `for (j = 0, i = 0; ...)` (same as `j = 0;` before the loop).
- Wall loop with stores reordered (97.5-97.6).
- match_sweep with --perm: nothing.
worked:
- `s32 i` (int j): keeps the vestigial `cmpwi i,100; bge` guard on the coin loop (docs/matching/loops.md).
- Coin loop through `g_Minigame.coinState[i]`: 97.94.
- Special-wall loop as `(&g_Minigame.wallBallSpecialWallPos)[i]`: 98.02.
- Wall loop without the `wall` pointer local (`WALL_BALL_WALL(i)->...`): 99.76.
- `for (i = 0, j = 0; ...)`: 99.78.
next: participant loop body inside a static inline taking i and j, or a do/while over j.

## Open questions
- AI state values 0-9 for `wallBallAISwitchVar` and throw types 0-3 (perfect, overcharge, charge, curveBall) are used as raw numbers. The log only has Ghidra's names for them. Check whether an enum exists before adding one.
- Wall state byte `_28` takes 0, 3 (standing) and 4 (broken) as raw numbers; no enum exists.
- `callSfx(0x2E1)` / `callSfx(0x2F4)`: no SFX enum exists.
- `wallBallSpecialWallPos` (0x1A7C) and `_1A7D` are written as a 2-entry array here and indexed as one at lines 865 and 922; the header has two scalars.
- Struct byte 0x2B (`pad` in `WallBallWallStruct`) has no observed access in this file. Field names in that struct are working names, not confirmed.
- The log records no readability pass for the other 22 functions at 100%. Their status is unknown.
