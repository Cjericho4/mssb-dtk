#ifndef __FRONTEND_MB_SUBFUNC_H_
#define __FRONTEND_MB_SUBFUNC_H_

#include "mssbTypes.h"

/* Captain icons occupy indices 0 to 11. Regular moves start at 1. */
static inline int regularStarIconIndex(u8 move) {
    return (move + 11) & 0xFF;
}

int translateStarPitchHitIndex(u8 starHitType);
int translateStarPitch(int starPitch);
int translateStarSwing(int starSwing);
int fn_80064918(s16 charID);
void setPortOfEachPlayer(void);
void setDemoMatchSettings(void);
void unsure_FillRosterPositions(u8 team);
void characterSelectScreen(u8 team);
void fn_80066EAC(u8 team);
void fn_800670A0(u8 arg0);
void selectRandomStadium(void);
u8 teamClassTypeLogos(int team, int captain);
u8 teamCompositionLogos(int team, int captain);
void teamLogoDetermination(int team);
s16 fn_80067AC8(s16 charID, s8 col);
u8 addRemoveCharVariantRelated(u8 port, u8 charID, u8 flag);
void fn_80067C48(u8 team);
void DraftRandomTeamDemo(u8 team);
void fn_800684A4(void);
BOOL fn_80068514(u32 frames, u32 target);
BOOL fn_8006862C(u32 frames, u32 target);
void playMenuStream(u8 index);
void playStream(u8 streamId);
void unknownSettingTeamValues(void);
BOOL loadTestTextFile(void);
void setCaptainLocInRoster(void);
int findCharacterID(int charID);

#endif // !__FRONTEND_MB_SUBFUNC_H_
