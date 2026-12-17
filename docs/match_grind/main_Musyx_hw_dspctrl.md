# main/Musyx/hw_dspctrl  (.text 100.00%, 15/15 functions matched)
readability pass pending: salInitHRTFBuffer, salExitDspCtrl, salActivateStudio, salCheckVolErrorAndResetDelta, sal_setup_dspvol, sal_update_hostplayinfo, DoDepopFade, HandleDepopVoice, SortVoices, salBuildCommandList, salSynthSendMessage, salActivateVoice, salDeactivateVoice, salHandleAuxProcessing

## Open questions
- .data is 0.93%: the table at lbl_801133E0 (0x1A40 bytes, the compressor's) and lbl_80114E20 (dspSRCCycles) are not defined in this file.
- Placeholder names to give: lbl_803CC33C..lbl_803CC350 (dspCmdLastLoad, dspCmdLastBase, dspCmdLastSize, dspCmdCurBase, dspCmdMaxPtr, dspCmdPtr), lbl_803CC338 (dspARAMZeroBuffer), lbl_803CC35C (compressor flag), lbl_8031E2D0 (voices), lbl_80114E20 (dspSRCCycles), lbl_800E8060 (dspMixerCycles), lbl_800E8080 (pbOffsets).
- Compressor command words 0x8000 and 10 are unexplained.
- salReconnectVoice, salAddStudioInput and salRemoveStudioInput have bodies in src but no symbols.txt entry and no .fn in the unit asm. salDeactivateStudio and AddDpop also exist only on our side.
