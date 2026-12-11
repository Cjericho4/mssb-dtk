# main/Musyx/stream  (.text 100.00%, 5/5 functions matched)
Status: complete

## Open questions
- `lbl_803CC294` is one 8-byte object, a u8 at 0x0 and a u32 at 0x4. Only streamInit touches it (it clears both), so its purpose and names are unknown.
- Enum-shaped values with no enum in the headers: STREAM_INFO.state (0 free, 1 starting, 2 playing, 3 allocated but inactive), STREAM_INFO.type (0 PCM16, 1 ADPCM), SAMPLE_INFO.compType (2, 4), and the stream flags 0x1 (ADPCM), 0x10000 (don't activate on allocation) and 0x20000 (no automatic flush).
- SetHWMix and the sndStream* functions have no address in the game: mwld strips them from the DOL as unreferenced. They are unscored, so their code is unverified.
