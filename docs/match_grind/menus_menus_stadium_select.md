# menus/menus/stadium_select  (.text 99.16%, 5/6 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| stadiumSelectControls | pending | 96.14 | register choice in the port loop (flag r10, ptr r8) and the input dispatch: target holds a 0 in r6 from the dispatch entry for the right-wrap and reloads menuCursors[0x11] in the A-press success path |

## stadiumSelectControls
dead ends:
- Base-pointer cache for g_d_GameSettings plus (gs + 1)[0x50] indexing plus slot removal: 88.34%.
- `(g_d_GameSettings + 1)[0x50]` for the second comparison: tie.
- `rerolling = lbl_803CBCD8[0];` as its own statement (instead of inside the if): 93.73.
- B-press check split into nested ifs: tie.
- `flag = 0` moved into the non-challenge branch: worse.
- Port loop: `int` port value, hand-unrolled compares, `u8 *ports` local: all worse.
- Cursor local for the A-press (`v = menuCursors[0x11]; if (v < 6) ... map[v]`): tie.
- Right-wrap as ternary: 89.83; `++v == 6`: 96.33 (0.2, not kept, noise-level form change); in-memory ++/-- on menuCursors: worse.
- match_sweep (3 rounds on the current text): nothing.
worked:
- `if ((rerolling = lbl_803CBCD8[0]) != 0)` with the B-press reusing `rerolling`: puts the value in r0 like the target (95.02).
- `port = &Static_Stats_Tables.playerNumberByPort[idx]; p = *port; ... *port = p;` (95.61).
- `mode` local for GameModeSelected reused by the R-trigger test (96.14).
measured, not kept:
- `v = 0;` before the input reads and `if (cur + 1 != 6) v = cur + 1;` in the right branch: 97.10, reproduces the target's hoisted `li r6, 0`; unnatural. Evidence that the original has a variable that is 0 at the dispatch entry and is used for the right-wrap.
next: find the natural variable that is 0 at the input dispatch (e.g. a cursor-delta or "new cursor" local initialised there) and the reason the A-press success path reloads menuCursors[0x11] (target keeps cursor in r4 and &menuCursors in r5).

## Open questions
- lbl_803CBCD8[0] is the randomizer-active flag and [1] the remaining re-roll count; no names yet.
- Store-back `*port = p` of an unchanged value is in the target (stb after the compares).
