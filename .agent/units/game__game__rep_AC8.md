# game/game/rep_AC8 (src/game/rep_AC8.c): fielder AI

Notes for the next owner (fable-1, 2026-11-29). Smallest unmatched function is now about 600 bytes.

## How the remaining functions tend to match

* **Look for an already matched body inside the target first.** With `-inline noauto` a repeated
  body is a `static inline`. Found this session: `updateFielders` (= fn_3_55370's body) inside
  fn_3_583B8 and fn_3_2CBE0; `updateBallTaker` (= fn_3_3B764) inside fn_3_57144;
  `reassignFielders` (= fn_3_39DC4) inside fn_3_39EB0; `startFielderCatch` (= fn_3_2C238) inside
  fn_3_27D68; `stopFielder`, `readyFielderIfValid`, `updateFielderHeading`, `fielderFramesToReach`
  almost everywhere. A static inline must be defined above its first user: move it up.
* **Twin problem (unsolved, marked FAKEMATCH):** fn_3_55370 and fn_3_39DC4 do not match as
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

## Open near-misses (all registers only, in tree with `Non-matching` notes)

fn_3_499C4 (r8 / r9), fn_3_2D080 (r4 / r5), fn_3_30214 (f3 / f4; twin of the matched fn_3_27FF4,
differs by a literal ray height), older: fn_3_596F8, fn_3_4CFB0, fn_3_58F58, fn_3_55CC4.

## Not started but analysed

* fn_3_37114: angle-window chooser between two fielders. Calls `fn_3_9FB8C(dx, dz)` for both after
  a dead `fcmpo` (an unused inlined `dolsqrtf2`), then compares the stick angle `lbl_3_bss_16C`
  against windows 0x580..0xA80 / 0x280..0xD80 (arg2 != 0) or 0x400..0xC00, falls back to
  `fn_3_9FCF8` differences (> 0x100, > 0x400) and finally `angleA < angleB ? a : b`.
* fn_3_253A4: needs `fn_3_A9354(idx, 1)` but rep_18E8.h declares it `(void)`, and its own
  prototype says `s8 arg0` while the target uses a full register (caller in sta_c2.c).
