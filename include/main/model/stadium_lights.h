#ifndef __MODEL_STADIUM_LIGHTS_H_
#define __MODEL_STADIUM_LIGHTS_H_

#include "main/model/character_lighting.h"
#include "Dolphin/GX/GXTypes.h"

typedef struct _StadiumLightParams {
    LightParams lights[4];
    GXColor ambient;
} StadiumLightParams;

extern StadiumLightParams inputParams[14];

#endif // !__MODEL_STADIUM_LIGHTS_H_
