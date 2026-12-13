#ifndef __UNKNOWN_FILE_0X800A1A70_H_
#define __UNKNOWN_FILE_0X800A1A70_H_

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

void GDSetBlendMode(s32 type, u32 src, u32 dst, u32 op);
void GDSetAlphaCompare(u32 comp0, u8 ref0, u32 op, u32 comp1, u8 ref1);
void GDSetTexLookupMode(s32 id, u32 wrapS, u32 wrapT, u32 minFilt, u32 magFilt, f32 minLod, f32 maxLod, f32 lodBias,
                        u8 biasClamp, u8 edgeLod, u32 maxAniso);
void GDSetTexImgAttr(s32 id, u16 width, u16 height, u32 format);
void GDSetTexImgPtr(s32 id, u32 imagePtr);
void GDSetTexTlut(s32 id, u32 tmemAddr, u32 format);
void GDSetTexCoordScale2(s32 coord, u16 sSize, u8 sBias, u8 sWrap, u16 tSize, u8 tBias, u8 tWrap);
void GDLoadTlut(u32 tlutPtr, u32 tmemAddr, u32 count);

#endif // !__UNKNOWN_FILE_0X800A1A70_H_
