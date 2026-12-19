#ifndef __MOVIE_MOVIE_H_
#define __MOVIE_MOVIE_H_

#include "mssbTypes.h"
#include "Dolphin/OS/OSMessage.h"
#include "Dolphin/OS/OSThread.h"
#include "Dolphin/OS/OSUtil.h"
#include "Dolphin/ai.h"
#include "Dolphin/ar.h"
#include "Dolphin/OS/OSCache.h"
#include "Dolphin/gx.h"
#include "Dolphin/mtx.h"
#include "stl/mem.h"
#include "main/file/disk_read.h"
#include "main/file/dvd_cancel.h"
#include "main/graphics/graphic_state.h"
#include "HVQM4/hvqm4dec.h"

typedef struct MovieRing {
    /* 0x00 */ u32 start;
    /* 0x04 */ u32 end;
    /* 0x08 */ u32 readPos;
    /* 0x0C */ u32 writePos;
    /* 0x10 */ u32 size;
    /* 0x14 */ u32 filled;
    /* 0x18 */ volatile u32 writeStep;
    /* 0x1C */ volatile u32 totalWritten;
    /* 0x20 */ volatile u32 totalRead;
    /* 0x24 */ volatile u32 readStep;
    /* 0x28 */ u8 ready;
    /* 0x29 */ volatile u8 busy;
} MovieRing;

typedef struct MovieBuffer {
    /* 0x00 */ u8* streamStart;
    /* 0x04 */ u32 streamSize;
    /* 0x08 */ void* block;
    /* 0x0C */ u32 end;
    /* 0x10 */ u32 pos;
    /* 0x14 */ u32 write;
    /* 0x18 */ u32 size;
    /* 0x1C */ u32 available;
    /* 0x20 */ u32 consumed;
} MovieBuffer;

typedef struct MovieSlot {
    u8* data;
    u32 frame;
    u8 active;
    u8 unk09[3];
} MovieSlot;

typedef struct MovieDecoder {
    char signature[0x10];
    u8 pad010[8];
    u32 blockCount;
    u32 frameCount;
    u8 pad020[0x4];
    u32 frameInterval;
    u32 videoCapacity;
    u8 pad02C[0x4];
    u32 audioCapacity;
    u8 videoHeader[8];
    u8 channels;
    u8 pad03D[3];
    u32 sampleRate;
    u8 pad044[0x1C];
    struct {
        u32 unk00;
        u32 unk04;
        u32 frames;
        u32 samples;
        u32 unk10;
    } frameHeader;
    u8 pad074[0xC];
    struct {
        u16 type;
        u16 mode;
        u32 size;
    } packet;
    u8 pad088[0x18];
    /* 0x0A0 */ HVQM4Seq video;
    u8 pad0AC[0x14];
    /* 0x0C0 */ HVQM4AudioState audio[2];
    AssetLoadInstructions* source;
    /* 0x0F4 */ MovieSlot planes[6];
    /* 0x13C */ MovieSlot* planePtrs[6];
    /* 0x154 */ u8* audioStart;
    u8* audioRead;
    u8* audioEnd;
    u8* audioWrite;
    /* 0x164 */ u8* videoData;
    u8* audioData;
    u8* textures[2];
    u32 textureIndex;
    /* 0x178 */ u32 blockIndex;
    u32 framePosition;
    u32 currentFrame;
    u32 timedFrames;
    u32 decodeMicros;
    u32 videoPackets;
    u32 audioPackets;
    u8 pad194[0x4];
    /* 0x198 */ OSTime elapsed; // start of the movie, or the last audio mix if the audio drives the clock
    OSTime startTime;
    /* 0x1A8 */ u64 audioPosition; // audio bytes mixed so far (2 x s16 per sample)
    /* 0x1B0 */ u16 width;
    u16 height;
    s16 top;
    s16 left;
    /* 0x1B8 */ u8 format;
    u8 mode;
    u8 flags;
    u8 audioMode;
    u8 decoding;
} MovieDecoder;

extern MovieRing lbl_803C79D4;
extern MovieBuffer lbl_803C7A00;

extern u8 lbl_803CC17C;
extern u8 lbl_803CC17D;
extern u8 lbl_803CC17E;
extern u8 lbl_803CC17F;
extern u8 lbl_803CC181;
extern u8 lbl_803CC1A8;
extern u8 lbl_803CC194;
extern DrawCallbackNode lbl_801112E0[2];

typedef struct MovieColorTable {
    s16 y[256];
    s16 redV[256];
    s16 greenV[256];
    s16 greenU[256];
    s16 blueU[256];
    u8 clamp[0x600];
} MovieColorTable;

extern MovieColorTable lbl_801102C0;
typedef void (*MovieConverter)(u8* y, u32* dst, s32 width, s32 height);
extern MovieConverter yuv2rgbConverters[2];
extern u32 lbl_803CC198;
extern s32 lbl_803CC188;
extern u8 lbl_803CBAE0;
extern u8 lbl_802F93E0[2][0xF00];
extern u16 lbl_801101C0[0x80];
extern u32 lbl_803CC1A0;
extern u8 lbl_803CC182;
extern u8** lbl_803CBAE8[2];
extern u8** lbl_803CBAF0[2];
extern u32* lbl_803CBAF8[2];
extern const char lbl_803CCF00[8];
extern const char lbl_800E7B98[0x118];
extern const char lbl_800E7B50[];
extern const char lbl_800E7B74[];
extern GXTexObj lbl_803C78A4;
extern s16* lbl_803CBB00[2];
extern GXTexFmt lbl_803CBAD8[2];
extern const GXColor lbl_803CCEE8;
extern f32 lbl_803CC184;
extern u8 lbl_801112C0[];
extern Mtx44 lbl_802FB1E0;
extern u32 lbl_803CC1A4;
extern u32 lbl_803CC1AC;
extern s32 lbl_803CC19C;
extern MovieDecoder* lbl_803CC170;
extern u16 lbl_803CBAE2;
extern u16 lbl_803CBAE4;
extern u8 lbl_803CC180;
extern void (*lbl_803CC190)(u32 frame);
extern u8* lbl_803CC174;
extern u32 lbl_803CC178;
extern AIDCallback lbl_803CC18C;
extern s16 lbl_802F93A0[12];
extern ARQRequest lbl_803C78C4[2];
extern ARQRequest lbl_803C7994[2];
extern const f32 lbl_803CCEEC;
extern const f32 lbl_803CCEF0;
extern const f32 lbl_803CCEF4;
extern const f32 lbl_803CCEF8;
extern const f32 lbl_803CCEFC;
extern OSMessageQueue movieMessageQueue;
extern OSThread lbl_802FB220;

void fn_800A63C8(void);
void fn_800A6D10(s32 consumed);
void fn_800A6E24(AssetLoadInstructions* instr, u8* buf, s32 size);
void freeMemoryBlock(void* block);
u32 fn_800A6418(u32 size);
void* _OSAllocFromHeap(s32 alignment, s32 size);
void ARQSetChunkSize(u32 size);
void ARQFlushQueue(void);
void fn_800A6C80(void);

void fn_800AD070(void);
u32 fn_800AD490(MovieDecoder* player);
void fn_800AD500(MovieDecoder* player, u8* data);
u32 fn_800AD6BC(MovieDecoder* player);
BOOL fn_800AD780(MovieDecoder* player);
void fn_800AD830(MovieDecoder* player);
void fn_800AD914(MovieDecoder* self);
void fn_800AD95C(MovieDecoder* self, u8 flag);
void fn_800AD9F4(MovieDecoder* player);
BOOL fn_800ADAFC(void);
BOOL fn_800ADB04(AssetLoadInstructions* source, MovieDecoder* player, u8 format, u8 stream);
void fn_800ADBFC(void);
void fn_800ADC40(u8* buffer, u32 size);
void fn_800ADD70(void);
void YUV2RGB(u8* y, u32* dst, s32 width, s32 height);
void YUV2RGB_(u8* y, u32* dst, s32 width, s32 height);
void fn_800AE5B8(void);
void* fn_800AE8B8(void* argument);
BOOL MovStreamThread(MovieDecoder* movie);
BOOL fn_800AED24(void);
void* MovDecodeThread(void* arg);
s32 fn_800AF1A8(MovieDecoder* movie);
s32 fn_800AF5FC(MovieDecoder* movie, s32 frameType, u32 frameOffset);
BOOL fn_800AF9B4(void* destination, u32 bytes);

void fn_800AFBF0(void);
void primeMovieBuffer(void);
BOOL fn_800AFD4C(void);
BOOL isMovieStreamReady(void);
void consumeMovieBuffer(u32 n);
BOOL fn_800B0008(u32 size);
BOOL fn_800B0134(u32 size);
void aramReadMovieData(u8* dest, u32 size);
void fn_800B0390(u32 request);
void aramWriteMovieData(u8* src, u32 size);
void fn_800B0580(u32 request);
void initMovieStream(s32 aramSize, u32 size);

#endif // !__MOVIE_MOVIE_H_
