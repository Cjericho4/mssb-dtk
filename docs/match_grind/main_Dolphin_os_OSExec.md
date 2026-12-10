# main/Dolphin/os/OSExec  (.text 97.51%, 7/8 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| __OSBootDolSimple | pending | 94.83 | register allocation only. Target keeps the src2 pointer (OSAllocFromArenaLo(0x20,0x20)) in r30 after the early argv is dead; ours uses r26 and keeps argv in r30 longer. Branch targets at instr 122 and 125 differ by 0x10 |

## __OSBootDolSimple
next: check whether the argv reassignment inside the DVDReadAbsAsyncPrio and switch branch (source line about 248) causes the live-range difference, or whether the target reuses the parameter. Diffs at instr 93, 96, 100, 106, 113, 126 and 127.

## Open questions
- lbl_8010BFC0 is the only string referenced by name in this unit. The 5-byte gap after it in .data is an auto-generated gap symbol (gap_08_8010BFCB_data). Not touched.
- The [.data-0] section symbol scores 81.48 in objdiff's per-symbol view, but the .data section reports 100. The section total is the authoritative figure.
