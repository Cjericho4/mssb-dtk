# game/game/practice/free_fielding_practice  (.text 99.31%, 7/8 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| freeFieldingPracticeSwitcher | exhausted | 95.37 | case 3: target keeps team in r8, with `mulli team,0x50` scheduled after the currentBatterPerTeam load. Ours computes it early in r4 |

## freeFieldingPracticeSwitcher
dead ends:
- No locals, full expression: 94.95. Batter local dropped: same.
- s32 or u32 locals: same.
- Static inline helpers (batter slot, rosterCharID(team, slot), currentBatterCharID(team), (void)): all same.
- teamBatting, slot and charID locals in that order: same. The expression is canonicalized.
next: field types in GameLogic (int vs s32) would be a header-wide change. Untested.

## Open questions
- None recorded.
