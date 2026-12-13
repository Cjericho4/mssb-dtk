# menus/menus/rep_08E8  (.text 99.57%, 40/45 functions matched)

| function | status | pct | what is left |
| --- | --- | ---: | --- |
| fn_2_4AB1C | pending | 89.03 | The unused score clamps disappear. |
| fn_2_49F7C | pending | 98.28 | Unreachable blr after the loop preheader. |
| fn_2_47540 | pending | 99.02 | The loop counter and third size swap r5 and r8. |
| fn_2_472C4 | pending | 97.77 | Register order differs from the first division onward. |
| fn_2_46D94 | pending | 99.86 | Last page and current offset swap registers in the R-trigger case. |

## fn_2_4AB1C
dead ends:
- Plain `s32` locals, a static inline clamp helper, an empty inline sink, an `if (debug)` dead call, a local array: all removed by the compiler (88.95 diff view).
- `volatile` locals keep the clamps but add stack stores.
- Removed outright (88.95): `(void)x`, bare `x;`, self-assign, empty `if`/`switch`, `if (x != x)` and `if (load != load)` around a call, `s32 dbg = 0; if (dbg) OSReport(...)`, dead `&x` pointers, `s16`/`u16`/`int`/`register` locals, ternary clamps, inline clamps called with the result discarded (multi-return, else-if, ternary, `s32 *` out-param), empty helpers defined before or after the caller (static, static inline, plain: all auto-inlined), uses in a later unrolled loop, dead stores to a local struct or s16 array.
- Kept but with extra code: zero-trip `for` (92.05, loop residue), `for (i = score0; i < score1; i++) {}` (95.46, ctr loop), dead stores folded into a real field (86.93).
- `s32 score[2]` filled and clamped (`if/else if` or ternary) in `for (i = 0; i < 2; i++)`: 95.83. Unrolling keeps the loads and compares but drops the `li` clamp values, and it clamps team 1 below 0, which the target does not. Not kept: the target's asymmetric clamp rules out a loop. Fill loop with clamp outside: 88.95; variable index outside a loop: stack stores (94.12).
- Diagnosis only (removed): `#pragma opt_dead_assignments off` gives 96.55, so the target's clamps are dead assignments that survived; `opt_dead_code off` changes nothing.
- The target puts team 1 in r4 rather than the free r3, so in the original its value seems to stay live past `lis r3, lbl_2_bss_1A824C@ha`: some use survived register allocation and was removed after it.
next: find a use of both values that survives IRO and register allocation but emits no code (for example a compare the backend folds after allocation, see loops.md "Target repeats an identical compare"); otherwise park it.

## fn_2_49F7C

worked:
- Three early returns folded into one `||` condition: 89.40.
- Length walk as static inline `glyphStrLen(str)`, and a count-down loop `for (; len >= pos; len--)`, which reproduces the out-of-line preheader: 98.28.
dead ends:
- Loop shapes: pointer walk, `while`, `pos <= i`, if/else wrap, positive condition: no gain.
- `str = NULL`, if/else and positive nested returns (with the two worked changes): no gain.
next: none recorded. Residual is the extra trailing `blr` after the out-of-line preheader.

## fn_2_47540

The four allocation sizes now use the same 19-entry stride as fn_2_477C0. The body is 0x23C bytes. Moving the counter declaration before or after all four sizes, making it unsigned, changing the rounding order or regrouping the total hurt the score. Check the type of the buffer table at HugeAnimStruct +0x2CEC.

## fn_2_472C4

Retail keeps the page size in r8 and the last page in r0. Width and signedness changes to the flags and a wider last-page temporary did not help. Taking the step from *page before caching the offset worked best.

## fn_2_46D94

The retail code loads the current offset in r5 and extends the last page into r6. This build does the reverse. A 32-bit flag mask removes a redundant extension. Changing the four halfword declarations or reversing the equality test did not fix the swap.

## Number formatting

The retail load at 0x49190 and addi at 0x491A4 set the base to .bss 0x55B8. The preview stores a float there at 0x48CA0. The next float starts at 0x55BC. The loader reads one state byte at 0x55C0. The formatter uses three halfwords at base +0xA, +0xC and +0xE, then sixteen halfwords at +0x10. Its last glyph fits before the next unit at 0x55E8.

The formatter needs the font table at +0x19542C as a struct field. A raw pointer cast scored 99.60%. The sign comparison near the start branches to two instructions that both set the width to three.

## Model allocation

The retail menus REL stores 54 consecutive 0x10-byte asset descriptors at .data 0x12EC0 through 0x1321F. Each descriptor has a size and flags at +4. The next two words at 0x13220 are zero.

The loop in fn_2_477C0 reads 54 words at 0x12EC4 + i * 0x130. Retail uses nine iterations with six reads each. The fourth read lands outside that list at 0x13254. It reads 0x18ED7000 and keeps 0x08ED7000 after the mask. Keep the stride for the code match. Do not use this loop to infer the spacing of character descriptors.

The same allocation code appears inline in fn_2_478F4 and fn_2_481F4. No named call sites for these three functions appeared in the retail menus disassembly. Runtime use remains unverified.

## Preview lighting

- Four white GXColor initializers occupy .rodata+0x938 through +0x947.
- fn_2_48DB4 reads the first three. Both final lights use the first color at +0x938.
- The camera frustum and preview scales share the floating-point constants that follow the colors.

## Number font table

- Index the source from the start of TextBank.strings. Use a signed byte offset and a signed count of 15. The load keeps the four-byte bank header as its displacement.
