# game/game/stadium/sta_c0  (.text 98.45%, 7/8 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| loadMarioStadium | exhausted | 97.74 | register numbering. The target computes slot*0x90 at runtime (mulli); we constant-fold the first tree slot |

## loadMarioStadium
dead ends:
- Eleven declaration orders of the locals: 94.7 to 96.8 across the tries.
- u16 slot local: 94.67, worse than the constant fold.
worked:
- MarioStadiumObj* `m` re-synced after every o++; fill loop `objectCount > count` with a separate counter: 94.7 -> 96.2.
- Chained _34 allocation: 96.81 -> 97.12 (cross-stadium pass).
next: keep slot*0x90 as a runtime multiply in the target form. Only the u16 slot form was tried, and it was worse.

## Open questions
- bss base lbl_3_bss_9F38. Statics are declared in reverse address order: 9F38 u32 (unused), 9F3C scrollDelay, 9F40 emitterID, 9F44 seagullEmitterID, 9F48 noiseTex, 9F4C noiseTexObj, 9F6C emitterPaused, 9F70 waterEffect (0x5C), 9FCC 0x10 (unreferenced).
