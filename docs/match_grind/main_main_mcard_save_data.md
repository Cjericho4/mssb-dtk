# main/main/mcard/save_data  (.text 97.30%, 7/8 functions matched)
| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_800415A8 | pending | 95.86 | Structured variant scan. Check the two empty-slot loops. |

## fn_800415A8
Keep the 2026-12-11 decision to avoid loop-continue gotos. The previous 99.94% form used three.
Reset the column when the scan exceeds 5. Use the index at the break to detect this case.
Test the two fill loops for equality with the team size. Keep the shared copy exit.

The retail code only sets r5 when it sees an empty slot. Initialize hasEmpty in C.
A PowerPC instruction test used 360 synthetic opponents and the retail variant lookup at 0x80067AC8.
The model copied memory for memcpy and skipped the stack frame. Both versions gave identical rosters,
selection flags and stat rows. With a full team and incoming r5 set to 1, retail made extra lookups.
The copy skips bytes 0x1E–0x1F, 0x72–0x73 and 0x9E–0x9F of each 0xA0-byte row.

Use IDs 0 through 4 and four empty slots. Set only ID 13 to ON_BJ_TEAM. The game appends 29 through 32.
The next call requests column 5. This reads the first value of the next row at 0x80108EF0.
The following base-ID check rejects that value. Keep the column limit at 5.

Earlier experiments on the goto form follow.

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
- mcard callback status 0x11 (ok) / 0xB (bad CRC) have no enum; the same values appear in mcard.c and mcard/mcard_scene.c
- fn_80041150 `mode` bits (0/2 options, 1 Challenge slot) and fn_80041348 limits (difficulty >= 4, captain >= 6, _43BC 0..1000) have no enum or named count
- SaveOptions _000 (0x36 bytes, per character), _036 (0x10), _148 (= lbl_803616CC, 0x454) have no known meaning
- lbl_80108FF8 [10][5] s8 table: rows 0-6 map to a variant family base, rows 7-9 are characters used as-is
- symbols.txt lbl_803CBCC0 shrunk 0x8 -> 0x2 (only sth/lhz access); .sbss split still ends 0x803CBCC8, so a flip to Matching must check the 6 tail bytes (alignment of team_management/team_management's .sbss)
