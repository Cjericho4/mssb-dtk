#ifndef GAME_LINE_PHYSICS_H
#define GAME_LINE_PHYSICS_H

#include "mssbTypes.h"
#include "Dolphin/vec.h"

typedef struct Gap80035DD4Physics {
    /* 0x00 */ f32 restLength;
    /* 0x04 */ f32 floorCorrection;
    /* 0x08 */ f32 stiffness;
    /* 0x0C */ f32 damping;
    /* 0x10 */ f32 floorFriction;
    /* 0x14 */ f32 drag;
    /* 0x18 */ f32 dt;
    /* 0x1C */ f32 dtSq;
    /* 0x20 */ s32 steps;
    /* 0x24 */ f32 inverseTwoDt;
} Gap80035DD4Physics;
typedef struct ChallengeLinePoint {
    f32 mass;
    f32 invMass;
    f32 radius;
    Vec position;
    Vec previousPosition;
    Vec velocity;
    Vec force;
    u32 pinned;
} ChallengeLinePoint;
STATIC_ASSERT(sizeof(ChallengeLinePoint) == 0x40);

void fn_80038E2C(Gap80035DD4Physics* phys);
void fn_800387B0(Gap80035DD4Physics* physics, ChallengeLinePoint* points, s32 count, Vec* impulse);
void fn_80038B48(Gap80035DD4Physics* physics, ChallengeLinePoint* points, s32 count, Vec* impulse);
ChallengeLinePoint* fn_80038CD0(s32 count, Gap80035DD4Physics* physics, ChallengeLinePoint* points,
                                f32 radius, f32 mass);

#endif
