## Roster confirmation and lineup edits

- `fn_2_8CF8` snapshots and restores the nine stat rows, all four lineup-map bytes, and each character ID separately. `fn_2_9ACC` restores the lineup map and stats, then substitutes the team's selected character ID. A second controller limits these operations to one team.
- For these two routines, write each lineup-map member as a direct array access. A pointer helper and whole-struct assignment have different aliasing and instruction schedules.
- `fn_2_86EC` is a near miss. The saved attempt has the correct instructions; the immediate request ID and the captain/table address loads are scheduled differently. The DOL callee takes a signed byte, and the menu overlay sign-extends the table byte before the call.
- `fn_2_C7DC` has a candidate in `.agent/attempts/`. The 33 remaining differences are in the captain/default field-map stores, two duplicate checks, and the noncaptain register allocation.
- `fn_2_A288` filters saved roster variants against the opposing captain. The best candidate has 34 register differences and no instruction changes. Keep the signed comparison to the saved-preset sentinel 0xFF. The character-select sentinel is 54.
