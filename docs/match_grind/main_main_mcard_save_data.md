# main/main/mcard/save_data  (.text 99.76%, 7/8 functions matched)
| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_800415A8 | pending | 99.64 | Phase 3: `col > 5` jumps straight to the for-i increment; ours breaks and tests `j < 9`. |

## fn_800415A8
Phases 3 and 4 are retry loops: after a fill, the target jumps back to the top of the phase (label + goto, the form match.md allows). Their structured forms scored 95.86 (`if (j != 9) continue` in `while (TRUE)`) and 95.97 (placeInEmptySlot() inline + continue).
hasEmpty is not initialised in the original: retail sets r5 only when it finds an empty slot and tests the incoming r5 otherwise. The C now does the same.
The copy skips bytes 0x1E-0x1F, 0x72-0x73 and 0x9E-0x9F of each 0xA0-byte row.
A full roster test (IDs 0-4 plus four empty slots, only ID 13 ON_BJ_TEAM) appends 29 through 32; the next call reads column 5, the first value of the next row at 0x80108EF0, which the base-ID check rejects. Keep the column limit at 5.

dead ends:
- reordering the leading local declarations: no change
- final copy loop spellings (no id local, src pointer local, s8/s16 id): same or worse; reusing charID matched the extsb
- phase 1 and the last phase as a static inline helper with a limit parameter (s32/u8/int, both phases or last only): 95.96-99.91
- index renames in the last phase and the copy loop (all permutations of i/j/k/tableIdx): no gain
- block-local copies of i, col, charID or count in the last phase: same or worse
- last phase init spellings (`i = count = 0`, `count = i = 0`, separate statements): same or worse
- other variables as the first scan's index: worse (col 92.07, k 98.92)
- `if (col > 5)` after the j loop instead of `j < 9`: 98.73
worked:
- typed cursorPositions.roster.rosterCharID access, rosterHasEmptySlot() and copyCharacterStats inline helpers, (s32) on recruitmentStatus compares, indexed g_Challenge.characters[i], charID reused in the copy loop
- retry gotos for phases 3 and 4 (95.86 -> 99.49), label + if/else with no `while`: same bytes
- hasEmpty uninitialised (99.49 -> 99.64)
next: the remaining jump is a goto from inside the j loop to the end of the for-i body (`goto next_char;` with `next_char:;` as the body's last statement). With it, the function is 99.94; adding a read of col at entry (permuter: `col++; col--;` before the first loop) makes it 100%. Neither is committable. Find a real source shape that makes col live from entry and a structured form for the continue, or have a reviewer decide on the goto.

## Open questions
- mcard callback status 0x11 (ok) / 0xB (bad CRC) have no enum; the same values appear in mcard.c and mcard/mcard_scene.c
- fn_80041150 `mode` bits (0/2 options, 1 Challenge slot) and fn_80041348 limits (difficulty >= 4, captain >= 6, _43BC 0..1000) have no enum or named count
- SaveOptions _000 (0x36 bytes, per character), _036 (0x10), _148 (= lbl_803616CC, 0x454) have no known meaning
- lbl_80108FF8 [10][5] s8 table: rows 0-6 map to a variant family base, rows 7-9 are characters used as-is
- symbols.txt lbl_803CBCC0 shrunk 0x8 -> 0x2 (only sth/lhz access); .sbss split still ends 0x803CBCC8, so a flip to Matching must check the 6 tail bytes (alignment of team_management/team_management's .sbss)
