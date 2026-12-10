# main/Musyx/synthdata  (.text 90.11%, 18/27 functions matched)
readability pass pending: not recorded per function; check each 100% function before relying on it

| function | status | pct | what is left |
|---|---|---|---|
| dataInsertSDir | pending | 50.39 | Nested id search with `goto found_id`, and the ref_cnt assignment. Probably a logic difference. |
| dataRemoveSDir | pending | 49.33 | Contains dead artifacts (`else {}`, `data = sdir;` reassigned at once). The loop structure is probably wrong. |
| dataAddSampleReference | pending | 55.76 | The `goto done` search and the hwSaveSample argument setup. `i` is used after the loop for `base`. |
| dataRemoveSampleReference | pending | 92.54 | Register and ordering in the inner loop. |
| dataInsertFX | pending | 87.34 | The vGroup-setting loop shape. |
| dataRemoveFX | pending | 70.97 | The shift loop bounds. Compare with dataRemoveLayer. |
| dataInsertMacro | pending | 96.79 | The 512-entry subTabIndex fix-up loop and the `pos`/`base` assignment chain. |
| dataGetSample | pending | 96.7 | The extraData pointer expression (`& (...)->id + extraData`). |
| dataGetFX | pending | 99.95 | Near miss. Not diffed in detail. |

## dataInsertSDir

next: Check the nested id search and the ref_cnt assignment against the target asm before any register work.

## dataRemoveSDir

next: Remove the dead artifacts (`else {}`, `data = sdir;`), then compare the loop structure against the target asm.

## dataAddSampleReference

next: Check the `goto done` search and the hwSaveSample argument setup against the target asm.

## dataRemoveSampleReference

next: Register and ordering in the inner loop.

## dataInsertFX

next: The vGroup-setting loop shape.

## dataRemoveFX

next: Compare the shift loop bounds with dataRemoveLayer.

## dataInsertMacro

next: The 512-entry subTabIndex fix-up loop and the `pos`/`base` assignment chain.

## dataGetSample

next: The extraData pointer expression.

## dataGetFX

next: Grind later. Near miss.

## Open questions
- `.sbss` scores 91.43%. The target puts the 1-2 byte counters (dataSmpSDirNum, dataCurveNum, and others) and the static `key` and `result` locals in .sbss. Ours land in .bss. This looks like a small-data threshold or extra_cflags question, or a splits or symbols change. Not edited.
- The target symbol `dataSmpDirNum` is 8 bytes. Ours is `dataSmpSDirNum` (u16). The `gap_11_803CC2E2_sbss` and `lbl_803CC2E4` entries also need symbols.txt work.
