#ifndef __GAME_CAMERA_CAMERA_H_
#define __GAME_CAMERA_CAMERA_H_

#include "mssbTypes.h"
#include "static/UnknownHomes_Static.h"

void camera_shakeCallback(camera_803c639c_s*);
void camera_stopShake(void);
void camera_startShake(void);
void camera_markBigPlayFrame(void);
void camera_markStoredOuts(void);
void camera_markHitAngle(void);
void fn_3_14F24(void);
void camera_markBigPlayFielder(void);
void fn_3_14FC8(void);
void camera_markRunnerScored(void);
void fn_3_150C0(void);
void camera_markRunnerAdvance(int arg);
void camera_markBodyCheck(int arg);
void camera_markBallHeld(int arg);
void camera_markDeadBall(int arg);
void camera_markPredictedHit(int arg);
void camera_markContact(int arg);
void camera_markSwingStart(int arg);
void camera_markPitchRelease(int arg);
void assignFrameCountersToAPointer(void);
void camera_checkReplayEvents(void);
void fn_3_15D28(void);
void camera_requestReplay(void);
void fn_3_15D7C(u8 b);
void resetSomeStruct(void);
void fn_3_15F18(void);
void fn_3_15F38(void);
void fn_3_15F74(void);
void pauseMenuCameraAngle(void);
void fn_3_15FD0(void);
void fn_3_15FF0(void);
void fn_3_16014(void);
void fn_3_16034(void);
void fn_3_16058(void);
void fn_3_161C0(void);
void fn_3_16328(void);
int camera_getMinigameSceneOffset(void);
BOOL projectWorldToScreen(int* outX, int* outY, BOOL r5, f32 pX, f32 pY, f32 pZ);
void fn_3_166F4(void);
void fn_3_16900(void);
void fn_3_16BA0(void);
void bOD_Cam_liveBall(void);
void camera_bobombDerbyLiveBall(void);
void fn_3_17110(void);
void fn_3_1731C(void);
void fn_3_17760(void);
void fn_3_17804(void);
void camera_loadMinigameHomePlateView(void);
void camera_matchLiveBall_regular_replay(void);
void fn_3_17B2C(void);
void gameplay_Camera(void);
void cameraRelated(void);
void fn_3_18FF8(void);
void fn_3_193E8(void);
void fn_3_195BC(void);
void fn_3_19770(void);
void fn_3_197E8(void);
void fn_3_19B3C(int arg, f32* arg2);
void fn_3_19CB0(s16 arg);
void fn_3_19FA4(void);
void camera_zoomInDuringFielderAction_slide_clamber_wallJump(u8 arg4, u16 arg5, f32 arg1, f32 arg2, f32 arg3);
void fn_3_1AEB8(void);
void fn_3_1B17C(void);
void camera_match_setMovement(void);
void matchCamera_setPastAndCurrentTarget(void);
void fn_3_1C0B0(void);
void fn_3_1C130(void);
void camera_matchLiveBall(void);
void fn_3_1C684(void);
u8 fn_3_1C898(void);
void fn_3_1C8A8(void);
void fn_3_1C8AC(BOOL b);
void fn_3_1CAC0(void);
void fn_3_1CBCC(void);
void fn_3_1CCC8(void);
void cameraControl(void);

#endif // !__GAME_CAMERA_CAMERA_H_

// Camera state defined in camera.c. Its types live in game/UnknownHomes_Game.h,
// which includes this header at its end; this block is outside the include
// guard so it is declared whichever of the two headers comes first.
#if defined(__UNKNOWN_HOMES_GAME_H_) && !defined(__GAME_CAMERA_CAMERA_GLOBALS_)
#define __GAME_CAMERA_CAMERA_GLOBALS_
extern inMemCamera *g_pCamera;
extern inMemCamera g_Camera;
extern lbl_3_common_bss_DE94_s unkStructPtr;
#endif
