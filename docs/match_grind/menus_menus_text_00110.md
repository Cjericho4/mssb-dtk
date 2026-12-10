# menus/menus/text_00110  (.text 94.61%, 11/16 functions matched)
readability pass pending: fn_2_A14, fn_2_940, fn_2_708, fn_2_2D8, fn_2_160, fn_2_110

| function | status | pct | what is left |
|---|---|---|---|
| fn_2_978 | pending | 60.77 | target dispatches through a 10-entry jump table (cases 2-6 and 8 go to the end). Ours builds a compare tree. Cause unknown |
| fn_2_794 | pending | 85.70 | same jump-table gap as fn_2_978, through its inlined copy |
| fn_2_664 | pending | 97.88 | no attempts logged in this file |
| fn_2_554 | pending | 99.12 | no attempts logged in this file |
| fn_2_1A8 | exhausted | 99.61 | lis order of AtBat in the mode-2 load |

## fn_2_978
dead ends:
- No default case; separate empty cases; u32, s32 or u16 switch variable: no change.
next: find the switch shape MWCC turns into a jump table. None found yet.

## fn_2_794
dead ends:
- menuControlVariables re-read at every use (no ctl local): 85.70.
next: same jump-table gap as fn_2_978.

## fn_2_1A8
worked:
- Switch on mode: 83.62 -> 99.61.
next: lis order of AtBat in the mode-2 load. Index-form variants made no change.

## Open questions
- None recorded.
