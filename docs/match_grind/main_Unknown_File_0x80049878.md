# main/Unknown/File_0x80049878  (.text 46.41%, 0/1 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| possiblyTransferDataBetweenDifferentRels | pending | 46.41 | register and addressing: target keeps one base (r7 = &gameSettings) across block A, ours reloads it per store group; block B loop is scheduled differently (about 318 rows vs about 258 in target) |

## possiblyTransferDataBetweenDifferentRels
worked:
- First draft from the asm: gs as a u8* local, explicit stores in asm order, control flow end to end.
next: check the block B loop (ctr=2 bdnz, r7 stride 4, r6 stride 7) against the target register use; then the 0x2A test on _16C2.

## Open questions
- lbl_803C5EF8 has no repo declaration; declared `extern u8 lbl_803C5EF8[0xC];` in include/Unknown/File_0x80049878.h. Only the first 8 bytes are written (zeroed).
- gameSettings (GameSettingsScreenState, File_0x8004a2bc.h) has no named fields at 0x36, 0x3B..0x64, 0x65..0x6C. The function reaches them as raw bytes through `u8* gs`.
- The port loop in block B and in the challenge branch is the same code. The original may have shared a helper; not confirmed.
- `_16C2` is compared with 0x2A (the header says it means captain == CHAR_ID_BOWSER). 0x2A is not an enum member; literal.
