# main/Musyx/hw_dspctrl  (.text 100.00%, 15/15 functions matched)
readability pass pending: salInitHRTFBuffer, salExitDspCtrl, salActivateStudio, salCheckVolErrorAndResetDelta, sal_setup_dspvol, sal_update_hostplayinfo, DoDepopFade, HandleDepopVoice, SortVoices, salBuildCommandList, salSynthSendMessage, salActivateVoice, salDeactivateVoice, salHandleAuxProcessing

## Open questions
- .data is 99.96% and .rodata 94.34%: the target objects lbl_80114E20 (dspSRCCycles) and lbl_800E8080 (pbOffsets) each carry 6 bytes of trailing alignment padding that our objects do not emit.
- lbl_801133E0 (compressor table) keeps its placeholder: no upstream name is known; dspCompressorTable would fit next to dspCompressorOn.
- dspCompressorOn is a descriptive name (set by hwEnableCompressor, read as an on/off flag), not one from upstream MusyX.
- Compressor command words 0x8000 and 10 are unexplained.
- salReconnectVoice, salAddStudioInput and salRemoveStudioInput have bodies in src but no symbols.txt entry and no .fn in the unit asm. salDeactivateStudio and AddDpop also exist only on our side.
