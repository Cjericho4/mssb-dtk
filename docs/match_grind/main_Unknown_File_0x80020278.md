# main/Unknown/File_0x80020278

Status: complete (2026-11-30). Flipped to Object(Matching); sha1 check 4 files OK.

Unit: 11.51% -> 99.94% (first pass) -> 100% (second pass).  Sections: .text 100%, .data 100% (CommonUIFiles_main[62], lbl_800EF3B0 / lbl_800EF470 descriptor lists, lbl_800EF4B0 defined in C), .sdata 100% (lbl_803CB7CC defined with __declspec(section ".sdata")).

| Function | Target / ours size | Before | After | Status |
|---|---|---|---|---|
| fn_80020278 | 272 / 272 | 0 | 100 | matched |
| fn_80020388 | 88 / 88 | 0 | 100 | matched |
| challenge_setTransitionScreenCharacterPortrait | 236 / 236 | 100 | 100 | matched |
| changeScene | 208 / 208 | 100 | 100 | matched |
| fn_8002059C | 136 / 136 | 0 | 100 | matched |
| fn_80020624 | 216 / 216 | 0 | 100 | matched |
| fn_800206FC | 2408 / 2408 | 0 | 100 | matched |
| fn_80021064 | 292 / 292 | 0 | 100 | matched |

What the file is: the full-screen scene-transition overlay (state at lbl_8037169C, SceneChangeState). changeScene /
challenge_setTransitionScreenCharacterPortrait post a request (nextScene + duration); fn_80021064 is the scene's init
(adds the five overlay records, installs fn_800206FC as the drawing function); fn_800206FC is the per-frame 16-state machine
(currentScene 1..3 black fade out/hold/in with overlay record 0, 4..6 the random-picture overlay (record 1, element 0x15 or 9),
7..9 the wipe overlay fn_80020624/fn_8002059C, 10..12 the character-portrait overlay with indicator slots (setIndicatorSlotState), 13..15 the
text/loading overlay with a text channel and the texture block loaded by fn_80020278); fn_80020278 loads one of the
CommonUIFiles_main texture blocks into memory through ARAM in two steps (stage 0 start, stage 1 poll + convertTextureHeader);
fn_80020388 starts a disk read of the stadium-specific UI file (lbl_803CB7CC maps StadiumID -> file).

## Log
- [S1] drafted all six undrafted functions from asm; SceneChangeState completed (fade 0x0E, done 0x12, covered 0x13, overlayActive 0x16, textureStage 0x19 ...); other units' `_12[0]` / `_12[1]` accesses renamed to `.done` / `.covered` (src/menus/text_0323C.c, text_50898.c; those units' scores did not move).
- [S1] fn_800206FC: first draft 88%; the fade branches must be written `if (duration <= frame) { finish } else { alpha }` (finish block first; the other polarity gave +20 bytes and 10 inverted branches) -> 98.5%; the tail "nextScene" clear written as early `return`s then one `nextScene = 0` (threaded exit) -> 99.4%; `item` declared before `prev` -> 99.90%; the table index `(u8)transitionPortraitCharID` removes the extsb.
- [S1] fn_8002059C: `else { done = FALSE; return; }` then the shared tail (otherwise the then-block is laid out in the wrong place) -> 100%.
- [S1] fn_80020278: `lbl.texture = allocateAlignedMemoryBlock(...)` then pass `lbl.texture` to ARAMTransfer, and set textureEnd before textureStage -> 100%.
- [S1] lbl_803CB7CC is a 12-byte .sdata object; MWCC only puts <= 8 byte objects in small data, so it is declared `extern u8 lbl_803CB7CC[8]` to get the sda21 form (fn_80020388 100%). Defining it in C would put it in .data. .sdata therefore stays 40%.
  next (fn_800206FC): only the register assignment of `item` vs `prev` ... r29/r30 swap remains in ~15 instructions (ARG mismatches only).
- readability pass: done for the 100% functions: BOOL fields (done/covered/overlayActive) typed E(u8, BOOL) with TRUE/FALSE; UI_PLAY_FORWARD / UI_FLAG_VISIBLE used for the record fields. Left as literals: the scene numbers 0..15 (no enum exists; semantics above are inferred), file indices 0x2D / 0x26 / 0xD, text channel ids.

- [O2] fn_800206FC baseline 99.90%: the only remaining row was `clrlslwi r0,r0,24,2` (ours) vs `slwi r0,r0,2` (target) on the lbl_800EF4B0 index. Variants: `(u8)field` 99.90; `(u32)(u8)field` 99.90; no cast (s8 field) 99.73; `field & 0xFF` 99.90; header field retyped E(u8, CHAR_ID) with no cast 99.90 (reverted, header untouched); `*(u8 *)&field` -> 100% (kept).
- [O2] lbl_803CB7CC: `u8 [8]` defined in C -> .sdata 85.7% (size 8 vs 12); `__declspec(section ".sdata") u8 lbl_803CB7CC[12] = {0..6}` -> .sdata 100% and fn_80020388 still 100% (sda21 kept). Needed for the Matching flip.
- readability pass: done for fn_800206FC (no new literals; the lbl_803CB7CC values are file offsets, not STADIUM_ID).

## Open questions
- A named enum for the 16 transition states would help; the requests accepted by changeScene are 1, 3, 4, 6, 7, 9, 10, 12, 13, 15 (pairs begin / end of the same overlay).
- lbl_803CB7C8 = {0x15, 9}: element index of overlay record 1 picked at random; lbl_803CB7CC table values 0..6 (identity for stadium ids 0..6).
