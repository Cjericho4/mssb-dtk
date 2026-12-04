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
| fn_8003F2B8 | pending | 86.56 -> 88.38 |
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
- fn_8003F2B8 (+76 bytes) and sceneDrawingLogic (-400 bytes, earlier draft) are the big ones; sceneDrawingLogic needs a full redraft.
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
