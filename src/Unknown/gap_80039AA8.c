#include "Unknown/gap_80039AA8.h"

// .text:0x80039AA8 size:0xC
Gap80039AA8Texture* GetUITexture(void) {
    return &lbl_8023DD80;
}

// .text:0x80039AB4 size:0xC
Gap80039AA8Table* fn_80039AB4(void) {
    return &lbl_800F7A40;
}

// .text:0x80039AC0 size:0x538
/* FAKEMATCH: kept out of line while it is an empty stub, so its callers still call it. */
#pragma dont_inline on
void fn_80039AC0(void) {
    return;
}
#pragma dont_inline reset

// .text:0x80039FF8 size:0x98
void fn_80039FF8(Gap80039AA8RenderMode* mode) {
    u32 width;
    u32 height;
    if (mode->flags & 1) {
        height = mode->height;
        width = mode->width;
        GXSetTexCopySrc(0, 0, 640, 448);
        GXSetTexCopyDst(width, height, 4, width != 640);
        GXCopyTex(&lbl_8023DD80, 0);
        GXPixModeSync();
        lbl_800F7A40.width = width;
        lbl_800F7A40.height = height;
    }
}

// .text:0x8003A090 size:0xB4
// On the GX thread, when screen flag 0x01 or 0x10 is set: copies the 640x448 frame buffer into
// lbl_8023DD80 at the screen's capture size (unk10 x unk12) and records that size.
void fn_8003A090(void) {
    u32 width;
    u32 height;

    if (GXGetCurrentGXThread() == OSGetCurrentThread() && (lbl_803C5090.unk1D & 0x11)) {
        height = lbl_803C5090.unk12;
        width = lbl_803C5090.unk10;
        GXSetTexCopySrc(0, 0, 640, 448);
        GXSetTexCopyDst(width, height, 4, width != 640);
        GXCopyTex(&lbl_8023DD80, 0);
        GXPixModeSync();
        lbl_800F7A40.width = width;
        lbl_800F7A40.height = height;
    }
}

// .text:0x8003A144 size:0x8C
void fn_8003A144(void) {
    Gap80039AA8Thread* thread = OSGetCurrentThread();
    if (GXGetCurrentGXThread() == thread) {
        GXSetTexCopySrc(0, 0, 640, 448);
        GXSetTexCopyDst(640, 448, 4, 0);
        GXCopyTex(&lbl_8023DD80, 0);
        GXPixModeSync();
        lbl_800F7A40.width = 640;
        lbl_800F7A40.height = 448;
    }
}

// .text:0x8003A1D0 size:0xF0
// Queue task (runs once): sets the capture size to 320x224 when screen flag 2 is set, else
// 640x448; when flag 1 is set without 0x10 it also saves the screen settings into the current
// lbl_800F7A60 record and registers it with fn_800A7D4C(8); then runs fn_80039AC0.
void fn_8003A1D0(void) {
    if (lbl_803C5090.unk1D & 2) {
        lbl_803C5090.unk10 = 320;
        lbl_803C5090.unk12 = 224;
        lbl_800F7A40.width = 320;
        lbl_800F7A40.height = 224;
    } else {
        lbl_803C5090.unk10 = 640;
        lbl_803C5090.unk12 = 448;
        lbl_800F7A40.width = 640;
        lbl_800F7A40.height = 448;
    }
    if ((lbl_803C5090.unk1D & 0x11) == 1) {
        lbl_800F7A60[lbl_803CBBC0].screen = lbl_803C5090;
        fn_800A7D4C(8, &lbl_800F7A60[lbl_803CBBC0]);
    }
    fn_80039AC0();
    fn_800B0A14_removeQueue();
}

// .text:0x8003A2C0 size:0x2C
void fn_8003A2C0(void) {
    fn_800B0A5C_insertQueue(fn_8003A1D0, 0x6001);
}

// .text:0x8003A2EC size:0x90
void fn_8003A2EC(void) {
    lbl_803C5090.unk1D = 1;
    lbl_803C5090.unk17 = 0x60;
    lbl_803C5090.unk0 = 30.0f;
    lbl_803C5090.unk8 = 1.0f;
    lbl_803C5090.unkC = 1.0f;
    lbl_803C5090.unk10 = 320;
    lbl_803C5090.unk12 = 224;
    memset((u8*)&lbl_8023DD80, 0, 0x96000);
    lbl_803C5090.unk14 = 448;
    lbl_803C5090.unk1A = 0xFF;
    lbl_803C5090.unk1B = 0xFF;
    lbl_803C5090.unk1C = 0xFF;
}

// .text:0x8003A37C size:0x14C
// Shadow-pass material callback: binds the captured frame (GetUITexture) to the next free texture
// map and adds one TEV stage that outputs it unmodified, projected by texMtx; then advances the
// caller's stage, coordinate, map and count cursors.
/* FAKEMATCH: the target calls GetUITexture rather than inlining it. */
#pragma dont_inline on
void fn_8003A37C(Gap80039AA8Mtx texMtx, s32* tevStage, s32* texCoord, s32* texMap, u8* numTevStages, u8* numTexGens) {
    lbl_800F7AE0.image = GetUITexture();
    SetDisplayStateTexture(&lbl_800F7AE0, *texMap, 0);
    GXSetTevOrder(*tevStage, *texCoord, *texMap, 4);
    GXSetTevColorIn(*tevStage, 15, 8, 9, 0);
    GXSetTevColorOp(*tevStage, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn(*tevStage, 7, 7, 7, 0);
    GXSetTevAlphaOp(*tevStage, 0, 0, 0, 1, 0);
    GXSetTexCoordGen2(*texCoord, 0, 0, *numTexGens * 3 + 30, 0, 125);
    GXLoadTexMtxImm(texMtx, *numTexGens * 3 + 30, 0);
    (*numTevStages)++;
    (*numTexGens)++;
    (*tevStage)++;
    (*texCoord)++;
    (*texMap)++;
}
#pragma dont_inline reset

// .text:0x8003A4C8 size:0x70
#pragma dont_inline on
void fn_8003A4C8(void) {
    if (GetDrawShadows()) {
        GXSetTexCopySrc(0, 0, 640, 448);
        GXSetTexCopyDst(640, 448, 4, 0);
        GXCopyTex(GetUITexture(), 1);
        GXPixModeSync();
        fn_800BEB3C();
        fn_800BD1E8(fn_8003A37C);
    }
}
#pragma dont_inline reset

// .text:0x8003A538 size:0x8
s32 fn_8003A538(void) {
    return lbl_803CBCB0;
}

// .text:0x8003A540 size:0x8
void fn_8003A540(s32 value) {
    lbl_803CBCB0 = value;
}

// .text:0x8003A548 size:0x8
void fn_8003A548(void (*callback)(void)) {
    lbl_803CBCA8 = callback;
}

// .text:0x8003A550 size:0x138
// Adds a ground mark (the game module calls this for a character's foot touching the ground) for
// `owner` at pos facing dir, only when marks are on: the two edge vectors are dir normalised and
// its perpendicular, sized from the owner's positions[] entry. The ring holds 64 marks; when it
// is full the oldest one is dropped.
void fn_8003A550(s32 owner, Gap80039AA8Vec* pos, Gap80039AA8Vec* dir, s32 flag) {
    s32 slot = lbl_802D3D80.countA00;
    f32 z;

    if (lbl_802D3D80.mode != 0) {
        lbl_802D3D80.marks[slot].owner = owner;
        lbl_802D3D80.marks[slot].pos = *pos;
        PSVECNormalize(dir, &lbl_802D3D80.marks[slot].along);
        PSVECScale(&lbl_802D3D80.marks[slot].along, &lbl_802D3D80.marks[slot].across,
                   lbl_802D3D80.positions[owner].x);
        z = -lbl_802D3D80.marks[slot].across.z;
        lbl_802D3D80.marks[slot].across.z = lbl_802D3D80.marks[slot].across.x;
        lbl_802D3D80.marks[slot].across.x = z;
        PSVECScale(&lbl_802D3D80.marks[slot].along, &lbl_802D3D80.marks[slot].along,
                   lbl_802D3D80.positions[owner].y);
        lbl_802D3D80.marks[slot].along.y = lbl_803CB82C;
        lbl_802D3D80.marks[slot].unk_0x24 = 0xFF;
        lbl_802D3D80.marks[slot].unk_0x26 = flag;
        slot = (slot + 1) % GAP80039AA8_NUM_MARKS;
        lbl_802D3D80.countA00 = slot;
        lbl_802D3D80.countA02 =
            (lbl_802D3D80.countA02 + (lbl_802D3D80.countA00 == lbl_802D3D80.countA02)) % GAP80039AA8_NUM_MARKS;
    }
}

// .text:0x8003A688 size:0x28
void fn_8003A688(s32 index, f32 x, f32 y) {
    f32 half = 0.5f;
    lbl_802D3D80.positions[index].x = x * half;
    lbl_802D3D80.positions[index].y = y * half;
}

// .text:0x8003A6B0 size:0x198
// Sets the mark texture of owner `index` from a texture archive entry (with its palette in TLUT
// `index` when it has one, and the entry's wrap, filter and LOD settings) and its mark size
// (x, y halved, as fn_8003A688).
void fn_8003A6B0(s32 index, Gap80039AA8TexEntry* tex, f32 x, f32 y) {
    if (tex->tlut != NULL) {
        lbl_802D3D80.flags[index] = 2;
        GXInitTexObjCI(&lbl_802D3D80.texObjs[index], tex->image, tex->width, tex->height, tex->format, tex->wrapS,
                       tex->wrapT, 0, index);
        GXInitTlutObj(&lbl_802D3D80.tlutObjs[index], tex->tlut, tex->tlutFormat, tex->tlutEntries);
    } else {
        lbl_802D3D80.flags[index] = 1;
        GXInitTexObj(&lbl_802D3D80.texObjs[index], tex->image, tex->width, tex->height, tex->format, tex->wrapS,
                     tex->wrapT, 0);
    }
    GXInitTexObjLOD(&lbl_802D3D80.texObjs[index], tex->minFilter, tex->magFilter, tex->minLod, tex->maxLod,
                    tex->lodBias, 0, 0, 0);
    fn_8003A688(index, x, y);
}

// .text:0x8003A848 size:0x14
void fn_8003A848(u8 a, u8 b, u8 c) {
    lbl_803CB828[0] = a;
    lbl_803CB828[1] = b;
    lbl_803CB828[2] = c;
}

// .text:0x8003A85C size:0x44
void fn_8003A85C(u8 mode) {
    lbl_802D3D80.mode = mode;
    lbl_802D3D80.countA00 = 0;
    lbl_802D3D80.countA02 = 0;
    memset(lbl_802D3D80.flags, 0, 13);
}

// .text:0x8003A8A0 size:0x3F0
/* Bytes per vertex component of a GX component type (u8 / s8, u16 / s16, f32). */
static inline u8 componentSize(u8 type) {
    switch (type) {
    case 0:
    case 1:
        return 1;
    case 2:
    case 3:
        return 2;
    case 4:
        return 4;
    }
    return 0;
}

// Draws a display object with only positions and texture coordinates (the shadow / flat
// passes): loads camera * world as the position matrix, sets the vertex arrays and one
// texture coordinate generator per channel, then runs the display state list (texture,
// vertex description, callback) and calls each state's display list.
void fn_8003A8A0(Gap80039AA8DisplayObj* obj, Gap80039AA8Mtx camera, s32 skinned) {
    Gap80039AA8VtxDesc list[26];
    Gap80039AA8Mtx matrix;
    Gap80039AA8DisplayState* state;
    s32 attr; /* FAKEMATCH: function scope puts it in r31 and the channel counter in r28 */
    s32 i;
    s32 channel;

    PSMTXConcat(camera, obj->worldMatrix, matrix);
    GXLoadPosMtxImm(matrix, 0);
    GXSetCurrentMtx(0);
    GXSetArray(9, obj->positionData->positionArray,
               obj->positionData->compCount * componentSize(obj->positionData->quantizeInfo >> 4));
    GXSetVtxAttrFmt(0, 9, 1, obj->positionData->quantizeInfo >> 4, obj->positionData->quantizeInfo & 0xF);
    if (obj->textureData != NULL) {
        for (channel = 0; channel < obj->numTextureChannels; channel++) {
            Gap80039AA8TexCoordHeader* texCoords = &obj->textureData[channel];
            u8 size = componentSize(texCoords->quantizeInfo >> 4);

            attr = channel + 13;

            GXSetArray(attr, texCoords->texCoordArray, texCoords->compCount * size);
            GXSetVtxAttrFmt(0, attr, 1, obj->textureData[channel].quantizeInfo >> 4,
                            obj->textureData[channel].quantizeInfo & 0xF);
            GXSetTexCoordGen2(channel, 1, channel + 4, 60, 0, 125);
        }
        GXSetNumTexGens(obj->numTextureChannels);
    } else {
        GXSetNumTexGens(0);
    }
    state = obj->displayData->states;
    for (i = 0; i < obj->displayData->numStates; i++) {
        switch (state->id) {
        case GAP80039AA8_STATE_TEXTURE: {
            s32 texChannel = (state->setting >> 13) & 7;
            Gap80039AA8TexArchive* palette = obj->textureData[texChannel].palette;

            SetDisplayStateTexture(&palette->textures[palette->textures[state->setting & 0x1FFF].unk_0x1C],
                                   texChannel, texChannel);
            break;
        }
        case GAP80039AA8_STATE_VTX_DESC: {
            s32 count;
            s32 shift;
            s32 attr;
            u32 type;

            GXClearVtxDesc();
            count = 0;
            type = state->setting & 3;
            if (type != 0) {
                list[0].attr = 0;
                list[0].type = type;
                count = 1;
            }
            attr = 9;
            for (shift = 2; shift < 26; shift += 2) {
                type = (state->setting >> shift) & 3;
                if (type != 0) {
                    list[count].attr = attr;
                    list[count].type = type;
                    count++;
                }
                attr++;
            }
            type = (state->setting >> 26) & 3;
            if (type != 0) {
                list[count].attr = attr;
                list[count].type = type;
                count++;
            }
            list[count].attr = 0xFF;
            GXSetVtxDescv(list);
            break;
        }
        case GAP80039AA8_STATE_CALLBACK:
            if (lbl_803CBCA8 != NULL) {
                lbl_803CBCA8();
            }
            break;
        /* FAKEMATCH: the empty case gives the target's compare tree (pivot on 3). */
        case GAP80039AA8_STATE_MTX_LOAD:
            break;
        }
        if (state->primitiveList != NULL) {
            GXCallDisplayList(state->primitiveList, state->listSize);
        }
        state++;
    }
}

// .text:0x8003AC90 size:0xF4
// Sets up untextured drawing in one flat grey (level lbl_803CBCB4, opaque): one colour channel
// with lighting off and one TEV stage that passes the rasterised colour and alpha through.
void fn_8003AC90(void) {
    Gap80039AA8Color color;

    color.a = 0xFF;
    color.b = lbl_803CBCB4;
    color.g = lbl_803CBCB4;
    color.r = lbl_803CBCB4;
    GXSetChanMatColor(4, color);
    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0xFF, 0xFF, 4);
    GXSetTevColorIn(0, 10, 15, 15, 15);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn(0, 5, 7, 7, 7);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
}

// .text:0x8003AD84 size:0xD0
// Builds the shared colour-indexed texture object (CI4, 16-colour palette lbl_800F7AC0, TLUT
// slot 0) from a texture description, with its filter and LOD settings.
void fn_8003AD84(Gap80039AA8TexDesc* desc) {
    GXInitTexObjCI(&lbl_803C50B0, desc->image, desc->width, desc->height, 8, desc->wrapS, desc->wrapT, 0, 0);
    GXInitTlutObj(&lbl_803C50DC, lbl_800F7AC0, 0, 16);
    GXInitTexObjLOD(&lbl_803C50B0, desc->minFilter, desc->magFilter, desc->minLod, desc->maxLod, desc->lodBias, 0, 0,
                    0);
    lbl_803CBCAC = 1;
}
