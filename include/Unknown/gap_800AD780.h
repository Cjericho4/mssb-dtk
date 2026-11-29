#ifndef __UNKNOWN_gap_800AD780_H_
#define __UNKNOWN_gap_800AD780_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"
#include "Dolphin/ai.h"
#include "Dolphin/OS/OSUtil.h"
typedef struct Gap800AD780DrawContext { u32 words[5]; } Gap800AD780DrawContext;
/* Draw-queue node. lbl_803C7A24 is a pool of 64; the first six are three (head, tail) pairs. */
typedef struct Gap800AD780QueueNode {
    union {
        u32 active;
        void (*callback)(void);
        void (*withContext)(Gap800AD780DrawContext* context);
    };
    struct Gap800AD780QueueNode* previous; /* 0x04 */
    struct Gap800AD780QueueNode* next; /* 0x08 */
    struct Gap800AD780QueueNode* root; /* 0x0C */
    u16 unk_0x10;
    u16 unk_0x12;
    u8 _pad14[0x2C];
} Gap800AD780QueueNode;
STATIC_ASSERT(sizeof(Gap800AD780QueueNode) == 0x40);
#define GAP800AD780_QUEUE_NODE_COUNT 64
#define GAP800AD780_DRAW_SCRIPT_COUNT 3
extern Gap800AD780QueueNode* lbl_803CC1B8;
extern u16 lbl_803CC1B2;
struct Gap800A97D0Block; /* owned by gap_800A97D0.h */
void fn_800ACFB0(struct Gap800A97D0Block* block);
typedef struct Gap800AD780Ring {
    /* 0x00 */ u32 start;
    /* 0x04 */ u32 length;
    /* 0x08 */ struct Gap800A97D0Block* block;
    u32 end;
    u32 cursor;
    u32 unk14;
    u32 size;
    u32 remaining;
    u32 consumed;
} Gap800AD780Ring;
extern Gap800AD780Ring lbl_803C7A00;
typedef struct Gap800AD780MovieSource {
    u8 _pad0[0xC];
    /* 0x0C */ u32 unk_0xC;
} Gap800AD780MovieSource;
typedef struct Gap800AD780MoviePlane {
    u8* data;
    u32 frame;
    u8 active;
    u8 _pad9[3];
} Gap800AD780MoviePlane;
typedef struct Gap800AD780MovieVideo {
    u32 unk0;
    u16 width;
    u16 height;
    u8 format;
    u8 flags;
} Gap800AD780MovieVideo;
typedef struct Gap800AD780Movie {
    char signature[0x10];
    u8 _pad10[0x14];
    u32 frameInterval;
    u8 _pad28[0xC];
    u8 videoHeader[0xC];
    u32 sampleRate;
    u8 _pad44[0x1C];
    u8 frameHeader[0x14];
    u8 _pad74[0x2C];
    Gap800AD780MovieVideo video;
    u8 _padAC[0x44];
    /* 0xF0 */ Gap800AD780MovieSource* source;
    /* 0xF4 */ Gap800AD780MoviePlane planes[6];
    /* 0x13C */ Gap800AD780MoviePlane* planePtrs[6];
    u8* audioStart;
    u8* audioRead;
    u8* audioEnd;
    u8* audioWrite;
    u8* videoData;
    u8 _pad168[0x10];
    u64 framePosition;
    u8 _pad180[4];
    u32 unk184;
    u32 unk188;
    u32 unk18C;
    u32 unk190;
    u8 _pad194[4];
    OSTime elapsed;
    OSTime startTime;
    u64 audioPosition;
    u16 width;
    u16 height;
    s16 top;
    s16 left;
    u8 unk_0x1B8;
    u8 mode; /* 0x1B9 */
    u8 flags; /* 0x1BA */
    u8 audioMode;
    u8 decoding;
} Gap800AD780Movie;

typedef struct Gap800AD780MessageQueue Gap800AD780MessageQueue;
extern Gap800AD780MessageQueue lbl_802FB870;
extern u8 lbl_803CC17F;
extern u8 lbl_803CC17C;
BOOL OSSendMessage(Gap800AD780MessageQueue* queue, u32 message, s32 flags);
typedef struct Gap800AD780Hooks {
    u8* (*alloc)(u32 size);
    void (*free)(u8* memory);
} Gap800AD780Hooks;
void sndSetHooks(Gap800AD780Hooks* hooks);
void sndQuit(void);
extern Gap800AD780QueueNode lbl_803C7A24[GAP800AD780_QUEUE_NODE_COUNT];
typedef struct Gap800AD780DrawEntry {
    void (*callback)(void);
    u32 unk4;
    u32 unk8;
} Gap800AD780DrawEntry;
typedef struct Gap800AD780DrawLists {
    Gap800AD780DrawEntry current[24];
    Gap800AD780DrawEntry previous[24];
} Gap800AD780DrawLists;
extern Gap800AD780DrawLists lbl_80111340;
extern s32 lbl_803CBB30;
extern s32 lbl_803CC19C;
extern s32 lbl_803CC1D8[2];
/* A ring buffer with a read side and a write side (stream audio). */
typedef struct Gap800AD780State {
    /* 0x00 */ u32 start;      /* ARAM address of the buffer */
    /* 0x04 */ u32 end;        /* address past the buffer */
    /* 0x08 */ u32 readCursor;
    /* 0x0C */ u32 writeCursor;
    /* 0x10 */ u32 size;
    /* 0x14 */ u32 filled;     /* bytes written and not yet read */
    /* 0x18 */ volatile u32 writeStep;
    /* 0x1C */ volatile u32 totalWritten;
    /* 0x20 */ volatile u32 totalRead; /* updated from the transfer callback */
    /* 0x24 */ volatile u32 readStep;
    /* 0x28 */ u8 unk28;
    /* 0x29 */ volatile u8 busy; /* cleared from the transfer callbacks; polled in busy-wait loops */
} Gap800AD780State;
extern Gap800AD780State lbl_803C79D4;
void fn_800A63C8(void);

extern u8 lbl_803CC17D;

typedef struct Gap800AD780LoadStatus {
    u8 _pad0[0x700];
    /* 0x700 */ u32 end;        /* address past the loader's ring buffer */
    u8 _pad704[0x4];
    /* 0x708 */ u32 readCursor; /* next loaded byte to hand out */
    /* 0x70C */ u32 size;       /* loader ring buffer size */
    /* 0x710 */ u32 filled;     /* loaded bytes not yet consumed */
    u8 _pad714;
    volatile s8 state; /* 0x715 */
    u8 _pad716[0x722 - 0x716];
    /* 0x722 */ s8 error; /* 0 none, -1 retry, other values fatal */
} Gap800AD780LoadStatus;
extern Gap800AD780LoadStatus lbl_803C6CF8; /* view of the disc loader state */
extern Gap800AD780Movie* lbl_803CC170; /* movie being played */
extern u8 lbl_803CC181;
extern u8 lbl_803CC17E;
extern u32 lbl_803CC1A4;
extern u32 lbl_803CC1AC;
typedef struct Gap800AD780Thread { u8 _pad0[0x650]; } Gap800AD780Thread;
extern Gap800AD780Thread lbl_802FB220; /* movie thread and its state */
s32 OSResumeThread(Gap800AD780Thread* thread);
BOOL fn_800AD780(Gap800AD780Movie* movie);
void fn_800AD830(Gap800AD780Movie* movie);
void fn_800AD914(Gap800AD780Movie* movie);
void fn_800AD95C(Gap800AD780Movie* movie, u8 mode);
void fn_800AD9F4(Gap800AD780Movie* movie);
s32 fn_800ADAFC(void);
BOOL fn_800ADB04(Gap800AD780MovieSource* source, Gap800AD780Movie* movie, u8 unk1B8, u8 flag);
void fn_800ADBFC(void);
void fn_800ADC40(void);
void fn_800ADD70(void);
void YUV2RGB(void);
void YUV2RGB_(void);
void fn_800AE5B8(void);
typedef struct Gap800AD780DisplayWaiters {
    u8 _pad0[0x5C];
    struct { u32 head, tail; } waiters;
} Gap800AD780DisplayWaiters;
extern Gap800AD780DisplayWaiters lbl_803C7420;
extern u8 lbl_803CC180;
extern u8 lbl_803CC182;
extern AIDCallback lbl_803CC18C;
extern const char lbl_800E7B98[];
extern const char lbl_803CCF00[8];
void OSSleepThread(void* queue);
BOOL OSReceiveMessage(Gap800AD780MessageQueue* queue, s32* message, s32 flags);
void* fn_800AE8B8(void* argument);
BOOL MovStreamThread(Gap800AD780Movie* movie);
BOOL fn_800AED24(void);
void MovDecodeThread(void);
void fn_800AF1A8(void);
s32 fn_800AF5FC(Gap800AD780Movie* movie, s32 frameType, u32 frameOffset);
BOOL fn_800AF9B4(void* destination, u32 bytes);
void fn_800AFBF0(void);
void fn_800AFC10(void);
BOOL fn_800AFD4C(void);
void fn_800A6C80(void);
BOOL fn_800AFFB0(void);
void fn_800AFFC0(u32 count);
BOOL fn_800B0008(u32 size);
BOOL fn_800B0134(u32 size);
void fn_800B0230(u8* address, u32 size);
typedef struct Gap800AD780ARQRequest { u8 _pad0[0x20]; } Gap800AD780ARQRequest; /* ARQRequest */
extern Gap800AD780ARQRequest lbl_803C78C4[2]; /* read requests; start of a 0xD0-byte block */
extern Gap800AD780ARQRequest lbl_803C7994[2]; /* write requests */
extern u8 lbl_803CC1A8; /* writes posted */
void ARQPostRequest(Gap800AD780ARQRequest* request, u32 owner, u32 type, u32 priority, u32 source,
                    u32 dest, u32 length, void (*callback)(u32 request));
void DCInvalidateRange(void* address, u32 size);
void DCFlushRangeNoSync(void* address, u32 size);
void* memset(void* dst, int value, unsigned long count);
void fn_800B0390(u32 request);
void fn_800B03F4(u8* address, u32 size);
void fn_800A6D10(u32 count); /* gap_800A6870.h */
BOOL OSDisableInterrupts(void);
BOOL OSRestoreInterrupts(BOOL enabled);
void fn_800B0580(u32 request);
/* View of the ARAM allocator state, `data` in File_0x800a6304.c (0x210 bytes). */
typedef struct Gap800AD780AramState {
    /* 0x000 */ u32 free; /* bytes of ARAM left (tempValue in the owning struct) */
    u8 _pad4[0x20C];
} Gap800AD780AramState;
extern Gap800AD780AramState data_803C6780;
u32 fn_800A6418(u32 size); /* ARAM allocation */
void ARQSetChunkSize(u32 size);
void ARQFlushQueue(void);
struct Gap800A97D0Block* _OSAllocFromHeap(s32 alignment, u32 size);
void fn_800B05E4(s32 aramSize, u32 bufferSize);
void makeLookAtMatrix(Mtx view, Vec* eye, Vec* up, Vec* target);
void soundQuit(void);
/* MusyX set-up values (sndInit arguments); lbl_801112F0 holds the defaults. */
typedef struct Gap800AD780SndConfig {
    /* 0x0 */ u8 voices;
    /* 0x1 */ u8 music;
    /* 0x2 */ u8 sfx;
    /* 0x3 */ u8 studios;
    /* 0x4 */ u32 flags;
    /* 0x8 */ u32 aramSize;
    u8 _padC[0x4];
} Gap800AD780SndConfig;
extern Gap800AD780SndConfig lbl_801112F0;
void AIInit(u8* stack);
u32 ARInit(u32* stackIndexAddr, u32 numEntries);
void ARQInit(void);
s32 sndInit(u8 voices, u8 music, u8 sfx, u8 studios, u32 flags, u32 aramSize);
void sndOutputMode(s32 mode);
u32 OSGetSoundMode(void);
void OSPanic(const char* file, int line, const char* message, ...);
/* gap_8001E460.h declares the caller's view (u8* config, s32 unk, u8* memory, u32 size). */
void initSound(Gap800AD780SndConfig* config, u8* aiStack, u8* memory, u32 size);
void fn_800B0934(u8* memory);
typedef struct Gap800AD780SndHeap {
    /* 0x0 */ u32 free; /* bytes left */
    /* 0x4 */ u32 top;  /* next free address */
    /* 0x8 */ u32 end;
} Gap800AD780SndHeap;
typedef struct Gap800AD780SndBlock {
    /* 0x0 */ u32 base; /* header stored just before each allocation */
    /* 0x4 */ u32 size;
} Gap800AD780SndBlock;
extern Gap800AD780SndHeap* lbl_803CBB10;
extern char lbl_800E7CD8[];
extern char lbl_800E7CEC[];
void OSReport(const char* message, ...);
void SndFree(void* ptr);
u8* SndAlloc(u32 size);
void fn_800B0A14_removeQueue(void);
void fn_800B0A5C_insertQueue(void);
void resetAllDrawingStructs_tonop(void);
void resetAllDrawingStructs(void);
void fn_800B0C80(void (*callback)(void));
void nop_function(void);
extern Gap800AD780QueueNode lbl_80111300;
extern u16 lbl_803CC1B0;
extern u16 lbl_803CC1B4;
void RunDrawScripts_with_stack_variables(void);
void fn_800B0D28(s32 value);
void fn_800B0D38(s32 index, void (*callback)(void));
void AllocateSprite(void);

#endif // !__UNKNOWN_gap_800AD780_H_
