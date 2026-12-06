# main/Unknown/File_0x800a64e0  (.text 98.75%, 4/5 functions matched)

| function | status | pct | what is left |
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
