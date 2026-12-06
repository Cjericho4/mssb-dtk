# main/Musyx/hw_dspctrl  (.text 51.51%, 13/15 functions matched)
readability pass pending: salInitHRTFBuffer, salExitDspCtrl, salActivateStudio, salCheckVolErrorAndResetDelta, sal_setup_dspvol, sal_update_hostplayinfo, DoDepopFade, HandleDepopVoice, SortVoices, salSynthSendMessage, salActivateVoice, salDeactivateVoice, salHandleAuxProcessing

| function | status | pct | what is left (one line) |
|---|---|---|---|
| salInitDspCtrl | pending | 99.99 | near-miss on the ITD/dspVoice init loop |
| salBuildCommandList | pending | 30.48 | 0x32/0x33 ADSR emission in the slot loop; over-budget voice-kill path; r23 cycle accumulation; state-2 path |

## salInitDspCtrl
next: near-miss on the ITD/dspVoice init loop.

## salBuildCommandList
dead ends:
- Raw address 0x801133E0 replaced by extern lbl_801133E0: 23.86 to 23.39 (register noise). Undone; apply it when the function is reworked.
next: the 0x32/0x33 ADSR command emission in the slot loop (asm ~L_800D5F00 to 5F94).

## Open questions
- The .sbss layout is at 56.25%. Target offsets are measured from 0x803CC330. Unnamed lbl_803CC330, lbl_803CC338 and lbl_803CC35C need symbol names. Our .c places dspARAMZeroBuffer at offset 0, so the layout does not line up.
- salReconnectVoice, salAddStudioInput and salRemoveStudioInput have bodies in src but no symbols.txt entry. The unit asm has no .fn for them. They may belong to another unit or be dead.
- In salBuildCommandList, `cycles` is computed but not used by the emission code yet. The asm keeps r23 across the whole function.
- salBuildCommandList's static `voices[64]` is the bss array lbl_8031E2D0 in the target. Renaming it to the target symbol would turn a function-local static into a placeholder global, so this was not done.
