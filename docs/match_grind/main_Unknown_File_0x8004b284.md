# main/Unknown/File_0x8004b284  (.text 99.89%, 2/3 functions matched)
| function | status | pct | what is left (one line) |
|---|---|---|---|
| fn_8004B284 | exhausted | 99.86 | r5/r6 swap between the aux pointer and colorIndex * 3 |

## fn_8004B284
worked:
- lbl_800FBF10 and its neighbours split into separate objects at the addresses the target uses (burst records, aux records, colour table lbl_800FC0FC u8[13][3], node table lbl_800FC124 u16[32][7]). ImpactEffectData was removed. This gave 93.95.
- `if (lo < 0.0f || hi < 0.0f) return;` (the target falls to one exit); dir.y stored after dir.z; switch cases in target order (0x32..0x34, 0x1A..0x1B, 0x30); the colorIndex <= 12 wrapper dropped
- node lookup: `ch = findCharacterID(((s8 *)obj)[0x252])` into an s32 local, then lbl_800FC124[ch][idx] with ((s8 *)obj)[0x254]
dead ends:
- aux typed as ImpactAuxParams* or void**; declaration swap; colour row pointer (99.43); no NULL init for aux (98.86) or burst (98.73); u32 colorIndex; default case; aux store from burst->texture (99.52); sweep --perm: no gain
- flat [ch * 7 + idx] node index: 98.40; u8 or s8 local for ch: 99.52
- ((s8 *)obj)[0x252] in the window-table indexes: no change

## Open questions
- Kind numbers are animation ids with no enum.
- The symbols.txt split from the log is not applied: lbl_800FBF10 (0x1EC) becomes 0x50 plus objects at 0x800FBF60, 0x800FBFB0 (0x50), 0x800FC000, 0x800FC054, 0x800FC0A8 (0x54). lbl_800FC0FC (0x1E8) becomes 0x27 plus a 0x1C0 object at 0x800FC124.
- fn_8004B6EC / fn_8004B7B4 are Bowser Jr bat-part handlers (model.c calls them from its per-character switches next to the Goomba handler processCharacterStateBasedOnGameMode), so they may belong to File_0x8004b7f4 rather than this effect spawner; the split end 0x8004B7F4 is the default rule, unproven either way.
- Part ids partIdx[75]/[76] and hand track bit 0x10000000 (Goomba uses 0x20000000) have no enum or names.
