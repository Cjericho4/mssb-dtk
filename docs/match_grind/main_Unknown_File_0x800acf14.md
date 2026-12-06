# main/Unknown/File_0x800acf14  (.text 98.33%, 6/8 functions matched)

Two-ended bump allocator over `memoryUsedOrStorage` (MemoryStack {freeSize, lo, hi}), with an 8-byte block header {prevEnd, size}. Not Dolphin OSAlloc: there are no heap cells and no OSPanic.

| function | status | pct | what is left |
|---|---|---|---|
| fn_800ACF78 | exhausted | 98.21 | Only the prev and offset registers are swapped (target prev r5, offset r6; ours prev r6, offset r5). |
| _OSAllocFromHeap | exhausted | 93.68 | Register coloring only. The instruction stream matches. Target: hi in r0 (with free), lo r8, -alignment r5, rounded and newLo r7. Ours: hi r8, lo r7, -alignment r0, rounded r5. |

## fn_800ACF78

worked:
- `size = ROUND_UP4(size)`, with `total = size + offset` and a separate offset local: 96.43 to 98.21.

dead ends:
- Header local in any position. All declaration-order permutations of P, O, H, R, T: 96.43.
- Re-reading `HEADER(block)->prevEnd` twice: 96.43. Going through `header->` fields only: 34.
- `prev += total` (coalescing newLo into prev): 96.07 / 97.14.
- hi loaded into a local early: 93.2. newLo or freeSize locals: 95.4.
- `header->size` stored first: 41.
- u32 struct fields or int arithmetic: 96.43.
- Static inline setLo() (the fn_800AD038 body): 96.43 / 98.21.
- Brute force of 36 combinations (rounded, offset, total and newLo forms): plateau at 98.21.
- mw_version sweep (1.2.5n, 1.3.2, 2.0, 2.5, 2.7, 3.0a5.2): none better. 1.3.2 to 2.7 match 2.6.
- extra_cflags sweep: no change.

## _OSAllocFromHeap

worked:
- `u8* block = lo + heap + 7; block = (u8*)((u32)block & -heap);`: 92.89.
- Separate `u32 addr = (u32)lo + alignment + 7;`, then `block = addr & -alignment`. hi loaded early, size reassigned to rounded, free computed late from the hi local: 93.68 (plateau).

dead ends:
- Mirroring the allocate fix (freeSize and header locals) with `lo + (heap+7)`: 73.7, because `heap+7` gets reassociated.
- `lo + heap + 7` with the right instruction order but different registers: 92.26.
- Declaration permutations of lo, rounded, block, newLo, freeSize and header, operand orders, `-heap & x`, `~(heap-1)` forms: 92.26 or lower.
- s32 vs u32 for the parameter and rounded: no change.
- Inline helper taking MemoryStack*: 92.26 or worse.
- u32 struct fields: 71.6.
- Inline alignUp() or roundUp4() helpers, several shapes: 68-75.
- lo read from a global with no local, or a MemoryStack* base local: 92.89 or lower.
- Brute force of 216 combinations (hi placement, addr form, rounding variable, newLo and free placement, header form): plateau at 93.68.
- Statement-order permutations of total, newLo, free and header: no effect.
- extra_cflags (-O4,s, -O3, -inline deferred, -sdata 0): no change. -O2 worse. mw_version sweep: none better.

## Open questions
- Names, not applied. `_OSAllocFromHeap` is not Dolphin OSAllocFromHeap. It has no heap handle and no OSPanic, and it bumps the game-global lo pointer. Proposed: stackAllocLo. allocateAlignedMemoryBlock allocates from the hi end. fn_800ACF78 resizes the last lo block. fn_800ACFB0 frees a lo block. unkLoadingCleanupRelated frees a hi block. fn_800AD01C sets hi. fn_800AD038 sets lo. fn_800AD054 sets the lo and hi range.
- `memoryUsedOrStorage` (.bss 0x803C7898, 0xC) lives in another unit. It is declared extern as MemoryStack in `include/Unknown/File_0x800acf14.h`.
