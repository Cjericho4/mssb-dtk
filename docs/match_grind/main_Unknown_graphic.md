# main/Unknown/graphic

Status: in progress ([O3] 2026-12-04: .sdata defined; code not ground this round)

| function | status | pct (report) |
|---|---|---|
| someGFXRenderingFn | pending | 99.63 |
| fn_800A7D4C | pending | 50.00 |
| fn_800A7E00 | pending | 82.71 |
| fn_800A7F10 | pending | 77.42 |
| initRenderMode | pending | 85.33 |

## [O3] session (2026-12-04)
- .sdata: `GXColor lbl_803CBAD0 = {0, 0, 0, 0xFF}` (the copy-clear colour); symbols.txt size 0x8 -> 0x4 (the rest
  is alignment). .sdata 100%.
- .sdata2 (50%) is literal-pool order: the target has the int-to-float magic double first, then 0.0f and 1.0f; ours
  has 0.0f, 1.0f, then the double. That follows which function and conversion first uses them, a code issue, not data.
