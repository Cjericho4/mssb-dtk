# menus/menus/text_50898  (.text 99.19%, 19/23 functions matched)
readability pass pending: not recorded per function for the earlier matches

| function | status | pct | what is left |
| --- | --- | ---: | --- |
| fn_2_51470 | pending | 98.39 | One extra trailing blr at 0x51568. |
| fn_2_513E8 | pending | 96.97 | One extra trailing blr at 0x5146C. |
| fn_2_5135C | pending | 55.31 | Blocked on the unit boundary: the three arrays are statics of the text_4D960 unit. |
| fn_2_512C0 | pending | 97.37 | One extra trailing blr at 0x51358. |

## fn_2_51470

Keep the width accumulator before the bank lookup. Inlining fn_2_513E8 after the lookup scored 76.05%. Direct access through textBanks in both branches scored 72.3%.

## fn_2_513E8

Use u16 for the glyph advance and width. Both widths now follow the same control-code handling.

## fn_2_5135C

The target addresses all three arrays from the anchor at 0x55E8, adding 8, 0 and 0x10, so they are file-static `u32[2]` arrays. fn_2_4EB9C in text_4D960 uses the same anchor, which puts this function in that unit. fn_2_512C0 through fn_2_515DC also read text_4D960 .data (0x1F3A0, 0x1F3B0, 0x1F3E0, 0x1F3E8). fn_2_51890 onward reads .bss 0x9E08/0x33FBCC and .data from 0x1F4D8, so the real boundary lies between 0x5163C and 0x51890.
A standalone compile with the unit's flags matches the target byte for byte with `static u32 c[2]; static u32 a[2]; static u32 b[2];` (MWCC lays statics out in reverse, so c is at +0, a at +8 and b at +0x10), and the stores `a[idx] = lbl_2_data_1F3E0[idx]; b[idx] = lbl_2_data_1F3E8[idx]; c[idx] = <STATE_BLOCK+0x54AC>[idx];`.
dead ends:
- `u32 (*)[2]` view cast inline: 53.91.
- Base pointer local (u8*, struct or 2D view) set before the modulo test: 65.78. The cast view is measured but not kept.
- Three typed array pointers set before the test: 68.28. Measured but not kept, same reason.
- Three pointers set after the test, `&s->b[0] + idx`, `s->b + idx` and `(u32 *)s + 2`: 65.78, because MWCC folds the offset into the store.
next: move the split boundary so this function sits in text_4D960, then declare the three statics there. That change needs an owner for splits.txt.

## fn_2_512C0

Use a typed array of two halfword counters at 0x197294 to get lhax and sthx. Keep text at 0x1954AC as a pointer load. Putting both arrays into the same view lowered this function to 85.13%.


## Function boundaries

The next instruction in each of the three glyph routines is a blr. This tree already matches those instructions as separate functions. The nlopez99 rep_09B8 split includes each blr in the preceding function. Preserve the three matches until the boundaries are independently verified.
