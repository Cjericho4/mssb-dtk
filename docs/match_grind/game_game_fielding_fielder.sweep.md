# Sweep log: game/game/fielding/fielder

Written by tools/match_sweep.py. One line per variant it built; the id in
brackets is what stops a later run repeating it. Hand-made attempts belong in
the unit's checkpoint, not here.

## initFielders (2026-12-14): no improvement
baseline: 94.21% [REORDER/OPCODE]
  [sweep 4a7c0812] decl: swap declarations `s32 i;` / `int team;` -> 94.21% (same)
  [sweep fb97ff4c] decl: swap declarations `int team;` / `int position;` -> 94.21% (same)
  [sweep 00b0eca2] decl: swap declarations `int position;` / `u8 aiIndex;` -> 94.21% (same)
  [sweep abc0995d] decl: swap declarations `u8 aiIndex;` / `s32 diff;` -> 94.21% (same)
  [sweep 69bcae2a] decl: swap declarations `s32 diff;` / `s32 value;` -> 94.21% (same)
  [sweep a4634652] decl: swap declarations `s32 value;` / `InMemFielder* fielder;` -> 94.21% (same)
  [sweep 50ac21e4] decl: reverse all declarations -> 94.21% (same)
  [sweep 7179fdb5] decl: move `s32 i;` last -> 94.21% (same)
  [sweep e6d2ab80] decl: move `int team;` last -> 94.21% (same)
  [sweep 769d456e] decl: move `int position;` first -> 94.21% (same)
  [sweep 2bbc8fe6] decl: move `int position;` last -> 94.21% (same)
  [sweep 8f70273a] decl: move `u8 aiIndex;` first -> 94.21% (same)
  [sweep 2884f7f4] decl: move `u8 aiIndex;` last -> 94.21% (same)
  [sweep 08405af4] decl: move `s32 diff;` first -> 94.21% (same)
  [sweep 7042a176] decl: move `s32 diff;` last -> 94.21% (same)
  [sweep abdfd344] decl: move `s32 value;` first -> 94.21% (same)
  [sweep b3e0bfc4] decl: move `InMemFielder* fielder;` first -> 94.21% (same)
  [sweep c2eaa544] type: L1: `s32 i;` s32 -> int -> 94.21% (regresses resetInMemFielders)
  [sweep 8c27b272] type: L1: `s32 i;` s32 -> u32 -> 92.19% (regresses resetInMemFielders)
  [sweep a7b103df] type: L2: `int team;` int -> s32 -> 94.21% (same)
  [sweep 8715f814] type: L2: `int team;` int -> u32 -> 94.21% (same)
  [sweep 7d41fd7c] type: L3: `int position;` int -> s32 -> 94.21% (same)
  [sweep bd6c9506] type: L3: `int position;` int -> u32 -> 92.87% (regresses resetInMemFielders)
  [sweep b27ff417] type: L4: `u8 aiIndex;` u8 -> int -> 93.54% (regresses resetInMemFielders)
  [sweep ac768ec1] type: L5: `s32 diff;` s32 -> int -> 94.21% (same)
  [sweep c8ccf917] type: L5: `s32 diff;` s32 -> u32 -> 84.16% (regresses resetInMemFielders)
  [sweep 735a48ef] type: L6: `s32 value;` s32 -> int -> 94.21% (same)
  [sweep 1e5c2d92] type: L6: `s32 value;` s32 -> u32 -> 85.51% (regresses resetInMemFielders)
  [sweep 495b82bb] loop: L13: for (i = 0; i < 10; ...) -> while -> 94.21% (same)
  [sweep ed8afc19] loop: L13: for (i = 0; i < 10; ...) -> do/while -> 94.21% (same)
  [sweep 33bbc8e8] loop: L20: for (i = 0; i < PLAYERS_PER...; ...) -> while -> 94.21% (same)
  [sweep 1bcbd828] loop: L20: for (i = 0; i < PLAYERS_PER...; ...) -> do/while -> 88.43% (regresses resetInMemFielders)
  [sweep f956fbf9] invert: L28: invert if (i <= 1) / else -> 85.11% (regresses resetInMemFielders)
  [sweep 60a1f89a] compound: L29: fielder->lockoutD... += ... -> = fielder->... + ... -> 94.21% (same)
  [sweep 8026b566] compound: L31: fielder->lockoutD... += ... -> = fielder->... + ... -> 94.21% (same)
