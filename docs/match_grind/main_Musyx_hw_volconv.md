# main/Musyx/hw_volconv  (.text 97.79%, 0/1 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| salCalcVolume | pending | 97.79 | 4 instructions (16 bytes) short: target keeps one extra FPR (f20) live across the fmod and __cvt calls and saves it. Suspect an extra float temp, such as the span-derived `1.f - sp` |

## salCalcVolume
worked:
- Draft from the asm: branchless pan and span wrap, fmod and __cvt_fp2unsigned, CalcBus x3 and CalcBusDPL2 paths: 96.88.
- CalcBus and CalcBusDPL2 made static inline (the target has no symbols for them). The symbol set now matches; the score did not change.
- symbols.txt (not source): lbl_80114E38 split into musyx_vol_tab, pan_tab and pan_tab_dpl2, all local. .data 99.64 -> 100, salCalcVolume 96.88 -> 97.43.
next: hoist the span-side `(1.f - sp)` into a local, and reorder the span and pan fmod chain. Not attempted yet.

## Open questions
- The names musyx_vol_tab, pan_tab and pan_tab_dpl2 are repo-invented. The target symbol is lbl_80114E38. The last 4 bytes of the split are padding.
- dspDLSVolTab is referenced from the target and declared in another file. Left as extern.
