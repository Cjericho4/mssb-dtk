# menus/menus/rep_08E8  (.text 99.98%, 44/45 functions matched)

| function | status | pct | what is left |
| --- | --- | ---: | --- |
| fn_2_49F7C | pending | 98.28 | Unreachable blr after the loop preheader. |

## fn_2_4AB1C

Status: complete

Open question: The target reads the two totals and clamps them to 99. Only the first total has a lower bound check. The final use of the totals is unknown. The local loop tests the cap in reverse team order. MWCC removes the loop. Several different tests give identical output, so do not infer a scoring rule from the loop.

## fn_2_49F7C

worked:
- Three early returns folded into one `||` condition: 89.40.
- Length walk as static inline `glyphStrLen(str)`, and a count-down loop `for (; len >= pos; len--)`, which reproduces the out-of-line preheader: 98.28.
dead ends:
- Loop shapes: pointer walk, `while`, `pos <= i`, if/else wrap, positive condition: no gain.
- `str = NULL`, if/else and positive nested returns (with the two worked changes): no gain.
next: none recorded. Residual is the extra trailing `blr` after the out-of-line preheader.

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
