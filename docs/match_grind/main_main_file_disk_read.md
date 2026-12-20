# main/main/file/disk_read  (.text 98.92%, 7/8 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| DecompressDiskData | pending (asm kept) | 95.09 | The draft (from upstream) uses asm blocks (`mtctr`, `loop:`/`bdnz`, `li r28-r30, 0`) and `#pragma opt_unroll_factor_limit`. In plain C the best is 80.90: the target's guardless, un-unrolled mtctr/bdnz copy loop and the unused r28-r30 saves have no C form found. User decision (2026-12-10): keep the asm draft for now; don't replace it with the C form. The target looks like hand-written asm (see the evidence below). |

## DecompressDiskData
worked:
- Current source (upstream asm draft): 95.09.
- Best plain C, not applied: `do { *tP = tP[-lookBack]; tP++; } while (--repetition);` (same semantics as the target's mtctr loop, including a wrapped count of 0), with `repetition` not `register`, no `i`, and no pragma (the pragma is a no-op): 80.90.
dead ends:
- `for (i = 0; i < repetition; i++)`, `while (repetition--)`, `while (repetition-- != 0)`, `for (; repetition > 0; repetition--)`, `for (i = repetition; i != 0; i--)`, indexed `tP[i] = tP[i - lookBack]`, separate `src` pointer: all unroll 8x with a zero-trip guard, 1.2 to 33.9.
- do/while variants (`++i < repetition`, `tP < end`, `tP != end`, `--i != 0`, `repetition-- > 1`, decrement in the body, `for (;;)` with break): 76.9 to 80.9, all `subic.`/`bne` or `cmplw`, never mtctr.
- `*tP++ = tP[-lookBack]`, `*(tP - lookBack)`, s32 repetition, one-expression repetition: neutral.
- Diagnosis only: `#pragma opt_unroll_loops off` / `opt_unroll_factor_limit 0` change nothing; GC/1.3.2, 2.0, 2.5, 2.7 and 3.0a3 give the same loop shapes as 2.6. So the target's loop is not a compiler-setting effect.
- Dropping `volatile` from DataWriteBottom/DataWriteTop in the header: 79.86, restored (only this file uses those fields).
- Clean asm test (whole copy loop as one asm block, no C statement inside it, no `li r28-r30` lines, no pragma), measured 2026-12-10:
  - Named `r0`/`r5` in the block, `tP` load/store inside or outside it: 78.91 to 82.28. Naming `r0` in an asm block stops MWCC from using r0 anywhere else in the function, but the target's C parts use r0 freely, so the original block (if any) did not name r0.
  - C locals for the temps (`subf src, lookBack, tP; lbz b, 0(src); stb b, 0(tP)`): 80.47, or 83.83 with `mtctr` in its own block before the `tP` load. The C parts then match apart from numbering, but r28-r30 are no longer saved, so lookBack lands in r30 and the frame is 0x10 instead of 0x20.
  - So a clean asm loop does not reproduce the target either. Only the fake `li r28-r30` clobbers make the saves appear.
- `register` on any mix of dataFlag, repetition, lookBack, i and tP in the do/while (80.90) and `for` (11.93) forms: no change. The asm draft with `gDataDecompressorValues.` in place of `v->`: 90.52.
- The copy loop in a `static inline` helper (do/while or `for`, returning tP or taking `v`): the same scores as the plain forms.
- Observations, not yet used: the target's copy loop is exactly the remainder loop MWCC emits for `for (i = 0; i < repetition; i++)` (`mtctr; subf; lbz; stb; addi; bdnz`), minus the zero-trip guard and the 8x main loop. `stmw r27` saves r27-r31 as one range, so the real question is why lookBack got r27 rather than r30. The volatile registers are shifted too: the target loads into r5/r6 where ours uses r4/r5, and forms `v` with `lis r31` directly.
- More loop forms: do/while with signed `--n > 0` or `n-- != 1` (`subic.`/`cmplwi` loops), `for` with a u8 or u16 counter (`cmplw` loop with `clrlwi`), `for` with an int counter or an end pointer (guard and 8x unroll). None gives a ctr loop without a guard.
- `v` formed in r31: `register DataVars *v`, `v` named inside an asm block, `(DataVars *)(u32)&...`, a u32 address local, `#pragma register_coloring off`: all give `lis r3` then `addi r31, r3`.
- Whole-file compiler sweep: GC/1.3.2 to 2.7 keep the other seven functions at 100 and this one at 95.09. GC/1.0 to 1.2.5n and 3.0a3 to 3.0a5.2 drop the other functions to 34-77, so the file is a 1.3.2-2.7 build. 3.0a3 and later do form `v` as `lis r30/r31; addi` in one register like the target (asm draft 95.86), but still unroll with a guard.
- Evidence that the original function was hand-written asm, not compiled C:
  - `lis r31, X@ha; addi r31, r31, X@l` occurs nowhere else in the binary. The other 1,894 functions with a same-register lis/addi pair all use a volatile register, and 1.3.2-2.7 always build a saved-register address through a volatile temp.
  - Every other variable-count ctr loop in the binary has a zero-trip guard.
  - The unused r28-r30 fit asm that saved r27 and r31 with one `stmw r27`. Compiled code leaves unused saved registers only when code is deleted after register allocation (fn_2_EAE0, code after an infinite loop), and that cannot produce the `lis r31` pair.
- Format reference: no other GameCube decomp has this decompressor; nlopez99/mssb-decomp holds the same asm draft (the source of ours). The format is the game's own bit-stream LZSS, not Yaz0 or LZ10: 1-bit flag (1 = literal), 8-bit literal, N-bit distance + 1, M-bit length + 2, and a field that spans two words keeps the leftover bits as its high part. MSSB-Editor's `crates/mssb-core/src/lzss.rs` implements it.
next: no C lead. The function is probably hand-written asm in the original, so the choice is the user's: keep the asm draft (95.09), or allow an `asm` function that reproduces the target, which the no-new-asm rule forbids today. The plain C form above stays on record.

## Open questions
- `compressedFlag - 1` in case 0 of ReadDataFromDisk looks like a compression-type enum. No enum exists in the repo, so it stays literal.
- Literals with no named constant: priority 0x1f, the detached flag, segment size 0x20000, align 32, and the 0x8000 read-window size.
- The header is also included by dvdsys.c, file/dvd_cancel_callback1.c, file/dvd_init.c and sound/sound_setup.c (scores now: .text 71.40, 100, 99.65, 100).
- `volatile` on DataWriteBottom/DataWriteTop (and ReadOffset, segmentCount) in DataVars: only this file touches the write pointers, so it is unproven whether another thread polls them; removing it costs DecompressDiskData about 1 point.
- fn_800A6870, fn_800A6890 and fn_800A68D4 (gap functions placed by default) touch only the loader state lbl_803C6CF8 (0x6D0, 0x6D8, 0x6F0, 0x714, 0x630 semaphore, thread2), never gDataDecompressorValues. The same state is used by dvdsys.c, which starts right after at 0x800A6900, and the two ARQ callbacks are passed only by fn_800A77A0 (file/dvd_init.c). They may be the head of dvdsys.c rather than the tail of this file.
- The byte at loader state 0x714 is a load-state value (0..4 here and in dvdsys.c); enum-shaped, no enum exists. 0x6D0/0x6D4/0x6D8 look like a retry reload count, a countdown and its enable flag; left as LS() offsets like dvdsys.c.
- system/main.c declares `void fn_800A6870(s32, s32)`; the real one is `s32 fn_800A6870(u8 enable, s32 count)` and returns the previous count.
