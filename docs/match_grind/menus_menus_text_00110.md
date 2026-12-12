# menus/menus/text_00110  (.text 94.90%, 14/16 functions matched)
readability pass pending: fn_2_A14, fn_2_940, fn_2_708, fn_2_2D8, fn_2_160, fn_2_110

| function | status | pct | what is left |
|---|---|---|---|
| fn_2_978 | pending | 60.77 | target dispatches through a 10-entry jump table (cases 2-6 and 8 go to the end). Ours builds a compare tree. Cause unknown |
| fn_2_794 | pending | 85.70 | same jump-table gap as fn_2_978, through its inlined copy |

## fn_2_978
dead ends:
- No default case; separate empty cases; u32, s32 or u16 switch variable: no change.
Retail uses a 10-entry table at .data 0x100. Entries 7 and 9 point to distinct calls with the same argument. Entries 2 through 6 and 8 all land at the final store at 0x9F4. The inlined copy in fn_2_794 uses the preceding table at 0xD8. The asset descriptor at 0xC8 matches independently.
next: check when MWCC retains an empty switch case.

## fn_2_794
dead ends:
- menuControlVariables re-read at every use (no ctl local): 85.70.
next: same jump-table gap as fn_2_978.

## Open questions
- None recorded.
