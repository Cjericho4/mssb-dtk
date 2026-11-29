#ifndef __UNKNOWN_gap_80048BEC_H_
#define __UNKNOWN_gap_80048BEC_H_

#include "mssbTypes.h"
#include "C3/control.h"
struct Gap80048BECObj;
typedef union Gap80048BECCallback {
    void (*integer)(s32 a, s32 b, s32 c);
    void (*actor)(struct Gap80048BECObj* obj, f32 value, s32 b, s32 c);
} Gap80048BECCallback;
extern Gap80048BECCallback lbl_800FBE64[];
struct Gap80048BECActor;
typedef struct Gap80048BECMenu {
    u8 _pad0[0x16];
    u16 id;
    u8 _pad18[6];
    u8 promptChanged;
} Gap80048BECMenu;
extern Gap80048BECMenu lbl_803C5F74;
void fn_8000FE08(u16 id, s32 a, s32 b);
typedef struct Gap80048BECTiming {
    s32 unk0;
    s32 requested;
    s32 limit;
} Gap80048BECTiming;
extern s32 lbl_803CB874;
extern s32 lbl_803CB878;
extern s32 lbl_803CB83C[2];
extern s32 lbl_803CBD00;
extern s32 lbl_803CBD04;
extern s32 lbl_803CBD08;
extern s32 lbl_803CBD0C;
typedef struct Gap80048BECKeyAnimation Gap80048BECKeyAnimation; /* Gap8002244CKeyAnimation */
typedef struct Gap80048BECSlotTable {
    u8 _pad0[0x10];
    /* 0x10 */ u8 animation[1]; /* a key animation state, passed to fn_80024D2C */
} Gap80048BECSlotTable;
typedef union Gap80048BECHandChannel {
    u32 align;
    struct { u8 _pad0[0x4D]; u8 enabled; u8 _pad4E[0x64 - 0x4E]; } state;
} Gap80048BECHandChannel;
typedef struct Gap80048BECHandBank {
    u8 _pad0[0x10];
    Gap80048BECHandChannel channels[2];
} Gap80048BECHandBank;
extern u16 lbl_800FC388[4][2];
typedef struct Gap80048BECObj {
    u8 _pad0[0x2C];
    /* 0x2C */ Gap80048BECSlotTable* slotTable7; /* AnimationStruct.slots[7] */
    Gap80048BECHandBank* handBank;
    union {
        /* 0x34 */ Vec position;
        struct { /* this unit's older view of the same bytes */
            u8 _pad34[0x3E - 0x34];
            /* 0x3E */ u8 state;
            u8 _pad3F;
        };
    };
    /* 0x40 */ Vec rotation;
    u8 _pad4C[0x62 - 0x4C];
    s16 animation;
    u8 _pad64[0x162 - 0x64];
    /* 0x162 */ u16 boneIndices[120]; /* bone id -> actor bone index, 0xFFFF = none */
    s8 id; /* 0x252 charID */
    u8 _pad253;
    /* 0x254 */ s8 slotKind;
    u8 _pad255[5];
    u8 fieldingHand, battingHand;
    u8 _pad25C[0x274 - 0x25C];
    u8 fielding;
    /* 0x275 */ u8 unk275; /* low 7 bits: surface kind for fn_8004AD54 */
    /* 0x276 */ u8 unk276; /* bit 0x02 / 0x04: left / right foot effect (bones 0x1E / 0x22) */
    u8 _pad277;
    u8 batting;
} Gap80048BECObj;

extern s32 lbl_803CB848;
extern u32 lbl_803CBCE8;
extern s32 lbl_803CBCFC;
extern s32 lbl_803CBD0C;

void fn_80048BEC(Gap80048BECTiming* timing);
void fn_80048C14(s32 value);
void fn_80048C1C(void);
void fn_80048C28(void);
extern s32 lbl_800FB4C8[35];
extern s32 lbl_800FB554[23];
void GXSetDrawSync(u16 token);
u16 GXReadDrawSync(void);
void GXReadGPMetric(u32* count0, u32* count1);
void GXReadVCacheMetric(u32* check, u32* miss, u32* stall);
void GXReadPixMetric(u32* topIn, u32* topOut, u32* bottomIn, u32* bottomOut, u32* clearIn, u32* copyClocks);
void GXSetGPMetric(s32 perf0, s32 perf1);
void GXClearGPMetric(void);
u32 GXReadGP0Metric(void);
u32 GXReadGP1Metric(void);
void GXSetVCacheMetric(s32 attr);
void GXClearVCacheMetric(void);
void GXClearPixMetric(void);
void fn_80048D4C(void);
typedef struct Gap80048BECSelection {
    u32 current[11];
    /* 0x2C */ u32 minimum[11];
    /* 0x58 */ u32 maximum[11];
    u8 _pad84[0x4];
} Gap80048BECSelection;
extern Gap80048BECSelection lbl_802E4B28;
extern s32 lbl_803CB838;
void* memset(void* dst, int value, unsigned long count);
s32 fn_80048E00(s32 which, s32 value);
s32 fn_80048EA8(s32 index);
void startGameRelated(void);
void fn_80049220(u8 player);
void fn_800494CC(u8 player);
void possiblyTransferDataBetweenDifferentRels(void);
typedef struct Gap80048BECState66B0 {
    u8 _pad0[0x55];
    /* 0x55 */ u8 unk55;
    /* 0x56 */ u8 unk56;
    u8 _pad57[6];
    /* 0x5D */ u8 unk5D; /* player 0's pending command (Gap80062578Status.busy[0]) */
} Gap80048BECState66B0;
extern Gap80048BECState66B0 lbl_803C66B0;
typedef struct Gap80048BECState169C {
    u8 _pad0[0x12];
    /* 0x12 */ u8 unk12;
} Gap80048BECState169C;
extern Gap80048BECState169C lbl_8037169C;
typedef struct Gap80048BECSceneState {
    u8 _pad0[0x36];
    /* 0x36 */ u8 unk36;
    /* 0x37 */ u8 previousScene;
    /* 0x38 */ u8 scene;
} Gap80048BECSceneState;
extern Gap80048BECSceneState lbl_803C5EA4;
extern u8 lbl_803C5EE0[0x16];
void changeScene(s32 arg0, s32 arg1);
void fn_800569C8(void);
void fn_800625A4(s32 index, s32 command);
void fn_80049C80(void);
typedef struct Gap80048BECSettings {
    u8 _pad0[0x7];
    /* 0x07 */ u8 mode;
    u8 _pad8;
    /* 0x09 */ u8 unk9; /* stadium, for fn_8004AD54 */
    u8 _padA[0x4E];
} Gap80048BECSettings;
extern Gap80048BECSettings g_d_GameSettings;
typedef union Gap80048BECQuad {
    struct {
        u8 a, b, c, d;
    };
    s8 value[4];
} Gap80048BECQuad;
typedef struct Gap80048BECState {
    u8 _pad0[0x2C];
    /* 0x2C */ u16 unk2C;
    u8 _pad2E[2];
    /* 0x30 */ u16 step;  /* fn_8004A1BC state: 0..5 */
    /* 0x32 */ u8 unk32;
    u8 _pad33[3];
    /* 0x36 */ u8 enabled;
    u8 direction[4];
    /* 0x3B */ u8 groupA[5];
    /* 0x40 */ u8 groupB[5];
    /* 0x45 */ Gap80048BECQuad quadsA[4];
    /* 0x55 */ Gap80048BECQuad quadsB[4];
    s8 selected[4];
    s8 previous[4];
    u8 _pad6D[3];
} Gap80048BECState;
extern Gap80048BECState lbl_803C5F04;
void fn_80049D3C(void);
void sndFXRelated(s32 id);
void fn_80049D8C(u8 direction, u8 port);
void fn_8004A0FC(void);
extern char lbl_800FB5B0[];
BOOL fn_80035838(char* name, s32 id);
void fn_8004A1BC(void);
typedef struct Gap80048BECScene {
    u8 _pad0[0x4];
    /* 0x4 */ u16 step;
    u8 _pad6[0xA];
    u8 controllerMask;
} Gap80048BECScene;
extern Gap80048BECScene* lbl_803CBBCC;
typedef struct Gap80048BECPromptTask Gap80048BECPromptTask;
Gap80048BECPromptTask* fn_800B0A5C_insertQueue(void (*callback)(void), u16 priority);
void fn_8004A2BC(void);
BOOL fn_8004A328(Gap80048BECObj* obj);
typedef struct Gap80048BECPromptController Gap80048BECPromptController;
s32 fn_8004A34C(Gap80048BECPromptController* controller, s8 a, u8 index, s8 b, u8 option);
void fn_8004A5B8(void);
s32 fn_8004CA6C(s32 buttons);
void fn_8004CC18(void);
void fn_8004CC2C(void);
void fn_8004A7D0(void);
typedef struct Gap80048BECPromptResult {
    u8 _pad0[0x10];
    s16 choice;
} Gap80048BECPromptResult;
struct Gap80048BECPromptController {
    u8 _pad0[3];
    u8 port, status;
    u8 _pad5[0x3E - 5];
    u8 enabled, prompt;
    s8 argA, argB;
};
struct Gap80048BECPromptTask {
    u8 _pad0[0x0C];
    Gap80048BECPromptResult* parent;
    u8 _pad10[4];
    Gap80048BECPromptController* controller;
    u8 state, delay, choice, active;
};
typedef struct Gap80048BECPromptSettings {
    u8 _pad0[0x44];
    u8 state44, state45, interrupted, pending, active, queued;
    u16 previous;
    u8 kind, option, style, changesMenu;
    u16 message;
} Gap80048BECPromptSettings;
typedef struct Gap80048BECInput {
    u16 held, pressed;
    u8 _pad4[0x1C];
} Gap80048BECInput;
extern Gap80048BECPromptTask* lbl_803CC1B8;
extern Gap80048BECInput lbl_803C77B8[4];
extern Gap80048BECPromptSettings lbl_803C50E8;
typedef struct Gap80048BECPromptEntry {
    u16 message;
    u8 task, kind, style, changesMenu;
} Gap80048BECPromptEntry;
extern Gap80048BECPromptEntry lbl_800FB5C0[];
extern u8 lbl_800EFBA4[];
void fn_8004CC4C(u8 a, u8 b, u8 c, s32 d, u16 e);
void fn_8004D0F0(void);
void fn_800B0A14_removeQueue(void);
u32 sndFXStartEx(u16 effect, u8 volume, u8 pan, u32 studio);
void fn_8004A9E0(void);
void Set_803cb848(s32 value);
s32 fn_8004ABE0(void);
s32 fn_8004ABE8(BOOL clear);
void fn_8004AC00(Gap80048BECObj* obj, s32 unused, s32 colorIndex, f32 frame);
s32 fn_8004ACC4(BOOL clear);
s32 fn_8004ACDC(BOOL clear);
void fn_8004ACF4(Gap80048BECObj* obj, f32 value, s32 b, s32 c);
s32 fn_8004AD54(u32 mode, u32 character);
void fn_8004AFA8(void);
void fn_8004B1B8(s32 value);
void fn_8004B1C0(s32 index, s32 a, s32 b, s32 c);
extern s8 lbl_800FBDEC[0x78];
void fn_8004B208(s32 a, s32 index, s32 c);
void fn_8004B270(void);
void fn_8004B284(void);
u32 fn_80024D2C(Gap80048BECKeyAnimation* animation);
void fn_800B2BE4(struct Gap80048BECActor* actor, u16 index);
s32 fn_800B2BA8(struct Gap80048BECActor* actor, u16 index, struct Gap80048BECActor* other, u16 otherIndex);
void fn_8004B6EC(Gap80048BECObj* obj, struct Gap80048BECActor** actor);
s32 fn_8004B7B4(Gap80048BECObj* obj, struct Gap80048BECActor** actor);
void fn_8004B7F4(Gap80048BECObj* obj, struct Gap80048BECActor** model);
void fn_8004BAEC(void);
void fn_8001D180(s32 slotKind, s32 item, s32 attach); /* gap_8001B200.h */
void fn_800B2B74(struct Gap80048BECActor* actor, u16 boneIndex);
s32 fn_8004BD6C(Gap80048BECObj* obj, struct Gap80048BECActor** actor);
typedef struct Gap80048BECGameState {
    u8 _pad0[0x28];
    /* 0x28 */ u8 mode;
    u8 _pad29[0x7];
} Gap80048BECGameState; /* same view as Gap80027918GameState */
extern Gap80048BECGameState lbl_80366158;
typedef struct Gap80048BECOffset {
    s32 x;
    s32 y;
    s32 z;
} Gap80048BECOffset; /* fixed point, 1/100000 */
extern s16 lbl_800FBCA8[NUM_CHOOSABLE_CHARACTERS]; /* animation 0x10 window start per charID */
extern s16 lbl_800FBD14[NUM_CHOOSABLE_CHARACTERS]; /* animation 0x10 window end per charID */
extern Gap80048BECOffset lbl_800FC494[NUM_CHOOSABLE_CHARACTERS]; /* effect offset per charID (all 0 in retail) */
struct Gap80048BECEffectParams;
extern struct Gap80048BECEffectParams* lbl_800FC488[3];
/* gap_80027918.h still declares this as a (void) stub; arguments from fn_8004BEB0's call sites. */
void fn_80030D88(Vec* position, Vec* direction, struct Gap80048BECEffectParams* params, s32 count);
void fn_8004BEB0(Gap80048BECObj* obj, f32 frame);
typedef struct Gap80048BECEffectParams {
    /* 0x00 */ s32 unk0;
    u8 _pad4[0x8];
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    u8 _pad14[0x2C];
    /* 0x40 */ u32 color;
    u8 _pad44[0xC];
} Gap80048BECEffectParams;
typedef struct Gap80048BECRGB {
    u8 r;
    u8 g;
    u8 b;
} Gap80048BECRGB;
extern Gap80048BECRGB lbl_803CB864[2];
typedef struct Gap80048BECEffectTarget Gap80048BECEffectTarget;
extern Gap80048BECEffectParams* lbl_803CB860;
void* memcpy(void* dst, const void* src, unsigned long n);
void fn_80031CA4(Gap80048BECEffectTarget* target, Gap80048BECEffectParams* params);
void fn_8004C094(Gap80048BECEffectTarget* target);
void fn_8004C108(Gap80048BECEffectTarget* target, u8 index);
void fn_8004C19C(Gap80048BECObj* obj, s32 unused, s32 colorIndex, f32 frame);
extern s32 lbl_803CBCF8; /* first frame of Mario's event window */
extern s32 lbl_803CB850; /* last frame of Mario's event window (45) */
extern s16 lbl_800FBD80[NUM_CHOOSABLE_CHARACTERS]; /* exact-frame event per charID (stats.md section 7) */
extern Gap80048BECRGB lbl_800FC0FC[];
/* View of hugeAnimStruct's slot pointers (UnknownHeaders.h). */
typedef struct Gap80048BECHugeAnim {
    u8 _pad0[0x2C50];
    /* 0x2C50 */ struct Gap80048BECObj* slotPtrs[13];
} Gap80048BECHugeAnim;
extern Gap80048BECHugeAnim g_hugeAnimStruct;
extern Gap80048BECEffectParams lbl_800FBEA4;  /* footstep effect */
extern Gap80048BECEffectParams* lbl_803CB84C; /* -> lbl_800FBEA4 */
BOOL getAnimRelatedCoordinates(s32 slot, s32 bone, Vec* out);
BOOL fn_8002F1AC(Vec* position, s32 id); /* gap_80027918.h */
void fn_8004AE18(s32 slot);
typedef struct Gap80048BECVec {
    f32 x;
    f32 y;
    f32 z;
} Gap80048BECVec; /* same layout as VecXYZ (UnknownHomes_Game.h), which this unit does not include */
s32 fn_8001B728(s32 index, u8 type, Gap80048BECVec* out);
void fn_80062D94(Gap80048BECObj* obj);
void fn_8004C510(Gap80048BECObj* obj, s32 unused, s32 colorIndex, f32 frame);
void fn_8004C5F8(void);
void fn_8004C9FC(void);
void fn_8004CA08(s32 value);
void fn_8004CA14(s32 a, s32 b);

typedef struct Gap80048BECActor Gap80048BECActor;

#endif // !__UNKNOWN_gap_80048BEC_H_
