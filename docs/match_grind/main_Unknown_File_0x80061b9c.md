# main/Unknown/File_0x80061b9c  (.text 99.72%, 0/1 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| teamManagementGraphics_initialLoad | pending | 99.72 | register colouring in the CHALLENGE loop only: target i=r27, lineupSlot=r23, g_d_GameSettings=r29, Static_Stats_Tables=r28; ours i=r23, lineupSlot=r29, r28, r27 |

## teamManagementGraphics_initialLoad
dead ends:
- declaration order of scene/playerWho/i (sweep --perm, all orders), lineupSlot declared at function scope
- i as int/u32/u8/u16/s16/s8 (int 97.50, others lower); separate counter j for either loop
- lineupSlot: no local (repeated expression) 96.77; s8/s32/int and two-step sign-extension all equal
- RECORD as a static inline taking MenuScene* (92.51); index order handle+i+base or i+handle+base (93.6)
- whole CHALLENGE loop, menu arm or in-game arm moved into a static inline (99.45, 53.7, 50.8)
- star block, slot read or load_Icon call as static inline helpers; isStarred as ternary or with int/BOOL types
- reusing playerWho as the slot variable; load_Icon argument order; assignment inside the call argument
- RECORD(16) through playerNumberFrame(0) (99.36); cpuNumber as s32 or no local (99.51)
- isSecondTeamPanel: single if/else (92.34), && / || value forms (93.63), flip-flag inline (96.76), one dead test spelled `(T && team != 0) || team == 0` (98.90), helper inline for the Bowser Jr. test (98.05)
worked:
- in-game arm last (else of `_06 != 2`): 3.77 -> 75.61
- playerWhoPaused u8 in the local view (matches the full header), read into an s8 local
- teamName[...] % 4 instead of & 3; RECORD(4)/(5) frame stores before their playMode stores
- RECORD(23) hidden in its own `if (mode == CHALLENGE)` after the two arms
- playerNumberFrame inline (vsCpu flag, s8 number, ternary +4) for RECORD(17) and RECORD(12)
- first loop as one plain `for (i < 9)`; MWCC unrolls it by 3 with the vestigial guard
- isStarred inline (charID re-read from inMemRoster); s32/s8 lineupSlot
- isSecondTeamPanel inline with if/return leaves and the Bowser Jr. test written twice (target tests it twice)
- `(int)` cast on opponentCaptainCharID for the signed compare; RECORD_AT(base, n) = base + firstHandle + n
next: the only diff is the i / lineupSlot colour swap; try a different shape of the lineup read (a typed lineUpInfoStruct entry once its layout is known) or of the roster/charID access.

## Open questions
- isSecondTeamPanel's second Bowser Jr. test is dead (the first returns on the same condition) but the target evaluates it; the original likely had a different-looking but equivalent condition there.
- lineUpInfoStruct is untyped (u8[], 4-byte entries, slot at +2); main_menu.c and text_50898.c index it the same way.
- g_d_GameSettings._06 == 2 selects the in-game pause layout; no enum found.
- Record handles (16, 17, 0x164, 0x1D2, ...) and load_Icon arguments (0x10A, 1, 0x83) are unnamed.
- User decision (2026-12-11): keep the dead repeated Bowser Jr. test in isSecondTeamPanel; it reproduces the target's double compare.
