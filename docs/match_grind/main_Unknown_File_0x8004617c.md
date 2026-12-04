# main/Unknown/File_0x8004617c

Status: in progress (Opus pass, session 2: pauseMenuSelection matched; the other three are close)

Unit: 51.28% -> 78.96%.  Sections: .text 78.8%, .sbss 100% (defined in C), .bss 50% (ours 38 B vs target 40 B), .data 0% (compiler jump tables only: ours 60 B vs 64 B).

Opus pass (session 2): unit 78.96% -> 97.68%.

| Function | Size (target/ours) | Before | After | Status |
|---|---|---|---|---|
| teamManagement_takeInputs | 4216 / 4216 | 72.41 | 99.63 | pending |
| fn_800471F4 | 2796 / 2796 | 94.77 | 94.83 | pending |
| initTeamManagementScreen | 772 / 772 | 76.28 | 92.03 | pending |
| pauseMenuSelection | 1788 / 1788 | 70.83 | 100 | matched (readability pass done) |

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

## Session 2 (Opus)
- teamManagement_takeInputs:
  - L/R go through `static inline teamManagement_setRosterView(u8 team, u8 view)`. The target clears the
    index with `clrlwi` (a u8 parameter) and re-tests `_06 != 2` (error sound 0x1BA in the else) and
    `rosterView != view` before storing, which the caller already ruled out.
  - The A and B handlers are if/else chains ending in one shared sound call, matching the target's single tail.
  - B has the target's two sub-chains: when the cursor is on the confirm row (cursorPos == 0) it re-tests
    charSelected and cursorPos, and when the cursor is in the roster it tests unkCF40 and `_06`. Those
    branches can never run (the outer tests already decide them); they are written out because the game has
    them. Behaviour is unchanged.
  - The three input words are copied with `?:`, the team selection is `if (_06 != 2) {...} else team = playerIndex`,
    and the preventCursorMovement checks use `||`.
  - next: Y handler scheduling (inMemRoster / lbl_800EFBA4 address loads) and one `cursorPos[1]` store base
    in B's final else.
- pauseMenuSelection:
  - Uses Static_Stats_Tables fields instead of a byte pointer (the target never keeps the table base in a register).
  - The scout-flags step reads the paused player's input word by word, and case 6 is `switch (lbl_803CBCC9)` with
    case 0 first. The exitMenu switch bodies are in the order 0, 1, 3, 2, 4.
  - The challenge lineup save is a 9-iteration loop over `g_Challenge.savedLineup[i]`; MWCC unrolls it by 3.
  - The scout-flag early exit is its own `if`, after the challenge block.
  - lbl_803CBD24 is declared `extern u8 lbl_803CBD24[8]`: the target reaches it with sda21, so the original
    declaration was 8 bytes or fewer (the .sbss object is 0xC).
- initTeamManagementScreen:
  - The final dispatch is `if (type != SCOUT && type != STAR) {...} else if (type == SCOUT) ... else ...`. The
    target has a redundant `else if (_06 == 2)` around the second TM_LOAD.
  - rosterView[0..1] are set from a hoisted `s32 v` in a 2-iteration loop.
  - Left: the target stores rosterView[1] through (base + 1) + 0x10000. teamMenuType[playerWhoPaused] is
    (base + 0x10000) + idx in the target but (base + idx) + 0x10000 here under the full-type cast macro. The local
    view gets that association right, but it drops the post-store reload of `_06` (90.9 vs 91.9), so the macro stays.
- fn_800471F4: `i == cursorPos - 1` order and declaration order; the rest is callee-saved register colouring
  (the target gives the source row r14).
- Enum-shaped, no enum exists: exitMenu results 0-4, pauseMenuSelection case 6 (no TEAM_MANAGEMENT_PROCESS value),
  menuControlVariables->currentScreen 4/0xA/0xC/0xD, changeScene(0xF, 6), unregisterObjectByID ids.

## [O3] session (2026-12-04): data sections
- .bss 50 -> 100: lbl_802E4B00 / lbl_802E4B14 are u8[2][9] (18 bytes, 4-aligned); symbols.txt sizes 0x14 -> 0x12
  (the 2 bytes after each are alignment). Our object still places lbl_802E4B14 at offset 0 and lbl_802E4B00 at 0x14
  (the target has them the other way round) whichever order they are declared in; objdiff matches .bss by name, but
  this has to be solved before a flip (the code references lbl_802E4B14 first in both objects).
- .sbss: the four objects are now declared in reverse address order, so ours lays them out at the target's
  addresses (it was reversed before; objdiff scored it 100 by name either way).
- No function moved.
