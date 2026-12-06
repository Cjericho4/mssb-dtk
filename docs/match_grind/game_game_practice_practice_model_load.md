# game/game/practice/practice_model_load  (.text 96.03%, 1/2 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| practiceModel_setup | exhausted | 94.07 | target reloads hugeAnimStruct.files[0..2] after the unrolled store loop. Ours forwards the stored values (mr r31, r29, r28), one instruction short |

## practiceModel_setup
dead ends:
- `int i`, or `int i` with s32 j: same.
- Reads moved before setEffectAnim: same.
- `*(files + n)` reads, `*(packed + i)`: same.
- Store through a (u32*) cast, load through a (u32*) cast: same.
- Loop in a static helper: 87.70, still forwarded.
next: find what stops MWCC from reloading after the stores (no volatile). Try another loop shape, or a pointer walk over the files.

## Open questions
- None recorded.
