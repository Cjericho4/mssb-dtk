#ifndef __GAME_rep_1F58_H_
#define __GAME_rep_1F58_H_

#include "mssbTypes.h"
#include "Dolphin/gx.h"

void fn_3_C0854(void);
struct RepC095CEntry;
void fn_3_C095C(struct RepC095CEntry* entry);
void fn_3_C0AD8(void);
void fn_3_C0C4C(s32 idx);
void fn_3_C0CE8(f32 arg0, f32 arg1, f32 arg2, u8 arg3);
void fn_3_C0D10(s32 slot, u8 red, u8 green, u8 blue, u8 alpha);
void fn_3_C0DD8(s32 arg0, GXTevStageID* stage, GXTexCoordID* coord, GXTexMapID* map, u8* arg4, u8* arg5);
void fn_3_C0F8C(void);
void fn_3_C1004(void);
void fn_3_C11CC(s32 arg0, s32 arg1);
void fn_3_C1344(s32 actor, f32 chargeUp, f32 chargeDown, BOOL full);
void fn_3_C1770(s32 actor);

#endif // !__GAME_rep_1F58_H_
