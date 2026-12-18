#ifndef __DEBUG_BAT_SIM_H_
#define __DEBUG_BAT_SIM_H_

#include "mssbTypes.h"

struct MenuDescendState;
struct DebugCamState;

void batSim_controlCamera(struct DebugCamState *arg0, u32 arg1, u32 arg2, s32 arg3, u8 *arg4);
void batSim_resetCamera(void *arg0);
s32 batSim_toggleSimMode(struct MenuDescendState *arg0, u16 arg1);
s32 batSim_menuSelect(struct MenuDescendState *arg0);
void batSim_openMenu(struct MenuDescendState *arg0, s32 arg1, const char *arg2);
void batSim_drawBat(void *arg0);
void batSim_step(void);
void batSim_initBat(void *cam);
void batSim_draw(void *arg0);
void batSim_handleInput(void *arg0);
void batSim_update(void);
void batSim_exit(void);
void batSim_init(void);

#endif // !__DEBUG_BAT_SIM_H_
