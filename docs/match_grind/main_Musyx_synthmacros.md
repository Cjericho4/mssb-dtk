# main/Musyx/synthmacros  (.text 100.00%, 51/51 functions matched)
Status: complete

## Open questions
- Enum-shaped values with no enum in the headers: the macro opcodes in macHandleActive's switch (0x00-0x71), the SYNTH_VOICE.cFlags bits, the op and cmp selectors of mcmdVarCalculation and mcmdIfVarCompare, the trap event index (0 key off, 1 sample end, 2 message), the hwSetADSR mode (0 linear, 1 DLS, 2 DLS from controllers), the 0x80000000 "no scale" ascale/dscale value, and the 0xFFFF loop, curve and sampleId sentinels.
- CHANNEL_DEFAULTS (libs/Musyx/include/musyx/musyx_priv.h) is a packed 9-byte record: macHandleActive and inpResetChannelDefaults access words at 0x1 and 0x5, and snd_midictrl indexes its tables with mulli 0x9. The header expresses it with pack(push, 1).
- mcmdPitchSweep, mcmdSetPitch, mcmdSetupLFO and the other static mcmd functions with no target symbol are inlined in macHandleActive; mwld strips their standalone copies.
- The two gotos stay. Structured forms measured: mcmdLoop's skip label 92.71-97.94, mcmdPortamento's init_port label 75.22-82.69 (duplicated block, inline helper, reordered cases, block after the switch).
