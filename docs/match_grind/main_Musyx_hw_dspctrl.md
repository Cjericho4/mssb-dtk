# main/Musyx/hw_dspctrl  (.text 100.00%, 15/15 functions matched)
Status: complete

## Open questions
- lbl_801133E0 (the compressor table, 21 runs of 160 values) keeps its placeholder: no upstream name is known; dspCompressorTable would fit next to dspCompressorOn.
- dspCompressorOn is a descriptive name (set by hwEnableCompressor, read as an on/off flag), not one from upstream MusyX.
- Compressor command words 0x8000 and 10 are unexplained.
- salDeactivateStudio, AddDpop, salReconnectVoice, salAddStudioInput and salRemoveStudioInput stay in the source: hardware.c's unused hw* wrappers call four of them, AddDpop is inlined into HandleDepopVoice, and the linker strips all five from main.dol.
- The readability pass (enums and names for literals such as the AX mixer-control bits and sample formats) has not been done.
