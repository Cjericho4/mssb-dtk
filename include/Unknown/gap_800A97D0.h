#ifndef __UNKNOWN_gap_800A97D0_H_
#define __UNKNOWN_gap_800A97D0_H_

#include "mssbTypes.h"
typedef struct Gap800A97D0Pad {
    u8 _pad0[9];
    u8 pending;
    u8 command;
    u8 value;
    u8 _padC[0x14];
} Gap800A97D0Pad;
extern Gap800A97D0Pad lbl_803C77B8[4];
extern u16 lbl_800E7800[256];
typedef struct Gap800A97D0Card {
    /* 0x00 */ u64 serialNo; /* CARDGetSerialNo */
    /* 0x08 */ s32 result;
    /* 0x0C */ s32 memSize;
    /* 0x10 */ s32 sectorSize;
    /* 0x14 */ s32 freeBlocks;   /* byteNotUsed / sectorSize */
    /* 0x18 */ s32 byteNotUsed;  /* CARDFreeBlocks */
    /* 0x1C */ s32 filesNotUsed; /* CARDFreeBlocks */
    /* 0x20 */ s32 userBlocks;   /* card size in sectors less the 5 system sectors */
    u8 _pad24[0x4];
} Gap800A97D0Card;
STATIC_ASSERT(sizeof(Gap800A97D0Card) == 0x28);
typedef struct Gap800A97D0Flags {
    /* 0x00 */ Gap800A97D0Card cards[2];
    /* 0x50 */ s32 lastResult; /* last CARD result code given to fn_800ACD64 */
    /* 0x54 */ u8 unk54;       /* card status derived from it (GAP800A97D0_STATUS_*) */
    /* 0x55 */ u8 unk55;
    u8 _pad56[0x2];
    /* 0x58 */ s32 xferredBytes; /* bytes moved by the running read */
    /* 0x5C */ u8 progress;      /* the same as a percentage of the request, at most 100 */
    u8 _pad5D[0x3];
} Gap800A97D0Flags;
u8* memset(u8* memory, s32 value, u32 size);
typedef struct Gap800A97D0Request {
    /* 0x0 */ s32 state; /* step of the card task's state machine */
    /* 0x4 */ u8 chan;
    /* 0x5 */ u8 slot;
    union { /* 0x6: each task has its own use for this word */
        u16 unk6;         /* fn_800AA44C: set to 1 when the file exists */
        s16 blocksNeeded; /* fn_800AB534: free blocks the save needs */
    };
    /* 0x8 */ u8* buffer;
    /* 0xC */ u8 unkC; /* fn_800AB534: 0 = file exists or there is room, 1 = no free file entry, 2 = too few free blocks */
    u8 _padD[0x1F];
} Gap800A97D0Request;
typedef struct Gap800A97D0Queue {
    u8 _pad0[0xC];
    /* 0x0C */ struct Gap800A97D0Queue* parent; /* the task that queued this one */
    /* 0x10 */ s16 unk10; /* card result / status code */
    u8 _pad12[2];
    /* 0x14 */ Gap800A97D0Request request;
} Gap800A97D0Queue;
extern Gap800A97D0Queue* lbl_803CC1B8;
extern u64 lbl_802EF2C0[2];
Gap800A97D0Queue* fn_800B0A5C_insertQueue(void (*callback)(void), s32 priority);
void fn_800B0A14_removeQueue(void);
s32 CARDProbeEx(s32 chan, s32* memSize, s32* sectorSize);
extern Gap800A97D0Flags lbl_803C7838;
typedef struct Gap800A97D0Pan {
    u8 _pad0[6];
    u8 disabledPads;
    /* 0x7 */ u8 unk7;
    /* 0x8 */ s8 unk8;
    /* 0x9 */ s8 unk9;
} Gap800A97D0Pan;
extern Gap800A97D0Pan lbl_80110080;
typedef struct Gap800A97D0Heap {
    /* 0x0 */ s32 size;
    /* 0x4 */ s32 start;
    /* 0x8 */ s32 end;
} Gap800A97D0Heap;
extern Gap800A97D0Heap lbl_803C7898;
typedef struct Gap800A97D0Block {
    /* 0x0 */ s32 addr;
    /* 0x4 */ s32 size;
} Gap800A97D0Block;
void CARDInit(void);
void PADInit(void);
void SISetSamplingRate(u32 msec);

void fn_800A97D0(u8 a, s8 b);
void fn_800A97EC(s32 index, u32 command, u8 value);
void fn_800A983C(void);
void fn_800A9864(u8 chan, u8 slot, u64 value);
/* Card status (Gap800A97D0Flags.unk54): fn_800ACD64 derives it from a CARD result code; the
   card tasks set the others. */
enum {
    GAP800A97D0_STATUS_NOCARD = 0,
    GAP800A97D0_STATUS_BROKEN = 1,
    GAP800A97D0_STATUS_ENCODING = 2,
    GAP800A97D0_STATUS_IOERROR = 3, /* also CARD_RESULT_FATAL_ERROR */
    GAP800A97D0_STATUS_WRONGDEVICE = 4,
    GAP800A97D0_STATUS_NOENT = 5,
    GAP800A97D0_STATUS_INSSPACE = 6,
    GAP800A97D0_STATUS_BAD_SECTOR_SIZE = 7,
    GAP800A97D0_STATUS_EXIST = 8,
    GAP800A97D0_STATUS_9 = 9,     /* NOFILE / NOPERM / LIMIT / CANCELED while unk55 is 1 */
    GAP800A97D0_STATUS_A = 0xA,   /* NOPERM / LIMIT / CANCELED while unk55 is 2 */
    GAP800A97D0_STATUS_BAD_FILE = 0xB, /* the file has no icon or comment, or its checksum is wrong */
    GAP800A97D0_STATUS_FORMAT_FAILED = 0xC,
    GAP800A97D0_STATUS_FORMAT_IOERROR = 0xD,
    GAP800A97D0_STATUS_E = 0xE,   /* NOFILE while unk55 is 2 */
    GAP800A97D0_STATUS_BUSY = 0xF,        /* operation still running */
    GAP800A97D0_STATUS_WRONG_CARD = 0x10, /* the card's serial number is not the expected one */
    GAP800A97D0_STATUS_READY = 0x11
};
/* CARD result codes (Dolphin/card.h, which this unit cannot include beside its own SDK views). */
#define CARD_RESULT_READY 0
#define CARD_RESULT_BUSY -1
#define CARD_RESULT_WRONGDEVICE -2
#define CARD_RESULT_NOCARD -3
#define CARD_RESULT_NOFILE -4
#define CARD_RESULT_IOERROR -5
#define CARD_RESULT_BROKEN -6
#define CARD_RESULT_EXIST -7
#define CARD_RESULT_NOENT -8
#define CARD_RESULT_INSSPACE -9
#define CARD_RESULT_NOPERM -10
#define CARD_RESULT_LIMIT -11
#define CARD_RESULT_NAMETOOLONG -12
#define CARD_RESULT_ENCODING -13
#define CARD_RESULT_CANCELED -14
#define CARD_RESULT_FATAL_ERROR -128
#define GAP800A97D0_SECTOR_SIZE 0x2000
#define GAP800A97D0_RESULT_BAD_SECTOR_SIZE (-0x81) /* own code, beside the CARD_RESULT_* values */
extern u8 lbl_802EF3A0[0xA000]; /* CARD work area */
s32 CARDUnmount(s32 chan);
s32 CARDMount(s32 chan, void* workArea, void (*detachCallback)(s32 chan, s32 result));
s32 CARDMountAsync(s32 chan, void* workArea, void (*detachCallback)(s32 chan, s32 result),
                   void (*attachCallback)(s32 chan, s32 result));
s32 CARDCheck(s32 chan);
s32 CARDCheckAsync(s32 chan, void (*callback)(s32 chan, s32 result));
s32 CARDGetSerialNo(s32 chan, u64* serialNo);
void fn_800A98FC(void);
typedef struct Gap800A97D0FileInfo { /* CARDFileInfo */
    /* 0x00 */ s32 chan;
    /* 0x04 */ s32 fileNo;
    /* 0x08 */ s32 offset;
    /* 0x0C */ s32 length;
    /* 0x10 */ u16 iBlock;
    u8 _pad12[2];
} Gap800A97D0FileInfo;
typedef struct Gap800A97D0CardStat { /* CARDStat */
    /* 0x00 */ char fileName[32];
    u8 _pad20[0x10];
    /* 0x30 */ u32 iconAddr; /* 0xFFFFFFFF = none */
    u8 _pad34[0x4];
    /* 0x38 */ u32 commentAddr; /* 0xFFFFFFFF = none */
    u8 _pad3C[0x2C];
    /* 0x68 */ u32 offsetData;
    u8 _pad6C[0x4];
} Gap800A97D0CardStat;
extern Gap800A97D0CardStat lbl_802EF330;
s32 CARDDeleteAsync(s32 chan, const char* fileName, void (*callback)(s32 chan, s32 result));
s32 CARDFastDelete(s32 chan, const char* fileName);
s32 CARDGetResultCode(s32 chan);
void fn_800ACD64(s32 result);
void fn_800A9CF8(void);
void fn_800A9E34(u8 chan, u8 slot, u64 value);
s32 CARDFormat(s32 chan);
s32 CARDFormatAsync(s32 chan, void (*callback)(s32 chan, s32 result));
void fn_800A9ECC(void);
char* strncpy(char* dst, const char* src, unsigned long n);
unsigned long strlen(const char* s);
void OSPanic(const char* file, int line, const char* message, ...);
void fn_800AA34C(u8 chan, u8 slot, char* name, u64 value, u8 setValue);
s32 CARDOpen(s32 chan, const char* fileName, Gap800A97D0FileInfo* fileInfo);
s32 CARDClose(Gap800A97D0FileInfo* fileInfo);
void fn_800AA44C(void);
void fn_800AAA70(void);
/* A save file as loaded: the checksum (fn_800ABB14) covers everything after it. */
typedef struct Gap800A97D0SaveFileHeader {
    u8 _pad0[0x40];
    /* 0x40 */ u16 checksum;
    u8 _pad42[0x2];
} Gap800A97D0SaveFileHeader; /* 0x44 */
typedef struct Gap800A97D0SaveFile {
    /* 0x00 */ Gap800A97D0SaveFileHeader header;
    /* 0x44 */ u8 data[1];
} Gap800A97D0SaveFile;
/* Checks card data; returns a card status (GAP800A97D0_STATUS_READY = accepted). */
typedef u32 (*Gap800A97D0CardHook)(Gap800A97D0SaveFile* file, s32 size, u32 arg);
/* Arguments of a memory-card save (fn_800AAEE4) or load (fn_800AA930). */
typedef struct Gap800A97D0SaveParams {
    /* 0x00 */ char* name; /* file name, at most 31 characters (fn_800AA930) */
    /* 0x04 */ Gap800A97D0SaveFile* buffer;
    /* 0x08 */ s32 size; /* must be a multiple of 512 */
    /* 0x0C */ u8 chan;
    /* 0x0D */ u8 slot;
    /* 0x0E */ u8 unk_0xE; /* 0 selects 4 */
    u8 _padF;
    /* 0x10 */ Gap800A97D0CardHook checkData; /* run on the data after a load or before a save; NULL = none */
    /* 0x14 */ u32 unk_0x14; /* third argument of checkData */
    /* 0x18 */ u32 unk_0x18;
} Gap800A97D0SaveParams;
/* The queue entry as the save task fn_800AAFEC uses it (Gap800A97D0Queue is the other tasks' view). */
typedef struct Gap800A97D0SaveTask {
    u8 _pad0[0xC];
    /* 0x0C */ Gap800A97D0Queue* parent;
    /* 0x10 */ s16 unk10; /* set to 0 / 1 / 2 by the task it queued */
    u8 _pad12[0x16];
    /* 0x28 */ s32 state;
    /* 0x2C */ Gap800A97D0SaveFile* buffer;
    /* 0x30 */ s32 size;
    u8 _pad34[0x4];
    /* 0x38 */ u8 chan;
    /* 0x39 */ u8 slot;
    /* 0x3A */ u8 unk_0x3A;
} Gap800A97D0SaveTask;
extern u32 lbl_803CC158;
extern Gap800A97D0CardHook lbl_803CC15C;
extern u32 lbl_803CC160; /* bit 0: skip the checksum test after a load */
extern s32 lbl_803CC168;  /* CARDGetXferredBytes when the read started */
/* The queue entry as the task fn_800AAA70 uses it. */
typedef struct Gap800A97D0LoadTask {
    u8 _pad0[0xC];
    /* 0x0C */ Gap800A97D0Queue* parent;
    /* 0x10 */ s16 unk10; /* set to 0 / 1 / 2 by the task it queued */
    u8 _pad12[0x2];
    /* 0x14 */ Gap800A97D0FileInfo fileInfo;
    /* 0x28 */ s32 state;
    /* 0x2C */ Gap800A97D0SaveFile* buffer;
    /* 0x30 */ s32 size;
    /* 0x34 */ u8* name; /* lbl_802EF2D0 */
    /* 0x38 */ s32 fileNo;
    /* 0x3C */ u8 chan;
    /* 0x3D */ u8 slot;
} Gap800A97D0LoadTask;
void fn_800AA930(Gap800A97D0SaveParams* params, u64 value);
void fn_800AAEE4(Gap800A97D0SaveParams* params, u64 value);
extern Gap800A97D0Block* lbl_803CC16C; /* heap block freed when the save task ends */
void fn_800AAFEC(void);
extern u8 lbl_802EF2D0[0x20]; /* copy of the 32-byte block passed to fn_800AB474 */
void* memcpy(void* dst, const void* src, unsigned long n);
void fn_800AB474(u8 chan, u8 slot, u16 unk6, void* block, u64 value);
s32 CARDFreeBlocks(s32 chan, s32* byteNotUsed, s32* filesNotUsed);
void fn_800AB534(void);
u16 fn_800ABB14(u8* data, s32 count);
void fn_800ABB60(void);
s32 CARDGetStatus(s32 chan, s32 fileNo, Gap800A97D0CardStat* stat);
s32 CARDGetXferredBytes(s32 chan);
s32 CARDRead(Gap800A97D0FileInfo* fileInfo, void* buffer, s32 length, s32 offset);
s32 CARDReadAsync(Gap800A97D0FileInfo* fileInfo, void* buffer, s32 length, s32 offset,
                  void (*callback)(s32 chan, s32 result));
void fn_800ABBD0(void);
void fn_800ABF44(void);
void fn_800AC508(void);
s32 fn_800ACC6C(s32 kind, s32 size, s32 extra);
void fn_800ACCD4(void);
void fn_800ACCE8(void);
void fn_800ACD44(void);
void fn_800ACF14(Gap800A97D0Block* block);
Gap800A97D0Block* fn_800ACF34(s32 alignment, u32 size);
void fn_800ACF78(Gap800A97D0Block* block, u32 size);
void fn_800ACFB0(Gap800A97D0Block* block);
Gap800A97D0Block* _OSAllocFromHeap(s32 alignment, u32 size);
void fn_800AD01C(s32 end);
void fn_800AD038(s32 start);
void fn_800AD054(s32 start, s32 end);
void fn_800AD070(void);
/* Views of the movie record (Gap800AD780Movie) and the disc loader state. */
typedef struct Gap800A97D0MovieVideo { /* passed to fn_800E4B1C / fn_800E4B90 */
    u8 _pad0[0x4];
    /* 0x4 */ u16 width;
    /* 0x6 */ u16 height;
    /* 0x8 */ u8 unk8;
    /* 0x9 */ u8 unk9;
    u8 _padA[0x2];
} Gap800A97D0MovieVideo;
typedef struct Gap800A97D0MoviePlane { /* Gap800AD780MoviePlane */
    /* 0x0 */ u8* volatile data;
    u8 _pad4[0x8];
} Gap800A97D0MoviePlane;
typedef struct Gap800A97D0Movie {
    u8 _pad0[0x28];
    /* 0x028 */ u32 unk28; /* a buffer size */
    u8 _pad2C[0x4];
    /* 0x030 */ u32 unk30; /* a buffer size */
    u8 _pad34[0x6C];
    /* 0x0A0 */ Gap800A97D0MovieVideo video;
    u8 _padAC[0x24];
    /* 0x0D0 */ u8* unkD0; /* read buffer cursors */
    /* 0x0D4 */ u8* unkD4;
    u8 _padD8[0x10];
    /* 0x0E8 */ u8* unkE8;
    /* 0x0EC */ u8* unkEC;
    u8 _padF0[0x4];
    /* 0x0F4 */ Gap800A97D0MoviePlane planes[6];
    u8 _pad13C[0x18];
    /* 0x154 */ u8* volatile readBuffers; /* 28 blocks of unk30 bytes */
    /* 0x158 */ u8* unk158;
    /* 0x15C */ u8* unk15C;
    /* 0x160 */ u8* unk160;
    /* 0x164 */ u8* volatile unk164; /* unk28 bytes */
    /* 0x168 */ u8* volatile unk168; /* unk30 bytes */
    /* 0x16C */ u8* volatile textures[2]; /* frame textures */
    /* 0x174 */ s32 unk174;
    u8 _pad178[0x40];
    /* 0x1B8 */ u8 unk1B8; /* log2 of the texel size less one */
    u8 _pad1B9;
    /* 0x1BA */ u8 flags;
} Gap800A97D0Movie;
extern u16 lbl_803CBAE4; /* block size the read buffers are rounded up to */
u32 fn_800E4B1C(Gap800A97D0MovieVideo* video);
void fn_800E4B90(Gap800A97D0MovieVideo* video);
typedef struct Gap800A97D0TexObj {
    u8 _pad0[0x20];
} Gap800A97D0TexObj;
extern Gap800A97D0TexObj lbl_803C78A4; /* the movie frame texture */
extern u32 lbl_803CBAD8[2]; /* texture format by unk1B8 */
void GXInitTexObj(Gap800A97D0TexObj* obj, u8* image, u16 width, u16 height, u32 format, u32 wrapS, u32 wrapT, u8 mipmap);
#define GAP800A97D0_ALIGN32(n) (((n) + 0x1F) & ~0x1F)
typedef struct Gap800A97D0LoadStatus {
    u8 _pad0[0x722];
    /* 0x722 */ s8 error; /* 0 none, -1 retry, other values fatal */
} Gap800A97D0LoadStatus;
extern Gap800A97D0LoadStatus lbl_803C6CF8;
u32 fn_800AD490(Gap800A97D0Movie* movie);
void fn_800AD500(Gap800A97D0Movie* movie, u8* memory);
u32 fn_800AD6BC(Gap800A97D0Movie* movie);

#endif // !__UNKNOWN_gap_800A97D0_H_
