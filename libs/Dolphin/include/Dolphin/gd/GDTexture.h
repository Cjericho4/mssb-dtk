#ifndef __DOLPHIN_GD_GDTEXTURE_H_
#define __DOLPHIN_GD_GDTEXTURE_H_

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

#endif // !__DOLPHIN_GD_GDTEXTURE_H_
