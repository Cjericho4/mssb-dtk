# menus/menus/stadium_select  (.text 98.66%, 5/6 functions matched)

| function | status | pct | what is left (one line) |
|---|---|---|---|
| stadiumSelectControls | pending | 93.90 | &lbl_803CBCD0[8] base folds differently; symbols.txt split is the lead |

## stadiumSelectControls
dead ends:
- Base-pointer cache for g_d_GameSettings, plus (gs + 1)[0x50] indexing, plus slot removal together: 88.34% (reverted).
- `(g_d_GameSettings + 1)[0x50]` for the second comparison: tie, byte-identical.
worked:
- Full body transcribed from the target asm: randomizer re-roll loop guarded by lbl_803CBCD0[8], Static_Stats_Tables byte writes split on g_d_GameSettings[7] == 5, input0/input1 D-pad and button dispatch.
- Branch layout of the g_d_GameSettings[7] test: `if (!= 5) { flag block } else if (idx != 0) return;`.
- `slot` local removed; Static_Stats_Tables[idx + 0x46F8] read and written directly.
next: the symbol map names lbl_803CBCD0 only at size 0x18. The target uses one &lbl_803CBCD0[8] base with byte offsets 0 and 1, and our +8 addend folds differently. Splitting that sub-object in symbols.txt is the only lever left (a config change, not a source change).
