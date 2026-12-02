
## Saved Challenge team

fn_2_5163C restores side zero from all nine Challenge lineup entries. It reads each character ID, copies the corresponding 0xA0-byte stats row field by field through COPY_STATS_ROW, and writes the saved order to both menu and game lineup records. It sets the other two order bytes to the physical slot. The two-page roster confirmation fn_2_51A1C now passes the selected team to fn_2_460EC before requesting the save operation. The callee is a no-op in the retail build.

The six-choice saved-roster dialog copies complete 0x4508-byte records. Loading an existing team calls fn_2_5163C. Slot-copy wraps among three save slots. The three Challenge transitions take the same snapshot of all 54 characters and their ten pairs of mission values. fn_2_4C9C4 has a prologue scheduling near-miss. fn_2_4C3EC uses the recruited bitmap at lbl_80361B20+0xF8. Both drafts are in .agent/attempts.

`fn_2_4DEE8` fixes the opposing captain to Bowser Jr. `fn_2_4E1C0` selects a captain through the six-entry table or uses Mario. Both paths snapshot all 54 characters and ten pairs of mission values per character. The opposing captain ID is at scene offset 0x441F.
