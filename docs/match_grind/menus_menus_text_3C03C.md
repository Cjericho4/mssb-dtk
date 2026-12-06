# menus/menus/text_3C03C  (.text 99.13%, 10/13 functions matched)
| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_2_3DAB8 | exhausted | 99.24 | target uses `lbzu r0,0x1a(r4)` with `stb 0(r4)`; ours uses lbz/stb at 0x1a; g_d_GameSettings vs currentDrawingItem lis order |
| fn_2_3CD34 | exhausted | 99.97 | slot-state value: target does `lbz` into r3 plus two extsb; ours does `lbz r0` |
| fn_2_3C7DC | exhausted | 94.54 | unrolled clear loop: target holds 0 in r10 and precomputes 5 addresses; ours uses mr copies (+24 bytes) |

## fn_2_3C7DC
worked:
- index form WB(0x19789F + i) on the raw pointer, cases in code order (6,8,10,12,14,16,7,9,11,13,15,17,18), CHAR_IDs
- 19-flag all-set check written as an explicit && chain of s8 lvalues (target is fully unrolled, extsb.)
- flag compares in the per-i path via an (s8) cast on the u8 (index form p[i+0x43C2])
dead ends:
- first clear loop with inline helper, setSlotState(i,0) inline, s8 store, counter types s16/u8/u32/s8: no gain

## fn_2_3CD34
worked:
- full redraft in target code order for the cases (0,1,2,7,8,3,4,5,6,9..12). fn_2_46D94 takes 5 args (..., 6, 9); the old draft passed 3 (a real bug), and compared (u8)slot where the target compares (s8)ctx[0x444B].
- case 2 work pointer as a local `u8 *w` for the slot-state read
- PadInput struct array for AtBat_ButtonInput1 (fixes the lis order of the pad base)
dead ends:
- slot state as u8 v with (s8) compares, s8 v, inline reads, s8* lvalue: 99.78, worse
next: lbz into r3 with two extsb (target), where ours uses lbz r0.

## fn_2_3DAB8
worked:
- PadInput struct, and settings pointer hoisted to a local `u8 *settings`
- flag = base + idx; flag += 0x1A (kept)
dead ends:
- repeated global expression, fake struct field, &struct.characterUnlocked[idx], function-scope pointer: no change
- including static/UnknownHomes_Static.h for GameInitVariables conflicts with the PadInput AtBat_ButtonInput1 declaration; the cast macro loses the pad lis order
next: lbzu r0,0x1a(r4) with stb 0(r4) in the target. Not tried.

## Open questions
- .data is only the six jump tables and scores 0%. The log ties this to fn_2_3C7DC being 24 bytes long (the .rel targets shift). Not resolved.
- Enum-shaped values with no enum: the slot state byte at work+0x789F (0 open, 1 cleared, 2 locked); TextItem.state (0/1 handshake); FLAGS[] bytes are per-message "shown" flags with unknown names.
