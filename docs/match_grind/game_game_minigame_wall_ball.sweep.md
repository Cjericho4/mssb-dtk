# Sweep log: game/game/minigame/wall_ball

Written by tools/match_sweep.py. One line per variant it built; the id in
brackets is what stops a later run repeating it. Hand-made attempts belong in
the unit's checkpoint, not here.

## wallBallInitializeValues (2026-12-10): no improvement
baseline: 98.02% [REG:gv]
  [sweep 6b6fa491] decl: swap declarations `int j;` / `s32 i;` -> 97.87% (worse)
  [sweep 6b6fa491] perm: order i,j -> 97.87% (worse)
  [sweep 79709612] type: L1: `int j;` int -> s32 -> 98.02% (same)
  [sweep d1d0762c] type: L1: `int j;` int -> u32 -> 98.02% (same)
  [sweep ddebf94f] type: L2: `s32 i;` s32 -> int -> 94.74% (worse)
  [sweep db90d126] type: L2: `s32 i;` s32 -> u32 -> 94.55% (worse)
  [sweep d73e6306] loop: L76: for (i = 0; i < 4; ...) -> while -> 98.02% (same)
  [sweep bc57e687] loop: L76: for (i = 0; i < 4; ...) -> do/while -> 89.64% (worse)
  [sweep b470d985] loop: L91: for (i = 0; i < WALL_BALL_W...; ...) -> while -> 98.02% (same)
  [sweep be228e6c] loop: L91: for (i = 0; i < WALL_BALL_W...; ...) -> do/while -> 81.56% (worse)
  [sweep 7dd08c2a] loop: L100: for (i = 0; i < 2; ...) -> while -> 98.02% (same)
  [sweep ed8cafa9] loop: L100: for (i = 0; i < 2; ...) -> do/while -> 87.54% (worse)
  [sweep e28fb544] loop: L111: for (i = 0; i < WALL_BALL_M...; ...) -> while -> 98.02% (same)
  [sweep 9057e772] loop: L111: for (i = 0; i < WALL_BALL_M...; ...) -> do/while -> 77.26% (worse)
  [sweep 234934d5] invert: L5: invert if (g_GameLogic._125 == TRANSIT...) / else -> 93.21% (worse)
  [sweep 9ff2df91] invert: L57: invert if (g_Minigame.multiPlayerInd == 0) / else -> 88.30% (worse)

## wallBallInitializeValues (2026-12-10): no improvement
baseline: 99.78% [REG:gv]
  [sweep 9ec4e7a8] decl: swap declarations `int j;` / `s32 i;` -> 99.59% (worse)
  [sweep 9ec4e7a8] perm: order i,j -> 99.59% (worse)
  [sweep e341c50e] type: L1: `int j;` int -> s32 -> 99.78% (same)
  [sweep 57526187] type: L1: `int j;` int -> u32 -> 99.78% (same)
  [sweep b3a5f4a8] type: L2: `s32 i;` s32 -> int -> 93.58% (worse)
  [sweep e1632ac3] type: L2: `s32 i;` s32 -> u32 -> 93.39% (worse)
  [sweep 9d9bd0f9] loop: L75: for (i = 0, j = 0; i < 4; ...) -> while -> 99.78% (same)
  [sweep b310b2a4] loop: L75: for (i = 0, j = 0; i < 4; ...) -> do/while -> 91.36% (worse)
  [sweep b78229be] loop: L90: for (i = 0; i < WALL_BALL_W...; ...) -> while -> 99.78% (same)
  [sweep 93fbc0d8] loop: L90: for (i = 0; i < WALL_BALL_W...; ...) -> do/while -> 81.58% (worse)
  [sweep 538b18ef] loop: L98: for (i = 0; i < 2; ...) -> while -> 99.78% (same)
  [sweep 11a18a2d] loop: L98: for (i = 0; i < 2; ...) -> do/while -> 87.56% (worse)
  [sweep 8e1fa6ca] loop: L109: for (i = 0; i < WALL_BALL_M...; ...) -> while -> 99.78% (same)
  [sweep f1c315a7] loop: L109: for (i = 0; i < WALL_BALL_M...; ...) -> do/while -> 78.18% (worse)
  [sweep 45865b87] invert: L5: invert if (g_GameLogic._125 == TRANSIT...) / else -> 94.97% (worse)
  [sweep 4a91e498] invert: L57: invert if (g_Minigame.multiPlayerInd == 0) / else -> 90.06% (worse)
