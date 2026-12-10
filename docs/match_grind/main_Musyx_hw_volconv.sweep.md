# Sweep log: main/Musyx/hw_volconv

Written by tools/match_sweep.py. One line per variant it built; the id in
brackets is what stops a later run repeating it. Hand-made attempts belong in
the unit's checkpoint, not here.

## salCalcVolume (2026-12-10): no improvement
baseline: 97.79% [SIZE_DIFF]
  [sweep e39f84a5] decl: swap declarations `float *vol_tab;` / `// r30 float p;` -> 97.79% (same)
  [sweep 9710cd90] decl: swap declarations `// r30 float p;` / `// r63 float sp;` -> 97.79% (same)
  [sweep e0f6cc23] decl: swap declarations `// r63 float sp;` / `// r62 SAL_PANINFO pi;` -> 97.79% (same)
  [sweep ec257c4a] decl: reverse all declarations -> 97.79% (same)
  [sweep 27653dfb] decl: move `float *vol_tab;` last -> 97.79% (same)
  [sweep 562d56ff] decl: move `// r30 float p;` last -> 97.79% (same)
  [sweep 6d9dd95c] decl: move `// r63 float sp;` first -> 97.79% (same)
  [sweep 17ed111b] decl: move `// r62 SAL_PANINFO pi;` first -> 97.79% (same)
  [sweep e0f6cc23] perm: order vol_tab,p,pi,sp -> 97.79% (same)
  [sweep 9710cd90] perm: order vol_tab,sp,p,pi -> 97.79% (same)
  [sweep 562d56ff] perm: order vol_tab,sp,pi,p -> 97.79% (same)
  [sweep aa080dff] perm: order vol_tab,pi,p,sp -> 97.79% (same)
  [sweep b83a8294] perm: order vol_tab,pi,sp,p -> 97.79% (same)
  [sweep e39f84a5] perm: order p,vol_tab,sp,pi -> 97.79% (same)
  [sweep 59e58473] perm: order p,vol_tab,pi,sp -> 97.79% (same)
  [sweep 8cab8278] perm: order p,sp,vol_tab,pi -> 97.79% (same)
  [sweep 27653dfb] perm: order p,sp,pi,vol_tab -> 97.79% (same)
  [sweep 81e83820] perm: order p,pi,vol_tab,sp -> 97.79% (same)
  [sweep 4d2e96d9] perm: order p,pi,sp,vol_tab -> 97.79% (same)
  [sweep 6d9dd95c] perm: order sp,vol_tab,p,pi -> 97.79% (same)
  [sweep 6e64b4da] perm: order sp,vol_tab,pi,p -> 97.79% (same)
  [sweep b1fff6b6] perm: order sp,p,vol_tab,pi -> 97.79% (same)
  [sweep b969e82c] perm: order sp,p,pi,vol_tab -> 97.79% (same)
  [sweep 8c834b99] perm: order sp,pi,vol_tab,p -> 97.79% (same)
  [sweep 5b100a4a] perm: order sp,pi,p,vol_tab -> 97.79% (same)
  [sweep 17ed111b] perm: order pi,vol_tab,p,sp -> 97.79% (same)
  [sweep 5d109a29] perm: order pi,vol_tab,sp,p -> 97.79% (same)
  [sweep b6cbde26] perm: order pi,p,vol_tab,sp -> 97.79% (same)
  [sweep 38aaf838] perm: order pi,p,sp,vol_tab -> 97.79% (same)
  [sweep 82dc92d1] perm: order pi,sp,vol_tab,p -> 97.79% (same)
  [sweep ec257c4a] perm: order pi,sp,p,vol_tab -> 97.79% (same)
  [sweep 90a7eda1] invert: L7: invert if (voltab_index == 0) / else -> 97.79% (same)
  [sweep ed6abc63] invert: L52: invert if (!dpl2) / else -> 69.28% (worse)
