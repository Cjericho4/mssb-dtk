# Captain model previews

- The menu picks the preview character separately for each side. fn_2_18748 reads the Exhibition 12-captain table or the current Challenge page of six. It sends the resulting character ID to the preview loader.
- fn_2_17C88 and fn_2_17ED8 choose the preview model buffer size from the decompressed lengths of menu_char_a entries. They use the character ID at +0x24 of the 0xA0-byte stat row and stop before row index 53. They round the maximum up to 32 bytes and reserve one buffer per simultaneous preview. fn_2_17AB8 separately sizes the companion buffer from its first descriptor.
- fn_2_18148 loads menu_char_a[preview character ID] into the actor buffer. The saved C draft differs by nine final scheduler/register lines. fn_2_16F0C has a typed 0xD4-byte-slot draft with 23 lines remaining. Leave these for allocation/scheduler work.

- fn_2_18398 has two preview sources. The captain picker reads the Exhibition table or the Challenge page. The nine-player lineup picker reads the character ID from inMemRoster[side][rosterPosition[side] - (11 * side + 2)] at stat offset 0x24. The two grid preview channels use gridPick instead. The new draft leaves 25 schedule/register differences.
- The captain preview animation starter fn_2_16A98 uses bank 5, sequences 0 through 2. It sends the matching item selector to the primary attachment and both parts of an enabled second attachment. The saved patch differs only in instruction scheduling: one register move for the second attachment call. The harness reached its near-miss limit.
