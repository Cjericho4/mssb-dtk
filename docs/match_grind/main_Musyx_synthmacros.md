# main/Musyx/synthmacros  (.text 96.06%, 42/51 functions matched)
readability pass pending: not recorded per function; check each 100% function before relying on it (includes mcmdPlayMacro, which reached 100% once macStart's allocId became u32)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| mcmdRandomKey | pending | 72.86 | two sndRand calls; clamp and swap order |
| mcmdSetPitchADSR | pending | 67.87 | sLevel index clamp, before or after >>2; order of the ascale and dscale adds |
| mcmdSetADSR | pending | 61.04 | float ordering in the ascale and dscale blocks; mode 0 halfword packing |
| DoSetPitch | pending | 63.12 | the table at lbl_801123F8 (shared data) vs the local static kf[13] |
| macHandleActive | pending | 98.10 | no remaining-diff note in log |
| macHandle | pending | 97.71 | no remaining-diff note in log |
| macStart | pending | 99.78 | allocId is now u32 (fixed with synth.c); residual not yet examined |
| mcmdStartSample | pending | 99.22 | no remaining-diff note in log |
| mcmdSetADSRFromCtrl | pending | 99.47 | no remaining-diff note in log; 1023.0f, 193 and 0x80000000 have no named constants |

## mcmdRandomKey
worked:
- Decoded from the asm: lo and hi from k1 and k2 (relative to curNote when `(para[1] >> 8) & 0xFF` is nonzero, otherwise min and max of the two bytes). Detune from `sndRand % 201 - 100`, or from para bits. Key = `lo + rand % (hi - lo + 1)`.
next: the two sndRand calls and the clamp and swap order are the likely residual. Try u16 casts on the rand values, and clamp on hi - lo before the modulo.

## mcmdSetPitchADSR
worked:
- Draft from the asm: pitch ADSR range from para[1] with a /100 scale; atime and dtime from curve bytes; adsrConvertTimeCents; sLevel from dspScale2IndexTab; adsrSetup; cFlags |= 0x200.
next: the sLevel index clamp and the order of the two ascale and dscale adds. Check whether the target clamps before or after the >>2.

## mcmdSetADSR
worked:
- Draft from the asm, with two paths. Mode 0 (para[0] >> 24 == 0): four bswap16 halfwords from the curve into adsr.linear, then hwSetADSR mode 0. Otherwise: DLS fields from the curve, slevel from dspDLSVolTab, rtime from curve[10], and the ascale and dscale adds guarded by 0x80000000, then hwSetADSR mode 1. cFlags |= 0x100 on both paths.
next: the float ordering in the ascale and dscale blocks, and the mode 0 halfword packing. Try the float term in the target's order (double vs float promotion).

## DoSetPitch
worked:
- Body rewritten to the asm's three cases. ofrq == frq: curNote from sInfo, curDetune = 0. ofrq < frq: detune from (f2 - kf[i]). ofrq > frq: 0 and return when no*12 + i exceeds sInfo >> 24; otherwise subtract and use (kf[i] - f2).
next: the asm reads the table from lbl_801123F8, which is shared data. The file uses a local static kf[13]. Check whether the data placement is the residual.

## macHandleActive
worked:
- Dispatch cases 0x5b and 0x5c added, for mcmdFilterSwitchSelect and mcmdFilterParameterSelect, in the asm call order after case 0x5a: 96.91 to 97.71.

## mcmdSetADSRFromCtrl
worked:
- Four inpGetMidiCtrl lookups into lbl_80112414 (u32[129]), dspDLSVolTab[v >> 5], slevel = 193 - dspScale2IndexTab[(u32)(1023 * f)], ascale and dscale = 0x80000000, hwSetADSR mode 2. This moved it from a stub to 99.40.

## Open questions
- The dispatch case numbers 0x5b and 0x5c for the filter selects are inferred from the asm call order. They are not from a named enum. Confirm them against the opcode list if one exists.
- These functions are in the .c but not in the target asm: mcmdPitchSweep, mcmdSetPitch, mcmdSetupLFO, mcmdSetupTremolo, mcmdSetMod2Vibrato, mcmdScaleVolumeDLS, mcmdSetPitchbendAfterKeyOff, DoPanningSetup, mcmdSetPianoPanning and others. They were left untouched.
- mcmdPitchSweep has no return statement but is declared to return u32. It compiles with a warning. It is not in the target.
- DebugMacroSteps is a .sbss symbol at 50% in the older log, which records size 8. It is not a report function row. The .sbss and .data split (DebugMacroSteps, the kf table, cstep$1211) should be checked in splits.txt if the unit is to reach 100%.
- The shared constant lbl_80112414 (u32[129] time table) has no symbol name. A name would need a symbol entry in config.
