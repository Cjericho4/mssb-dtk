# main/Unknown/File_0x80040fe0  (7/8 functions matched)
| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_800415A8 | pending | 95.20 | loop-continue gotos removed by user decision (were 99.94); see top note |

## fn_800415A8
**User decision (2026-12-11): no loop-continue gotos, accept the lower score.** The three
non-exit gotos (`goto next_bj`, `goto next_bj_pass`, `goto next_recruited_pass`) were replaced
by `break` + `if (col > 5) { col = 1; continue; }` after the j loop, and `break` +
`if (j < PLAYERS_PER_TEAM) continue;` after each fill loop. Score 99.94 -> 95.20. Only
`goto copy_roster` (exit threading) remains. Notes below about phase 5 colouring were measured
on the goto form; a retry should look for a structured form that reaches the old score.
dead ends:
- reordering the leading local declarations (sweep decl rule, reverse, each var first): no change
- final copy loop spellings (no id local, src pointer local, s8/s16 id): same or worse; reusing charID matched the extsb
- phase-5 renames (i/j/k swaps, block-local slot/variant, s32 variant): same or worse
- phase 5 as a static inline helper with its own locals and a limit parameter: 99.91
- nested if form instead of `goto copy_roster` after the first two empty checks: same bytes (kept, fewer gotos)
- `if (rosterHasEmptySlot()) break; goto copy_roster;` order in phases 3/4: same
- structured forms for the continue-gotos: placeInEmptySlot() inline + continue 95.97, `if (j < 9) continue` 95.59, break + `if (col > 5)` after the j loop 98.87
- match_sweep (decl, type, loop, invert rules): nothing improved
worked:
- typed cursorPositions.roster.rosterCharID[1][i] access instead of byte pointers (94.54 -> 98.29)
- rosterHasEmptySlot() inline for the 2nd/3rd empty-slot checks (BOOL, no clrlwi)
- copyCharacterStats inline helper (same body as orderchange/text_0323C)
- (s32) cast on recruitmentStatus compares (repo convention) (-> 98.74)
- g_Challenge.characters[i] indexed instead of a ChallengeTrackingStruct* cursor in phases 3/4 (-> 99.92)
- charID reused for the roster id in the copy loop (-> 99.94)
next: something before phase 5 that changes colouring order (phase-4 loop shape); the phase-5 body is instruction-identical

## Open questions
- mcard callback status 0x11 (ok) / 0xB (bad CRC) have no enum; the same values appear in mcard.c and File_0x8003ae64.c
- fn_80041150 `mode` bits (0/2 options, 1 Challenge slot) and fn_80041348 limits (difficulty >= 4, captain >= 6, _43BC 0..1000) have no enum or named count
- SaveOptions _000 (0x36 bytes, per character), _036 (0x10), _148 (= lbl_803616CC, 0x454) have no known meaning
- lbl_80108FF8 [10][5] s8 table: rows 0-6 map to a variant family base, rows 7-9 are characters used as-is
- symbols.txt lbl_803CBCC0 shrunk 0x8 -> 0x2 (only sth/lhz access); .sbss split still ends 0x803CBCC8, so a flip to Matching must check the 6 tail bytes (alignment of File_0x8004617c's .sbss)
