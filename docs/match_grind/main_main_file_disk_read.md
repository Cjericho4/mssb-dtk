# main/main/file/disk_read  (.text 98.92%, 7/8 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| DecompressDiskData | pending (asm kept) | 95.09 | The draft (from upstream) uses asm blocks (`mtctr`, `loop:`/`bdnz`, `li r28-r30, 0`) and `#pragma opt_unroll_factor_limit`. In plain C the best is 80.90: the target's guardless, un-unrolled mtctr/bdnz copy loop and the unused r28-r30 saves have no C form found. User decision (2026-12-10): keep the asm draft for now; don't replace it with the C form. |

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
next: none in C or clean asm. The open question is what makes the target save r28-r30 without using them; neither a C loop nor a clean asm block does. The plain C form above stays on record; the asm draft is kept by user decision.

## Open questions
- `compressedFlag - 1` in case 0 of ReadDataFromDisk looks like a compression-type enum. No enum exists in the repo, so it stays literal.
- Literals with no named constant: priority 0x1f, the detached flag, segment size 0x20000, align 32, and the 0x8000 read-window size.
- The header is also included by dvdsys.c, file/dvd_cancel_callback1.c, file/dvd_init.c and sound/sound_setup.c (scores now: .text 71.40, 100, 99.65, 100).
- `volatile` on DataWriteBottom/DataWriteTop (and ReadOffset, segmentCount) in DataVars: only this file touches the write pointers, so it is unproven whether another thread polls them; removing it costs DecompressDiskData about 1 point.
- fn_800A6870, fn_800A6890 and fn_800A68D4 (gap functions placed by default) touch only the loader state lbl_803C6CF8 (0x6D0, 0x6D8, 0x6F0, 0x714, 0x630 semaphore, thread2), never gDataDecompressorValues. The same state is used by dvdsys.c, which starts right after at 0x800A6900, and the two ARQ callbacks are passed only by fn_800A77A0 (file/dvd_init.c). They may be the head of dvdsys.c rather than the tail of this file.
- The byte at loader state 0x714 is a load-state value (0..4 here and in dvdsys.c); enum-shaped, no enum exists. 0x6D0/0x6D4/0x6D8 look like a retry reload count, a countdown and its enable flag; left as LS() offsets like dvdsys.c.
- system/main.c declares `void fn_800A6870(s32, s32)`; the real one is `s32 fn_800A6870(u8 enable, s32 count)` and returns the previous count.
