# main/Unknown/File_0x800097a0  (.text 95.34%, 0/1 functions matched)

| function | status | pct | what is left |
|---|---|---|---|
| handleLoadingProcess | pending | 95.34 | Target forms descriptors as base + group offset, then + index (two unfolded addi, even `addi rX, r30, 0` for group 0); ours folds to one. Target keeps module in r28, ours r30. |

## handleLoadingProcess

dead ends:
- Hoisting `relFileTable` and `&lbl_80366158` into locals: 86.41, 85.73 (declarations at top), 86.01 (node assigned first), all below 90.45 and reverted.
- RelFileTable struct (rels[3], textBanks[3], files[0x3E]) with `&table->textBanks[2]`, `table->textBanks + 2`, or an inline `relFile(group, i)` helper: all 94.91. MWCC folds the offsets, and this gains nothing over the local below.
- Global relFileTable accessed directly (struct, `[][3]` array, or inline 2D accessor): 91.04; every access becomes its own lis/addi with the offset in the relocation, and r28 drops out of the saved set.
- Group pointer and index split across statements (block-scope or function-scope `p = files + 3; &p[2]`, `p += 2`, `idx = 2; &files[3 + idx]`), `((MatchFileDescriptor(*)[3])files)[1] + 2`, `(u8*)files + 0x30` casts: all fold, no change.
- Inline `fileAt(group, i)` returning `&group[i]` / `group + i`, any index type (s32, long, u32, u8, s16): fold, no change. Plain `static` helpers are not auto-inlined here (called out of line).
- `extern MatchFileDescriptor relFileTable[0x44]` with `files = relFileTable` or `&relFileTable[0]`: no change; `files` declared last: 94.44.
- Inline linkDll/unlinkDll helpers for the duplicated case 9/12 and 10/14 bodies: neutral. `if (loaderFinished == 1) { state = 11; }` in case 10: neutral.

worked:
- `MatchFileDescriptor* files` local for the relFileTable base: 95.10.
- Static inline `loadDll(node, rels, idx)` with one `d = &rels[idx]` for cases 8 and 11 (descriptor reused for ARAMTransfer and `_4`, as the target's r28 shows): 95.10 to 95.34.
- Progressive-mode and pad-mask test merged into one `||` condition in case 7: 90.45 to 90.92.

next: The two-step adds look like a late-propagated variable index (`addi r5, r30, 0` kept for group 0). Look for a caller-side source shape where the group/index are not front-end constants, e.g. a table of loader steps or a shared helper also used by dvdsys/File_0x800a76bc.

## Open questions
- extab is 100% and extabindex 91.67% (with `-cpp_exceptions on`); `.data` (jumptable_800E8F08) is 0% only because its case labels follow the unmatched .text.
- `relFileTable` (`.data` 0x800E8AA8, size 0x440) has no type. The draft uses raw u8 offsets (0x4, 0x10, 0x30, 0x40, 0x50, 0x150, 0x2B0). Name them if a struct turns up.
- Local typedef `LoaderNode` conflicts with `DrawingSceneStruct` in `File_0x800b0a14.h` (+0x10 is u16 state there, s16 here; +0x14 is f32 there, OSModuleHeader* here). Not changed, since the header is shared.
- `lbl_80366158` is a local `LoaderScratch` with no shared header.
- `AtBat_ButtonInput1` is read at offsets 0x20 and 0x40. The shared `lbl_803C77B8_s` type does not name them.
- Guessed signatures on `fn_800216F8`, `fn_800A8518`, `fn_800111B4`. Check when those units are matched.
- Enum-shaped values with no enum: `g_d_GameSettings.GameModeSelected` values 2, 4, 5, 6-7 (GAME_TYPE?); `loaderState`; `lbl_80366158.unk1D` values 0, 1, 7, 9; `unk29` values 0, 1, 2.
