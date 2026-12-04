# main/Unknown/File_0x800542c4

Status: in progress (second pass [O2] 2026-12-04: unit 82.08 -> 82.91; not flipped)

Unit: 19.79% -> 82.08%.  Sections: .text 81.6%, .data 98.8% (target 2920 B, ours 2916 B), .bss 100%, extab 92.9%.

| Function | Size (target/ours) | Before | After | Status |
|---|---|---|---|---|
| fn_800542C4 | 1612 / 1612 | 0 | 99.93 | pending |
| fn_80054910 | 496 / 496 | 71.75 | 73.89 | pending |
| fn_80054B00 | 2164 / 2068 | 0 | 83.77 | pending |
| fn_80055374 | 1060 / 1060 | 0 | 98.77 | pending |
| fn_80055798 | 596 / 596 | 90.57 | 91.68 | pending |
| fn_800559EC | 1844 / 1816 | 0 | 94.04 | pending |
| newMenuRelated | 2216 / ? | 48.78 | 48.78 | pending (not touched this pass) |

What the file is: the per-frame logic of the game set-up (settings) screen.
fn_800559EC is the drawing-item callback (set by newMenuRelated). Per port (0,1) it
switches on gameSetUpStep.currentCharacterSelectProcess (0x29..0x31, jump table
jumptable_80100080) and runs one animation step machine on stepFlags[8][port]
(START -> PLAYING -> DONE). fn_800542C4(slot, other, scene) refreshes the highlighted
option icons of list `slot`; fn_80054B00 / fn_80054910 are the start / wait halves of a
selection move, fn_80055374 / fn_80055798 the start halves of the screen-in / screen-out
animations.

## Log
- [S1] drafted fn_80054910 (step flag 8 sequencer, compares selection bytes in gameSettings) -> 71.75%
- [S1] drafted fn_80055798 (starts record playback for menu records) -> 90.57%
- [S1] fn_800542C4: drafted as 4-way switch on list id with per-list loops; case 2/4 test is `((i == (s8)valA) ^ 1)` (cntlzw/srwi/xori idiom) -> 99.93%
  next: case 3 valA/valB register swap (valB loaded to r5 in target, r0 in ours).
- [S1] fn_80055374: wrap whole body in `if (STEP_IS(...))`, where STEP_IS(flag, step) = `((flag) != (step)) ? FALSE : TRUE` reproduces the `cntlzw; srwi.; beq` entry test used by every step function in this unit (plain `==` / early return gives cmplwi/bne) -> 98.77%
  The record index must be written constant-first, `graphicsRelatedArray[off + firstHandle + idx]` (MENU_REC2), to get `add; addi; slwi` instead of a displacement-folded form.
  next: the 2-iteration port loop at the end is compiled as an unrolled pair in the target with separate constants; second copy's `0x2f`/`0x40` offsets differ in operand order.
- [S1] fn_80054B00: written from asm as sel/other (u8 raw, extsb at each use) + three-way branch + case switch (2 copies) + second-chance compare; -> 83.77%, size 2068 vs 2164
  next: target re-does `extsb` of sel/other at each use (no CSE) and keeps one more callee-saved register (stw r28), ours CSEs the sign-extended value into r8/r9. Something in the original prevents CSE of `(s8)sel` (maybe sel/other are s8 params read through a macro). The SetUpSelection view struct (SEL) did not change codegen vs raw byte offsets.
- [S1] fn_800559EC: switch(process) with 6 live cases; fn_80055798 must not be inlined into it (`#pragma dont_inline on` around 80055798) -> 94.04%
  next: ours keeps an extra copy of `port` (mr r26,r23) and r22..r31 vs target r23..r31; target keeps r25 = &gameSetUpStep (used by the port-0-only case 0x2C) and r31 = &stepFlags[...][port]. Probably the loop induction/pointer form differs.
- [S1] fn_80054910/fn_80055798: converted early return to wrapped `if (STEP_IS(...))` -> +2.1 / +1.1 points.
- [S1] data: lbl_800FF540 (0xB40 B) is a UIRecordDescriptor[90] list, now defined in C from the target bytes (all unk fields zero); lbl_802E4BB0[0x10] defined (.bss 100%).

## Open questions
- .data is 4 bytes short (target has a 4-byte object gap_08_801000A4 after the jump table).
- Process ids 0x29..0x31 are not in CHAR_SELECT_PROCESS (that enum has 0x01..0x21 and 0x38..0x45); left as literals. Likely a "game settings screen" process range.
- gameSettings bytes used here (SetUpSelection view struct local to this file): 0x36 mode (0/1), 0x37[port] flag, 0x3B[5]/0x40[5] value tables, 0x45[port][4]/0x55[port][4], 0x65[port] selected, 0x69[port] target. Placeholder names; shared GameSettingsScreenState left untouched.
- readability pass: not done for fn_800542C4 (99.93%, not 100%); numeric element indices (0x106, 0x107...) have no enum.

## [O2] session (2026-12-04): unit 82.08 -> 82.91 (report)

| Function | Before | After | Size ours/target |
|---|---|---|---|
| fn_80055798 | 91.68 | 100 | 596/596 |
| fn_80054910 | 73.89 | 80.58 | 468/496 |
| others | unchanged | | |

- fn_80055798: records 0x20..0x22 are a 3-iteration loop `MENU_REC(scene, i + 0x20)` (the target keeps
  `addi; slwi; lwzx` per record, which constant indices fold into the displacement); gameSettings read through the
  GS macro (no local pointer); `(s8)GS[0x3C] == 1` (cmpwi). Readability: GAME_TYPE_CHALLENGE.
- fn_80054910: s8 sel / valueA / valueB, `int other = (s8)...` (sweep), direct GS reads -> 80.58. The target keeps
  the raw bytes and sign-extends at every use; u8 locals with (s8) at each use scored lower (76.5).
- newMenuRelated: the 16-byte option copy is an unrolled loop in the target with every load hoisted before the
  stores (r14..r31 live). Tried: global operands, int counter (unrolls but interleaves, 41.8), struct block copy
  (lwz/stw, 46.75); reverted.
- fn_800542C4: perm sweep and operand swaps in case 3 -> no gain (valB register only).
- fn_80055374: remaining diffs are register numbering in the step-flag block and the case 2/4 `^ 1` sequence.
