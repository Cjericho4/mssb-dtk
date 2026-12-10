# Rule-4 gap functions not yet placed

Drafted but not matching, so the split is unchanged and the function stays in its `auto_*` unit.
Best draft: `build/.match_grind/<function>.c` (the whole unit `.c` with the function appended).

| function | best % | what is left |
|---|---|---|
| fn_800C07BC (into `File_0x800c0770`) | 93.03 | Merge sort, self-inlined one level. In each inlined copy the target computes `base + halfBytes` before the first recursive call and keeps it in a saved register (`add r16, r23, r17` ... `mr r3, r16`); ours recomputes it after the call (-2 instructions per copy, size 712 vs 720), and params get r27-r31 instead of r23-r27. Placing it also needs `-cpp_exceptions on` on the unit (the target has an extab entry for it) and new extab `0x80006C40-0x80006C48` / extabindex `0x80008DC0-0x80008DCC` lines. Dead ends: halfBytes/upper/upperScratch locals vs. inline expressions (16 combinations, before/after the first call), local declaration order (left/right/out/src first gave +1%), `left = out = 0` (+3%), void*/char* types, early return, block-scoped locals, base reassigned in the tail copy, mw_version 1.3.2/2.7/3.0a5, `-inline deferred`, `-inline auto,level=1`. |
