# main/Unknown/File_0x80048eb8  (.text 73.55%, 0/1 functions matched)
| function | status | pct | what is left (one line) |
|---|---|---|---|
| startGameRelated | pending | 73.55 | DIFF_INSERT/DELETE blocks in the controlOptions copy loop: target walks the copy with a ctr-driven pointer (r7 = gameSettings + 4*i) and reloads lis/addi per branch; D/E/F block load order |

## startGameRelated
worked:
- pointer locals (gs, gsu, gd, inn, mi, sst, mn, lbl) replaced with inline casts; frame is 0x10 as in the target (kept)
- step dispatch as `s32 step = gs[0x35]; if (step != 1) { if (step >= 2) return; ... }`, which matches the target's signed compare order (kept)
next: a pointer-walk loop form for the controlOptions copy (a `for` over u8 pointers, with dst computed from the inningSetting base plus an offset). Then the D/E/F block load order.

## Open questions
- extab (0x80006068) and extabindex (0x80007BFC) are both 0% for the unit. The target's extab flags are Large Frame, saved GPR r31, no frame pointer. Re-check once the frame and saved registers match.
- lbl_803C5EE0 is declared u16[11] in src/Unknown/File_0x80049c80.c and is used here as byte stores at +0x15 through a u8 cast. A shared declaration is worth considering once the unit reaches 100%.
- The aiPosSwapInputs store at 0xCF40 has no field in UnknownHomes_Static.h. It stays a raw byte store.
- gameSettings byte offsets (0x34, 0x35 as the step byte, 0x36, 0x3C..0x48) are raw. inningSetting.controlOptions[k] offsets are raw (stride 7). The GameControlOptions field names have not been checked.
