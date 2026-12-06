# menus/menus/rep_01A0  (.text 98.50%, 9/10 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_2_E84 | exhausted | 88.75 | scheduling of the lis/addi address chains against the stmw saves |

## fn_2_E84
dead ends:
- Plain calls to stopMenuMusicSlot with no inline help: 0.00%.
- Explicit `inline` on stopMenuMusicSlot and fn_2_E84: MWCC drops both out-of-line symbols (regression).
- `entry` assigned after the stopMenuMusicSlot call, or moved down before sndSeqPlayEx: 0.00%.
- `entry` local dropped, array expression used three times: 0.00%.
- `u32 *seq` alias for the menuMusicSequenceIds writes: 85.27%.
- menuMusicSequenceIds and lbl_2_bss_D958 hoisted into pSeq and pSong locals: 84.79%.
- lbl_2_data_128 declared as u16[][3] with a `u16 *entry` pointer, `lbl_2_data_128 + song` spelling, or array size [2]: no change.
- Diagnosis only: `#pragma always_inline` and `inline_max_size(256)` no change; `scheduling off` 50.68%; `-inline auto/on/all`, `-O4`, `-O3,p`, `-sym off` no change; `-use_lmw_stmw off` 72.23%; mw_version 2.5/2.7 no change, 3.0a5.2 57.57%.
- Diagnosis only: `#pragma inline_max_auto_size(1024)` with plain calls reaches the same 88.75% (and fn_2_D88 100%), so the original inlined stopMenuMusicSlot into fn_2_E84.
worked:
- stopMenuMusicSlot body expanded by hand into fn_2_E84, with `entry` declared at the top and assigned at once: 88.75%.
