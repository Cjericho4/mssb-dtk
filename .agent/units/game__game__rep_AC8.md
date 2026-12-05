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

## Shared-header gaps (resolved)

The local pad views (`FielderPadView`, `FieldingLogicPadView`, `FieldingLogicEntryView`,
`FieldingTargetPadView`, `RunningLogicPadView`, `MinigamePadView`) are gone: the fields are
`unk_0xNN` members of the real structs in `UnknownHomes_Game.h` / `gap_9CD90.h`, and plain
`f->unk_0xNN` access matches everywhere (no view-pointer local was needed once the types were
real). `lbl_3_data_450C` (VecXZ[9]) and `FielderThrowEntry lbl_3_data_4900[2]` are declared in
`include/game/rep_AC8.h`.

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

## fable-2 session (2026-11-29, second hour): 62 -> 53 unmatched

Matched: fn_3_3FCF0, 411AC, 402A8, 3E690, 3EB6C, 4EFC8, 4F504, 34450, 334EC (+ kept 3F124, 3E468,
51DF0 matched after turning their bodies into inlines). Prototypes fixed from callers:
`fn_3_3FCF0(s32 useLandingSpot)`, `fn_3_4EFC8(s32 idx, s32 arg1)`, `fn_3_4F504(s32 idx)`,
`fn_3_334EC(s32 skipBackup)`.

* **The "ball in play" family is now mostly done.** fn_3_411AC / fn_3_34450 are the same loop
  (angle, distances, fn_3_4F504 for the catcher / fn_3_4FB34 for the rest, a `u64` mask with
  three bits per fielder from unk1DD) followed by a dispatch on `mask & 0x3FFFF / 0x2DB6D /
  0x12480 / 2`. Both matched on the first build.
* **Inlines found:** `readyForLineDriveAtPitcher` (= fn_3_3F124, wrapper matches),
  `assignBaseCovers` (= fn_3_3E468, twin problem: own body kept), `fieldDepthZone`
  (= fn_3_51DF0, twin problem: own body kept; used by fn_3_4FB34), `fielderAngleGap`
  (a `Fielder* f = &g_Fielders[idx]` local keeps its g_Fielders base apart from the caller's).
* **Catch-frame trio** fn_3_4EFC8 (generic), fn_3_4F504 (catcher) and fn_3_4FB34 (per fielder,
  3428 bytes) share one skeleton. The first two match; in them the locals' declaration order is
  exactly the volatile register order (r5, r6, ...), all initialised by statements, not
  declarations.

### Near-misses left by this session

* **fn_3_4FB34** (registers only, 55 lines, body in tree; `advice=near-miss` reached). One swap
  is left: idx / f want r31 / r30. Everything else matches with the declaration order `y,
  lastArrive, start, arrive, bestFrame, frame, found, near, state, step, lead` (volatile r5..r12,
  then r27..r29), `sample, j, offset, gain, k` declared in the inner block (the second search
  loop needs its own `gain` / `k`, declared in that order, or its registers swap), and
  fieldDepthZone with `x * x` written twice. `f` declared before state / step / lead gives idx
  r31, lead r30, step r29, f r28; `f` declared after step or after lead gives f r31, idx r30,
  lead r29, step r28 (the current state). Not tried: a second `Fielder*` or index local, `f`
  initialised after the reaction-level block.
* **fn_3_3F760** (registers only, 63 lines, body in tree). The target keeps the g_Ball base in r7
  and puts `g_Ball + corner * 16` in a new register (r6 / r5); here they share one register, so
  middle / corner are r7 / r8 for r8 / r9 and the right side's g_Fielders base is r3 for r6.
  Tried: block-scoped locals, a `CoordAndDist*` local for the sample, one static inline per side
  (those were not inlined at all: `bl` to a local function, reason unknown).

* **fn_3_3C594** (attempt in `.agent/attempts/fn_3_3C594.c`, stub left in tree): logic complete
  (four-base loop with `goto takeBase`, then home through unkD0[4] / unkB8), but 303 lines differ
  because the target colours the loop's strength-reduced pointers r4..r7 below the locals.

### Not attempted, looked at

* fn_3_58870 (1504): resets all nine fielders and g_FieldingLogic, about 120 stores in a fixed
  order; needs many Fielder / FieldingLogic fields that are still padding, plus g_Minigame
  0x18D8 / 0x18F4.. / 0x1904. Straightforward but long.
* fn_3_4197C: `best = 999.9f` as a statement and `bestIdx` declared after `f` change nothing
  (still 90 lines, bestIdx in r0).
* fn_3_39858 (1388): two g_FieldingLogic bases (r30 and r31, so part of it is an inline), s16
  table entries of lbl_3_data_484C converted to float with a max, a loop over lbl_3_bss_170
  with fn_3_9FCF8, then two mirrored blocks of readyFielderIfValid(.., 0x18 / 0xC / 0x15).

## Fielding movement and catch offsets (2026-12-01)

- Ball Dash uses the active fielding team and the fielder's roster slot. Its
  multiplier is 1.5 (lbl_3_data_46F0). fn_3_3A234 applies it to acceleration's
  output; fn_3_3A584 also applies it to planar movement speed while carrying the
  ball. The movement path looks up the model slot separately for the visual effect.
- fn_3_25C40 handles the moving ball display anchor for Magical Catch. The two
  initial anchors use different pairs of shorts in the 16-byte per-character row at
  lbl_3_data_79B4. Follow-up frames resolve bones 0x4E/0x4F by handedness, or
  0x42 for the override. The tested candidate in .agent/attempts/fn_3_25C40.patch
  is 12 lines from retail, all in the final interpolation float-register/scheduling
  sequence. Its first two distance/table blocks match. Refinement limit reached.

- Super Catch (fn_3_26664) bypasses the bobble/drop roll entirely. End-of-catch
  fn_3_27860 uses that roll to choose a secured catch or a deflection.
- The complementary deflection routine fn_3_4DC14 uses a minimum chemistry
  score of 90 and a teammate distance under 15 or 20, depending on hit zone.
  .agent/attempts/fn_3_4DC14.patch has the tested candidate; only the destination
  register in the two-instruction randomized horizontal angle differs.
- The fielder-to-fielder collision resolver fn_3_53F48 reads the live character
  row's weight (roster +0x32, copied by setFielderValues to fielder +0x1C9).
  Values 0..4 index collision radii 0.6, 0.7, 0.8, 0.9, 1.0 field units.
  It uses their sum for contact and their relative radii to separate the players.

- fn_3_4A408 chooses the 30- or 60-frame ball position for pursuit by comparing
  the fielder's reaction delay and speed with time remaining. For an outfielder
  it can project the 60-frame point outward toward 60 field units.
- fn_3_38FF8 samples the ball path every third frame to choose whether to change
  the active fielder. A stick angle within 0x100 of the direction to the ball
  can keep the current close-range fielder. Split the late 90-frame comparison
  into separate branches to reproduce the original branch direction.

- `fn_3_5372C` tests the fielder’s distance to the base against `lbl_3_data_4780[weight]`. It grants a base touch and can transfer coverage to a ball carrier. It clears the touch beyond the row’s radius plus 0.4 units with possession or plus 0.8 units without it. Weight comes from the assigned roster player via `setFielderValues`.
- The two-argument `fn_3_A9354` now matches retail. `.agent/attempts/fn_3_253A4.patch` applies its caller and moves the existing catch cleanup inline. All instructions match except two independent instructions exchanged when setting the initial impact timer. Five source candidates tested.

- `fn_3_2BB04` predicts a normal catch from the fielder’s movement vector and upcoming ball positions. Its directional branch uses +0xE8 for reach and +0xF4 for maximum height. The alternate branch uses +0xEC for reach. Below +0xFC, between +0xFC and +0xF8, and above +0xF8 select three different catch heights. Model-derived reach therefore changes whether a player reaches the ball and which catch plays.

- `fn_3_2AD68` schedules a catch of a throw. Its forecast compares ball height with 1.2 times the receiver’s vertical reach and horizontal distance with `lbl_3_data_4794[weight]`. Its saved patch differs in eleven uses of two exchanged registers. Five candidates tested.
- `fn_3_2A69C` covers a receiver moving toward the base. It uses speed and the reach allowance `lbl_3_data_47D0[fielder->unk1CA].unkC`. The classes have reach allowances of 1.85, 1.95, 2.05, 2.15, 2.25, and 2.25. The last row applies to Magical Catch regardless of weight. The saved candidate still differs in register allocation and scheduling.

## 2026-12-05 (fable-2, 20 minutes at the end of a run: fn_3_30214, fn_3_4CFB0)

* Header carves made for the saved attempts: `Fielder.unk_0x1C6`, `FieldingLogic.unk_0xF4` (s16) and
  `FieldingLogic.unk_0x11E` (u8). `.agent/attempts/fn_3_55CC4.c` and `fn_3_58F58.c` compile again
  (58F58 also needs the three `VecXZ` table externs at its top).
* fn_3_58F58: still the one swapped pair (`mulli r6` / `slwi r7`), 8 lines with the current differ. More
  forms tried, none moved it: row local, row pointer, element pointer, `idx -= 2`, flat index in both
  orders, row struct view, `(tbl - 2)[idx][col]`, `col[tbl[idx - 2]]`, u32 / s16 / u8 col and alt, three
  declaration orders.
* fn_3_55CC4: 22 register lines, see the note at the top of its attempt.
* Batch candidates work here as in section 17: append `v0..vN` to a copy of rep_AC8.c, one compile is
  about 3 seconds.
* **fn_3_30214 matched by permuting the six ray statements in one batch compile** (720 orders x literal /
  height local, 6 seconds): `dst.y = -0.5f; src.x; src.y = -0.5f; src.z; dst.x; dst.z` with the literal
  written twice. The "twin" order from fn_3_27FF4 and the chained / copied forms all left f3 / f4 / f5
  rotated. Do this for the other float-register near-misses before anything cleverer.
* **fn_3_4CFB0 matched with its own body** (twin problem again): out of line the difference must be taken
  straight from the table before `x` is assigned (`d = tbl[1].x - f->pos[0]; x = tbl[1].x;`). The inline
  `aimPitcherAtBase` keeps the old form for fn_3_4D20C; it also matches there with the new form, but
  fn_3_4CFB0 as a wrapper of either form is 18 lines off.
* fn_3_499C4 (9 register lines, f r8 / frame r9): 30 statement x declaration orders and three late
  assignments of `f` in one batch, none better than the tree version.
