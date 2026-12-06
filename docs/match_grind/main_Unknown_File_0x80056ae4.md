# main/Unknown/File_0x80056ae4  (.text 78.25%, 0/1 functions matched)
| function | status | pct | what is left (one line) |
|---|---|---|---|
| drawStarProgressionMenu | pending | 78.25 | top block: the target keeps aiPosSwapInputs+0x10000 in r30 from the start and computes charID/9 with mulhw before the charID loads; ours uses r31/r26 and reorders the block; the raw 0x31 and 0x24 loads are shuffled |

## drawStarProgressionMenu
worked:
- if/else in place of a branchless ternary (matches the target's branch form)
- (s16) cast on starRankTextIDs (gives lhax); (s8) cast on shownOnPauseMenu (gives extsb)
- REC macro reloads scene->firstHandle on every access, as the target does (kept)
next: an explicit local for the aiPosSwapInputs base pointer, or a reorder of the first three statements.

## Open questions
- The local prototype is `s32 (s32 charID)`. The definition in src/challenge/challenge_progress.c is s16 (int), and its header is updated. The two are ABI-compatible. The owner of this file should align the declaration.
- Three text-channel handles sit in the _CF77 padding of AiPosSwapInputs_s at 0xCF7A, 0xCF7B and 0xCF7C. The draft reads them as _CF77[3..5]. They need named fields in UnknownHomes_Static.h.
- CharacterStats raw offsets 0x24 (s16 charID) and 0x31 (u8) have no field names in character_stats.h.
- The variantClassification-to-class mapping (3, 2, 1, 0 for classes 0..3, with 10, 8, 6, 4 stars) is enum-shaped. No enum exists for it.
- playMode = 1 (UIRecord 0x68) may be a UI_PLAY_* value. Not checked.
