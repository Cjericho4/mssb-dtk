# main/Unknown/File_0x800625a4  (.text 96.73%, 0/1 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| updateCharacterSelectProcessCode | pending | 96.73 | 14 unrolled `stb` zero stores. Target uses the loop counter's `li r4,0` (the guard register) as the stored zero; ours emits a separate `li r0,0` inside the guarded block. Everything else matches |

## updateCharacterSelectProcessCode
dead ends:
- Port base as `p2 != 1P ? port : 0` with int i: 85.5 (or/srawi mask, no loop guard).
- Pointer walk: 93.2. Port-offset base pointer: 95.2. Flat `[i*6+port]` form: 96.73 (no change).
- `i * 0` as the stored value: 96.73 (no change). Separate `i = 0;` before the process store, a while loop, a zero local, an s8 array: 96.73 (no change).
- Static inline clearStepFlags(port): 65.6.
- Loop counter as u32: 94.5. As u8: 62.2.
- mw_version 3.0a3: 91.96. mw_version 1.3.2, 2.0, 2.5 and 2.7 all give 96.73.
worked:
- `port = (p2 == 1P) ? 0 : port` form (cntlzw, extrwi, neg, andc as in target) with `s32 i`, which also brings in the loop guard: 96.73.
next: no lead yet. A stored value that only becomes 0 after unrolling (derived from i) would share i's register, but no natural source for it was found.

## Open questions
- The SJIS OSReport string at 0x800E6970..0x800E69A8 is claimed by the split. Only this function references it.
- extab 100, extabindex 91.67, .rodata 100 for this unit.
