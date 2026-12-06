#ifndef __GAME_gap_6D4A0_H_
#define __GAME_gap_6D4A0_H_

#include "mssbTypes.h"
#include "game/UnknownHomes_Game.h"
#include "static/UnknownHomes_Static.h"
#include "UnknownHeaders.h"

typedef struct {
    u8 _pad0[0x18];             // 0x00
    f32 catchChanceMultiplier;  // 0x18: challenge catch-error multiplier (fn_3_26664)
    u8 _pad1C[0xC];             // 0x1C
    f32 unk_28;                 // 0x28
    u8 _pad1[0x4];  // 0x2C
} Struct_5FC4;      // 0x30 bytes

extern CharacterStats lbl_8034E9A0[NUM_CHOOSABLE_CHARACTERS];
extern Struct_5FC4 lbl_3_data_5FC4;

void fn_3_6D4A0(void);
s32 fn_3_6D564(s32 team, s32 slot, s32 delta);
s32 fn_3_6D658(s32 team, s32 character, s32 teammate);

#endif // !__GAME_gap_6D4A0_H_
