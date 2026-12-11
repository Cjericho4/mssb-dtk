# main/Musyx/synthvoice  (.text 100.00%, 22/22 functions matched)
Status: complete

## Open questions
- No symbol in the target for `voiceBlock`, `voiceRemovePriority`, `voiceInitPrioSort` and `voiceInitFreeList`. All but `voiceBlock` are static inline here. `voiceBlock` is declared in `include/musyx/synth.h` and called by `stream.c`, so its home in the original is unclear; the DOL linker strips ours.
- voiceAllocateFind uses a `goto` from each fxFlag branch past the per-allocId search. The target tests the limit once in each branch; one shared `if (limit > maxVoices)` after them scores 94.8 to 95.7, and a flag set in each branch 97.0.
- Enum-shaped sentinels with no enum: `0xFF` list index and midi sentinels (`voiceList`, `voicePrioSortVoices`, `midi`, `midiSet`) and the `0xFFFF` root sentinel in `voicePrioSortRootList`. Left as literals.
