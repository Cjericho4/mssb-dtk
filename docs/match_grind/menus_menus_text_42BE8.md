# menus/menus/text_42BE8  (.text 99.98%, 17/18 functions matched)
readability pass pending: fn_2_44414, fn_2_44368, fn_2_44238, fn_2_44184
| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_2_430F4 | pending | 99.52 | shownOnPauseMenu test is cmplwi in ours, extsb. in the target |

## fn_2_430F4
worked:
- Read type before the display fields. Keep the mode 2 and mode 21 cases in a switch. Use int for the character ID and s32 for the mission counter.
- `!character->...shownOnPauseMenu` (no s8 cast) with locals declared type, mode, minStars, minLevel: 99.52. Allocation now matches (r28-r31, inline uses r9/r0/r12); only the extsb. is missing.
dead ends:
- Changing all four mission fields to s32, permuting their read order, or changing the mission counter to int left the same saved register missing.
- Counting saved slots inline reached at most 93.18. Keep fn_2_44238 and its materialised BOOL. A u8 or s8 helper result hurts the standalone function.
- Every form that emits the extsb. ((s8)x == FALSE / == 0, !(s32)(s8)x, (int)(s8)x, (char)x, (s16)(s8)x, *(s8 *)&x, FALSE == (s8)x) puts type or mode in a volatile register: at most 93.97, across all 24 declaration orders x 24 read orders and all s16/s32 widths of the four locals.
- With the extsb. form: continue for the outer test, a tracker pointer, a row local, a display-rule pointer, nested ifs in case 21, a default case, nested type test, cast-free recruitment test, swapped compare operands: none above 93.97.
- fn_2_44238 body variants (direct loop, if/else returns, !!count, `return count != 0`) and an s16 parameter: no gain, and the last two break fn_2_439D0/fn_2_44238.
- `shownOnPauseMenu` retyped to s8 in the header with the `!x` test: 92.18, the same as the cast.
- With the extsb. form: each saved-lineup test spelling (`count != 0`, `> 0`, the helper without `== TRUE`, the ternary): 92.18 to 94.16. Reading mode, minStars, minLevel or type from the table at the use instead of a local: 83 to 92.
- decomp-permuter, about 25 minutes at -j 2 from the extsb. form (base 7240): its only better candidate put a statement before the first case label, which never runs.
- Diagnosis: with the extsb. form the starMissionRequirementsTable address (a mission-loop invariant) takes r0, which frees r11, so mode lands in r11 and r28 is not saved. In the target every volatile register is busy while mode is live, so mode gets r30.
next: needs a fresh reader. Look for a source shape that keeps r0 free of the requirements-table address in the extsb. form.

## Unit boundary

- fn_2_42708 starts this unit at .text+0x42708. Its star mission switch references .data+0x13378. The script runner in the preceding unit references the 110-entry table at .data+0x12CEC.
- The descriptor block starts at .data+0x12EA8 after four bytes of padding. Both objects have 100% data.
- At .data+0x13310 the Vec ends at 0x1331C. The word at 0x1331C is 2. Both original and rebuilt objects have R_PPC_ADDR32 at 0x13320 to fn_2_481B8. The pointer at 0x13374 refers to the particle record at 0x13324.
