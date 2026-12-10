# game/game/stats/stat_lookups  (.text 99.13%, 2/3 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| calculateChemistry | exhausted | 97.42 | target loads exhibitionMatchInd before mulli and reuses r4 for the charIdA offset; ours does mulli into r8 and uses r4 for the table base; also extsb vs cmplwi and add operand order |

## calculateChemistry

dead ends:
- Lookup moved into a static inline helper, any argument order or cast: 92.90, no gain
- Challenge-bonus predicate moved into an inline helper: 47.19
- Lookup shared by the exhibition and challenge branches: 33.39
- Natural 2D table index: 42.26. Compound byte offset: 70.16. Flat offset: 84.35
- charIdA as a narrow parameter (u8, s8, u16, s16): 62.26 uncached. u32 and CHAR_ID tie the baseline
- Flag cache as u8 (92.90), int or BOOL (90.97), u16, u32, negated flag, or (u8) cast test (90.65)
- Cached row pointer or settings base pointer: no gain or worse (91.77)
- Function-scoped scheduling off: 53.23. Peephole, optimization level, lifetimes and common subexpressions: no change. Propagation off: worse
- Compiler versions: 1.0 through 1.2.5 lower all three functions (68 to 86). 1.3 through 2.7 tie the current result. 3.0 alphas lift chemistry to 98.06 but drop getAdjustedPitcherStamina to 90.45 and checkFieldingStat to 97.14
- Declaration order, temporaries and register parameter hints: no change
- No cache local, `!g_d_GameSettings.exhibitionMatchInd` tested in place, chemistry read in the declaration or as a separate `int chem` statement: 92.90

worked:
- Cache exhibitionMatch in a local typed s8 before the chemistry lookup. The flag is only tested for zero or nonzero. This was 92.90 with u8.

next: the target tests the flag with `cmplwi` after an early `lbz`, an unsigned byte read before the multiply. A build of this function that reaches 100 elsewhere declares the character table as a bare `CharacterStats[]` symbol at the address of Static_Stats_Tables, not as the first member of Static_MSSB_Data; the table address is then formed after the flag load. Not tried here: it changes how Static_Stats_Tables is declared.

## Open questions
- No enum exists for the chemistry maximum of 100 or for the tuning-table index 10 in lbl_3_data_5FC4[10]. Both literals stay.
- The unit has no .data, .bss or .rodata sections in the target. The unit stays NonMatching until calculateChemistry reaches 100%.
