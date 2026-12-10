# main/Musyx/synth  (.text 100.00%, 27/27 functions matched)
Status: complete (not flipped)

## Open questions
- Flip blocked: the unit defines `.bss` globals at 0x8030E388-0x8030F970 (synthTicksPerSecond through inpAuxA), but its splits.txt entry has no `.bss` range. Flipping gives multiply-defined errors against auto_09_802E9F80_bss.o. Adding `.bss start:0x8030E388 end:0x8030F970` was tested on 2026-12-10 and reverted: dtk reported a cyclic link order (docs/splits.md, 2026-12-10). It waits on the high `.bss` being split per TU.
- The `0xFF` literals in `synthFXStart`, `synthInit`, `synthAddJob` (the `0xff` jobTabIndex sentinel) and `synthAuxAMIDI` are "no value" sentinels. No enum was found in the headers, so they stay literals.
- `id & 0xC000` in synthStartSound selects the sound type (0 macro, 0x4000 keymap, 0x8000 layer). No enum exists.
