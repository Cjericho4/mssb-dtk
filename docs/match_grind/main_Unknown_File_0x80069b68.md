# main/Unknown/File_0x80069b68  [S1] (title / boot-sequence scenes)

Baseline (rep_c22): empty source, 0%. After [S1] session 2: .text 89.09%, ALL 14 functions drafted, every size equal to the target.

| function | status | pct |
|---|---|---|
| fn_80069B68, fn_8006AF6C, fn_8006B668, fn_8006C088 | matched | 100 |
| fn_80069BDC, fn_8006A194, fn_8006A500, fn_8006A824, fn_8006AC24, fn_8006AF9C | matched | 100 ([O2]) |
| fn_8006B230 | pending | 94.64 |
| fn_8006BE00 | pending | 93.10 |
| fn_8006BB60 | pending | 82.63 |
| fn_8006B78C | pending | 79.11 |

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
