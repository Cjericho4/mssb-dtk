# menus/menus/menu_tables_init  (.text 100.00%, 1/1 functions matched)
Status: complete

## Open questions
- lbl_2_bss_1A8234 / lbl_2_bss_1A8230 point to tables of 0x46 and 0xA rows of 0x360 WorkRecords (0x18 bytes: u32 then nine u16); WorkRecord and its field names are placeholders. challenge/challenge_screen.c still declares both as `u8 *`.
- lbl_2_bss_1A824C is written at raw offsets 0x195424..0x19785C; no struct for that block exists yet.
- symbols.txt (menus): lbl_2_rodata_780 (0.0f pool entry) set to scope:local for the flip, same as lbl_2_rodata_890.
