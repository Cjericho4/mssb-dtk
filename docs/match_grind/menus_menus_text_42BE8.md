# menus/menus/text_42BE8  (.text 98.16%, 7/18 functions matched)
readability pass pending: fn_2_44414, fn_2_44368, fn_2_44238, fn_2_44184
| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_2_44504 | exhausted | 99.01 | addressing of recruitmentStatus in the recruited loop (target add+lbz 0x31, ours addi+lbzx), plus register numbering |
| fn_2_44014 | exhausted | 96.36 | loop induction numbering (target cs=r3, i*0x34=r4, i=r5; ours shifted) |
| fn_2_43E8C | exhausted | 97.02 | same induction numbering |
| fn_2_439D0 | exhausted | 98.99 | same induction numbering |
| fn_2_4358C | exhausted | 94.83 | register numbering |
| fn_2_43404 | exhausted | 96.07 | same induction numbering |
| fn_2_432EC | exhausted | 99.07 | same induction numbering |
| fn_2_430F4 | exhausted | 92.86 | register numbering: the DisplayRules base lands in r0 in ours |
| fn_2_42FC8 | exhausted | 99.13 | same induction numbering |
| fn_2_42EB0 | exhausted | 95.43 | same induction numbering |
| fn_2_42BE8 | exhausted | 99.63 | same induction numbering |

## fn_2_44504
worked:
- phase-8 pairs written to the 0x197458 base (SORTED_KEY(m)), `i < k + 1`, the non-sentinel branch first, and LIST_A(i) re-read for the value: 99.0
- (s32) casts on the u8 recruitment and scout bytes (the target uses cmpwi): kept
dead ends:
- s16 or s32 typed index macros (((s16 *)p)[0x1977A2/2 + i]) in place of byte offsets: 76.4. Only the typed index form gives addis/addi/sthx.
- recruitmentStatus displacement forms (&tr-> form, raw byte offset, inline isRecruited): no gain

## fn_2_4358C
worked:
- mode 3 is a switch on type (0x49, 0x42); s8 reads of work+0x197843; settings[0x36] tested after 0x197843; int bit mask; case order follows the target's captain order: 94.6
dead ends:
- declaration order of i and j: no change

## fn_2_430F4
worked:
- switch(mode) with case 2 before 0x15; fn_2_44238(minStars) == TRUE with the real helper inlined

## Family notes (fn_2_42BE8, 42EB0, 42FC8, 430F4, 432EC, 43404, 439D0, 43E8C, 44014)
worked:
- `type` read before `mode`; (s8) cast on shownOnPauseMenu (except 42EB0, which scores lower with it)
- rule->_8 hoisted to a local (fn_2_42BE8 only)
dead ends:
- req and rule declaration swap: no effect
- walking the cs pointer: helps fn_2_43E8C only, hurts the others
- fn_2_42EB0 and fn_2_43E8C: `u8 *row` at function scope declared first, `cs = &characterStaticIndexes[i]` inside the loop, no `pair` local, rule and req in the other order, (s8) on shownOnPauseMenu: 94.93 / 95.31, below the current forms. An unsized `characterStaticIndexes[]` extern: no change. The target initialises i, the i * 0x34 offset and the cs pointer in that order; ours initialises cs first
- bool helpers (fn_2_44238, 44368, 442E8): u8 return with an (s32) caller cast helps the callers but hurts the standalone helpers (s8 return worse). `return (cond) ? TRUE : FALSE;` keeps all three at 100 standalone and keeps the callers' materialised bool.

## Open questions
- None beyond the register-numbering residue above.

## Unit boundary

- fn_2_42708 starts this unit at .text+0x42708. Its star mission switch references .data+0x13378. The script runner in the preceding unit references the 110-entry table at .data+0x12CEC.
- The descriptor block starts at .data+0x12EA8 after four bytes of padding. Both objects have 100% data.
- At .data+0x13310 the Vec ends at 0x1331C. The word at 0x1331C is 2. Both original and rebuilt objects have R_PPC_ADDR32 at 0x13320 to fn_2_481B8. The pointer at 0x13374 refers to the particle record at 0x13324.
