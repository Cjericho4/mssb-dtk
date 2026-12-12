#ifndef __GAME_STATS_RESULT_STATS_H_
#define __GAME_STATS_RESULT_STATS_H_

#include "mssbTypes.h"

typedef struct {
    /* 0x0 */ u8 winningPitcher;
    /* 0x1 */ u8 goAheadRbiHit;
    /* 0x2 */ u8 homeRun;
    /* 0x3 */ u8 batterStat22;
    /* 0x4 */ u8 goAheadRbiOther;
    /* 0x5 */ u8 bigPlay;
    /* 0x6 */ u8 strikeout;
    /* 0x7 */ u8 rbi;
    /* 0x8 */ u8 hitOrWalk;
    /* 0x9 */ u8 stolenBase;
    /* 0xA */ u8 _0A[2];
} MVPPointWeights; // size: 0xC

extern MVPPointWeights mvpPointWeights;

void MVPCalculation(void);
void winningPitcher(void);
void endOfGameStats_MVP(void);
void steal_pickoff_incrementSteal_runsStats(void);
void fn_3_76C78(void);
void updateStatsBasedOnABResult(int rosterID, int result, int fielder, int rbis);

#endif // !__GAME_STATS_RESULT_STATS_H_
