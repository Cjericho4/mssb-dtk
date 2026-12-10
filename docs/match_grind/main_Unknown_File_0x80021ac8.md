# main/Unknown/File_0x80021ac8  (.text 100.00%, 20/20 functions matched)
Status: complete

## Open questions
- Not flipped to Matching: extab scores 97.73% and extabindex does not match, and a trial `Object(Matching, ...)` flip fails the sha1 check on main.dol.
- Readability pass pending: fn_80021AC8, fn_80021ADC, fn_80021BBC, fn_8002244C, fn_8002254C, fn_80022620, maybe_somethingAnimRelated, fn_800229CC, fn_80022A24, fn_80022B14, fn_80022B68, fn_80022CB4, fn_80022D58.
- Placement: fn_80021AA0 (calls mcardInit, called once from File_0x80008e00's boot sequence), fn_80021AC0 (empty, (port, state), called from the team-select menus) and fn_80021AC4 (empty) share nothing with the file loader; no data or field evidence either way. The mcardInit call hints at the memory-card code, not this unit (weak).
- teamselect.c and text_0323C.c declare fn_80021AC0 with different parameter names; both are (s32, s32).