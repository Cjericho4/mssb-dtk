# main/Unknown/File_0x8004c9fc  (CSS TU)  first pass [S1] done

Status: in progress (second pass [O2] 2026-12-03: unit 86.16 -> 96.24; [O4] 2026-12-09: 27/34 at 100; not flipped)

Baseline (rep_c20): 33.45%, 8/34 at 100%.  After [S1]: 86.16% .text, 16/34 at 100%, all 34 functions drafted.
Section: .text 86.16, extab 94.3; .data/.sdata have no C data (externs only; asm links them).
Flags: -cpp_exceptions on (configure.py), -inline auto (not deferred); functions in address order.

| function | status | pct |
|---|---|---|
| fn_8004C9FC, fn_8004CA08, fn_8004CA14, fn_8004CA48, exitMenu, fn_8004CC18, set803c5f77, fn_8004CC4C | matched | 100 |
| challengeTransitionRelated, storeCursorLocOrCharIDs, add_or_RemoveCharToATeam, relatedToTransitions | matched | 100 |
| fn_8004FD64, fn_8004FDA0, addOrRemoveCharacterToTeam, fn_80050F78 | matched | 100 |
| cssLoadingRelated_1, css_initValues, fn_8004D990, fn_8004EEF4, fn_8004FDE8, fn_8004D0F0 | matched | 100 |
| fn_8004F10C, fn_8005138C, fn_8004D4F0, fn_8004CCC0, challengeCaptainSelect_returnsCharID | matched | 100 (O4) |
| fn_8004D460 | exhausted | 99.94 (O4) |
| fn_8004DB90 | pending | 99.57 (O4) |
| fn_8004E2EC | pending | 97.72 (O4) |
| fn_8004F964 | pending | 97.59 (O4) |
| fn_80051D00 | pending | 95.75 (O4) |
| charGrid_moveCursor | pending | 91.16 (O4) |
| captainSelect_processCursorMovement_getCharID | pending | 88.61 (O4) |

## Findings
- Scene tasks (fn_8004CCC0 text popup; fn_8004DB90/E2EC challenge-captain 6 slots; fn_8004F10C/F964 captain 12 slots;
  fn_8005138C/51D00 character-select 36 slots) all use item+0x14 firstHandle -> graphicsRelatedArray records (UIRecord
  frame>>16, playMode, flags bit 2 visible, anchorSub) and item+0x1C u16 phase. CSS_CAPTAIN_RECORD(n) macro.
- Target accesses ALL of lbl_800FCA60's sub-objects (icons table +0x1424, captain map +0x1B74, nav +0x1B80, variants +0x1EDC,
  descriptor lists +0x14E8/+0x1BA4/+0x1F0C/+0x0, layout tables +0x204C/+0x2090) off ONE base register, so the original
  source had them in one object. charGrid_moveCursor and captainSelect_* now use lbl_800FCA60+off macros; other fns in the
  unit (cssLoadingRelated_1, css_initValues, storeCursor..) use separate symbols in the target (characterIconsOnCSS etc).
- `i + const` record indices computed once per iteration (locals r23/r3/r35...) matched better than inline (83 -> 87.5).
- setInsertedValues is called without clrlwi on s16 args in fn_8004CCC0 (cast to s16-proto function pointer; target calls
  an unprototyped/s16 callee). text.c's definition takes u16.
- fn_80051D00 reads g_d_GameSettings.exhibitionMatchInd (byte 8): 0 -> g_Challenge.charIsSuperstar[], else superstarUnlocked[].
- Loops over the 4 ports with an unrolled chain and a `cs[0x78+cs[0x8d]]` fixed index appear in fn_8004DB90 (target re-reads
  0x8D every unrolled step; likely an original-game quirk: wrong index variable). Kept as in target.

## Hypothesis log
[S1] fn_8004D460: target keeps a 0x20 frame with `stw r4,8(r1)`; values[4] array + 1-iteration loop did not reproduce the frame.
  next: probably an inlined 4-port helper called with 3 constant args; arg array address must escape or stay live.
[S1] fn_8004D4F0: 99.43%, only `addi` order (pointer vs index increment) in the search loop.
  next: try a pointer-walk loop (row[i]) or reorder increments.
[S1] fn_8004CCC0 97.11%: state machine ok. next: flags var init placement (r5 vs r9) and lis/addi order after text_initializeNewChannel.
[S1] fn_8004D0F0 97.47%: next: r5/r6 swap (elements/anchors locals), tail `unk01 in [0..6]` test compiled as subi/clrlwi/cmplwi 4 (try (u8)(x-1) <= 4 forms).
[S1] fn_8004DB90 / fn_8005138C / fn_8004F10C: logic identical (sizes equal); remaining diffs are register allocation / hoisting of i+const.
  next: try making per-iteration locals for the 4-port unrolled checks; check -inline deferred effect not needed.
[S1] captainSelect_...: logic verified against asm. Target has the 6-check slot search fully unrolled (while-style n<5) and
  the 12-iteration nav search unrolled x6 x2; ours is a loop in the left/right case. next: find the loop form MWCC unrolls.
[S1] fn_8004D990: target hoists li -1/-2 consts before the arg1 branch; ours loads them per branch. Tried s8 store macro (78.5, reverted).
[S1] charGrid_moveCursor: conditions split per target (cs[0x4C]!=0 && timer>=0 / slotTeam>=0 && timer>=0). next: logic after the
  state loop, register allocation (cs base in r28 vs r31).
[S1] cssLoadingRelated_1, css_initValues, fn_8004EEF4, challengeCaptainSelect_returnsCharID: pre-existing drafts, not re-touched.

## Open questions
- Names: unk01 of Unk803C5F74 is a text-popup type 0-10 (7/8/10 hide parts, 9 loads icon 0xCD); unk1D = shows sound 0x1C2.
- charSelectStruct raw offsets (0x74 team cpu flag, 0x78 per-port cursor state, 0x7C-0x7E scene state bytes, 0x7F port timers,
  0x8C/0x8D mode/port, 0x8E-0x92 scene flags) are CHAR_SELECT_BYTE() views; promote to CharSelectState fields when the menus REL
  side is reconciled (shared header include/Unknown/File_0x8004e5b4.h not touched).
- .data of this unit is not compiled from C (externs only).

## [O2] session (2026-12-03): unit 86.16 -> 96.24 (report)

| function | before | after | size ours/target |
|---|---|---|---|
| cssLoadingRelated_1 | 78.60 | 100 | 1456/1456 |
| css_initValues | 90.40 | 100 | 932/932 |
| fn_8004D990 | 79.30 | 100 | 512/512 |
| fn_8004EEF4 | 86.65 | 100 | 536/536 |
| fn_8004FDE8 | 92.80 | 100 | 848/848 |
| fn_8005138C | 88.43 | 99.98 | 2420/2420 |
| fn_8004F10C | 87.51 | 99.98 | 2136/2136 |
| fn_8004DB90 | 87.63 | 99.55 | 1876/1884 |
| fn_8004D460 | 84.44 | 99.39 | 144/144 |
| challengeCaptainSelect_returnsCharID | 87.93 | 96.96 | 956/960 |
| fn_8004F964 | 93.98 | 94.58 | 1020/1024 |
| fn_8004E2EC | 90.67 | 91.16 | 540/536 |
| charGrid_moveCursor | 69.88 | 87.56 | 2096/2072 |
| captainSelect_processCursorMovement_getCharID | 68.02 | 85.21 | 2108/2136 |
| fn_8004CCC0 / fn_8004D0F0 / fn_8004D4F0 / fn_80051D00 | 97.11 / 97.47 / 99.43 / 93.75 | unchanged | |

What worked (patterns that recur in this TU):
- Per-port claim checks are loops over the 4 ports, not hand-unrolled chains: `for (p = 0; p < 4; p++) if
  (cursorPos[p] == j && unk4C[0x2C + p] != 0) { claim = p + 1; ...; break; }` (MWCC unrolls them with the pointer
  walk the target shows). Use the struct member `charSelectStruct.unk4C[0x2C + p]` (byte 0x78 + p), not
  CHAR_SELECT_BYTE, where it sits next to cursorPos: the same base register is then shared.
- Port-reset loops (fn_8004EEF4, fn_8004D990, css_initValues): one loop with `if (flag) b[0x7F+i] = -1; else = -2;`
  inside (the target's three constants hoisted above one branch), through an `s8 *state` pointer; final loops use
  `*(s16 *)(state + 0x18 + i * 2)`. In css_initValues `state` is assigned just before the port loop (after the
  isCharacterUnlocked call).
- `(table + B(0x8C) * 6)[cursor]` for the captain tables (row base first).
- Scene tasks: `item = currentDrawingItem;` before `CHAR_SELECT_BYTE(0x92) = 0;`; in-loop frame compares written on
  `(rec->frame >> 16)` directly (unsigned compare) while the function-level `frame` stays s32; record `k + 23` style
  indices through CSS_SCENE_RECORD_AT(k, 23) (index added after k, so the constant folds into the displacement), but
  `i + 47` style through CSS_CAPTAIN_RECORD(i + 47) where the target adds the constant before the shift; the
  fn_80036214 colour into a temp before the record write; `frame > 15` / `> 5` branch order as in the target.
- trackerIdx searches: `int trackerIdx` declared before the slot index, compared `trackerIdx == table[j]`
  (cssLoadingRelated_1); `for (j = 0, count = 36; ...)`.
- fn_8004FDE8: first candidate written as `candidates[0] = cur - 13; count = 1;`, result through a local.
- challengeCaptainSelect_returnsCharID: cursor wrap loops on CHAR_SELECT_HALF(0x18) (with cursorPos[0] MWCC turns
  the wrap into a branchless select); timer byte read directly with (s8) casts.
- captainSelect_*: slot search `for (n = 0; n < 5; n++) { if (slot[base+idx] < 0) break; idx++; wrap }` (unrolled
  by MWCC); nav row pointer `row = NAV + (cur % 6) * 6` hoisted; (sweep) `u32 other`.
- charGrid_moveCursor: nav cases as search-then-store (`for (k..) if (free) break; if (k < 12) { store; sfx }`),
  `u8 *data = lbl_800FCA60` local with explicit table offsets, `int base` (sweep), `CSS_S8(0x4C + cur)`.
- fn_8004D460: `values = &value` (the target keeps the parameter in its frame: stw r4, 8(r1)).

Remaining:
- fn_8004D460: frame 0x20 vs ours 0x10 and the i/pointer increment order (same as fn_8004D4F0). An int[4] array is
  dropped by MWCC; no form tried reproduces both.
- fn_8004DB90: the hoisted `&cs[0x78 + p]` / `&cursorPos[p]` pointers in the 0x8D-indexed loop (ours folds the
  displacement); tried casts, pointer expressions (worse).
- fn_8004F10C / fn_8005138C: one register swap (slotTeam byte in r5 vs r7 before extsb).
- fn_8004F964: target strength-reduces icons[i], anchors[i] and slotTeam[i] to walking pointers; ours indexes.
  Tried int i, decl perms, `i + N` record indices.
- fn_8004E2EC: target keeps lbl_800FCA60 in r26 across addGraphicsElementToScene; ours rematerialises.
- captainSelect_* / charGrid_moveCursor: register allocation (target keeps charSelectStruct and lbl_800FCA60 in
  r30/r31 across the function), the sixth slot check of the unrolled search.
- readability: char-ID tables compare with 0xFF (u8 table; CHAR_ID_NONE is -1 and does not apply to the u8 view);
  timer values -1/-2 and the 0x1B7 cursor sound have no enum.

## [O3] session (2026-12-04): .data/.sdata defined in C; unit 96.24 -> 97.02 (report)

- .data 0x800FCA60..0x800FEB08 is now C (no relocations in the target .data). dtk's merged labels were split at the
  offsets the code reaches from the section base (addi rX, base, off in the target): UIRecordDescriptor lists
  lbl_800FCA60[160] (+0x0), lbl_800FDF48[52] (+0x14E8), lbl_800FE604[25] (+0x1BA4), lbl_800FE96C[10] (+0x1F0C), each
  ending in one UI_DESC_END record; lbl_800FDE60[36] (grid anchors), characterIconsOnCSS[36], lbl_800FDEA8 s16[8]
  {0..7} (not referenced by any code; kept as its own object because its shape differs from the icon bytes),
  lbl_800FDEB8[12*12] (grid nav), lbl_800FE5C8[12], mapCaptainCursorPositionToCharID[12], lbl_800FE5E0[6*6] (captain
  nav), lbl_800FE924[12], challengeCaptainCharIDArray[12], variantCharIDs[9*5] (+3 bytes alignment), lbl_800FEAAC
  u16[11][3] (+2 alignment), lbl_800FEAF0[11*2] (+2 alignment before the next TU). .sdata: lbl_803CB870 {0xB, 0xA},
  lbl_803CB874 = -1, lbl_803CB878 = -1 (+4 alignment). Both sections 100%.
- symbols.txt: characterIconsOnCSS 0x744 -> 0x24 (+ lbl_800FDEA8 0x10, lbl_800FDEB8 0x90, lbl_800FDF48 0x680);
  mapCaptainCursorPositionToCharID 0x350 -> 0xC (+ lbl_800FE5E0 0x24, lbl_800FE604 0x320); variantCharIDs
  0x170 -> 0x2D (+ lbl_800FE96C 0x140); lbl_800FEAAC 0x5C -> 0x42 (+ lbl_800FEAF0 0x16); lbl_803CB878 0x8 -> 0x4.
  The extern sizes in include/Unknown/File_0x800506e8.h, include/static/UnknownHomes_Static.h, captain_select.c and
  text_71EC4.c follow (codegen-neutral; no other unit's score moved).
- The `u8 *data = lbl_800FCA60` + offset form is replaced by the real objects where it helped:

| function | before | after |
|---|---|---|
| fn_8004D0F0 | 97.47 | 100 (matched) |
| fn_8004E2EC | 91.16 | 97.43 |
| charGrid_moveCursor | 87.56 | 90.20 |
| captainSelect_processCursorMovement_getCharID | 85.21 | 88.26 |
| fn_8004F964 | 94.58 | 94.58 (objects, neutral) |
| fn_80051D00 | 93.75 | 93.75 (keeps the `data` form; objects 92.39 objdiff) |

- fn_8004D0F0: objects used directly (no elements/anchors locals) -> 98.01; the 1..5 range as
  `(u8)(lbl_803C5F74.unk01 - 1) <= 4` -> 100 (`(u32)` cast 99.55). readability pass: done (sound ids 0x1BF/0x1C2 and
  the popup type unk01 have no enum).
- fn_8004E2EC: `(challengeCaptainCharIDArray + mode * 6)[i]` / `(lbl_800FE924 + mode * 6)[i]` inline instead of
  icons/anchors pointer locals (96.42; pointer locals 93.32, `ptr++` walk 95.78), then the sweep's decl order
  item, mode, i (97.43). Not better: CSS_SCENE_RECORD_AT(i, n) (87.64), item initialised at declaration, u8 mode,
  descriptor local. Remaining: the target loads currentDrawingItem straight into its saved register and adds
  firstHandle + i (ours i + firstHandle).
- captainSelect_*: macros on the real objects (87.05 objdiff), then sweep `u32 other` -> `s32 other`.
- charGrid_moveCursor: objects (89.70 objdiff); sweep found nothing further.
- fn_80051D00: target keeps ten saved registers (graphicsRelatedArray hoisted, charSelectStruct twice); ours eight.
  Structural, not data.

## [O4] session (2026-12-09)

Table synced to the report (rep_dol7v): the [O2]/[O3] results were only in the session tables.

| function | before | after | size ours/target |
|---|---|---|---|
| fn_8004F10C | 99.98 | 100 | 2136/2136 |
| fn_8005138C | 99.98 | 100 | 2420/2420 |
| fn_8004D4F0 | 99.43 | 100 | 140/140 |
| fn_8004D460 | 99.39 | 99.94 | 144/144 |

fn_8004F10C / fn_8005138C (shared cause: slotTeam byte loaded into r7 instead of r5 before extsb)
  [1] CHAR_SELECT_BYTE(0x74 + ...) for the condition, `s32 team` / `s8 team` local, `4 + slotTeam[i]`,
      `(&slotTeam[0])[i]`: no change. Ternary into one load_Icon call: 98.93. Byte view `(s8)CHAR_SELECT_BYTE(0x28 + i)`: 99.60.
  [2] `(s8)charSelectStruct.slotTeam[i] + 4` in the "+ 4" load_Icon argument -> 100 (kept for matching; passed to
      the user as a possible revert). It is a no-op cast on
      the s8 field (same value, same behaviour); it suggests the original field or view was not s8 at that point.
      `u8 team` local with (s8) casts also gives 100 but is clumsier. Applied at all four `slotTeam[i] + 4` sites
      for consistency; the other two sites lift fn_8004F964 94.58 -> 94.62 and fn_80051D00 93.75 -> 93.79.
  readability pass: done. `playMode = 0` -> UI_PLAY_STOP; register-style locals r23 / r3 / r35 / r47 / r119
  renamed rec23 / rec3 / rec35 / rec47 / rec119 (the scene record index they hold). Left as literals: load_Icon
  type args 0x19 / 0x1A, CHAR_SELECT_BYTE offsets (no enum / field names yet).
fn_8004D4F0
  [1] row-base `(table + B(0x8C) * 6)[i]`, `&table[..][i]`, `i + base` order, compare operands swapped, break
      instead of return: no change.
  [2] pointer walk `ids = challengeCaptainCharIDArray + B(0x8C) * 6; for (...; ids++, i++) if (id == *ids)` -> 100
      (kept). `i++, ids++` order: 99.43 (the increment order in the for-step decides the addi order).
  readability pass: done. The -1 "free slot" sentinel has no named constant (header comment only); left as -1.
fn_8004D460
  [1] the same pointer walk in the slot search -> 99.94 (kept). Left: frame 0x20 vs ours 0x10 (target keeps the
      `value` parameter in a larger frame).

### [O4] check-in 2 (fn_8004D460, fn_8004DB90, fn_8004E2EC)

Finding (applies across the unit): where the target computes a record index as `firstHandle + i` and then adds the
constant (add rX,fh,i; addi rX,rX,N; slwi; lwzx), the source spelling is `firstHandle + N + i`, i.e.
CSS_SCENE_RECORD_AT(N, i). `CSS_CAPTAIN_RECORD(N + i)` (= fh + (N + i)) commutes the add (i + fh), and
`fh + i + N` folds N into the load displacement. Lead for fn_8004F964 / fn_80051D00 / fn_8004CCC0 and the
captain / grid functions: check their `i + N` record sites for the same pattern.

fn_8004D460
  [2] (O4) the per-port body as a `static inline setPortCursor(isCharID, port, value)` called once (83.33) or from
      the 1-iteration loop (99.11); pointer parameter (83.33); `int values[1]` array (99.94, same). Frame stays
      0x10 vs 0x20 -> exhausted.
fn_8004DB90
  [1] (O4) rgba write: CSS_SCENE_RECORD_AT(i, 3) on both sides 99.02 (the 3 folds into the displacement), on one side
      98.45-98.83; `3 + i` no change; the r3 local on one side 98.45-98.81; CSS_SCENE_RECORD_AT(3, i) -> 99.57
      (kept). Left: the 0x8D-indexed claim loop, where the target hoists `&cs[0x78 + p]` / `&cursorPos[p]` into
      registers and ours folds the displacement (unchanged from [O2]).
fn_8004E2EC
  [1] (O4) explicit index spellings for one site: `(11 + i) + fh` same, `(i + fh) + 11` / `(fh + i) + 11` /
      `i + fh + 11` 93.4-93.5, `11 + fh + i` / `fh + 11 + i` 97.50. All four loop sites as CSS_SCENE_RECORD_AT(N, i)
      -> 97.72 (kept); the loop body now matches.
  [2] (O4) prologue: element write before the item load, addGraphicsElementToScene(currentDrawingItem, ...), mode
      assigned after the declarations, item initialised at its declaration: no change; item loaded after the call:
      96.98. Left: the target loads currentDrawingItem straight into its saved register (and charSelectStruct's
      address first); ours loads into r3 and copies.

### [O4] check-in 3 (fn_8004CCC0, challengeCaptainSelect_returnsCharID, fn_8004F964)

| function | before | after | size ours/target |
|---|---|---|---|
| fn_8004CCC0 | 97.11 | 100 | 1072/1072 |
| challengeCaptainSelect_returnsCharID | 96.96 | 100 | 960/960 |
| fn_8004F964 | 94.62 | 97.59 | 1024/1024 |

fn_8004CCC0 (no `i + N` record sites; the CSS_SCENE_RECORD_AT pattern does not apply)
  [1] `flags = 0;` inside each branch of the state-3 test instead of before it -> 98.28 (kept); before or after
      the frame read inside the branch: same.
  [2] `lbl_803C5F74.unk16 = channel;` before the justify / verticalAlign stores -> 99.91; last: 98.28; `unk16 = block`:
      no change; `u16 block` declared first: no change.
  [3] the channel goes straight into unk16 and block is read back from it (`unk16 = text_initializeNewChannel(...);
      block = unk16;`) -> 100 (kept). unk16 is u16, so block holds the same value as before.
  readability pass: done. playMode 0 / 1 / 4 -> UI_PLAY_STOP / FORWARD / BACKWARD. Left: justify / verticalAlign = 1
  (centre; no enum), the popup type unk01 values 7-10 (no enum), flags (a local done-flag, 0/1).
challengeCaptainSelect_returnsCharID (no `i + N` record sites)
  [1] `(challengeCaptainCharIDArray + B(0x8C) * 6)[cursorPos[0]]` (row base first) -> 99.54 (kept).
  [2] the port timer (byte 0x7F) read through the s8 view CSS_S8(0x7F) at both tests -> 100 (kept; the target
      sign-extends it again for the == -1 test instead of reusing the first extsb). Only the second test: also 100.
      `== 0xFF` on the u8 view 96.75; `(s8)x == (s8)-1`, `!(x < 0)`, an s8 decrement: no change.
      CSS_S8 was defined near the end of the file; it now sits with CHAR_SELECT_BYTE at the top (no codegen change).
  readability pass: done. newInput 0x20 / 0x40 -> INPUT_TRIGGER_R / INPUT_TRIGGER_L, processedInput 2 / 1 ->
  INPUT_BUTTON_RIGHT / INPUT_BUTTON_LEFT. Left: timer value 0x1E, sound 0x1B7, the u8 0xFF "no variant" entry.
fn_8004F964
  [1] CSS_SCENE_RECORD_AT(N, i) at each of the 14 `i + N` record sites separately: +0.02 each, no function lower;
      all 14 -> 94.86 (kept).
  [2] icons / anchors walked as pointers (`for (...; icons++, anchors++, i++)`, `*icons`, `*anchors`) -> 97.59 (kept);
      `anchors++, icons++` 97.51, `i++` first 97.53. Adding a walked `s8 *team` for slotTeam: 96.29-96.33.
  [3] sweep: nothing (item first 96.89, while/do-while same).
  Left: the target walks a pointer over charSelectStruct for slotTeam[i] (lbz 40(rX), rX += 1) and keeps eight
      saved registers; it also loads currentDrawingItem straight into its saved register (as in fn_8004E2EC).

### [O4] check-in 4 (fn_80051D00, charGrid_moveCursor, captainSelect_processCursorMovement_getCharID)

Scores in brackets are match_variants.py's, which reads a little differently from the report for these functions;
the report numbers are in the table.

| function | before | after | size ours/target |
|---|---|---|---|
| fn_80051D00 | 93.79 | 95.75 | 1160/1160 |
| charGrid_moveCursor | 90.20 | 91.16 | 2064/2072 (was 2096/2072) |
| captainSelect_processCursorMovement_getCharID | 88.26 | 88.61 | 2104/2136 |

fn_80051D00
  [1] CSS_SCENE_RECORD_AT(N, i) per record group (47 / 3 / 83 / 119 / 43): each +0.02-0.09 alone, no drop; all
      [93.63]. icons / anchors walked as pointers [93.80-93.82]; both together (`anchors++, icons++, i++`) [94.08] (kept).
  [2] the second loop's `CHAR_SELECT_BYTE(0x74 + i)` as `charSelectStruct.unk4C[0x28 + i]` [95.68] (kept): the target
      then keeps the second charSelectStruct base the old notes mention. Also member forms for 0x8F / 0x8E /
      0x74 + slotTeam / 0x7C / 0x92: no change; `CSS_S8(0x4C + i)` for the unk4C test [94.39 alone, lower combined].
  [3] the 119 / 83 sites back to CSS_CAPTAIN_RECORD [95.61-95.64]; AT(i, 119) [93.46].
  Left: the target hoists graphicsRelatedArray into r30 for the two record-119 writes before the slotTeam test
      (ten saved registers against our nine).
charGrid_moveCursor
  [1] nav searches walk the row pointer (`for (k...; navRow++, k++)`, `*navRow`) in both nav cases [90.29] (kept;
      only the second case [90.91] and only the first [90.12] would be inconsistent, not kept).
  [2] the first loop walks characterIconsOnCSS (`icons`, `i++, icons++`) [90.88] (kept; `icons++, i++` [90.51]). The
      function is now 8 bytes short instead of 24 bytes long.
  [3] unk4C test as `(s8)charSelectStruct.unk4C[i]` [90.08]; slotTeam test through CSS_S8 / (s8)CSS_U8: same.
  Left: ours keeps two copies of the charSelectStruct walk in the first loop (one for unk4C[i], one for
      slotTeam[i]); the target keeps one.
captainSelect_processCursorMovement_getCharID
  [1] nav searches walk the row pointer as in charGrid_moveCursor [88.06]; the port timer through CSS_S8 at both
      tests [88.06]; together [88.32] (kept). Only the == -1 test: no change.
  Left: 32 bytes short; the slot search's sixth unrolled check (see [O2]).

### Shared lead for the remaining six (left pending, [O4] 2026-12-09)

fn_8004DB90, fn_8004E2EC, fn_8004F964, fn_80051D00, charGrid_moveCursor and
captainSelect_processCursorMovement_getCharID are left pending. They share one register-allocation pattern:
- the target keeps an extra base register that ours folds or rematerialises: a second charSelectStruct base next to a
  walking pointer (fn_80051D00, charGrid_moveCursor, fn_8004F964's slotTeam walk), graphicsRelatedArray hoisted for
  some record writes (fn_80051D00), `&cs[0x78 + p]` / `&cursorPos[p]` hoisted in fn_8004DB90's 0x8D loop;
- the target loads currentDrawingItem straight into its saved register and copies it to r3 for the first call,
  where ours loads into r3 and copies to the saved register (fn_8004E2EC, fn_8004F964).
Fixes that moved these so far came from how the same object is spelled (struct member vs CHAR_SELECT_BYTE /
CSS_S8 views, pointer walks): MWCC does not share a base between differently spelled accesses. Next lead: give
each access in a function the same spelling as the target's register split implies (one spelling per base
register), and look for the statement that makes item live across the first call.
