#ifndef __UNKNOWN_FILE_0X8001A6B0_H_
#define __UNKNOWN_FILE_0X8001A6B0_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"
#include "game/stadium/stadium_framework.h"

struct ActorObjectTable;
struct _ShadowState;

void challengeMapRelated(void);

BOOL practice_loadAllGraphics(int team);
void fn_800188C0(void);
void fn_8001AAF0(struct ActorObjectTable** table, struct _ShadowState* state);
void fn_8001AB10(StadiumModel *model, Mtx m);
void fn_8001F8A4(void);

#endif // !__UNKNOWN_FILE_0X8001A6B0_H_
