#ifndef __GAME_rep_140_H_
#define __GAME_rep_140_H_

#include "mssbTypes.h"

f32 fn_3_14A4(f32* xs, f32* ys, f32* ds, s32 n, f32 x);
void fn_3_155C(f32* times, f32* values, f32* curve, s32 count);
struct _VecXZ;
void fn_3_19B0(struct _VecXZ* out, f32* valuesX, f32* valuesZ, f32* times, f32* curvesX, f32* curvesZ, s32 count, f32 time);
void fn_3_1B24(f32* valuesX, f32* valuesZ, f32* times, f32* curvesX, f32* curvesZ, s32 count);
struct _VecXZ;
void running_roundBasePosition(struct _VecXZ* out, struct _VecXZ* points, s32 count, f32 t);
struct Vec;
void fn_3_28E4(struct Vec* out, struct Vec* points, s32 count, f32 t);
struct Gap8002244CObj;
void fn_3_2D6C(struct Vec* out, struct Gap8002244CObj* points, s32 sampleCount);
void fn_3_310C(struct Vec* out, struct Vec* points, s32 count, s32 sampleCount);

#endif // !__GAME_rep_140_H_
