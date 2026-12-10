# menus/menus/text_5597C  (.text 100.00%, 17/17 functions matched)
Status: complete in objdiff; flip blocked by .data placement (see Open questions).

## Open questions
- Flip to Matching fails menus.rel sha1 (ours 8 bytes longer). MWCC gives the unit's .data (five switch jump tables, 0x2F8) 8-byte alignment, but the target places it at .data 0x208F4 (4 mod 8), straight after dictionary.c's 0x54-byte jump table at 0x208A0. dictionary.c's fn_2_54BB0 calls fn_2_5597C and these functions look like its row-widget callbacks, so the two splits are probably one original file. Lead: merge this unit into dictionary.c (definitions in reverse address order) once fn_2_54BB0 matches, then flip the merged unit.
- rec->state values 0x25/0x26 and the 2/3/5/6 cases look like a shared text-widget state enum; no enum exists yet.
