# menus/menus/text_60F7C  (.text 97.40%, 12/17 functions matched)
readability pass pending: fn_2_60F7C fn_2_61104 fn_2_612A8 fn_2_61468 fn_2_61644 fn_2_61794 fn_2_61948 fn_2_61B6C fn_2_61D90 fn_2_61F5C
| function | status | pct | what is left (one line) |
| fn_2_62110 | pending | 84.97 | not worked in this pass |
| fn_2_625B0 | pending | 94.00 | not worked in this pass |
| fn_2_627F4 | pending | 94.00 | not worked in this pass |
| fn_2_62A38 | pending | 98.86 | colouring only: /100 magic constant in r7, target r10; r7-r11 shift through the show block |
| fn_2_62D18 | pending | 96.15 | `add` operand order base+index in the 0x72C4 reads |

## fn_2_62A38
dead ends:
- digits as three call-argument expressions, or as ones/tens/hundreds locals each set once: MWCC sinks the hundreds division to the third call (80.4)
- `value /= 10` between the calls with s16 value: blocks the sinking but adds an extsh (98.29); with s32 value it sinks again (80.4)
- `hundreds = value / 100; hundreds %= 10;` (96.76); `hundreds = value; hundreds = (hundreds / 100) % 10;` (98.89, same colouring)
- unrolled-loop forms (`for` with `value /= 10` or a divisor): not unrolled (70-71)
- static inline digit helper (s16 or s32 parameter, every body above): 80.4 or 98.89
- declaration order, function-scope locals, showRecord-style inline for the three node stores, `rec->state = 0x25` in each arm (96.25)
- value address forms: `workS16(0x72F0 + ...)` 98.89 with base added last; the current `workBase() + mode * 0x28 + (0x72F0 + unkA * 8)` has the target's add order (98.86)
worked:
- switch with case bodies 0, 2/0x11, 5, 6, 7 and empty 0x25; value read after the three node stores; hundreds computed before the first load_Icon and reaching the third call through a second definition (`digit = hundreds`)
next: find what colours the /100 magic constant after the 0/1 store constants (target r7 = 0, r9 = 1, r10 = magic); only register numbers differ

## Open questions
- Work area lbl_2_bss_1A824C + 0x1972C4: rows of 0x28 bytes (five 8-byte records, s32 at +0, s16 at +4) indexed by `*(s16 *)(+0x1976FA) + 1` and rec->unkA; row 0 is read when the mode is 6. No struct exists for it, so the source uses byte offsets.
- In fn_2_623AC the mode read must not share `workBase()` with the later row read (it is `*(s16 *)(lbl_2_bss_1A824C + 0x1976FA)`): through `workS16` MWCC CSEs `lbl + 0x190000`, which the target recomputes.
- g_d_GameSettings is declared locally as `u8[]` and read as `settings[0x12]`; the real type is GameInitVariables (include/static/UnknownHomes_Static.h) whose 0x12 field is the unnamed `_12`.
- Record states 0x25 (idle), 0x26 (hidden), 2, 5, 6, 7, 0x11 look like an enum, but none exists (same as text_636A4).
- .data is 0% (seven switch jump tables only); objdiff pairs the tables by order, so a function drafted without its switch shifts every later table pairing.
