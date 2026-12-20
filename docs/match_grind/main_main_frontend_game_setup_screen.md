# main/main/frontend/game_setup_screen  (6/7 functions matched)
readability pass pending: fn_80055798, newMenuRelated

| function | status | pct | what is left |
|---|---|---|---|
| fn_800559EC | pending | 99.19 | Register numbering only: target walk pointer r31, item r30, port r29; ours port r31, item r30, walk r25 |

## fn_800559EC
dead ends:
- declaring done/want inside each case block (98.23)
- case 0x29 playing step as a static inline helper with its own locals: adds a second walk pointer (97.95)
- scene local typed MenuScene* instead of casting the DrawingSceneStruct* at each use (98.09)
- all 24 orders of the four function-scope declarations; `done, want, port, item` is best
- `want = done = 0` and `done = want = 0` in cases 0x29 and 0x2A
worked:
- counters as `want++; done = ...` (first check) and `done += ...` (later checks), like fn_80054910
- cases 0x2B and 0x2C use done/want too: the target compares `(x != FALSE) == 1`
- case 0x2C record index as `firstHandle + 0x2B + sel` (rowRecord(scene, sel, 0x2B)) so it is not folded into the displacement
- declaration order done, want, port, item
types checked (typed SetUpSelection fields); no twin found in the other frontend files.
next: permuter on the walk-pointer / port register order

## Open questions
- `.data` is 4 bytes short. The target has a 4-byte object `gap_08_801000A4` after the jump table.
- Process ids 0x29-0x31 are not in `CHAR_SELECT_PROCESS` (that enum has 0x01-0x21 and 0x38-0x45). Left as literals; likely a game settings screen range.
- The gameSettings bytes used here sit in a SetUpSelection view struct local to this file: 0x36 mode (0/1), 0x37[port] flag, 0x3B[5] and 0x40[5] value tables, 0x45[port][4] and 0x55[port][4], 0x65[port] selected, 0x69[port] target. Placeholder names. The shared GameSettingsScreenState is untouched.
- fn_80054910 leaves `selection` and `previousSelection` uninitialized, as the target does: on row zero the playing step compares whatever r8 and r9 hold. In case 0x30 fn_80054B00 runs just before it; a retail check of 900 input states found the start step loads both values on every path, so r8 and r9 hold them in practice.
- newMenuRelated passes the first option-label frame as `i + 2U`. The target recomputes `i + 2` for each of the two calls; with matching signedness MWCC keeps one copy in a saved register. A cleaner source form that blocks the CSE would be better.
- Numeric element indices (0x106, 0x107, ...) have no enum.
