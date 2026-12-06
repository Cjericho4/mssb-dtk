Status: complete (2026-12-01). Flipped to Object(Matching); sha1 check 4 files OK.

# main/Unknown/File_0x80069b68  [S1] (title / boot-sequence scenes)

Baseline (rep_c22): empty source, 0%. After [S1] session 2: .text 89.09%, ALL 14 functions drafted, every size equal to the target.

| function | status | pct |
|---|---|---|
| fn_80069B68, fn_8006AF6C, fn_8006B668, fn_8006C088 | matched | 100 |
| fn_80069BDC, fn_8006A194, fn_8006A500, fn_8006A824, fn_8006AC24, fn_8006AF9C | matched | 100 ([O2]) |
| fn_8006B230 | matched | 100 ([O2] s2) |
| fn_8006BE00 | matched | 100 ([O2] s2) |
| fn_8006BB60 | matched | 100 ([O2] s2) |
| fn_8006B78C | matched | 100 ([O2] s2) |

Note: the [S1] line above ("every size equal to the target") was wrong; at the start of [O2] four draw routines were
88-176 bytes short (the per-vertex colour conversion below).

next (all): register allocation / store order; the GX draw routines (69BDC/A194/A500/A824) differ in how the colour byte is
converted once vs per vertex (target converts the alpha float with fctiwz per vertex). fn_8006B78C / fn_8006BB60 use a shared
"fade record" macro whose field-store order (target stores +8, +0xC, +0x10, +0x18, +0, +4) is only approximated.

readability pass: done where evidence exists (fn_80069B68/AF6C/B668/C088 keep raw item offsets: the scene node here is a
DrawingSceneStruct with task-private fields at +0x14..+0x3C that no struct names yet). Enum-shaped, left alone: the state
machine values in item+0x34, changeScene(1/3, ...) scene ids, diskReadRelated id 0x16, boot-sequence step numbers.

## Findings
- Title/boot flow: fn_8006BE00 (loads logo textures into ARAM, picks fn_8006BB60 / fn_8006B78C / fn_8006B668 by
  lbl_80366158[0x29]), fn_8006BB60 + fn_8006B78C are the logo fade sequences (they fill a 0x20-byte fade record at item->0x18 +
  drawStadiumRelated*0x20 and hand it to fn_800A7D4C, which draws it with fn_8006AC24), fn_8006B668/fn_8006B230 the title
  screen with fn_8006AF6C/AF9C the intro-movie player (BootSequenceFiles, movie decoder fn_800AD*).
- fn_8006AC24(record) dispatches on record[8]: 0 -> fn_80069BDC (two cross-fading textures), 1 -> A824, 2 -> A500 (centred
  texture), 3 -> A194 (fixed quad), 4 -> a black full-screen fade quad. GX state is set with literal enum values.
- fn_8006AF9C case 3 deliberately falls into case 4 (the target does): only the START button (0x1000) skips to case 5.

## [O2] session 1 (Opus second pass): .text 89.07% -> 95.57%
- GX draw routines (fn_80069BDC, A194, A500, A824) -> 100: the colour local is an f32 (`c = 255.0f * alpha`) passed to
  GXColor4u8, so the float -> u8 conversion happens at every argument (target fctiwz per use). Same values as before.
- fn_8006A500 -> 100: no `tex` local. `(u8*)a + b * 0x20 + 4` for the texture (`a + (b*0x20+4)` 98.41, `&((u8*)a)[..]`
  same, `(u8*)(a + b*0x20) + 4` 96.73), and the half sizes as `(u32)*(u16*)(a + b * 0x20 + 0xE) >> 1` (srwi, not srawi).
- fn_8006AC24 -> 100: fn_80069BDC's real parameter order is (texBase, texA, alphaA, texB, alphaB): the caller loads +0x14
  after +0x18. BOOT_ORTHO declares `Mtx ident` before `Mtx44 proj` (stack order).
- fn_8006AF9C 84.27 -> 100: the fade record is re-addressed for every field (BOOT_FADE_REC macro over a new
  BootFadeRecord struct, matching fn_8006AC24's field use), stores in the order mode, alphaA, unk0, draw;
  `if (++it[0x38] == 0x1E)`; fn_800ADAFC returns BOOL (not u8); the movie buffer size goes through a `u32 size` local.
- next: fn_8006B78C / fn_8006BB60 still spell the fade record with raw offsets (BOOT_FADE_SETUP and lines near 711); port
  them to BOOT_FADE_REC and check the store order against the target. fn_8006B230 / fn_8006BE00 not yet looked at.

## [O2] session 2: unit 95.59% -> 100%, flipped
- fn_8006BB60 82.63 -> 100: fade record through BOOT_FADE_REC (field stores mode, texA, texB, alphaA, texC, alphaB, unk0,
  draw); counters as `++it[0x39] == 0x1E` / `--x == 0` pre-increment conditions; the state 2/3 bounce is
  `if (state == 2 && ++it[0x39] == 0x1E) state = 3; else if (state == 3 && --it[0x39] == 0) state = 2;` -- the target
  branches straight past the state-3 test after switching to 3. The S1 draft (two independent ifs) behaved differently
  (it decremented in the same frame it switched to 3); the new form follows the game code.
- fn_8006B78C 79.11 -> 100: BOOT_FADE_SETUP rewritten over BOOT_FADE_REC (stores +8, +0xC, +0x10, +0x18, +0, +4);
  state increments as `(*(s16*)(it + 0x34))++`; the two "advance" exits merged into
  `else if (state != 8 || lbl_803C6CF8.cancel.bytes[1] == 1)` (target threads them into one block; same behaviour);
  lbl_803C6CF8 through its LoadState type (the cancel flag is a volatile s8: cmpwi, not cmplwi); the tail range test
  as `switch` with case 6..8 / 3..5 / 0..2 (MWCC lowers the ranges to the target's bge chain; the if-chain and its
  inverted / && forms 93.27-96.20).
- fn_8006B230 94.64 -> 100: sndFXCheck compared unsigned with SND_ID_ERROR (target addis/cmplwi 0xffff); the volume
  counter at +0x3C is an s8 decremented inside the sndFXCtrl argument (`--((s8 *)parent)[0x3C]`); the result switch
  cases ordered 4, 5, 6 as in the target's block order.
- fn_8006BE00 93.10 -> 100: case 0 falls through into case 1 (the S1 draft had a `break`; the target has none, so the
  game checks the transfer in the same frame); `if ((it[0x3A] = lbl_8037169C[0x13]) != 0)`; GXSetCopyClear(lbl_803CB8DC)
  with lbl_803CB8DC a GXColor; and the file descriptors / audio request addressed as their own objects (MWCC then forms
  them from the section base in r31 exactly as the target does: `addi r4, r31, 0x88; lwz 4(r4)`).
- data: everything defined in C: the two 608x448 render modes (NTSC interlaced DF / progressive SF), BootSequenceFiles,
  lbl_801092D8 (a second, separate 0x10 descriptor: the target addresses it as its own object, not BootSequenceFiles[1];
  dtk merged it into BootSequenceFiles' 0x20), titleScreenTexturesFileDescriptor, the two UIRecordDescriptor lists,
  lbl_801093B8 (the 0xC audio request {0x2F, fn_80069A68, status}; dtk merged it into lbl_80109378's 0x4C),
  lbl_803CB8D8 = TRUE, lbl_803CB8DC = black, and the two .sbss pointers. objdiff shows BootSequenceFiles 66.67% and
  lbl_80109378 86.86% only because of those dtk sizes; the link is sha1-exact.
- function definitions reordered into address order (they were not: extab 78.57 / extabindex 0 before; 100 after).
- readability pass: done (VI_TVMODE_*/VI_XFBMODE_*/GX_FALSE in the render modes, UI_DESC_END/UI_NO_PARENT in the
  descriptor lists, SND_ID_ERROR, TRUE). Left: descriptor tag 0x16 (the texture container id), state numbers.
- symbols.txt size fixes that would make objdiff's .data rows 100% (not done; symbols are off limits):
  BootSequenceFiles 0x20 -> 0x10 plus a 0x10 object at 0x801092D8; lbl_80109378 0x4C -> 0x40 plus a 0xC object at 0x801093B8.
