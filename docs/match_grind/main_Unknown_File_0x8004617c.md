# main/Unknown/File_0x8004617c  (.text 97.68%, 1/4 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| teamManagement_takeInputs | pending | 99.63 | Y handler scheduling (inMemRoster and lbl_800EFBA4 address loads); one cursorPos[1] store base in B's final else |
| fn_800471F4 | pending | 94.83 | Callee-saved register colouring; target keeps the source row in r14 |
| initTeamManagementScreen | pending | 92.03 | teamMenuType and rosterView[1] base association; see below |

## teamManagement_takeInputs
dead ends:
- Shared sound tails through goto (75.03 against a 72.29 base) were reverted in the early draft, because the target repeated the sound block there. The later pass uses one shared sound call per handler, so recheck this.
- Duplicated `_06 == 2` sound check and rosterView guards in the R and L blocks: 72.12 against 72.29 in the early draft. The later pass keeps the rosterView guard inside teamManagement_setRosterView.
- Entry guard as one `if (x55 == 0 && x56 == 0)` block: no change.
worked:
- L and R go through static inline teamManagement_setRosterView(u8 team, u8 view). A and B are if/else chains that end in one shared sound call. B keeps the two sub-chains the target has, which cannot run. Input words are copied with ?:. The preventCursorMovement checks use ||. (72.41 -> 99.63)
next: Y handler scheduling and one cursorPos[1] store base in B's final else.

## fn_800471F4
dead ends:
- Plain struct assignment (`a = b` on CharacterStats): 22%, 892 bytes. MWCC emits a word-copy loop.
- Packed, natural and nested struct types: none reproduced the member-by-member copy.
- `i == cursorPos - 1` operand order and declaration order: no further gain logged.
- Struct assignment for CharacterStats: 16.9% (size 892 vs 2796).
- Member-wise copyCharacterStats with the 21 UnusedShorts copied in a loop: 59%.
worked:
- COPY_ROSTER_ENTRY(d, s) copies the entry member by member through byte pointers (30.5).
- Source row held in locals (src, slot, cur) instead of re-indexing inMemRoster for each field (94.77; size now identical).
next: Callee-saved register colouring (target keeps the source row in r14). No variant logged.

## initTeamManagementScreen
dead ends:
- Local-view form for teamMenuType gets the association right but drops the post-store reload of _06 (90.9 against 91.9). The macro form is kept.
- rosterView merged into one BOOL local: 65.08% (against 68.77% before that change).
- u8 local for the same flag: 71.02%.
worked:
- Final dispatch is `if (type != SCOUT && type != STAR) {...} else if (type == SCOUT) ... else ...`, not a switch. rosterView[0..1] set from a hoisted s32 in a 2-iteration loop. (76.28 -> 92.03)
next: Match the target's association for teamMenuType, (base + 0x10000) + idx, and for rosterView[1], (base + 1) + 0x10000. Ours gives (base + idx) + 0x10000 under the full-type cast macro.

## Open questions
- Why the original copies CharacterStats member by member, and skips bytes 0x1e..0x1f, 0x72..0x73 and 0x9e. The real type may have fields missing from character_stats.h, or the copy may be an inline helper. COPY_ROSTER_ENTRY is a stand-in.
- lbl_802E4B14 and lbl_802E4B00 are u8[2][9] each, 4-aligned, 0x14 apart. They hold per-team scratch for a highChemTeammates row and charIsStarred. Names unknown. The target has them in the opposite order in .bss. Ours keeps the same order whichever order they are declared in. Solve this before any flip.
- lbl_803CBCC8 is a 1-byte .sbss flag, set to 1 when a char-select swap starts. No name.
- Enum-shaped values with no enum: exitMenu results 0-4, pauseMenuSelection case 6, currentScreen 4/0xA/0xC/0xD, changeScene(0xF, 6), unregisterObjectByID ids, and the process codes in updateCharacterSelectProcessCode.
- aiPosSwapInputs bytes unkCF40 to unkCFA2 are unnamed placeholders. The view struct in the .c is where to rename them.
- Naming proposals, not applied: unkCF9E as a per-team superstar-in-progress flag; unkCF70 as a flag set in CHALLENGE mode; charSelectedToBeSwapped as a per-team swap-pending value. More evidence needed.
- Dead-looking compares in the target (a second `_06 == 2` after a return; a `cursor != 0` already false on one path) are in the asm. The original probably had early-outs in another order.
