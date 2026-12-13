# menus/menus/text_50898  (.text 99.19%, 19/23 functions matched)
readability pass pending: not recorded per function for the earlier matches

| function | status | pct | what is left |
| --- | --- | ---: | --- |
| fn_2_51470 | pending | 98.39 | One extra trailing blr at 0x51568. |
| fn_2_513E8 | pending | 96.97 | One extra trailing blr at 0x5146C. |
| fn_2_5135C | pending | 55.78 | The three arrays need a module-local .bss base. |
| fn_2_512C0 | pending | 97.37 | One extra trailing blr at 0x51358. |

## fn_2_51470

Keep the width accumulator before the bank lookup. Inlining fn_2_513E8 after the lookup scored 76.05%. Direct access through textBanks in both branches scored 72.3%.

## fn_2_513E8

Use u16 for the glyph advance and width. Both widths now follow the same control-code handling.

## fn_2_5135C

Direct casts improve the score from 46.1%. One struct at 0x55E8 still folds the three offsets into stores. The retail code forms a base at 0x55E8 and adds 8, 0 and 0x10 for three arrays of two words. The linked text_4D960 currently owns that block and uses its base in fn_2_4EB9C. Check the original unit boundary before changing it.

## fn_2_512C0

Use a typed array of two halfword counters at 0x197294 to get lhax and sthx. Keep text at 0x1954AC as a pointer load. Putting both arrays into the same view lowered this function to 85.13%.


## Function boundaries

The next instruction in each of the three glyph routines is a blr. This tree already matches those instructions as separate functions. The nlopez99 rep_09B8 split includes each blr in the preceding function. Preserve the three matches until the boundaries are independently verified.
