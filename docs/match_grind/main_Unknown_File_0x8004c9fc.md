# main/Unknown/File_0x8004c9fc  (.text 97.68%, 28/35 functions matched)
readability pass: done for the functions matched on 2026-12-09 (fn_8004F10C, fn_8005138C, fn_8004D4F0, fn_8004CCC0,
challengeCaptainSelect_returnsCharID); older 100% functions are not recorded per function.

| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_8004D460 | exhausted | 99.94 | frame 0x20 in target, 0x10 here (target keeps `value` in a larger frame) |
| fn_8004DB90 | pending | 99.57 | hoisted &cs[0x78 + p] and &cursorPos[p] pointers in the 0x8D-indexed loop; ours folds the displacement |
| fn_8004E2EC | pending | 97.72 | target loads currentDrawingItem straight into its saved register; ours loads r3 and copies |
| captainSelect_processCursorMovement_getCharID | pending | 88.61 | 32 bytes short: sixth slot check of the unrolled search; r30/r31 bases |
| fn_8004F964 | pending | 97.59 | target walks a pointer over charSelectStruct for slotTeam[i]; prologue as fn_8004E2EC |
| charGrid_moveCursor | pending | 91.16 | ours keeps two charSelectStruct walks in the first loop, the target one |
| fn_80051D00 | pending | 95.75 | target hoists graphicsRelatedArray into r30 for the record-119 writes (ten saved registers, ours nine) |

## Shared lead for the pending six
The target keeps an extra base register that ours folds or rematerialises (a second charSelectStruct base next to a
walking pointer, graphicsRelatedArray hoisted, `&cs[0x78 + p]` hoisted), and loads currentDrawingItem straight into a
saved register. Gains so far came from spelling: MWCC does not share a base between a struct member, CHAR_SELECT_BYTE
and CSS_S8 views of the same object. Next: one spelling per base register the target implies, and find the statement
that keeps item live across the first call.

Record indices: where the target computes `firstHandle + i` and then adds the constant, the spelling is
`firstHandle + N + i`, i.e. CSS_SCENE_RECORD_AT(N, i). `CSS_CAPTAIN_RECORD(N + i)` commutes the add and
`fh + i + N` folds N into the displacement.

## fn_8004D460
worked:
- `values = &value;`; pointer walk in the slot search (84.44 -> 99.94).
dead ends:
- values[4] / `int values[1]` arrays; the per-port body as a static inline (83.33 called once, 99.11 in the loop);
  a pointer parameter. Frame stays 0x10.

## fn_8004DB90
worked:
- rgba write as CSS_SCENE_RECORD_AT(3, i) (99.57).
dead ends:
- casts on the hoisted pointers; pointer expressions; CSS_SCENE_RECORD_AT(i, 3) (99.02); mixed forms (98.45-98.83).
next: a loop-local pointer form that keeps the displacement unfolded.

## fn_8004E2EC
worked:
- `(challengeCaptainCharIDArray + mode * 6)[i]` inline; declaration order item, mode, i; all four loop sites as
  CSS_SCENE_RECORD_AT(N, i) (97.72; the loop body matches).
dead ends:
- pointer locals (93.32), `ptr++` walk (95.78), other index orders (93.4-97.5), prologue statement orders, item
  loaded after the call (96.98).

## captainSelect_processCursorMovement_getCharID
worked:
- lbl_800FCA60 + offset macros on the real objects; `s32 other`; slot search unrolled by MWCC; nav searches walk the
  row pointer; port timer through CSS_S8 at both tests (85.21 -> 88.61).

## fn_8004F964
worked:
- CSS_SCENE_RECORD_AT(N, i) at all 14 record sites (+0.02 each); icons and anchors walked as pointers
  (`icons++, anchors++, i++`) (94.58 -> 97.59).
dead ends:
- other step orders (97.51-97.53); a walked `s8 *team` for slotTeam (96.3); sweep found nothing.

## charGrid_moveCursor
worked:
- nav cases as search then store; conditions split as the target does; lbl_800FCA60 real objects; both nav searches
  walk the row pointer; the first loop walks characterIconsOnCSS (87.56 -> 91.16; now 8 bytes short, was 24 long).
dead ends:
- the row-pointer walk in only one nav case (90.91 / 90.12; inconsistent, not kept); `icons++, i++`; unk4C as an
  (s8) member read.

## fn_80051D00
worked:
- CSS_SCENE_RECORD_AT(N, i) per record group; icons/anchors walked as pointers; the second loop's 0x74 + i byte as
  `charSelectStruct.unk4C[0x28 + i]` (in bounds: unk4C is 0x48 bytes) (93.75 -> 95.75).
dead ends:
- lbl_800FCA60 real objects (92.39); `CSS_S8(0x4C + i)`; the 119/83 sites back to CSS_CAPTAIN_RECORD.

## Open questions
- fn_8004F10C / fn_8005138C / fn_8004F964 / fn_80051D00 write `(s8)charSelectStruct.slotTeam[i] + 4` in the load_Icon
  argument. The cast is a no-op on the s8 field and is kept for matching; it hints the original field or view was not
  s8 there. Passed to the user as a possible revert.
- Names: unk01 of Unk803C5F74 is a text-popup type from 0 to 10 (7, 8 and 10 hide parts; 9 loads icon 0xCD). unk1D
  shows sound 0x1C2. justify/verticalAlign 1 is centre. No enum exists for these.
- charSelectStruct raw offsets (0x74 team CPU flag, 0x78 per-port cursor state, 0x7C-0x7E scene state, 0x7F port
  timers, 0x8C/0x8D mode and port, 0x8E-0x92 scene flags) are CHAR_SELECT_BYTE() views. Promote them to
  CharSelectState fields once the menus REL side is reconciled. include/Unknown/File_0x8004e5b4.h is not touched.
- Readability: char-ID tables compare with 0xFF, because the table is a u8 view and CHAR_ID_NONE (-1) does not apply.
  Timer values -1 and -2, timer 0x1E, sounds 0x1B7/0x1BF/0x1C2 and the load_Icon type args 0x19/0x1A have no enum.
- fn_8004DB90 re-reads cs[0x8D] on every unrolled step, which looks like an original-game quirk (wrong index
  variable). It is kept as in the target.
