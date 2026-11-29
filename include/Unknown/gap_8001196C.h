#ifndef __UNKNOWN_gap_8001196C_H_
#define __UNKNOWN_gap_8001196C_H_

#include "mssbTypes.h"
#include "C3/control.h"
void fn_8003AC90(void);

void fn_8001196C(void);
void fn_80011A60(void);
void fn_80011B64(s32 slot);
void fn_80011BE4(s32 slot);
void fn_80011CA8(void);
void LoadModel(void);
u8 fn_80013680(struct Gap8001196CAnim* anim);
u8 fn_80012B90(struct Gap8001196CAnim* anim);
void fn_80014204(void);
void fn_800145F8(s32 allCharacters);
void fn_80014990(s32 slot, u8* model, u8* data);
void fn_80014A18(void);
BOOL fn_80014D4C(s32 charID);
BOOL fn_80014E50(s32 charID);
BOOL fn_80014F40(s32 charID);
BOOL fn_8001500C(s32 team, s32 player, s32 slotKind);
void fn_80015468(void);
void fn_8001594C(void);
BOOL fn_80016344(s32 charID, s32 slot, u8 stance, s32 player);
BOOL fn_80016710(s32 charID, s32 slot);
BOOL fn_80016F7C(void);
typedef struct Gap8001196CModelFile { u8 _pad0[0x10]; u8* unk10; } Gap8001196CModelFile; /* relocated .gpc root header */
/* a loaded extra model (stadium object or a character's bat/glove sub-item) */
typedef struct Gap8001196CStadiumObj {
    /* 0x00 */ u8* buf;                      /* file buffer (relocated root header: 4 word offsets) */
    /* 0x04 */ u8* unk4;                     /* selected part of the file (word lbl_803CB7C4[3]) */
    u8 _pad8[0x28];
    /* 0x30 */ u8* unk30;                    /* extra block of the character .gpc when the entry is reused (fn_8001500C) */
    u8 _pad34[0x28];
    /* 0x5C */ s8 attachmentState;           /* -2 when released */
    /* 0x5D */ u8 unk5D;
    u8 _pad5E[2];
    /* 0x60 */ u8 index0;                    /* charID (stadium objects) / actor-entry index (sub-items) */
    /* 0x61 */ s8 index1;                    /* slot (stadium objects) */
    u8 _pad62[2];
} Gap8001196CStadiumObj;                     /* 0x64 */
STATIC_ASSERT(sizeof(Gap8001196CStadiumObj) == 0x64);
/* one bat/glove pair of a character: two sub-item models plus bookkeeping (fn_80012B90) */
typedef struct Gap8001196CSubItemEntry {
    /* 0x00 */ Gap8001196CStadiumObj obj0;
    /* 0x64 */ Gap8001196CStadiumObj obj1;
    /* 0xC8 */ u8* textureArchive;           /* the character body's texture archive (shared) */
    /* 0xCC */ u8 valid;
    /* 0xCD */ u8 arm;                       /* roster byte 0x26 (fielding arm); toggled while loading the pair */
    /* 0xCE */ u8 stance;                    /* roster byte 0x27 */
    /* 0xCF */ s8 charID;
    /* 0xD0 */ s8 slotKind;                  /* -1 = released */
    /* 0xD1 */ s8 prevSlotKind;
    u8 _padD2[2];
} Gap8001196CSubItemEntry;                   /* 0xD4 */
STATIC_ASSERT(sizeof(Gap8001196CSubItemEntry) == 0xD4);

extern Gap8001196CStadiumObj lbl_80118220[13];
extern u8 lbl_803CBC04;                      /* fn_80012B90 step 0..8 */
extern u8* lbl_803CBC08;                     /* texture archive handed to fn_800BD190 */
extern u8 g_subItemLoadBusy;                      /* a sub-item load is in flight */
extern Gap8001196CStadiumObj* g_subItemLoadObj;  /* sub-item object being loaded */
extern u8 lbl_803CB7C4[4];                   /* which root-header word holds layout/geo/extra/skin for sub-items */
extern u8 lbl_803CB7B4[8];                   /* bone ids the two sub-item models attach to ([0] obj0, [1] obj1) */
extern u8 lbl_803CBBFB;                      /* fn_80013680: entry chosen, loads in progress */
extern u8 lbl_803CBBFC;                      /* fn_80013680: obj1 loaded */
extern u8 lbl_803CBBFD;                      /* fn_80013680: obj0 loaded */
extern u8* lbl_803CBC00;                     /* fn_80013680: body texture archive */
extern Gap8001196CSubItemEntry* lbl_803CBC20; /* fn_80013680: entry being filled */
extern s16 lbl_800EEAAC[54];                 /* glove/attachment bone-list base per character */
extern u8 lbl_803CBBFA;
extern s16 lbl_800EEB18[54];                 /* charID -> model id (-1 = none) */
struct Gap8001196CLoadArg;
void* fn_80021BBC(s32 charID, void* buf);
u8* fn_80021ADC(s32 modelID, u8* buf);
struct ItemAnimationArchive;
struct ItemAnimationSelector;
void fn_80025FFC(struct ItemAnimationArchive* archive, struct ItemAnimationSelector* selector);
struct ANIMBank;
void ANIMGet(struct ANIMBank* animBank);
/* queue task filled by fn_80017098 and consumed by fn_800177B4 */
typedef struct Gap8001196CTaskState {
    u8 _pad0[0x10];
    /* 0x10 */ u16 unk10; /* cleared when fn_80019A60 queues fn_800196D8 */
} Gap8001196CTaskState;
typedef struct Gap8001196CLoadTask {
    u8 _pad0[0xC];
    /* 0x0C */ Gap8001196CTaskState* state;
    u8 _pad10[0x4];
    /* 0x14 */ u8 unk14;
    /* 0x15 */ u8 slotKind;
    /* 0x16 */ s8 charID;
    u8 _pad17[2];
    /* 0x19 */ u8 team;
    /* 0x1A */ u8 player;
    /* 0x1B */ u8 unk1B;
    /* 0x1C */ u8 slot;
    /* 0x1D */ u8 variant;
} Gap8001196CLoadTask;
Gap8001196CLoadTask* fn_800B0A5C_insertQueue(void (*callback)(void), s32 priority);
BOOL fn_80017098(s32 team, s32 player, s32 arg1B, s32 slotKind, s32 variant, s32 charIDOverride);
s32 fn_80017340(s32 slot);
/* stadium-object policy flags (sdata, 8 bytes): unk3 = every batter/runner slot gets one, unk4 = only the batter */
typedef struct Gap8001196CStadiumFlags { u8 _pad0[3]; u8 unk3; u8 unk4; u8 _pad5[3]; } Gap8001196CStadiumFlags;
extern Gap8001196CStadiumFlags lbl_803CBC34;
extern u8 lbl_803CBBF9;                      /* fn_8001500C: a free lbl_80118220 entry has been chosen (lbl_803CBC28) */
extern s32 lbl_803CBC28;                     /* index of that entry */

/* per-slot animation/actor record (AnimationStruct in UnknownHeaders.h), 0x27C bytes */
typedef struct Gap8001196CAnim {
    union {
        /* 0x000 */ struct Gap8001196CActor* actor;
        /* FAKEMATCH: array view preserves the retail attachment countdown walker. */
        struct Gap8001196CActor* actors[1];
    };
    u8 _pad4[4];
    /* 0x008 */ u8* fileBuffer;              /* body .gpc / anim bank buffer */
    /* 0x00C */ u8* alternateFileBuffer; /* track 1 body in mode 6 */
    union {
        /* 0x010 */ struct Gap8001196CSlotTable* slotTables[9];
        struct {
            /* 0x010 */ u8* animBankD;       /* subfile track 2 (9 in mode 7, 10 in mode 2) */
            /* 0x014 */ u8* animBankB;       /* track 12 (11/14); passed as the actor-slot aux for slotKind >= 9 */
            /* 0x018 */ u8* animBankA;       /* track 4 (13 in mode 7); actor-slot aux for slotKind < 9 */
            /* 0x01C */ u8* animBankC;       /* track 5 (18) */
            u8 _pad20[4];
            /* 0x024 */ u8* animBank;        /* track 16 (17 for the batter slot) or the skeleton from fn_80021BBC */
            u8 _pad28[4];
            /* 0x02C */ struct Gap8001196CStadiumObj* stadiumObj;
            /* 0x030 */ struct Gap8001196CSubItemEntry* subItems; /* &g_hugeAnimStruct.subItemEntries[slotKind*3] once fn_80012B90 is done */
        };
    };
    /* 0x034 */ Vec position;
    u8 _pad40[0x4C - 0x40];
    /* 0x04C */ f32 unk4C;
    u8 _pad50[0x5C - 0x50];
    void (*drawCallback)(void);
    /* 0x060 */ s16 unk60;
    /* 0x062 */ s16 animID;
    /* 0x064 */ s16 nextAnim;
    /* 0x066 */ s16 unk66;
    /* 0x068 */ s16 unk68;
    /* 0x06A */ s16 unk6A;
    /* 0x06C */ s16 unk6C;
    /* 0x06E */ s16 unk6E;
    /* 0x070 */ s16 unk70;
    /* 0x072 */ u16 mirrorBones[120];        /* actor bone index -> its left/right counterpart (fn_8001FC4C) */
    /* 0x162 */ u16 boneIndices[120];        /* bone id -> actor bone index, 0xFFFF = none */
    /* 0x252 */ s8 charID;
    u8 _pad253;
    /* 0x254 */ u8 slotKind;                 /* 9 = batter */
    /* 0x255 */ s8 blockIndex;              /* actor memory block / animBanks index */
    /* 0x256 */ u8 team;
    /* 0x257 */ u8 player;
    /* 0x258 */ u8 unk258;
    /* 0x259 */ u8 variant;                  /* 1: use alternate track / cached batter model */
    /* 0x25A */ u8 rosterUnk26;
    /* 0x25B */ u8 rosterUnk27;
    /* 0x25C */ u8 unk25C;
    /* 0x25D */ u8 unk25D;
    /* 0x25E */ u8 unk25E;
    /* 0x25F */ u8 unk25F;
    /* 0x260 */ u8 unk260;
    /* 0x261 */ u8 unk261;
    /* 0x262 */ u8 unk262;
    /* 0x263 */ u8 unk263;
    /* 0x264 */ u8 unk264;
    /* 0x265 */ u8 unk265;
    /* 0x266 */ u8 unk266;
    /* 0x267 */ u8 unk267;
    /* 0x268 */ u8 unk268;
    /* 0x269 */ u8 unk269;
    /* 0x26A */ u8 unk26A;
    /* 0x26B */ u8 unk26B;
    /* 0x26C */ u8 unk26C;
    /* 0x26D */ u8 unk26D;
    /* 0x26E */ u8 unk26E;
    /* 0x26F */ u8 unk_0x26F;
    /* 0x270 */ u8 unk270;
    /* 0x271 */ u8 unk271;
    /* 0x272 */ u8 unk272;
    /* 0x273 */ u8 unk273;
    u8 _pad274;
    /* 0x275 */ u8 unk_0x275;
    u8 _pad276;
    /* 0x277 */ u8 unk277;
    /* 0x278 */ u8 isBatter;
    u8 _pad279[0x27C - 0x279];
} Gap8001196CAnim;
STATIC_ASSERT(sizeof(Gap8001196CAnim) == 0x27C);
/* per memory-block (Gap8001196CAnim.blockIndex) animation-bank buffers, filled by fn_80016B60 */
typedef struct Gap8001196CSlotBanks {
    /* 0x00 */ u8* bankA;                    /* -> Gap8001196CAnim.animBankA (subfile track 4, or 13 in mode 7) */
    /* 0x04 */ u8* bankB;                    /* -> animBankB (track 12; 11 in mode 2, 14 in mode 6) */
    /* 0x08 */ u8* bankC;                    /* -> animBankC (track 5; 18 when settings.unk11 or mode 2) */
    /* 0x0C */ u8* bankD;                    /* -> animBankD (track 2; 9 in mode 7, 10 in mode 2) */
    /* 0x10 */ u8* bankE;                    /* -> animBank (track 16 / 17 / skeleton via fn_80021BBC) */
} Gap8001196CSlotBanks;                      /* 0x14 */
/* hugeAnimStruct (UnknownHeaders.h) seen from this unit */
/* actor as this unit sees it (GameActor in gap_8002244C.h) */
typedef struct Gap8001196CBone {
    /* 0x000 */ u16 boneID;
    u8 _pad2[0x12];
    /* 0x014 */ u32 attachment;              /* copied from the sub-item actor bone that carries one */
    u8 _pad18[0x136 - 0x18];
    /* 0x136 */ u8 unk136;
} Gap8001196CBone;
typedef struct Gap8001196CActor {
    u8 _pad0[6];
    /* 0x06 */ u16 totalBones;
    u8 _pad8[0x10];
    /* 0x18 */ Gap8001196CBone** boneArray;
    u8 _pad1C[0x80 - 0x1C];
    /* 0x80 */ u16 unk_0x80;
    u8 _pad82[0x98 - 0x82];
    /* 0x98 */ u8 unk98; /* flags; bit 0x04 is set and cleared by fn_8001D074 */
    /* 0x99 */ u8 unk99;
} Gap8001196CActor;
/* per-slot actor record at +0x34 of each 0x90-byte entry (Gap8002244CActorSlot in gap_8002244C.h) */
typedef struct Gap8001196CActorSlot {
    /* 0x00 */ Gap8001196CActor* actor;
    /* 0x04 */ u8* aux;
    /* 0x08 */ void (*callback)(struct Gap8001E460Object*);
    u8 _padC[4];
    /* 0x10 */ Control control;
    u8 _pad4C[8];
    /* 0x54 */ f32 unk54;
    u8 _pad58[2];
    /* 0x5A */ u8 unk5A;
    u8 _pad5B;
} Gap8001196CActorSlot;                      /* 0x5C here; the real record runs past the entry */
typedef struct Gap8001196CActorEntry {
    /* 0x00 */ u16 count; /* number of entries; meaningful in the first entry only */
    u8 _pad2[0x32];
    /* 0x34 */ Gap8001196CActorSlot slot;
} Gap8001196CActorEntry; /* 0x90 */
/* The same memory seen as a 0x34-byte header followed by whole 0x90-byte actor records, which is
   how fn_8001B4D8 reaches the fields past Gap8001196CActorSlot (entry +0x98, +0x9A). */
typedef struct Gap8001196CActorRecord {
    /* 0x00 */ Gap8001196CActorSlot slot;
    u8 _pad5C[0x8];
    /* 0x64 */ u16 rootBone;  /* actor bone index of bone id 0 */
    /* 0x66 */ u16 rootBone2;
    /* 0x68 */ u16* mirrorBones; /* the owning slot's mirrorBones table, NULL = not mirrored (fn_8001B308) */
    u8 drawEnabled;
    u8 lightCount;
    u8 _pad6E[2];
    void* lights[8];
} Gap8001196CActorRecord;
STATIC_ASSERT(sizeof(Gap8001196CActorRecord) == 0x90);
typedef struct Gap8001196CActorTable {
    u8 _pad0[0x34];
    /* 0x34 */ Gap8001196CActorRecord records[1];
} Gap8001196CActorTable;
struct Gap8001196CActLayout;
void fn_800238E0(Gap8001196CActorEntry* entries, s32 index, s32 actorID, struct Gap8001196CActLayout* layout);
/* relocated .gpc root header (offsets become pointers in fn_80017814) */
typedef struct Gap8001196CRootHeader {
    /* 0x00 */ u32 texture;
    /* 0x04 */ u32 layout;
    /* 0x08 */ u32 geo;
    /* 0x0C */ u32 skn;
    /* 0x10 */ u32 unk10;
} Gap8001196CRootHeader;
typedef struct Gap8001196CAnimTable {
    u8 _pad0[0x60];
    /* 0x0060 */ Gap8001196CActorEntry* actorEntries;
    /* 0x0064 */ Gap8001196CActorEntry* actorEntries64;
    /* 0x0068 */ Gap8001196CActorEntry* actorEntries68;
    /* 0x006C */ Gap8001196CActorEntry* actorEntries6C;
    u8 _pad70[0xAC - 0x70];
    /* 0x00AC */ void* lights[4];            /* the four LIT lights (fn_8001CCC8) */
    u8 _padBC[0x13C - 0xBC];
    /* 0x013C */ Gap8001196CActorEntry* subItemActorEntries; /* actor entries for bats/gloves */
    /* 0x0140 */ Gap8001196CSubItemEntry subItemEntries[13]; /* 13 cached pairs, 0x140..0xC04 */
    /* 0x0C04 */ Gap8001196CAnim slots[13];
    /* 0x2C50 */ Gap8001196CAnim* slotPtrs[13];
    /* 0x2C84 */ void* aramBlob;             /* result of the game_common ARAM transfer (fn_800188C0) */
    /* 0x2C88 */ u8* allocatedAnimBanks;
    /* 0x2C8C */ u8* bodyBufferPool;
    u8 _pad2C90[0x2CA4 - 0x2C90];
    /* 0x2CA4 */ u32 maxTrack15Size;
    u8 _pad2CA8[4];
    /* 0x2CAC */ u8* sharedAnimBank;
    union {
        /* 0x2CB0 */ u8* runningBankBuffers[4];
        struct {
            u8* _runningBankBuffers[3];
            /* 0x2CBC */ u8* batterAnimBank;
        };
    };
    u8 _pad2CC0[0x2CE4 - 0x2CC0];
    /* 0x2CE4 */ u8* pitchingAnimBank;
    u8* secondFielderBank;
    union {
        /* 0x2CEC */ Gap8001196CSlotBanks animBanks[9]; /* indexed by blockIndex; overlaps the fields below in the binary */
        struct {
            u8 _pad2CEC[0x2D3C - 0x2CEC];
            /* 0x2D3C */ void* cachedFielderData;
            /* 0x2D40 */ u32 cachedFielderSize;
            /* 0x2D44 */ s16 cachedFielderCharID;
            /* 0x2D46 */ u8 fielderModelLoadState;
            u8 _pad2D47;
            /* 0x2D48 */ void* battingBankCache;
            u8 _pad2D4C[4];
            /* 0x2D50 */ s16 battingBankCharID;
            /* 0x2D52 */ u8 battingBankLoadState;
            u8 _pad2D53;
            /* 0x2D54 */ void* cachedBatterData;
            /* 0x2D58 */ u32 cachedBatterSize;
            /* 0x2D5C */ s16 cachedBatterCharID;
            /* 0x2D5E */ u8 batterModelLoadState;
            u8 _pad2D5F[0x2D64 - 0x2D5F];
            /* 0x2D64 */ u32 maxBodyFileSize;
            /* 0x2D68 */ s16 unk2D68;        /* set to -1 when the animation bank block is freed (fn_80018B38) */
            /* 0x2D6A */ s8 slotOwner[13];   /* slotKind using slots[i], -1 = free (fn_80017098) */
            /* 0x2D77 */ u8 loadState;       /* fn_80016344/fn_80016710 state: 1 queued, 2..5 loading, 6 done */
            /* 0x2D78 */ u8 reused;          /* fn_80017098 result: the slot was already loaded (fn_8001500C) */
            /* 0x2D79 */ u8 currentSlot;     /* slot index being loaded */
            u8 _pad2D7A[5];
            /* 0x2D7F */ u8 loadedCharID[9];
            /* 0x2D88 */ s8 loadSlot;        /* fn_80016F7C loop index */
            /* 0x2D89 */ s8 runningCharID[4];
            /* 0x2D8D */ u8 bankLoadStep;    /* fn_80016B60 step 0..10 (also reused by fn_80016344 state 3) */
            /* 0x2D8E */ u8 loadStarted;
        };
    };
    u8 _pad2DA0[0x307B - 0x2DA0];
    /* 0x307B */ u8 aramLoadBusy;            /* cleared when the fn_800188C0 task finishes */
    u8 _pad307C[0x3082 - 0x307C];
    /* 0x3082 */ u8 unk_0x3082;
    u8 _pad3083[2];
    /* 0x3085 */ u8 numLights;
    u8 drawShadows;
    u8 shadowsActive;
    u8 _pad3088[4];
    /* 0x308C */ void (*unk308C)(void);              /* set by fn_8001B214, cleared by fn_8001B200 */
} Gap8001196CAnimTable;
typedef struct Gap8001196CGameSettings {
    u8 _pad0[6];
    /* 0x06 */ u8 unk_0x06;
    /* 0x07 */ u8 mode;
    u8 _pad8;
    /* 0x09 */ u8 unk_0x09;
    u8 _padA[7];
    /* 0x11 */ u8 unk11;
    u8 _pad12[0x54 - 0x12];
    /* 0x54 */ u8 lightSet; /* row of lbl_800F7478 in use (fn_8001CA40) */
    u8 _pad55[3];
} Gap8001196CGameSettings; /* 0x58, g_d_GameSettings @0x800E86FC */
extern Gap8001196CGameSettings g_d_GameSettings;
extern Gap8001196CAnimTable g_hugeAnimStruct;
typedef struct Gap8001196CRosterEntry { u8 _pad0[0x24]; s16 charID; u8 unk26; u8 unk27; u8 _pad28[0x78]; } Gap8001196CRosterEntry; /* 0xA0 */
extern Gap8001196CRosterEntry inMemRoster[2][9];
typedef struct Gap8001196CLoadStatus { u8 _pad0[0x715]; s8 allowLoad; } Gap8001196CLoadStatus;
extern Gap8001196CLoadStatus lbl_803C6CF8;
typedef struct Gap8001196CFlags { u8 _pad0[0x1E8]; u8 loadBusy; } Gap8001196CFlags;
extern Gap8001196CFlags lbl_803716B8;
/* disc file descriptor, 16 bytes (DiskFileDesc in gap_8001E460.h) */
typedef struct Gap8001196CDiskDesc { u32 flags; u32 sizeFlags; u32 discOffset; u32 compressedSize; } Gap8001196CDiskDesc;
STATIC_ASSERT(sizeof(Gap8001196CDiskDesc) == 0x10);
extern Gap8001196CDiskDesc* lbl_803CB7A8; /* runtime sub-item descriptors */
extern u8* lbl_803CBC24; /* backing allocation for 26 sub-item file buffers */
#define SUBITEM_FILES_PER_CHARACTER 6
#define SUBITEM_CACHE_ENTRIES 13
#define BODY_DOUBLE_BUFFER_MODE 6
#define SUBFILE_TRACKS 19
#define RUNNING_BANKS 4       /* running banks cached for the runner slots (fn_80017340) */
#define RUNNER_SLOT0 9        /* first of the RUNNING_BANKS anim slots that share them */
extern Gap8001196CDiskDesc* lbl_803CB790;  /* runtime copy of the per-character subfile table */
struct Gap8001E460Object;
void fn_8001FDD4(struct Gap8001E460Object* obj);
u8* fn_8002204C(s32 charID, u8* buf);
void* ARAMTransfer(Gap8001196CDiskDesc* desc, void* dest, u8 loadInfo, void* aramAddress);
void* _OSAllocFromHeap(s32 heap, u32 size);
void* memcpy(void* dest, const void* src, u32 n);
BOOL fn_80016B60(Gap8001196CAnim* anim);
BOOL fn_8001758C(u8* state, s32 slot, u8 charID, u8 team, u8 player, u8 unk258, u8 slotKind, u8 variant);
void fn_800177B4(void);
extern Gap8001196CLoadTask* lbl_803CC1B8; /* the queue task being run */
void fn_800B0A14_removeQueue(void);
void fn_800ACFB0(void* allocation);

void fn_80017814(Gap8001196CAnim* anim, s32 index, s32 slotKind, void (*callback)(struct Gap8001E460Object*));
struct Gap8001196CTexArchive;
struct Gap8001196CActLayout;
struct Gap8001196CGeoFile;
struct Gap8001196CSkin;
void convertTextureHeader(struct Gap8001196CTexArchive* tex);
void LoadActorLayout(struct Gap8001196CActLayout* layout);
void convertGeometryAndSknHeader(struct Gap8001196CGeoFile* geo, struct Gap8001196CSkin* skn);
void haveActLayoutPointToGeoHeader(struct Gap8001196CActLayout* layout, struct Gap8001196CGeoFile* geo);
void fn_800BD190(struct Gap8001196CGeoFile* geo, struct Gap8001196CTexArchive* tex);
void fn_8002399C(Gap8001196CActorSlot* slot, s32 blockIdx, u16 actorID, struct Gap8001196CActLayout* layout, u8* aux,
                 struct Gap8001196CSkin* skn);
void fn_80025DDC(struct ItemAnimationArchive* archive);
void fn_80025C58(u8* data, Gap8001196CActorSlot* slot);
void fn_800B2B74(Gap8001196CActor* actor, u16 boneIdx);
void fn_800B2B54(Gap8001196CActor* actor, u16 boneIdx, u8 value);
void fn_800BD548(Gap8001196CActorSlot* slot, s32 count, ...);
s32 fn_800B2BA8(Gap8001196CActor* actor, u16 boneIdx, Gap8001196CActor* other, u16 otherIdx);
void fn_800B2C08(Gap8001196CActor* actor, u16 boneIdx);
void fn_8001FC4C(Gap8001196CAnim* anim);
void fn_800638B4(Gap8001196CAnim* anim, Gap8001196CActorSlot* slot);
void fn_80063010(Gap8001196CAnim* anim, Gap8001196CActorSlot* slot);
void fn_8004B7B4(Gap8001196CAnim* anim, Gap8001196CActorSlot* slot);
void fn_800637BC(Gap8001196CAnim* anim, Gap8001196CActorSlot* slot);
void fn_8004BD6C(Gap8001196CAnim* anim, Gap8001196CActorSlot* slot);
void fn_800637D4(Gap8001196CAnim* anim, Gap8001196CActorSlot* slot);
void fn_80052634(Gap8001196CAnim* anim, Gap8001196CActorSlot* slot);
void fn_80062ED4(Gap8001196CAnim* anim, Gap8001196CActorSlot* slot);
u8* memset(u8* dst, s32 value, u32 size);
void fn_80017D28(Gap8001196CAnim* anim);
void fn_80017DBC(Gap8001196CAnim* anim, s32 entryIndex);
void fn_80018024(void);
void fn_80018270(void);
extern Gap8001196CDiskDesc lbl_800EE910[2]; /* ARAM blob: [0] normal, [1] game mode 6 */
void fn_800188C0(void);
void fn_800189B8(void);
void fn_800189E4(void);
void fn_80018B38(void);
void fn_80018B74(void);
void fn_80018DEC(void);
void fn_800196D8(void);
void fn_80019A60(void);
void fn_80019C00(void);
void fn_8001A25C(void);
void fn_8001A3FC(void);
extern u32 lbl_803CBBF0;
void challengeMapRelated(void);
void fn_8001AAA4(void);
void fn_8001AAF0(void);
struct ShadowDrawSlot;
void fn_8001AB10(struct ShadowDrawSlot* slot, Mtx camera);
void fn_8001AF98(void);

void fn_800B2C44(Gap8001196CActor* actor, u16 index, Vec* out); /* gap_800B117C.h (Gap800B117CObj) */
void fn_800B2C10(Gap8001196CActor* actor, u16 index, Vec* out); /* gap_800B117C.h (Gap800B117CObj) */

void fn_800126EC(Gap8001196CStadiumObj* obj, struct Gap8001196CTexArchive* texture, u8* parts);
#endif // !__UNKNOWN_gap_8001196C_H_
