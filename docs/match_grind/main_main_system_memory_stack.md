# main/main/system/memory_stack  (.text 98.91%, 7/8 functions matched)

Two-ended bump allocator over `memoryUsedOrStorage` (MemoryStack {freeSize, lo, hi}), with an 8-byte block header {prevEnd, size}. Not Dolphin OSAlloc: there are no heap cells and no OSPanic.

| function | status | pct | what is left |
|---|---|---|---|
| _OSAllocFromHeap | exhausted | 95.00 | Register coloring only; instruction stream matches. Target: hi r0, -alignment r5, lis temp r5 then base r6, rounded/newLo r7, diff r4, `and r3, r5, r3` (-alignment first). Ours: -alignment r0, rounded/newLo r5, base r6 (lis coalesced), hi r7, diff r0, `and r3, r3, r0`. |

## _OSAllocFromHeap

worked:
- `u8* block = lo + heap + 7; block = (u8*)((u32)block & -heap);`: 92.89.
- Separate `u32 addr = (u32)lo + alignment + 7;`, then `block = addr & -alignment`. hi loaded early, size reassigned to rounded, free computed late from the hi local: 93.68.
- No newLo local: `size += (s32)block;` after the header stores, size used for the free and lo stores (newLo shares rounded's register as in the target): 93.95.
- hi declared before lo: 95.00 (lo now r8 as in the target).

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
On the 95.00 shape (size carries newLo, hi before lo):
- Declaration/statement permutations of hi, lo, addr, block, mask local, rounded local, header local/macro, split vs initialised declarations (~400 variants): plateau 95.00.
- `-alignment & addr` (any spelling, with or without addr or mask locals, any statement order): 92.26-92.37. It gives the target `and` operand order and, with a mask local, the target instruction order, but every register differs.
- `~(alignment-1)` forms 75-89; `-(u32)` / `0 -` same as base.
- Static inline tail commitLo(lo, [hi,] block, size) in all 24 parameter orders: 95.00 (hi read inside: 80). Inline alignBlock/alignDown helpers: 92.26-95.00. Whole-body inline allocLo: 92.3.
- Reusing an existing variable for -alignment (alignment), the header-size diff (addr, alignment, temp), free (hi, alignment, addr, temp), or a copy of block into addr: 92.1-95.00. Copy patterns (`x = size; ...`, `x = block + size; size = x;`, `x = block - lo; x += size;`): 92.4-95.00.
- hi/lo as u32/s32: no change. MemoryStack struct copy: 41.7. Reading hi from the global after the header stores: 80 (the header stores can alias it, so the load moves).
- match_sweep with --perm: 95.00.
- Sibling-shaped inline mask + freeSize local tried. With no addr local, `block = (u8*)(((u32)lo + alignment + 7) & -alignment)` (assigned later, hi or lo declared first, `-(u32)` mask, `(u32)(lo + ...)` cast, rounded local): 92.26. It gives the target `and` operand order, but `neg` overwrites r3 (alignment) and alignment+7 is scheduled before size+3. Block declared and initialised: 82.89. `(u32)lo + (alignment + 7)`: 72.05. Removing the hi local by computing `s32 freeSize = memoryUsedOrStorage.hi - (block + size)` before the header stores: 87.00 (an extra add); same with `size += block` first: 42.8-64.8.

- A copy of alignment through a `(u32)` or `(s32)(u32)` cast (a new variable in shadow_map's fn_800BDFE0) or a plain u32 copy, declared before, between or after hi and lo, used for the sum, the mask or both, with either `&` operand order: 95.00 at best.
next: none in C found; a second advisor review's leads (inline mask expression, freeSize local) are logged above. Target's operand order `and r3, r5, r3` suggests -alignment's virtual register is numbered after addr's, i.e. addr is not a named local declared before the mask; no spelling tried reproduces that with the target schedule.

## Open questions
- Names, not applied. `_OSAllocFromHeap` is not Dolphin OSAllocFromHeap. It has no heap handle and no OSPanic, and it bumps the game-global lo pointer. Proposed: stackAllocLo. allocateAlignedMemoryBlock allocates from the hi end. fn_800ACF78 resizes the last lo block (its blockSize local first holds the header-plus-padding offset, then the block's total size). fn_800ACFB0 frees a lo block. unkLoadingCleanupRelated frees a hi block. fn_800AD01C sets hi. fn_800AD038 sets lo. fn_800AD054 sets the lo and hi range.
- `memoryUsedOrStorage` (.bss 0x803C7898, 0xC) lives in another unit. It is declared extern as MemoryStack in `include/main/system/memory_stack.h`.
