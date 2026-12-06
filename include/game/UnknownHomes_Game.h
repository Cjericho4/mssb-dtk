#ifndef __UNKNOWN_HOMES_GAME_H_
#define __UNKNOWN_HOMES_GAME_H_

#include "mssbTypes.h"
#include "Dolphin/pad.h"
#include "Dolphin/vec.h"
#include "math.h"

#define SINF(x) ((f32)sin(x))
#define COSF(x) ((f32)cos(x))
#define ATAN2F(y, x) ((f32)atan2((y), (x)))
#define ABS(x) ((x) < 0 ? -(x) : (x))

#define BATTER_MAX_CHARGE (1.f)
#define BATTER_MIN_CHARGE (0.f)
#define PLAYERS_PER_TEAM (9)
#define TEAMS_PER_GAME (2)

typedef struct _VecXZ {
    f32 x, z;
} VecXZ;

typedef struct _VecXYZ {
    f32 x, y, z;
} VecXYZ;

typedef struct _Orientationf {
    s16 yaw, pitch, roll;
} Orientationf;

typedef struct _InMemBatterType {
    /*0x00*/ VecXZ batterPos;
    /*0x08*/ VecXYZ batPosition; // with x offset
    /*0x14*/ u8 _14[0x10];
    /*0x24*/ VecXYZ hitContactPos;
    /*0x30*/ f32 rightNiceThreshold;
    /*0x34*/ f32 rightPerfectThreshold;
    /*0x38*/ f32 leftPerfectThreshold;
    /*0x3C*/ f32 leftNiceThreshold;
    /*0x40*/ f32 contactQualityAbsolute;
    /*0x44*/ f32 contactQuality;
    /*0x48*/ f32 predictedPitchXWhenBallReachesBatter;
    /*0x4C*/ VecXYZ batPosition2;
    /*0x58*/ f32 chargeUp;
    /*0x5C*/ f32 chargeDown;
    /*0x60*/ s16 rosterID;
    /*0x62*/ E(s16, CHAR_ID) charID;
    /*0x64*/ s16 charIDForScoutFlagMission;
    /*0x66*/ s16 framesSinceStartOfSwing;
    /*0x68*/ s16 frameSwung;
    /*0x6A*/ s16 framesBuntHeld;
    // min Frames Until Can Swing Again: [0]slap [1]charge/Star
    /*0x6C*/ s16 frameDelay[2];
    /*0x70*/ s16 frameFullyCharged;
    /*0x72*/ s16 frameChargeDownBegins;
    /*0x74*/ s16 chargeFrames;
    /*0x76*/ s16 _76;
    /*0x78*/ u8 aiControlledInd;
    /*0x79*/ u8 aiLevel;
    /*0x7A*/ u8 easyBatting;
    /*0x7B*/ E(u8, BATTING_HAND) batterHand;
    /*0x7C*/ u8 hitPower_raw[2];
    /*0x7E*/ u8 contactSize_raw[2];
    /*0x80*/ u8 hitPower_capped[2];
    /*0x82*/ u8 contactSize_capped[2];
    /*0x84*/ u8 buntingContactSize;
    /*0x85*/ u8 trajectoryPushPull;
    /*0x85*/ u8 trajectoryHighLow;
    /*0x87*/ u8 captainStarHitPitch;
    /*0x88*/ E(u8, REGULAR_STAR_SWING) noncaptainStarSwing;
    /*0x89*/ E(u8, CHARACTER_CLASS) characterClass;
    /*0x8A*/ bool trimmedBat;
    /*0x8B*/ E(u8, BAT_CONTACT_TYPE) hitGeneralType;
    /*0x8C*/ u8 _8C;
    /*0x8D*/ u8 swingInd;
    /*0x8E*/ u8 isBunting;
    /*0x8F*/ E(u8, BUNT_STATUS) buntStatus;
    /*0x90*/ u8 missedBuntStatus;
    /*0x91*/ u8 contactMadeInd;
    /*0x92*/ E(u8, HIT_CONTACT_TYPE) contactType;
    /*0x93*/ u8 hitByPitch;
    /*0x94*/ E(u8, HIT_TRAJECTORY) hitTrajectory;
    /*0x95*/ u8 _95; // always0_cutHitPowerInHalf
    /*0x96*/ u8 _96;
    /*0x97*/ u8 displayContactSprite; // displays nice/perfect on screen
    /*0x98*/ u8 _98;
    /*0x99*/ E(u8, DID_SWING_TYPE) missSwingOrBunt;
    /*0x9A*/ u8 noSwingAnimationInd;
    /*0x9B*/ u8 Stored_Frame_SwingContact_SinceMiss;
    /*0x9C*/ u8 _9C;
    /*0x9D*/ E(u8, CHARGE_SWING_STAGE) chargeStatus;
    /*0x9E*/ bool isFullyCharged;
    /*0x9F*/ u8 countUpUntilChargeEnables;
    /*0xA0*/ bool didNonCaptainStarSwingConnect;
    /*0xA1*/ bool isStarSwing;
    /*0xA2*/ E(u8, CAPTAIN_STAR_TYPE) captainStarSwingActivated;
    /*0xA3*/ u8 lightFireballStunID;
    /*0xA4*/ u8 starSwing_starsHaveBeenSpent;
    /*0xA5*/ bool moonShotInd;
    /*0xA6*/ u8 beginningOfABAnimationOccuring;
    /*0xA7*/ u8 batterIsBeingCentredInd;
    /*0xA8*/ u8 invisibleBallForPeachStarHit;
    /*0xA9*/ E(u8, STICK_SIDEWAYS_INPUT) inputDirection;
    /*0xAA*/ u8 chemLinksOnBase;
    /*0xAB*/ u8 runnersOnBase;
    /*0xAC*/ E(s8, HIT_TYPE) hitType;
    /*0xAD*/ E(u8, BALL_HITTABLE) isBallInHittableZone;
    /*0xAE*/ u8 swingMissThatWasHittable;
    /*0xAF*/ E(u8, REGULAR_STAR_SWING) nonCaptainStarSwingActivated;
} InMemBatterType; // size: 0xb0

typedef struct _InMemRunnerType {
    /*0x000*/ VecXYZ position;
    /*0x00C*/ VecXYZ positionStored;
    /*0x018*/ VecXYZ velocity;
    /*0x024*/ VecXYZ velocityStored;
    /*0x030*/ f32 runningAngle;
    /*0x034*/ f32 angleToBall;
    /*0x038*/ f32 distanceFromBall;
    /*0x03C*/ VecXYZ currentBaseCoordinates;
    /*0x048*/ VecXYZ nextBaseCoordinates;
    /*0x054*/ f32 slidingAdjustment_backwards; // 0.03f
    /*0x058*/ f32 slidingAdjustment_forwards;  // 0.03f
    /*0x05C*/ f32 percentFromCurrentBase_slideAdj;
    /*0x060*/ f32 percentTowardsNextBase_slideAdj;
    /*0x064*/ f32 fractionalBasesRan;
    /*0x068*/ f32 percentTowardsNextBase;
    /*0x06C*/ f32 calculatedLengthOfCurrentBaseline;
    /*0x070*/ f32 fractionOfCalculatedBaselineRan;
    /*0x074*/ f32 distToCurrentBase;
    /*0x078*/ f32 distToNextBase;
    /*0x07C*/ f32 fractionalBasesRan_stored;
    /*0x080*/ f32 percentTowardsNextBase_stored;
    /*0x084*/ f32 groundVelocity[4];
    /*0x094*/ f32 acceleration;
    /*0x098*/ f32 baseAcceleration;                        // between 0.005 and 0.01
    /*0x09C*/ f32 baseAccelerationWhileChaingingDirection; // 0.005
    /*0x0A0*/ f32 maximumBaseVelocity;
    /*0x0A4*/ f32 percentRanPerFrame_slideAdj;
    /*0x0A8*/ f32 velocityPercent_stamAdj;
    /*0x0AC*/ f32 accelerationPercent_stamAdj;
    /*0x0B0*/ f32 roundingStrengthPercent;                    // unsure
    /*0x0B4*/ f32 overrun1B_someDistConst_proportionPerFrame; // maybe
    /*0x0B8*/ f32 overrun1B_somePositionControl;
    /*0x0BC*/ f32 leadoffDistancePercent;
    /*0x0C0*/ f32 mashVeloAdjustment;
    /*0x0C4*/ f32 maxMashVeloAdjustment; // 0.02
    /*0x0C8*/ f32 mashPercent;
    /*0x0CC*/ f32 percentAddedPerMash;                  // 0.2
    /*0x0D0*/ f32 stamina_MashPercentTakenAwayPerFrame; // 0.2
    /*0x0D4*/ f32 staminaMult;
    /*0x0D8*/ f32 accelerationStaminaEffect;
    /*0x0DC*/ f32 accelerationStaminaEffectWhileChangingDirection;
    /*0x0E0*/ s16 rosterID;
    /*0x0E2*/ s16 charID;
    /*0x0E4*/ s16 unused_starMissionCharID;
    /*0x0E6*/ s16 baseStandingOn;
    /*0x0E8*/ s16 baseStandingOn_Stored;
    /*0x0EA*/ s16 framesToNextBase;
    /*0x0EC*/ s16 framesToPreviousBase; // maybe
    /*0x0EE*/ E(s16, FORCE_OUT_TYPE) forceOutCd;
    /*0x0F0*/ E(s16, PREVENT_PASSING_TYPE) restrictedMovementCodes;
    /*0x0F2*/ E(s16, PREVENT_PASSING_TYPE) restrictedMovementCodes_stored;
    /*0x0F4*/ s16 framesSinceOut;
    /*0x0F6*/ s16 stamina;
    /*0x0F8*/ s16 baseNumberEarned_NotIncludingFieldersChoice;
    /*0x0FA*/ s16 timeStandingOnBase;
    /*0x0FC*/ s16 pitcherWhoLetRunnerOnBase;
    /*0x0FE*/ s16 baseReachedAtTimeOfThrow;
    /*0x100*/ s16 actionFrames_countUp;
    /*0x102*/ s16 actionFrames_countDown;
    /*0x104*/ s16 overrunBaseFrames_countUp;
    /*0x106*/ s16 overrunBaseFrames_countDown;
    /*0x108*/ s16 runningToDugoutFrameCounter;
    /*0x10A*/ s16 framesToReachDugout; // maybe
    /*0x10C*/ s16 leadoffDurationFrames;
    /*0x10E*/ s16 leadOffTotalFrameCountDown;
    /*0x110*/ s16 _110;
    /*0x112*/ s16 framesSinceLastDirectionChange;
    /*0x114*/ s16 slideHomeFrames_CountDown;
    /*0x116*/ s16 framesSinceStealStarted;
    /*0x118*/ s16 _118;
    /*0x11A*/ u8 unused_batterHandednessForCCS; // maybe
    /*0x11B*/ u8 aIStrength0Special3Weak;
    /*0x11C*/ E(u8, BATTING_HAND) battingHand;
    /*0x11D*/ u8 weight;
    /*0x11E*/ E(u8, CHARACTER_CLASS) characterClass;
    /*0x11F*/ u8 _11f;
    /*0x120*/ u8 speed;
    /*0x121*/ u8 _121; // 10
    /*0x122*/ u8 delayBeforeStartingToRun;
    /*0x123*/ E(u8, RUNNER_STATUS) runnerOnFieldOrOutOrScored;
    /*0x124*/ u8 startingBase_baseAchieved;
    /*0x125*/ u8 currentBase;
    /*0x126*/ u8 nextBase;
    /*0x127*/ u8 baseRunningTowards;
    /*0x128*/ E(u8, TAG_UP_TYPE) tagUpInd;
    /*0x129*/ u8 batterStayInBattersBoxReason;
    /*0x12A*/ u8 unused_AIRelated;
    /*0x12B*/ u8 relatedToRunnerPos;
    /*0x12C*/ u8 outType;
    /*0x12D*/ u8 forcedToAdvanceInd; // maybe
    /*0x12E*/ u8 unused_someBaseNum;
    /*0x12F*/ u8 baseOfFailedBodyCheck; // maybe
    /*0x130*/ u8 tagType;               // 1=Running 2=Sliding
    /*0x131*/ u8 runnerDidntReachOnError;
    /*0x132*/ u8 isEligibleToScore; // maybe
    /*0x133*/ u8 leadOffStatus;
    /*0x134*/ u8 unused_const_1;
    /*0x135*/ u8 runningDirectionDesired;
    /*0x136*/ u8 nextDirectionBeingProcessed;
    /*0x137*/ u8 runningDirectionCode;
    /*0x138*/ u8 runnerDirectionCode_stored;
    /*0x139*/ u8 offsetFromNormalRunningPathInd; // maybe
    /*0x13A*/ u8 actionCode;
    /*0x13B*/ u8 actionInForwardDirectionInd;
    /*0x13C*/ u8 actionStage;
    /*0x13D*/ u8 forceOutType_unsed;
    /*0x13E*/ u8 baseRoundingState;
    /*0x13F*/ u8 overrun1st_doneChecking;
    /*0x140*/ u8 overRun1BStage;
    /*0x141*/ u8 overrunning1BIndicator;
    /*0x142*/ u8 overrunBaseStage;
    /*0x143*/ u8 offsetPositionForRoundingInd;
    /*0x144*/ u8 roundingInitiaializedInd;
    /*0x145*/ u8 runningToDugoutInd;
    /*0x146*/ u8 runningToDugoutStage;
    /*0x147*/ u8 turnaroundCode;
    /*0x148*/ u8 turningAroundInd; // maybe
    /*0x149*/ u8 newButtonThisFrame_forMashPurposes;
    /*0x14A*/ u8 framesSinceLastMash;
    /*0x14B*/ u8 FramesUntilNotSprinting;        // 6?
    /*0x14C*/ u8 someCollisionCheck;             // maybe
    /*0x14D*/ u8 furthestBaseForcedToGoToOnWalk; // steal related
    /*0x14E*/ u8 stealingStatus;
    /*0x14F*/ u8 framesSinceStealInput;
    /*0x150*/ u8 someCountdown_unused;
    /*0x151*/ u8 _151;
    /*0x152*/ u8 miniGamePlayerNum;
    /*0x153*/ u8 scoredOnGRD; // maybe
} InMemRunnerType;            // size: 0x154

typedef struct _CoordAndDist {
    VecXYZ pos;
    f32 dist;
} CoordAndDist;

typedef struct {
    /*0x000*/ VecXYZ startOfWallJumpChecksMaybe[33];
    artificial_padding(0, 0x198, VecXYZ[33]);
    /*0x198*/ VecXYZ velocity;
    /*0x1A4*/ VecXYZ acceleration;
    /*0x1B0*/ f32 gravity; // 0.00275f
    /*0x1B4*/ f32 threeFrameLookback[2];
    /*0x1BC*/ f32 twoFrameLookback[2];
    f32 throwYAtSelectedFuturePoint;
    VecXZ ballLandingSpotOrHeldSpot;
    f32 hitLandingSpotDistFromHome;
    CoordAndDist futureCoordsAndDist[360];
} pastAndFutureCoordsWallJumpRelated;

typedef struct _matchShorts {
    /*0x00*/ s16 framesAfterReceivingThrow; // unsure
    /*0x02*/ s16 ballAndFielderOnBaseFrames;
    /*0x04*/ s16 ballOverWallFrames;
    /*0x06*/ Orientationf ballSpinAngle;
    /*0x0C*/ s16 _0C;
    /*0x0E*/ s16 framesSinceFoulCalled;
    /*0x10*/ s16 framesSinceLastThrow; // unsure
    /*0x12*/ s16 framesOnGround;
    /*0x14*/ s16 bananaHitStartFrame;
    /*0x16*/ s16 bananaHitEndFrame;
    /*0x18*/ s16 garlicHitFramesUntilHitGroundForSplit;
    /*0x1A*/ s16 garlicHitFramesSinceSplit;
    /*0x1C*/ s16 framesInsidePlant;
} matchShorts;

typedef struct _InMemBallType {
    /*0x0000*/ VecXYZ AtBat_Contact_BallPos;
    /*0x000C*/ VecXYZ offsetWhilePickedUpHistory[4];
    /*0x003C*/ union {
        VecXYZ coordinateHistory[60];
        struct {
            VecXYZ pastCoordinates[27];
            /*0x0180*/ pastAndFutureCoordsWallJumpRelated physicsSubstruct;
        };
    };
    /*0x19D4*/ f32 maxYOfHit;
    /*0x19D8*/ VecXZ ballWillHitBallPos;
    /*0x19E0*/ f32 wallAndBallIntersectionDistFromHome;
    /*0x19E4*/ f32 _19E4;
    /*0x19E8*/ f32 _19E8;
    /*0x19EC*/ VecXYZ throwDestination;
    /*0x19F8*/ VecXZ throwTarget;
    /*0x1A00*/ f32 ballDistanceFromHome;
    /*0x1A04*/ f32 ballDistanceFromBase[4];
    /*0x1A14*/ f32 ballVelocity;
    /*0x1A18*/ VecXZ ballVelocityPercent;
    /*0x1A20*/ f32 ballHitGrroundDistanceFromHome;
    /*0x1A24*/ f32 distLandingSpotToMound;
    /*0x1A28*/ f32 groundYForBounces;
    /*0x1A2C*/ VecXZ landingSpotLocation;
    /*0x1A34*/ VecXZ throwStartingLocation;
    /*0x1A3C*/ VecXYZ deadballLastLoc;
    /*0x1A48*/ f32 someYCoord;
    /*0x1A4C*/ f32 throwDistance;
    /*0x1A50*/ VecXZ ballPickedUpCaught;
    /*0x1A58*/ f32 ballEnergy;
    /*0x1A5C*/ f32 hittingAddedGravityFactor;
    /*0x1A60*/ VecXZ savedVelocity;
    /*0x1A68*/ VecXYZ warioStarHitCoords[15];
    /*0x1B1C*/ VecXZ peachDaisyStarHitFielderLoc;
    /*0x1B24*/ VecXZ unused_garlicHitRelated;
    /*0x1B2C*/ VecXYZ diveCatchLocationOffset;
    /*0x1B38*/ VecXYZ fielderActionCatchCoords;
    /*0x1B44*/ s32 collisionCode;
    /*0x1B48*/ f32 maybeCollisionRelated;
    /*0x1B4C*/ s32 StaticRandomInt1;
    /*0x1B50*/ s32 StaticRandomInt2;
    /*0x1B54*/ u32 StaticRandomInt1_prePitch;
    /*0x1B58*/ s16 airResistance; // 40
    /*0x1B5A*/ s16 _1B58;
    /*0x1B5C*/ s16 frameBallWillHitWall; // unused
    /*0x1B5E*/ s16 hangtimeOfHit;
    /*0x1B60*/ s16 framesUntilBallHitsGround;
    /*0x1B62*/ s16 framesUntilThrowReachesDest;
    /*0x1B64*/ s16 totalFramesAtPlay;
    /*0x1B66*/ s16 framesSinceHit; // +100 For Pickoff
    /*0x1B68*/ s16 pitchHangtimeCounter;
    /*0x1B6A*/ s16 postPitchResultCounter;
    /*0x1B6C*/ s16 framesSinceThrowStarted;
    /*0x1B6E*/ s16 timeSinceBallPickedUp;
    /*0x1B70*/ s16 framesSincePickOff;
    /*0x1B72*/ s16 framesSinceBallHitGroundOrWasCaught;
    /*0x1B74*/ s16 framesSinceLastBounce;
    /*0x1B76*/ s16 framesSinceBallHitWall;
    /*0x1B78*/ s16 fielderWBallIndex;
    /*0x1B7A*/ E(s16, BALL_RESULT_TYPE) AtBat_ContactResult;
    /*0x1B7C*/ s16 fairBallInd;
    /*0x1B7E*/ s16 fielderAboutToGetBall_hasBall;
    /*0x1B80*/ sAng ballAngleFromHome;
    /*0x1B82*/ sAng ballTravelAngle;
    /*0x1B84*/ s16 landingSpotAngle;
    /*0x1B86*/ s16 baseBallAndFielderAreOn;
    /*0x1B88*/ s16 _1B88; // -1
    /*0x1B8A*/ s16 fielderBeingThrownTo;
    /*0x1B8C*/ s16 ballBounceState; // unsure
    /*0x1B8E*/ s16 fielderWithBallIndexStored;
    /*0x1B90*/ s16 fielderWithBallIndexStored2;
    /*0x1B92*/ s16 fielderWhoGotLastOut; // unsure
    /*0x1B94*/ s16 throwingFielder;      // unsure, Maybe Cut off Related
    /*0x1B96*/ s16 collisionRelated;
    /*0x1B98*/ s16 _1B98; // unused_frameHitGetsAboveY=1.3
    /*0x1B9A*/ sAng Hit_VerticalAngle;
    /*0x1B9C*/ sAng Hit_HorizontalAngle;
    /*0x1B9E*/ s16 Hit_HorizontalPower; // bODBasePoints
    /*0x1BA0*/ matchShorts matchFramesAndBallAngle;
    /*0x1BBE*/ u8 ballZoneAwayFromHome;
    /*0x1BBF*/ u8 landingSpotZoneAwayFromHome;
    /*0x1BC0*/ u8 _1BC0; // seeminglyAlways1_ballCollideWallRelated;
    /*0x1BC1*/ u8 someCollisionVariable;
    /*0x1BC2*/ u8 thrownBallHasHitGround;
    /*0x1BC3*/ u8 hitClassification1;
    /*0x1BC4*/ u8 hitClassification2;
    /*0x1BC5*/ u8 hitClassification3;
    /*0x1BC6*/ u8 ballInitialHitDoneInd;
    /*0x1BC7*/ u8 howFoulTheBallWillBe;
    /*0x1BC8*/ u8 always0_fairFoulRelated;
    /*0x1BC9*/ u8 ballState;
    /*0x1BCA*/ u8 ballIsLooseInd_unused;
    /*0x1BCB*/ u8 IsAntichemistryThrow;
    /*0x1BCC*/ u8 hitWallInd;
    /*0x1BCD*/ u8 homeRunClassification;
    /*0x1BCE*/ u8 lineDriveThroughPitcherInd;
    /*0x1BCF*/ u8 maybeBuntInd;
    /*0x1BD0*/ u8 groundRuleDoubleInd; // unsure
    /*0x1BD1*/ u8 deadBallReason;
    /*0x1BD2*/ u8 deadBallRBIsAddedInd;
    /*0x1BD3*/ u8 maybebuntOn2Strikes;
    /*0x1BD4*/ u8 ballOnMoundInd;
    /*0x1BD5*/ u8 throwHasLastedEstimatedNOfFrames;
    /*0x1BD6*/ u8 framesOnGroundUntilPickedUp;
    /*0x1BD7*/ u8 numberOfThrowsDuringPlay;
    /*0x1BD8*/ u8 numFieldersWhoHandledBallDuringPlay;
    /*0x1BD9*/ u8 numThrowsDuringPlay;
    /*0x1BDA*/ u8 bobbleLocation_1fair_2foul;
    /*0x1BDB*/ u8 _1BDB;
    /*0x1BDC*/ u8 homeRunInd;
    union {
        /*0x1BDD*/ u8 ballZoneWhenCaught;
        /*0x1BDD*/ s8 ballZoneWhenCaught_s8;
    };
    /*0x1BDE*/ u8 ballStoppingCode1ReallySlow2Stopped;
    /*0x1BDF*/ u8 _1BDF;
    /*0x1BE0*/ u8 throwTimeEstimatesCompleteInd;
    /*0x1BE1*/ u8 looseBall_codeForHowLongUntilSomeoneWillGetIt; // unsure
    /*0x1BE2*/ u8 ballZoneFromHomeAtStartOfThrow;
    /*0x1BE3*/ u8 looseBall_5FrameCountdown;
    /*0x1BE4*/ u8 ballIsRollingIndicator;
    /*0x1BE5*/ u8 inAirOrBefore2ndBounceOrLowBallEnergy;
    /*0x1BE6*/ u8 hardHitIndicator;
    /*0x1BE7*/ u8 currentStarSwing;
    /*0x1BE8*/ u8 currentStarSwing2;
    /*0x1BE9*/ u8 directionOfBananaHit;
    /*0x1BEA*/ u8 knockoutProcessedFlag;
    /*0x1BEB*/ u8 warioWaluGarlicIsActive;
    /*0x1BEC*/ u8 warioWaluStarHitDirection;
    /*0x1BED*/ u8 autoFielderAvoidDropSpotForPeachesStarHit;
    /*0x1BEE*/ u8 bODQualifyingHitInd;
    /*0x1BEF*/ u8 fielderActionOccuring;
    /*0x1BF0*/ u8 catchAnimationTotalFrames;
    /*0x1BF1*/ u8 someCollisionInd;
    /*0x1BF2*/ u8 hitNoteBlockInd;
    /*0x1BF3*/ u8 pauseBallMovementWhenInPlant;
    /*0x1BF4*/ u8 ballCughtByPlantInd;
    /*0x1BF5*/ u8 frameCountdownAfterLeavingPlant;
} InMemBallType; // size: 0x1BF8

typedef enum {
    /* 0x0 */ PITCHER_ACTION_STATE_NONE,
    /* 0x0 */ PITCHER_ACTION_STATE_TRANSITION = PITCHER_ACTION_STATE_NONE,
    /* 0x1 */ PITCHER_ACTION_STATE_PRE_PITCH,
    /* 0x2 */ PITCHER_ACTION_STATE_WINDUP,
    /* 0x3 */ PITCHER_ACTION_STATE_IN_AIR,
    /* 0x4 */ PITCHER_ACTION_STATE_NO_CONTACT,
    /* 0x5 */ PITCHER_ACTION_STATE_HIT,
    /* 0x6 */ PITCHER_ACTION_STATE_POST_HIT,
    /* 0x7 */ PITCHER_ACTION_STATE_HIT_BY_PITCH,
} PITCHER_ACTION_STATE;

typedef struct _InMemPitcherType {
    /*0x000*/ VecXYZ ballCurrentPosition;
    /*0x00C*/ VecXYZ ballLastPosition;
    /*0x018*/ VecXYZ ballVelocity;
    /*0x024*/ f32 pitchStartingPosition_AIMaxCurve; // unsure
    /*0x028*/ f32 eggBallBounceYHeight;             // unsure
    /*0x02C*/ f32 frontOfPlateZ;                    // unsure
    /*0x030*/ VecXYZ _30;
    /*0x03C*/ f32 _3C[6];
    /*0x054*/ VecXZ estimatedEndingPos;
    /*0x05C*/ f32 pitchCurveVeloV1;
    /*0x060*/ f32 _60;
    /*0x064*/ f32 pitchCurveVeloV2;
    /*0x068*/ f32 _68;
    /*0x06C*/ VecXZ pitcherCoord;
    /*0x074*/ VecXZ centerOfStrikeZone;
    /*0x07C*/ f32 strikeZoneLeft;
    /*0x080*/ f32 strikeZoneRight;
    union {
        struct {
            /*0x084*/ f32 beginningOfStrikeCheckZ; // 1.05
            /*0x088*/ f32 endingOfStrikeCheckZ;    // 0.5
        };
        /*0x084*/ f32 strikeCheckZ[2];
    };
    /*0x08C*/ VecXZ pitcher;
    /*0x094*/ VecXYZ pitchRelease;
    /*0x0A0*/ f32 pitchLinearInterpolateX;
    /*0x0A4*/ f32 pitchLinearInterpolateY;
    /*0x0A8*/ f32 frontOfPlateZ2;
    /*0x0AC*/ f32 pitchSpeedScaler;
    /*0x0B0*/ f32 pitchZ_whenAirResistanceStarts;
    /*0x0B4*/ f32 airResistance_veloAdj;
    /*0x0B8*/ f32 moundZ; // 18.44
    /*0x0BC*/ f32 decelerationFactor;
    /*0x0C0*/ f32 verticalOffsetParabolaMidpoint;
    /*0x0C4*/ f32 verticalGlobalParabolicVelo;
    /*0x0C8*/ f32 pitchY_parabolicAdjustment;
    /*0x0CC*/ f32 horizontalOffsetParabolaMidpoint;
    /*0x0D0*/ f32 horizontalGlobalParabolicVelo;
    /*0x0D4*/ f32 pitchX_parabolicAdjustment;
    /*0x0D8*/ f32 pitchXPosition;  // unsure
    /*0x0DC*/ f32 pitchXPosition2; // unsure
    /*0x0E0*/ f32 pitchChargeUp;
    /*0x0E4*/ f32 pitchChargeUpAnimationProportion; // unsure
    /*0x0E8*/ VecXYZ starPitchPositionAdjustment;
    /*0x0F4*/ VecXYZ _F4;
    /*0x100*/ f32 bulletPitchLoopAngleRadians;
    /*0x104*/ f32 _104;
    /*0x108*/ f32 eggBallBounceZLoc;
    /*0x10C*/ f32 _10C[3];
    /*0x118*/ s16 rosterID;
    /*0x11A*/ E(s16, CHAR_ID) charID;
    /*0x11C*/ s16 scoutFlagRelated;
    /*0x11E*/ s16 pitchTotalTimeCounter;
    /*0x120*/ s16 currentStateFrameCounter;
    /*0x122*/ s16 frameWhenUnhittable;
    /*0x124*/ s16 _122;
    union {
        struct {
            /*0x126*/ s16 windupCountdownUntilBallReleased;
            /*0x128*/ s16 pitchWindUpCountDown;
            /*0x12A*/ s16 curvePitchWindupFrames;
        };
        /*0x126*/ s16 windupFramesByPitchType[3];
    };
    /*0x12C*/ s16 _12C;
    /*0x12E*/ s16 pickOffLoc; // 4noThrow/5Steal;
    /*0x130*/ s16 framesSinceAtBatEnded;
    /*0x132*/ s16 framesUntilBallReachesBatterZ;
    /*0x134*/ s16 framesUntilPitchGetsToBatter;
    /*0x136*/ s16 unknownFrameCounter;
    /*0x138*/ s16 framesSinceFirstEggBounce;
    /*0x13A*/ s16 ballBouncePeakZ;
    /*0x13C*/ s16 warioWaluStarHasPlayedSound;
    /*0x13E*/ E(u8, PITCHER_ACTION_STATE) pitcherActionState;
    /*0x13F*/ u8 AIInd; // unsure
    /*0x140*/ u8 aiLevel;
    /*0x141*/ u8 handedness;
    /*0x142*/ u8 curveBallSpeed;
    /*0x143*/ u8 fastBallSpeed;
    /*0x144*/ u8 cursedBallStat;
    /*0x145*/ u8 curveControlStat;
    /*0x146*/ u8 curveStat;
    /*0x147*/ u8 captainStarPitch;
    /*0x148*/ u8 nonCaptainStarPitch;
    /*0x149*/ E(u8, CHARACTER_CLASS) charClass;
    /*0x14A*/ u8 pitchSpeed;
    /*0x14B*/ u8 calced_cursedBall;
    /*0x14C*/ u8 calced_curveControl;
    /*0x14D*/ u8 calced_curve;
    /*0x14E*/ u8 strikeOutOrWalk;
    /*0x14F*/ u8 strikeZoneProcessNumber;
    /*0x150*/ u8 specialPitchTypeCode;
    /*0x151*/ u8 frameBallCanStartBeingControlled; // unsure
    /*0x152*/ u8 pitchInAirInd;
    /*0x153*/ u8 cancelParabolicAdjustmentInd;
    /*0x154*/ u8 pitchDidntResultInLiveBallInd;
    /*0x155*/ u8 framesUntilUnhittable;
    /*0x156*/ u8 calledStrikeInd;
    /*0x157*/ u8 strikeInd;
    /*0x158*/ u8 miniGameRelated;
    /*0x159*/ u8 nPitchesThisAB;
    /*0x15A*/ u8 nPickoffAttempts;
    /*0x15B*/ u8 _15B;
    /*0x15C*/ u8 _15C;
    /*0x15D*/ u8 _15D;
    /*0x15E*/ u8 pitchDeliveryAnimationPlaying;
    /*0x15F*/ u8 ChargePitchType;
    /*0x160*/ u8 framesAHeldForChargePitches;
    /*0x161*/ u8 TypeOfPitch;
    /*0x162*/ u8 ballHaloTrainInd_unused;
    /*0x163*/ u8 overChargeInd;
    /*0x164*/ u8 starPitchInd;
    /*0x165*/ u8 starPitchType;
    /*0x166*/ u8 warioWaluStarAnimationStage;
    /*0x167*/ u8 warioWaluStarPitchRightLeft;
    /*0x168*/ u8 peachDaisyStarAnimationOn;
    /*0x169*/ u8 peachDaisyAnimationHappened;
    /*0x16A*/ u8 anyCurveInput;
    /*0x16B*/ u8 bulletPitchStageCode;
    /*0x16C*/ u8 bulletPitchFrameCounter;
    /*0x16D*/ u8 bulletPitchLoopFrames;
    /*0x16E*/ u8 bulletPitchLoopStartingFrame;
    /*0x16F*/ u8 _16F;
    /*0x170*/ u8 _170;
    /*0x171*/ u8 eggBallBounceNumber;
    /*0x172*/ u8 pitcherOffCenter;
    /*0x173*/ u8 playStartOfGameAnimation; // unsure
    /*0x174*/ u8 nonCaptainStarPitchTriggeredType;
    /*0x175*/ u8 walkedInRunInd;
    /*0x176*/ u8 unused_pitcherIsFielder; // unsure
} InMemPitcherType;                       // size: 0x178
typedef struct FieldingTarget {
    /* 0x00 */ s16 unk0; // sth r0, 0x0(r3)
    /* 0x02 */ u8  unk2; // stb r0, 0x2(r4)
    /* 0x03 */ u8  unk_0x3;
    /* 0x04 */ u8  unk_0x4;
    /* 0x05 */ u8  _pad5;
} FieldingTarget; // size: 0x6
STATIC_ASSERT(sizeof(FieldingTarget) == 0x6);
typedef struct FieldingLogicEntry {
    /* 0x00 */ f32 unk_0x0;  /* unit velocity x of the fielder when the charge was released */
    /* 0x04 */ f32 unk_0x4;  /* same, z */
    /* 0x08 */ f32 unk8;     /* speed multiplier */
    /* 0x0C */ s16 unkC;     /* frames since the button press, -1 idle */
    /* 0x0E */ s16 unk_0xE;
    /* 0x10 */ s16 unk_0x10; /* charge level */
    /* 0x12 */ s16 unk_0x12;
    /* 0x14 */ s16 unk_0x14; /* fielder index, -1 none */
    /* 0x16 */ s16 unk_0x16; /* presses counted */
    /* 0x18 */ s16 unk_0x18; /* frames left in state 3 / 4 */
    /* 0x1A */ u8 unk1A;     /* state: 0 idle, 1 charging, 2 full, 3 / 4 winding down */
    /* 0x1B */ u8 _pad1B;
} FieldingLogicEntry; // size: 0x1C
STATIC_ASSERT(sizeof(FieldingLogicEntry) == 0x1C);
typedef struct FieldingLogic {
    /* 0x00 */ FieldingLogicEntry entries[4];
    /* 0x70 */ FieldingLogicEntry* unk70;
    /* 0x74 */ FieldingTarget targets[4];
    /* 0x8C */ FieldingTarget* unk8C; // lwz r4, 0x8c(r5)
    
    /* 0x90 */ f32 unk90;
    /* 0x94 */ f32 unk94;
    /* 0x98 */ f32 unk98;
    /* 0x9C */ u8 _pad1[0xAE - 0x9C];
    /* 0xAE */ s16 unkAE;
    /* 0xB0 */ s16 unkB0;
    /* 0xB2 */ s16 unkB2;
    /* 0xB4 */ s16 unkB4;
    /* 0xB6 */ s16 unkB6;
    /* 0xB8 */ s16 unkB8;
    /* 0xBA */ s16 unkBA;
    /* 0xBC */ s16 unkBC;
    /* 0xBE */ s16 unkBE;
    /* 0xC0 */ s16 unkC0;
    /* 0xC2 */ s16 unkC2;
    /* 0xC4 */ s16 unkC4;
    /* 0xC6 */ s16 unkC6;
    /* 0xC8 */ s16 unkC8;
    /* 0xCA */ u8 _padCA[0xCC - 0xCA];
    /* 0xCC */ s16 unkCC;
    /* 0xCE */ s16 unkCE;
    /* 0xD0 */ s16 unkD0[5];
    /* 0xDA */ s16 unk_0xDA; /* frames until the fielding side may be reassigned (fn_3_39EB0) */
    /* 0xDC */ s16 unkDC;
    /* 0xDE */ s16 unkDE;
    /* 0xE0 */ s16 unkE0;
    /* 0xE2 */ s16 unkE2;
    /* 0xE4 */ u8 _pad1bb[0xE6 - 0xE4];
    /* 0xE6 */ s16 unkE6;
    /* 0xE8 */ s16 unkE8;
    /* 0xEA */ u8 _padEA[0xEC - 0xEA];
    /* 0xEC */ s16 unkEC;
    /* 0xEE */ s16 unkEE;
    /* 0xF0 */ s16 unk_0xF0; /* frames since the last throw while unkC4 is set (fn_3_55918) */
    /* 0xF2 */ s16 unk_0xF2;
    /* 0xF4 */ s16 unk_0xF4;
    /* 0xF6 */ s16 bodyCheckStageCountdown; /* fn_3_A96FC; frame timing: stats.md section 6.1 */
    /* 0xF8 */ u8 unk_F8[9];
    /* 0x101 */ u8 unk101[5];
    /* 0x106 */ u8 unk106;
    /* 0x107 */ u8 _107;
    /* 0x108 */ u8 _108;
    /* 0x109 */ u8 unk109;
    /* 0x10A */ u8 unk10A;
    /* 0x10B */ u8 _pad10B;
    /* 0x10C */ u8 unk10C;
    /* 0x10D */ u8 unk10D;
    /* 0x10E */ u8 unk10E;
    /* 0x10F */ u8 unk10F;
    /* 0x110 */ u8 unk110;
    /* 0x111 */ u8 unk111;
    /* 0x112 */ u8 _pad111;
    /* 0x113 */ u8 unk113;
    /* 0x114 */ u8 unk114;
    /* 0x115 */ u8 _pad1d;
    /* 0x116 */ u8 unk116;
    /* 0x117 */ u8 _pad117;
    /* 0x118 */ u8 unk118;
    /* 0x119 */ u8 unk119;
    /* 0x11A */ u8 _pad11A;
    /* 0x11B */ u8 unk11B;
    /* 0x11C */ u8 unk11C;
    /* 0x11D */ u8 unk_0x11D;
    /* 0x11E */ u8 unk_0x11E;
    /* 0x11F */ u8 _pad11F[0x123 - 0x11F];
    /* 0x123 */ u8 unk123;
    /* 0x124 */ u8 unk_0x124; /* frame countdown (fn_3_57144) */
    /* 0x125 */ s8 unk125;
    /* 0x126 */ u8 _pad126[0x128 - 0x126];
    /* 0x128 */ u8 unk128;
    /* 0x129 */ u8 unk129;
    /* 0x12A */ u8 _pad12A;
    /* 0x12B */ u8 unk_0x12B; /* countdown while the ball holder's unk1F5 is negative */
    /* 0x12C */ u8 unk_0x12C; /* set when a throw gets past its receiver (fn_3_4E638) */
    /* 0x12D */ u8 unk_0x12D;
    /* 0x12E */ u8 unk12E;
    /* 0x12F */ u8 unk12F;
    /* 0x130 */ u8 unk_0x130;
    /* 0x131 */ u8 _pad131[0x133 - 0x131];
    /* 0x133 */ u8 unk133;            // Preserving your previous find
    
    /* 0x134 */ u8 _pad2;
    /* 0x135 */ u8 unk135;
    /* 0x136 */ u8 unk136;
    /* 0x137 */ u8 unk137;
    /* 0x138 */ u8 _pad138;
    /* 0x139 */ u8 unk139;
    /* 0x13A */ u8 unk13A;
    /* 0x13B */ u8 unk_13B;           // Preserving your previous find
    
    /* 0x13C */ u8 unk13C;
    /* 0x13D */ u8 _pad13D;
    /* 0x13E */ u8 chemistryThrowState; /* 0 inactive; 1/2 active, fn_3_ABDD0 */
    /* 0x13F */ u8 unk13F;
    /* 0x140 */ u8 _pad140[0x144 - 0x140];
    /* 0x144 */ u8 unk144;
    /* 0x145 */ u8 _pad145;
    /* 0x146 */ u8 unk146;
    /* 0x147 */ u8 _pad147;
    /* 0x148 */ u16 unk148;
    /* 0x14A */ u16 unk14A;           // lhz r0, 0x14a(r5)
    /* 0x14C */ u16 unk14C;
    /* 0x14E */ u8 _pad14E[0x150 - 0x14E];
} FieldingLogic;
STATIC_ASSERT(sizeof(FieldingLogic) == 0x150);

extern FieldingLogic g_FieldingLogic;

extern InMemPitcherType g_Pitcher;
extern InMemBallType g_Ball;
extern InMemRunnerType g_Runners[4];
extern InMemBatterType g_Batter;

extern VecXYZ maybeInitialBatPos;
extern f32 charSizeMultipliers[NUM_CHOOSABLE_CHARACTERS][2];

#define FRAME_COUNT_HIT_WINDOW 15

// 0 is slap, 1 is charge
extern s16 hittableFrameInd[2][FRAME_COUNT_HIT_WINDOW];
/*
= {
    { // slap
        false, false, true, true, // frames 0-3
        true, true, true, true,   // frames 4-7
        true, true, true, false,  // frames 8-11
        false, false, false,      // frames 12-14
    },
    { // charge/star
        false, false, false, true, // frames 0-3
        true, true, true, true,    // frames 4-7
        true, true, false, false,  // frames 8-11
        false, false, false,       // frames 12-14
    },
};
*/

// indexed by trimmed bat
typedef struct _BatNearFarReach {
    f32 near, far;
} BatNearFarReach;

extern BatNearFarReach batContactRange[2];
/*
= {
    // full-length bat
    { -0.85f, 0.15f },
    // trimmed bat
    { -0.35f, 0.35f },
}
*/

typedef struct _HitFloats {
    /*0x00*/ f32 minStarHitVelo;
    /*0x04*/ f32 DKStarAngleDelta;
    /*0x08*/ f32 DKStarHangtimePercentStart;
    /*0x0C*/ f32 DKStarHangtimePercentEnd;
    /*0x10*/ f32 eggVeloMaintainedOnBounce;
    /*0x14*/ f32 bulletStarEnergyMultiplier;
    /*0x18*/ f32 garlicSpreadLower;
    /*0x1C*/ f32 garlicSpreadUpper;
    /*0x20*/ f32 overChargeLerpBtwnSlapAndChargePower;
    /*0x24*/ f32 regularBoxSpeedMult;
    /*0x28*/ f32 centeringBoxSpeedMult;
    /*0x2C*/ f32 moonshotMult;
} HitFloats;

extern HitFloats g_hitFloats;
/*
 = {
    0.05f,  // minStarHitVelo
    0.008f, // DKStarAngleDelta
    0.25f,  // DKStarHangtimePercentStart
    0.95f,  // DKStarHangtimePercentEnd
    0.8f,   // eggVeloMaintainedOnBounce
    4.f,    // bulletStarEnergyMultiplier
    0.2f,   // garlicSpreadLower
    0.3f,   // garlicSpreadUpper
    0.5f,   // overChargeLerpBtwnSlapAndChargePower
    1.f,    // regularBoxSpeedMult
    3.f,    // centeringBoxSpeedMult
    1.5f    // moonshotMult
};
*/

typedef struct _HitShorts {
    /*0x00*/ s16 frameChargeDownEnds;
    /*0x02*/ s16 framesUntilChargeIsEnabled;
    /*0x04*/ s16 _04;
    /*0x06*/ s16 framesOnGroundBeforeCheckingMinStarVelo;
    /*0x08*/ s16 fireballStunFrames;
    /*0x0A*/ s16 unused_alternateFireballStunFrames;
    /*0x0C*/ s16 NEggBounces;
    /*0x0E*/ s16 _0C;
    /*0x10*/ s16 framesBeforeGroundWhenGarlicSplits;
    /*0x12*/ s16 FrameWhenPeachHitAppearsAgain;
    /*0x14*/ s16 FrameWhenDaisyHitAppearsAgain; // unsure
    /*0x16*/ s16 _16;
    /*0x18*/ s16 _18;
    /*0x1A*/ s16 regularHitGamePause;
    /*0x1C*/ s16 captainStarHitGamePause;
    /*0x1E*/ s16 moonshotGamePause;
} HitShorts;

extern HitShorts g_hitShorts;
/*
= {
    180, // frameChargeDownEnds
    12,  // framesUntilChargeIsEnabled
    6,   // _04
    3,   // framesOnGroundBeforeCheckingMinStarVelo
    90,  // fireballStunFrames
    60,  // unused_alternateFireballStunFrames
    2,   // NEggBounces
    30,  // _0C
    120, // framesBeforeGroundWhenGarlicSplits
    1,   // FrameWhenPeachHitAppearsAgain
    1,   // FrameWhenDaisyHitAppearsAgain
    160, // _16
    160, // _18
    1,   // regularHitGamePause
    50,  // captainStarHitGamePause
    50   // moonshotGamePause
};
*/

typedef struct _GameControlOptions {
    /*0x000*/ bool autoRunning;
    /*0x001*/ bool autoFielding;
    /*0x002*/ bool dropSpot;
    /*0x003*/ bool _3;
    /*0x004*/ bool easyBatting;
    /*0x005*/ bool _5;
    /*0x006*/ bool _6;
} GameControlOptions; // size: 0x7

typedef struct _GameInitOptions {
    /*0x000*/ u8 inningSetting;
    /*0x001*/ u8 _1;
    /*0x002*/ u8 _2;
    /*0x003*/ u8 _3;
    /*0x004*/ u8 starSkillsSetting;
    /*0x005*/ u8 runsNeededForMercy;
    /*0x006*/ u8 _6;
    /*0x007*/ u8 _7;
    /*0x008*/ u8 _8;
    /*0x009*/ GameControlOptions controlOptions[4];
    /*0x025*/ u8 _25;
    /*0x026*/ u8 _26;
    /*0x027*/ u8 _27;
    /*0x028*/ u8 _28;
    /*0x029*/ u8 _29;
    /*0x02A*/ s16 _2A;
    /*0x02C*/ s16 _2C;
    /*0x02E*/ s16 _2E;
    /*0x030*/ s16 _30;
    /*0x032*/ u8 _32;
    /*0x033*/ u8 _33;
    /*0x034*/ u8 _34;
    /*0x035*/ u8 _35;
    /*0x036*/ u8 _36;
    /*0x037*/ u8 _37;
    /*0x038*/ u8 _38;
    /*0x039*/ u8 _39;
    /*0x03A*/ u8 _3A;
    /*0x03B*/ u8 _3B;
    /*0x03C*/ u8 _3C;
    /*0x03D*/ u8 _3D;
    /*0x03E*/ u8 _3E;
    /*0x03F*/ u8 _3F;
    /*0x040*/ u8 _40;
    /*0x041*/ u8 _41;
    /*0x042*/ u8 _42;
    /*0x043*/ u8 _43;
    /*0x044*/ u8 _44;
    /*0x045*/ u8 _45;
    /*0x046*/ u8 _46;
    /*0x047*/ u8 _47;
    /*0x048*/ u8 _48;
    /*0x049*/ u8 _49;
    /*0x04A*/ u8 _4A;
    /*0x04B*/ u8 _4B;
    /*0x04C*/ u8 _4C;
    /*0x04D*/ u8 _4D;
    /*0x04E*/ u8 _4E;
    /*0x04F*/ u8 _4F;
    /*0x050*/ u8 _50;
    /*0x051*/ u8 _51;
    /*0x052*/ u8 _52;
    /*0x053*/ u8 _53;
    /*0x054*/ u8 _54;
    /*0x055*/ u8 _55;
    /*0x056*/ u8 _56;
    /*0x057*/ u8 _57;
    /*0x058*/ u8 _58;
    /*0x059*/ u8 _59;
    /*0x05A*/ u8 _5A;
    /*0x05B*/ u8 _5B;
    /*0x05C*/ u8 _5C;
    /*0x05D*/ u8 _5D;
    /*0x05E*/ u8 _5E;
    /*0x05F*/ u8 _5F;
} GameInitOptions; // size: 0x60

extern GameInitOptions gameInitOptions;

typedef enum {
    INPUT_BUTTON_LEFT = PAD_BUTTON_LEFT,
    INPUT_BUTTON_RIGHT = PAD_BUTTON_RIGHT,
    INPUT_BUTTON_DOWN = PAD_BUTTON_DOWN,
    INPUT_BUTTON_UP = PAD_BUTTON_UP,
    INPUT_TRIGGER_Z = PAD_TRIGGER_Z,
    INPUT_TRIGGER_R = PAD_TRIGGER_R,
    INPUT_TRIGGER_L = PAD_TRIGGER_L,
    INPUT_BUTTON_A = PAD_BUTTON_A,
    INPUT_BUTTON_B = PAD_BUTTON_B,
    INPUT_BUTTON_X = PAD_BUTTON_X,
    INPUT_BUTTON_Y = PAD_BUTTON_Y,
    INPUT_BUTTON_MENU = PAD_BUTTON_MENU,
    INPUT_BUTTON_START = PAD_BUTTON_START,
} INPUT_BUTTON;

typedef struct _InputStruct {
    /*0x00*/ sAng controlStickAngle;
    /*0x02*/ s16 controlStickMagnitude;
    /*0x04*/ E(u16, INPUT_BUTTON) buttonInput;
    /*0x06*/ E(u16, INPUT_BUTTON) newButtonInput; // pressed this frame
    /*0x08*/ u16 _08;
    /*0x0A*/ s8 right_left;
    /*0x0B*/ s8 up_down;
    /*0x0C*/ s8 rightTriggerDistance;
    /*0x0D*/ s8 leftTriggerDistance;
    /*0x0E*/ u8 unk_0xE; // cleared each frame by fn_3_6D304
    /*0x0F*/ u8 _padF;
} InputStruct;        // size: 0x10

typedef enum _PRACTICE_TYPE {
    PRACTICE_TYPE_PITCHING,
    PRACTICE_TYPE_BATTING,
    PRACTICE_TYPE_FIELDING,
    PRACTICE_TYPE_BASERUNNING,
    PRACTICE_TYPE_FREEPLAY
} PRACTICE_TYPE;

typedef enum _PRACTICE_STATE {
    PRACTICE_STATE_0,
    PRACTICE_STATE_1,
    PRACTICE_STATE_2,
    PRACTICE_STATE_3,
    PRACTICE_STATE_4,
    PRACTICE_STATE_5,
    PRACTICE_STATE_6,
    PRACTICE_STATE_7,
    PRACTICE_STATE_8
    /*
        0_switchToTopMenu4/switchToSubMenu+loadfield,goTo1/newAB?=0,
        1_/checkSomething,delay,goTo2=1,
        2_changeScene,goTo3/subMenuControl=2,
        3_delay30Frames,goTo4/switchToField,goTo4=3,
        4_mainMenuControl/loadPracticeOnField=4,
        5_checkSomething,goTo6/returnToTopMenu,goTo6=5,
        6_setPracticeConsts,goTo0/returnToTopMenu2,goTo7=6,
        7_exitToMenuQuestion/returnToTopMenu3,goTo0=7,
        8_exitToMainMenu=8
    */
} PRACTICE_STATE;

typedef enum _TUTORIAL_STATE {
    TUTORIAL_STATE_0,
    TUTORIAL_STATE_1,
    TUTORIAL_STATE_2,
    TUTORIAL_STATE_3,
    /*
        menu/na=0,
        givingInstruction=1,
        transitionToPlayerControl=2,
        playerHasControl=3
    */
} TUTORIAL_STATE;

typedef struct _PracticeStruct {
    /*0x000*/ InputStruct inputs[2];
    /*0x020*/ void* commandList; // unsure
    /*0x024*/ int homeAway;
    artificial_padding(0x24, 0x140, int);
    /*0x140*/ u16 totalFrames;
    /*0x142*/ u16 framesInCurrTransitionState;
    /*0x144*/ u16 framesSincePracticeMenuDefaultTransition;
    /*0x146*/ u16 practiceMenu_framesOnCurrMenuScreen;
    /*0x148*/ u16 frames_sinceMovedToFromMenu;
    /*0x14A*/ frame_t _14A;
    /*0x14C*/ frame_t frames_sinceTimeCalled;
    /*0x14E*/ frame_t frames_onPauseScreen;
    /*0x150*/ frame_t frames_onPauseScreen2; // used For Allowing Cursor To Move
    /*0x152*/ frame_t _152;                  // count To 60 then Set Hit Vars For Fielding Practice
    /*0x154*/ frame_t _154;
    /*0x156*/ frame_t _156;
    /*0x158*/ frame_t _158;
    /*0x15A*/ frame_t someCharID1;
    /*0x15C*/ frame_t someCharID2;
    /*0x15E*/ frame_t someCharID3;
    /*0x160*/ frame_t someCharID4;
    /*0x162*/ frame_t framesOnAllInstructions; // unsure
    /*0x164*/ frame_t _164;
    /*0x166*/ frame_t framesOnCurrInstruction;
    /*0x168*/ frame_t laukituTextChannelIndex;
    /*0x16A*/ frame_t lakituTextIndex;
    /*0x16C*/ frame_t lakituTextIndex_stored;
    /*0x16E*/ frame_t diagramTextChannelIndex;
    /*0x170*/ frame_t diagramTitleTextIndex;
    /*0x172*/ frame_t diagramTitleTextIndex_stored;
    /*0x174*/ frame_t cpuCommandDuration;
    /*0x176*/ frame_t maybeInputResetCountdown;
    /*0x178*/ frame_t maybePreviousInput;
    /*0x17A*/ frame_t _17A;
    /*0x17C*/ frame_t cpu_inputDuration;
    /*0x17E*/ frame_t _17E;
    /*0x180*/ frame_t practice_hitHorizontalPower;
    /*0x182*/ frame_t practice_hitVerticalAngle;
    /*0x184*/ frame_t practice_hitHorizontalAngle;
    /*0x186*/ frame_t _186;
    /*0x188*/ frame_t _188;
    /*0x18A*/ s16 maybeCommandData[4]; // unsure
    /*0x192*/ u8 _192;
    /*0x193*/ E(u8, PRACTICE_TYPE) practiceType_2;
    /*0x194*/ u8 practiceLevel;
    /*0x195*/ E(u8, PRACTICE_STATE) practiceState;
    /*0x196*/ E(u8, TUTORIAL_STATE) tutorialState;
    /*0x197*/ u8 _197;
    /*0x198*/ E(u8, PRACTICE_TYPE) practiceType_1;
    /*0x199*/ E(u8, PRACTICE_TYPE) practiceType;
    /*0x19A*/ u8 subMenuCursor;
    artificial_padding(0x19a, 0x19e, u8);
    /*0x19E*/ u8 pauseMenuLoading; // unsure
    /*0x19F*/ u8 _19F;
    artificial_padding(0x19f, 0x1a1, u8);
    /*0x1A1*/ u8 aIEnabled;
    /*0x1A2*/ u8 practiceBatterHandedness; // unsure
    /*0x1A3*/ u8 freePracticeInd_writeOnly;
    artificial_padding(0x1a3, 0x1aa, u8);
    /*0x1AA*/ u8 transitioningIndicator; // unsure
    /*0x1AB*/ u8 runnerActive[4];
    /*0x1AF*/ u8 returnToPracticeMenuState;
    /*0x1B0*/ u8 _1B0;
    /*0x1B1*/ u8 practiceCompletedChanged;
    /*0x1B2*/ u8 practiceCompleted[4][4]; // [practiceType_2][practiceLevel]
    /*0x1C2*/ s8 instructionNumber;
    /*0x1C3*/ u8 readyToMoveToNextInstruction; // unsure
    /*0x1C4*/ u8 practice_runner_countInputForMashing;
    /*0x1C5*/ u8 practice_fielding_enableSprinting;
    /*0x1C6*/ u8 _1C6;
    /*0x1C7*/ u8 _1C7;
    /*0x1C8*/ u8 guidedPracticeCompletionRelated;
    /*0x1C9*/ u8 guidedPracticeCompletionRelated2;
    /*0x1CA*/ u8 guidedPracticeCounter;
    /*0x1CB*/ u8 _1CB;
    /*0x1CC*/ u8 currentMessageDoneTyping;
    /*0x1CD*/ u8 commandIndex;
    /*0x1CE*/ u8 allInstructionsComplete;
    /*0x1CF*/ u8 instructionComplete_readyToAdvance;
    /*0x1D0*/ u8 allowPlayToEndIndicator;
    /*0x1D1*/ u8 maybeControlFlag1;
    /*0x1D2*/ u8 textRelatedIndicator;
    /*0x1D3*/ u8 maybeControlFlag2;
    /*0x1D4*/ u8 loadingGuidedPractice; // unsure
    /*0x1D5*/ u8 _1D5;
    /*0x1D6*/ u8 practiceLevel_2;
    /*0x1D7*/ u8 _1D7;
    /*0x1D8*/ u8 _1D8;
    /*0x1D9*/ u8 _1D9[2];
    /*0x1DB*/ u8 _1DB;
    artificial_padding(0x1db, 0x1e1, u8);
    /*0x1E1*/ u8 hitVariablesSetIndicator;
    /*0x1E2*/ u8 _1E2;
    /*0x1E3*/ u8 aiBuntIndicator; // unsure
    /*0x1E4*/ u8 _1E4[0x1EC - 0x1E4];
    /*0x1EC*/ u8 _1EC;
    /*0x1ED*/ u8 _1ED;
    /*0x1EE*/ u8 _1EE;
    /*0x1EF*/ u8 rosterID; // unsure
} PracticeStruct;          // size: 0x1f0

extern PracticeStruct g_Practice;

#define ACTIVE_TUTORIAL (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE && g_Practice.instructionNumber >= 0)

extern u8 buntPower[5][2];

extern VecXYZ s_ballCurveData[2];
/*
 =
{
    {
        0.5f, 0.001f, 0.003f
    },
    {
        0.25f, 0.006f, 0.008f
    }
}
*/

extern const f32 contactQual; // = 100.f;

#define ANG4K_DEG(v) (s16)((v) * (360.f / 4096.f))
#define ANG4K_RAD(v) (s16)((v) * ((2.f * PI) / 4096.f))

typedef enum _FIELDING_ABILITY {
    FIELDING_ABILITY_WALL_SPLAT,
    FIELDING_ABILITY_WALL_JUMP,
    FIELDING_ABILITY_WALL_CLAMBER,
    FIELDING_ABILITY_SLIDING_CATCH,
    FIELDING_ABILITY_LASER,
    FIELDING_ABILITY_QUICK_THROW,
    FIELDING_ABILITY_SUPER_JUMP,
    FIELDING_ABILITY_MAGICAL_CATCH,
    FIELDING_ABILITY_TONGUE_CATCH,
    FIELDING_ABILITY_SUCTION,
    FIELDING_ABILITY_SUPER_CATCH,
    FIELDING_ABILITY_BALL_DASH,
    FIELDING_ABILITY_BODY_CHECK,
    FIELDING_ABILITY_SUPER_CURVE,
} FIELDING_ABILITY;

typedef enum _GAME_STATUS {
    GAME_STATUS_DEFAULT,
    GAME_STATUS_AT_BAT,
    GAME_STATUS_LIVE_BALL,
    GAME_STATUS_INNING_TRANSITION,
    GAME_STATUS_LOAD_GAME,
    GAME_STATUS_GAME_START_MOVIE,
    GAME_STATUS_TRANSITION_TO_MINIGAME_START,
    GAME_STATUS_TRANSITION_PREPARE_NEXT_PLAY,
    GAME_STATUS_TRANSITION,
    GAME_STATUS_END_OF_GAME, // unsure
    GAME_STATUS_0xA,
    GAME_STATUS_PAUSED,
    GAME_STATUS_0xC,
    GAME_STATUS_HOW_TO_PLAY_SCREEN,
    GAME_STATUS_MVP_END_GAME,
    GAME_STATUS_TRANSITION_MINIGAME_POSTGAME,
    GAME_STATUS_0x10,
    GAME_STATUS_0x11,
    GAME_STATUS_0x12,
    GAME_STATUS_HOMERUN_END,
    GAME_STATUS_HOMERUN_LAP,
    GAME_STATUS_BATTER_CELEBRATION, // post replay
    GAME_STATUS_STAR_CHANCE_VS,
    GAME_STATUS_CHAMPIONSHIP,
    GAME_STATUS_0x18,
    GAME_STATUS_MINIGAME_NEW_ROUND,             // unsure
    GAME_STATUS_TRANSITION_MINIGAME_TO_BATTING, // unsure
    GAME_STATUS_0x1B,
    GAME_STATUS_MINIGAME_SELECT,
    GAME_STATUS_TOY_STADIUM_LOAD,
    GAME_STATUS_TOY_STADIUM_CHARACTER_SELECT,
    GAME_STATUS_0x1F,
    GAME_STATUS_0x20,
    GAME_STATUS_MINIGAME_READY,
    GAME_STATUS_MINIGAME_POST_MENU,
} GAME_STATUS;

typedef enum _SCENE_ID {
    SCENE_ID_0,
    SCENE_ID_AT_BAT,
    SCENE_ID_LIVE_BALL,
    SCENE_ID_REPLAY_AT_BAT,
    SCENE_ID_REPLAY_LIVE_BALL,
} SCENE_ID;

typedef enum _SECONDARY_GAME_MODE {
    SECONDARY_GAME_MODE_NONE, // also exhibition
    SECONDARY_GAME_MODE_TOY_FIELD,
    SECONDARY_GAME_MODE_MINI_GAME_MENU,
    SECONDARY_GAME_MODE_BOBOMB_DERBY,
    SECONDARY_GAME_MODE_WALLBALL,
    SECONDARY_GAME_MODE_BARREL_BATTER,
    SECONDARY_GAME_MODE_CHAINCHOMP_SPRINT,
    SECONDARY_GAME_MODE_PIRANHA_PANIC,
    SECONDARY_GAME_MODE_STAR_DASH,
    SECONDARY_GAME_MODE_0x9,
    SECONDARY_GAME_MODE_PRACTICE_MENU,
    SECONDARY_GAME_MODE_PRACTICE_PITCHING,
    SECONDARY_GAME_MODE_PRACTICE_BATTING,
    SECONDARY_GAME_MODE_PRACTICE_FIELDING,
    SECONDARY_GAME_MODE_PRACTICE_BASERUNNING,
    SECONDARY_GAME_MODE_FREE_BAT_AND_RUNNING,
    SECONDARY_GAME_MODE_FREE_FIELDING,
    SECONDARY_GAME_MODE_RETURN_TO_MENU,
    SECONDARY_GAME_MODE_LOAD_PRACTICE_SCREEN,
} SECONDARY_GAME_MODE;

typedef enum _TRANSITION_CALCULATION_TYPE {
    TRANSITION_CALCULATION_TYPE_0,
    TRANSITION_CALCULATION_TYPE_1,
    TRANSITION_CALCULATION_TYPE_2,
    TRANSITION_CALCULATION_TYPE_3,
    TRANSITION_CALCULATION_TYPE_4,
    TRANSITION_CALCULATION_TYPE_5,
    TRANSITION_CALCULATION_TYPE_6,
    TRANSITION_CALCULATION_TYPE_7,
    TRANSITION_CALCULATION_TYPE_8,
    TRANSITION_CALCULATION_TYPE_9,
    TRANSITION_CALCULATION_TYPE_10,
    TRANSITION_CALCULATION_TYPE_11,
} TRANSITION_CALCULATION_TYPE;

typedef enum _WIN_TYPE {
    WIN_TYPE_0,
    WIN_TYPE_1,
    WIN_TYPE_2,
    WIN_TYPE_3,
    WIN_TYPE_4,
    WIN_TYPE_5,
    WIN_TYPE_6,
} WIN_TYPE;

extern BOOL checkFieldingStat(int, int, E(int, FIELDING_ABILITY));

typedef struct _LogoInfoStruct {
    int ID;
    int variationID;
    int captain;  // unsure
} LogoInfoStruct; // size: 0xC

typedef struct RosterPosition {
    s32 rosterSlot;
    s32 fieldPosition;
} RosterPosition;

typedef struct GameLineup {
    RosterPosition pitcher;
    RosterPosition batters[9];
} GameLineup;

typedef struct _GameControlsStruct {
    /*0x000*/ s32 homeTeamInd;
    /*0x004*/ int teamBatting;
    /*0x008*/ int teamFielding;
    /*0x00C*/ int homeTeamBattingInd_fieldingTeam;
    /*0x010*/ int awayTeamBattingInd_battingTeam;
    /*0x014*/ u32 AIDifficulty0Special3Weak[2];
    /*0x01C*/ s32 _1C;
    /*0x020*/ s32 _20;
    /*0x024*/ LogoInfoStruct logo[2];
    /*0x03C*/ union {
        int battingOrderAndPositionMapping[2][10][2];
        GameLineup lineups[2];
    };
    /*0x0DC*/ int currentBatterPerTeam[2];
    /*0x0E4*/ u32 runnerAIInd[2];
    /*0x0EC*/ u32 teams[2]; // vague name, unsure
    /*0x0F4*/ s32 Team_CaptainRosterLoc[2];
    /*0x0FC*/ u16 FrameCountOfCurrentPitch;
    /*0x0FE*/ u16 FrameCountOfCurrentAtBat_Copy;
    /*0x100*/ s16 CountdownUntilFade;
    /*0x102*/ s16 _102;
    /*0x104*/ s16 framePlayEnd;
    /*0x106*/ s16 _106;
    /*0x108*/ s16 _108;
    /*0x10A*/ s16 bOD_framesInLiveBallScene;
    /*0x10C*/ s16 frameCountdownAtBeginningOfAtBatLockout;
    /*0x10E*/ s16 scoreBook_teamDisplayed;
    /*0x110*/ s16 scoreBook_batter_pitcherStatsDisplayed;
    /*0x112*/ s16 scoreBook_scrollIndex;
    /*0x114*/ s16 _114;
    /*0x116*/ s16 scoreBook_logoFadeDirectionLeft_Right;
    /*0x118*/ s16 _118;
    /*0x11A*/ s16 _11A;
    /*0x11C*/ s16 _11C;
    /*0x11E*/ E(u8, GAME_STATUS) gameStatus;
    /*0x11F*/ E(u8, GAME_STATUS) gameStatus_prev;
    /*0x120*/ E(u8, SCENE_ID) sceneID;
    /*0x121*/ E(u8, SECONDARY_GAME_MODE) secondaryGameMode;
    /*0x122*/ u8 framesOfExitingToMenu;
    /*0x123*/ u8 _123;
    /*0x124*/ u8 _124;
    /*0x125*/ E(u8, TRANSITION_CALCULATION_TYPE) _125;
    /*0x126*/ u8 homeRunWordAnimationCompletedInd;
    /*0x127*/ u8 EventTriggers_EndOfGame;
    /*0x128*/ u8 _128;
    /*0x129*/ u8 EventTriggers_GameHasStarted; // unsure
    /*0x12A*/ u8 playBatterWalkupAnimation;
    /*0x12B*/ u8 pre_PostMiniGameInd;        // unsure
    /*0x12C*/ u8 minigameLastTurnSuccessInd; // unsure
    /*0x12D*/ u8 hudElementLoadingInd;
    /*0x12E*/ u8 hudLoadingRelated; // unsure
    /*0x12F*/ u8 _12F;
    /*0x130*/ E(u8, WIN_TYPE) winType;
    union {
        struct {
            /*0x131*/ u8 _131;
            /*0x132*/ u8 _132;
            artificial_padding(0x132, 0x135, u8);
        };
        struct {
            u8 lineupCounter131[2]; /* 0x131, per team */
            u8 lineupCounter133[2]; /* 0x133, per team */
        };
    };
    /*0x135*/ u8 _135;
    /*0x136*/ u8 _136;
    /*0x137*/ u8 playOverFadeOutStarted;
    /*0x138*/ u8 playOver;
    /*0x139*/ u8 playOverInd;
    /*0x13A*/ u8 walkOffWinInd; // unsure
    /*0x13B*/ u8 gameOverInd;
    /*0x13C*/ u8 scoutFlag_VsScreenInd;
    /*0x13D*/ u8 _13D;
    /*0x13E*/ u8 _13E[2];
    /*0x140*/ u8 _140[2];
    /*0x142*/ u8 teamAIInd[2];
    /*0x144*/ u8 autoFielding[2];
    /*0x146*/ u8 batterHandedness[2];
    /*0x148*/ u8 battingAIInd[2]; // unsure
    /*0x14A*/ u8 TeamStars[2];
    /*0x14C*/ u8 IsStarChance;
    /*0x14D*/ u8 stadiumStarObtained;
    /*0x14E*/ u8 PauseSimulationFrameCount;
    /*0x14F*/ u8 freeFieldingPracticeInd;
    /*0x150*/ frame_t frame_exitMenuShowing;
    /*0x152*/ frame_t frames_memoryCardWriteOnMVP; // unsure
    /*0x154*/ u8 endGameStage;
    /*0x155*/ u8 rosterLoc_skippingCap; // unsure
    /*0x156*/ u8 _156;
    /*0x157*/ u8 _157;
} GameControlsStruct; // size: 0x158

extern GameControlsStruct g_GameLogic;

typedef enum _CHALLENGE_CAPTAIN {
    CHALLENGE_CAPTAIN_MARIO,
    CHALLENGE_CAPTAIN_PEACH,
    CHALLENGE_CAPTAIN_WARIO,
    CHALLENGE_CAPTAIN_DK,
    CHALLENGE_CAPTAIN_YOSHI,
    CHALLENGE_CAPTAIN_BOWSER,
} CHALLENGE_CAPTAIN;

typedef enum _CHARACTER_VARIANT_CLASSIFICATION {
    CHARACTER_VARIANT_CLASSIFICATION_PRIMARY_CAPTAIN,
    CHARACTER_VARIANT_CLASSIFICATION_SECONDARY_CAPTAIN,
    CHARACTER_VARIANT_CLASSIFICATION_UNIQUE_NON_CAPTAIN,
    CHARACTER_VARIANT_CLASSIFICATION_PRIMARY_VARIANT,
    CHARACTER_VARIANT_CLASSIFICATION_SECONDARY_VARIANT,
} CHARACTER_VARIANT_CLASSIFICATION;

typedef enum _STAR_MISSION_TRACKING {
    STAR_MISSION_TRACKING_NOT_COMPLETED = 0,
    STAR_MISSION_TRACKING_TRACK1_COMPLETION = 1,
    STAR_MISSION_TRACKING_COMPLETED_SAVED = 254,
    STAR_MISSION_TRACKING_COMPLETED_CONDITIONALLY = 255,
} STAR_MISSION_TRACKING;

typedef enum _CHALLENGE_RECRUITMENT_CD {
    CHALLENGE_RECRUITMENT_CD_NOT_RECRUITED,
    CHALLENGE_RECRUITMENT_CD_RECRUITED,
    CHALLENGE_RECRUITMENT_CD_ON_BJ_TEAM,
} CHALLENGE_RECRUITMENT_CD;

typedef enum _FIELDING_ABILITIES {
    FIELDING_ABILITIES_WALL_SPLAT = 0x1,
    FIELDING_ABILITIES_WALL_JUMP = 0x2,
    FIELDING_ABILITIES_CLAMBER = 0x4,
    FIELDING_ABILITIES_SLIDING_CATCH = 0x8,
    FIELDING_ABILITIES_LASER = 0x10,
    FIELDING_ABILITIES_QUICK_THROW = 0x20,
    FIELDING_ABILITIES_SUPER_JUMP = 0x40,
    FIELDING_ABILITIES_MAGICAL_CATCH = 0x80,
    FIELDING_ABILITIES_TONGUE_CATCH = 0x100,
    FIELDING_ABILITIES_SUCTION = 0x200,
    FIELDING_ABILITIES_SUPER_CATCH = 0x400,
    FIELDING_ABILITIES_BALL_DASH = 0x800,
    FIELDING_ABILITIES_BODY_CHECK = 0x1000,
    FIELDING_ABILITIES_SUPER_CURVE = 0x2000,
    FIELDING_ABILITIES_UNASSIGNED = 0x4000,
    FIELDING_ABILITIES_UNASSIGNED2 = 0x8000,
} FIELDING_ABILITIES;

typedef struct _starMissionTrackingPair {
    /*0x000*/ E(u8, STAR_MISSION_TRACKING) starMissionStatus;
    /*0x001*/ u8 shownOnPauseMenu;
} starMissionTrackingPair;

typedef struct _ScoutFlagTable {
    /*0x000*/ u8 _0[4];
    /*0x004*/ s8 flags[4][6]; // [difficulty][challengeCaptain]
} ScoutFlagTable;

// This is pack disabled in ghidra.
typedef struct _ChallengeTrackingStruct {
    /*0x000*/ ScoutFlagTable* scoutFlagPointer;
    /*0x004*/ E(u8, CHALLENGE_CAPTAIN) challengeCaptain; // Created by retype action
    /*0x005*/ E(s8, CHARACTER_VARIANT_CLASSIFICATION) variantClassification;
    /*0x006*/ u8 scoutFlagsAchieved;
    /*0x007*/ u8 _7;
    /*0x008*/ u8 _8;
    /*0x009*/ starMissionTrackingPair inGameMissionTracker[10];
    /*0x01D*/ starMissionTrackingPair saveFileMissionTracker[10];
    /*0x031*/ E(s8, CHALLENGE_RECRUITMENT_CD) _31; // 1 = recruited (menus fn_2_7DDC: lbz + cmpwi, so signed)
    /*0x032*/ u8 _32;
    /*0x033*/ u8 _33;
} ChallengeTrackingStruct; // size: 0x34

/* Per-character stats.  54 rows in ZZZZ.dat+0x06CF8800 (file stats.0) are loaded at boot into
   Static_Stats_Tables (lbl_8034E9A0) and copied per player into inMemRoster.  Ranges are the
   retail ones; the readers and units are in .agent/stats.md section 2. */
typedef struct _StatTable {
    /*0x000*/ u8 CurveBallSpeed;        /* 110..130, -> g_Pitcher.curveBallSpeed (fn_3_6EBB4) */
    /*0x001*/ u8 FastBallSpeed;         /* 150..175, -> g_Pitcher.fastBallSpeed */
    /*0x002*/ u8 cursedBall;            /* 40..90, -> g_Pitcher.cursedBallStat; scales batted-ball power */
    /*0x003*/ u8 Curve;                 /* 30..90, -> g_Pitcher.curveStat */
    /*0x004*/ u8 curveControl;          /* 40..90, -> g_Pitcher.curveControlStat */
    /*0x005*/ u8 UnusedBytes[25];       /* 0 in retail; copied with the row (memcpy 0x1E), never read */
    /*0x01E*/ u8 _pad1E[2];             /* alignment padding: never copied */
    /*0x020*/ E(u32, FIELDING_ABILITIES) FieldingStats; /* bit mask, bits 0..13 used (checkFieldingStat) */
    /*0x024*/ s16 CharID;
    /*0x026*/ u8 FieldingArm;           /* throwing hand 0/1, -> g_Pitcher.handedness, glove side */
    /*0x027*/ u8 BattingStance;         /* E(BATTING_HAND) 0 right, 1 left, -> g_Batter.batterHand */
    /*0x028*/ u8 SlapContactSize;       /* 30..90 */
    /*0x029*/ u8 ChargeContactSize;     /* 10..45 */
    /*0x02A*/ u8 SlapHitPower;          /* 5..60 */
    /*0x02B*/ u8 ChargeHitPower;        /* 1..95 */
    /*0x02C*/ u8 BuntingContactSize;    /* 10..80 */
    /*0x02D*/ u8 HitTrajectoryPushPull; /* 0..2 */
    /*0x02E*/ u8 HitTrajectoryHighLow;  /* 0..2 */
    /*0x02F*/ u8 Speed;                 /* 10..90, runner speed */
    /*0x030*/ u8 ThrowingArm;           /* 30..100, fielder throw strength */
    /*0x031*/ E(u8, CHARACTER_CLASS) CharacterClass; /* 0..3 */
    /*0x032*/ u8 Weight;                /* 0..4 */
    /*0x033*/ u8 Captain;               /* 1 for the 12 captains */
    /*0x034*/ u8 CaptainStarHitPitch;   /* E(CAPTAIN_STAR_TYPE) 0..12, batting and pitching captain star */
    /*0x035*/ u8 NonCaptainStarSwing;   /* E(REGULAR_STAR_SWING) 1..3 */
    /*0x036*/ u8 NonCaptainStarPitch;   /* 1 curve, 2 fastball, 3 change-up (g_Pitcher.nonCaptainStarPitch) */
    /*0x037*/ u8 BattingStatBar;        /* menu ratings 1..10 (star: +2, capped at 10) */
    /*0x038*/ u8 PitchingStatBar;
    /*0x039*/ u8 RunningStatBar;
    /*0x03A*/ u8 FieldingStatBar;
} StatTable; // size: 0x3B

/* Chemistry of this row's character with each charID: 0..99, 50 with itself, symmetric in retail.
   Field order follows CHAR_ID; Koopa colours verified from retail portraits (stats.md section 4.2). */
typedef struct _ChemistryTable {
    /*0x000*/ u8 Mario;
    /*0x001*/ u8 Luigi;
    /*0x002*/ u8 DK;
    /*0x003*/ u8 Diddy;
    /*0x004*/ u8 Peach;
    /*0x005*/ u8 Daisy;
    /*0x006*/ u8 Yoshi;
    /*0x007*/ u8 BabyMario;
    /*0x008*/ u8 BabyLuigi;
    /*0x009*/ u8 Bowser;
    /*0x00A*/ u8 Wario;
    /*0x00B*/ u8 Waluigi;
    /*0x00C*/ u8 GreenKoopa;
    /*0x00D*/ u8 RedToad;
    /*0x00E*/ u8 Boo;
    /*0x00F*/ u8 Toadette;
    /*0x010*/ u8 RedShyGuy;
    /*0x011*/ u8 Birdo;
    /*0x012*/ u8 Monty;
    /*0x013*/ u8 BowserJr;
    /*0x014*/ u8 RedParatroopa;
    /*0x015*/ u8 BluePianta;
    /*0x016*/ u8 RedPianta;
    /*0x017*/ u8 YellowPianta;
    /*0x018*/ u8 BlueNoki;
    /*0x019*/ u8 RedNoki;
    /*0x01A*/ u8 GreenNoki;
    /*0x01B*/ u8 HammerBro;
    /*0x01C*/ u8 Toadsworth;
    /*0x01D*/ u8 BlueToad;
    /*0x01E*/ u8 YellowToad;
    /*0x01F*/ u8 GreenToad;
    /*0x020*/ u8 PurpleToad;
    /*0x021*/ u8 BlueMagikoopa;
    /*0x022*/ u8 RedMagikoopa;
    /*0x023*/ u8 GreenMagikoopa;
    /*0x024*/ u8 YellowMagikoopa;
    /*0x025*/ u8 KingBoo;
    /*0x026*/ u8 Petey;
    /*0x027*/ u8 Dixie;
    /*0x028*/ u8 Goomba;
    /*0x029*/ u8 Paragoomba;
    /*0x02A*/ u8 RedKoopa;
    /*0x02B*/ u8 GreenParatroopa;
    /*0x02C*/ u8 BlueShyGuy;
    /*0x02D*/ u8 YellowShyGuy;
    /*0x02E*/ u8 GreenShyGuy;
    /*0x02F*/ u8 BlackShyGuy;
    /*0x030*/ u8 GrayDryBones;
    /*0x031*/ u8 GreenDryBones;
    /*0x032*/ u8 RedDryBones;
    /*0x033*/ u8 BlueDryBones;
    /*0x034*/ u8 FireBro;
    /*0x035*/ u8 BoomerangBro;
} ChemistryTable; // size: 0x36

/* One 0xA0-byte roster / stats row.  StatTable holds a u32 so the compiler pads it to 0x3C; the
   chemistry row really starts at 0x3B, hence the union (fn_2_8940's copy and the asm agree on 0x3B).
   The copies in roster code never touch 0x1E/0x1F, 0x72/0x73, 0x9E/0x9F: original padding. */
typedef struct _CharacterStats {
    union {
        /*0x000*/ StatTable stats;
        struct {
            u8 _statBytes[0x3B];
            /*0x03B*/ union {
                ChemistryTable chemistry;
                u8 chemistryByCharacter[NUM_CHOOSABLE_CHARACTERS];
            };
            /*0x071*/ u8 BytesAfterChemistry[3]; /* [0] copied, never read, 0 in retail; [1..2] padding */
            /*0x074*/ u16 UnusedShorts[21];        /* copied, never read, 0 in retail */
            /*0x09E*/ u8 _pad9E[2];
        };
    };
} CharacterStats; // size: 0xA0
STATIC_ASSERT(sizeof(CharacterStats) == 0xA0);

extern CharacterStats inMemRoster[TEAMS_PER_GAME][PLAYERS_PER_TEAM];

/* Field-by-field copy of a stats row (lvalues).  Every roster copier in the DOL and menus.rel inlines
   exactly this sequence (fn_2_8940, fn_2_8CF8, fn_2_9ACC, characterSelectScreen, fn_80068838,
   transferStatsToInMemRoster, fn_800471F4, ...): memcpy of the 0x1E pitching bytes, the scalar fields,
   memcpy of each small array, then the 21 trailing halfwords.  Bytes 0x1E/0x1F, 0x72/0x73 and
   0x9E/0x9F are never copied (padding).  See .agent/roster_flow.md section 3. */
#define COPY_STATS_ROW(dst, src)                                                              \
    memcpy(&(dst), &(src), 0x1E);                                                             \
    (dst).stats.CharID = (src).stats.CharID;                                                  \
    (dst).stats.FieldingArm = (src).stats.FieldingArm;                                        \
    (dst).stats.BattingStance = (src).stats.BattingStance;                                    \
    memcpy(&(dst).stats.SlapContactSize, &(src).stats.SlapContactSize, 2);                    \
    memcpy(&(dst).stats.SlapHitPower, &(src).stats.SlapHitPower, 2);                          \
    (dst).stats.BuntingContactSize = (src).stats.BuntingContactSize;                          \
    (dst).stats.HitTrajectoryPushPull = (src).stats.HitTrajectoryPushPull;                    \
    (dst).stats.HitTrajectoryHighLow = (src).stats.HitTrajectoryHighLow;                      \
    (dst).stats.Speed = (src).stats.Speed;                                                    \
    (dst).stats.ThrowingArm = (src).stats.ThrowingArm;                                        \
    (dst).stats.CharacterClass = (src).stats.CharacterClass;                                  \
    (dst).stats.Weight = (src).stats.Weight;                                                  \
    (dst).stats.Captain = (src).stats.Captain;                                                \
    (dst).stats.CaptainStarHitPitch = (src).stats.CaptainStarHitPitch;                        \
    memcpy(&(dst).stats.NonCaptainStarSwing, &(src).stats.NonCaptainStarSwing, 2);            \
    (dst).stats.FieldingStats = (src).stats.FieldingStats;                                    \
    memcpy(&(dst).stats.BattingStatBar, &(src).stats.BattingStatBar, 4);                      \
    memcpy(&(dst).chemistry, &(src).chemistry, sizeof(ChemistryTable));                       \
    (dst).BytesAfterChemistry[0] = (src).BytesAfterChemistry[0];                              \
    (dst).UnusedShorts[0] = (src).UnusedShorts[0];                                            \
    (dst).UnusedShorts[1] = (src).UnusedShorts[1];                                            \
    (dst).UnusedShorts[2] = (src).UnusedShorts[2];                                            \
    (dst).UnusedShorts[3] = (src).UnusedShorts[3];                                            \
    (dst).UnusedShorts[4] = (src).UnusedShorts[4];                                            \
    (dst).UnusedShorts[5] = (src).UnusedShorts[5];                                            \
    (dst).UnusedShorts[6] = (src).UnusedShorts[6];                                            \
    (dst).UnusedShorts[7] = (src).UnusedShorts[7];                                            \
    (dst).UnusedShorts[8] = (src).UnusedShorts[8];                                            \
    (dst).UnusedShorts[9] = (src).UnusedShorts[9];                                            \
    (dst).UnusedShorts[10] = (src).UnusedShorts[10];                                          \
    (dst).UnusedShorts[11] = (src).UnusedShorts[11];                                          \
    (dst).UnusedShorts[12] = (src).UnusedShorts[12];                                          \
    (dst).UnusedShorts[13] = (src).UnusedShorts[13];                                          \
    (dst).UnusedShorts[14] = (src).UnusedShorts[14];                                          \
    (dst).UnusedShorts[15] = (src).UnusedShorts[15];                                          \
    (dst).UnusedShorts[16] = (src).UnusedShorts[16];                                          \
    (dst).UnusedShorts[17] = (src).UnusedShorts[17];                                          \
    (dst).UnusedShorts[18] = (src).UnusedShorts[18];                                          \
    (dst).UnusedShorts[19] = (src).UnusedShorts[19];                                          \
    (dst).UnusedShorts[20] = (src).UnusedShorts[20]

typedef struct _UnkSimulationRelatedStruct {
    /*0x00*/ u32 _00; // frameCountRelated
    /*0x04*/ u8 _04;  // loadingStateRelated?
    /*0x05*/ u8 _05;  // highLevelSimulationIndicator
    /*0x06*/ u8 _06;  // highLevelSimulationSomething
    /*0x07*/ u8 _07;
    /*0x08*/ u8 _08; // endDemo?
    /*0x09*/ u8 _09;
    // padding 2 bytes
} UnkSimulationRelatedStruct; // size: 0xC

extern UnkSimulationRelatedStruct unkSimulationRelatedStruct;

extern f32 vecDotProduct(VecXYZ* a, VecXYZ* b);

/* Challenge-mode lineup entry written by the roster "ready" action (menus fn_2_3624 / fn_2_5444)
   from the team-0 roster; fn_2_33BC compares the batting orders. */
typedef struct _ChallengeLineupEntry {
    /*0x0*/ s16 charID;
    /*0x1*/ u8 slot;
    /*0x3*/ s8 order;
    /*0x4*/ u8 _pad4[2];
} ChallengeLineupEntry; // size: 0x6

// Whole 0x4508-byte block at 0x80361C50 (Ghidra splits it into several labels).
typedef struct _ChallengeSaveData {
    /*0x0000*/ ChallengeTrackingStruct missions[54];
    /*0x0AF8*/ u8 _padAF8[0x40B8 - 0xAF8];
    /*0x40B8*/ ChallengeLineupEntry lineup[9];
    /*0x40EE*/ u8 _pad40EE[0x43D6 - 0x40EE];
    /*0x43D6*/ u8 unk43D6[54];
    /*0x440C*/ u8 _pad440C[0x4415 - 0x440C];
    /*0x4415*/ u8 challengeDifficulty;
    /*0x4416*/ u8 _pad4416[0x441C - 0x4416];
    /*0x441C*/ u8 challengeCaptain;
    /*0x441D*/ u8 challengeCaptainID;
    /*0x441E*/ u8 opponentCaptain;
    /*0x441F*/ u8 opponentCaptainCharID;
    /*0x4420*/ u8 _pad4420[0x4422 - 0x4420];
    /*0x4422*/ u8 unk4422;
    /*0x4423*/ u8 _pad4423[0x44EF - 0x4423];
    /*0x44EF*/ u8 unk44EF;
    /*0x44F0*/ u8 _pad44F0[0x4508 - 0x44F0];
} ChallengeSaveData; // size: 0x4508

extern ChallengeSaveData starMissionCompletionTracker;

typedef struct {
    /*0x00*/ VecXYZ pos;
    /*0x0C*/ VecXYZ rot;
    /*0x18*/ f32 _18;
    /*0x1C*/ s32 _1C;
    /*0x20*/ s16 unk_0x20;
    /*0x22*/ s16 unk_0x22;
    /*0x24*/ u8 _pad24[2];
    /*0x26*/ u8 active;
    /*0x27*/ u8 _27;
} MinigameObject; // size: 0x28

typedef struct _SomeStarDashStruct {
    /*0x000*/ s16 _0[2];
    /*0x004*/ u8 _4[6];
    /*0x00A*/ u8 _A[4];  // float stored unaligned at 0x0A
    /*0x00E*/ u8 pad[26];
} SomeStarDashStruct; // size: 0x28

typedef struct _UnkStarDashFloatStruct {
    /*0x000*/ f32 _0;
    /*0x004*/ f32 _4;
    /*0x008*/ f32 _8;
    /*0x00C*/ f32 _C;
    /*0x010*/ f32 _10;
    /*0x014*/ f32 _14;
    /*0x018*/ f32 _18;
    /*0x01C*/ f32 _1C;
    /*0x020*/ s16 _20;
} UnkStarDashFloatStruct; // size: 0x22

typedef struct _MaybeWallBallStruct {
    /*0x000*/ f32 _0; // start of wall ball struct?
    /*0x004*/ f32 _4;
    /*0x008*/ f32 zPositionOfSomeWall;
    /*0x00C*/ f32 _C;
    /*0x010*/ f32 _10;
    /*0x014*/ f32 _14;
    /*0x018*/ f32 _18;
    /*0x01C*/ f32 _1C;
    /*0x020*/ f32 _20;
    /*0x024*/ s16 _24;
    /*0x026*/ s16 _26;
    /*0x028*/ u8 _28;
    /*0x029*/ u8 coinGenerationCategory;
    /*0x02A*/ u8 coinRelated[26];
} MaybeWallBallStruct; // size: 0x44

typedef struct WallBallMovingWall {
    VecXYZ position; /* 0x00 */
    VecXYZ target;   /* 0x0C */
    u8 _pad18[0x10];
    u8 state;       /* 0x28 */
    u8 _pad29[3];
} WallBallMovingWall;
STATIC_ASSERT(sizeof(WallBallMovingWall) == 0x2C);

typedef struct _WallBallPlayerSortInfo {
    /*0x00*/ u8 _00[0x28];
    /*0x28*/ u8 _28;
    /*0x29*/ u8 _29;
    /*0x2A*/ u8 _2A;
    /*0x2B*/ u8 _2B;
} WallBallPlayerSortInfo; // size: 0x2C

typedef union _WallBallSortInfoOverlay {
    MaybeWallBallStruct wallBallStruct;
    WallBallPlayerSortInfo wallBallPlayerSortInfo[4];
} WallBallSortInfoOverlay; // size: 0xB0

typedef struct _BB_barrelStruct {
    /*0x000*/ VecXYZ currentPos;
    /*0x00C*/ VecXYZ desiredPos;
    /*0x018*/ VecXYZ posAtStartOfTurn;
    /*0x024*/ f32 velo_bounceUpOnBlowUp;
    /*0x028*/ f32 _28;
    /*0x02C*/ s16 animationCounter;
    /*0x02E*/ s16 delayUntilBlownUp;
    /*0x030*/ u8 barrelState;
    /*0x031*/ u8 barrelColour;
    /*0x032*/ u8 replacingBarrelInd;
    /*0x033*/ u8 pad;
} BB_barrelStruct; // size: 0x34

typedef struct _UnkStructMinigame {
    /*0x000*/ VecXYZ _0;
    /*0x00C*/ VecXYZ _C;
    /*0x018*/ s32 coinSlots[10]; // wall ball: coin slots reserved for the bonus burst
    /*0x040*/ u8 _40[4];
} UnkStructMinigame; // size: 0x44

/* Wall-ball ball (game/rep_3520): one of the four slots at g_Minigame+0xBB0. */
typedef struct Rep3520Ball {
    Vec pos;            /* 0x00 */
    Vec vel;            /* 0x0C */
    Vec rot;            /* 0x18 */
    Vec rotVel;         /* 0x24 */
    f32 unk_0x30;       /* 0x30 degrees: this slot's share of the circle */
    f32 unk_0x34;       /* 0x34 degrees */
    s16 timer38;        /* 0x38 */
    s16 frames3A;       /* 0x3A */
    s8 slot3C;          /* 0x3C index into g_Minigame._1D78 */
    u8 state3D;         /* 0x3D */
    u8 flag3E;          /* 0x3E */
    u8 count3F;         /* 0x3F */
} Rep3520Ball;
STATIC_ASSERT(sizeof(Rep3520Ball) == 0x40);

typedef struct {
    /*0x00*/ f32 _00;
    /*0x04*/ f32 unk4;
    /*0x08*/ f32 _08;
    /*0x0C*/ u8 _0C[0x18 - 0x0C];
    /*0x18*/ f32 unk18;
    /*0x1C*/ f32 unk1C;
    /*0x20*/ f32 unk20;
    /*0x24*/ u8 _24[0x3D - 0x24];
    /*0x3D*/ u8 unk3D;
    /*0x3E*/ u8 _3E[2];
} MiniGamePosElement; // size: 0x40

typedef struct _MiniGameControlStruct {
    /*0x000*/ s8 characterIndex[4];
    /*0x004*/ u8 _4;
    /*0x005*/ u8 _5;
    /*0x006*/ u8 _6;
    /*0x007*/ u8 _7;
    /*0x008*/ u8 _8;
    /*0x009*/ u8 _9;
    /*0x00A*/ u8 _A;
    /*0x00B*/ u8 _B;
    /*0x00C*/ u8 battingHandedness[4];
    /*0x010*/ u8 aIStrength[4];
    /*0x014*/ u8 _14;
    /*0x015*/ u8 _15;
} MiniGameControlStruct; // size: 0x16

/*foul	1
caught	2
groundRuleDouble	4
homerun	6	*/
typedef enum _TOY_FIELD_RESULT {
    TOY_FIELD_RESULT_FOUL = 1,
    TOY_FIELD_RESULT_CAUGHT = 2,
    TOY_FIELD_RESULT_GROUND_RULE_DOUBLE = 4,
    TOY_FIELD_RESULT_HOMERUN = 6
} TOY_FIELD_RESULT;

/*None	0
BobOmbDerby	1
WallBall	2
BarrelBatter	3
ChainChompSprint	4
PiranhaPanic	5
StarDash	6
MarioGrandPrix	7	*/

typedef enum _MINI_GAME_ID {
    MINI_GAME_ID_NONE = 0,
    MINI_GAME_ID_BOBOMB_DERBY = 1,
    MINI_GAME_ID_WALLBALL = 2,
    MINI_GAME_ID_BARREL_BATTER = 3,
    MINI_GAME_ID_CHAINCHOMP_SPRINT = 4,
    MINI_GAME_ID_PIRANHA_PANIC = 5,
    MINI_GAME_ID_STAR_DASH = 6,
    MINI_GAME_ID_MARIO_GRAND_PRIX = 7
} MINI_GAME_ID;

/*multiplayer/ChallengeEasy	0
ChallengeNormal	1
challengeHard	2
soloNonChallenge	3	*/
typedef enum _MINIGAME_DIFFICULTY {
    MINIGAME_DIFFICULTY_MULTIPLAYER_CHALLENGE_EASY = 0,
    MINIGAME_DIFFICULTY_MULTIPLAYER_CHALLENGE_NORMAL = 1,
    MINIGAME_DIFFICULTY_MULTIPLAYER_CHALLENGE_HARD = 2,
    MINIGAME_DIFFICULTY_SOLO_NON_CHALLENGE = 3
} MINIGAME_DIFFICULTY;

/*calculateNewWalls	0
dropInNewWalls	1
pitchOrWaitingForPitch	2	*/

typedef enum _WALL_BALL_GAME_STATE {
    WALL_BALL_GAME_STATE_CALCULATE_NEW_WALLS = 0,
    WALL_BALL_GAME_STATE_DROP_IN_NEW_WALLS = 1,
    WALL_BALL_GAME_STATE_PITCH_OR_WAITING_FOR_PITCH = 2
} WALL_BALL_GAME_STATE;

typedef struct QueueEntry QueueEntry;

typedef struct {
    s8 fieldA;   // +0
    u8 _1;       // +1
    s8 fieldB;   // +2
    s8 _3;       // +3
    s8 _4;       // +4
    u8 _5[2];    // +5..+6
    u8 _7;       // +7
    u8 _8;       // +8
} MinigameTeamEntry; // size 9

typedef struct MinigameProgressItem {
    VecXYZ pos;         // 0x00
    f32 unk_0xC;        // 0x0C
    f32 rotationY;      // 0x10
    f32 unk_0x14;       // 0x14
    s16 unk_0x18;       // 0x18
    s16 field_0x1A;     // 0x1A
    s16 field_0x1C;     // 0x1C
    s16 unk_0x1E;       // 0x1E
    s16 unk_0x20;       // 0x20
    s16 unk_0x22;       // 0x22
    s16 unk_0x24;       // 0x24
    s16 unk_0x26;       // 0x26
    s16 field_0x28;     // 0x28
    u8 field_0x2A;      // 0x2A
    u8 field_0x2B;      // 0x2B
    u8 unk_0x2C;        // 0x2C
    u8 unk_0x2D;        // 0x2D
    u8 unk_0x2E;        // 0x2E
    s8 unk_0x2F[4];     // 0x2F
    u8 field_0x33;      // 0x33
    s8 unk_0x34;        // 0x34
    s8 unk_0x35;        // 0x35
    u8 _pad36[0x2];     // 0x36
} MinigameProgressItem; // Size: 0x38

typedef struct MinigameRandomTarget {
    s16 value;
    u8 _2;
    s8 active;
} MinigameRandomTarget;

typedef struct MinigameTargetSpawn {
    /* 0x0 */ s16 value;
    /* 0x2 */ u8 _2[3];
    /* 0x5 */ u8 unk5;
    /* 0x6 */ s8 unk6;
    /* 0x7 */ s8 unk7;
} MinigameTargetSpawn; // size 0x8

typedef struct MinigameTargetSpeed {
    /* 0x0 */ f32 speed;
    /* 0x4 */ s16 unk4;
    /* 0x6 */ u8 _6[2];
} MinigameTargetSpeed; // size 0x8

typedef struct _MiniGameStruct {
    /*0x000*/ MinigameProgressItem progressItems[3];
    /*0x0A8*/ MinigameObject objects[40]; // stride 0x28, ends at 0x6E8
    /*0x6E8*/ f32 _6E8;
    /*0x6EC*/ f32 _6EC;
    /*0x6F0*/ f32 _6F0;
    /*0x6F4*/ f32 _6F4;
    /*0x6F8*/ f32 _6F8;
    /*0x6FC*/ f32 _6FC;
    /*0x700*/ f32 _700;
    /*0x704*/ f32 _704;
    /*0x708*/ f32 _708;
    /*0x70C*/ f32 _70C;
    /*0x710*/ f32 _710;
    /*0x714*/ f32 _714;
    /*0x718*/ u8 pad2[12];
    /*0x724*/ s16 _724;
    /*0x726*/ s16 _726;
    /*0x728*/ s16 _728;
    /*0x72A*/ u8 _72A;
    /*0x72B*/ u8 _72B;
    union {
        WallBallMovingWall movingWalls[7];
        struct {
            /*0x72C*/ WallBallSortInfoOverlay wallBallSortInfoOverlay;
            /*0x7DC*/ u8 _7DC;
            /*0x7DD*/ u8 _7DD;
            /*0x7DE*/ u8 _7DE;
            /*0x7DF*/ u8 _7DF;
            /*0x7E0*/ u8 _7E0;
            /*0x7E1*/ u8 _7E1;
            /*0x7E2*/ u8 _7E2;
            /*0x7E3*/ u8 _7E3;
            /*0x7E4*/ u8 _7E4;
            /*0x7E5*/ u8 _7E5;
            /*0x7E6*/ u8 _7E6;
            /*0x7E7*/ u8 _7E7;
            /*0x7E8*/ u8 _7E8;
            /*0x7E9*/ u8 _7E9;
            /*0x7EA*/ u8 _7EA;
            /*0x7EB*/ u8 _7EB;
            /*0x7EC*/ u8 _7EC;
            /*0x7ED*/ u8 _7ED;
            /*0x7EE*/ u8 _7EE;
            /*0x7EF*/ u8 _7EF;
            /*0x7F0*/ u8 _7F0;
            /*0x7F1*/ u8 _7F1;
            /*0x7F2*/ u8 _7F2;
            /*0x7F3*/ u8 _7F3;
            /*0x7F4*/ u8 _7F4;
            /*0x7F5*/ u8 _7F5;
            /*0x7F6*/ u8 _7F6;
            /*0x7F7*/ u8 _7F7;
            /*0x7F8*/ u8 _7F8;
            /*0x7F9*/ u8 _7F9;
            /*0x7FA*/ u8 _7FA;
            /*0x7FB*/ u8 _7FB;
            /*0x7FC*/ u8 _7FC;
            /*0x7FD*/ u8 _7FD;
            /*0x7FE*/ u8 _7FE;
            /*0x7FF*/ u8 _7FF;
            /*0x800*/ u8 _800;
            /*0x801*/ u8 _801;
            /*0x802*/ u8 _802;
            /*0x803*/ u8 _803;
            /*0x804*/ u8 _804;
            /*0x805*/ u8 _805;
            /*0x806*/ u8 _806;
            /*0x807*/ u8 _807;
            /*0x808*/ u8 _808;
            /*0x809*/ u8 _809;
            /*0x80A*/ u8 _80A;
            /*0x80B*/ u8 _80B;
            /*0x80C*/ u8 _80C;
            /*0x80D*/ u8 _80D;
            /*0x80E*/ u8 _80E;
            /*0x80F*/ u8 _80F;
            /*0x810*/ u8 _810;
            /*0x811*/ u8 _811;
            /*0x812*/ u8 _812;
            /*0x813*/ u8 _813;
            /*0x814*/ u8 _814;
            /*0x815*/ u8 _815;
            /*0x816*/ u8 _816;
            /*0x817*/ u8 _817;
            /*0x818*/ u8 _818;
            /*0x819*/ u8 _819;
            /*0x81A*/ u8 _81A;
            /*0x81B*/ u8 _81B;
            /*0x81C*/ u8 _81C;
            /*0x81D*/ u8 _81D;
            /*0x81E*/ u8 _81E;
            /*0x81F*/ u8 _81F;
            /*0x820*/ u8 _820;
            /*0x821*/ u8 _821;
            /*0x822*/ u8 _822;
            /*0x823*/ u8 _823;
            /*0x824*/ u8 _824;
            /*0x825*/ u8 _825;
            /*0x826*/ u8 _826;
            /*0x827*/ u8 _827;
            /*0x828*/ u8 _828;
            /*0x829*/ u8 _829;
            /*0x82A*/ u8 _82A;
            /*0x82B*/ u8 _82B;
            /*0x82C*/ u8 _82C;
            /*0x82D*/ u8 _82D;
            /*0x82E*/ u8 _82E;
            /*0x82F*/ u8 _82F;
            /*0x830*/ u8 _830;
            /*0x831*/ u8 _831;
            /*0x832*/ u8 _832;
            /*0x833*/ u8 _833;
            /*0x834*/ u8 _834;
            /*0x835*/ u8 _835;
            /*0x836*/ u8 _836;
            /*0x837*/ u8 _837;
            /*0x838*/ u8 _838;
            /*0x839*/ u8 _839;
            /*0x83A*/ u8 _83A;
            /*0x83B*/ u8 _83B;
            /*0x83C*/ u8 _83C;
            /*0x83D*/ u8 _83D;
            /*0x83E*/ u8 _83E;
            /*0x83F*/ u8 _83F;
            /*0x840*/ u8 _840;
            /*0x841*/ u8 _841;
            /*0x842*/ u8 _842;
            /*0x843*/ u8 _843;
            /*0x844*/ u8 _844;
            /*0x845*/ u8 _845;
            /*0x846*/ u8 _846;
            /*0x847*/ u8 _847;
            /*0x848*/ u8 _848;
            /*0x849*/ u8 _849;
            /*0x84A*/ u8 _84A;
            /*0x84B*/ u8 _84B;
            /*0x84C*/ u8 _84C;
            /*0x84D*/ u8 _84D;
            /*0x84E*/ u8 _84E;
            /*0x84F*/ u8 _84F;
            /*0x850*/ u8 _850;
            /*0x851*/ u8 _851;
            /*0x852*/ u8 _852;
            /*0x853*/ u8 _853;
            /*0x854*/ u8 _854;
            /*0x855*/ u8 _855;
            /*0x856*/ u8 _856;
            /*0x857*/ u8 _857;
            /*0x858*/ u8 _858;
            /*0x859*/ u8 _859;
            /*0x85A*/ u8 _85A;
            /*0x85B*/ u8 _85B;
            /*0x85C*/ s16 _85C;
            /*0x85E*/ u8 wallBallWall2Pos;
            /*0x85F*/ u8 pad3;
        };
    };
    /*0x860*/ BB_barrelStruct barrels[15];
    /*0xB6C*/ UnkStructMinigame _B6C;
    union {
        /*0xBB0*/ MiniGamePosElement unkBB0[4];
        /*0xBB0*/ Rep3520Ball wallBallBalls[4]; // wall ball's view of the same four slots
    };
    /*0xCB0*/ f32 _CB0;
    /*0xCB4*/ f32 _CB4;
    /*0xCB8*/ f32 _CB8;
    /*0xCBC*/ f32 _CBC;
    /*0xCC0*/ f32 _CC0;
    /*0xCC4*/ f32 _CC4;
    /*0xCC8*/ f32 _CC8;
    /*0xCCC*/ s16 _CCC;
    /*0xCCE*/ u8 _CCE[2];
    /*0xCD0*/ VecXYZ wallBall_coinCoordinates[100];
    /*0x1180*/ VecXYZ wallBall_coinVelocity[100];
    /*0x1630*/ f32 _1630;
    /*0x1634*/ u8 pad10[396];
    /*0x17C0*/ s32 _17C0;
    /*0x17C4*/ u32 _17C4;
    /*0x17C8*/ s16 wallBall_coinsVisibleFrameCounter[100];
    /*0x1890*/ s16 miniGameCurrentPoints[4];
    /*0x1898*/ s16 miniGameLatestPoints[4];
    /*0x18A0*/ s16 _18A0;
    /*0x18A2*/ s16 bB_bombBarrelHitInd;
    /*0x18A4*/ s16 bB_bombBarrelID;
    /*0x18A6*/ s16 _18A6;
    /*0x18A8*/ s16 bODControllerInputAllowedInd;
    /*0x18AA*/ s16 framesSincePanelHit;
    /*0x18AC*/ u8 pad12[12];
    /*0x18B8*/ s16 _18B8;
    /*0x18BA*/ s16 _18BA;
    /*0x18BC*/ union {
        s32 minigamePoints_current_Latest[4];
        struct {
            s16 current;
            s16 latest;
        } minigamePointsPair[4];
    };
    /*0x18CC*/ union {
        MiniGameControlStruct minigameControlStruct[2];
        struct {
            s8 characterIndex[4];      /* 0x18CC */
            u8 _18D0[8];               /* 0x18D0 */
            u8 battingHandedness[4];   /* 0x18D8 */
            u8 aIStrength[4];          /* 0x18DC */
            s8 battingOrder[4];        /* 0x18E0, indexed by turnNumberWithinRound */
            s8 playerOrder[4];         /* 0x18E4 */
            u8 _18E8[4];               /* 0x18E8 */
            u8 _18EC[8];               /* 0x18EC */
            s8 fielderRosterIDs[4];    /* 0x18F4 */
        } players;
    };
    /*0x18F8*/ s8 minigameFielderIndex[4];
    /*0x18FC*/ s8 _18FC[4];
    /*0x1900*/ s8 _1900[4];
    /*0x1904*/ s8 minigamePlayerSelectedOrder;
    /*0x1905*/ s8 rosterID;
    /*0x1906*/ u8 miniGameNumberOfParticipants;
    /*0x1907*/ u8 _1907;
    /*0x1908*/ s8 _1908;
    /*0x1909*/ u8 multiPlayerInd;
    /*0x190A*/ u8 _190A;
    /*0x190B*/ u8 turnOverStatus;
    /*0x190C*/ u8 turnNumberWithinRound;
    /*0x190D*/ u8 _190D;
    /*0x190E*/ u8 _190E;
    /*0x190F*/ u8 _190F;
    /*0x1910*/ u8 _1910;
    /*0x1911*/ u8 _1911;
    /*0x1912*/ u8 pointsTargetReachedInd;
    /*0x1913*/ u8 _1913;
    /*0x1914*/ u8 _1914[4];
    /*0x1918*/ u8 _1918[4];
    /*0x191C*/ u8 _191C;
    /*0x191D*/ u8 _191D;
    /*0x191E*/ u8 _191E;
    /*0x191F*/ u8 _191F;
    /*0x1920*/ E(u8, TOY_FIELD_RESULT) toyFieldBallStateResult2;
    /*0x1921*/ u8 _1921;
    /*0x1922*/ u8 _1922;
    /*0x1923*/ u8 minigameRelatedIndex;
    /*0x1924*/ u8 runnerNum;
    /*0x1925*/ u8 _1925;
    /*0x1926*/ u8 toyFieldStateInd_collisionRelated;
    /*0x1927*/ u8 _1927;
    /*0x1928*/ s16 _1928;
    /*0x192A*/ u8 _192A;
    /*0x192B*/ u8 _192B;
    /*0x192C*/ u8 _192C;
    /*0x192D*/ u8 fieldingOrderMode;
    /*0x192E*/ u8 _192E;
    /*0x192F*/ u8 _192F;
    /*0x1930*/ u8 _1930;
    /*0x1931*/ u8 _1931;
    /*0x1932*/ s16 _1932;
    /*0x1934*/ u8 _1934;
    /*0x1935*/ u8 fieldOrder[4];
    /*0x1939*/ u8 _1939;
    /*0x193A*/ u8 wallBall_coinsVisibleInd[100];
    /*0x199E*/ u8 _199E;
    /*0x199F*/ u8 panelHitInd;
    /*0x19A0*/ u8 _19A0;
    /*0x19A1*/ u8 _19A1;
    /*0x19A2*/ u8 _19A2;
    /*0x19A3*/ u8 _19A3;
    /*0x19A4*/ bool TF_ballDespawnedInd;
    /*0x19A5*/ u8 _19A5;
    /*0x19A6*/ u8 _19A6;
    /*0x19A7*/ u8 _19A7;
    /*0x19A8*/ u8 challenge_minigame_haven_tWonYetIndicator;
    /*0x19A9*/ u8 _19A9;
    /*0x19AA*/ u8 _19AA;
    /*0x19AB*/ u8 _19AB;
    /*0x19AC*/ f32 lastKnownBallPosX;
    /*0x19B0*/ f32 lastKnownBallPosZ;
    /*0x19B4*/ s16 toyField_selectedTurns;
    /*0x19B6*/ s16 toyField_turnNumber;
    /*0x19B8*/ s16 TF_framesSinceHittingPanel;
    /*0x19BA*/ s16 _19BA;
    /*0x19BC*/ s16 _19BC;
    /*0x19BE*/ u8 playerResult[4][2];
    /*0x19C6*/ u8 _19C6;
    /*0x19C7*/ u8 _19C7;
    /*0x19C8*/ u8 maybeTFCollisionResultState;
    /*0x19C9*/ E(u8, TOY_FIELD_RESULT) toyFieldBallStateResult;
    /*0x19CA*/ u8 toyField_next_CoinsX2_TurnNumber;
    /*0x19CB*/ u8 toyField_pointMultiplier;
    /*0x19CC*/ u8 toyfield_waitFor_CoinsX2_AnimationToEnd;
    /*0x19CD*/ u8 _19CD;
    /*0x19CE*/ u8 _19CE;
    /*0x19CF*/ u8 _19CF;
    /*0x19D0*/ u8 unk_0x19D0; /* byte flag (fn_3_2CBE0) */
    /*0x19D1*/ u8 _pad19D1;
    /*0x19D2*/ s16 _19D2[4];
    /*0x19DA*/ s8 _19DA[4];
    /*0x19DE*/ u8 _19DE;
    /*0x19DF*/ u8 _19DF;
    /*0x19E0*/ u8 _19E0;
    /*0x19E1*/ u8 _19E1;
    /*0x19E2*/ u8 _19E2;
    /*0x19E3*/ u8 _19E3;
    /*0x19E4*/ union { s16 _19E4; u8 _19E4_u8; };
    /*0x19E6*/ u8 _19E6;
    /*0x19E7*/ u8 _19E7;
    /*0x19E8*/ MinigameTeamEntry teamEntries[4]; // 4 × 9 = 36 bytes, ends at 0x1A0C
    /*0x1A0C*/ s8 _1A0C;
    /*0x1A0D*/ u8 _1A0D;
    /*0x1A0E*/ u8 _1A0E;
    /*0x1A0F*/ s8 _1A0F[4];
    /*0x1A13*/ u8 _1A13[4];
    /*0x1A17*/ u8 battingHandedness[9];
    /*0x1A20*/ u8 _1A20;
    /*0x1A21*/ u8 _1A21;
    /*0x1A22*/ u8 _1A22;
    /*0x1A23*/ u8 _1A23;
    /*0x1A24*/ u8 _1A24[2];
    /*0x1A26*/ s16 pointsReqToWin_challenge;
    /*0x1A28*/ s16 someGraphicFrameCountdown;
    /*0x1A2A*/ E(u8, MINI_GAME_ID) GameMode_MiniGame;
    /*0x1A2B*/ E(u8, MINIGAME_DIFFICULTY) soloMinigameDifficulty;
    /*0x1A2C*/ s8 _1A2C;
    /*0x1A2D*/ u8 miniGameTurnCounter;
    /*0x1A2E*/ u8 bB_pitchesRemainingInTurn;
    /*0x1A2F*/ u8 bODRoundStartingNumPitches;
    /*0x1A30*/ u8 pad17[7];
    /*0x1A37*/ u8 _1A37;
    /*0x1A38*/ u8 _1A38;
    /*0x1A39*/ u8 _1A39;
    /*0x1A3A*/ u8 _1A3A;
    /*0x1A3B*/ u8 pauseInd;
    /*0x1A3C*/ u8 _1A3C;
    /*0x1A3D*/ u8 _1A3D;
    /*0x1A3E*/ u8 _1A3E;
    /*0x1A3F*/ u8 _1A3F;
    /*0x1A40*/ u8 _1A40;
    /*0x1A41*/ u8 _1A41;
    /*0x1A42*/ u8 bODRelated;
    /*0x1A43*/ u8 _1A43;
    /*0x1A44*/ u8 _1A44;
    /*0x1A45*/ u8 _1A45;
    /*0x1A46*/ u8 _1A46[2];
    /*0x1A48*/ f32 wallBallSomeXPos;
    /*0x1A4C*/ f32 wallBallSomeZPos;
    /*0x1A50*/ f32 wallBallWaitingLocations[8];
    /*0x1A70*/ s16 wallBallPitcherRotationCounter;
    /*0x1A72*/ s16 postBallStoppedCounter;
    /*0x1A74*/ s16 wallBallPitchPower;
    /*0x1A76*/ s16 wallBallPitchPowerRemaining;
    /*0x1A78*/ s16 _1A78;
    /*0x1A7A*/ s16 wallBall_UnknownAlways0;
    /*0x1A7C*/ u8 wallBallSpecialWallPos;
    /*0x1A7D*/ u8 _1A7D;
    /*0x1A7E*/ u8 wallBallRotatePitchersInd;
    /*0x1A7F*/ E(u8, WALL_BALL_GAME_STATE) wallBallGameState;
    /*0x1A80*/ u8 _1A80;
    /*0x1A81*/ bool ballStoppedBreakingWallsInd;
    /*0x1A82*/ u8 wallIndexTracker[7];
    /*0x1A89*/ u8 wallBall_hitNoteBlock;
    /*0x1A8A*/ u8 wallBall_hitBowserWall;
    /*0x1A8B*/ s8 _1A8B;
    /*0x1A8C*/ u8 _1A8C[2];
    /*0x1A8E*/ s16 bOD_HitPowerOfEachChar[4];
    /*0x1A96*/ u8 bODRelated5[10];
    /*0x1AA0*/ u8 _1AA0[3];
    /*0x1AA3*/ u8 _1AA3;
    /*0x1AA4*/ u8 _1AA4;
    /*0x1AA5*/ u8 _1AA5;
    /*0x1AA6*/ u8 _1AA6;
    /*0x1AA7*/ u8 _1AA7;
    /*0x1AA8*/ u8 _1AA8;
    /*0x1AA9*/ u8 _1AA9;
    /*0x1AAA*/ u8 pad18[30];
    /*0x1AC8*/ u8 bODRelated2;
    /*0x1AC9*/ u8 barrelBatter_BODPitchSelectionType;
    /*0x1ACA*/ u8 minigamePitchSpeedAdjustment;
    /*0x1ACB*/ u8 bOD_HRStreak;
    /*0x1ACC*/ u8 bODCharacterHRStreakTracker[8];
    /*0x1AD4*/ u8 bODRelated3;
    /*0x1AD5*/ u8 bOD_KingBombInd;
    /*0x1AD6*/ u8 bODAngleIndexBasedOnHitPower;
    /*0x1AD7*/ u8 bOD_hitFinishedInd;
    /*0x1AD8*/ u8 _1AD8;
    /*0x1AD9*/ u8 _1AD9;
    /*0x1ADA*/ u8 barrelBatterChargeMeter;
    /*0x1ADB*/ u8 barrelBatter_scoreCalculatedInd;
    /*0x1ADC*/ u8 barrelBatter_hitBarrelID;
    /*0x1ADD*/ u8 barrelBatter_barrelsHit;
    /*0x1ADE*/ u8 _1ADE[2];
    /*0x1AE0*/ f32 _1AE0;
    /*0x1AE4*/ f32 _1AE4;
    /*0x1AE8*/ f32 _1AE8;
    /*0x1AEC*/ f32 _1AEC;
    /*0x1AF0*/ f32 _1AF0;
    /*0x1AF4*/ f32 _1AF4;
    /*0x1AF8*/ s16 _1AF8;
    /*0x1AFA*/ s16 _1AFA;
    /*0x1AFC*/ s16 _1AFC;
    /*0x1AFE*/ s16 _1AFE[4];
    /*0x1B06*/ s16 _1B06;
    /*0x1B08*/ s16 _1B08;
    /*0x1B0A*/ s16 _1B0A;
    /*0x1B0C*/ s16 _1B0C;
    /*0x1B0E*/ s16 _1B0E;
    /*0x1B10*/ s16 _1B10;
    /*0x1B12*/ s16 _1B12;
    /*0x1B14*/ u8 _1B14;
    /*0x1B15*/ u8 _1B15[4];
    /*0x1B19*/ u8 _1B19;
    /*0x1B1A*/ u8 _1B1A;
    /*0x1B1B*/ u8 _1B1B;
    /*0x1B1C*/ u8 _1B1C;
    /*0x1B1D*/ u8 _1B1D;
    /*0x1B1E*/ u8 _1B1E;
    /*0x1B1F*/ u8 _1B1F;
    /*0x1B20*/ u8 _1B20;
    /*0x1B21*/ u8 _1B21;
    /*0x1B22*/ u8 _1B22;
    /*0x1B23*/ u8 _1B23;
    /*0x1B24*/ u8 _1B24;
    /*0x1B25*/ u8 _1B25;
    /*0x1B26*/ u8 _1B26;
    /*0x1B27*/ u8 _1B27;
    /*0x1B28*/ u8 _1B28;
    /*0x1B29*/ u8 _1B29;
    /*0x1B2A*/ u8 _1B2A;
    /*0x1B2B*/ u8 _1B2B;
    /*0x1B2C*/ u8 _1B2C;
    /*0x1B2D*/ u8 _1B2D;
    /*0x1B2E*/ u8 _1B2E;
    /*0x1B2F*/ u8 _1B2F;
    /*0x1B30*/ u8 _1B30;
    /*0x1B31*/ u8 _1B31;
    /*0x1B32*/ u8 _1B32;
    /*0x1B33*/ u8 _1B33;
    /*0x1B34*/ s16 _1B34[12];
    /*0x1B4C*/ s16 _1B4C;
    /*0x1B4E*/ s16 _1B4E;
    /*0x1B50*/ s16 _1B50[4];
    /*0x1B58*/ u8 pendingPoints[4][10];
    /*0x1B80*/ u8 _1B80[4];
    /*0x1B84*/ u8 _1B84[50];
    /*0x1BB6*/ s8 wallBall_coinGroup[50];
    /*0x1BE8*/ u8 _1BE8[50];
    /*0x1C1A*/ u8 _1C1A[50];
    /*0x1C4C*/ u8 _1C4C[50];
    /*0x1C7E*/ s8 wallBall_coinGroupMembers[4][3];
    /*0x1C8A*/ u8 _1C8A[4];
    /*0x1C8E*/ u8 _1C8E[4];
    /*0x1C92*/ s8 _1C92[8];
    /*0x1C9A*/ u8 _1C9A[4];
    /*0x1C9E*/ u8 _1C9E[4];
    /*0x1CA2*/ u8 _1CA2;
    /*0x1CA3*/ u8 _1CA3;
    /*0x1CA4*/ u8 _1CA4;
    /*0x1CA5*/ u8 _1CA5[4];
    /*0x1CA9*/ u8 _1CA9[4];
    /*0x1CAD*/ u8 _1CAD[4];
    /*0x1CB1*/ u8 _1CB1[7];
    union {
        /*0x1CB8*/ VecXYZ wallBallKnockback[4]; // Wall Ball, per player: slide velocity while stunned by a ball
        /*0x1CB8*/ VecXYZ starDashDisplacement[4]; // Star Dash, per player: push apart after a collision (fn_3_53F48)
    };
    /*0x1CE8*/ struct {
        /*0x00*/ VecXYZ start;
        /*0x0C*/ VecXYZ end;
    } wallBallBeams[4]; // stride 0x18, ends at 0x1D48
    /*0x1D48*/ f32 _1D48;
    /*0x1D4C*/ f32* starDashRelated_0_5Or1_5; // points at the active power-up tuning value
    /*0x1D50*/ s16 _1D50;
    /*0x1D52*/ s16 _1D52;
    /*0x1D54*/ u16 _1D54; // wall ball: coins spawned so far
    /*0x1D56*/ s16 _1D56;
    /*0x1D58*/ s16 _1D58;
    /*0x1D5A*/ s16 wallBallStunFrames[4]; // per player
    /*0x1D62*/ s16 _1D62;
    union {
        struct {
            /*0x1D64*/ s16 _1D64;
            /*0x1D66*/ s16 _1D66;
            /*0x1D68*/ s16 _1D68;
            /*0x1D6A*/ s16 _1D6A;
        };
        /*0x1D64*/ s16 starDashAngles[4];
    };
    /*0x1D6C*/ u8 _1D6C;
    /*0x1D6D*/ s8 _1D6D; // wall ball: player index holding the ball, -1 = none
    /*0x1D6E*/ u8 starDashStunType[4];
    /*0x1D72*/ u8 _1D72;
    /*0x1D73*/ u8 _1D73;
    /*0x1D74*/ s8 playerIDWithPowerup[2];
    /*0x1D76*/ s16 _1D76;
    /*0x1D78*/ u8 _1D78[4]; // wall ball: per ball slot, cleared when the ball lands or is caught
    /*0x1D7C*/ InputStruct _1D7C[4];
    /*0x1DBC*/ u8 _1DBC[4];
    /*0x1DC0*/ u8 field_1DC0[4];
    /*0x1DC4*/ u8 field_1DC4[4];
    /*0x1DC8*/ u8 player_states[4];
    union {
        struct {
            /* 0x1DCC */ MinigameRandomTarget randomTargets[4];
            /* 0x1DDC */ u8 _pad_extension[0x1DEC - 0x1DDC];
        };
        /* 0x1DCC */ MinigameTargetSpawn targetSpawns[4];
        /* 0x1DCC */ MinigameTargetSpeed targetSpeeds[4];
    };
    /* 0x1DEC */ f32 unk1DEC;
    /* 0x1DF0 */ f32 unk1DF0;
    /*0x1DF4*/ union {
        s16 targetPointsArray[4];
        u8 unk_0x1DF4[4]; /* wall ball: per-player flag set when a ball hits the player (rep_37A8 fn_3_143358) */
    };
    /*0x1DFC*/ u8 _1DFC[0x8];
    /*0x1E04*/ QueueEntry* unk1E04;
    /*0x1E08*/ u8 _1E08[0x8];
    /*0x1E10*/ s16 unk1E10[6];
    /*0x1E1C*/ u8 unk1E1C[6];
    /*0x1E22*/ u8 field_1E22[4];
    /*0x1E26*/ u8 field_1E26[6];
} MiniGameStruct; // size: 0x1E2C
STATIC_ASSERT(sizeof(MiniGameStruct) == 0x1E2C);

extern MiniGameStruct g_Minigame;

typedef struct Fielder {
    /* 0x000 */ f32 pos[3];
    /* 0x00C */ f32 unk_0xC;
    /* 0x010 */ u8 _pad_mid[0x4];
    /* 0x014 */ f32 prevPos[3];
    /* 0x020 */ f32 unk20;
    /* 0x024 */ f32 unk24;
    /* 0x028 */ f32 unk28;
    /* 0x02C */ f32 unk2C;
    /* 0x030 */ f32 unk30;
    /* 0x034 */ f32 unk34;
    /* 0x038 */ f32 unk38;
    /* 0x03C */ f32 unk3C;
    /* 0x040 */ u8 _pad_mid3[0x8];
    /* 0x048 */ f32 unk48;
    /* 0x04C */ f32 unk4C;
    /* 0x050 */ f32 unk50;
    /* 0x054 */ f32 unk54;
    /* 0x058 */ f32 unk58;
    /* 0x05C */ f32 unk5C;
    /* 0x060 */ u8 _pad_mid4[0x4];
    /* 0x064 */ f32 unk64;
    /* 0x068 */ f32 unk68;
    /* 0x06C */ u8 _pad1[0x70 - 0x6C];
    /* 0x070 */ f32 unk70;
    /* 0x074 */ f32 unk74;
    /* 0x078 */ f32 unk_0x78;
    /* 0x07C */ f32 unk7C;
    /* 0x080 */ f32 unk80;
    /* 0x084 */ f32 unk84[9];
    /* 0x0A8 */ f32 unkA8[4];
    /* 0x0B8 */ f32 unkB8;
    /* 0x0BC */ u8 _padBC[0xD4 - 0xBC];
    /* 0x0D4 */ f32 unkD4;
    /* 0x0D8 */ f32 unkD8;
    /* 0x0DC */ u8 _padDC[0xE8 - 0xDC];
    /* 0x0E8 */ f32 unkE8;
    /* 0x0EC */ union {
        u8 _padEC[0xF4 - 0xEC];
        struct {
            f32 unkEC;
            f32 unkF0;
        };
    };
    /* 0x0F4 */ f32 unkF4;
    /* 0x0F8 */ f32 unk_0xF8;
    /* 0x0FC */ f32 unk_0xFC;
    /* 0x100 */ union {
        u8 _pad100[0x118 - 0x100];
        struct {
            f32 unk100;
            f32 unk104;
            f32 unk108;
            VecXYZ unk_0x10C;
        };
    };
    /* 0x118 */ f32 unk118;
    /* 0x11C */ f32 unk11C;
    union {
        /* 0x120 */ u8 _pad120[0x128 - 0x120];
        /* 0x120 */ VecXZ impactVelocity; /* horizontal velocity of an ongoing impact (fn_3_A9984) */
    };
    /* 0x128 */ f32 unk128;
    /* 0x12C */ f32 unk_0x12C;
    /* 0x130 */ f32 unk130;
    /* 0x134 */ f32 unk_0x134;
    /* 0x138 */ f32 unk_0x138;
    /* 0x13C */ f32 unk_0x13C;
    /* 0x140 */ f32 unk140;
    /* 0x144 */ f32 unk144;
    /* 0x148 */ f32 unk148;
    /* 0x14C */ u8 _pad14C[0x150 - 0x14C];
    /* 0x150 */ f32 unk150;
    /* 0x154 */ f32 unk154;
    /* 0x158 */ f32 unk158;
    /* 0x15C */ f32 unk15C;
    /* 0x160 */ f32 unk160;
    /* 0x164 */ f32 unk164;
    /* 0x168 */ f32 unk168;
    /* 0x16C */ union {
        u8 _pad16C[0x174 - 0x16C];
        f32 unk16C;
    };
    /* 0x174 */ f32 unk174;
    /* 0x178 */ s16 unk178;
    /* 0x17A */ s16 unk_0x17A;
    /* 0x17C */ union {
        u8 _pad17C[0x17E - 0x17C];
        s16 scoutCharacter;
    };
    /* 0x17E */ s16 unk17E;
    /* 0x180 */ s16 unk180;
    /* 0x182 */ s16 unk182;
    /* 0x184 */ s16 unk184;
    /* 0x186 */ s16 unk186;
    /* 0x188 */ s16 unk_0x188;
    /* 0x18A */ s16 unk18A;
    /* 0x18C */ s16 unk18C;
    /* 0x18E */ s16 unk18E;
    /* 0x190 */ s16 unk190;
    /* 0x192 */ s16 unk_0x192;
    /* 0x194 */ s16 unk194;
    /* 0x196 */ s16 unk196;
    /* 0x198 */ s16 unk198;
    /* 0x19A */ s16 unk19A;
    /* 0x19C */ s16 unk19C;
    /* 0x19E */ s16 unk19E;
    /* 0x1A0 */ s16 unk1A0;
    /* 0x1A2 */ s16 unk1A2;
    /* 0x1A4 */ s16 unk1A4;
    /* 0x1A6 */ s16 unk_0x1A6;
    /* 0x1A8 */ u8 _pad1A8[0x1AA - 0x1A8];
    /* 0x1AA */ s16 unk1AA;
    /* 0x1AC */ s16 unk1AC;
    /* 0x1AE */ s16 unk1AE;
    /* 0x1B0 */ s16 unk1B0;
    /* 0x1B2 */ s16 unk1B2;
    /* 0x1B4 */ s16 unk_0x1B4;
    /* 0x1B6 */ s16 unk1B6;
    /* 0x1B8 */ s16 unk1B8;
    /* 0x1BA */ s16 unk1BA;
    /* 0x1BC */ s16 unk1BC;
    /* 0x1BE */ s16 unk1BE;
    /* 0x1C0 */ s16 unk1C0;
    /* 0x1C2 */ s16 unk1C2;
    /* 0x1C4 */ u8 unk1C4;
    /* 0x1C5 */ u8 unk1C5;
    /* 0x1C6 */ u8 unk_0x1C6;
    /* 0x1C7 */ u8 unk1C7;
    /* 0x1C8 */ union {
        u8 _pad1C8;
        u8 characterClass;
    };
    /* 0x1C9 */ u8 unk1C9;
    /* 0x1CA */ u8 unk1CA;
    /* 0x1CB */ u8 unk_0x1CB;
    /* 0x1CC */ u8 unk1CC;
    /* 0x1CD */ u8 unk1CD;
    /* 0x1CE */ union {
        u8 _pad1CE;
        u8 throwingArm;
    };
    /* 0x1CF */ u8 unk1CF;
    /* 0x1D0 */ union {
        u8 _pad1D0;
        u8 speed;
    };
    /* 0x1D1 */ u8 unk1D1;
    /* 0x1D2 */ u8 unk1D2;
    /* 0x1D3 */ u8 unk1D3;
    /* 0x1D4 */ u8 unk1D4;
    /* 0x1D5 */ u8 unk1D5;
    /* 0x1D6 */ u8 unk1D6;
    /* 0x1D7 */ u8 unk1D7;
    /* 0x1D8 */ u8 unk1D8;
    /* 0x1D9 */ u8 unk1D9;
    /* 0x1DA */ u8 unk_0x1DA;
    /* 0x1DB */ u8 unk1DB;
    /* 0x1DC */ u8 unk1DC;
    /* 0x1DD */ u8 unk1DD;
    /* 0x1DE */ u8 unk1DE;
    /* 0x1DF */ u8 unk1DF;
    /* 0x1E0 */ u8 unk_0x1E0;
    /* 0x1E1 */ u8 _pad1E1[0x1E3 - 0x1E1];
    /* 0x1E3 */ u8 unk1E3;
    /* 0x1E4 */ u8 _pad3e;
    /* 0x1E5 */ u8 unk1E5;
    /* 0x1E6 */ u8 _pad1E6[0x1E8 - 0x1E6];
    /* 0x1E8 */ u8 unk1E8;
    /* 0x1E9 */ u8 unk1E9;
    /* 0x1EA */ u8 unk_0x1EA;
    /* 0x1EB */ u8 unk1EB;
    /* 0x1EC */ u8 unk1EC;
    /* 0x1ED */ u8 unk1ED;
    /* 0x1EE */ u8 unk1EE;
    /* 0x1EF */ u8 unk1EF;
    /* 0x1F0 */ u8 unk1F0;
    /* 0x1F1 */ u8 unk1F1;
    /* 0x1F2 */ u8 unk_0x1F2;
    /* 0x1F3 */ u8 _pad1F3[0x1F5 - 0x1F3];
    /* 0x1F5 */ s8 unk1F5;
    /* 0x1F6 */ u8 _pad1F6[0x1F8 - 0x1F6];
    /* 0x1F8 */ u8 unk1F8;
    /* 0x1F9 */ u8 _pad1F9;
    /* 0x1FA */ u8 unk1FA;
    /* 0x1FB */ u8 _pad1FB;
    /* 0x1FC */ u8 unk1FC;
    /* 0x1FD */ u8 _pad1FD[0x1FF - 0x1FD];
    /* 0x1FF */ u8 unk1FF;
    /* 0x200 */ u8 unk_0x200;
    /* 0x201 */ u8 unk201;
    /* 0x202 */ u8 unk202;
    /* 0x203 */ u8 unk203;
    /* 0x204 */ u8 unk204;
    /* 0x205 */ u8 unk205;
    /* 0x206 */ u8 unk206;
    /* 0x207 */ u8 unk207;
    /* 0x208 */ u8 unk208;
    /* 0x209 */ u8 unk209;
    /* 0x20A */ u8 _pad20A;
    /* 0x20B */ u8 unk20B;
    /* 0x20C */ u8 unk20C;
    /* 0x20D */ u8 unk20D;
    /* 0x20E */ u8 unk_0x20E;
    /* 0x20F */ u8 unk20F;
    /* 0x210 */ u8 unk210;
    /* 0x211 */ u8 unk211;
    /* 0x212 */ u8 unk212;
    /* 0x213 */ u8 unk213;
    /* 0x214 */ u8 _pad214;
    /* 0x215 */ u8 unk215;
    /* 0x216 */ u8 unk216;
    /* 0x217 */ u8 unk_0x217;
    /* 0x218 */ u8 unk218;
    /* 0x219 */ u8 unk219;
    /* 0x21A */ u8 _pad21A[0x21C - 0x21A];
    /* 0x21C */ f32 unk21C;
    /* 0x220 */ u8 _pad220[0x224 - 0x220];
    /* 0x224 */ f32 unk224;
    /* 0x228 */ f32 unk228;
    /* 0x22C */ f32 unk_0x22C;
    /* 0x230 */ f32 unk230;
    /* 0x234 */ u8 _pad234[0x248 - 0x234];
    /* 0x248 */ f32 unk248;
    /* 0x24C */ s16 unk24C;
    /* 0x24E */ s16 unk24E;
    /* 0x250 */ s16 unk_0x250;
    /* 0x252 */ u8 unk252;
    /* 0x253 */ u8 unk253;
    /* 0x254 */ u8 unk254;
    /* 0x255 */ u8 unk255;
    /* 0x256 */ u8 unk256;
    /* 0x257 */ u8 unk257;
    /* 0x258 */ u8 unk_0x258; /* catch outcome roll: 0 clean, 1 bobble, 2 / 3 drop (fn_3_26664) */
    /* 0x259 */ u8 unk259;
    /* 0x25A */ u8 unk25A;
    /* 0x25B */ u8 unk_25B;
    /* 0x25C */ u8 unk25C;
    /* 0x25D */ u8 unk25D;
    /* 0x25E */ u8 unk25E;
    /* 0x25F */ u8 unk25F;
    /* 0x260 */ u8 unk260;
    /* 0x261 */ u8 unk261;
    /* 0x262 */ u8 unk_0x262;
    /* 0x263 */ u8 unk263;
    /* 0x264 */ u8 unk264;
    /* 0x265 */ u8 unk_0x265;
    /* 0x266 */ u8 _pad266[0x268 - 0x266];
    } Fielder; // sizeof == 0x268
STATIC_ASSERT(sizeof(Fielder) == 0x268);

extern Fielder g_Fielders[];

typedef struct _BatterReachStruct {
    /*0x000*/ f32 HorizontalRangeNear;
    /*0x004*/ f32 HorizontalRangeFar;
    /*0x008*/ f32 VerticalRangeFront;
    /*0x00C*/ f32 VerticalRangeBack;
    /*0x010*/ f32 batOffsetFromBatterX;
    /*0x014*/ f32 batOffsetFromBatterZ;
    /*0x018*/ f32 BoxMoveSpeed;
    /*0x01C*/ f32 PitchingHeight;
    /*0x020*/ f32 TrimmedBat;
} BatterReachStruct; // size: 0x24

extern BatterReachStruct BatterHitbox[54];

extern u32 minigame_checkIfAIInputIs_Algorithmic_Or_ControllerBased(s8 arg0);

extern u8 swingSoundFrame[2][4];

typedef struct Struct34C58 {
    /* 0x00 */ u32 _00;
    /* 0x04 */ u32 _04;
    /* 0x08 */ u32 _08;
    union {
        struct {
            /* 0x0C */ u32 _0C;
            /* 0x10 */ u32 _10;
            /* 0x14 */ u32 _14;
        };
        /* 0x0C */ u32 fxVoices[3];
    };
    /* 0x18 */ u32 _18;
    /* 0x1C */ u32 _1C; // written to after sndFXStartEx
    /* 0x20 */ s16 _20;
    /* 0x22 */ s16 _22;
    /* 0x24 */ s16 _24;
    /* 0x26 */ u8 _26;
    /* 0x27 */ u8 _27;
    /* 0x28 */ u8 _28;
    /* 0x29 */ u8 _29;
    /* 0x2a */ u8 _2A;
    /* 0x2b */ u8 _2B;
    /* 0x2c */ u8 _2C;
    /* 0x2d */ u8 _2D;
    /* 0x2e */ u8 _2E;
    /* 0x2f */ u8 _2F;
    /* 0x30 */ u8 _30;
    /* 0x31 */ u8 _31;
    /* 0x32 */ u8 _32;
    /* 0x33 */ u8 _33;
    /* 0x34 */ u8 _34;
} Struct34C58;
extern Struct34C58 lbl_3_common_bss_34C58; // size: 0x38

extern InputStruct g_Controls[];

typedef struct {
    /* 0x0 */ s16 _00;
    /* 0x2 */ u8 _02;
    /* 0x3 */ u8 _03;
    /* 0x4 */ u8 _04;
    /* 0x5 */ u8 _05;
    /* 0x6 */ u8 _06;
    /* 0x7 */ u8 _07;
    /* 0x8 */ u8 _08;
} lbl_3_common_bss_32718_struct;

extern lbl_3_common_bss_32718_struct g_UnkSound_32718;

extern struct {
    /* 0x0 */ u8 moonShotCost;
    /* 0x1 */ u8 captainStarCost;
    /* 0x2 */ u8 nonCaptain_CaptainStarCost;
    /* 0x3 */ u8 regularStarCost;
} starPowerCosts;

typedef struct {
    /* 0x00 */ f32 aIDifficultyMultiplierArray[2];
    /* 0x08 */ f32 batterAIBoxPosXVelo;
    /* 0x0C */ f32 batterAIBoxPosZVelo;
    /* 0x10 */ f32 _10;
    /* 0x14 */ f32 _14;
    /* 0x18 */ f32 _18;
    /* 0x1C */ f32 _1C;
    /* 0x20 */ f32 boxHorizontalPoint;
    /* 0x24 */ f32 boxVerticalPoint;
    /* 0x28 */ f32 batterAIDesiredXPosInBox;
    /* 0x2C */ f32 batterAIDesiredZPosInBox;
    /* 0x30 */ f32 batterAITrackBallPoorlyOffset;
    /* 0x34 */ f32 aIMoundLocationX;
    /* 0x38 */ f32 aiPitchCurveEndingX;
    /* 0x3C */ f32 _3C;
    /* 0x40 */ s16 AIFrameToBeginPitch;
    /* 0x42 */ u16 _42;
    /* 0x44 */ s16 _44;
    /* 0x46 */ u8 _46;
    /* 0x47 */ u8 _47;
    /* 0x48 */ u8 _48;
    /* 0x49 */ u8 _49;
    /* 0x4A */ u8 aIPitchType;
    /* 0x4B */ u8 aiPitchCurveType;
    /* 0x4C */ s8 aiPitchDirectionInput;
    /* 0x4D */ u8 pitchAIDelayCurveStart;
    /* 0x4E */ u8 nStarPitchesThrownThisAB;
    /* 0x4F */ u8 aIPerfectCharge;
    /* 0x50 */ u8 aIMoundLocationIndex;
    /* 0x51 */ u8 aIPitchDesiredEndingLocIndex;
    /* 0x52 */ u8 aIPitcherPickOffInd;
    /* 0x53 */ u8 always0_AIPickoffRelated;
    /* 0x54 */ u8 pitcherAIPitchDownTheMiddleInd;
    /* 0x55 */ u8 aIBatterDifficulty;
    /* 0x56 */ u8 batterAIPotentialSwingTypeForCurrentPitch;
    /* 0x57 */ u8 batterAIBuntPossibility;
    /* 0x58 */ u8 batterAIBuntInd;
    /* 0x59 */ u8 _59;
    /* 0x5A */ u8 batterAIInd9PrincessStarHit;
    /* 0x5B */ u8 batterAISwingInd;
    /* 0x5C */ u8 batterAI_GuessedPitchLocZone; // unsure
    /* 0x5D */ u8 batterAIZPosition;            // unsure
    /* 0x5E */ u8 batterAIPitchGuessed;
    /* 0x5F */ u8 batterAISwingEarly1OrLate2;
    /* 0x60 */ u8 batterAIInd8_FrameBtwn10And16;
    /* 0x61 */ u8 batterAILeftRightInput; // unsure
    /* 0x62 */ u8 batterAIUpDownInput;    // unsure
    /* 0x63 */ u8 frameToStartSwing;
    /* 0x64 */ u8 someNotAISwingInd;                      // unsure
    /* 0x65 */ u8 aISwingDecisionRelated_noSwingOverride; // unsure
    /* 0x66 */ s8 batterAIABStrat;
    /* 0x67 */ u8 _67;
    /* 0x68 */ u8 aIBatterTrackingCode;
    /* 0x69 */ u8 aIDesiredFrameToSwing;
    /* 0x6A */ u8 batterAIInd10_relatedToBoxPosPrePitch;
    /* 0x6B */ u8 _6B;
    /* 0x6C */ u8 lastPitchFramesUntilPitchGetsToBatter;
    /* 0x6D */ u8 lastPitchType;
    /* 0x6E */ u8 lastPitchBallLocZone;
    /* 0x6F */ u8 lastPitchMoundZone;
    /* 0x70 */ u8 _70;
    /* 0x71 */ u8 starRelated[2]; // star related
    /* 0x73 */ u8 _73;
    /* 0x74 */ u8 _74;
    /* 0x75 */ u8 batterAIStealIndicator;
    /* 0x76 */ u8 batterAIStealingStartFrame;
    /* 0x77 */ u8 _77;
    /* 0x78 */ u8 _78;
    /* 0x79 */ u8 _79[3];
    /* 0x7C */ u8 _7C[4];
    /* 0x80 */ u8 _80[28];
    /* 0x9C */ u8 _9C[8];
    /* 0xA4 */ u8 _A4[8];
    /* 0xAC */ u8 _AC[8];
    /* 0xB4 */ u8 _B4[4];
    /* 0xB8 */ u8 _B8[4];
} AIStruct; // size 0xBC

extern AIStruct g_AiLogic;

extern BOOL getAnimRelatedCoordinates(int, int, VecXYZ*);
extern void fn_3_6C854(int, int);
extern u32 playSoundEffect(int);

typedef struct UnkSimulation31AC0 {
    /* 0x0 */ u32 randomSeed;
    /* 0x4 */ union { u8 _pad4; u8 assetLoadStep; };
    u8 unk5;
    u8 unk6;
    u8 unk7;
    u8 unk8;
    u8 unk9;
    u8 _padA[0x2];
} UnkSimulation31AC0;

extern UnkSimulation31AC0 g_UnkSimulation_31AC0;

typedef struct UnkThrowing31ACC {
    /* 0x00 */ VecXYZ throwDest;
    /* 0x0C */ u8 _padC[0x2];
    /* 0x0E */ u8 throwType;
    /* 0x0F */ u8 _padF;
    /* 0x10 */ u8 unk10;
    /* 0x11 */ u8 _pad11[0x3E0 - 0x11];
} UnkThrowing31ACC; // size: 0x3E0

extern UnkThrowing31ACC g_UnkThrowing_31ACC;

#endif // !__UNKNOWN_HOMES_H_
