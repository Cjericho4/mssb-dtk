# menus/menus/text_0323C  (.text 97.83%, 52/67 functions matched)
The roster copy, character controls, class selection and variant paths use the menu and roster types. See the verification notes below.

| function | status | pct | what is left (one line) |
|---|---|---|---|
| cssUnloadScreen | pending | 78.67 | none logged |
| fn_2_B920 | pending | 88.31 | Opponent captain reload and lineup selection |
| fn_2_95D8 | pending | 84.74 | opponent captain reload |
| fn_2_C7DC | pending | 87.16 | clrlslwi in tail |
| cssResetRosterStruct | pending | 96.87 | Challenge resume and copy order |
| teamReady1 | pending | 99.06 | Second slot copy order |
| challengeSetRoster | pending | 98.93 | Opponent ID load order |
| cssChangeScreens | pending | 98.54 | Store order on the return path |
| cssTransitionToNewScreen_maybe | pending | 93.84 | case 4 scheduling |
| characterSelectBPress | pending | 95.92 | Register allocation on the return path |
| cssRandomFillRoster | pending | 98.23 | Port lifetime after the random pick |
| fn_2_3624 | pending | 99.44 | Signed position loads in the swap search |
| fn_2_6AF4 | pending | 98.97 | Captain table register allocation |
| fn_2_9F70 | pending | 99.71 | Incoming port sign extension |
| characterSelectAPress | pending | 99.76 | Captain chemistry access |

## cssUnloadScreen
dead ends: fn_2_6784 call in place of the Bowser body (68.43).

## fn_2_B920
The second loop should hold both captain IDs. Giving the opponent a temporary did not help. The first and last loops use the same roster group.

## fn_2_95D8
worked: array-index team loop; s8 picks; status[1] on second hover branch.
dead ends: tail compares dropped by MWCC in every form tried.
next: opponent captain reloaded per team in target.

## fn_2_C7DC
worked: u8 params; setLineupSlot inline; tail calls fn_2_C698.
dead ends: s32 params (78.78); & 0xFF masks.
next: fresh clrlslwi of slot in tail.

## cssResetRosterStruct
Check the order of the saved lineup and challenge resume flag loads. Keep both record strides and the signed fielding position.

## teamReady1
The lineup record stores the batting order at +1 and the fielding position at +2. Casting the latter through a signed pointer gave 93.76%.

## challengeSetRoster
A signed opponent comparison fixes the load width. A signed byte pointer made the result worse at 97.10%. Check the order of the captain table and opponent loads.

## cssChangeScreens
The exit timer is signed. Clear the four completion flags and challengeMusicRestarted separately. A local type for menuNumber did not help.

## cssTransitionToNewScreen_maybe
worked: cases 1 and 2 as separate blocks; controllerInputs newInput field.
dead ends: cached state pointer (82.06).
next: case 4 store scheduling.

## characterSelectBPress
Keep fn_2_EC54 inline. Its two nested loops remove four extra calls. The long unready path still keeps the previous cursor in a different register.

## cssRandomFillRoster
The two post-pick calls need the same promoted port. A local s32 shared by the logo and setup calls gave 97.77%. Check the int and s32 prototypes before changing the casts.

## fn_2_3624
The two comparisons extend the same position separately. The source reuses the promoted value. Check the field widths before moving either comparison.

## fn_2_6AF4
Use the signed value of opponentCaptainCharID. A cached opponent gave 87.35%. The remaining differences swap the table and captain registers.

## fn_2_9F70
The signed port and the byte index for the other side give the right length. The target extends the port into r0. The result defaults to the port if the preset is outside 1 to 3. Keep that path defined.

## characterSelectAPress
Use int for the port, as in teamLogoDetermination and updateCharacterSelectProcessCode. Keep the narrow slot. With the chemistryByCharacter array in CharacterStats, direct indexing of that field matches the last block. The cast through u8 * leaves a different load order.

## Verification notes

- The menu picker at 0x6784 reads ten IDs from 0x80109038. The final ID is Mario. The retry loop rejects that pick after it fills slot 0.
- 0xEAE0 uses the same cursor twice in its final test. Replacing the test with an unconditional loop reduced the score to 88.65%. The nested search and the direct port expression match.
- Keep the common exit after the variant search. Breaking both loops added branches. The scores were 94.61% for characterSelectControls, 96.21% for fn_2_4970, 95.69% for randCharAlgo2 and 87.96% for randCharacter1. Inline searches gave 98.73%, 93.44%, 98.21% and 97.78% respectively. The same break form gave 95.67% for fn_2_3624 and 98.25% for characterSelectAPress.
- The four class paths in randCharBasedOnClass share one random fallback and one variant update. Separate fallback loops gave 88.65%. The variant helper gave 99.65%. The one shared tail matches.
- In cssLoadingScreenRelated a short variant row ends the search for that slot. An inner break gave 99.96% and a helper gave 99.52%. Retain the jump to the next slot.
- A second pass in fn_2_9F70 restarts the search. Resetting the index in the inner loop gave 84.31%.
- The only remaining inline pragma guards cssTransitionToNewScreen_maybe. Removing it inlined that function in teamSelectScreenMain and cut the score to 39.69%. Check the translation unit boundary first.
- A short row of variantPairs contains CHAR_ID_NONE. The selection flag for that sentinel is the byte before charOnCharacterGridSelected. Address it through the full static table.
- In the menu translation unit the character argument of addOrRemoveCharacterToTeam is s32. Using int changed fn_2_B508 and randCharAlgo2 to 99.38% and 98.37%.
