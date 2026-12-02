## Roster confirmation and lineup edits

- `fn_2_8CF8` snapshots and restores the nine stat rows, all four lineup-map bytes, and each character ID separately. `fn_2_9ACC` restores the lineup map and stats, then substitutes the team's selected character ID. A second controller limits these operations to one team.
- For these two routines, write each lineup-map member as a direct array access. A pointer helper and whole-struct assignment have different aliasing and instruction schedules.
- `fn_2_86EC` is a near miss. The saved attempt has the correct instructions; the immediate request ID and the captain/table address loads are scheduled differently. The DOL callee takes a signed byte, and the menu overlay sign-extends the table byte before the call.
- `fn_2_C7DC` has a candidate in `.agent/attempts/`. The 33 remaining differences are in the captain/default field-map stores, two duplicate checks, and the noncaptain register allocation.
- `fn_2_A288` filters saved roster variants against the opposing captain. The best candidate has 34 register differences and no instruction changes. Keep the signed comparison to the saved-preset sentinel 0xFF. The character-select sentinel is 54.
- `fn_2_6784` seeds Mario, then draws eight nonduplicate teammates from the pool at `0x80109038`. Issue `20261201T001645-verify-the-second-cpu-teammate-pool-at-0` records the remaining DOL data-boundary question.
- `fn_2_BF90` copies nine characters from the opponent captain's saved preset and prepares each fielding slot. The candidate matches both roster loops. The 21 differences are in the captain table lookup before the copy.
- `fn_2_145C` compares two encoded menu strings until a mismatch or the 0x4000 terminator. The candidate has four display differences, including the loop label.
- `fn_2_EAE0` advances a taken grid selection and skips the other side's pick. Its controller loop has an unconditional back edge in the retail assembly. Remaining differences include controller addressing and the register-save prologue.

- fn_2_61A0 finalizes the two nine-slot lineups before changing scenes. Its draft differs at the zero used for the slot flags. fn_2_110B0 dispatches nine roster screens. Its draft differs at the signed lookup for the Challenge opponent and its local jump-table label. fn_2_11340 handles controller eligibility, random stadium selection, and the stadium confirmation sound. Its draft differs mostly in registers through input decoding.

`fn_2_61A0` gates the lineup menu transition on input readiness, then resets both nine-slot human-pick arrays before changing screens. Its calls to the four-byte DOL stub `fn_80021AC0` pass the side and non-captain slot (1–8). A fresh inner loop index reproduces the separate zero and compare in the final cleanup loop.

In the manual colour cycle, family index four wraps straight to index zero via `setTeamSlot`. Other advances first scan both team rosters for the candidate. The retail Toad family is 13, 29, 30, 31, 32. Shy Guy is 16, 44, 45, 46, 47. The 32-to-13 and 47-to-16 transitions bypass that duplicate check. A tournament planner should validate both final lineups independently of the in-game manual cycle.
