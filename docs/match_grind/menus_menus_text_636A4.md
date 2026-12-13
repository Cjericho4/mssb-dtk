# menus/menus/text_636A4  (.text 98.65%, 16/20 functions matched)
readability pass pending: fn_2_636A4 fn_2_63874 fn_2_63A64 fn_2_63BEC fn_2_63DBC fn_2_63F58 fn_2_64128 fn_2_6452C fn_2_646FC fn_2_64C50 fn_2_650A4 fn_2_65258 fn_2_65648 fn_2_65A00
| function | status | pct | what is left (one line) |
| fn_2_642F8 | pending | 85.18 | not worked in this pass |
| fn_2_64E20 | pending | 92.48 | not worked in this pass |
| fn_2_653D4 | pending | 99.62 | not worked in this pass |
| fn_2_65C84 | pending | 99.48 | `lbz; cmpwi r0,1`: the CF18 flag byte is compared as int |

## fn_2_65C84
next: read the CF18 flag into an `int` local before `== 1` (the fn_2_65850 form); a `(int)` cast measured 100.00

## Open questions
- TextHandleRec (include/menus/text_35EC0.h): +0x6 is an s16 countdown timer (lha/sth) and +0xC an s16 compared with 6; both are still `u8` pads, so the source uses `*(s16 *)((u8 *)rec + N)`. Retyping touches every unit that includes text_35EC0.h.
- Record states 0x25 (idle), 0x26 (hidden), 2, 5, 6, 7, 0x11 look like an enum, but no enum exists.
- lbl_80354768 + 0xCF18 is a per-character u8 flag array (rep_0AB0 debug code sets all NUM_CHOOSABLE_CHARACTERS entries to 0 or 1), indexed through lbl_800E869C[rec->unk10]. Its meaning is unknown. In this unit the byte is compared as int (`lbz; cmpwi`); in rep_0AB0 fn_2_5A224 it is compared as u8 (`cmplwi`).
- .data is 0% (four switch jumptables only); this was already the case before this pass.
