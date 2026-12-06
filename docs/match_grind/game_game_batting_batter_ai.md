# game/game/batting/batter_ai  (.text 99.79%, 16/18 functions matched)
| function | status | pct | what is left (one line) |
|---|---|---|---|
| resetBatterAIBoxPosition | exhausted | 82.00 | Target loads 0.0 directly and uses addi only for initialBoxPosition; ours uses addi for the first float constant |
| batterAIFrameToSwingAndStickInput | exhausted | 99.49 | Early/late arm: g_AiLogic base and loaded value swapped (r4/r5); slwi/rlwinm order (about 9 instructions) |

## resetBatterAIBoxPosition
dead ends:
- Inline helper for the X/Z pair: no change
- f32 local for 0.0 and for initialBoxPosition.x, both pairs or one: 78.5 / 61.9 / 73.9 (diff CLI)
- 0.0f / 0.0 / 0 literal sweep on the two X stores: no change
- Second X store as a self-assign or from another field: no change / 62.5
next: none; the log marks it exhausted.

## batterAIFrameToSwingAndStickInput
worked:
- Straight port from the target asm (97.82)
- Frame arithmetic `idx - 4 + desired`, not `desired + idx - 4` (98.72)
- Toy-field block: 0.0f literal in place of extern lbl_3_rodata_930, since the target reloads the constant and MWCC CSEs an extern (99.31)
- Toy-field ia/ib loaded as `((s8*)g_Minigame.minigameFielderIndex)[...]` (99.43, report 99.49)
dead ends:
- Ternary `== 1 ? 0 : 1` (98.13-98.31); `!(x == 1)` and `[e != 1]` index forms tie or lose
- Flat index `((s8*)lbl_3_data_1BAC)[...]` forms: 97.16-98.91
- Switch on the early/late value: 98.94
- Inverted `!= 0` polarity in the early/late test: 86.15
- Early/late value hoisted to function top (int, u8, u32), arms restructured: 99.27
- s8* range pointer local: 98.80-98.97; min/max locals: no change
- Block-local diff, int late, and declaration-order sweeps of idx/flag/adj: no change
- Static inline helpers around the star-pitch tail: no change
- Header minigameFielderIndex u8 to s8: ties 99.43 but breaks fielder.c:3866, which tests the high bit. Reverted.
- Compiler versions: GC/1.3 through 2.7 tie; GC/1.0-1.2.5n and 3.0a3-3.0a5 regress.
next: untried in the log: an explicit struct-base pointer local for g_AiLogic in the early/late arm.

## Open questions
- Five functions with no callers in the binary are fully understood. Proposed names, not applied: fn_3_1E4B8 (steal decision), batterAIBuntDecision (bunt decision), fn_3_1F1CC (pre-pitch box positioning), batterAIGuessPitchLocation (pitch-location guess), batterAIGuessPitchType (pitch-type guess).
- Star-pitch ids 3|4, 7|8, 1|2, 9|0xA and 0xB|0xC are raw numbers. No enum exists.
- batterAISwingEarly1OrLate2 is used as raw 0/1 (Ghidra calls them Curve/Charge). No enum exists.
- g_Scores has no named field at 0xA6 (s16 run differential) or 0xAC. Code reaches them as `*(s16*)&g_Scores._pad_50[0x56]` and `g_Scores._pad_AC`.
- About 35 lbl_3_data_* / lbl_3_rodata_* tables in include/game/batting/batter_ai.h have placeholder names. Shapes come from symbols.txt and the .s indexing. Several could be named from that evidence.
- lbl_3_data_1B4C[2]: symbol size says 1 byte, but offsets +0 and +1 are both read.
