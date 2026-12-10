# game/game/stadium/stadium_scoreboard_digits  (.text 97.27%, 7/9 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| fn_3_16DB6C | pending | 94.96 | r3 and r4 swap between the lbl_3_data_2A448 and lbl_3_data_2A478 bases and the 0xCC01 FIFO base |
| fn_3_16D810 | pending | 94.04 | constants load via addi plus lfs 0 instead of directly (f31 vs f1 temp). The 1/512 constant is pooled before 50.0 because the product commutes the 1/512 operand |

## fn_3_16D810
dead ends:
- `width *= k` and `/ 512.0f` forms: .rodata 100, but this function 91.15 to 91.20.
- `50*digit*k`, explicit parentheses, f32 scale local: same as baseline.
next: none logged.

## fn_3_16DB6C
worked:
- Widths written as `* 50 / 512.0f`, with literal position constants. Together with the reverse address order of the statics, .rodata 84.4 -> 96.9.
dead ends:
- DRAW_SCORE_DIGIT macro as a static inline, either parameter order: no change.
- Calling fn_3_16D810 for each digit (inlined): 89.29, size 1108 vs 1112; the FPRs shift by one.
next: the r3 and r4 swap between the lbl_3_data_2A448 and lbl_3_data_2A478 bases, and the 0xCC01 FIFO base.

## Open questions
- .rodata is 96.9. The remaining gap is the 1/512 constant pooled before 50.0, because the commuted product in fn_3_16D810 sets the operand order.
- Constants lbl_418C and lbl_4190 are static consts used by fn_3_16D810.
