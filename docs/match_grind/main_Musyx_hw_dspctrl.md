# main/Musyx/hw_dspctrl  (.text 99.99%, 14/15 functions matched)
readability pass pending: salInitHRTFBuffer, salExitDspCtrl, salActivateStudio, salCheckVolErrorAndResetDelta, sal_setup_dspvol, sal_update_hostplayinfo, DoDepopFade, HandleDepopVoice, SortVoices, salSynthSendMessage, salActivateVoice, salDeactivateVoice, salHandleAuxProcessing

| function | status | pct | what is left (one line) |
|---|---|---|---|
| salBuildCommandList | pending | 99.996 | one add in the format-6 stream end address has its operands swapped |

## salBuildCommandList
dead ends:
- Stream format-6 end address (`tmp_addr` after the format 4/5 loop-buffer block): every order of length, `addr >> 1` and `- 1`, `/ 2` for the shift, a split `tmp_addr -= 1`, storing `smp_info.addr` first, and routing the shift through `base`, `addr`, `endAddr` or `loopAddr`. The best form leaves `add r26, r4, r3` against the target's `add r26, r3, r4`.
- match_sweep plain run: 270 respellings, none improved.
worked:
- Body ported from the TTYD MusyX decomp (doldecomp/ttyd libs/musyx/src/musyx/runtime/hw_dspctrl.c), then changed for MSSB's MusyX:
- compressor: `lbl_803CC35C` (set by hwEnableCompressor) adds 3000 cycles, and the list ends with command 0x12 {0x8000, 10, address of lbl_801133E0} after the master studio loop.
- sample format 6, PCM16 streamed from a loop buffer: joins format 5 for the virtual sample message, format 2 for the address setup (plus `pb->loopType = 1`) and the no-loop end, and has its own loop case and loop-buffer switch.
- end addresses use `length - 1`.
- mixer control uses AX bits: L/R 0x3 with ramp 0x8, S 0x4 (ramp also 0x8), AuxA L/R 0x30 with ramp 0x40, AuxA S 0x80 with ramp 0x100, AuxB L/R 0x600 with ramp 0x800, AuxB S 0x1000 with ramp 0x2000, 0x4000 for a non-standard studio. No `needsDelta`.
- low-pass filter: set up for a new voice from filterSwitch/filterCoefA/filterCoefB; change flags 0x400 (enable, clear history) and 0x800 (coefficients).
- cycle cost: 0x4FE plus a 16-entry mixer table read at (ctrl & 0xF), (ctrl >> 4) & 0x1F and (ctrl >> 9) & 0x1F, plus 0x229 with the filter on.
- flushes use sizeof(_PB), 0xC4.
next: run match_sweep with `--perm` on the stream end address; failing that, a second opinion from someone who hasn't seen these attempts.

## Open questions
- .data is 0.93%: the table at lbl_801133E0 (0x1A40 bytes, the compressor's) and lbl_80114E20 (dspSRCCycles) are not defined in this file.
- Placeholder names to give once the function is 100%: lbl_803CC33C..lbl_803CC350 (dspCmdLastLoad, dspCmdLastBase, dspCmdLastSize, dspCmdCurBase, dspCmdMaxPtr, dspCmdPtr), lbl_803CC338 (dspARAMZeroBuffer), lbl_803CC35C (compressor flag), lbl_8031E2D0 (voices), lbl_80114E20 (dspSRCCycles), lbl_800E8060 (dspMixerCycles), lbl_800E8080 (pbOffsets).
- Compressor command words 0x8000 and 10 are unexplained.
- salReconnectVoice, salAddStudioInput and salRemoveStudioInput have bodies in src but no symbols.txt entry and no .fn in the unit asm. salDeactivateStudio and AddDpop also exist only on our side.
