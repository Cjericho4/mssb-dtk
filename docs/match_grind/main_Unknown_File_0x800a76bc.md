# main/Unknown/File_0x800a76bc

Status: in progress ([O3] 2026-12-04: .data defined; initializeDVDSystem 99.95, not ground this round)

| function | status | pct (report) |
|---|---|---|
| initializeDVDSystem | pending | 99.95 |

## [O3] session (2026-12-04): .data

- lbl_8010F420 is DriveStatusHandler[13] (one per DVDGetDriveStatus() result, -1..11), every entry fn_800A7AD4.
  The 12 zero bytes after it are alignment: the next unit's .data (File_0x800a7ad8, lbl_8010F460) is 0xC00 bytes of
  texel data and starts 32-aligned. Split: this unit's .data ends at 0x8010F454 (was 0x8010F460); File_0x800a7ad8's
  .data carries `align:32`. symbols.txt: lbl_8010F420 size 0x40 -> 0x34. .data 100%, sha1 OK.
