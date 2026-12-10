# main/Unknown/File_0x8004b7f4  (.text 99.64%, 0/1 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| processCharacterStateBasedOnGameMode | pending | 99.64 | about 15 of 190 rows: register choice in the 6/7/other mode chain (`lbz 0x25b` / `li r5` order); loop pointer walk (r28/r30 stepping -2/-4) |

## processCharacterStateBasedOnGameMode
dead ends:
- Pointer-walk variant of the hand-track loop (handCursor/slotCursor): +0.03% for worse readability, reverted.
worked:
- Mode value dispatched as a switch on kind (case 0x28/0x29) instead of an if/else-if chain: 82.65 -> 95.26.
- Hand-track loop as `do { ... } while (i-- != 0)`, not `for (i = 1; i >= 0; i--)`: 95.26 -> 96.11.
- Flag polarity `flag = !a->_25A` / `!a->_25B` with `!flag` for the slot argument: 96.11 -> 99.01.
- Mode variable as u32 (cmplwi compare, as in target): 99.01 -> 99.64.
next: order of the attach-argument vs the field load in the 6-branch; idx width (u8 or s32) for the `slwi r28,r31,2` address.

## Open questions
- Param type `CharacterStateActor` is a local draft in include/Unknown/File_0x8004b7f4.h. Offsets come from the asm (0x30 pointer, 0x62 s16, 0x252/0x254 s8, 0x25A/0x25B/0x278 u8). No repo struct matches: InMemFielder differs at 0x30 and 0x62; InMemBatterType is 0xB0 long.
- `getHandTrackFlags` (0x80024D2C) has no repo prototype; declared locally as `u32 getHandTrackFlags(void* hand)`.
- `specialBatAttachSlots` (.data 0x800FC388) declared `u16 [4][2]`, inferred from the lhzx/lhz+2 pairs.
- Hand-track flag 0x20000000 has no named constant; literal.
- Range checks on `a->_062` (0x69..0x74, -1) have no enum; literals.
- `a->_254` is passed as the player index to setHandModelAttached. Not retyped to CHAR_ID; the slot evidence is unconfirmed.
