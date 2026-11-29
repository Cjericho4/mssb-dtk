#ifndef GAME_MATERIAL_CALLBACK_H
#define GAME_MATERIAL_CALLBACK_H

#include "Dolphin/GX/GXEnum.h"

typedef void (*MaterialTevCallback)(GXTevStageID stage, GXIndTexStageID indirectStage,
                                    GXIndTexMtxID matrix, GXTexCoordID coord, GXTexMapID texture);

void fn_800B996C(MaterialTevCallback callback);

#endif
