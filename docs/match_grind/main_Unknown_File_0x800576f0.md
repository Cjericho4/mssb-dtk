# main/Unknown/File_0x800576f0  (.text 95.56%, 0/1 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| challengeCheckStarsMenuLoading | pending | 95.56 | about 4.5% of register and scheduling: case-2 `a + b == 2` form; record-35 block order in cases 1/3/5; register diff at the drawStarProgressionMenu and someChallengeStarFunction2 call sites |

## challengeCheckStarsMenuLoading
dead ends:
- `if ((maybe(...) != FALSE) == TRUE)` for the maybeCheckAndResetGrapicsElement tests: 95.55, no change, reverted.
worked:
- Full draft from the asm: switch on challengeCheckStarsMenuSceneLoadingNumber with the seven scene cases, each guarded by challengeCheckStarsMenuLoadingInd and followed by the second guard block; SCENE_RECORD(scene, i); local view of aiPosSwapInputs: 95.55.
next: check the call sites of drawStarProgressionMenu(scene) and someChallengeStarFunction2(scene). The asm passes r30 at both; a register diff there is the next thing to read.

## Open questions
- drawStarProgressionMenu and someChallengeStarFunction2 are declared void(void) in their own headers (include/Unknown/File_0x80056ae4.h and include/Unknown/File_0x800572c0.h). The compiler resolves them to a MenuScene* prototype from an included header. The target passes the scene in r3 at every call, so the MenuScene* form is right. The per-file headers need a decision from their owners.
- fn_8000F8F4 has no prototype in any shared header. It is declared locally in include/Unknown/File_0x800576f0.h as void(void *node).
- In the aiPosSwapInputs local view, byte 0xCF94 is named unkCF94 here (set to 1 on scene reset, freed on the exit path). textBlocks[3] at 0xCF7A holds the three u8 values passed to text_freeBlock. Both names are local to this file's view.
- Case enum names come from CHECK_STARS_SCENE in include/static/UnknownHomes_Static.h. Case 4 mapping to MOVE_IN_STAR_LIST and case 3 to MOVE_IN_CHAR_LIST are inferred, not confirmed.
