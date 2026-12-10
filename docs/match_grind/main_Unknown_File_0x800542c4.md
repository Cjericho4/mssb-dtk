# main/Unknown/File_0x800542c4  (.text 82.91%, 1/7 functions matched)
readability pass pending: fn_80055798

| function | status | pct | what is left |
|---|---|---|---|
| fn_800542C4 | pending | 99.93 | Case 3: valB is loaded to r5 in the target and r0 in ours (register swap of valA/valB). |
| fn_80054910 | pending | 80.58 | Size 468 vs 496 bytes; the log does not say which branch is missing. |
| fn_80054B00 | pending | 83.77 | Size 2068 vs 2164 bytes. Target re-extends sel/other at each use and keeps r28. Ours shares the extension. |
| fn_80055374 | pending | 98.77 | Register numbering in the step-flag block; the case 2/4 `^ 1` sequence; operand order of the second copy in the closing 2-iteration port loop. |
| fn_800559EC | pending | 94.04 | Target keeps r25 = &gameSetUpStep (used by the port-0 case 0x2C) and r31 = &stepFlags[...][port]; ours keeps an extra copy of port (mr r26, r23). |
| newMenuRelated | pending | 48.78 | The 16-byte option copy is an unrolled loop in the target with every load hoisted before the stores (r14-r31 live). Not touched since the first pass. |

## fn_800542C4

dead ends:
- Perm sweep and operand swaps in case 3: no gain, valB register only.

worked:
- 4-way switch on list id with per-list loops. Case 2/4 test is `((i == (s8)valA) ^ 1)` (cntlzw/srwi/xori): 99.93.

next: Case 3 valA/valB register swap (valB goes to r5 in the target, r0 in ours).

## fn_80054910

dead ends:
- u8 locals with `(s8)` at each use: 76.5.

worked:
- Body wrapped in `if (STEP_IS(...))`: +2.1.
- `s8` sel, valueA, valueB, and `int other = (s8)...`, with direct gameSettings reads: 73.89 to 80.58.

next: Find the 28-byte size gap (468 vs 496); the log does not say which branch is missing.

## fn_80054B00

dead ends:
- SetUpSelection view struct (SEL): no codegen change over raw byte offsets.

worked:
- Written from asm as sel/other (u8 raw, extsb at each use), three-way branch, case switch (2 copies), second-chance compare: 83.77.

next: Read sel/other through a macro, which may explain why the original does not CSE `(s8)sel`. The target keeps one more callee-saved register (stw r28).

## fn_80055374

worked:
- Whole body wrapped in `if (STEP_IS(...))`, where STEP_IS(flag, step) = `((flag) != (step)) ? FALSE : TRUE`, which gives the cntlzw/srwi/beq entry test.
- Record index written constant-first, `graphicsRelatedArray[off + firstHandle + idx]` (MENU_REC2), giving add/addi/slwi: 98.77.

next: Operand order in the second copy of the closing 2-iteration port loop (offsets 0x2f and 0x40).

## fn_800559EC

worked:
- `#pragma dont_inline on` around fn_80055798, so it is not inlined into the switch: 94.04.

next: Target keeps r25 = &gameSetUpStep and r31 = &stepFlags[...][port]. The loop pointer or induction form probably differs.

## newMenuRelated

dead ends:
- Global operands: no gain.
- Int counter: unrolls but interleaves loads and stores: 41.8.
- Struct block copy (lwz/stw): 46.75.

next: Target hoists all loads before the stores. No form tried gives that yet.

## Open questions
- `.data` is 4 bytes short. The target has a 4-byte object `gap_08_801000A4` after the jump table.
- Process ids 0x29-0x31 are not in `CHAR_SELECT_PROCESS` (that enum has 0x01-0x21 and 0x38-0x45). Left as literals; likely a game settings screen range.
- The gameSettings bytes used here sit in a SetUpSelection view struct local to this file: 0x36 mode (0/1), 0x37[port] flag, 0x3B[5] and 0x40[5] value tables, 0x45[port][4] and 0x55[port][4], 0x65[port] selected, 0x69[port] target. Placeholder names. The shared GameSettingsScreenState is untouched.
- Numeric element indices (0x106, 0x107, ...) have no enum.
