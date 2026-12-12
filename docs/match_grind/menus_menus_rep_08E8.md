# menus/menus/rep_08E8  (.text 97.26%, 38/45 functions matched)

| function | status | pct | what is left |
| --- | --- | ---: | --- |
| fn_2_4AB1C | pending | 89.03 | The unused score clamps disappear. |
| fn_2_49F7C | pending | 98.28 | Unreachable blr after the loop preheader. |
| fn_2_4917C | pending | 96.36 | The glyph array uses an extra register. |
| fn_2_4906C | pending | 57.43 | The bank load introduces five extra induction variables. |
| fn_2_47540 | pending | 99.02 | The loop counter and third size swap r5 and r8. |
| fn_2_472C4 | pending | 88.25 | Cursor movement remains open. |
| fn_2_46D94 | pending | 90.39 | Cursor movement remains open. |

## fn_2_4AB1C

dead ends:
- Plain `s32` locals, a static inline clamp helper, an empty inline sink, an `if (debug)` dead call, a local array: all removed by the compiler (88.95 diff view).
- `volatile` locals keep the clamps but add stack stores.
next: none recorded. The residual is the target's dead score clamps (`lhz` both totals, clamp 0..99 into r0 and r4, never used).

## fn_2_49F7C

worked:
- Three early returns folded into one `||` condition: 89.40.
- Length walk as static inline `glyphStrLen(str)`, and a count-down loop `for (; len >= pos; len--)`, which reproduces the out-of-line preheader: 98.28.
dead ends:
- Loop shapes: pointer walk, `while`, `pos <= i`, if/else wrap, positive condition: no gain.
- `str = NULL`, if/else and positive nested returns (with the two worked changes): no gain.
next: none recorded. Residual is the extra trailing `blr` after the out-of-line preheader.

## fn_2_4917C

worked:
- Calls `fn_2_49F7C` instead of a hand-copied static inline (MWCC inlines it): 86.0.
- No cached `glyphs` local; `width = 3` duplicated under the `if (value < 0)` and else branches; separate `(flags & 0x20) || (0x40) || (0x80)` tests; `s32` loop counter; separator copied to a local before the glyph loop; `fullWidth` computed first and reused for `space`: 91.4.
- Fixes to `fn_2_49F7C` above: 96.36.
dead ends:
- `value * -1` and `-1 * value` (target has `mulli -1`, ours `neg`); a `glyphs` local for the terminator; inline-argument forms (`&glyphs[0]`, a cast, `dst =`): no gain.
next: none recorded. Residual: the inlined insert keeps `str` in its own register; the terminator store is `sthx` in the target.

## fn_2_4906C

worked:
- Store side: `((u16 **)base)[i + 0x6550B]` matches.
dead ends:
- Load-side forms `strings[i]`, `((u16 **)bank)[i + 1]`, `(strings + i)[0]`, `*(u16 **)((u8 *)bank + 4 + i*4)`: no better than 57.43.
next: the target loads `bank + i*4` and then `lwz 4(..)`, with no induction variable on the load side. Ours makes 5 extra IVs (304 vs 272 bytes).

## fn_2_47540

The four allocation sizes now use the same 19-entry stride as fn_2_477C0. The body is 0x23C bytes. Moving the counter declaration before or after all four sizes, making it unsigned, changing the rounding order or regrouping the total hurt the score. Check the type of the buffer table at HugeAnimStruct +0x2CEC.

## fn_2_472C4

Check which values stay in halfword locals across the divide.

## fn_2_46D94

Compare the inline pad read and the signed page calculations with fn_2_472C4.

## Model allocation

The retail menus REL stores 54 consecutive 0x10-byte asset descriptors at .data 0x12EC0 through 0x1321F. Each descriptor has a size and flags at +4. The next two words at 0x13220 are zero.

The loop in fn_2_477C0 reads 54 words at 0x12EC4 + i * 0x130. Retail uses nine iterations with six reads each. The fourth read lands outside that list at 0x13254. It reads 0x18ED7000 and keeps 0x08ED7000 after the mask. Keep the stride for the code match. Do not use this loop to infer the spacing of character descriptors.

The same allocation code appears inline in fn_2_478F4 and fn_2_481F4. No named call sites for these three functions appeared in the retail menus disassembly. Runtime use remains unverified.
