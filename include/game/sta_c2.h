#ifndef __GAME_sta_c2_H_
#define __GAME_sta_c2_H_

#include "mssbTypes.h"
#include "UnknownHeaders.h"

extern u8 lbl_3_bss_A81C;

// Forward declaration for the dependency
void AnimateActorBones(void* boneData);
void fn_800B4CA0(void* boneData, f32 val);

// Struct at the first level of indirection
typedef struct BoneWrapper {
    void* boneData; // Offset 0x00
} BoneWrapper;


/* Skinned model reached through BoneWrapper::boneData (same layout sta_c6.c uses). */
typedef struct StaC2Bone {
    /* 0x00 */ u8 _pad0[0x1C];
    /* 0x1C */ Control ctrl;
    u8 _padCtrlEnd[0xEC - 0x1C - sizeof(Control)];
    /* 0xEC */ MtxPtr mtx;
} StaC2Bone;

typedef struct StaC2Model {
    /* 0x00 */ u8 _pad0[0x6];
    /* 0x06 */ u16 boneCount;
    /* 0x08 */ u8 _pad8[0x10];
    /* 0x18 */ StaC2Bone** bones;
} StaC2Model;

/* Object animated by fn_3_D1004 / fn_3_D173C: a Control followed by position, orientation and spin. */
typedef struct StaC2SpinObj {
    /* 0x00 */ Control ctrl;
    u8 _pad3C[0x74 - sizeof(Control)];
    /* 0x74 */ BoneWrapper* wrapper;
    u8 _pad78[0xA0 - 0x78];
    /* 0xA0 */ Vec pos;
    /* 0xAC */ Quaternion quat;
    u8 _padBC[0x4];
    /* 0xC0 */ f32 angle;
} StaC2SpinObj;

// Main structure passed to fn_3_CFA8C
typedef struct ActorObject {
    u8 _pad0[0x74];
    BoneWrapper* wrapper;       // Offset 0x74
    u8 _pad1[0x90 - 0x78];     // 0x78 to 0x8F
    u8 unk90_bit0 : 1;          // Offset 0x90, bit 7 (MSB = 0x80)
    u8 unk90_rest : 7;
    u8 _pad2[0x9c - 0x91];     // 0x91 to 0x9b
    BoneWrapper* wrapper9C;     // Offset 0x9c
    u8 _pad2b[0xa9 - 0xA0];    // 0xa0 to 0xa8
    u8 field_0xa9;              // Offset 0xa9
    u8 _pad3[0xB0 - 0xAA];     // 0xaa to 0xaf
    u8 state;                   // Offset 0xB0
    u8 _pad4[0xc0 - 0xB1];     // 0xb1 to 0xbf
    u8 field_0xc0;              // Offset 0xc0
    u8 field_0xc1;              // Offset 0xc1
    u8 _pad5a;                  // 0xc2
    u8 field_0xc3;              // Offset 0xc3
    u8 _pad5[0xca - 0xC4];     // 0xc4 to 0xc9
    u8 field_0xca;              // Offset 0xca
} ActorObject;

typedef struct StaC2RangeEntry {
    Vec pos;      /* 0x00 */
    u8 unk_0xC;   /* 13 = not drawn */
    u8 _padD;
    u8 unk_0xE;   /* draw group */
    u8 _padF;
    f32 rotY;     /* 0x10 */
    u8 _pad14[0x20 - 0x14];
    f32 posMin;   /* 0x20 */
    f32 posRange; /* 0x24 */
    f32 negMin;   /* 0x28 */
    f32 negRange; /* 0x2C */
    u8 _pad30[0x4];
} StaC2RangeEntry; /* size: 0x34 */

extern StaC2RangeEntry lbl_3_data_18364[6];

/* Partial view of StaC2D00D0Src (same object: pos 0xA0, unkBC, dir 0xD0, state 0xD1). */
typedef struct StaC2RangeObj {
    u8 _pad0[0x9C];
    u8 entryIdx; /* 0x9C */
    u8 _pad9D[0xA0 - 0x9D];
    Vec pos;     /* 0xA0 */
    u8 _padAC[0xBC - 0xAC];
    f32 unkBC;   /* 0xBC: swing speed, degrees per frame */
    u8 _padC0[0xCC - 0xC0];
    f32 unkCC;   /* 0xCC: release heading, degrees */
    s8 dir;      /* 0xD0 */
    u8 unkD1;    /* 0xD1: state */
} StaC2RangeObj;

typedef struct StaC2D24E8Arg {
    u8 _pad0[0xA0];
    Vec field_0xA0;
} StaC2D24E8Arg;

typedef struct StaC2EffectScaleSrc {
    u8 _pad0[0xBC];
    f32 scale; /* 0xBC */
} StaC2EffectScaleSrc;

typedef struct StaC2EffectOwner {
    u8 _pad0[0xA4];
    StaC2EffectScaleSrc* scaleSrc; /* 0xA4 */
} StaC2EffectOwner;

typedef struct StaC2EffectParent {
    u8 _pad0[0x20];
    StaC2EffectOwner* owner; /* 0x20 */
} StaC2EffectParent;

typedef struct StaC2Effect {
    u8 _pad0[0x4];
    Vec pos;           /* 0x04 */
    u8 _pad10[0xC];
    Vec basePos;       /* 0x1C */
    u8 _pad28[0x10];
    f32 scaleX;        /* 0x38 */
    f32 scaleY;        /* 0x3C */
    u8 colorR;         /* 0x40 */
    u8 colorG;         /* 0x41 */
    u8 colorB;         /* 0x42 */
    u8 alpha;          /* 0x43 */
    u8 _pad44[0x4];
    s16 timer;         /* 0x48 */
    s16 duration;      /* 0x4A */
} StaC2Effect;

void fn_3_CB8A8(struct StadiumObjectElem* e);
void fn_3_CBA9C(ActorObject* arg0);
void fn_3_CBC18(struct StaC2ChainObj* obj);
void fn_3_CBF80(struct StaC2ChainObj* obj);
void fn_3_CC1D4(void);
void fn_3_CC438(void);
void fn_3_CC5C4(struct StaC2ChainObj* obj);
void fn_3_CC81C(void);
void fn_3_CCC24(void);
void fn_3_CD958(void);
bool fn_3_CD968(Vec* pos, f32 w, f32 h);
void fn_3_CDB48(struct StaC2Particle* p, struct StaC2CDB48Src* src);
struct StaC2Particle;
void fn_3_CDD90(struct StaC2Particle* p);
struct StaC2CDB48Src;
BOOL fn_3_CDFA4(struct StaC2CDB48Src* em);
struct StaC2CDB48Src;
void fn_3_CE56C(struct StaC2CDB48Src* em, u8 idx);
void fn_3_CE8E4(void);
void fn_3_CE954(void);
void fn_3_CEBBC(VecXYZ* pos, s32 idx);
void fn_3_CEC98(void);
void fn_3_CED30(void);
void fn_3_CED34(void);
void fn_3_CED38(void);
void fn_3_CED3C(void);
struct StaC2Emitter;
BOOL fn_3_CEFA8(struct StaC2Emitter* em);
void fn_3_CF278(struct StadiumObjectElem* e, Vec pos);
void fn_3_CF72C(s32 idx);
void fn_3_CF92C(void);
void fn_3_CFA88(void);
void fn_3_CFA8C(ActorObject* actor);
void fn_3_CFAB4(StaC2Effect* effect, StaC2EffectParent* parent);
typedef struct StaC2BoneNode {
    u8 _pad0[0x1C];
    Control control;            /* 0x1C */
} StaC2BoneNode;

typedef struct StaC2BoneSet {
    u8 _pad0[0xC];
    StaC2BoneNode* node;        /* 0x0C */
} StaC2BoneSet;

typedef struct StaC2BoneActor {
    u8 _pad0[0x18];
    StaC2BoneSet* bones;        /* 0x18 */
} StaC2BoneActor;

typedef struct StaC2D00D0Src {
    Control control;            /* 0x00 */
    u8 _pad3C[0x74 - 0x3C];
    StaC2BoneActor** actor;     /* 0x74 */
    u8 _pad78[0x9C - 0x78];
    u8 idx;                     /* 0x9C */
    u8 _pad9D[0xA0 - 0x9D];
    Vec pos;                    /* 0xA0 */
    Quaternion quat;            /* 0xAC */
    f32 unkBC;                  /* 0xBC */
    f32 rotY;                   /* 0xC0 */
    f32 unkC4;                  /* 0xC4 */
    f32 unkC8;                  /* 0xC8 */
    u8 _padCC[0xD0 - 0xCC];
    s8 dir;                     /* 0xD0: swing direction, +1 / -1 */
    u8 state;                   /* 0xD1 */
} StaC2D00D0Src;

typedef struct StaC2D00D0Obj {
    Control control;            /* 0x00 */
    u8 _pad3C[0x90 - 0x3C];
    u8 flag90 : 1;              /* 0x90 */
    u8 flag90_rest : 7;
    u8 _pad91;
    u8 alpha;                   /* 0x92 */
    u8 _pad93[0xA0 - 0x93];
    StaC2D00D0Src* src;         /* 0xA0 */
    union {
        Control* follow;            /* 0xA4 */
        StaC2D00D0Src* followSrc;   /* 0xA4 */
    };
    u32 handle;                 /* 0xA8 */
} StaC2D00D0Obj;

typedef struct StaC2D0284Obj {
    Control control;            /* 0x00 */
    u8 _pad3C[0x90 - 0x3C];
    u8 flag90 : 1;              /* 0x90 */
    u8 flag90_rest : 7;
    u8 _pad91;
    u8 alpha;                   /* 0x92 */
    u8 _pad93[0xA0 - 0x93];
    StaC2D00D0Src* src;         /* 0xA0 */
    Vec base;                   /* 0xA4 */
    Vec offset;                 /* 0xB0 */
    f32 scale;                  /* 0xBC */
} StaC2D0284Obj;

BOOL fn_3_CFB44(struct StaC2Emitter* em);
void fn_3_CFD58(StaC2D00D0Obj* obj);
void fn_80033964(u32 handle);
void fn_3_D00CC(void);
void fn_3_D00D0(Control* ctrl);
void fn_3_D0280(void);
void fn_3_D0284(Control* ctrl);
void fn_3_D0490(void);
void fn_3_D0528(void);
s32 fn_3_D052C(void);
struct StaC2RangeObj;
void fn_3_D0534(struct StaC2RangeObj* obj);
f32 fn_3_D0854(StaC2RangeObj* obj);
void fn_3_D0918(void);
void fn_3_D1004(StaC2SpinObj* obj, f32 x, f32 y, f32 z, f32 rotY, f32 angle);
void fn_3_D1110(struct StaC2D00D0Src* obj);
void fn_3_D127C(void);
void fn_3_D1280(struct StaC2D1280Obj* obj);
void fn_3_D141C(struct StaC2D1280Obj* obj);
s32 fn_8005268C(void);
void fn_3_D173C(StaC2SpinObj* obj);
void fn_3_D196C(s32 idx);
typedef struct StadiumActorAnim {
    u8 _pad0[0x1A];  /* 0x00 */
    s16 unk1A;       /* 0x1A */
    u8 _pad1C[0x58 - 0x1C];
    s8 unk58;        /* 0x58 */
    u8 _pad59[0x5C - 0x59];
} StadiumActorAnim; /* size 0x5C */
void fn_80025EEC(struct StadiumActorAnim* anim, s32 arg1, s32 arg2);
void fn_3_D1AC4(ActorObject* arg0);
int fn_3_D249C(Struct_800D249C_Arg0 *param_1);
void fn_3_D24E8(StaC2D24E8Arg* arg0, s32 arg1);
typedef struct {
    u8 _pad0[0xA0];
    VecXYZ pos; /* 0xA0 */
} StaC2Object;

VecXYZ* fn_3_D2684(StaC2Object* obj);
void fn_3_D278C(struct StaC2ChainObj* obj);
void fn_3_D2A0C(void);
void fn_3_D30D0(struct StaC2ChainObj* obj);
void fn_3_D36B0(struct StaC2ChainObj* obj);
void fn_3_D3880(struct StaC2ChainObj* obj);
void fn_3_D3CDC(struct StaC2ChainObj* obj);
void fn_3_D3F54(void);
void fn_3_D4E00(struct StaC2PlacedObj* obj);
typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    Vec unkC[2];   /* 0x0C: position now, position last substep */
    Vec unk24;     /* 0x24: velocity */
    Vec unk30;     /* 0x30: accumulated force */
    u32 unk3C;     /* 0x3C: nonzero = pinned end */
} StaC2D501CEntry; // size: 0x40

typedef struct StaC2D1280Obj {
    Control control;            /* 0x00 */
    u8 _pad3C[0x9C - 0x3C];
    u8 unk9C;                   /* 0x9C: object number */
    u8 _pad9D[0xA0 - 0x9D];
    Vec pos;                    /* 0xA0 */
    StaC2D501CEntry* endA;      /* 0xAC */
    StaC2D501CEntry* endB;      /* 0xB0 */
    u8 timer;                   /* 0xB4 */
} StaC2D1280Obj;
typedef struct StaC2ChainParams {
    f32 unk0;  /* 0x00 */
    f32 unk4;  /* 0x04 */
    f32 unk8;  /* 0x08 */
    f32 unkC;  /* 0x0C */
    f32 unk10; /* 0x10 */
    f32 unk14; /* 0x14 */
    f32 unk18; /* 0x18 */
    f32 unk1C; /* 0x1C */
    s32 unk20; /* 0x20 */
    f32 unk24; /* 0x24 */
} StaC2ChainParams; // size: 0x28

struct DrawingSceneStruct;
/* The unit's file statics as MWCC addresses them from one base register (lbl_3_bss_A018). Each named field is
 * also a symbol of its own (lbl_3_bss_A81C, _A820, _A898, _A8A4, _A8A8, _A8D0) for the functions that load it directly. */
typedef struct StaC2Bss_A018 {
    u8 unk_0x0;                             /* 0x000 */
    u8 _pad1[0x804 - 0x1];
    u8 unk_0x804;                           /* 0x804: scene queue needs removing (lbl_3_bss_A81C) */
    u8 _pad805[0x808 - 0x805];
    VecXYZ unk_0x808[10];                   /* 0x808: world positions of the ten markers (lbl_3_bss_A820) */
    u8 unk_0x880[12];                       /* 0x880: marker states, 0 off / 1 start / 2 shown (lbl_3_bss_A898) */
    struct DrawingSceneStruct* unk_0x88C;   /* 0x88C: marker scene (lbl_3_bss_A8A4) */
    StaC2ChainParams unk_0x890;             /* 0x890: chain simulation constants (lbl_3_bss_A8A8) */
    StaC2D501CEntry unk_0x8B8[20];          /* 0x8B8: chain links (lbl_3_bss_A8D0) */
} StaC2Bss_A018;
extern StaC2Bss_A018 lbl_3_bss_A018;

typedef struct StaC2ChainObj {
    Control control;            /* 0x00 */
    u8 _pad3C[0x8C - 0x3C];
    struct StadiumActorAnim* anim; /* 0x8C */
    u8 flag90 : 1;              /* 0x90 */
    u8 flag90_rest : 7;
    u8 _pad91[0x99 - 0x91];
    u8 unk99;                   /* 0x99 */
    u8 _pad9A[0xA0 - 0x9A];
    Vec pos;                    /* 0xA0 */
    f32 velX;                   /* 0xAC */
    f32 velY;                   /* 0xB0 */
    f32 velZ;                   /* 0xB4 */
    Vec* home;                  /* 0xB8: point it hops back to */
    f32 unkBC;                  /* 0xBC: heading of the lunge, degrees */
    f32 angle;                  /* 0xC0 */
    StaC2D501CEntry* entries;   /* 0xC4 */
    s16 unkC8;                  /* 0xC8: lunges left */
    u8 unkCA;                   /* 0xCA */
    u8 unkCB;                   /* 0xCB */
    u8 unkCC;                   /* 0xCC */
} StaC2ChainObj;

void fn_3_CBAFC(StaC2ChainObj* obj);
void fn_3_D2220(StaC2ChainObj* obj);
InMemBallType* fn_3_D233C(StaC2ChainObj* obj);
s8 fn_3_D255C(StaC2ChainObj* obj);

typedef struct StaC2PlaceEntry {
    Vec pos;        /* 0x00 */
    u8 _padC[0x4];
    Vec rotA;       /* 0x10 */
    Vec rotB;       /* 0x1C */
    u8 _pad28[0x30 - 0x28];
    u8 unk30;       /* 0x30: which side its chain is anchored on */
    u8 _pad31[0x34 - 0x31];
} StaC2PlaceEntry; /* size: 0x34 */

extern StaC2PlaceEntry lbl_3_data_182C8[3];

typedef struct StaC2PlacedObj {
    Control control;            /* 0x00 */
    u8 _pad3C[0x8C - 0x3C];
    struct StadiumActorAnim* anim; /* 0x8C */
    u8 flag90 : 1;              /* 0x90 */
    u8 flag90_rest : 7;
    u8 _pad91[0x99 - 0x91];
    u8 unk99;                   /* 0x99 */
    u8 _pad9A[0x9C - 0x9A];
    u8 idx;                     /* 0x9C */
    u8 _pad9D[0xA0 - 0x9D];
    Vec pos;                    /* 0xA0 */
    u8 _padAC[0xC0 - 0xAC];
    f32 angle;                  /* 0xC0 */
    StaC2D501CEntry* entries;   /* 0xC4 */
    s16 unkC8;                  /* 0xC8 */
    u8 unkCA;                   /* 0xCA */
    u8 unkCB;                   /* 0xCB */
    u8 _padCC;
    u8 unkCD;                   /* 0xCD */
} StaC2PlacedObj;

void fn_3_D4780(StaC2PlacedObj* obj);
void fn_3_D4CA4(StaC2PlacedObj* obj);

typedef struct StaC2Particle {
    struct StaC2Particle* next; /* 0x00 */
    Vec pos;        /* 0x04 */
    Vec vel;        /* 0x10 */
    union {
        struct {
            f32 unk1C;  /* 0x1C */
            f32 unk20;  /* 0x20 */
            f32 unk24;  /* 0x24 */
        };
        Vec origin;     /* 0x1C */
    };
    f32 unk28;      /* 0x28 */
    f32 unk2C;      /* 0x2C */
    u8 _pad30[0x38 - 0x30];
    f32 unk38;      /* 0x38 */
    f32 unk3C;      /* 0x3C */
    u8 unk40[0x43 - 0x40]; /* 0x40 */
    u8 unk43;       /* 0x43 */
    u8 _pad44[0x48 - 0x44];
    s16 unk48;      /* 0x48 */
    s16 unk4A;      /* 0x4A */
    u8 unk4C;       /* 0x4C: index in its emitter */
    u8 unk4D;       /* 0x4D */
    u8 unk4E;       /* 0x4E */
    u8 unk4F;       /* 0x4F */
    u8 unk50;       /* 0x50 */
} StaC2Particle;

typedef struct StaC2Emitter {
    u8 _pad0[0xC];
    StaC2Particle* particles; /* 0x0C */
    s32 unk10;                /* 0x10 */
    u8 _pad14[0x18 - 0x14];
    s32 unk18;                /* 0x18: frames left */
    u8 _pad1C[0x20 - 0x1C];
    StaC2D00D0Obj* owner;     /* 0x20 */
} StaC2Emitter;

/* Task object of fn_3_CDFA4. Shares 0x0C / 0x10 with StaC2Emitter (the fn_3_CEFA8 / fn_3_CFB44 task object). */
typedef struct StaC2CDB48Src {
    u8 _pad0[0xC];
    StaC2Particle* particles; /* 0x0C */
    s32 unk10;      /* 0x10 */
    u8 _pad14[0x18 - 0x14];
    Vec pos;        /* 0x18 */
    u8 unk24;       /* 0x24: emitter number */
    u8 unk25;       /* 0x25 */
} StaC2CDB48Src;

void fn_8003403C(f32 a, f32 b);
void fn_80033CC8(StaC2Particle* obj, s32 arg1);
void fn_3_CED40(StaC2Particle* obj, s32 arg1);
void fn_3_CEE5C(StaC2Particle* obj, s32 arg1);

typedef struct StaC2CF930Anim {
    u8 _pad0[0xC];
    f32 curFrame;   /* 0x0C */
    f32 speed;      /* 0x10 */
    u8 _pad14[0x24 - 0x14];
    u16 numFrames;  /* 0x24 */
} StaC2CF930Anim;

typedef struct StaC2CF930Link {
    u8 _pad0[0x8];
    void* active;   /* 0x08 */
} StaC2CF930Link;

typedef struct StaC2CF930Obj {
    Control control;            /* 0x00 */
    u8 _pad3C[0x8C - 0x3C];
    StaC2CF930Anim* anim;       /* 0x8C */
    u8 flag90 : 1;              /* 0x90 */
    u8 flag90_rest : 7;
    u8 _pad91;
    u8 alpha;                   /* 0x92 */
    u8 _pad93[0x9C - 0x93];
    u8 posIdx;                  /* 0x9C */
    u8 _pad9D[0xA0 - 0x9D];
    StaC2CF930Link* link;       /* 0xA0 */
} StaC2CF930Obj;

typedef struct StaC2Vec4 {
    f32 x;
    f32 y;
    f32 z;
    u8 unk_0xC;   /* 13 = not drawn */
    u8 _padD;
    u8 unk_0xE;   /* draw group */
    u8 _padF;
} StaC2Vec4;

extern StaC2Vec4 lbl_3_data_18730[27];

typedef struct StaC2PairEntry {
    Vec pos;      /* 0x00 */
    u8 unk_0xC;   /* 13 = not drawn */
    u8 _padD;
    u8 unk_0xE;   /* draw group */
    u8 _padF;
    u8 _pad10[0x1C - 0x10];
} StaC2PairEntry;
STATIC_ASSERT(sizeof(StaC2PairEntry) == 0x1C);

extern StaC2PairEntry lbl_3_data_1849C[11];

void fn_3_CF930(StaC2CF930Obj* obj);

typedef struct StaC2D1848Wrapper {
    void* boneData;     /* 0x00 */
    u8 _pad4[0x59 - 0x4];
    u8 unk59;           /* 0x59 */
    u8 _pad5A[0x5C - 0x5A];
    f32 unk5C;          /* 0x5C */
} StaC2D1848Wrapper;

typedef struct StaC2D1848Obj {
    u8 _pad0[0x74];
    StaC2D1848Wrapper* wrapper; /* 0x74 */
    u8 _pad78[0x90 - 0x78];
    u8 flag90 : 1;              /* 0x90 */
    u8 flag90_rest : 7;
    u8 _pad91[0x9C - 0x91];
    u8 idx;                     /* 0x9C */
    u8 _pad9D[0xA0 - 0x9D];
    f32 frame;                  /* 0xA0 */
    f32 speed;                  /* 0xA4 */
    u8* trigger;                /* 0xA8 */
    u8 timer;                   /* 0xAC */
} StaC2D1848Obj;

void fn_3_D1848(StaC2D1848Obj* obj);
void fn_3_D1B24(StaC2ChainParams* params, StaC2D501CEntry* entries, s32 count, Vec* force);
void fn_3_D1F2C(StaC2ChainParams* params, StaC2D501CEntry* entries, s32 count, Vec* force, StaC2ChainObj* obj);
void fn_3_CC354(StaC2D501CEntry* entries);
void fn_3_D501C(StaC2D501CEntry* entries);
void fn_3_D511C(void);
s32 fn_3_D53C0(u8 arg0);


s32 fn_3_D5444(unknown_tri_compare* a, unknown_tri_compare* b);
s32 fn_3_D5470(f32* a, f32* b);
void fn_3_D5494(Mtx m);
void fn_3_D55EC(void);
/* The 0x44-byte control copies use ControlExt (C3/control.h). */

void fn_3_D5B6C(s32* count);
void fn_3_D5C8C(s32* count);
void fn_3_D5E80(s32* count);
void fn_3_D60C0(s32* count);
void fn_3_D62F0(s32* count);
void fn_3_D6514(void);
void fn_3_D67CC(void);

// No local headers needed.
#endif // !__GAME_sta_c2_H_
