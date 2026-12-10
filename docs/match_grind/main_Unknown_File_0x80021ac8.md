# main/Unknown/File_0x80021ac8  (.text 99.98%, 19/20 functions matched)
readability pass pending: fn_80021AC8, fn_80021ADC, fn_80021BBC, fn_8002244C, fn_8002254C, fn_80022620, maybe_somethingAnimRelated, fn_800229CC, fn_80022A24, fn_80022B14, fn_80022B68, fn_80022CB4, fn_80022D58

| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_800227A0 | exhausted | 98.82 | only the zero constant and flags load register pair differ |

## fn_800227A0
dead ends:
- Global access, q-after-store, `x = x | n` and a `u8*` flags pointer: each 98.82.
- Local permutation sweep: nothing better.
next: none; the log marks it exhausted.

## Open questions
- Placement: fn_80021AA0 (calls mcardInit, called once from File_0x80008e00's boot sequence), fn_80021AC0 (empty, (port, state), called from the team-select menus) and fn_80021AC4 (empty) share nothing with the file loader; no data or field evidence either way. The mcardInit call hints at the memory-card code, not this unit (weak).
- teamselect.c and text_0323C.c declare fn_80021AC0 with different parameter names; both are (s32, s32).
- Names are placeholders. Evidence points to: fn_80021ADC = hand pose event sets (HandPoseEventSetFiles), fn_80021BBC = CharacterFiles, fn_8002204C = StadiumFiles ids (two ARAM files).
- No enum yet for the queue kinds 0/2/3 (disc / ARAM-staging / ARAM), the 0x36 and 0x1D slot counts, or the 0x13 / 6 / 7 per-character file counts. Left as literals.
