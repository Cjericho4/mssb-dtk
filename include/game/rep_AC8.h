#ifndef __GAME_rep_AC8_H_
#define __GAME_rep_AC8_H_

#include "mssbTypes.h"
#include "game/UnknownHomes_Game.h"

extern Fielder g_Fielders[];

/* Local view of Fielder (owner: include/game/UnknownHomes_Game.h) for fields that the shared
 * struct still pads; fold these into Fielder and delete the view (dh issue filed). */
typedef struct FielderPadView {
    u8 _pad0[0x78];
    /* 0x078 */ f32 unk_0x78;
    u8 _pad7C[0xF8 - 0x7C];
    /* 0x0F8 */ f32 unk_0xF8;
    /* 0x0FC */ f32 unk_0xFC;
    u8 _pad100[0x12C - 0x100];
    /* 0x12C */ f32 unk_0x12C;
    u8 _pad130[0x134 - 0x130];
    /* 0x134 */ f32 unk_0x134;
    /* 0x138 */ f32 unk_0x138;
    /* 0x13C */ f32 unk_0x13C;
    u8 _pad140[0x17A - 0x140];
    /* 0x17A */ s16 unk_0x17A;
    u8 _pad17C[0x188 - 0x17C];
    /* 0x188 */ s16 unk_0x188;
    u8 _pad18A[0x192 - 0x18A];
    /* 0x192 */ s16 unk_0x192;
    u8 _pad194[0x1A6 - 0x194];
    /* 0x1A6 */ s16 unk_0x1A6;
    u8 _pad1A8[0x1B4 - 0x1A8];
    /* 0x1B4 */ s16 unk_0x1B4;
    u8 _pad1B6[0x1CB - 0x1B6];
    /* 0x1CB */ u8 unk_0x1CB;
    u8 _pad1CC[0x1DA - 0x1CC];
    /* 0x1DA */ u8 unk_0x1DA;
    u8 _pad1DB[0x1E0 - 0x1DB];
    /* 0x1E0 */ u8 unk_0x1E0;
    u8 _pad1E1[0x1EA - 0x1E1];
    /* 0x1EA */ u8 unk_0x1EA;
    u8 _pad1EB[0x200 - 0x1EB];
    /* 0x200 */ u8 unk_0x200;
    u8 _pad201[0x20E - 0x201];
    /* 0x20E */ u8 unk_0x20E;
    u8 _pad20F[0x217 - 0x20F];
    /* 0x217 */ u8 unk_0x217;
    u8 _pad218[0x22C - 0x218];
    /* 0x22C */ f32 unk_0x22C;
    u8 _pad230[0x250 - 0x230];
    /* 0x250 */ s16 unk_0x250;
    u8 _pad252[0x258 - 0x252];
    /* 0x258 */ u8 unk_0x258; /* catch outcome roll: 0 clean, 1 bobble, 2 / 3 drop (fn_3_26664) */
    u8 _pad259[0x262 - 0x259];
    /* 0x262 */ u8 unk_0x262;
    u8 _pad263[0x265 - 0x263];
    /* 0x265 */ u8 unk_0x265;
} FielderPadView;
#define FIELDER_PAD(f) ((FielderPadView*)(f))

/* Local view of FieldingLogic (owner: include/game/UnknownHomes_Game.h), same reason. */
typedef struct FieldingLogicPadView {
    u8 _pad0[0xDA];
    /* 0x0DA */ s16 unk_0xDA; /* frames until the fielding side may be reassigned (fn_3_39EB0) */
    u8 _padDC[0xF0 - 0xDC];
    /* 0x0F0 */ s16 unk_0xF0; /* frames since the last throw while unkC4 is set (fn_3_55918) */
    u8 _padF2[0x124 - 0xF2];
    /* 0x124 */ u8 unk_0x124; /* frame countdown (fn_3_57144) */
    u8 _pad125[0x12B - 0x125];
    /* 0x12B */ u8 unk_0x12B; /* countdown while the ball holder's unk1F5 is negative */
    /* 0x12C */ u8 unk_0x12C; /* set when a throw gets past its receiver (fn_3_4E638) */
} FieldingLogicPadView;
#define FIELDING_LOGIC_PAD ((FieldingLogicPadView*)&g_FieldingLogic)

/* Local view of RunningLogicStruct (owner: include/game/gap_9CD90.h, another unit's header),
 * which pads 0xE. */
typedef struct RunningLogicPadView {
    u8 _pad0[0xE];
    /* 0xE */ s16 unk_0xE; /* frame count compared with a fielder's catch + throw-home frames */
} RunningLogicPadView;
#define RUNNING_LOGIC_PAD ((RunningLogicPadView*)&g_RunningLogic)

/* Local view of FieldingTarget (owner: include/game/UnknownHomes_Game.h), which pads 3..5. */
typedef struct FieldingTargetPadView {
    u8 _pad0[3];
    /* 0x3 */ u8 unk_0x3;
    /* 0x4 */ u8 unk_0x4;
} FieldingTargetPadView;
#define FIELDING_TARGET_PAD(t) ((FieldingTargetPadView*)(t))

/* Local view of FieldingLogicEntry (owner: include/game/UnknownHomes_Game.h), the fielding
 * side's sprint / charge state; the shared struct pads everything but unk8, unkC and unk1A. */
typedef struct FieldingLogicEntryView {
    /* 0x00 */ f32 unk_0x0;  /* unit velocity x of the fielder when the charge was released */
    /* 0x04 */ f32 unk_0x4;  /* same, z */
    /* 0x08 */ f32 unk8;     /* speed multiplier */
    /* 0x0C */ s16 unkC;     /* frames since the button press, -1 idle */
    /* 0x0E */ s16 unk_0xE;
    /* 0x10 */ s16 unk_0x10; /* charge level */
    /* 0x12 */ s16 unk_0x12;
    /* 0x14 */ s16 unk_0x14; /* fielder index, -1 none */
    /* 0x16 */ s16 unk_0x16; /* presses counted */
    /* 0x18 */ s16 unk_0x18; /* frames left in state 3 / 4 */
    /* 0x1A */ u8 unk1A;     /* state: 0 idle, 1 charging, 2 full, 3 / 4 winding down */
    /* 0x1B */ u8 _pad1B;
} FieldingLogicEntryView;
STATIC_ASSERT(sizeof(FieldingLogicEntryView) == 0x1C);
#define FIELDING_ENTRY ((FieldingLogicEntryView*)g_FieldingLogic.unk70)

/* Local view of MiniGameStruct (owner: include/game/UnknownHomes_Game.h): 0x19D0 is used as a
 * byte flag by fn_3_2CBE0; the shared struct types it s16. */
typedef struct MinigamePadView {
    u8 _pad0[0x19D0];
    /* 0x19D0 */ u8 unk_0x19D0;
} MinigamePadView;
#define MINIGAME_PAD ((MinigamePadView*)&g_Minigame)


void fn_3_251E4(s32 idx);
void fn_3_253A4(s8 arg0, s32 arg1);
void fn_3_25648(s32 idx);
void fn_3_25844(s32 fielderIdx, s32 arg1);
s32 fn_3_258D8(s32 idx);
void fn_3_25A68(s32 idx);
void fn_3_25C40(s32 idx);
void fn_3_261E8(s32 fielderIdx);
void fn_3_26664(s32 idx);
void fn_3_26A74(void);
void fn_3_27648(void);
void fn_3_27738(s32 fielderIndex);
void fn_3_27764(s32 idx);
void fn_3_27860(void);
s32 fn_3_27D68(s32 idx);
s32 fn_3_27FF4(s32 idx);
s32 fn_3_28224(s32 idx);
s32 fn_3_28CA8(s32 idx);
BOOL fn_3_2A164(s32 idx);
s32 fn_3_2A288(s32 idx);
void fn_3_2A69C(s32 idx);
BOOL fn_3_2ACD8(s32 fielderIdx, s32 frame);
s32 fn_3_2AD68(s32 idx);
void fn_3_2B5C0(s32 fielderIdx);
s32 fn_3_2B694(s32 idx);
BOOL fn_3_2BB04(s32 fielderIdx);
void fn_3_2C238(s32 idx, s32 type, s32 frames, u8 arg3, u8 arg4);
void fn_3_2C2F0(s32 idx);
void fn_3_2C698(s32 idx);
BOOL fn_3_2CBE0(s32 slot);
void fn_3_2CEF4(s32 idx);
s32 fn_3_2D080(s32 idx);
void fn_3_2D308(s32 idx);
void fn_3_2D47C(s32 idx);
void fn_3_2D768(s32 idx);
void fn_3_2D92C(s32 idx);
void fn_3_2DAC4(s32 idx);
void fn_3_2DCF4(s32 idx);
void fn_3_2DDB4(void);
void fn_3_2E41C(void);
void fn_3_2E87C(void);
void fn_3_2EA24(void);
void fn_3_2EA88(s32 slot);
void fn_3_2EEC4(s32 idx);
void fn_3_2F484(void);
void fn_3_2F574(s32 fielderIdx);
void fn_3_2F7D4(s32 idx);
void fn_3_2F924(s32 idx);
void fn_3_2FB9C(s32 idx);
void fn_3_2FF2C(s32 idx);
void fn_3_300B8(s32 idx);
s32 fn_3_30214(s32 idx);
BOOL fn_3_30564(s32 idx);
void fn_3_3061C(void);
void fn_3_308B8(s32 fielderIdx, f32 x, f32 z);
void fn_3_30A58(void);
void fn_3_30D74(void);
void fn_3_313B0(void);
void fn_3_31594(void);
void fn_3_31678(void);
void fn_3_31A3C(void);
void fn_3_31C50(void);
void fn_3_32090(void);
void fn_3_323A4(void);
BOOL fn_3_327F4(void);
void fn_3_32810(void);
void fn_3_329A4(void);
void fn_3_33088(void);
void fn_3_33458(void);
void fn_3_334EC(s32 skipBackup);
void fn_3_33D9C(void);
void fn_3_33DD0(s32* chaser, s32* backup);
void fn_3_341E8(void);
void fn_3_34450(void);
void fn_3_34A40(s32 idx);
void fn_3_35D28(s32 idx);
void fn_3_35E1C(void);
s32 fn_3_361D8(f32 x, f32 z);
s32 fn_3_365D0(s32 arg0, s32 arg1, s32 arg2, f32 x, f32 z);
s32 fn_3_36678(s32 arg0, s32 arg1, s32 arg2, f32 x, f32 z);
s32 fn_3_37114(s32 fielderA, s32 fielderB, s32 arg2, f32 x, f32 z);
void fn_3_3740C(void);
void fn_3_37588(void);
void fn_3_37610(s32 frame);
s32 fn_3_378B4(void);
void fn_3_38000(void);
void fn_3_38234(void);
void fn_3_38304(void);
void fn_3_38790(s32 arg0, s32 arg1);
void fn_3_38D10(void);
void fn_3_38FF8(void);
void fn_3_393B0(void);
void fn_3_39858(void);
void fn_3_39DC4(void);
void fn_3_39EB0(void);
void fn_3_3A1FC(s32 index);
void fn_3_3A234(void);
void fn_3_3A584(s32 idx);
void fn_3_3AAF8(s32 fielderIdx);
void fn_3_3ABF0(s32 idx);
void fn_3_3ACC0(s32 idx);
void fn_3_3AE34(s32 idx);
void fn_3_3B370(s32 idx);
void fn_3_3B764(void);
void fn_3_3B99C(void);
void fn_3_3B9E4(void);
void fn_3_3BE50(s32 fielderIdx);
void fn_3_3C1A8(s32 index);
void fn_3_3C220(s32 index);
s32 fn_3_3C270(s32 idx);
s32 fn_3_3C484(s32 fielderIdx);
s32 fn_3_3C594(s32 fielderIdx);
BOOL fn_3_3CB8C(s32 idx);
void fn_3_3CCB0(s32 fielderIdx);
void fn_3_3D304(s32 fielderIdx);
void fn_3_3D6AC(s32 idx);
s32 fn_3_3D7D4(s32 idx);
void fn_3_3DB78(s32 fielderIdx);
void fn_3_3E34C(s32 idx);
void fn_3_3E468(void);
void fn_3_3E690(void);
void fn_3_3EB6C(void);
void fn_3_3F034(void);
void fn_3_3F124(void);
void fn_3_3F24C(void);
void fn_3_3F760(void);
void fn_3_3FCF0(s32 useLandingSpot);
void fn_3_402A8(void);
void fn_3_40C04(void);
void fn_3_40D54(void);
void fn_3_40D88(void);
void fn_3_411AC(void);
void fn_3_417D4(s32 idx);
void fn_3_4197C(s32 arg0);
void fn_3_41D78(void);
void fn_3_4207C(s32 idx);
void fn_3_42850(s32 fielderIdx);
void fn_3_42A00(s32 fielderIdx);
void fn_3_42BD0(s32 fielderIndex);
void fn_3_42CDC(s32 fielderIdx);
void fn_3_43038(s32 fielderIndex);
void fn_3_433E0(s32 fielderIdx);
void fn_3_447C4(s32 idx);
void fn_3_45394(s32 idx);
void fn_3_455B4(s32 idx);
void fn_3_45860(s32 idx);
void fn_3_4597C(s32 fielderIdx);
void fn_3_45B88(s32 fielderIdx);
void fn_3_45E98(void);
s32 fn_3_46688(f32* outX, f32* outZ);
s32 fn_3_468DC(f32* x, f32* z);
void fn_3_46ABC(s32 fielderIdx);
s32 fn_3_46E08(s32 fielderIdx, f32* x, f32* z);
s32 fn_3_47628(void);
void fn_3_47778(void);
void fn_3_480B8(s32 fielderIdx);
void fn_3_483CC(s32 idx);
void fn_3_48480(s32 fielderIdx);
void fn_3_48A54(s32 fielderIdx);
void fn_3_494F4(s32 fielderIdx);
void fn_3_499C4(s32 fielderIdx, VecXYZ* out);
void fn_3_49C18(s32 fielderIdx);
void fn_3_49EA8(s32 idx);
void fn_3_49F3C(void);
void fn_3_49F40(s32 arg0, s32 arg1);
void fn_3_4A124(void);
void fn_3_4A408(s32 fielderIdx, f32* x, f32* z);
void fn_3_4A9AC(s32 fielderIdx);
void fn_3_4B128(s32 fielderIdx);
void fn_3_4B514(s32 fielderIdx);
void fn_3_4B8D0(s32 idx);
void fn_3_4BA0C(void);
void fn_3_4C9C8(void);
void fn_3_4CFB0(void);
void fn_3_4D20C(s32 fielderIdx);
BOOL fn_3_4DB84(s32 i);
void fn_3_4DC14(void);
void fn_3_4E1BC(void);
void fn_3_4E638(void);
void fn_3_4EBC4(void);
void fn_3_4EFC8(s32 idx, s32 arg1);
void fn_3_4F504(s32 idx);
void fn_3_4FB34(s32 idx);
s32 fn_3_50898(s32 idx, f32* outX, f32* outZ);
void fn_3_50C20(s32 fielderIdx, f32* x, f32* z);
s32 fn_3_50DD8(s32 fielderIdx, f32* x, f32* z, s32 arg3);
void fn_3_51220(void);
s32 fn_3_5164C(s32 idx, VecXYZ* result);
s32 fn_3_51798(s32 idx, VecXYZ* out);
s32 fn_3_51DF0(f32 x, f32 z);
f32 fn_3_52084(s32 idx, f32 x, f32 z);
void fn_3_522E0(s32 idx, f32 dirX, f32 dirZ, s32 frames, f32* outX, f32* outZ, f32* outDist);
s32 fn_3_52560(s32 fielderIdx, f32 x, f32 z);
void fn_3_526DC(s32 fielderIdx);
void fn_3_52F4C(s32 fielderIdx, f32 x, f32 z);
void fn_3_530EC(int index);
int fn_3_53130(s32 temp);
void fn_3_5372C(s32 fielderIdx);
typedef struct FielderActionEntry {
    /* 0x0 */ s32 unk0; /* value for g_FieldingLogic.unk_F8[idx] when >= 0 */
    /* 0x4 */ void (*update)(s32 fielderIdx); /* per-frame handler of the action (fn_3_57144) */
} FielderActionEntry; // size: 0x8

typedef union {
    FielderActionEntry actions[29];
    struct {
    s32 unk0;
    u8 _pad4[0x60 - 0x4];
    s32 unk60;
    u8 _pad64[0x70 - 0x64];
    s32 unk70;
    u8 _pad74[0x90 - 0x74];
    s32 unk90;
    u8 _pad94[0x98 - 0x94];
    s32 unk98;
    u8 _pad9C[0xB0 - 0x9C];
    s32 unkB0;
    u8 _padB4[0xD8 - 0xB4];
    s32 unkD8;
    u8 _pad2[0xE8 - 0xDC];
    };
} Struct_3C40;
extern Struct_3C40 lbl_3_data_3C40;
extern VecXZ lbl_3_data_4290[7][2]; /* [stadium][battingTeam] */
extern VecXZ lbl_3_data_4300[9];    /* per fielder */
extern f32 lbl_3_data_4348[7][2];   /* [stadium][fieldingTeam] */
extern VecXZ lbl_3_data_4484[6];
extern VecXZ lbl_3_data_44B4[11];
extern f32 lbl_3_data_4780[5];
extern VecXZ lbl_3_data_18984[3];
extern u8 lbl_3_data_48F8[];
extern s16 lbl_3_data_4924[6]; /* [0]: latest frames-until-landing at which a fly ball catch is still set up */
extern f32 lbl_3_data_4B98;    /* extra speed multiplier at full charge */
extern s16 lbl_3_data_4B9C[6]; /* charge step, charge max, press window, presses needed, wind-down frames x2 */
extern s16 lbl_3_data_48A4[3][5]; /* [infield 0 / outfield 1][Fielder.unk1C4]: extra path frames to lead the ball by */
extern f32 lbl_3_data_4794[10]; /* [Fielder.unk1C9]: dive reach */
extern f32 lbl_3_data_5CDC[11]; /* [3]: bobble frames per unit of ball energy */
extern f32 lbl_3_data_5D08[5];  /* [Fielder.unk1C9]: bobble length factor */
extern s16 lbl_3_data_1C3C[2]; /* [1]: frames of head start a fielder needs on the ball */
extern s16 lbl_3_data_49DC[44];
extern f32 lbl_3_data_4930[43];
extern u8 lbl_3_data_46F8[][9];
extern u8 lbl_3_data_470C[2];

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
} Struct_4884;
extern Struct_4884 lbl_3_data_4884[2];
void fn_3_53EE8(s32 idx);
void fn_3_53F48(void);
void fn_3_544B8(void);
void fn_3_54900(s32 fielderIdx);
void fn_3_54B58(s32 idx);
void fn_3_55370(void);
void fn_3_555AC(s32 idx);
void fn_3_55710(s32 idx);
void fn_3_55918(void);
void fn_3_55CC4(s32 idx);
void fn_3_55EEC(s32 fielderIdx);
void fn_3_57144(void);
void fn_3_57488(void);
void fn_3_576B4(s32 idx);
void fn_3_57A14(void);
void fn_3_57BB4(void);
void fn_3_583B8(void);
void fn_3_58688(void);
void fn_3_58870(void);
void fn_3_58E50(void);
void fn_3_58F58(s32 fielderIdx, f32* x, f32* z);
void fn_3_591AC(void);
void fn_3_59338(void);
void fn_3_595C4(void);
void fn_3_596F8(void);

// No local headers needed.
extern f32 lbl_3_rodata_B20;
#endif // !__GAME_rep_AC8_H_
