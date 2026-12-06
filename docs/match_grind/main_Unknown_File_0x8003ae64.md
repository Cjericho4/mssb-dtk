# main/Unknown/File_0x8003ae64  [S1] (memory card / save scene)

Baseline (rep_c22 start of session 2): 29.67% .text. After [S1] session 2: 80.50%; every function drafted, all sizes equal to the target
(sceneDrawingLogic is the earlier draft). Switch statements compile their own jump tables; the unit's .data is linked from asm.

Opus pass (session 3): 80.50 -> 82.99%.

| function | status | pct (before -> after) |
|---|---|---|
| fn_8003AE64, fn_8003AE70, fn_8003BF54 | matched | 100 |
| startMemoryCardCheck | matched | 86.97 -> 100 |
| fn_8003BB90 | matched | 92.90 -> 100 |
| fn_8003E8D8 | pending | 96.89 -> 99.73 |
| fn_8004053C | pending | 92.65 -> 98.76 |
| fn_8003AECC | pending | 90.87 -> 94.43 |
| fn_8003B5B0 | pending | 87.02 -> 92.02 |
| fn_80040C14 | pending | 84.50 -> 91.64 |
| fn_8003F2B8 | pending | 86.56 -> 88.38 -> 99.07 (session 4) |
| sceneDrawingLogic | pending | 67.10 -> 67.77 |

Session 3 changes:
- Behaviour fix: startMemoryCardCheck only clears lbl_802D4AE0[1] and [0] (the draft also cleared [3]/[2]); store order [1] then [0].
- Every probe-to-status if-chain (and MCARD_STATUS_FROM_PROBE) is a `switch (probe)` with cases 0, -1, -3, -2, default -- the
  target's compare chain order. The status-to-flag test is `switch (status) { case 4: case 0x11: flag1E; case 0: flag1D; }`
  (fn_80040C14: `case 0: case 4: flag1D`).
- `(node->mode1B & 7u) == 7` in fn_8003B5B0 and fn_80040C14 (sceneDrawingLogic keeps `& 7`, which scores higher there).
- fn_8004053C: msg is `u8`, ternaries written `mode1A == 0 ? 6 : 0x15` (target loads 0x15 first); step 0xD's child-state switch has
  separate bodies for 1, 2, 8, 5, 9, 7 in that order (checked against the target jump table: 6 distinct targets).

next:
- fn_8004053C: step 5 (mcardCheckFile call) loads lbl_800E6910 before lbl_802D4AE0 in the target; casts / pointer-arith / `!mode1A`
  forms of the call did not move it. The u8 msg leaves one extra `clrlwi r5` before the fn_8004A34C call; declaring the msg
  parameter u8 removes it here but costs fn_8003BB90 and others (rejected).
- sceneDrawingLogic (-400 bytes, earlier draft) are the big ones; sceneDrawingLogic needs a full redraft.
- Others: register allocation / branch order.

readability pass: done for fn_8003AE64/AE70/BF54 (SceneNode fields for the spawner); fn_8003AE70 reads three status bytes of the
save image (lbl_802D4B00 +0x94/+0x95/+0x96) with no known names. Enum-shaped, left alone: SceneNode.step (per-task state machines),
result1C (the scene result code stored into the parent's state: 1 ok, 2 error, 5/7/8/9/0xA/0xB/0xC/0xD values), mcardState.status codes,
fn_8004A34C message ids.

## Findings
- Every memory-card task is the same shape: map mcardState.chan[chan].probeResult to a status (-1 -> 0xF, 0 -> 0x11, -3 -> 0,
  -2 -> 4, else -1; 4/0x11 set flag1E, 0 sets flag1D), then switch (node->step). Children are spawned with
  insertGraphicDrawingFunction(task, 0x8000) copying slot/arg16/chan/flag18/mode1A/mode1B(/idx20/_21); a child reports through
  currentDrawingItem->state and the final step writes result1C into parent->state, frees text blocks and removes itself.
- Task chain: fn_8003F2B8 (top: probe, load, save-check, banner, delete, copy flows) spawns fn_8004053C (file check) which spawns
  fn_8003BB90 (format); fn_8003AECC / fn_8003E8D8 are the load/save variants and spawn 8004053C and 80040C14 (load); 8003B5B0 saves
  (mcardCheckSpace + processBannerImage + memoryCardRelatedFunction); fn_8003F2B8 also builds the save image in lbl_802D4B00.
- EABI detail: mcardLoad / mcardCheckFile / mcardDelete are called with the u64 serial in r5:r6/r7:r8 (r4 or r6 skipped), so they
  are prototyped here without the extra int that memoryCardRelatedFunction has.

## Session 4 (Opus): fn_8003F2B8 port from the old one-function draft

Source: the older standalone draft of this function (branch local/dol-gap-drafts, src/Unknown/File_0x8003f2b8.c, 96.9% as its
own unit). Its body replaced the unit's version; the unit's prototypes and SceneNode are reused, and `isSaveImageValid`
(static inline, case 18) came with it since the unit had no copy. Unit .text 82.55 -> 84.64%; no other function moved
(measured baseline before the port was 88.07%, not 88.38%). Same size as the target now.
What the old draft fixed: case 18 written as an inline validity check with early returns plus a 9 -> 8 fallthrough, case 2
with separate `case 7:` / `case 8:` bodies, case 10 present as an empty case, case 20 falling through into 21, and the
spawn blocks in cases 1 and 13 copying node fields into locals before insertGraphicDrawingFunction.

fn_8003F2B8
  baseline: 88.07%
  [1] port the old draft body unchanged (plus `parent->state` for the final store)  -> 96.57% (kept)
  [2] case 13 tail from the previous unit version (0x5F4 store, then 0x46 via lbl_802D4B00, `for (i = 2; i >= 0; i--)`)  -> 96.37%
  [3] case 13 loop forms: for-up 96.57, for-down 96.37/96.63, pointer-decrement 96.63, `while (i-- != 0)` 96.88,
      `i = 2; do { ... } while (i-- != 0);` 96.94 (kept; the target loop is not unrolled and tests the old counter)
  [4] where `base = lbl_802D4B00` sits: inside the if (before/after the lbl_80366158 store) 96.94, early-break form 96.94,
      every save-image use through base 97.61, base on 0x46/loop too 98.26, before the fn_8004157C test 98.22 (kept;
      only form where base stays in r30), also assigning base in case 18 no change, `(u16)` cast no change
  [5] isSaveImageValid flag test: `u8 ok` 98.31, ternary 97.86, nested inline helper 98.31/98.40, `ok == FALSE` /
      `!(ok != 0)` 98.83 (later), `ok = ok != 0;` then `if (!ok)` 98.47 (kept; target normalises with neg/or/srwi.)
  [6] isSaveImageValid locals: decl order 98.48, index forms 98.25, flags-only pointer 98.57 (+0.01, not kept)
  [7] case 29 as `switch (state) { case 1: ... default: ... }` (target has beq/b)  -> 98.56 (kept)
  [8] case 13: 0x5F4 store before the 0x46 store  -> 99.07 (kept); memcpy(…, 4) 98.07/98.29, `&g[0]` / s32 no change
  [10] case 13 body as `static inline void buildSaveImage(u8* base)` called with lbl_802D4B00  -> 97.72 (reverted)
  [9] fn_8004157C result into a temp before `base = ...` (reusing `status`)  -> 99.15 (rejected: reuses an unrelated local)
next: remaining diffs are (a) `base = lbl_802D4B00` materialised before the fn_8004157C call (3 extra insns; the target
  computes r30 after the call, yet any in-block assignment gets copy-propagated away), and (b) register numbering inside the
  inlined isSaveImageValid loops (target gives the outer pointers r10/r11). Lead: GameInitVariables typing for g_d_GameSettings (the unit declares it as u8[0x58]).
readability pass: not done (function not matched). isSaveImageValid returns TRUE/FALSE.
