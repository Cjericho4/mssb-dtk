# Challenge team selection

The accepted `fn_2_760CC` in `menus/menus/gap_71EC4` reads the captain's star ability from offset 0x34 of a 0xA0-byte stat row. The gameplay view calls the field `CaptainStarHitPitch`. Existing code can still use the byte-array view.

- `fn_2_12238` (404 bytes). The six-entry captain search and panic path match. The game then copies nine character IDs from the preset at save block +0x4380 (stride 0x48) to side zero, sets both lineup-order arrays to 0 through 8, and refreshes the captain banner. The target copies three slots per iteration. The candidate compiler expands all nine. Five source shapes tried, best diff 58 lines.
- `fn_2_12CD8` reuses the same preset loader on initialization in mode 5. The candidate reproduces the mode selection and the subsequent captain calls. The best diff is 61 lines, largely inherited from the preset loop. Fix the common loop first.
- `fn_2_12B60` saves both previous cursor selections, updates the active side(s), and retries each side while its action flag is set. The closest diff is nine lines at the inner and outer loop edges after five forms. The two call sites and helper entry show that `fn_2_15E80` takes a side argument despite the neighboring header's void prototype.

Candidates are in `.agent/attempts/`. They are excluded from the build.
