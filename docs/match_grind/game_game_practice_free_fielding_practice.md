# game/game/practice/free_fielding_practice  (.text 99.80%, 7/8 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| freeFieldingPracticeSwitcher | pending | 98.63 | case 3: same instructions, registers differ. The target has the g_GameLogic base in r7, team in r8, the roster base in r5 and teamBatting in r4; ours has r6, r5, r4 and r0 |

## freeFieldingPracticeSwitcher
dead ends:
- No locals, full expression: 94.95. Batter local dropped: same.
- s32 or u32 locals: same.
- Static inline helpers (batter slot, rosterCharID(team, slot), currentBatterCharID(team), (void)): all same.
- teamBatting, slot and charID locals in that order: same. The expression is canonicalized.
- With the single-expression form: a row pointer into the batting order, a separate slot local, a GameControlsStruct pointer, a charID local, a teamBatting local: 95.37. `team` reused for the roster slot, or one local for team, batter and slot: 94.68.
- With the reused batter local: a teamBatting local at four positions, the charID in `batter`, `team` or its own local, both declaration orders with separate assignments: 98.63. The roster slot or charID in a static inline (reuse kept inside), the whole case in a static inline (two declaration orders), a helper taking the team: 98.63. A roster row pointer local at five positions: 98.42.
- With the reused batter local: teamBatting or the fielding team read through `(u32)` or `(int)(u32)` casts (a new variable in shadow_map's fn_800BDFE0), a u32 teamBatting local, a two-parameter static inline (team, batting), slot and roster helpers nested or fed from locals, the team assigned inside the first index, an s16 charID local: 98.63. An s16 or u8 teamBatting local: 97.58.
worked:
- Reuse `batter` for the roster slot in its own statement (`batter = ...Mapping[team][batter][0];`). The `mulli team, 0x50` is then scheduled after the currentBatterPerTeam address is formed, as in the target (95.37 to 98.63).
next: The target loads teamBatting into r4 right after team and keeps the batter and slot in r0; ours keeps teamBatting in r0. Look for a form where teamBatting is a named value read before the batter. Field types in GameLogic (int vs s32) would be a header-wide change. Untested.
