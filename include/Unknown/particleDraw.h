#ifndef MSSB_UNKNOWN_PARTICLEDRAW_H
#define MSSB_UNKNOWN_PARTICLEDRAW_H

#include "Unknown/particlePool.h"

extern f32 lbl_8017FF78[3][4];
extern Gap80032038Vec lbl_80180010[4];
void PSMTXMultVec(f32 m[3][4], Gap80032038Vec* src, Gap80032038Vec* dst);
void GXSetZMode(u8 compare, s32 function, u8 update);
void GXSetBlendMode(s32 mode, s32 source, s32 dest, s32 logic);

/* One texture of a converted texture archive (convertTextureHeader; Gap8000F8F4TexEntry in
   gap_8000F8F4.h is the same record). */
typedef struct Gap80032038TexEntry {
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
    u8 _pad1B;
    /* 0x1C */ u16 link; /* index of the entry that holds this slot's image */
    u8 _pad1E[2];
} Gap80032038TexEntry;
STATIC_ASSERT(sizeof(Gap80032038TexEntry) == 0x20);
typedef struct Gap80032038Textures {
    u8 _pad0[4];
    /* 0x4 */ Gap80032038TexEntry entries[1];
} Gap80032038Textures;
typedef struct Gap80032038TexObj { u32 words[8]; } Gap80032038TexObj;   /* GXTexObj */
typedef struct Gap80032038TlutObj { u32 words[3]; } Gap80032038TlutObj; /* GXTlutObj */
void GXSetTevOrder(s32 stage, s32 coord, s32 map, s32 color);
void GXInitTexObj(Gap80032038TexObj* obj, void* image, u16 width, u16 height, s32 format, s32 wrapS, s32 wrapT, u8 mipmap);
void GXInitTexObjCI(Gap80032038TexObj* obj, void* image, u16 width, u16 height, s32 format, s32 wrapS, s32 wrapT,
                    u8 mipmap, u32 tlutName);
void GXInitTlutObj(Gap80032038TlutObj* obj, void* lut, s32 format, u16 entries);
void GXLoadTlut(Gap80032038TlutObj* obj, u32 tlutName);
void GXInitTexObjLOD(Gap80032038TexObj* obj, s32 minFilter, s32 magFilter, f32 minLod, f32 maxLod, f32 lodBias,
                     u8 biasClamp, u8 edgeLod, s32 maxAniso);
void GXLoadTexObj(Gap80032038TexObj* obj, s32 map);
void fn_80033B58(Gap80032038Textures* textures, s32 index, s32 wrapS, s32 wrapT);
typedef struct Gap80032038TexCoord { u16 s, t; } Gap80032038TexCoord;
extern Gap80032038TexCoord lbl_800F7860[7]; /* quad corner texture coordinates, 0 or 1 */
typedef union Gap80032038WGPipe { /* PPCWGPipe */
    f32 f32;
    u32 u32;
} Gap80032038WGPipe;
#define GAP80032038_WGPIPE (*(volatile Gap80032038WGPipe*)0xCC008000) /* GXWGFifo */
void GXBegin(s32 primitive, s32 format, u16 count);

/* GXPosition3f32 */
static inline void writePosition(f32 x, f32 y, f32 z) {
    GAP80032038_WGPIPE.f32 = x;
    GAP80032038_WGPIPE.f32 = y;
    GAP80032038_WGPIPE.f32 = z;
}

/* GXTexCoord2f32 */
static inline void writeTexCoord(f32 s, f32 t) {
    GAP80032038_WGPIPE.f32 = s;
    GAP80032038_WGPIPE.f32 = t;
}

static inline void bindParticleTexture(Gap80032038Textures* textures, s32 index, s32 wrapS, s32 wrapT) {
#include "Unknown/bindParticleTexture.inc"
}

static inline void drawParticleQuad(Gap80032038Chain* particle, Gap80032038Textures* textures) {
    s32 i;

    bindParticleTexture(textures, particle->texture, 0, 0);
#include "Unknown/drawParticleQuad.inc"
}

static inline void buildParticleQuad(f32 width, f32 height) {
#include "Unknown/buildParticleQuad.inc"
}

#endif
