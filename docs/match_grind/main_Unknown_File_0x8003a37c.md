# main/Unknown/File_0x8003a37c

Status: complete (2026-11-30). Flipped to Object(Matching); sha1 check 4 files OK.

Unit: 72.35% -> 97.63% (first pass) -> 100% (second pass).  Sections .text/.data/.sdata/.sbss/.sdata2 100%; .bss 50% only because TexSlotTable is 0xD3C bytes and dtk sized lbl_802D3D80 0xD40 (alignment pad; the link is sha1-exact).

| Function | Target / ours size | Before | After | Status |
|---|---|---|---|---|
| fn_8003A37C | 332 / 332 | 0 | 100 | matched |
| fn_8003A4C8 | 112 / 112 | 0 | 100.00 | matched |
| fn_8003A538 / fn_8003A540 / updateFunctionPtr | 8 each | 100 | 100 | matched |
| fn_8003A550 | 312 / 312 | 0 | 100 | matched |
| fn_8003A688 / A6B0 / A848 / A85C / A8A0 / AC90 / GXTexObjRelated | -- | 100 | 100 | matched |
| fn_8003AE54 | 8 / 8 | 0 | 100.00 | matched |
| fn_8003AE5C | 8 / 8 | 0 | 100.00 | matched |

What it is: the shadow pass.
- fn_8003A4C8: if shadows are on, copies the 640x448 frame into the UI texture (RGB565), syncs, and registers fn_8003A37C as the shadow overlay callback via fn_800BD1E8 (cast to UnkShadowCallback).
- fn_8003A37C(texMtx, &tevStage, &texCoord, &texMap, &texGens, &mtxIndex): the overlay callback; points lbl_800F7AE0 (TextureBody, 640x480 RGB565, data defined in C) at the UI texture, adds one TEV stage (TEXC/TEXA into the previous colour), loads a texture matrix and advances all counters.
- fn_8003A550(idx, pos, dir, flag): appends one shadow slot (0x28 bytes, 64 ring entries at lbl_802D3D80+0, head in unkA00, tail in unkA02): position, normalised direction scaled by texScale[idx], perpendicular vector, y overridden with lbl_803CB82C (-0.001), alpha 0xFF.
- fn_8003AE54 / fn_8003AE5C: get/set lbl_803CBCB4 (shadow mode byte; stadium_draw.c sets it from details+0x771).

## Log
- [S1] defined lbl_800F7AE0 as an initialised TextureBody (data from the asm: height 0x1E0, width 0x280, wrap 0, filters linear, format RGB565).
- [S1] GX_TG_MTX3X4 (not 2X4) in GXSetTexCoordGen2 -> fn_8003A37C 99.69 -> 99.70 (GX enum value 0).
- [S1] fn_8003A550: indexing slots[head] on every access instead of a slot pointer -> 74.4 -> 79.1.
  next fn_8003A550: target keeps head*0x28 as a separate offset (r27) and re-forms `lbl_802D3D80 + off` from the symbol for the later stores/loads (extra lis/addi); 4 callee-saved vs ours 2; local ordering. Possibly the slot fields are read via a macro on the symbol, not a pointer.
  next fn_8003A37C: r4/r5 swapped for the stwu address (GetUITexture result store) only.
- readability pass: done for fn_8003A4C8, fn_8003AE54/AE5C, fn_8003A37C (GX enums, GX_TRUE/FALSE, TextureBody initialiser uses GX_CLAMP/GX_LINEAR/GX_TF_RGB565). Literals 640/448 are the EFB size, left numeric.

- [O2] fn_8003A37C: the r4/r5 "swap" was the argument order -- SetDisplayStateTexture(texture, texMap, tlutName) takes *texMap second and 0 third; ours passed them reversed -> 100% (a real source bug, not register allocation).
- [O2] fn_8003A550 (79.14%): ShadowSlot moved into File_0x8003a688.h and TexSlotTable.unk000 became `ShadowSlot slots[SHADOW_SLOT_COUNT]` (same 0xA00 bytes; stadium_draw.c unchanged). Steps: a table pointer for D38/A00 + slot pointer + global for the rest 89.19; a separate `Vec* slotDir` 97.88; match_sweep --perm declaration order 98.53; no slot pointer (table->slots[head].x) and `z = -side.z; side.z = side.x; side.x = z;` 99.29; no slotDir local either -> 100%; and then every access through `lbl_802D3D80.` with no table pointer at all -> 100% (kept; simplest form). Losers: slot pointer for the swap 82.78, slot pointer for the tail stores 79.13, `0.0f - z` / x-temp swaps 98.5, a scale-row pointer 96.91, s32 idx via the table 92.50, index stored last 90.90.
- [O2] data: lbl_800F7AC0 (the IA8 TLUT) moved above lbl_800F7AE0 so .data is in address order (it was 50%); lbl_802D3D80 (TexSlotTable), lbl_803CB828 u8[3] = {0} and lbl_803CB82C = -0.001f, and the four .sbss objects (reverse order) defined in C.
- readability pass: done (no new names; -0.001f is the shadow y offset, left as a literal value of an unnamed global).

## Open questions
- fn_8003A550's flag is declared `int` in scene_effects.c (u8 here); the arg is only truncated.
