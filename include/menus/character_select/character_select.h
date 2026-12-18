#ifndef __MENUS_CHARACTER_SELECT_CHARACTER_SELECT_H_
#define __MENUS_CHARACTER_SELECT_CHARACTER_SELECT_H_

#include "mssbTypes.h"

void cssTransitionToNewScreen_maybe(void);
s32 css_challengeLineupPositionsValid(void);
void css_markLockedCharacters(void);
E(u8, BOOL) closeZMenu(u8 port);
void fn_2_3624(u8 team);
void fn_2_4970(u8 team, s32 charID);
void fn_2_5184(u8 port);
void fn_2_52CC(void);
void teamReady1(u8 port);
s32 fn_2_57E8(s32 arg0, s32 arg1);
void fn_2_57F0(u8 port, u16 held, u16 pressed, u16 repeat);
void css_rosterFromLineup(void);
void css_setLineupCursorDone(u8 port);
s32 fn_2_60D4(u8 port);
void css_leaveScreen(void);
void cssChangeScreens(void);
void cssSelectCPUDifficulty(void);
void characterSelectScreenControlable(void);
void fn_2_6784(void);
void css_loadChallengeSavedLineup(void);
void css_loadChallengeOpponentRoster(void);
void cssUnloadScreen(void);
void cssResetRosterStruct(void);
void css_hideCaptainModels(void);
void cssLoadingScreenRelated(void);
void css_reload(void);
s32 fn_2_8780(s32 arg0);
s32 fn_2_8794(s32 arg0, s32 arg1);
void css_moveDifficultyCursor(void);
void fn_2_893C(void);
void copyInfoToInMemRoster(void);
void css_backupRosterStats(u16 team);
void fn_2_95D8(void);
void css_restoreRosterStats(u16 team);
s32 fn_2_9F70(s8 port);
void fn_2_A040(s32 row, s32 slot, u8 team, u8 idx);
void fn_2_A1A0(u8 arg0, u8 arg1);
void fn_2_A288(void);
s32 css_teamsShareCharacter(void);
s32 css_teamsShareCharacterNotEmpty(void);
void fn_2_A6E0(void);
void cssSortCaptainChemistryOrder(u8 port);
void fn_2_AEE8(void);
void css_resetLineupOrder(void);
void fn_2_B508(void);
void fn_2_B66C(void);
void fn_2_B920(void);
void challengeSetRoster(void);
s8 fn_2_C324(s32 id);
void fn_2_C484(u8 team, s16 charID);
void fn_2_C698(u8 idx, u8 port);
void fn_2_C7DC(u8 slot, u8 team);
void fn_2_CA60(u8 slot, u8 team);
void fn_2_CCBC(void);
void fn_2_CCE0(u8 port);
void characterSelectBPress(s32 team);
void characterSelectAPress(int port);
void fn_2_EAE0(void);
void fn_2_EC34(void);
void fn_2_EC54(s32 port);
s32 characterSelectABDirectionInputs(u8 team, u16 held, u16 pressed, u16 repeat);
void randCharBasedOnClass(u8 port);
void randCharacter1(u8 port);
void randCharAlgo2(u8 port);
void cssRandomFillRoster(u8 port);
void characterSelectControls(u16 team);
void teamSelectScreenMain(void);

#endif // !__MENUS_CHARACTER_SELECT_CHARACTER_SELECT_H_
