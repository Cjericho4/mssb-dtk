# main/Unknown/File_0x800572c0  (.text 99.51%, 0/1 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| someChallengeStarFunction2 | pending | 99.51 | 13 add operand-order rows (DIFF_ARG_MISMATCH) in the firstHandle + starIndex sums. Target loads firstHandle and starIndex in a different order at some sites |

## someChallengeStarFunction2
dead ends:
- SCENE_RECORD macro changed to `(i) + firstHandle` to flip the add operand order: 99.51 -> 99.01, reverted.
worked:
- Full draft from the asm, mirroring the sibling logic in File_0x80056f70.c (scene record flag, frame and playMode updates, challengeStarRelatedInd branches, text ID choice, loading-ind reset tail): 99.51.
next: a local `s32 handle = scene->firstHandle + starIndex` in each block, one block at a time. Suspect the statement split around the first challengeStarRelatedInd branch.

## Open questions
- The signature changed from void(void) to (MenuScene* scene), matching the sibling someChallengeStarFunction in Unknown/File_0x80056f70.c. Nothing else in the tree calls this function.
- The 0xCF7C..0xCF9C fields use the AIPOSSWAPINPUTS_LOCAL_VIEW pattern from File_0x80056f70.c. The full struct is not used.
- No enum exists for the scene record indices (35, starIndex + 0x27/0x31/0x45). They are handle offsets into graphicsRelatedArray.
- The text IDs 0x1C5 and 0x1C6 (scout-row fallback) have no enum; literals.
