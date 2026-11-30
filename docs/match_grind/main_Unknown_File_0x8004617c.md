# main/Unknown/File_0x8004617c

Status: in progress (first pass: fn_800471F4 drafted; the other three functions were drafted earlier and not touched)

Unit: 51.28% -> 78.96%.  Sections: .text 78.8%, .sbss 100% (defined in C), .bss 50% (ours 38 B vs target 40 B), .data 0% (compiler jump tables only: ours 60 B vs 64 B).

| Function | Size (target/ours) | Before | After | Status |
|---|---|---|---|---|
| teamManagement_takeInputs | 4216 | 72.41 | 72.41 | pending (not touched) |
| fn_800471F4 | 2796 / 2796 | 0 | 94.77 | pending |
| initTeamManagementScreen | 772 | 76.28 | 76.28 | pending (not touched) |
| pauseMenuSelection | 1788 | 70.83 | 70.83 | pending (not touched) |

What fn_800471F4(charSelected, team) is: the roster-swap helper of the team-management screen. With nothing selected
(charSelected == 0) it remembers the slot under the cursor (lbl_803CBCCC[team]) and stashes that CharacterStats row in the
scratch row lbl_803C5144[team] plus its lineup byte, high-chemistry list and starred flags. With a selection
it swaps the cursor row with the remembered one (stats, lineUpInfoStruct[..][2], highChemTeammates row,
lbl_802E4B14 / lbl_802E4B00 entries) and publishes the two slots in g_TeamManagement.swapSlots[team][0..1] (view offset 0x18 + 2 * team). Returns the remembered slot.

## Log
- [S1] fn_800471F4 first draft with plain struct assignment (`a = b` on CharacterStats) -> 22%, 892 B: MWCC emits a word-copy loop. The target copies member by member (memcpy 0x1e @0, s16 @0x24, u8 @0x26/27, memcpy 2 @0x28 and @0x2a, nine u8 0x2c..0x34, memcpy 2 @0x35, u32 @0x20, memcpy 4 @0x37, memcpy 0x36 @0x3b, u8 @0x71, 21 u16 0x74..0x9c). Could not reproduce that from any struct type tried (packed / natural / nested), so COPY_ROSTER_ENTRY(d, s) spells it out on byte pointers -> 30.5%.
- [S1] hold the source row pointers in locals (`src`, `slot`, `cur`) instead of re-indexing inMemRoster by lbl_803CBCCC[team] at each field (the target keeps r14/r30/r31 as row pointers) -> 94.77%, size now identical 2796.
  next: only scheduling/ordering differences remain (lbl_803CBCD0 load placement, a few lhz/sth pairs); no logic mismatch known.
- [S1] data: lbl_803CBCC8/CC9/CCC/CD0 defined in C (.sbss 100%); lbl_802E4B00/B14 defined with aligned(4) so they sit 0x14 apart.
- Moved the g_TeamManagement local view's `_0018` filler into `swapSlots[2][2]` + `_001C`.

## Open questions
- Why does the original copy CharacterStats member by member (and skip the bytes at 0x1e..0x1f, 0x72..0x73, 0x9e)? The real type is probably a struct with explicit fields not yet in character_stats.h, or the copy was an inline helper; COPY_ROSTER_ENTRY is a stand-in.
- lbl_802E4B14 / lbl_802E4B00 (2 x 9 bytes, 0x14 apart): per-team scratch of highChemTeammates row / charIsStarred. Names are unknown.
- readability pass: not applicable yet (nothing at 100%).
