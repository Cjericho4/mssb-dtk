#ifndef __UNKNOWN_gap_80069B08_H_
#define __UNKNOWN_gap_80069B08_H_

#include "mssbTypes.h"
#include "Dolphin/gx.h"
#include "game/textureHeader.h"
typedef GXRenderModeObj Gap80069B08RenderMode;
typedef struct Gap80069B08Textures { u16 count; u16 pad; TextureHeader headers[1]; } Gap80069B08Textures;
void SetDisplayStateTexture(TextureHeader* texture, s32 map, s32 palette);
#include "Dolphin/mtx.h"
typedef struct Gap80069B08Draw {
    struct Gap80069B08Draw* next;
    void (*draw)(struct Gap80069B08Draw*);
    s32 mode;
    Gap80069B08Textures* textures;
    s32 image, overlay;
    f32 opacity, overlayOpacity;
} Gap80069B08Draw;
void C_MTXOrtho(Mtx44 projection, f32 top, f32 bottom, f32 left, f32 right, f32 nearZ, f32 farZ);
void gOz_GXSetTexture(s32 mode, s32 fractionBits, s32 normals);
extern Gap80069B08RenderMode lbl_80109250;
extern Gap80069B08RenderMode lbl_8010928C;
extern Gap80069B08RenderMode* lbl_803CBD34;

void VIFlush(void);
void VIWaitForRetrace(void);
typedef void (*Gap80069B08Callback)(s32 a, s32 b, s32 c);
typedef struct Gap80069B08Game { u8 _pad0[0x20]; u8 allowInput; u8 _pad21[6]; u8 controller; u8 mode; u8 _pad29; u8 unk2A; } Gap80069B08Game;
extern Gap80069B08Game lbl_80366158;
typedef struct TransitionSequenceAssets { void* data; void* index; } TransitionSequenceAssets;
struct Gap800AD780Movie;
typedef struct Gap80069B08Queue {
    /* 0x00 */ void (*callback)(void);
    u8 _pad4[8]; struct Gap80069B08Queue* parent;
    /* 0x10 */ s16 unk_0x10;
    /* 0x12 */ u16 priority;
    /* 0x14 */ union { u16 slot; Gap80069B08Textures** textureFile; };
    Gap80069B08Draw* draws;
    struct Gap800AD780Movie* movie;
    void* frameHeap;
    void* decodeBuffer;
    TransitionSequenceAssets* sequence;
    u8 _pad2C[4]; u32 voice;
    /* 0x34 */ s16 state;   /* step of the task's own state machine */
    /* 0x36 */ u16 unk_0x36;
    /* 0x38 */ u8 unk_0x38;
    u8 overlayAlpha, transition;
    /* 0x3B */ u8 active; s8 soundFade;
} Gap80069B08Queue;
extern Gap80069B08Queue* lbl_803CC1B8;
void fn_800B0A14_removeQueue(void);
typedef struct Gap80069B08Script Gap80069B08Script;
Gap80069B08Queue* fn_800B0A5C_insertQueue(void (*callback)(void), u16 priority);
typedef struct Gap80069B08ScoutFlags {
    u8 _pad0[0x4];
    /* 0x04 */ s8 flags[4][6]; /* [difficulty][challengeCaptain] */
} Gap80069B08ScoutFlags;
/* Local view of ChallengeTrackingStruct / ChallengeSaveData (UnknownHomes_Game.h). The two
   headers declare starMissionCompletionTracker with different types, so this unit cannot
   include the owning one yet; missions[335] spans the 54 per-character records and the
   0x0AF8..0x440C area in one array. */
typedef struct Gap80069B08MissionPair { /* starMissionTrackingPair */
    /* 0x0 */ u8 status; /* top bit set = star earned (fn_8006CDC0) */
    /* 0x1 */ u8 shownOnPauseMenu;
} Gap80069B08MissionPair;
typedef struct Gap80069B08Mission {
    /* 0x00 */ Gap80069B08ScoutFlags* scoutFlags;
    /* 0x04 */ u8 challengeCaptain;
    /* 0x05 */ s8 variantClassification;
    /* 0x06 */ u8 scoutFlagsAchieved;
    u8 _pad7[0x2];
    /* 0x09 */ Gap80069B08MissionPair inGameMissions[10];
    u8 _pad1D[0x31 - 0x1D];
    /* 0x31 */ s8 state; /* 1 = recruited */
    u8 _pad32[0x2];
} Gap80069B08Mission;
typedef struct Gap80069B08Tracker {
    Gap80069B08Mission missions[335];
    u8 _pad440C[9];
    u8 row; /* 0x4415 challenge difficulty */
    u8 _pad4416[0x6];
    /* 0x441C */ u8 challengeCaptain;
    u8 _pad441D;
    /* 0x441E */ u8 opponentCaptain;
    /* 0x441F */ u8 opponentCaptainCharID;
    u8 _pad4420[0x2];
    u8 column; /* 0x4422 */
    u8 _pad4423[0x444D - 0x4423];
    /* 0x444D */ u8 newlyRecruited[NUM_CHOOSABLE_CHARACTERS]; /* set with state = 1 by fn_8006C9D8 */
    u8 _pad4483[0x4508 - 0x4483];
} Gap80069B08Tracker;
STATIC_ASSERT(sizeof(Gap80069B08Tracker) == 0x4508);
extern Gap80069B08Tracker starMissionCompletionTracker;
extern f32 lbl_8010B590[][7];

extern Gap80069B08Callback lbl_803CBD38;
extern Gap80069B08Callback lbl_803CBD3C;

typedef struct Gap80069B08SlotObj {
    u8 _pad0[0x54];
    /* 0x54 */ u32 flags;
    u8 _pad58[0x4];
    /* 0x5C */ u32 unk5C; u8 _pad60[8]; u8 visible;
} Gap80069B08SlotObj;
typedef struct Gap80069B08Slot {
    /* 0x0 */ Gap80069B08SlotObj* obj;
    u8 _pad4[0x4];
} Gap80069B08Slot;
extern Gap80069B08Slot lbl_80371C30[];
void fn_80069AD4(void);
void fn_80069B08(void);
extern char lbl_801092E8[0x10];
extern Gap80069B08Script lbl_80109378;
extern Gap80069B08Queue* lbl_803CBD30;
BOOL fn_80035838(char* name, s32 id);
void fn_80034E20(Gap80069B08Queue* scene, Gap80069B08Script* script);
BOOL fn_80069B68(void);
void fn_80069BDC(Gap80069B08Textures* textures, s32 image, f32 opacity, s32 overlay, f32 overlayOpacity);
void fn_8006A194(Gap80069B08Textures* textures, s32 image, f32 opacity);
void fn_8006A500(Gap80069B08Textures* textures, s32 image, f32 opacity);
void fn_8006A824(Gap80069B08Textures* textures, s32 image, f32 opacity);
void fn_8006AC24(Gap80069B08Draw* draw);
void fn_8006AF6C(void);
struct Gap800AD780MovieSource;
extern struct Gap800AD780MovieSource lbl_801092C8;
void* _OSAllocFromHeap(s32 align, u32 size);
void fn_800ADC40(void* buffer, u32 size);
BOOL fn_800ADB04(struct Gap800AD780MovieSource* source, struct Gap800AD780Movie* movie, u8 mode, u8 flag);
void fn_80009018(struct Gap800AD780Movie* movie);
s32 fn_800ADAFC(void);
s32 fn_800AD6BC(struct Gap800AD780Movie* movie);
void fn_800AD500(struct Gap800AD780Movie* movie, void* buffer);
void fn_800AD95C(struct Gap800AD780Movie* movie, u8 mode);
BOOL fn_800AD780(struct Gap800AD780Movie* movie);
void fn_800AD9F4(struct Gap800AD780Movie* movie);
void fn_800ADBFC(void);
void fn_800ACFB0(void* allocation);
void fn_800AD830(struct Gap800AD780Movie* movie);
void fn_800AD070(void);
void fn_8006AF9C(void);
typedef struct TransitionVolume { u8 _pad0; u8 volume; u8 _pad2[0xE]; } TransitionVolume;
extern TransitionVolume lbl_800EFBA4;
extern s32 lbl_803CB8D8;
u32 sndFXStartEx(u16 sound, u8 volume, u8 pan, u32 studio);
u32 sndFXCheck(u32 voice);
u32 sndFXCtrl(u32 voice, u8 controller, u8 value);
void sndFXKeyOff(u32 voice);
s32 fn_800214D0(void);
void fn_8002149C(s32 index);
void fn_800ACF14(void* resource);
void fn_80035CA4(s32 id);
void fn_8006B230(void);
/* View of lbl_803716B8 (Gap8002244CFlags in gap_8002244C.h). */
typedef struct Gap80069B08Flags {
    u8 _pad0[0x1E9];
    /* 0x1E9 */ u8 unk1E9;
} Gap80069B08Flags;
extern Gap80069B08Flags lbl_803716B8;
extern Gap80069B08Script lbl_801092F8;
extern u8 lbl_803CBBC0;
typedef struct TransitionInput { u16 buttons, last, pressed; u8 _pad6[26]; } TransitionInput;
extern TransitionInput lbl_803C77B8[4];
typedef struct TransitionLoad { u8 _pad0[0x715]; u8 complete; } TransitionLoad;
extern TransitionLoad lbl_803C6CF8;
typedef struct TransitionDiscAsset { u32 offset, flags, words[2]; } TransitionDiscAsset;
typedef struct TransitionLoadRequest { s32 index; void* callback; Gap80069B08Queue* owner; } TransitionLoadRequest;
typedef struct TransitionAssets {
    u8 modes[0x88];
    TransitionDiscAsset textures, sequence;
    u8 _padA8[0xC0];
    TransitionLoadRequest soundRequest;
} TransitionAssets;
typedef struct TransitionFlags { u8 _pad0[0x12]; u8 ready, changing; } TransitionFlags;
extern TransitionFlags lbl_8037169C;
extern GXColor lbl_803CB8DC;
void* fn_800ACF34(u32 alignment, u32 size);
void* ARAMTransfer(TransitionDiscAsset* asset, void* dest, s32 mode, void* address);
void fn_80035750(void* file, void* textures, s32 id);
void fn_800215F8(TransitionLoadRequest* load);
void convertTextureHeader(Gap80069B08Textures* textures);
void fn_800A7D4C(s32 priority, Gap80069B08Draw* draw);
void fn_8000900C(void);
void fn_80008E00(void (*callback)(void));
void fn_800A7F10(void);
BOOL fn_80022B68(void);
void changeScene(s32 arg0, s32 arg1);
void fn_8006B668(void);
void fn_8006B78C(void);
void fn_8006BB60(void);
void fn_8006BE00(void);
void fn_8006C088(BOOL alternate);
void fn_8006C0D0(void);
extern s16 lbl_80109400[8];
u8 fn_8006C100(s16 value);
s16 fn_8006C268(s16* values);
typedef struct Gap80069B08Lineup {
    /* 0x00 */ s16 values[6]; /* indexed by order[] entry - 1 */
    /* 0x0C */ u8 order[6];
    /* 0x12 */ u8 unk12;
    /* 0x13 */ u8 unk13;
    u8 _pad14[0x2];
} Gap80069B08Lineup;
extern f32 lbl_801093E8[6]; /* points per unit of each value */
extern s16 lbl_80109410[8]; /* cap of each value, indexed by order[] entry */
extern s16 lbl_803CB8E0[4]; /* points by unk12 */
extern s16 lbl_803CB8E8;    /* points per unit of unk13 */
void fn_8006C2B4(s16* scores, Gap80069B08Lineup* lineup);
s16 fn_8006C13C(Gap80069B08Lineup* lineup);
void* memset(void* dst, int value, unsigned long count);
void fn_8006C398(Gap80069B08Lineup* lineup);
void fn_8006C3F0(Gap80069B08Callback value);
void fn_8006C3F8(s32 a, s32 b, s32 c);
void fn_8006C43C(Gap80069B08Callback value);
void fn_8006C444(s32 a, s32 b, s32 c);
void fn_8006C488(void);
BOOL fn_8006C5CC(void);
s32 fn_8006C6C4(void);
BOOL fn_8006C79C(s32 index);
extern u8 lbl_803CB8F0[6]; /* character id of each challenge captain */
void starMissionRelated2(void);
void fn_8006C9D8(void);
f32 fn_8006CA9C(void);
extern f32 lbl_8010B4B4[][11]; /* [variant classification][stars earned 0..10] */
f32 starMissionMenu(s32 charID);
/* View of lbl_800E8558 (characterStaticIndexes, character_select.md section 1). */
typedef struct Gap80069B08CharIndex {
    u8 family;
    u8 baseCharID;
    u8 uniqueIdx;
    /* 0x3 */ u8 isBase;
    u8 isCaptain;
    u8 colourIdx;
} Gap80069B08CharIndex;
extern Gap80069B08CharIndex lbl_800E8558[NUM_CHOOSABLE_CHARACTERS];
extern s16 lbl_8010B444[][11]; /* [variant classification][stars earned 0..10] */
BOOL challengeStarRelatedInd(s32 charID, s32 mission);
/* View of lbl_8010A768 (MenusLineupSlot in menus/gap_3C03C.h): what reveals each star mission. */
typedef struct Gap80069B08MissionReveal {
    /* 0x0 */ s16 id;
    /* 0x2 */ s16 type;    /* 0 = shown from the start, 1 = shown after `minimum` stars at `level` or above */
    /* 0x4 */ s16 minimum; /* stars the character needs */
    /* 0x6 */ s16 level;   /* lowest challenge difficulty */
    u8 _pad8[2];
} Gap80069B08MissionReveal;
STATIC_ASSERT(sizeof(Gap80069B08MissionReveal) == 0xA);
extern Gap80069B08MissionReveal lbl_8010A768[][10]; /* [uniqueIdx][mission] */
void challengeDrawStarsOnMissionMenu(void);
s32 challengeRelated(s32 charID);
s32 determineIfMissionDescriptionIsShown(s32 charID);
s32 fn_8006CDC0(s32 charID);
typedef struct Gap80069B08Audio {
    u8 _pad0[0xCF69];
    /* 0xCF69 */ u8 unkCF69;
    /* 0xCF6A */ u8 unkCF6A;
    /* 0xCF6B */ u8 pending;
    /* 0xCF6C */ u8 handles[4];
    u8 _padCF70[0x17D28];
} Gap80069B08Audio;
extern Gap80069B08Audio lbl_803297E0;
void fn_8000FEE8(u8 handle);
void fn_8000F8F4(Gap80069B08Queue* queue);
void fn_80034CEC(Gap80069B08Queue* queue);
void fn_8006CEBC(void);
typedef struct Gap80069B08Sound {
    u8 _pad0[0x2F];
    /* 0x2F */ u8 active;
    u8 _pad30[0x8];
} Gap80069B08Sound;
extern Gap80069B08Sound lbl_80366B18[];
extern Gap80069B08Script lbl_801075A8;
u8 fn_8000F988(Gap80069B08Queue* queue, s32 id, s32 a, s32 b, s32 sound, s32 c);
void fn_8006CF6C(void);

#endif // !__UNKNOWN_gap_80069B08_H_
