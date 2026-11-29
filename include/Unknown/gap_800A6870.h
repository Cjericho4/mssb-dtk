#ifndef __UNKNOWN_gap_800A6870_H_
#define __UNKNOWN_gap_800A6870_H_

#include "mssbTypes.h"
#include "Dolphin/GX/GXTypes.h"
#include "Dolphin/ar.h"
void AISetStreamVolLeft(u8 volume);
void AISetStreamVolRight(u8 volume);
void AISetStreamTrigger(u32 trigger);
extern u32 lbl_803CC138;
struct Gap800A6870DVDFile;

typedef union Gap800A6870PoolNode {
    u32 next;
    struct { u32 pointer : 30; u32 flags : 2; };
} Gap800A6870PoolNode;
typedef struct Gap800A6870Semaphore { u8 _pad0[0xC]; } Gap800A6870Semaphore;
typedef struct Gap800A6870SleepQueue { u32 head, tail; } Gap800A6870SleepQueue;
typedef struct Gap800A6870Thread {
    u8 _pad0[0x318];
} Gap800A6870Thread;
typedef struct Gap800A6870Pools {
    u8* framebuffer;          /* arena low, rounded up to 32 */
    /* 0x04 */ u8* fifoBase;  /* GX FIFO memory, after the framebuffer */
    /* 0x08 */ void* fifo;    /* result of GXInit */
    /* 0x0C */ GXRenderModeObj* renderMode; /* points at renderModeObj */
    /* 0x10 */ GXRenderModeObj renderModeObj; /* GXNtsc480Int adjusted for overscan */
    u32* heads; /* 0x4C */
    /* 0x50 */ u8* heapStart; /* what is left of the arena after the FIFO (given to fn_800AD054) */
    /* 0x54 */ u8* heapEnd;
    /* 0x58 */ u32 heapSize;  /* rounded up to 32 */
    Gap800A6870SleepQueue waiters; /* 0x5C */
    u8 _pad64[0x4];
    /* 0x68 */ Gap800A6870Thread drawThread; /* runs fn_800A7C08 */
    Gap800A6870SleepQueue queue380; /* 0x380 */
    Gap800A6870Semaphore drawDone; /* 0x388, signalled after each pass of fn_800A7C08 */
    u8 period; /* 0x394 */
    u8 counter;
    u8 paused;
    /* 0x397 */ u8 unk397;
} Gap800A6870Pools;
extern Gap800A6870Pools lbl_803C7420;
extern volatile u8 lbl_803CC134;
extern volatile u8 lbl_803CC135;
extern s32 lbl_803CC12C;
extern s32 lbl_803CC13C;
typedef struct Gap800A6870DVDFile Gap800A6870DVDFile;
/* Part of a disc file to stream (the movie unit's Gap800AD780MovieSource). */
typedef struct Gap800A6870Source {
    u8 _pad0[0x8];
    /* 0x08 */ s32 offset; /* from the start of the file */
    /* 0x0C */ u32 size;
} Gap800A6870Source;
typedef struct Gap800A6870Load {
    Gap800A6870Thread loadThread; /* 0x0, runs fn_800A6900 */
    Gap800A6870Thread thread; /* 0x318, runs fn_800A77A0 */
    Gap800A6870Semaphore semaphore; /* 0x630 */
    ARQRequest requests[4];
    u32 aramBufferEnd;
    u32 aramCursor;
    u32 aramStart;
    u8 requestIndex;
    u8 _pad6C9[3];
    /* 0x6CC */ struct Gap800A6870Unk8010F420* unk_0x6CC;
    /* 0x6D0 */ s32 unk6D0;
    u32 timeout;
    /* 0x6D8 */ u8 unk6D8;
    u8 _pad6D9[0x3];
    /* 0x6DC */ struct Gap800A6870CommandBlock* block;
    u8 _pad6E0[0x4];
    /* 0x6E4 */ s32 fileOffset; /* start of the file data on disc */
    /* 0x6E8 */ u32 readOffset; /* bytes read so far */
    /* 0x6EC */ u32 fileSize;   /* file length rounded up to 32 bytes */
    s32 running; /* 0x6F0 bytes still to read; 0 = not running */
    s32 pending; /* 0x6F4 */
    /* 0x6F8 */ u32 start; /* ring buffer address */
    u8* memory; /* 0x6FC */
    /* 0x700 */ u32 end;         /* address past the ring buffer */
    /* 0x704 */ u32 writeCursor; /* where the next disc read lands */
    /* 0x708 */ u32 readCursor;  /* next loaded byte to hand out */
    /* 0x70C */ s32 size;        /* ring buffer size */
    /* 0x710 */ s32 unk710;      /* loaded bytes not yet consumed */
    union {
        u16 stateWord; /* 0x714 */
        struct { u8 state; u8 stateLow; u8 state2; u8 state3; };
        volatile u8 stateBytes[4];
    };
    s32 entryNumber; /* 0x718 */
    /* 0x71C */ struct Gap800A6870Source* source;
    u8 _pad720[2];
    /* 0x722 */ s8 unk722;
    /* 0x723 */ u8 unk723; /* set while reading is stalled on a full ring */
} Gap800A6870Load;
extern Gap800A6870Load lbl_803C6CF8;
typedef struct Gap800A6870Decompressor {
    Gap800A6870Thread thread; /* 0x0 */
    u8 _pad318[8];
    Gap800A6870Semaphore semaphore;
    u8 _pad32C[0x10];
    u32 outputSize;
    u8 _pad340[0x14];
    u32 ringEnd;
    u8 _pad358[4];
    u8* buffer; /* 0x35C */
    u8 readyChunks;
    u8 _pad361[3];
    s8 error;
    u8 compression;
    u8 active;
    u8 _pad367;
} Gap800A6870Decompressor;
extern Gap800A6870Decompressor gDataDecompressorValues;
void OSCancelThread(Gap800A6870Thread* thread);
void StartThreadForReadingFromDisk(void);
typedef struct Gap800A6870File {
    char* path; /* 0x0 */
} Gap800A6870File;
s32 DVDConvertPathToEntrynum(char* path);

extern s32 lbl_803CC140;
extern volatile u32 lbl_803CC148;
typedef struct Gap800A6870StreamFile {
    u8 _pad0[0x3C];
} Gap800A6870StreamFile;
typedef struct Gap800A6870Stream {
    struct Gap800A6870Stream* previous;
    struct Gap800A6870Stream* next;
    u32 flags;
    void (*callback)(u32 flags);
    Gap800A6870StreamFile file; /* 0x10 */
    /* 0x4C */ struct Gap800A6870File* name; /* path record the stream was queued with */
} Gap800A6870Stream;
BOOL DVDClose(Gap800A6870StreamFile* file);
extern void (*lbl_803CC128)(void);
extern s32 lbl_803CC130;
extern Gap800A6870Stream* lbl_803CC154;
extern Gap800A6870Stream* lbl_803CC150;
extern Gap800A6870Stream* lbl_803CC14C;
void AIRegisterStreamCallback(void (*callback)(u32 trigger));
void AIResetStreamSampleCount(void);
typedef struct Gap800A6870CommandBlock Gap800A6870CommandBlock;
extern Gap800A6870CommandBlock lbl_802EF200;
extern Gap800A6870CommandBlock lbl_802EF230;
BOOL DVDGetStreamPlayAddrAsync(Gap800A6870CommandBlock* block, void (*callback)(s32 result, Gap800A6870CommandBlock* block));
BOOL DVDGetStreamErrorStatusAsync(Gap800A6870CommandBlock* block, void (*callback)(s32 result, Gap800A6870CommandBlock* block));
extern Gap800A6870CommandBlock lbl_802EF260;
extern Gap800A6870CommandBlock lbl_802EF290;
BOOL DVDStopStreamAtEndAsync(Gap800A6870CommandBlock* block, void (*callback)(s32 result, Gap800A6870CommandBlock* block));

s32 fn_800A6870(u8 flag, s32 value);
void fn_800A6890(u32 request);
void fn_800A68D4(u32 request);
void* fn_800A6900(void* param);
void fn_800A6C80(void);
void fn_800A6D10(u32 count);
void fn_800A6E24(Gap800A6870Source* source, u32 buffer, s32 size);
void fn_800A6F94(s32 result, struct Gap800A6870CommandBlock* block);
BOOL OSDisableInterrupts(void);
BOOL OSRestoreInterrupts(BOOL enabled);
BOOL DVDReadAsyncPrio(struct Gap800A6870CommandBlock* file, void* address, s32 length, s32 offset,
                      void (*callback)(s32 result, struct Gap800A6870CommandBlock* block), s32 priority);
void ARAMTransfer(void);
BOOL fn_800A750C(s32 unused, Gap800A6870DVDFile* file);
s32 ConvertPathToEntryNum(Gap800A6870File* file);
void fn_800A7568(void);
void fn_800A75EC(s32 result, struct Gap800A6870CommandBlock* block);
void fn_800A7670(s32 result, struct Gap800A6870CommandBlock* block);
BOOL DVDCancelAsync(struct Gap800A6870CommandBlock* block, void (*callback)(s32 result, struct Gap800A6870CommandBlock* block));
void ARQRemoveOwnerRequest(u32 owner);
void fn_800A76BC(void);
void* fn_800A77A0(void* param);
void fn_800A7A80(s32 result, Gap800A6870CommandBlock* block);
void fn_800A7AD4(void);
typedef struct Gap800A6870TexObj { u32 words[8]; } Gap800A6870TexObj;   /* GXTexObj */
typedef struct Gap800A6870TlutObj { u32 words[3]; } Gap800A6870TlutObj; /* GXTlutObj */
typedef struct Gap800A6870Font {
    /* 0x000 */ u8 cells[0xEE]; /* (x, y) texel origin of each 8x8 cell, 17 per row, 7 rows */
    u8 _padEE[0x150 - 0xEE];
    /* 0x150 */ Gap800A6870TlutObj tlut;
    /* 0x15C */ Gap800A6870TexObj texture;
} Gap800A6870Font;
extern Gap800A6870Font lbl_802ECFC0;
extern u16 lbl_80110060[16];  /* palette */
extern u8 lbl_8010F460[];     /* 128x128 CI4 image */
void DCFlushRangeNoSync(void* addr, u32 numBytes);
void GXInitTlutObj(Gap800A6870TlutObj* obj, void* lut, s32 format, u16 entries);
void GXInitTexObjCI(Gap800A6870TexObj* obj, void* image, u16 width, u16 height, s32 format, s32 wrapS, s32 wrapT,
                    u8 mipmap, u32 tlutName);
void GXInitTexObjLOD(Gap800A6870TexObj* obj, s32 minFilter, s32 magFilter, f32 minLod, f32 maxLod, f32 lodBias,
                     u8 biasClamp, u8 edgeLod, s32 maxAniso);
void fn_800A7AD8(void);
void fn_800A7BAC(u8 flag);
/* Entry of the draw-callback list at lbl_803C7420.heads: link = next entry | flags (bit 0 skips
   the entry, bit 1 selects the unk397 pass). Gap800A6870PoolNode is the link word alone. */
typedef struct Gap800A6870DrawNode {
    /* 0x0 */ u32 link;
    /* 0x4 */ void (*callback)(struct Gap800A6870DrawNode* node);
} Gap800A6870DrawNode;
void GXSetCurrentGXThread(void);
u32 VIGetNextField(void);
void GXSetViewportJitter(f32 left, f32 top, f32 width, f32 height, f32 nearZ, f32 farZ, u32 field);
void GXSetViewport(f32 left, f32 top, f32 width, f32 height, f32 nearZ, f32 farZ);
void GXInvalidateVtxCache(void);
void fn_800A7C08(void);
void fn_800A7D4C(s32 index, Gap800A6870PoolNode* node);
void fn_800A7D7C(Gap800A6870PoolNode* nodes, u32 count);
void fn_800A7DB0(void);
void fn_800A7E00(void);
extern GXRenderModeObj GXNtsc480Int;
void GXAdjustForOverscan(GXRenderModeObj* rIn, GXRenderModeObj* rOut, u16 horiz, u16 vert);
void VIConfigure(const GXRenderModeObj* mode);
void VIWaitForRetrace(void);
void GXSetPixelFmt(s32 pixelFormat, s32 zFormat);
void GXSetDispCopySrc(u16 left, u16 top, u16 width, u16 height);
void GXSetDispCopyDst(u16 width, u16 height);
u32 GXSetDispCopyYScale(f32 vertScale);
void GXSetScissor(u32 left, u32 top, u32 width, u32 height);
void GXSetCopyFilter(u8 useAA, u8 samplePattern[12][2], u8 doVertFilt, u8 vFilt[7]);
void fn_800A7F10(BOOL resetMode);
extern u8 lbl_802ED140[0x2000]; /* stack of the draw thread */
extern GXRenderModeObj GXNtsc480IntDf;
extern GXRenderModeObj GXPal528IntDf;
extern GXRenderModeObj GXMpal480IntDf;
extern char lbl_800E77C8[]; /* "graphic.c" */
extern char lbl_800E77D4[]; /* "sNp_InitRenderMode: invalid TV format\\n" */
extern GXColor lbl_803CBAD0; /* copy-clear colour: 00 00 00 FF */
void OSInitThreadQueue(Gap800A6870SleepQueue* queue);
void OSInitSemaphore(Gap800A6870Semaphore* semaphore, s32 count);
void VIInit(void);
u32 VIGetTvFormat(void);
void OSPanic(const char* file, s32 line, const char* msg, ...);
void* OSGetArenaLo(void);
void* OSGetArenaHi(void);
void OSSetArenaLo(void* addr);
void* GXInit(void* base, u32 size);
void fn_800AD054(s32 start, s32 end);
void GXSetDispCopyGamma(s32 gamma);
void VISetNextFrameBuffer(void* fb);
void GXSetScissorBoxOffset(s32 x, s32 y);
void GXSetCopyClear(GXColor color, u32 z);
void GXSetBlendMode(s32 type, s32 src, s32 dst, s32 op);
void VISetBlack(BOOL black);
void initRenderMode(GXRenderModeObj* mode, u32 fifoSize, u32 overscan);
void fn_800A84C4(void);
extern Gap800A6870CommandBlock lbl_802EF140; /* cancel before stepping to the previous stream */
extern Gap800A6870CommandBlock lbl_802EF170; /* cancel before stepping to the next stream */
s32 fn_800A8518(s32 command);
void fn_800A86B4(s32 command);
u16 fn_800A8864(void);
void fn_800A8878(u8 left, u8 right);
Gap800A6870Stream* fn_800A88C0(void);
s32 fn_800A88C8(void);
s32 fn_800A88D0(void);
extern Gap800A6870CommandBlock lbl_802EF1A0; /* cancel before stopping */
void fn_800A88D8(s32 state);
void fn_800A8AB0(s32 value);
typedef struct Gap800A6870CommandBlock { u8 _pad0[0x30]; } Gap800A6870CommandBlock; /* DVDCommandBlock */
extern Gap800A6870CommandBlock lbl_802EF1D0;
BOOL DVDCancelStreamAsync(Gap800A6870CommandBlock* block, void (*callback)(void));
void fn_800A8AB8(void (*callback)(void));
s32 fn_800A8B78(Gap800A6870Stream* stream);
s32 LoadFile(Gap800A6870File* name, Gap800A6870Stream* stream, u32 flags, void (*callback)(u32 flags), u32 checkQueued);
BOOL DVDPrepareStreamAsync(Gap800A6870StreamFile* file, u32 length, u32 offset, void (*callback)(void));
s32 fn_800A8E30(struct Gap800A6870File* name, Gap800A6870Stream* stream, u32 flags, void (*callback)(u32 flags));
void fn_800A8F68(void);
void fn_800A8FDC(void);
void fn_800A9034(void);
void fn_800A908C(void);
void fn_800A90E4(void);
void fn_800A9168(u32 trigger);
void fn_800A91B0(s32 address, Gap800A6870CommandBlock* block);
void fn_800A93AC(void);
void fn_800A9424(void);
void fn_800A94A8(s32 status, Gap800A6870CommandBlock* block);
void fn_800A94C4(void);
void fn_800A9520(void);

s32 OSResumeThread(Gap800A6870Thread* thread);

s32 OSSignalSemaphore(Gap800A6870Semaphore* semaphore);
BOOL DVDFastOpen(s32 entryNumber, Gap800A6870DVDFile* file);

void fn_800ACF14(u8* memory);

void OSSleepThread(Gap800A6870SleepQueue* queue);
void GXSetColorUpdate(u8 enable);
void VIFlush(void);
void GXDrawDone(void);
void GXCopyDisp(u8* destination, u8 clear);

void OSWakeupThread(Gap800A6870SleepQueue* queue);
void PPCSync(void);
BOOL PADRecalibrate(u32 mask);
typedef struct Gap800A6870Pad {
    u8 _pad0[0x8];
    /* 0x8 */ s8 err;
    u8 _pad9[0x17];
} Gap800A6870Pad;
extern Gap800A6870Pad lbl_803C77B8[4];

void AISetStreamPlayState(u32 state);
extern volatile u32 lbl_803CC144;

/* Stacks of the two loader threads and the DVD file info they read through. */
typedef struct Gap800A6870LoadMemory {
    /* 0x0000 */ u8 stacks[2][0x1000];
    /* 0x2000 */ struct Gap800A6870CommandBlock file; /* command block of a DVDFileInfo; the */
    u8 _pad2030[0x10];                                 /* rest of the 0x40 bytes follows it  */
} Gap800A6870LoadMemory;
extern Gap800A6870LoadMemory lbl_802EAF80;
typedef struct Gap800A6870Unk8010F420 { void (*callback[16])(void); } Gap800A6870Unk8010F420;
extern Gap800A6870Unk8010F420 lbl_8010F420;
void DVDInit(void);
BOOL OSCreateThread(Gap800A6870Thread* thread, void* (*func)(void* param), void* param, void* stack,
                    u32 stackSize, s32 priority, u16 attr);

#endif // !__UNKNOWN_gap_800A6870_H_
