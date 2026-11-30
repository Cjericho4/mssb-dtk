# Sweep log: main/Unknown/File_0x80063028

Written by tools/match_sweep.py. One line per variant it built; the id in
brackets is what stops a later run repeating it. Hand-made attempts belong in
the unit's checkpoint, not here.

## fn_80063028 (2026-11-30): no improvement
baseline: 96.17% [REORDER/OPCODE]
  [sweep c5e1ca01] decl: swap declarations `Mtx transM;` / `Mtx rotM;` -> 96.09% (worse)
  [sweep 3ac84b50] decl: swap declarations `Mtx rotM;` / `Mtx scaleM;` -> 96.09% (worse)
  [sweep 4d0fc9d7] decl: swap declarations `Mtx scaleM;` / `Mtx scaleRotM;` -> 96.15% (worse)
  [sweep db243c55] decl: swap declarations `Mtx scaleRotM;` / `Mtx scaleRotInv;` -> 96.15% (worse)
  [sweep f248565a] decl: swap declarations `Mtx scaleRotInv;` / `Mtx acc;` -> 96.15% (worse)
  [sweep 49a0e8b7] decl: swap declarations `Mtx acc;` / `Mtx mirror;` -> 96.15% (worse)
  [sweep a6c0ccf6] decl: swap declarations `Mtx mirror;` / `Mtx flip;` -> 96.15% (worse)
  [sweep 8fa15880] decl: reverse all declarations -> 96.03% (worse)
  [sweep a908ce3b] decl: move `Mtx transM;` last -> 96.03% (worse)
  [sweep bdf521bf] decl: move `Mtx rotM;` last -> 96.04% (worse)
  [sweep efa729ab] decl: move `Mtx scaleM;` first -> 96.08% (worse)
  [sweep 195b65c9] decl: move `Mtx scaleM;` last -> 96.11% (worse)
  [sweep 2aa02323] decl: move `Mtx scaleRotM;` first -> 96.07% (worse)
  [sweep b28b730c] decl: move `Mtx scaleRotM;` last -> 96.12% (worse)
  [sweep a72916ea] decl: move `Mtx scaleRotInv;` first -> 96.07% (worse)
  [sweep d462813d] decl: move `Mtx scaleRotInv;` last -> 96.13% (worse)
  [sweep aafdb7cc] decl: move `Mtx acc;` first -> 96.05% (worse)
  [sweep 5d824573] decl: move `Mtx acc;` last -> 96.13% (worse)
  [sweep 497bccf2] decl: move `Mtx mirror;` first -> 96.04% (worse)
  [sweep 0b255adb] decl: move `Mtx flip;` first -> 96.03% (worse)
