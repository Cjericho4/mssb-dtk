# menus/menus/text_42BE8  (.text 99.50%, 16/18 functions matched)
readability pass pending: fn_2_44414, fn_2_44368, fn_2_44238, fn_2_44184
| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_2_44504 | exhausted | 99.01 | addressing of recruitmentStatus in the recruited loop (target add+lbz 0x31, ours addi+lbzx), plus register numbering |
| fn_2_430F4 | pending | 94.37 | missing r28 save and work address calculation in mode 21 |

## fn_2_44504
worked:
- phase-8 pairs written to the 0x197458 base (SORTED_KEY(m)), `i < k + 1`, the non-sentinel branch first, and LIST_A(i) re-read for the value: 99.0
- (s32) casts on the u8 recruitment and scout bytes (the target uses cmpwi): kept
dead ends:
- s16 or s32 typed index macros (((s16 *)p)[0x1977A2/2 + i]) in place of byte offsets: 76.4. Only the typed index form gives addis/addi/sthx.
- recruitmentStatus displacement forms (&tr-> form, raw byte offset, inline isRecruited): no gain

- Explicit state or candidate locals with signed recruitment reads reached 98.98 at best. An int counter for the entire function also changed the sort.
next: Keep the status displacement at +0x31 while the three unrolled bodies advance by 0x34. Check how the scratch list aliases the tracking array.

## fn_2_430F4
worked:
- Read type before the display fields. Keep the mode 2 and mode 21 cases in a switch.
- Use int for the character ID and s32 for the mission counter. Read shownOnPauseMenu as a signed byte.
dead ends:
- Changing all four mission fields to s32, permuting their read order, or changing the mission counter to int left the same saved register missing.
- Counting saved slots inline reached at most 93.18. Keep fn_2_44238 and its materialised BOOL. A u8 or s8 helper result hurts the standalone function.
next: The target saves r28 to hold the minimum level and uses addi then lwz for the lineup pointer. MWCC currently saves only r29 through r31.

## Unit boundary

- fn_2_42708 starts this unit at .text+0x42708. Its star mission switch references .data+0x13378. The script runner in the preceding unit references the 110-entry table at .data+0x12CEC.
- The descriptor block starts at .data+0x12EA8 after four bytes of padding. Both objects have 100% data.
- At .data+0x13310 the Vec ends at 0x1331C. The word at 0x1331C is 2. Both original and rebuilt objects have R_PPC_ADDR32 at 0x13320 to fn_2_481B8. The pointer at 0x13374 refers to the particle record at 0x13324.
