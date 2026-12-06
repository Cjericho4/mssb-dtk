# main/Unknown/File_0x800bde8c

Status: in progress ([O3] 2026-12-04: .sdata defined; code not ground this round)

| function | status | pct (report) |
|---|---|---|
| fn_800BDFE0 | pending | 89.96 |
| fn_800BE09C | pending | 99.79 |
| fn_800BE158 | pending | 83.44 |
| fn_800BE498 | pending | 82.80 |
| fn_800BEC30 | pending | 80.79 |

## [O3] session (2026-12-04)
- .sdata: lbl_803CBB68 is a non-const `f32 = 20.0f` that fn_800BE158 compares the light span against
  (`span < lbl_803CBB68`; the target loads it from .sdata, not from the literal pool). symbols.txt size 0x8 -> 0x4.
  .sdata 100%; no function score moved.
- .sdata2 (87.10%) is literal-pool order, a code issue.
