#ifndef GAME_LINE_PHYSICS_H
#define GAME_LINE_PHYSICS_H

#include "mssbTypes.h"

typedef struct Gap80035DD4Physics {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 dt;
    /* 0x1C */ f32 dtSq;
    /* 0x20 */ s32 steps;
    /* 0x24 */ f32 unk24;
} Gap80035DD4Physics;
typedef struct ChallengeLinePoint {
    f32 mass;
    f32 invMass;
    f32 radius;
    struct { f32 x, y, z; } position, previousPosition;
    u8 _pad24[0x18];
    s32 pinned;
} ChallengeLinePoint;
STATIC_ASSERT(sizeof(ChallengeLinePoint) == 0x40);

ChallengeLinePoint* fn_80038CD0(s32 count, Gap80035DD4Physics* physics, ChallengeLinePoint* points,
                                f32 radius, f32 mass);

#endif
