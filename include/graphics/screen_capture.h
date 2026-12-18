#ifndef __GRAPHICS_SCREEN_CAPTURE_H_
#define __GRAPHICS_SCREEN_CAPTURE_H_

#include "mssbTypes.h"

void* GetUITexture(void);
void* returnTexture(void);
void fn_80039AC0(void);
void captureBlurFrame(void);
void fn_8003A144(void);
void startScreenCaptureTask(void);
void fn_8003A2EC(void);

#endif // !__GRAPHICS_SCREEN_CAPTURE_H_
