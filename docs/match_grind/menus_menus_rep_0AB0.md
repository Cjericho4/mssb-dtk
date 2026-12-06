# menus/menus/rep_0AB0  (.text 98.04%, 7/12 functions matched)
readability pass pending: fn_2_5AF24, fn_2_5AE54
| function | status | pct | what is left (one line) |
|---|---|---|---|
| recordsScreen | pending | 91.75 | register assignment of the init block: target keeps &lbl_2_bss_1A824C in r27 and w in r26 |
| fn_2_5979C | pending | 99.33 | not investigated beyond the PADH macro (PADW drops 14 points here) |
| fn_2_5B7DC | pending | 99.52 | not investigated beyond the PADW macro |
| fn_2_5A224 | pending | 98.69 | not investigated beyond the PADW macro |
| fn_2_59CF8 | pending | 86.08 | fill loops: target computes (i + 0xCF18) and adds buf per 8-store chunk; the zero loop stores eight separate zero registers |

## recordsScreen
dead ends:
- global pointer init order sweeps (target emits 824C, 8248, 8244, 8240, 823C, 8234, 8230, 340140, 3401BC): no gain
next: register assignment in the init block (target keeps &lbl_2_bss_1A824C in r27 and w in r26).

## fn_2_5B7DC
worked:
- PADW(i, off) macro, a u16-indexed pad read, applied file-wide. It helps this function.

## fn_2_5A224
worked:
- PADW(i, off) macro, applied file-wide. It helps this function.

## fn_2_59CF8
dead ends:
- fill loops written as buf[i + 0xCF18], lbl_80354768[...], (buf + 0xCF18)[i], or s32 i: all worse (73.8, 68.6, 73.8, 78.1 in the diff view)
next: the target computes (i + 0xCF18) first and adds buf once per 8-store chunk. The zero loop stores eight separate zero registers.
Keep the byte-offset PADH macro here. PADW costs about 8 points.

## fn_2_5979C
dead ends:
- PADW macro: drops 14 points. Keep PADH.

## Open questions
- Original quirk kept: in fn_2_5AFB0, state 12 with cursor 3 stores WCH(0x32) = 13, and the post-switch reset then overwrites it with 0.
