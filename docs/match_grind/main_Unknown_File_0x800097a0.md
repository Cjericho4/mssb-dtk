# main/Unknown/File_0x800097a0

Status: in progress ([O3] 2026-12-04: handleLoadingProcess 91.40 -> 95.10; not flipped)

| function | status | pct (report) |
|---|---|---|
| handleLoadingProcess | pending | 95.10 |

## [O3] session (2026-12-04)

- .data: the unit owns no data objects. Its .data is handleLoadingProcess's switch jump table (0x3C) and the
  0x1C zero bytes after it are the alignment in front of text/text.c's 32-aligned .data (its texture, position,
  texcoord and display-list objects). Split changed: this unit's .data ends at 0x800E8F44 (was 0x800E8F60) and
  text/text.c's .data carries `align:32`; sizes now agree (0x3C). The table itself scores only once the function
  matches (its entries are code addresses).
- handleLoadingProcess: relFileTable (0x800E8AA8, owned by another unit) through one `MatchFileDescriptor* files`
  local -> 94.91 objdiff / 95.10 report (the target keeps the table base in r30 for the whole function).
  Remaining: the target forms the text-bank and later descriptors as base + group offset, then + index
  (addi r3, r30, 0x30; addi r3, r3, 0x20), i.e. a two-level layout. Tried a RelFileTable struct
  (rels[3], textBanks[3], files[0x3E]) with `&table->textBanks[2]`, `table->textBanks + 2` and an inline
  `relFile(group, i)` helper: all 94.91 (MWCC folds the offsets).
