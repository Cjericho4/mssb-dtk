#ifndef __GAME_PITCHING_PITCHER_H_
#define __GAME_PITCHING_PITCHER_H_

#include "mssbTypes.h"

BOOL startLiveBallIfRunnerLeavesEarly(void);
BOOL waitingForPitch_checkForPickoffs(void);
void fn_3_6FA28(void);
void fn_3_6FB98(void);
void setHitByPitchDeflection(void);
void handleHitByPitch(void);
void fn_3_70280(void);
void pitchCall(void);
BOOL isPitchXInStrikeZone(f32 x);
void checkPitchAtStrikePlane(int plane);
int estimateXAndFrameAtBatterZ(f32* outX, f32 z, BOOL applyCurve);
void eggPitch_setNextBounce(void);
void bulletPitch_updateLoop(void);
void updatePitchXParabola(void);
void fn_3_70B94(void);
void pitchCurve(void);
void pitchInAirFunction(void);
void pitchSetPhysicsConstants(void);
void adjustPitchCurveSpeedCursedBall(void);
void pitchBeingReleased(void);
void handleHPBORRunnerAdvance(void);
void resetBatterCount(void);
void resetCounter(void);
void advanceForcedRunnersOnHitByPitch(void);
void recordBatterOut(void);
void endAtBatNonHit(void);
void fn_3_73DE8(void);
void fn_3_73F2C(void);
void initPitchStartCurve(void);
void setNonCaptainStarPitchTypeCode(void);
void pitchingWindUpFunction(void);
void pitcherMovementOnMound(void);
void waitingForPitch(void);
void resetPitcherToPrePitch(void);
void pitcherAITransitionFromPrePitchToWindup(u8 state);
BOOL loadPitcherActor(void);
void setDefaultInMemPitcher(void);
void resetPitcherValuesBetweenBatters(int flag);
void resetInMemPitcher(void);
void setPitchingConstants(void);
void atBat_Pitcher(void);

#endif // !__GAME_PITCHING_PITCHER_H_
