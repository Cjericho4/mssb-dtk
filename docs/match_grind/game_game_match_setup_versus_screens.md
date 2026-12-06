# game/game/match_setup/versus_screens  (.text 98.63%, 15/20 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| championshipScreen | pending | 99.97 | settings pointer in r27, target uses r29 |
| chooseVsScreenSituation | pending | 94.00 | runner loads CSE'd; register priority of i, ok, s; lbl_3_common_bss_1323C reread |
| fn_3_21DE4 | pending | 98.68 | one extra unreachable `b` after the switch dispatch |
| fn_3_21C90 | pending | 98.82 | one extra unreachable `b` after the switch dispatch |
| fn_3_22ABC | pending | 92.53 | target re-reads g_Runners[2/3].rosterID; ours reuses the loaded values |

## championshipScreen
dead ends:
- All 6 declaration orders of settings, inning and i: no change.
worked:
- settings and inning as locals, and block-local tracker declared after vsScreenBegin in a nested block: 99.97.
next: give settings a second use, or move its declaration into the switch scope.

## chooseVsScreenSituation  (old name maybeSetVsIndOrScoutFlagChance)
dead ends:
- Removing `if (i == 45) i = 45;`: MWCC emits a ctr loop (mtctr); the target does not.
- `BOOL ok;` assigned after `s = ...`: no change.
worked:
- Inlined fn_3_22ABC and fn_3_22A20 (the target has no bl to them).
next: hoist ok and s to function scope or reorder the declarations so i gets lower register priority. The target reads lbl_3_common_bss_1323C again at the loop end (lis/addi/lwz); ours keeps it in a register.

## fn_3_21DE4
dead ends:
- `default: break;` in the 2-case switch dispatch: the extra unreachable `b` stays.
next: only the extra `b` differs. Try the if/else-if form or a different case order.

## fn_3_21C90
dead ends:
- `default: break;` in the 2-case switch dispatch: the extra unreachable `b` stays.
worked:
- else/if swapped so `AAC <= frame` is tested first: 82 to 98.8.
next: only the extra `b` differs. Try the if/else-if form or a different case order.

## fn_3_22ABC
worked:
- Local GameScoresControlsStruct* pointer for the fixed score access: 64 to 92.
- ABS on the int local `lead` gives the srawi idiom. ABS on the s16 field gives the branch form.
next: stop CSE of the runner loads. The target re-reads g_Runners[2/3].rosterID (lha) in the second block. The original may have used two separate inline helpers or a loop.

## Open questions
- lbl_3_common_bss_1323C is a pointer to the VsScreenState struct (declared only in this .c). The symbol size 0x288 is probably the pointee size.
- g_Scores._pad_AC is a real u8 field (also used by batter_ai.c). Rename proposal: not applied, because it touches another unit.
- Naming proposals, not applied, medium confidence: fn_3_21C90 is the camera fade-out draw process; fn_3_21DE4 is the matching fade-in; fn_3_24708 is per-entry logic for the vs, star-chance and homerun screens.
