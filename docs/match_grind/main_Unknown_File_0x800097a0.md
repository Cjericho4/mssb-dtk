# main/Unknown/File_0x800097a0  (.text 95.10%, 0/1 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| handleLoadingProcess | pending | 95.10 | Target keeps the table base in r30 and forms the text-bank and later descriptors as base + group offset, then + index (two steps). |

## handleLoadingProcess

dead ends:
- Hoisting `relFileTable` and `&lbl_80366158` into locals: 86.41, 85.73 (declarations at top), 86.01 (node assigned first), all below 90.45 and reverted.
- RelFileTable struct (rels[3], textBanks[3], files[0x3E]) with `&table->textBanks[2]`, `table->textBanks + 2`, or an inline `relFile(group, i)` helper: all 94.91. MWCC folds the offsets, and this gains nothing over the local below.

worked:
- `MatchFileDescriptor* files` local for the relFileTable base: 95.10.
- Progressive-mode and pad-mask test merged into one `||` condition in case 7: 90.45 to 90.92.

next: Index the group base first (base + group offset, then + index), which the target does. The struct views tried so far fold to one add.

## Open questions
- `extab` and `extabindex` report 0%. Our object lacks an entry matching `@etb_80005638` (flags 0x20080000, saved GPR r28-r31, large frame). A unit-level setting is suspected, not the function body. Compare the unit configuration with other units before grinding.
- `relFileTable` (`.data` 0x800E8AA8, size 0x440) has no type. The draft uses raw u8 offsets (0x4, 0x10, 0x30, 0x40, 0x50, 0x150, 0x2B0). Name them if a struct turns up.
- Local typedef `LoaderNode` conflicts with `DrawingSceneStruct` in `File_0x800b0a14.h` (+0x10 is u16 state there, s16 here; +0x14 is f32 there, OSModuleHeader* here). Not changed, since the header is shared.
- `lbl_80366158` is a local `LoaderScratch` with no shared header.
- `AtBat_ButtonInput1` is read at offsets 0x20 and 0x40. The shared `lbl_803C77B8_s` type does not name them.
- Guessed signatures on `fn_800216F8`, `fn_800A8518`, `fn_800111B4`. Check when those units are matched.
- Enum-shaped values with no enum: `g_d_GameSettings.GameModeSelected` values 2, 4, 5, 6-7 (GAME_TYPE?); `loaderState`; `lbl_80366158.unk1D` values 0, 1, 7, 9; `unk29` values 0, 1, 2.
