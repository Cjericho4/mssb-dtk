#ifndef __GAME_BALL_BALL_VISUALS_H_
#define __GAME_BALL_BALL_VISUALS_H_

#include "mssbTypes.h"
#include "main/ui/File_0x80034e20.h"

void ballTrail_initTextures(TextureHeader* textures);
void ballTrail_startFade(u16 frames);
void setupBallTrailEffect(int type, u16 duration);
void ballTrail_update(void);
void ballAnimationSubFun4(void);
void displayBallTrail(void);
void ballSpinSetting(void);
void clearAnimationRelatedPointers(void);
void fn_3_6916C(void);
void ballAnimationSubFun3(void);
void ballAnimationSubFun2(void);
void ballAnimationSubFun1(BOOL visible);
void ballAnimations(void);
void spawnContactWordSprite(void);
void AnimBlr(void);
void fn_3_6A254(void);
void fn_3_6A258(void);
void resetAnimationRelatedPointers(void);

#endif // !__GAME_BALL_BALL_VISUALS_H_
