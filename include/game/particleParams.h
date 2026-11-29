#ifndef GAME_PARTICLE_PARAMS_H
#define GAME_PARTICLE_PARAMS_H
#include "mssbTypes.h"
typedef struct ParticleParamsVec { f32 x, y, z; } ParticleParamsVec;
typedef struct ParticleSpawnParams {
    s32 unk0, texture, count, duration;
    ParticleParamsVec velocity;
    f32 velocityScale;
    ParticleParamsVec acceleration;
    f32 accelerationScale;
    f32 unk30, unk34;
    s32 startAlpha, endAlpha;
    ParticleParamsVec pos;
    u8 color[3];
    u8 _pad4F;
} ParticleSpawnParams;
STATIC_ASSERT(sizeof(ParticleSpawnParams) == 0x50);
#endif
