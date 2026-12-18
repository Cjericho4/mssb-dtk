#ifndef __GAME_HUD_OUTS_INDICATOR_H_
#define __GAME_HUD_OUTS_INDICATOR_H_

#include "mssbTypes.h"
#include "main/system/scene_task_list.h"

void outsIndicator_init(void);
void outsIndicator_setLamps(DrawingSceneStruct *node);
void outsIndicator_update(void);

#endif // !__GAME_HUD_OUTS_INDICATOR_H_
