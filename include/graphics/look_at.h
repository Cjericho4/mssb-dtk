#ifndef __GRAPHICS_LOOK_AT_H_
#define __GRAPHICS_LOOK_AT_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"

void makeLookAtMatrix(Mtx m, Vec* camPos, Vec* camUp, Vec* target);

#endif // !__GRAPHICS_LOOK_AT_H_
