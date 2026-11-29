# game/game/rep_AC8 (src/game/rep_AC8.c): fielder AI

Notes for the next owner (fable-1, 2026-11-29). 113 -> 62 unmatched functions in that session; what is
left under 1 KB are register-only near-misses and functions blocked on undeclared tables.

## How the remaining functions tend to match

* **Look for an already matched body inside the target first.** With `-inline noauto` a repeated
  body is a `static inline`. Found this session: `updateFielders` (= fn_3_55370's body) inside
  fn_3_583B8 and fn_3_2CBE0; `updateBallTaker` (= fn_3_3B764) inside fn_3_57144;
  `reassignFielders` (= fn_3_39DC4) inside fn_3_39EB0; `startFielderCatch` (= fn_3_2C238) inside
  fn_3_27D68; `stopFielder`, `readyFielderIfValid`, `updateFielderHeading`, `fielderFramesToReach`
  almost everywhere; later also `tryStandingCatch` (= fn_3_2A164) inside fn_3_2C698,
  `beginWallContact` (= fn_3_27FF4) inside fn_3_2A288, `tryBeginFielderCatch` (= fn_3_258D8)
  inside fn_3_576B4, `coverBase` in fn_3_31678 / fn_3_31C50, `angleFromFielder` in fn_3_37114.
  A static inline must be defined above its first user: move it up.
* **Twin problem (unsolved, marked FAKEMATCH):** fn_3_55370, fn_3_39DC4 and fn_3_27FF4 do not match as
  wrappers of the inline that their callers need (inlined, the locals allocate in reverse; the
  zeros become `li; mr; mr`), so each keeps its own body next to the inline copy. fn_3_3B764 does
  match as a wrapper of `updateBallTaker`. If someone finds a form that serves both, delete the
  duplicate bodies.
* **fn_3_59338 embeds fn_3_596F8's body** (strip the +10 / +20 marks, then the reload, then a clear
  loop that shares the `g_Fielders` base with the reaction-delay loop: `mr r6, r7`). fn_3_596F8 is
  itself a 15-line near-miss; fix that one first. 59338 was tried for 4 builds and reverted.
* Loops over the nine fielders: `for (i = 0; i < 9; i++) { f = &g_Fielders[i]; ... }` gives the
  target's counter / pointer registers; `for (i = 0, f = g_Fielders; ...; f++)` adds an `mr`.
* A value the target keeps in a volatile register across the function with `extsh.` / `cmplwi`
  compares is a typed local (`s16 contact`, `u8 state`), not a repeated global access (fn_3_39EB0).
  Declaration order of those locals sets r0 / r3 / r4.
* Ray set-up for `checkCollision`: separate statements in the target's store order
  (`src.x; dst.y; src.y; src.z; dst.x; dst.z`), not `src.y = dst.y = h` (fn_3_27FF4).

## Shared-header gaps (issues filed)

`include/game/rep_AC8.h` has local views `FielderPadView` / `FIELDER_PAD(f)`,
`FieldingLogicPadView` and `MinigamePadView` for fields the shared structs in
`UnknownHomes_Game.h` still pad (Fielder 0xFC, 0x12C, 0x17A, 0x1A6, 0x1B4, 0x1EA, 0x217;
FieldingLogic 0xDA, 0x124; MiniGameStruct 0x19D0 as a byte). The cast is not always codegen
neutral: fn_3_2F924 only matches with `FielderPadView* w = FIELDER_PAD(f);` as a local.
`lbl_3_data_450C` (VecXZ[9]) is declared in rep_AC8.c, because rep_540.c declares it as one VecXZ.
`lbl_3_data_4900` uses a local `FielderThrowFrames` (the owning typedef is in rep_18E8.c).

## Stub signatures inferred from callers (bodies still empty)

`s32 fn_3_361D8(f32 x, f32 z)`, `s32 fn_3_37114(s32 fielderA, s32 fielderB, s32 arg2, f32 x, f32 z)`,
`void fn_3_33DD0(s32* chaser, s32* backup)`, `void fn_3_4197C(s32 arg0)`,
`void fn_3_54B58(s32 idx)`, `void fn_3_55CC4(s32 idx)`.
`FielderActionEntry.update` (offset 4) is the per-action handler called from fn_3_57144.

## More idioms found later in the session

* Angles from `fn_3_9FB8C` that the target sign-extends once (`extsh rN, r3` right after the
  call) are `s32` locals; passing the call result straight on, or an `s16` local, moves or drops
  the `extsh` (fn_3_50898, fn_3_2B694, fn_3_4E638, fn_3_33088, fn_3_341E8).
* A `Fielder* fielders = g_Fielders;` local declared first gives the saved base register the
  outfield choosers use for `fielders[7].x` (fn_3_33088, fn_3_33DD0).
* `angleGap(a, b) < __abs(a - c) + K`: the first gap through the `angleGap` inline, the second
  written out, gives the target's temporaries (fn_3_33088, fn_3_33DD0).
* Blocks the target places after an `else` chain: write the `if` with the conditions negated so
  that block is the `else` (fn_3_2C2F0), or `if (x != y) return;` plus code after the chain
  (fn_3_393B0). A shared tail reached from two places needed `goto` (fn_3_27D68, fn_3_2EA88,
  fn_3_50898) or `do { ... break; ... } while (0)` (fn_3_323A4).
* Statement order decides whether a value is reloaded: compute the steps before the store that
  the target schedules between them (fn_3_50DD8); `x = a; x -= b; x /= n;` as three statements
  gives `load a, load b` where one expression loads `b` first (fn_3_261E8).
* A conversion constant loaded as `addi; lfd 0(rN)` next to a direct `lfs` means the expression
  sits in a small `static inline` (chargeSpeed in fn_3_51220).
* `bge next; b end` after a compare is the last term of ONE `if (a || (b && c)) return;`; nested
  ifs or two separate returns give a plain `blt end` (fn_3_2C698). A dead `b end` right after a
  `b somewhere` is an `else { return; }` whose test was retargeted: write
  `if (ok) { ... } else { return; }` (fn_3_2C698).
* Loops over six infielders that the target unrolls 3x2 with `mtctr` come out fully unrolled
  here whatever the loop form (fn_3_35E1C, not matched and reverted): unsolved.

## Open near-misses (all registers only, in tree with `Non-matching` notes)

fn_3_499C4 (r8 / r9), fn_3_2D080 (r4 / r5), fn_3_30214 (f3 / f4; twin of the matched fn_3_27FF4,
differs by a literal ray height), fn_3_37114 (r27 / r28 / r29), fn_3_4197C (never-initialised
`bestIdx` takes r0, target r7), fn_3_393B0 (loop limit register and reload in the two cut-off
blocks), older: fn_3_596F8, fn_3_4CFB0, fn_3_58F58, fn_3_55CC4.

## Not started but analysed

* fn_3_253A4: needs `fn_3_A9354(idx, 1)` but rep_18E8.h declares it `(void)`, and its own
  prototype says `s8 arg0` while the target uses a full register (caller in sta_c2.c).
* **Next best targets.** fn_3_53130 (1532) is the per-fielder state dispatcher over
  fn_3_25648 / 251E4 / A96FC / 2F574 / 2F924 / 2FF2C (all matched) and fn_3_2FB9C; it repeats
  fn_3_25A68's body (make that an inline) and reads `AnimationStruct` 0x62, which needs a field.
  fn_3_2E41C repeats `steerFielderWithStick` inside a four-player loop. fn_3_38304 / fn_3_361D8
  share a two-call `fn_3_36678` tail (an inline). fn_3_3EB6C / fn_3_3E690 are twins around
  fn_3_4EFC8.
* fn_3_3B370 and fn_3_3AE34 share `steerFielderWithStick`, `dropChaseAfterThrow` and
  `releaseBaseIfFar` (both match as written; no duplicate bodies needed there).
* fn_3_3C594 (1528, leaf) is the base-steal check: a four-base loop over `unk101` / `unkD0`
  followed by `releaseFielderBase(holder)` + `readyFielderIfValid(holder, 0xC)`; not attempted
  (three saved and eight volatile registers).
* fn_3_329A4 has an original bug kept as is (a missing `else` on the right-field side).
* Looked at and skipped (shape noted to save the next reader time): fn_3_38FF8 and fn_3_38304
  (long goto-style chains; 38304 and fn_3_361D8 end with the same two-call `fn_3_36678` tail, so
  that tail is an inline), fn_3_361D8 (four-way insertion sort over f24..f31 / r22..r31),
  fn_3_4EBC4 (leaf with eight volatile locals), fn_3_2E41C, fn_3_4DC14 and fn_3_3A234 (need
  tables and struct fields that are not declared anywhere yet: lbl_3_data_46F0 / 46F4 / 21A14 /
  4618 / 4638 / 48C4 / 48C8 / 5CDC, AnimationStruct 0x27A, g_Minigame 0x1D4C as a pointer),
  fn_3_26664 (needs g_d_GameSettings 0x8 / 0x34 / 0x3F / 0x4F and Struct_5FC4 0x18, owned by
  gap_6D4A0.h), fn_3_2FB9C (two wall rays, same float-register sensitivity as fn_3_30214).
