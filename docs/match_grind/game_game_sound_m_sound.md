# game/game/sound/m_sound  (.text 100.00%, 38/39 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| processSoundReplayQueue | pending | 99.82 | no entry in the log |

## Open questions
- The log stops at session 2 (.text 11%). Its status table and per-function notes predate the current 100% state, so they are not repeated here.
- include/game/UnknownHomes_Game.h, struct SoundCrowdEffects: `_0C` is commented `/* 0x08 */`. It should read `/* 0x0C */`. Still present.
- src/game/sound/m_sound.c wraps handleGameSound in `#pragma dont_inline on` / `reset` (lines 1490 and 1664). The log added it when handleGameSound was an empty stub. The function now has a body. Whether the pragma is still needed is not checked.
- sndEmitter (.bss 0x2138, owned by another TU, declared extern here): the 0x64 gap at 0x1FD0 and the 0xA0 tail at 0x2098 are sized, but their contents are unknown.
- Magic values with no named constant: 0x3f and 0x7f as sound-control arguments, the 0xa0 time argument in fn_3_903B8, the 3000 default in playOverSounds, and 0xff as a volume in fn_3_902FC.
- someCountDown (0x33, u8) is named from store order, not confirmed.
- musyx.h has no prototypes for sndRemoveListener, sndUpdateListener, sndAddListener, sndCheckEmitter or sndRemoveEmitter. m_sound.c declares them locally. Not checked whether this still holds.
- fn_3_90150 and initializeCamera appear in the log table but not in report.json for this unit. Not checked against the source.
