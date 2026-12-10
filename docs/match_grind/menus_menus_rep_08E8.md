# menus/menus/rep_08E8  (.text 95.75%, 31/45 functions matched)
readability pass pending: not recorded per function; check each 100% function before relying on it

| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_2_4A340 | pending | 99.40 | no open item recorded |
| fn_2_4A234 | pending | 99.58 | not touched yet |
| fn_2_49F7C | pending | 98.28 | extra unreachable trailing `blr` after the out-of-line preheader (236 vs 232 bytes) |
| fn_2_4917C | pending | 96.36 | inlined insert keeps `str` in its own register; terminator store `sthx` vs `add; sth 0x10` |
| fn_2_487A0 | pending | 94.90 | not touched yet |
| fn_2_481F4 | pending | 95.31 | 9x6 alloc-size loop dead IVs; minor store scheduling in resetSelectionSlots |
| fn_2_477C0 | pending | 90.65 | 9x6 alloc-size loop dead IVs (+5 / +0x5F per outer iteration) |
| fn_2_46D94 | pending | 90.39 | not touched yet |
| fn_2_48A1C | pending | 89.92 | `&AtBat_ButtonInput1` materialised after both delta stores; FPR numbering follows |
| fn_2_4AB1C | pending | 89.03 | the target's dead score clamps (never used) |
| fn_2_472C4 | pending | 88.25 | not touched yet |
| fn_2_478F4 | pending | 96.19 | the inlined fn_2_477C0 alloc-size loop's dead IVs |
| fn_2_47540 | pending | 86.85 | not touched yet |
| fn_2_4906C | pending | 57.43 | load side: target does `lwz 4(..)` from `bank + i*4`, with no induction variable on the load |

## fn_2_4A340
worked:
- Store order: `maybeHomeAway[1]` and `inning = 9` at the top; bitfield `e` before `d`. 99.40.
- Behaviour fix: the draft stored the low byte of `&g_d_GameSettings + s*10` into `outsAsPitcher`. The target stores `s*10 + 3*j`.
dead ends:
- Inner-loop statement orders (4 permutations), expression shapes (`j + j`, `(1 - i) * 12`, operand swaps), declaration orders: no gain.
next: none recorded.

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

## fn_2_481F4
worked:
- Case 0 LIT block calls `fn_2_48DB4` (inlined).
- Case 1 position reset calls `fn_2_48D08` (inlined).
- Slot init as loops with `s8 -1` sentinels and a static inline `resetSelectionSlots`: 91.7.
- Alloc block calls `fn_2_477C0` (inlined): 93.77.
dead ends:
- None recorded.
next: the target's 9x6 alloc-size loop carries two dead IVs (+5 and +0x5F per outer iteration). They are not reproduced yet.

## fn_2_477C0
dead ends:
- Nested 9x6 loop forms score lower than the flat 54-iteration loop.
next: the two dead IVs (+5 and +0x5F per outer iteration) in the 9x6 alloc-size loop.

## fn_2_478F4
worked:
- Body is `fn_2_477C0()`, `fn_2_47540()`, the slot loops, then `resetSelectionSlots()`: 96.19. The `resetSelectionSlots` order is -1 x4, then 0x2D77, 0x2D7B, 0x2D7C. `fn_2_481F4` stores 0x2D77 again after it.
next: the inlined `fn_2_477C0` alloc-size loop's dead IVs (as for fn_2_481F4).

## fn_2_48A1C
worked:
- Guarded atan2 as static inline `safeAtan2` (`if (0 == x && 0 == y) return 0; return atan2`): 88.4.
- `-1.0f` and `768.0f` as literals instead of the `lbl_2_rodata_9A0` / `9A4` externs: 89.92.
dead ends:
- `||`, if/else and ternary forms of the inline: 87.4 / 87.4 / 82.4.
- Stick pointer inline vs local, `+=`, statement placement: no gain or worse.
next: scheduling. The target materialises `&AtBat_ButtonInput1` after both delta stores; FPR numbering follows.

## fn_2_4AB1C
dead ends:
- Plain `s32` locals, a static inline clamp helper, an empty inline sink, an `if (debug)` dead call, a local array: all removed by the compiler (88.95 diff view).
- `volatile` locals keep the clamps but add stack stores.
next: none recorded. The residual is the target's dead score clamps (`lhz` both totals, clamp 0..99 into r0 and r4, never used).

## fn_2_4906C
worked:
- Store side: `((u16 **)base)[i + 0x6550B]` matches.
dead ends:
- Load-side forms `strings[i]`, `((u16 **)bank)[i + 1]`, `(strings + i)[0]`, `*(u16 **)((u8 *)bank + 4 + i*4)`: no better than 57.43.
next: the target loads `bank + i*4` and then `lwz 4(..)`, with no induction variable on the load side. Ours makes 5 extra IVs (304 vs 272 bytes).

## Open questions
- `.rodata` is 76.11% in the report. Literal conversions add our own pool entries, so the whole file needs literals in target order before `.rodata` can match. Converting one function alone lowered the unit `.rodata` score.
