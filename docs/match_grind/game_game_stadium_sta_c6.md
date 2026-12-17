# game/game/stadium/sta_c6  (.text 99.99%, 31/32 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| fn_3_E5A84 | exhausted | 99.79 | The target restores r31 through r28 before r0. Needs the game-side `u8` prototype of fn_800B3C04 (header decision). |

## fn_3_E5A84
dead ends:
- Changing the order of local declarations, adding a return or using a mode local has no effect.
- Signed and unsigned draw flag temporaries, explicit casts, separate camera or view locals, and inline visibility helpers leave the same five loads or affect the callers.
- Returning visibility changes the two inlined copies or adds a byte conversion.
- The u8 return declaration for fn_800B3C04 in nlopez99/mssb-decomp matches this function. The same change here regressed the definition and callers in other units. Keep the shared int declaration.
- Re-measured: with `u8` in stadium_framework.h, fn_3_E5A84 is 100% and no other compiled function moves: stadium_framework.c, File_0x800bd8c4.c and this file's callers fn_3_E6A48/fn_3_E6D90 are unchanged. The only break is src/C3/actor/act.c, which sees the header through Unknown/File_0x800bde8c.h and fails to compile (redeclared). act.c is built with GC/1.3.2 and is Matching; defining it as `u8` drops fn_800B3C04 to 99.70, so the definition really returns int.
- A `static inline u8` wrapper around the call (last call or both) and a `u8` block local for the result: worse here and in the inlined callers (93.6 to 99.79; the local drops fn_3_E6A48 to 38.0). `(u8)` cast and an explicit `return;`: no change.
next: a header decision, not a code change. The game code was compiled against a `u8` prototype, but the C3 definition returns int. A match needs the `u8` declaration where sta_c6.c sees it and act.c does not (act.c reaches stadium_framework.h through File_0x800bde8c.h).

## Open questions
- The field layout at .bss 0xAE50..0xAEDF matches all 0x90 bytes. The uses of the reserved bytes remain unknown.
- The first group can test the previous inner index before the first iteration when X is held.
- The type and purpose of g_Minigame._19A6 are unknown. Values above one select the all-hit layout.
