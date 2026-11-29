#ifndef __UNKNOWN_gap_80062578_H_
#define __UNKNOWN_gap_80062578_H_

#include "mssbTypes.h"
typedef struct Gap80062578Settings { u8 _pad0[0x10]; u8 mode; } Gap80062578Settings;
extern Gap80062578Settings g_d_GameSettings;
extern u16 lbl_80108E38[];
extern u8 lbl_80108B3C[];
u32 sndFXStartEx(u16 effect, u8 volume, u8 pan, u32 studio);
typedef struct Gap80062578GameState {
    u8 _pad0[0x28];
    u8 mode;
} Gap80062578GameState;
extern Gap80062578GameState lbl_80366158;
typedef struct Gap80062578Object Gap80062578Object;
void fn_80032284(Gap80062578Object* obj);
typedef struct Gap80062578Setup { s32 value; u32 unk4; u32 unk8; } Gap80062578Setup;
extern Gap80062578Setup lbl_80108B90;
extern s32 lbl_803CBD0C;
void fn_80032064(Gap80062578Object* obj, Gap80062578Setup* setup);
typedef struct Gap80062578Request {
    u32 unk0;
    u32 unk4;
    s32 value; /* 0x8 */
} Gap80062578Request;
extern Gap80062578Request lbl_80108B84;
void fn_800215F8(Gap80062578Request* request);
u32 sndFXCheck(u32 handle);
typedef struct Gap80062578Sound {
    u8 _pad0[0x14];
    u32 sound14;
    u8 _pad18[0x80];
    u32 sound98;
    u32 sound9C;
    u8 _padA0[0x398 - 0xA0];
    /* 0x398 */ u8 unk398; /* sound system ready */
} Gap80062578Sound;
extern Gap80062578Sound lbl_800EF808;
void fn_80021518(s32 id, u32 sound);
typedef struct Gap80062578StatusRow {
    u8 unk0;
    /* 0x1 */ u8 perIndex[5];
} Gap80062578StatusRow; /* 0x6 */
typedef struct Gap80062578Status {
    /* 0x00 */ Gap80062578StatusRow rows[14];
    u8 _pad54;
    u8 flags[8]; /* 0x55 */
    u8 busy[2]; /* 0x5D; fn_800625A4 stores the requested command here */
} Gap80062578Status;
extern char lbl_800E6970[]; /* Shift-JIS report text with "(%d) Step No %d" */
void OSReport(const char* message, ...);
extern Gap80062578Status lbl_803C66B0;
typedef struct Gap80062578Flags {
    /* 0x0 */ s32 unk0;
    /* 0x4 */ u8 unk4;
    /* 0x5 */ u8 unk5;
    /* 0x6 */ u8 fadeFrames; /* frames effect 0x1E4 takes to fade out; 0 = no fade */
    /* 0x7 */ u8 fadeCount;  /* frames faded so far */
    /* 0x8 */ u32 voice;   /* looping effect started by fn_8006295C */
    /* 0xC */ u8 playing;
    /* 0xD */ u8 unkD;     /* request to stop it */
} Gap80062578Flags;
extern Gap80062578Flags lbl_803C6714;
typedef union Gap80062578Words {
    struct { s32 unk0, unk4, unk8, unkC; };
    s32 values[4];
} Gap80062578Words;
extern Gap80062578Words lbl_803C663C;
typedef struct Gap80062578Stats {
    u8 _pad0[0x48AE];
    /* 0x48AE */ u8 useAltBirdoGrid; /* fn_800698F8: Birdo (grid 0x11) reports grid 0x20 once */
    u8 _pad48AF[0x48B3 - 0x48AF];
    /* 0x48B3 */ u8 unk48B3;
} Gap80062578Stats;
extern Gap80062578Stats lbl_8034E9A0;
typedef struct Gap80062578Scene {
    u8 _pad0[0x94];
    void (*callback)(void); /* 0x94 */
} Gap80062578Scene;

BOOL fn_80062578(void);
void fn_800625A4(s32 index, s32 command);
void fn_80062674(s32 index);
void fn_800626EC(s32 index);
void fn_80062744(void);
void fn_80062764(s32 value);
BOOL fn_80062794(u32 handle);
s32 fn_800627C4(void);
s32 fn_800627F8(void);
void fn_8006282C(void);
s32 fn_8006285C(void);
u32 fn_80062890(s32 index);
extern u16 lbl_80108DF4[]; /* announcer name call-out SFX per grid index (33) */
extern u8 lbl_80108B18[];  /* [0] = call-out volume */
s32 fn_800698F8(s32 charID);
u32 sndFXCtrl(u32 handle, u8 ctrl, u8 value);
u32 fn_800628D4(s32 charID);
void fn_80062948(void);
extern u8 lbl_803CB889; /* volume of effect 0 */
extern u8 lbl_803CB888; /* volume of effect 0x1E4 */
extern char lbl_800E69A8[]; /* "sound end \n" */
void sndFXKeyOff(u32 voice);
void fn_800B0A14_removeQueue(void);
void fn_8006295C(void);
void initializeUnknown(void);
void fn_80062A74(void);
void fn_80062A94(void);
void fn_80062BE4(Gap80062578Object* obj);
void fn_80062C24(Gap80062578Object* obj);
typedef struct Gap80062578Actor {
    u8 _pad0[0x162];
    /* 0x162 */ u16 boneIndices[120]; /* bone id -> actor bone index, 0xFFFF = none */
    /* 0x252 */ s8 unk252; /* charID */
    u8 _pad253;
    /* 0x254 */ s8 slotKind;
} Gap80062578Actor;
/* View of hugeAnimStruct (UnknownHeaders.h), which this unit does not include. */
typedef struct Gap80062578HugeAnim {
    u8 _pad0[0x2C50];
    /* 0x2C50 */ Gap80062578Actor* slotPtrs[13];
} Gap80062578HugeAnim;
extern Gap80062578HugeAnim g_hugeAnimStruct;
extern u16 lbl_80108BE0[]; /* candidate bone ids for the effect, 0xFFFF ends the list */
/* gap_80027918.h owns this; arguments from fn_80062D94's call. */
void fn_800324EC(s32 boneID, s32 slotKind, s32 unk, Gap80062578Setup* setup);
void fn_80062D94(Gap80062578Actor* actor);
/* gap_80069B08.h declares this as (s32, s32, s32); this caller also leaves the time in f1. */
void fn_8006C3F8(Gap80062578Actor* actor, s32 a, s32 b, f32 time);
void fn_80062C60(Gap80062578Actor* actor, s32 a, s32 b, f32 time);
extern s8 lbl_80108BF0[5][0x36];
void fn_8004B1C0(s32 index, Gap80062578Actor* actor, s32 a, s32 b);
void fn_80062E6C(Gap80062578Actor* actor, s32 a, s32 b);
typedef struct Gap80062578RenderObject {
    u16 type;
    u8 _pad2[0x135];
    u8 state;
} Gap80062578RenderObject;
typedef struct Gap80062578RenderGroup {
    u8 _pad0[6];
    u16 count;
    u8 _pad8[0x10];
    Gap80062578RenderObject** objects;
} Gap80062578RenderGroup;
s32 fn_80062ED4(s32 unused, Gap80062578RenderGroup** group);

s32 fn_80063010(s32 arg0, Gap80062578Scene** scene);
typedef struct Gap80062578Control { u8 _pad0[0x44]; } Gap80062578Control;
typedef struct Gap80062578Transform { u8 _pad0[0x60]; Gap80062578Control current, target; } Gap80062578Transform;
extern u32 lbl_803CB890;
void fn_800B84AC(Gap80062578Control* dst, Gap80062578Control* a, Gap80062578Control* b, f32 weight);
void fn_800633AC(Gap80062578Control* control, f32 matrix[3][4], u32 flags);
void CTRLBuildMatrix_Flip(Gap80062578Control* control, f32 matrix[3][4], u32 flags);
void fn_80063028(Gap80062578Control* control, f32 matrix[3][4], u32 flags);
BOOL fn_800637DC(Gap80062578RenderObject* obj, Gap80062578Transform* transform, f32 matrix[3][4], f32 weight);
BOOL fn_80063718(Gap80062578RenderObject* obj, Gap80062578Transform* transform, f32 matrix[3][4], f32 weight);
s32 fn_800637BC(s32 arg0, Gap80062578Scene** scene);
s32 fn_800637D4(void);
s32 fn_800638B4(s32 arg0, Gap80062578Scene** scene);
void fn_800638CC(void);
typedef struct Gap80062578Slot {
    /* 0x00 */ u8 unk0[0xC];
    /* 0x0C */ u8 unkC[0xC];
    /* 0x18 */ s32 unk18;
    /* 0x1C */ u8 unk1C;
    u8 _pad1D[0x3];
} Gap80062578Slot;
typedef struct Gap80062578SlotTable {
    Gap80062578Slot slots[9];
    u8 _pad120[0x8];
} Gap80062578SlotTable;
extern Gap80062578SlotTable lbl_802E4BC0;
u8* memset(u8* memory, s32 value, u32 size);
void fn_80063958(s8 index);
void fn_800639BC(void);
typedef struct Gap80062578Vec { f32 x, y, z; } Gap80062578Vec;
/* Emitter parameter block (0x70 bytes); lbl_80108D48 is the template fn_80064430 scales. */
typedef struct Gap80062578Emitter {
    /* 0x00 */ s32 unk0;
    u8 _pad4[0x10];
    /* 0x14 */ f32 unk14[6]; /* scaled by the second factor */
    u8 _pad2C[0xC];
    /* 0x38 */ f32 unk38;    /* scaled by the second factor */
    u8 _pad3C[0x18];
    /* 0x54 */ f32 unk54[3]; /* scaled by the first factor */
    u8 _pad60[0x10];
} Gap80062578Emitter;
STATIC_ASSERT(sizeof(Gap80062578Emitter) == 0x70);
extern Gap80062578Emitter lbl_80108D48;
void* memcpy(void* dst, const void* src, unsigned long n);
/* gap_80027918 owns this; arguments from fn_80064430's call. */
void fn_8002B7F8(Gap80062578Vec* position, Gap80062578Emitter* emitter, s32 type);
void fn_80064430(Gap80062578Vec* position, s32 type, f32 scaleA, f32 scaleB);
f32 PSVECMag(Gap80062578Vec* v);
void fn_80064344(Gap80062578Vec* position, Gap80062578Vec* velocity);
#include "Unknown/minigame_records.h"
typedef struct MinigameRecordSeed {
    s32 score, sub, detail;
} MinigameRecordSeed;
typedef struct MinigameModeSeed {
    MinigameRecordSeed entries[5];
} MinigameModeSeed;
extern const MinigameModeSeed lbl_800E88C4[6], lbl_800E8A2C, lbl_800E8A68;
extern const u8 lbl_800E869C[32];
void fn_8006C398(Gap80069B08Lineup* player);
void fn_80064534(void);

#endif // !__UNKNOWN_gap_80062578_H_
