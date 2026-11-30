#define __GDCurrentDL lbl_803CC0F0
#define overflowcb lbl_803CC0F4
#define GDInitGDLObj fn_800A1A70
#define GDPadCurr32 fn_800A1A88
#define GDOverflowed fn_800A1B80
#define GDSetBlendMode fn_800A1BB0
#define GDSetAlphaCompare fn_800A1E3C
#define GDSetTexLookupMode fn_800A1F40
#define GDSetTexImgAttr fn_800A2194
#define GDSetTexImgPtr fn_800A2294
#define GDSetTexTlut fn_800A237C
#define GDSetTexCoordScale2 fn_800A246C
#define GDLoadTlut fn_800A26FC
#include "Dolphin/gd.h"
#include "Dolphin/os.h"
#include "Dolphin/OS/OSCache.h"

// 0x800A1A70-0x800A2B5C: the Dolphin SDK GD (display-list) library as linked into
// the game: GDBase plus the BP-register writers used by Unknown/sprt.c
// (docs/splits.md, 2026-11-21). The names above map the SDK's onto this binary's symbols.

/* GX filter / wrap to hardware encoding, and the BP register ids of each texture map. */
__declspec(section ".data") u8 lbl_8010F158[8] = {0, 4, 1, 5, 2, 6, 0, 0};
u8 lbl_803CBA98[8] = {0x80, 0x81, 0x82, 0x83, 0xA0, 0xA1, 0xA2, 0xA3};
u8 lbl_803CBAA0[8] = {0x84, 0x85, 0x86, 0x87, 0xA4, 0xA5, 0xA6, 0xA7};
u8 lbl_803CBAA8[8] = {0x88, 0x89, 0x8A, 0x8B, 0xA8, 0xA9, 0xAA, 0xAB};
u8 lbl_803CBAB0[8] = {0x94, 0x95, 0x96, 0x97, 0xB4, 0xB5, 0xB6, 0xB7};
u8 lbl_803CBAB8[8] = {0x98, 0x99, 0x9A, 0x9B, 0xB8, 0xB9, 0xBA, 0xBB};

GDCurrentDL* __GDCurrentDL;
GDOverflowCallback overflowcb;

#define SET_REG_FIELD(reg, size, shift, val) \
    ((reg) = ((u32)(reg) & ~(((1 << (size)) - 1) << (shift))) | ((u32)(val) << (shift)))

static inline void GDWriteBPCmd(u32 cmd) {
    __GDCheckOverflowed(1);
    __GDWriteU8(0x61);
    __GDCheckOverflowed(4);
    __GDWriteU32(cmd);
}

void GDInitGDLObj(GDCurrentDL* obj, u8* start, s32 len) {
    obj->begin = start;
    obj->pDisplayListData = start;
    obj->end = start + len;
    obj->length = len;
}

void GDPadCurr32(void) {
    u32 i = (u32)__GDCurrentDL->pDisplayListData & 31;

    if (i) {
        for (; i < 32; i++) {
            __GDWrite(0);
        }
    }
}

#pragma dont_inline on
void GDOverflowed(void) {
    if (overflowcb) {
        (*overflowcb)();
    }
}
#pragma dont_inline reset

void GDSetBlendMode(s32 type, u32 src, u32 dst, u32 op) {
    GDWriteBPCmd(0xFE00FFE3);
    GDWriteBPCmd(((type == 1 || type == 3) | ((type == 2) << 1) | (dst << 5) | (src << 8) | ((type == 3) << 11) | (op << 12)) | 0x41000000);
}

void GDSetAlphaCompare(u32 comp0, u32 ref0, u32 op, u32 comp1, u32 ref1) {
    GDWriteBPCmd(((u8)ref1 << 8) | (u8)ref0 | (comp0 << 16) | (comp1 << 19) | (op << 22) | 0xF3000000);
}

void GDSetTexLookupMode(s32 id, u32 wrapS, u32 wrapT, u32 minFilt, u32 magFilt, f32 minLod, f32 maxLod, f32 lodBias,
                        u8 biasClamp, u8 edgeLod, u32 maxAniso) {
    u32 reg = (lbl_803CBA98[id] << 24) |
              (((u8)biasClamp << 21) |
               ((maxAniso << 19) |
                (((u8)(32.0f * lodBias) << 9) |
                 (((edgeLod == 0) << 8) | ((lbl_8010F158[minFilt] << 5) | (((magFilt == 1) << 4) | (wrapS | (wrapT << 2))))))));

    GDWriteBPCmd(reg);
    GDWriteBPCmd((lbl_803CBAA0[id] << 24) | ((u8)(16.0f * maxLod) << 8) | (u8)(16.0f * minLod));
}

void GDSetTexImgAttr(s32 id, u16 width, u16 height, u32 format) {
    u32 reg = (lbl_803CBAA8[id] << 24) | ((format << 20) | ((width - 1) | ((height - 1) << 10)));

    GDWriteBPCmd(reg);
}

void GDSetTexImgPtr(s32 id, u32 imagePtr) {
    u32 reg = ((imagePtr - 0x80000000) >> 5) | (lbl_803CBAB0[id] << 24);

    GDWriteBPCmd(reg);
}

void GDSetTexTlut(s32 id, u32 tmemAddr, u32 format) {
    u32 reg = (lbl_803CBAB8[id] << 24) | (((tmemAddr - 0x80000) >> 9) | (format << 10));

    GDWriteBPCmd(reg);
}

void GDSetTexCoordScale2(s32 coord, u32 sSize, u32 sBias, u32 sWrap, u32 tSize, u32 tBias, u32 tWrap) {
    GDWriteBPCmd(0xFE03FFFF);
    GDWriteBPCmd(((0x30 + coord * 2) << 24) | (((u8)sWrap << 17) | (((u16)sSize - 1) | ((u8)sBias << 16))));
    GDWriteBPCmd(((0x31 + coord * 2) << 24) | (((u8)tWrap << 17) | (((u16)tSize - 1) | ((u8)tBias << 16))));
}

void GDLoadTlut(u32 tlutPtr, u32 tmemAddr, u32 count) {
    GDWriteBPCmd(0xFEFFFF00);
    GDWriteBPCmd(0x0F000000);
    GDWriteBPCmd(0x64000000 | ((tlutPtr - 0x80000000) >> 5));
    GDWriteBPCmd(0x65000000 | ((tmemAddr - 0x80000) >> 9) | (count << 10));
    GDWriteBPCmd(0xFEFFFF00);
    GDWriteBPCmd(0x0F000000);
}
