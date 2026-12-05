#ifndef __GAME_rep_37A8_H_
#define __GAME_rep_37A8_H_

#include "mssbTypes.h"
#include "game/UnknownHomes_Game.h"

void fn_3_141C44(void);
void fn_3_141C8C(s32 arg0, s32* stage, s32* coord, s32* map, u8* numTexGens, u8* numStages);
void fn_3_141F30(void);
s32 fn_3_142030(s32 x, s32 y, s32 width);
void fn_3_142088(void);
void fn_3_14225C(void);
void fn_3_142284(void);
s32 fn_3_142570(s8 player);
u8 fn_3_1428F0(s8 player, u8 force);
void fn_3_142C18(void);
void fn_3_142CA8(void);
void fn_3_142DB4(s32 idx);
void fn_3_1430D0(s32 index, s32 player);
void fn_3_143358(s32 slotIdx);
void fn_3_143714(void);
s32 fn_3_143770(MinigameProgressItem* item);
void fn_3_1439EC(s32 idx);
void fn_3_143FAC(s32 arg0);
void fn_3_14402C(s32 idx);
void fn_3_14423C(void);
void fn_3_14443C(void);
void fn_3_14471C(s32 player);
void fn_3_144ADC(s32 i);
void fn_3_144CB8(void);
void fn_3_1453BC(s32 idx);
void fn_3_145AD0(s32 idx);
void fn_3_145B98(void);
void fn_3_145EB8(void);
void fn_3_145FF4(void);
void fn_3_1461A4(void);
void fn_3_146408(void);
void fn_3_146928(void);
void fn_3_1469CC(void);
void fn_3_146A90(void);
void fn_800B993C(void);
/* Owning header (Unknown/gap_800B993C.h) declares the parameter as s32; it stores a TEV stage setup callback. */
void fn_800B9948(void (*callback)(s32 arg0, s32* stage, s32* coord, s32* map, u8* numTexGens, u8* numStages));

extern u8 lbl_3_bss_B7C1;


#endif // !__GAME_rep_37A8_H_
