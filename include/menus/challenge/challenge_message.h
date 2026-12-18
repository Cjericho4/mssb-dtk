#ifndef __MENUS_CHALLENGE_CHALLENGE_MESSAGE_H_
#define __MENUS_CHALLENGE_CHALLENGE_MESSAGE_H_

#include "mssbTypes.h"

void fn_2_4D960(void);
void fn_2_4DC24(void);
void fn_2_4DEE8(void);
void fn_2_4E1C0(void);
void fn_2_4E7A4(void);
void restoreMenuHeapMarks(void);
void saveMenuHeapMarks(void);
void removeSceneElements(void *node);
void addSceneElements(void *node, const void *descriptors);
void fn_2_4E898(void);
void fn_2_4E8BC(void);
void fn_2_4E8E0(void);
void fn_2_4E904(void);
void fn_2_4E928(void);
void fn_2_4E94C(void);
BOOL loadMenuFont(void);
BOOL loadChallengeCaptainFiles(void);
BOOL loadChallengeTextures(void);
BOOL loadStadiumPreviews(void);
BOOL loadMenuBars(void);
BOOL fn_2_4EB64(void);
s16 menuMessage_step(void);

#endif // !__MENUS_CHALLENGE_CHALLENGE_MESSAGE_H_
