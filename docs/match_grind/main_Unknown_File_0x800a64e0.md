# main/Unknown/File_0x800a64e0  (.text 98.92%, 7/8 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| DecompressDiskData | pending | 95.09 | Register mismatch only. Target: repetition r6, BytesToRead r5, DataWriteBottom r4. Ours: repetition r5, BytesToRead r4, DataWriteBottom r3. The target starts with `lis r31` before `stmw` (scheduling). |

## DecompressDiskData

worked:
- `tP = v->DataWriteTop` moved after `asm { mtctr repetition }`: 91.64 to 95.00.
- `loop:` label in its own asm block after the tP load (target order: mtctr; lwz tP; loop:): 95.09.

dead ends:
- `repetition = ReadBits(...) + LZSS_MINIMUM_REPETITION_SIZE` as one expression: 95.09, neutral. Reverted to two statements.
- Bounds-check operands swapped (`&ptr < bottom | BytesToRead < 0`): 95.09, neutral. Reverted.
- Dropping `register` from `repetition`: compile error, because the asm uses it as a register operand.

next: Local declaration order and the expression order of the bounds check. Neither is tried yet.

## Open questions
- `compressedFlag - 1` in case 0 of ReadDataFromDisk looks like a compression-type enum. No enum exists in the repo, so it stays literal.
- Literals with no named constant: priority 0x1f, the detached flag, segment size 0x20000, align 32, and the 0x8000 read-window size.
- The header is shared with `src/Unknown/File_0x800a75ec.c` and `src/Unknown/File_0x800a76bc.c`. The scores of those two files after the header change are not recorded.
- fn_800A6870, fn_800A6890 and fn_800A68D4 (gap functions placed by default) touch only the loader state lbl_803C6CF8 (0x6D0, 0x6D8, 0x6F0, 0x714, 0x630 semaphore, thread2), never gDataDecompressorValues. The same state is used by dvdsys.c, which starts right after at 0x800A6900, and the two ARQ callbacks are passed only by fn_800A77A0 (File_0x800a76bc.c). They may be the head of dvdsys.c rather than the tail of this file.
- The byte at loader state 0x714 is a load-state value (0..4 here and in dvdsys.c); enum-shaped, no enum exists. 0x6D0/0x6D4/0x6D8 look like a retry reload count, a countdown and its enable flag; left as LS() offsets like dvdsys.c.
- File_0x80008e00.c declares `void fn_800A6870(s32, s32)`; the real one is `s32 fn_800A6870(u8 enable, s32 count)` and returns the previous count.
