# Sweep log: menus/menus/challenge/challenge_message

Written by tools/match_sweep.py. One line per variant it built; the id in
brackets is what stops a later run repeating it. Hand-made attempts belong in
the unit's checkpoint, not here.

## fn_2_4EB9C (2026-12-10): 92.57% -> 92.59% (not applied)
baseline: 92.57% [SIZE_DIFF]
  [sweep cdb3cf0e] decl: swap declarations `MenuScriptWork *work = ...` / `DrawingSceneStruct *own...` -> 92.45% (worse)
  [sweep f06eac1b] decl: swap declarations `DrawingSceneStruct *own...` / `s32 textHandles[2];` -> 92.57% (same)
  [sweep 65772854] decl: reverse all declarations -> 92.45% (worse)
  [sweep 4e625872] decl: move `MenuScriptWork *work = ...` last -> 92.45% (worse)
  [sweep 47b6f209] decl: move `s32 textHandles[2];` first -> 92.57% (same)
  [sweep 7fd3f9a4] type: L3: `s32 textHandles[2];` s32 -> int -> 92.57% (same)
  [sweep 1fe6fec2] type: L3: `s32 textHandles[2];` s32 -> u32 -> 92.57% (same)
  [sweep f999239d] loop: L163: for (i = 0; i < 0x100; ...) -> while -> 92.57% (same)
  [sweep 3a94fe6f] loop: L163: for (i = 0; i < 0x100; ...) -> do/while -> 90.49% (worse)
  [sweep f5660a7e] loop: L175: for (i = 0; i < 0x100; ...) -> while -> 92.57% (same)
  [sweep ae7a29a8] loop: L175: for (i = 0; i < 0x100; ...) -> do/while -> 90.70% (worse)
  [sweep f64367d5] invert: L96: invert if (SCRIPT_FIELD(s16, 0x72B0) == 0) / else -> 92.59% (better)
  [sweep 0a0294d4] invert: L128: invert if (SCRIPT_FIELD(s16, 0x72B0) =...) / else -> 92.59% (better)
  [sweep e11c682c] invert: L283: invert if (SCRIPT_FIELD(s16, 0x72B0) == 0) / else -> 92.23% (worse)
  [sweep 23c144bb] invert: L333: invert if (SCRIPT_FIELD(s16, 0x72B0) == 0) / else -> 92.57% (worse)
  [sweep 22d36346] deinit: L1: `work` initialiser -> assignment after the declarations -> 92.45% (worse)
  [sweep 18d9d8a7] deinit: L2: `owner` initialiser -> assignment after the declarations -> 92.57% (same)
  kept after round 1: invert: L96: invert if (SCRIPT_FIELD(s16, 0x72B0) == 0) / else -> 92.59%
  [sweep b3efc701] decl: swap declarations `MenuScriptWork *work = ...` / `DrawingSceneStruct *own...` -> 92.47% (worse)
  [sweep ef6fd4c6] decl: swap declarations `DrawingSceneStruct *own...` / `s32 textHandles[2];` -> 92.59% (same)
  [sweep 7b19883a] decl: reverse all declarations -> 92.47% (worse)
  [sweep aa8a95f4] decl: move `MenuScriptWork *work = ...` last -> 92.47% (worse)
  [sweep e7b604ab] decl: move `s32 textHandles[2];` first -> 92.59% (same)
  [sweep ef8820f9] type: L3: `s32 textHandles[2];` s32 -> int -> 92.59% (same)
  [sweep 9519cf62] type: L3: `s32 textHandles[2];` s32 -> u32 -> 92.59% (same)
  [sweep 1a9550c6] loop: L163: for (i = 0; i < 0x100; ...) -> while -> 92.59% (same)
  [sweep 070a8c85] loop: L163: for (i = 0; i < 0x100; ...) -> do/while -> 90.53% (worse)
  [sweep 8aa747b5] loop: L175: for (i = 0; i < 0x100; ...) -> while -> 92.59% (same)
  [sweep cc787762] loop: L175: for (i = 0; i < 0x100; ...) -> do/while -> 90.71% (worse)
  [sweep 95060db0] invert: L96: invert if (!(SCRIPT_FIELD(s16, 0x72B0)...) / else -> 92.57% (worse)
  [sweep ecd215ed] invert: L128: invert if (SCRIPT_FIELD(s16, 0x72B0) =...) / else -> 92.07% (worse)
  [sweep 522fa925] invert: L283: invert if (SCRIPT_FIELD(s16, 0x72B0) == 0) / else -> 91.88% (worse)
  [sweep 25a1d6c4] invert: L333: invert if (SCRIPT_FIELD(s16, 0x72B0) == 0) / else -> 92.59% (worse)
  [sweep 8f5558a1] deinit: L1: `work` initialiser -> assignment after the declarations -> 92.47% (worse)
  [sweep ad33f588] deinit: L2: `owner` initialiser -> assignment after the declarations -> 92.59% (same)
