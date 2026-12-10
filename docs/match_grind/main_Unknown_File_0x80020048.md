# main/Unknown/File_0x80020048  (.text 72.58%, 0/1 functions matched)
| function | status | pct | what is left (one line) |
|---|---|---|---|
| calledWhenStartingMatch | pending | 72.58 | init loop shape: target hoists li r0,-1 and li r3,0 and writes the ten init pairs as straight-line sth after a dead cmpwi 0,10 guard; ours is a counted loop; a pointer r8 walks the candidates in the target |

## calledWhenStartingMatch
worked:
- init of candidates as a `for (i < 10)` loop (kept)
- candidate value stored first, total accumulated from the stored halfword, then count++ and the index stored into candidates[count-1][1]: 72.58 (kept)
dead ends:
- aggregate initialiser `{{0,-1},...}`: MWCC copies it from .rodata with lwz/stw, which is worse
- `!g_d_GameSettings._00` in place of `== 0`: no change
next: a pointer-walking candidate loop (`s16 *out`), and the init written as a pointer loop. Load g_d_GameSettings.StadiumID before the table loop.

## Open questions
- The table lbl_800E86BC (0x34 bytes, stride 3) and lbl_8037169C[0x1B] are typed as raw u8[]. lbl_8037169C is SceneChangeState, and offset 0x1B sits in its _15 padding. No field name yet.
- candidates is s16[10][2]. The loop bound of 17 entries is more than the 10 slots, so count can overflow in principle. This mirrors the target, so it is not changed.
- extab and extabindex are 0%. Not investigated.
- The bits of g_d_GameSettings._00 may be an enum-shaped bitmask. Not checked.
