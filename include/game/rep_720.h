#ifndef __GAME_rep_720_H_
#define __GAME_rep_720_H_

#include "mssbTypes.h"
#include "game/UnknownHomes_Game.h"
#include "game/rep_1838.h"
#include "static/UnknownHomes_Static.h"



struct CameraView;
void fn_3_14BB4(struct CameraView* view);
void fn_3_14E1C(void);
void fn_3_14E50(void);
void fn_3_14E84(void);
void fn_3_14EC0(void);
void fn_3_14EE8(void);
void fn_3_14F24(void);
void fn_3_14F68(void);
void fn_3_14FC8(void);
void fn_3_15004(void);
void fn_3_150C0(void);
void fn_3_15144(s32 arg0);
void fn_3_15220(s32 arg0);
void fn_3_1527C(s32 arg0);
void fn_3_152E8(s32 arg0);
void fn_3_1537C(s32 arg0);
void fn_3_153F0(s32 arg0);
void fn_3_15458(s32 arg0);
void fn_3_154C4(s32 arg);
void fn_3_15524(void);
void fn_3_15A98(void);
void fn_3_15D28(void);
void fn_3_15D64(void);
void fn_3_15D7C(u8 value);
void fn_3_15D90(void);
void fn_3_15F18(void);
void fn_3_15F38(void);
void fn_3_15F74(void);
void fn_3_15F94(void);
void fn_3_15FD0(void);
void fn_3_15FF0(void);
void fn_3_16014(void);
void fn_3_16034(void);
void fn_3_16058(void);
void fn_3_161C0(void);
void fn_3_16328(void);
s32 fn_3_164A8(void);
s32 fn_3_1650C(s32* outX, s32* outY, s32 mode, f32 x, f32 y, f32 z);
void fn_3_166F4(void);
void fn_3_16900(void);
void fn_3_16BA0(void);
void fn_3_16D6C(void);
void fn_3_16F04(void);
void fn_3_17110(void);
void fn_3_1731C(void);
void fn_3_17760(void);
void fn_3_17804(void);
void fn_3_1785C(void);
void fn_3_17AF0(void);
void fn_3_17B2C(void);
void fn_3_17DA0(void);
void fn_3_1850C(void);
void fn_3_18FF8(void);
void fn_3_193E8(void);
void fn_3_195BC(void);
void fn_3_19770(void);
void fn_3_197E8(void);
void fn_3_19B3C(s32 arg0, f32* out);
void fn_3_19CB0(s16 sequence);
void fn_3_19FA4(void);
void fn_3_1AE44(u8 arg0, s16 arg1, f32 arg2, f32 arg3, f32 arg4);
void fn_3_1AEB8(void);
void fn_3_1B17C(void);
void fn_3_1B370(void);
void fn_3_1BA18(void);
void fn_3_1C0B0(void);
void fn_3_1C130(void);
void fn_3_1C1B0(void);
void fn_3_1C684(void);
u8 getSceneID(void);
void fn_3_1C8A8(void);
void fn_3_1C8AC(s32 useRaw);
void fn_3_1CAC0(void);
void fn_3_1CBCC(void);
void fn_3_1CCC8(void);
void fn_3_1CE90(void);

typedef struct {
    f32 unk00;
    f32 unk04;
    f32 unk08;
    f32 unk0C;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    u8 _pad[0x30 - 0x1C];
} Data1348Entry;

extern Data1348Entry lbl_3_data_1348[];
extern f32 lbl_3_rodata_788;
extern f32 lbl_3_rodata_798;

extern s32 lbl_3_bss_44;
typedef struct Stats {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    u8 _pad22[0x24 - 0x22];
    u32 unk24;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
    s16 unk30;
    u8 _pad2[0x36 - 0x32];
    u8 unk36;
    u8 unk37;
    u8 unk38;
    u8 unk39;
    u8 _pad3A[0x3F - 0x3A];
    u8 unk3F;
    u8 unk40;
} Stats;
extern Stats g_Stats;
// No local headers needed.

#endif // !__GAME_rep_720_H_
