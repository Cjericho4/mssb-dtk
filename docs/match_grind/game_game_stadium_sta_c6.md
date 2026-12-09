# game/game/stadium/sta_c6  (.text 97.72%, 25/32 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| fn_3_E7B20 | exhausted | 93.25 | Register and scheduling across the large body |
| fn_3_E763C | exhausted | 97.85 | Register numbering only |
| processToyFieldObjectCollisions | exhausted | 83.97 | Loop 2 copies the counter (mr r8, r3) and computes back before obj |
| fn_3_E6D90 | exhausted | 99.93 | Prologue: data base and PSMTXIdentity argument are swapped |
| fn_3_E6A48 | exhausted | 99.88 | Prologue: data base and PSMTXIdentity argument are swapped; scheduling |
| fn_3_E68A8 | exhausted | 95.70 | obj and extraRoot registers swapped (r31/r30) |
| fn_3_E5A84 | exhausted | 99.79 | Epilogue order: target restores r28-r31 before lwz r0 |

## fn_3_E7B20
worked:
- Switch on participant count (2 -> layouts[0], 3 -> layouts[1], else layouts[2]), with _19A6 > 1 -> layouts[3] and hitAll; u8 result and last[] singles (91.20 -> 91.55).
- lbl_3_data_19024 typed as ToyFieldData {colors[9][3][4], layouts[4][16], homeTypes[4][8]}; colors[9][3] and the o/last copies (-> 92.63).
next: Register and scheduling across the large body.

## fn_3_E763C
worked:
- Two passes: 10 groups x 15 placed props (debug skip when pad Y is held and group != 0, or pad X is held and the previous group's inner counter != 0), then 10 groups x 7 home objects with boundingBoxCount stored inside the loop.
next: Register numbering only.

## processToyFieldObjectCollisions
dead ends:
- Separate obj index expression; back-first order; obj via index (worse); six declaration orders: no change.
worked:
- Hidden objects drawn front with their index, visible ones from the back with depth 1.0; do/while (i-- != 0) loops.
next: Reproduce the counter copy (mr r8, r3) and the back-before-obj order in loop 2.

## fn_3_E6D90
worked:
- Inline toyPlaySound(sfx, slot) helper (99.82 -> 99.93).
next: The two-instruction prologue swap seen in fn_3_E6A48.

## fn_3_E6A48
worked:
- Body built from inlined fn_3_E5A84 and fn_3_E6578, fn_3_E5FEC + sknRelated when the extra model exists, then the prop-hit check.
next: Prologue swap (data base vs PSMTXIdentity argument); scheduling.

## fn_3_E68A8
dead ends:
- Frame declaration first, void* root, split assignments, ToyModel* extra local, declaration order: all 95.70.
next: obj and extraRoot register swap (r31/r30). No logged variant changed it.

## fn_3_E5A84
dead ends:
- Explicit return, mode local, declaration order: no change.
- `u8 drawFlags` temp for each fn_800B3C04 result, with or without a `camera_803c639c_s* cam` local for the view: no change.
- fn_800B3C04 declared as returning u8 (header, act.c definition and the rep_08E8 extern): fn_3_E5A84 reaches 100, but fn_800B3C04 drops 98.69 -> 98.39, fn_3_E6D90 99.93 -> 64.51 and fn_3_E6A48 99.88 -> 38.08, and fn_1_12F8C loses its match once the rep_0610 extern follows. Reverted.
next: None logged. The epilogue restore order is the open point.

## Open questions
- report.json gives .bss 3.47%. The 2026-09-23 notes say the .bss layout matched the .o symbol table; the 2026-12-05 note says the static layout was not checked after the .text/.data move. Recheck.
- Unnamed .bss placeholders remain at AE50..AE7C and AEAD..AEB3 (declared byte by byte).
- Placeholder names remain, such as _19A6 and _34.
