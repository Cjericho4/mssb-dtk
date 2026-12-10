# main/Musyx/hw_volconv  (.text 97.79%, 0/1 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| salCalcVolume | pending | 97.79 | FPR colouring only: target saves f20 (12 FPRs), ours 11. Target colours auxa f31, pan/span fractions f30-f27, rpan f26/f25, p f24, 2-p f23, sp and 2-sp both f20 |

## salCalcVolume
dead ends:
- p/sp reassignment forms: none, p only, sp only, sp before p (97.75-97.79).
- Local declaration order, all permutations (match_sweep --perm).
- SAL_PANINFO float fields reordered with rpan first (diagnosis only, no change).
- CalcBus with vol as first parameter (no change).
- CalcBusDPL2 defined before CalcBus (sdata2 drops to 75).
- Diagnosis: -inline deferred, mw_version 1.3, 2.0, 2.6, 1.2.5n: none closer (2.0/2.6 same score, 1.3/1.2.5n far worse).
worked:
- Draft from the asm, CalcBus/CalcBusDPL2 as helpers: 96.88.
- symbols.txt split of lbl_80114E38 into musyx_vol_tab, pan_tab, pan_tab_dpl2: .data 100.
- CalcBus/CalcBusDPL2 as plain `static` (auto-inlined): pool order 127, 1, 0.7079 first, as the target. The standalone copies stay in our .o; the DOL linker strips them.
- symbols.txt lbl_803CD1F0 size 0x8 -> 0x4 (trailing pad): .sdata2 100.
next: CalcBus body temporaries (split f/v, or one temp for the span product); compare against a newer MusyX salCalcVolume if one is available.

## Open questions
- The names musyx_vol_tab, pan_tab and pan_tab_dpl2 are repo-invented. The target symbol is lbl_80114E38. The last 4 bytes of the split are padding.
- dspDLSVolTab is referenced from the target and declared in another file. Left as extern.
