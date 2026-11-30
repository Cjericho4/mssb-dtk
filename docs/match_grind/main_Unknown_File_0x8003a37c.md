# main/Unknown/File_0x8003a37c

Status: in progress (first pass done; all functions drafted)

Unit: 72.35% -> 97.63%.  Ten functions were already drafted at 100%; five stubs are new.

| Function | Target / ours size | Before | After | Status |
|---|---|---|---|---|
| fn_8003A37C | 332 / 332 | 0 | 99.70 | pending |
| fn_8003A4C8 | 112 / 112 | 0 | 100.00 | matched |
| fn_8003A538 / fn_8003A540 / updateFunctionPtr | 8 each | 100 | 100 | matched |
| fn_8003A550 | 312 / 312 | 0 | 79.14 | pending |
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

## Open questions
- lbl_803CB82C (-0.001f, .sdata) and lbl_803CB828 (rgb bytes) are still extern in this file; the .sdata data matches through the original object.
- fn_8003A550's flag is declared `int` in scene_effects.c (u8 here); the arg is only truncated.
