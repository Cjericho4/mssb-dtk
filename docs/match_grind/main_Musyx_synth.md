# main/Musyx/synth  (.text 100.00%, 27/27 functions matched)
Status: complete

## Open questions
- The `0xFF` literals in `synthFXStart`, `synthInit`, `synthAddJob` (the `0xff` jobTabIndex sentinel) and `synthAuxAMIDI` are "no value" sentinels. No enum was found in the headers, so they stay literals.
- `id & 0xC000` in synthStartSound selects the sound type (0 macro, 0x4000 keymap, 0x8000 layer). No enum exists.
