
## Substitution lineup snapshot

`fn_3_1E178` saves ten (roster slot, field position) pairs for the currently fielding side after `fn_3_20AB0`. It also saves the slot-state byte of all nine players on both sides. A test of duplicate-character swaps should assert these two fields by roster slot, even when character IDs or appearances coincide. This routine reads the existing mapping. It does not load a Rio team file.
