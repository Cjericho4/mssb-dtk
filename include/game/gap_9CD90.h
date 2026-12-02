#ifndef __GAME_gap_9CD90_H_
#define __GAME_gap_9CD90_H_

#include "mssbTypes.h"
#include "game/UnknownHomes_Game.h"
#include "static/UnknownHomes_Static.h"
#include "UnknownHeaders.h"

typedef struct {
    s16 unk0;           /* 0x00 */
    s16 basesOccupied;  /* 0x02: runner bitmask, e.g. 0x1011 */
    s16 unk4;           /* 0x04 */
    s16 runnerOnBase[4]; /* 0x06: -1 when base is empty */
    s16 unk_0xE;        /* 0x0E: frame count compared with a fielder's catch + throw-home frames */
    u8 unk10;         /* 0x10 */
    u8 unk11;           /* 0x11 */
    u8 unk12;           /* 0x12 */
    u8 unk13;           /* 0x13 */
    u8 unk14;           /* 0x14: set to 10 in rep_13B8.c on a high hit that lands far out */
    u8 unk15;           /* 0x15: cleared by fn_3_8A350 */
    u8 _pad16[0x20 - 0x16];
} RunningLogicStruct;
STATIC_ASSERT(sizeof(RunningLogicStruct) == 0x20);

extern RunningLogicStruct g_RunningLogic;

void fn_3_9CD90(void);
void fn_3_9CE78(void);
void fn_3_9D140(void);
BOOL fn_3_9D374(void);
void fn_3_9D550(void);
void fn_3_9D594(void);
void fn_3_9D600(void);
void fn_3_9D6A4(void);
void fn_3_9DB5C(void);
void fn_3_9DBE4(void);
void fn_3_9DC18(u8* arr, u32 count, s32 arg2);
void fn_3_9E078(s32* order, s32 count, s32 gameRandom);
s32 fn_3_9E368(s32* weights, s32 count);
s32 fn_3_9E5A0(u8* weights, s32 count);
void fn_3_9E7D4(s32 arg0);
BOOL fn_3_9E834(void);
BOOL fn_3_9EA1C(s32 team);

#endif // !__GAME_gap_9CD90_H_
