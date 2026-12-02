#ifndef __MENUS_rep_0B08_H_
#define __MENUS_rep_0B08_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"
#include "menus/rep_1028.h"
#include "menus/gap_3C03C.h"

typedef struct Rep0B08AnimationConfig {
    s16 animation;
    s16 time;
    u8 flag;
    u8 _pad5;
} Rep0B08AnimationConfig;

typedef struct Rep0B08Obj {
    /* 0x00 */ Vec position;
    Vec previousPosition; /* 0x0C */
    Vec velocity; /* 0x18 */
    Vec acceleration; /* 0x24 */
    f32 unk30;
    f32 unk34;
    f32 unk38;
    f32 unk3C;
    f32 unk40;
    f32 unk44;
    u8 _pad48[4];
    f32 angle; /* 0x4C */
    f32 unk50;
    u8 _pad54[0x18];
    f32 unk6C;
    f32 unk70;
    Vec destination; /* 0x74 */
    s32 index;
    s32 animationIndex; /* 0x84 */
    f32 unk88;
    f32 unk8C;
    f32 bouncePhase; /* 0x90 sine phase for vertical menu-object motion */
    /* 0x94 */ s16 state;
    s16 unk96;
    s16 unk98;
    u8 _pad9A[2];
    s16 fixedDirection; /* 0x9C */
    u8 _pad9E[2];
    s16 unkA0;
    /* 0xA2 */ s16 countdown;
    u8 _padA4[8];
    s16 unkAC;
    s16 unkAE; /* 0xAE index of the starting position */
    s16 unkB0;
    s16 unkB2;
    s16 unkB4;
    u8 unkB6;
    u8 unkB7;
    u8 unkB8;
    u8 _padB9;
    u8 unkBA;
    u8 unkBB;
    u8 unkBC;
    u8 _padBD;
    u8 motionDirection; /* 0xBE */
    u8 _padBF;
    u8 unkC0;
    u8 unkC1;
    u8 wasMoving; /* 0xC2 */
    u8 variant; /* 0xC3 */
    u8 unkC4;
    u8 unkC5;
    s8 unkC6;
    u8 _padC7[3];
    u8 unkCA;
    s8 unkCB;
    s8 unkCC;
    s8 unkCD;
    u8 unkCE;
    union {
        u8 unkCF;
        s8 contactState; /* 0xCF set to -1 on a waypoint mismatch */
    };
    u8 unkD0;
    u8 _padD1[3];
    void (*callback)(struct Rep0B08Obj*); /* 0xD4 */
} Rep0B08Obj;

typedef struct MenusSceneState {
    Gap3C03CObj gap3C03CObjects[54];
    u8 _padAF8[0xB0E];
    u8 unk1606;
    u8 _pad1607[9];
    Rep0B08Obj rep0B08Objects[14];
    Rep1028Obj rep1028Objects[29]; /* 0x21E0 */
    u8 _pad372C[0x98C];
    s16 choiceGrid[9][3]; /* 0x40B8 */
    u8 _pad40EE[2];
    MenusChoiceRecord choices[51]; /* 0x40F0 */
    u8 _pad42EE[0xCE];
    s16 counter; /* 0x43BC */
    s16 previousCounter;
    u8 _pad43C0[2];
    u8 copiedFlags[20]; /* 0x43C2 */
    u8 rosterFlags[54]; /* 0x43D6 */
    u8 choiceFlags[9];
    u8 unk4415;
    u8 unk4416;
    u8 _pad4417;
    u8 unk4418;
    u8 _pad4419[2];
    u8 unk441B;
    u8 unk441C;
    u8 challengeCaptainID; /* 0x441D */
    u8 unk441E;
    u8 opponentCaptainID; /* 0x441F */
    u8 unk4420;
    u8 _pad4421;
    u8 unk4422;
    u8 unk4423;
    u8 unk4424;
    u8 unk4425;
    u8 unk4426;
    u8 _pad4427;
    u8 choiceMask; /* 0x4428 */
    u8 minigameCleared; /* 0x4429 */
    u8 unk442A;
    u8 unk442B;
    u8 _pad442C[3];
    u8 unk442F;
    u8 _pad4430;
    u8 readyFlags[9]; /* 0x4431; extent unknown */
    u8 _pad443A[0xC];
    u8 unk_0x4446;
    u8 _pad4447;
    u8 unk4448;
    u8 _pad4449;
    u8 unk444A;
    s8 unk_0x444B;
    s8 unk_0x444C;
    union {
        u8 resetFlags[3][54]; /* 0x444D */
        s8 signedResetFlags[3][54]; /* read sign-extended in rep_0788.c (fn_2_28EA0) */
    };
    u8 unk44EF;
    u8 _pad44F0[2];
    u8 unk44F2;
    u8 unk44F3; /* disables the object-one contact response */
    s8 unk44F4;
    u8 _pad44F5[2];
    u8 unk44F7;
    s8 stageAttempts[5]; /* 0x44F8 */
    s8 minigameAttempts; /* 0x44FD */
} MenusSceneState;

extern MenusSceneState* lbl_2_bss_1A8248;

void fn_2_6832C(void);
void fn_2_683EC(void);
s32 fn_2_684D0(s32 index);
void fn_2_68638(s32 index, u8 value);
void fn_2_68654(s32 index, u8 value);
s32 fn_2_68670(s32 index);
s32 fn_2_68690(s32 index);
s32 fn_2_686B0(s32 index);
void fn_2_686D0(s32 index, u8 value);
BOOL fn_2_686EC(s32 firstIndex, s32 secondIndex);
s32 fn_2_687A4(s32 index, s32 otherIndex, s32 positionIndex);
f32 fn_2_688A4(s32 index, s32 target);
f32 fn_2_68940(s32 firstIndex, s32 secondIndex);
s16 fn_2_689CC(s32 index);
BOOL fn_2_68A88(s32 index, s32 targetIndex);
BOOL fn_2_68B54(s32 firstIndex, s32 secondIndex);
BOOL fn_2_68C80(s32 firstIndex, s32 secondIndex);
void fn_2_68D90(s32 index, u8 value);
void fn_2_68DAC(s32 index, Vec* out);
void fn_2_68DE8(s32 index, Vec* out);
void fn_2_68E68(void);
void fn_2_68F08(s32 index, u8 value);
void fn_2_68F24(s32 index, s32 animation);
void fn_2_68FBC(s32 index, s32 animation);
void fn_2_69070(void);
void fn_2_692D0(void);
s32 fn_2_69554(s32 index, f32 x, f32 z);
void fn_2_696D4(s32 index);
void fn_2_69710(s32 index);
void fn_2_698EC(void);
void fn_2_699D4(void);
void fn_2_69E1C(s32 index);
void fn_2_6A450(s32 index, f32 x, f32 z);
void fn_2_6A5A8(s32 index);
void fn_2_6A628(void);
void fn_2_6A708(void);
void fn_2_6A87C(void);
void fn_2_6AAB8(void);
void fn_2_6AABC(s32 index, Vec* position);
void fn_2_6AB3C(s32 index, Vec* position, f32 angle);
void fn_2_6ABFC(s32 index, s32 position);
void fn_2_6ACF0(void);
void fn_2_6ACF4(void);
void fn_2_6AE08(void);
void fn_2_6AF80(s32 index, u8 value);
BOOL fn_2_6AF9C(s32 index);
s32 fn_2_6AFD4(s32 index);
void fn_2_6B024(void);
void fn_2_6B120(void);
void fn_2_6B238(Rep0B08Obj* obj);
void fn_2_6B4C4(Rep0B08Obj* obj);
void fn_2_6B4FC(void);
void fn_2_6B620(void);
void fn_2_6B744(Rep0B08Obj* obj);
void fn_2_6BA18(Rep0B08Obj* obj);
void fn_2_6BA50(Rep0B08Obj* obj);
void fn_2_6BAAC(Rep0B08Obj* obj);
void fn_2_6BAD8(Rep0B08Obj* obj);
void fn_2_6BB7C(Rep0B08Obj* obj);
void fn_2_6BBC8(Rep0B08Obj* obj);
void fn_2_6BC00(Rep0B08Obj* obj);
void fn_2_6BC0C(Rep0B08Obj* obj);
void fn_2_6BCAC(Rep0B08Obj* obj);
void fn_2_6BD9C(Rep0B08Obj* obj);
void fn_2_6BDD4(Rep0B08Obj* obj);
void fn_2_6BDE0(Rep0B08Obj* obj);
void fn_2_6BE80(Rep0B08Obj* obj);
void fn_2_6BF88(Rep0B08Obj* obj);
void fn_2_6BFC0(Rep0B08Obj* obj);
void fn_2_6C020(Rep0B08Obj* obj);
void fn_2_6C120(Rep0B08Obj* obj);
void fn_2_6C190(Rep0B08Obj* obj);
void fn_2_6C28C(Rep0B08Obj* obj);
void fn_2_6C2C4(void);
void fn_2_6C2E8(Rep0B08Obj* obj);
void fn_2_6C348(Rep0B08Obj* obj);
void fn_2_6C5E0(Rep0B08Obj* obj);
void fn_2_6C938(Rep0B08Obj* obj);
void fn_2_6C970(Rep0B08Obj* obj);
void fn_2_6C97C(Rep0B08Obj* obj);
void fn_2_6C988(Rep0B08Obj* obj);
void fn_2_6CB78(Rep0B08Obj* obj);
void fn_2_6CBB0(Rep0B08Obj* obj);
void fn_2_6CCB8(Rep0B08Obj* obj);
void fn_2_6CDD4(Rep0B08Obj* obj);
void fn_2_6D040(Rep0B08Obj* obj);
void fn_2_6D078(Rep0B08Obj* obj);
void fn_2_6D088(Rep0B08Obj* obj);
void fn_2_6D164(Rep0B08Obj* obj);
void fn_2_6D250(Rep0B08Obj* obj);
void fn_2_6D288(Rep0B08Obj* obj);
void fn_2_6D298(Rep0B08Obj* obj);
void fn_2_6D374(Rep0B08Obj* obj);
void fn_2_6D4B0(Rep0B08Obj* obj);
void fn_2_6D4E8(Rep0B08Obj* obj);
void fn_2_6D4F8(Rep0B08Obj* obj);
void fn_2_6D5D4(Rep0B08Obj* obj);
void fn_2_6D710(Rep0B08Obj* obj);
void fn_2_6D748(Rep0B08Obj* obj);
void fn_2_6D754(Rep0B08Obj* obj);
void fn_2_6D840(Rep0B08Obj* obj);
void fn_2_6D878(Rep0B08Obj* obj);
void fn_2_6D968(Rep0B08Obj* obj);
void fn_2_6DB30(Rep0B08Obj* obj);
void fn_2_6DE54(Rep0B08Obj* obj);
void fn_2_6E1D0(void);
void fn_2_6E848(Rep0B08Obj* obj);
void fn_2_6E880(Rep0B08Obj* obj);
void fn_2_6E88C(Rep0B08Obj* obj);
void fn_2_6EA74(Rep0B08Obj* obj);
void fn_2_6ED30(Rep0B08Obj* obj);
void fn_2_6F104(void);
void fn_2_6F6F4(Rep0B08Obj* obj);
void fn_2_6F72C(Rep0B08Obj* obj);
void fn_2_6F78C(Rep0B08Obj* obj);
void fn_2_6F88C(Rep0B08Obj* obj);
void fn_2_6FB0C(void);
void fn_2_6FE34(Rep0B08Obj* obj);
void fn_2_6FE6C(Rep0B08Obj* obj);
void fn_2_70110(Rep0B08Obj* obj);
void fn_2_7045C(Rep0B08Obj* obj);
void fn_2_70494(Rep0B08Obj* obj);
void fn_2_704A0(Rep0B08Obj* obj);
void fn_2_704AC(Rep0B08Obj* obj);
void fn_2_70588(Rep0B08Obj* obj);
void fn_2_705C0(void);
void fn_2_709A0(void);
void fn_2_71098(void);
void fn_2_71A38(Rep0B08Obj* obj);
void fn_2_71A70(Rep0B08Obj* obj);
void fn_2_71B80(Rep0B08Obj* obj);
void fn_2_71C6C(Rep0B08Obj* obj);

#endif // !__MENUS_rep_0B08_H_
