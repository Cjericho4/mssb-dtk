#ifndef __UNKNOWN_gap_80039AA8_H_
#define __UNKNOWN_gap_80039AA8_H_

#include "mssbTypes.h"
typedef struct Gap80039AA8Position { f32 x, y; } Gap80039AA8Position;
typedef struct Gap80039AA8TexObj { u32 words[8]; } Gap80039AA8TexObj;   /* GXTexObj */
typedef struct Gap80039AA8TlutObj { u32 words[3]; } Gap80039AA8TlutObj; /* GXTlutObj */
typedef struct Gap80039AA8Vec { f32 x, y, z; } Gap80039AA8Vec; /* Vec */
/* One ground mark (a quad on the field): centre and two edge vectors. */
typedef struct Gap80039AA8Mark {
    /* 0x00 */ Gap80039AA8Vec pos;
    /* 0x0C */ Gap80039AA8Vec along; /* facing direction scaled by the owner's positions[].y */
    /* 0x18 */ Gap80039AA8Vec across; /* perpendicular, scaled by the owner's positions[].x */
    /* 0x24 */ u8 unk_0x24; /* 0xFF when added */
    /* 0x25 */ u8 owner;    /* index into State.positions */
    /* 0x26 */ u8 unk_0x26; /* caller's flag */
    u8 _pad27;
} Gap80039AA8Mark;
STATIC_ASSERT(sizeof(Gap80039AA8Mark) == 0x28);
#define GAP80039AA8_NUM_MARKS 64
typedef struct Gap80039AA8State {
    /* 0x000 */ Gap80039AA8Mark marks[GAP80039AA8_NUM_MARKS]; /* ring buffer */
    /* 0xA00 */ u16 countA00; /* next mark to write */
    /* 0xA02 */ u16 countA02; /* oldest mark */
    u8 _padA04[0x80];
    /* 0xA84 */ Gap80039AA8TexObj texObjs[13];   /* mark texture of each owner */
    /* 0xC24 */ Gap80039AA8TlutObj tlutObjs[13]; /* and its palette, when flags[] is 2 */
    u8 flags[13]; /* 0xCC0: 0 = no texture, 1 = direct colour, 2 = colour-indexed */
    u8 _padCCD[3];
    Gap80039AA8Position positions[4]; /* 0xCD0 */
    u8 _padCF0[0x48];
    u8 mode; /* 0xD38 */
} Gap80039AA8State;
extern Gap80039AA8State lbl_802D3D80;
void fn_800B0A5C_insertQueue(void (*callback)(void), s32 priority);
typedef struct Gap80039AA8Texture Gap80039AA8Texture;
extern Gap80039AA8Texture lbl_8023DD80;
typedef struct Gap80039AA8Table {
    /* 0x0 */ Gap80039AA8Texture* image;
    u8 _pad4[0x4];
    /* 0x8 */ u16 height;
    /* 0xA */ u16 width;
    u8 _padC[0x14];
} Gap80039AA8Table;
extern Gap80039AA8Table lbl_800F7A40;
extern Gap80039AA8Table lbl_800F7AE0; /* shadow pass: the captured frame as a texture */
extern u8 lbl_803CB828[3];
extern f32 lbl_803CB82C; /* height given to a mark's `along` vector (-0.001) */
typedef struct Gap80039AA8Screen {
    /* 0x0 */ f32 unk0;
    u8 _pad4[0x4];
    /* 0x8 */ f32 unk8;
    /* 0xC */ f32 unkC;
    /* 0x10 */ u16 unk10;
    /* 0x12 */ u16 unk12;
    /* 0x14 */ u16 unk14;
    u8 _pad16;
    /* 0x17 */ u8 unk17;
    u8 _pad18[2];
    /* 0x1A */ u8 unk1A;
    /* 0x1B */ u8 unk1B;
    /* 0x1C */ u8 unk1C;
    /* 0x1D */ u8 unk1D;
    u8 _pad1E[2];
} Gap80039AA8Screen;
extern Gap80039AA8Screen lbl_803C5090;

extern s32 lbl_803CBCA8;
extern s32 lbl_803CBCB0;

Gap80039AA8Texture* GetUITexture(void);
Gap80039AA8Table* fn_80039AB4(void);
void fn_80039AC0(void);
typedef struct Gap80039AA8RenderMode {
    u8 _pad0[0x18]; u16 width, height;
    u8 _pad1C[9]; u8 flags;
} Gap80039AA8RenderMode;
void fn_80039FF8(Gap80039AA8RenderMode* mode);
void fn_8003A090(void);
void fn_8003A144(void);
typedef struct Gap80039AA8Saved {
    u8 _pad0[8];
    /* 0x08 */ Gap80039AA8Screen screen; /* copy of lbl_803C5090 */
} Gap80039AA8Saved; /* 0x28 */
extern Gap80039AA8Saved lbl_800F7A60[];
extern u8 lbl_803CBBC0; /* index of the entry in use */
void fn_800A7D4C(s32 kind, void* record);
void fn_8003A1D0(void);
void fn_8003A2C0(void);
void fn_8003A2EC(void);
typedef f32 Gap80039AA8Mtx[3][4]; /* Mtx */
void fn_8003A37C(Gap80039AA8Mtx texMtx, s32* tevStage, s32* texCoord, s32* texMap, u8* numTevStages, u8* numTexGens);
void fn_8003A4C8(void);
s32 fn_8003A538(void);
void fn_8003A540(s32 value);
void fn_8003A548(s32 value);
f32 PSVECNormalize(Gap80039AA8Vec* src, Gap80039AA8Vec* dst);
void PSVECScale(Gap80039AA8Vec* src, Gap80039AA8Vec* dst, f32 scale);
void fn_8003A550(s32 owner, Gap80039AA8Vec* pos, Gap80039AA8Vec* dir, s32 flag);
void fn_8003A688(s32 index, f32 x, f32 y);
/* One texture of a converted texture archive (Gap80032038TexEntry in gap_80032038.h). */
typedef struct Gap80039AA8TexEntry {
    /* 0x00 */ void* image;
    /* 0x04 */ void* tlut; /* NULL for a direct-colour texture */
    /* 0x08 */ u16 height;
    /* 0x0A */ u16 width;
    /* 0x0C */ u8 wrapS;
    /* 0x0D */ u8 wrapT;
    /* 0x0E */ u8 minFilter;
    /* 0x0F */ u8 magFilter;
    /* 0x10 */ f32 lodBias;
    u8 _pad14;
    /* 0x15 */ u8 minLod;
    /* 0x16 */ u8 maxLod;
    /* 0x17 */ u8 format;
    /* 0x18 */ u16 tlutEntries;
    /* 0x1A */ u8 tlutFormat;
    u8 _pad1B[5];
} Gap80039AA8TexEntry;
STATIC_ASSERT(sizeof(Gap80039AA8TexEntry) == 0x20);
void fn_8003A6B0(s32 index, Gap80039AA8TexEntry* tex, f32 x, f32 y);
void fn_8003A848(u8 a, u8 b, u8 c);
void fn_8003A85C(u8 mode);
void fn_8003A8A0(void);
typedef struct Gap80039AA8Color { u8 r, g, b, a; } Gap80039AA8Color; /* GXColor */
extern u8 lbl_803CBCB4; /* grey level used for the flat material colour */
void GXSetChanMatColor(s32 channel, Gap80039AA8Color color);
void GXSetNumChans(u8 count);
void GXSetChanCtrl(s32 channel, u8 enable, s32 ambSrc, s32 matSrc, u32 lightMask, s32 diffuseFn, s32 attnFn);
void GXSetNumTevStages(u8 count);
void GXSetTevOrder(s32 stage, s32 coord, s32 map, s32 color);
void GXSetTevColorIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
void GXSetTevColorOp(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 outReg);
void GXSetTevAlphaIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
void GXSetTevAlphaOp(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 outReg);
void fn_8003AC90(void);
/* Colour-indexed texture description read by fn_8003AD84. */
typedef struct Gap80039AA8TexDesc {
    u8 _pad0[4];
    /* 0x04 */ void* image;
    u8 _pad8[4];
    /* 0x0C */ u16 height;
    /* 0x0E */ u16 width;
    /* 0x10 */ u8 wrapS;
    /* 0x11 */ u8 wrapT;
    /* 0x12 */ u8 minFilter;
    /* 0x13 */ u8 magFilter;
    /* 0x14 */ f32 lodBias;
    u8 _pad18;
    /* 0x19 */ u8 minLod;
    /* 0x1A */ u8 maxLod;
} Gap80039AA8TexDesc;
extern Gap80039AA8TexObj lbl_803C50B0;
extern Gap80039AA8TlutObj lbl_803C50DC;
extern u16 lbl_800F7AC0[16]; /* 16-colour palette */
extern u8 lbl_803CBCAC;      /* set once the texture object is built */
void GXInitTexObjCI(Gap80039AA8TexObj* obj, void* image, u16 width, u16 height, s32 format, s32 wrapS, s32 wrapT,
                    u8 mipmap, u32 tlutName);
void GXInitTlutObj(Gap80039AA8TlutObj* obj, void* lut, s32 format, u16 entries);
void GXInitTexObj(Gap80039AA8TexObj* obj, void* image, u16 width, u16 height, s32 format, s32 wrapS, s32 wrapT,
                  u8 mipmap);
void GXInitTexObjLOD(Gap80039AA8TexObj* obj, s32 minFilter, s32 magFilter, f32 minLod, f32 maxLod, f32 lodBias,
                     u8 biasClamp, u8 edgeLod, s32 maxAniso);
void fn_8003AD84(Gap80039AA8TexDesc* desc);

u8* memset(u8* memory, s32 value, u32 size);
u8 GetDrawShadows(void);
void GXSetTexCopySrc(u16 left, u16 top, u16 width, u16 height);
void GXSetTexCopyDst(u16 width, u16 height, s32 format, u8 mipmap);
void GXCopyTex(Gap80039AA8Texture* dest, BOOL clear);
void GXPixModeSync(void);
void fn_800BEB3C(void);
void fn_800BD1E8(void (*callback)(Gap80039AA8Mtx texMtx, s32* tevStage, s32* texCoord, s32* texMap, u8* numTevStages,
                                  u8* numTexGens));
void SetDisplayStateTexture(Gap80039AA8Table* tex, s32 texMap, s32 tlutName);
void GXSetTexCoordGen2(s32 coord, s32 genType, s32 srcParam, u32 mtx, u8 normalize, u32 postMtx);
void GXLoadTexMtxImm(Gap80039AA8Mtx mtx, u32 id, s32 type);
typedef struct Gap80039AA8Thread Gap80039AA8Thread;
Gap80039AA8Thread* OSGetCurrentThread(void);
Gap80039AA8Thread* GXGetCurrentGXThread(void);

#endif // !__UNKNOWN_gap_80039AA8_H_
