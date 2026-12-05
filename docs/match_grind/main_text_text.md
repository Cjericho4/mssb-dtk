# main/text/text

Status: in progress ([O3] 2026-12-04: .data/.sdata/.sbss defined in C; unit 93.82 -> 95.62 report; not flipped)

| function | status | pct (report) |
|---|---|---|
| fn_8000F150 | pending | 97.23 |
| fn_8000F534 | pending | 93.58 |
| fn_8000F8F4 | pending | 95.27 |
| calculateTextBlockWidth | pending | 93.34 |
| drawTransformedSprite | pending | 99.41 |
| DrawText | pending | 92.79 |
| all others | matched | 100 |

Sections: .data 98.45 (every named object 100; the rest is the two switch jump tables, whose contents follow
DrawText's code), .sdata 100, .sbss 100, .sdata2 57.14 (literal pool, not touched), .text 95.62.

## [O3] session (2026-12-04): data defined in C

- .data 0x800E8F60..0x800EE800 from the target bytes. Objects (address order): lbl_800E8F60[0x65][4] alt-font
  widths, lbl_800E90F4[0xCB][4] widths, lbl_800E9420[0x65][4] alt-font y offsets, lbl_800E95B4[0xCB][4] y offsets,
  lbl_800E98E0[10] recolor table (the former FontMetricsTables struct: the code reaches all five from one base
  because they are separate objects in this TU, and calculateTextBlockWidth names lbl_800E90F4 directly);
  lbl_800E9908[2] TextRenderEntry {0, fn_8000F150, screen}; lbl_800E9920[0x3060] texture (32-aligned);
  lbl_800EC980 s16[180][3] positions and lbl_800ECDC0 u16[94][2] texcoords (32-aligned; GXSetArray arrays);
  twelve 32-aligned display lists lbl_800ECF40..lbl_800EE500 (sizes from the table below); lbl_800EE5E0[12]
  display-list pointers; lbl_800EE610[12] TextScreenLayout {dlSize, cols, rows}. Then the compiler's jump tables.
- .sdata: lbl_803CB760 u8[0x20] {0,1,1,2,3} (in .sdata through __declspec; dtk's size kept, only five entries are
  read), lbl_803CB780 {FF,FF,FF,FF}, lbl_803CB784 0x000000FF, lbl_803CB788 0x00FFFFFF. .sbss: lbl_803CBBE8.
- config.yml block_relocations 0x800ECF40..0x800EE5E0: each display list starts with the GX quads opcode (0x80)
  and a vertex count, which dtk read as pointers (fn_800117CC+0x34, @etb_80005C00, lbl_80003800, ...).
- symbols.txt: lbl_800E90F4 0x814 -> 0x32C (+ lbl_800E9420 0x194, lbl_800E95B4 0x32C, lbl_800E98E0 0x28);
  lbl_800E9920 0x3620 -> 0x3060 (+ lbl_800EC980 0x438, lbl_800ECDC0 0x178); lbl_800EE500 0x1A0 -> 0xE0
  (+ lbl_800EE5E0 0x30, lbl_800EE610 0x90); lbl_803CB788 0x8 -> 0x4; lbl_803CBBE8 0x8 -> 0x4.
- fn_8000F150 95.31 -> 97.23 (objects instead of base + offsets; TextRenderEntry* parameter). Remaining: the section
  base and the entry pointer swap saved registers (r31/r30). Tried: `lbl_800EE610 + screen`, a `screen` local, the
  sweep (decl orders) -> all 97.20 objdiff.
- DrawText 88.17 -> 92.79 from the separate metric tables alone; not ground further.
