# menus/menus/text_65E50  (.text 97.49%, 14/22 functions matched)
readability pass pending: fn_2_66038 fn_2_66188 fn_2_6675C fn_2_66CC4 fn_2_66E14 fn_2_671DC fn_2_67390 fn_2_67780 fn_2_67B94 fn_2_67FEC fn_2_68234
| function | status | pct | what is left (one line) |
| fn_2_6633C | pending | 93.76 | not worked in this pass |
| fn_2_665C0 | pending | 99.42 | not worked in this pass |
| fn_2_66884 | pending | 89.03 | not worked in this pass |
| fn_2_66AEC | pending | 82.12 | not worked in this pass |
| fn_2_67588 | pending | 98.10 | not worked in this pass |
| fn_2_681A0 | pending | 97.27 | not worked in this pass |
| fn_2_68260 | pending | 85.57 | not worked in this pass |
| fn_2_68308 | pending | 88.89 | not worked in this pass |

## Open questions
- TextHandleRec +0x6 is an s16 countdown timer (lha/sth), still a `u8` pad in include/menus/text_35EC0.h, so the source uses `*(s16 *)((u8 *)rec + 0x6)` (same as text_636A4).
- Record states 0x25 (idle), 0x26 (hidden), 2, 5, 6, 7 look like an enum, but no enum exists.
- lbl_80354768 + 0xCF18 is a per-character u8 flag array indexed through lbl_800E869C[rec->unk10]; meaning unknown. fn_2_65E50 compares it as int (`lbz; cmpwi`).
- Work-area s16s at lbl_2_bss_1A824C + 0x1976FE, 0x197706, 0x197730 have no struct, so the source uses byte offsets.
- .data is 85.71% (switch jump tables only).
