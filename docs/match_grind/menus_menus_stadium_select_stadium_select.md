# menus/menus/stadium_select/stadium_select  (.text 99.59%, 5/6 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| stadiumSelectControls | pending | 98.11 | register choice in the port loop (flag r10, ptr r8; raw byte r5, extsb r6) and the left/right wrap (target: address r3, value r4); target holds a 0 in r6 from the dispatch entry for the right-wrap |

## stadiumSelectControls
dead ends:
- Base-pointer cache for g_d_GameSettings plus (gs + 1)[0x50] indexing plus slot removal: 88.34%.
- `(g_d_GameSettings + 1)[0x50]` for the second comparison: tie.
- `rerolling = lbl_803CBCD8[0];` as its own statement (instead of inside the if): 93.73.
- B-press check split into nested ifs: tie.
- `flag = 0` moved into the non-challenge branch: worse.
- Port loop: `int` port value, hand-unrolled compares, `u8 *ports` local, do-while loop, `u8` p and port with an `(s8)` compare, no port pointer (direct `playerNumberByPort[idx]` read and store): all worse or tie.
- A-press value local (`v` or `cur` = menuCursors[0x11] for the `< 6` test and the lock test): tie.
- A-press pointer for all three reads, or assigned at the dispatch entry: 93.79.
- Right-wrap as ternary: 89.83; `++v == 6`: 96.33 (old text); in-memory ++/-- on menuCursors (also through the `cursor` pointer): worse.
- Left/right through a `cursor = &menuCursors[0x11]` pointer per branch: tie.
- A local assigned 0 before the input reads and copied in the right-wrap (`cur = 0; ... if (v == 6) v = cur;`): MWCC propagates the constant, same code as `v = 0`.
- `int v = 0` at the declaration: 94.07.
- Moving each declaration first or last: tie or worse.
- match_sweep (3 rounds on the old text; 1 `--perm` run on the current text): nothing.
worked:
- `if ((rerolling = lbl_803CBCD8[0]) != 0)` with the B-press reusing `rerolling`: puts the value in r0 like the target (95.02).
- `port = &Static_Stats_Tables.playerNumberByPort[idx]; p = *port; ... *port = p;` (95.61).
- `mode` local for GameModeSelected reused by the R-trigger test (96.14).
- A-press: `cursor = &menuCursors[0x11]; if (*cursor < 6)`, the lock test reads `cursorToStadIDMapping[*cursor]`, the success path reads `cursorToStadIDMapping[menuCursors[0x11]]` directly. Reproduces the target's reload in the success path (98.11). Case 6 of selectStadiumScreen in this file uses the same `cursor` pointer and `*cursor < 6`.
measured, not kept:
- `v = 0;` before the input reads and `if (menuCursors[0x11] + 1 != 6) v = menuCursors[0x11] + 1;` in the right branch: 99.07 on top of the A-press pointer, reproduces the target's hoisted `li r6, 0`; unnatural. The target computes `v = cur + 1; if (v == 6) v = Z;` with Z a separate non-constant-propagated register holding 0, so the original has some variable that is 0 at the dispatch entry and has more than one reaching definition (MWCC propagates a single constant definition).
next: find the variable that is 0 at the input dispatch with two reaching definitions; then the remaining register swaps in the port loop (target gives the port pointer and the raw byte the lower registers).

## Open questions
- lbl_803CBCD8[0] is the randomizer-active flag and [1] the remaining re-roll count; no names yet.
- Store-back `*port = p` of an unchanged value is in the target (stb after the compares).
