#ifndef C3_FRUSTUM_H
#define C3_FRUSTUM_H

#include "Dolphin/mtx.h"

typedef struct C3Frustum {
    Vec corners[8];
    Mtx44 projection;
    f32 nearZ, farZ;
} C3Frustum;
STATIC_ASSERT(sizeof(C3Frustum) == 0xA8);

void fn_800B806C(s32 index, f32 top, f32 bottom, f32 left, f32 right, f32 nearZ, f32 farZ, f32 scale);

#endif
