# main/Musyx/stream  (.text 80.66%, 2/5 functions matched)
| function | status | pct | what is left (one line) |
|---|---|---|---|
| streamInit | pending | 92.80 | target's first loop (voiceNum > 8) is unrolled by 8 with a bdnz body and a tail loop; ours is one loop |
| streamHandle | pending | 76.12 | state-2 flush tails: operand order and the 14-sample rounding for type 1 are inferred, not checked per instruction |
| streamKill | pending | 93.42 | loop codegen: target uses bdnz over 64 entries, stride 0x68 |

## streamInit
next: match the unrolled-by-8 first loop (bdnz body plus tail loop). The draft is a single loop, so this is a loop-shape problem, not a register one.

## streamHandle
worked:
- full rewrite from the asm, following the target's branch structure: state 1 (hwInitSamplePlayback, hwSetFilter, hwSetPitch, inline hwSetVolume, hwStart, flush) and state 2 (hwGetPos, type 1 rounding to 14, three cpos/last branches, lastPS update)
next: check (x/14)*8 against ((x+13)/14)*8, and the flush length operands in the len <= size-last branch.

## streamKill
worked:
- scan all 64 entries for state 1 or 2 with si->voice == voice; unblock if state 2, set state 3, call updateFunction(NULL,0,NULL,0,user), return
next: loop shape (bdnz over 64, stride 0x68). The rest is loop codegen.

## Open questions
- The .c defines 13+ sndStream* functions that have no entries in config/GYQE01/symbols.txt. They lie outside 0x800C87AC..0x800C9324, are compiled into stream.o, and are not scored. A splits or symbols decision is needed.
- STREAM_INFO has no named fields at 0x61 (filter switch, u8), 0x62 (coefA, u16) or 0x64 (coefB, u16). unk_64 (u32 at 0x64) overlaps coefB. A struct decision is needed in musyx_priv.h.
- .sdata2 is 90.91% (24 bytes, lbl_803CD140/148/150). Not investigated.
- Other sndStream* functions still have `// rNN` register annotations in comments. Remove them when those functions are next touched.
