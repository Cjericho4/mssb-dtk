# game/game/batting/batter_ai  (.text 99.86%, 17/18 functions matched)
| function | status | pct | what is left (one line) |
|---|---|---|---|
| resetBatterAIBoxPosition | exhausted | 82.00 | Target loads 0.0 directly and uses addi only for initialBoxPosition; ours uses addi for the first float constant |

## resetBatterAIBoxPosition
dead ends:
- Inline helper for the X/Z pair: no change
- f32 local for 0.0 and for initialBoxPosition.x, both pairs or one: 78.5 / 61.9 / 73.9 (diff CLI)
- 0.0f / 0.0 / 0 literal sweep on the two X stores: no change
- Second X store as a self-assign or from another field: no change / 62.5
next: none; the log marks it exhausted.

## Open questions
- Five functions with no callers in the binary are fully understood. Proposed names, not applied: fn_3_1E4B8 (steal decision), batterAIBuntDecision (bunt decision), fn_3_1F1CC (pre-pitch box positioning), batterAIGuessPitchLocation (pitch-location guess), batterAIGuessPitchType (pitch-type guess).
- Star-pitch ids 3|4, 7|8, 1|2, 9|0xA and 0xB|0xC are raw numbers. No enum exists.
- batterAISwingEarly1OrLate2 is used as raw 0/1 (Ghidra calls them Curve/Charge). No enum exists.
- g_Scores has no named field at 0xA6 (s16 run differential) or 0xAC. Code reaches them as `*(s16*)&g_Scores._pad_50[0x56]` and `g_Scores._pad_AC`.
- About 35 lbl_3_data_* / lbl_3_rodata_* tables in include/game/batting/batter_ai.h have placeholder names. Shapes come from symbols.txt and the .s indexing. Several could be named from that evidence.
- lbl_3_data_1B4C[2]: symbol size says 1 byte, but offsets +0 and +1 are both read.
