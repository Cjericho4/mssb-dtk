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
- Loop forms: `i != 14` 80.2, `i <= 13` 96.62, do/while 63.9, row pointer local 96.73, s16 or s8 counter 45.7.
- Stored value `i - i`, `(u8)0`, `0L`, `(s32)0`: 96.73; counter as `long` 96.73, as `int` 94.5; `i / 14` 6.3; `i >= 14` 38.5.
- Loop counter as u32: 94.5. As u8: 62.2.
- mw_version 3.0a3: 91.96. mw_version 1.3.2, 2.0, 2.5 and 2.7 all give 96.73.
worked:
- `port = (p2 == 1P) ? 0 : port` form (cntlzw, extrwi, neg, andc as in target) with `s32 i`, which also brings in the loop guard: 96.73.
next: no lead yet. The target compare `cmpwi r4,0xe` is not folded, so i's start value is not a known constant when the loop is unrolled; look for a source where i starts from a copy (another variable or call result that is 0). A stored value that only becomes 0 after unrolling (derived from i) would share i's register, but no natural source for it was found.

## Open questions
- The SJIS OSReport string at 0x800E6970..0x800E69A8 is claimed by the split. Only this function references it.
- extab 100, extabindex 91.67, .rodata 100 for this unit.
