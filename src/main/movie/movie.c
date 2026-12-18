#include "main/movie/movie.h"
#include "Dolphin/PPCArch.h"
#include <string.h>

#define ALIGN32(x) (((x) + 31) & ~31)

static inline void pauseMovie(MovieDecoder* self) {
    if (self->flags & 1) {
        self->flags = 2;
        self->startTime = OSGetTime();
    }
}

static inline void resumeMovie(MovieDecoder* self, u8 flag) {
    if (self == NULL) {
        return;
    }
    if (self->flags == 0 || self->flags == 4) {
        self->mode = flag;
        OSSendMessage(&movieMessageQueue, (OSMessage)1, OS_MESSAGE_NOBLOCK);
    } else if (self->flags & 2) {
        self->flags = 1;
        self->elapsed += OSGetTime() - self->startTime;
    }
}

u32 fn_800AD490(MovieDecoder* player) {
    u8 flags;
    s8 error;

    if (player == NULL) {
        return 0xC0000000;
    }
    flags = player->flags;
    if (flags & 4) {
        return 4;
    }
    error = (s8)lbl_803C6CF8.driveStatus;
    switch (error) {
    case 0:
        break;
    case -1:
        return 0xA0000000;
    default:
        return error | 0x80000000;
    }
    if (flags & 2) {
        return flags & 0x12;
    }
    if (flags & 1) {
        return 1;
    }
    return 0;
}

void fn_800AD070(void) {
    MovieDecoder* movie;
    u32 status;
    u8 i;
    OSTime ticks;
    MovieSlot* slot;

    if (!lbl_803CC17F) {
        return;
    }
    movie = lbl_803CC170;
    if (movie == NULL) {
        return;
    }
    if (!(movie->mode & 1) && !(movie->flags & 0x10) && (s8)lbl_803C6CF8.driveStatus == 5) {
        pauseMovie(movie);
        movie->flags |= 0x10;
    }
    status = fn_800AD490(movie);
    if (status == 0x12 || status == 0x80000003) {
        resumeMovie(movie, movie->mode);
    }
    if (movie->flags & 1) {
        if (movie->flags & 8) {
            for (i = 0; i < 6; i++) {
                if (movie->planes[i].active != 1) {
                    goto draw;
                }
            }
            if (movie->mode & 1) {
                movie->audioPosition = 0;
            } else {
                movie->elapsed = OSGetTime();
            }
            movie->flags = 1;
        }
        ticks = OSGetTime() - movie->elapsed;
        if (movie->mode & 1) {
            movie->currentFrame = (movie->audioPosition * 1000000 / (movie->sampleRate * 4) +
                                   OSTicksToMicroseconds(ticks)) / movie->frameInterval;
        } else {
            movie->currentFrame = OSTicksToMicroseconds(ticks) / movie->frameInterval;
        }
        for (i = 0, slot = movie->planes; i < 6; i++, slot++) {
            if (slot->active == 1 && movie->currentFrame == slot->frame) {
                u16 width;
                u16 height;
                u8* image;

                slot->active = 2;
                width = movie->video.width;
                height = movie->video.height;
                movie->textureIndex ^= 1;
                image = movie->textures[movie->textureIndex];
                yuv2rgbConverters[movie->format](slot->data, (u32*)image, width, height);
                GXInitTexObj(&lbl_803C78A4, image, width, height, lbl_803CBAD8[movie->format],
                             GX_CLAMP, GX_CLAMP, GX_FALSE);
                lbl_803CC182 = 1;
            }
        }
    }

draw:
    if (lbl_803CC182) {
        if (lbl_803CC190 != NULL) {
            lbl_803CC190(movie->currentFrame);
        } else {
            addDrawCallback(0, &lbl_801112E0[lbl_803CC198]);
            lbl_803CC198 ^= 1;
        }
    }
}

void fn_800AD500(MovieDecoder* player, u8* data) {
    u32 blocks;
    u32 pixels;
    u32 texSize;
    u16 width;
    u16 height;
    u8 a;
    u8 b;
    u32 blockSize;
    u32 sample;
    u32 frameSize;
    s32 i;

    width = player->video.width;
    height = player->video.height;
    a = player->video.hSampling;
    b = player->video.vSampling;
    blocks = lbl_803CBAE4 * ((ALIGN32(player->audioCapacity) + lbl_803CBAE4 - 1) / lbl_803CBAE4);
    pixels = width * height;
    blockSize = blocks * 0x1C;
    texSize = pixels << (player->format + 1);

    HVQM4SetBuffer(&player->video, (HVQM4Work*)data);
    player->textures[0] = data + ALIGN32(HVQM4BuffSize(&player->video));
    player->textures[1] = player->textures[0] + ALIGN32(texSize);
    memset(player->textures[0], 0, ALIGN32(texSize) * 2);
    GXInitTexObj(&lbl_803C78A4, player->textures[0], width, height, lbl_803CBAD8[player->format], GX_CLAMP, GX_CLAMP,
                 GX_FALSE);
    player->textureIndex = 0;
    player->videoData = player->textures[1] + ALIGN32(texSize);
    player->audioData = player->videoData + ALIGN32(player->videoCapacity);
    memset(player->audioData, 0, blockSize);
    sample = a * b;
    player->audio[0].ringStart = player->audio[1].ringStart =
        (s16*)(player->audioStart = player->audioData + ALIGN32(player->audioCapacity));
    player->audioRead = player->audioWrite = player->audioStart;
    player->audio[0].ringEnd = player->audio[1].ringEnd =
        (s16*)(player->audioEnd = player->planes[0].data = player->audioStart + blockSize);
    frameSize = ALIGN32(pixels * (sample + 2) / sample);
    for (i = 1; i < 6; i++) {
        player->planes[i].data = player->planes[i - 1].data + frameSize;
    }
}

u32 fn_800AD6BC(MovieDecoder* player) {
    u32 audio;
    u32 sample;
    u32 pixels;
    u32 blocks;
    u32 size;

    sample = player->video.hSampling * player->video.vSampling;
    pixels = player->video.width * player->video.height;
    audio = ALIGN32(player->audioCapacity);
    blocks = lbl_803CBAE4 * ((audio + lbl_803CBAE4 - 1) / lbl_803CBAE4);

    size = ALIGN32(player->videoCapacity);
    size += ALIGN32(pixels << (player->format + 1)) * 2;
    size += audio;
    size += blocks * 0x1C;
    size += ALIGN32(pixels * (sample + 2) / sample) * 6;
    size += ALIGN32(HVQM4BuffSize(&player->video));
    return size;
}

BOOL fn_800AD780(MovieDecoder* player) {
    u32 status = fn_800AD490(player);

    if (status == 0) {
        return TRUE;
    }
    if (status == 4 && lbl_803CC170 == NULL) {
        return TRUE;
    }
    return FALSE;
}

void fn_800AD830(MovieDecoder* player) {
    if (!fn_800AD780(player)) {
        OSSendMessage(&movieMessageQueue, (OSMessage)2, OS_MESSAGE_NOBLOCK);
    }
}

void fn_800AD914(MovieDecoder* self) {
    pauseMovie(self);
}

void fn_800AD95C(MovieDecoder* self, u8 flag) {
    resumeMovie(self, flag);
}

void fn_800AD9F4(MovieDecoder* player) {
    if (player != NULL) {
        if (player->flags & 3) {
            if (!fn_800AD780(player)) {
                OSSendMessage(&movieMessageQueue, (OSMessage)2, OS_MESSAGE_NOBLOCK);
            }
        }
        OSSendMessage(&movieMessageQueue, (OSMessage)3, OS_MESSAGE_NOBLOCK);
    }
}

BOOL fn_800ADAFC(void) {
    return lbl_803CC17D;
}

BOOL fn_800ADB04(AssetLoadInstructions* source, MovieDecoder* player, u8 format, u8 stream) {
    s32 i;

    if (fn_800ADAFC()) {
        return FALSE;
    }
    lbl_803CC181 = stream;
    lbl_803CC170 = player;
    player->source = source;
    lbl_803CC1A4 = source->compressedSize;
    if (lbl_803CC181 != 0) {
        lbl_803CC1AC = lbl_803CC1A4;
        if (lbl_803C7A00.block != NULL) {
            freeMemoryBlock(lbl_803C7A00.block);
        }
    }
    for (i = 0; i < 6; i++) {
        lbl_803CC170->planePtrs[i] = &lbl_803CC170->planes[i];
    }
    lbl_803CC170->format = format;
    if (lbl_803CC17E == 0) {
        OSResumeThread(&lbl_802FB220);
    }
    OSSendMessage(&movieMessageQueue, (OSMessage)0, OS_MESSAGE_NOBLOCK);
    return TRUE;
}

void fn_800ADBFC(void) {
    if (lbl_803CC17F != 0) {
        lbl_803CC17C = TRUE;
        OSSendMessage(&movieMessageQueue, (OSMessage)4, OS_MESSAGE_NOBLOCK);
    }
}

typedef struct MovieThreadWork {
    /* 0x0000 */ u8 _0000[0x40];
    /* 0x0040 */ u8 audio[2][0xF00];
    /* 0x1E40 */ Mtx44 projection;
    /* 0x1E80 */ OSThread decodeThread;
    /* 0x2198 */ OSThread controlThread;
    /* 0x24B0 */ OSMessage messages[8];
    /* 0x24D0 */ OSMessageQueue queue;
    /* 0x24F0 */ u8 _24F0[0x10];
    /* 0x2500 */ u8 controlStack[0x1000];
    /* 0x3500 */ u8 decodeStack[0x2000];
} MovieThreadWork;

void fn_800ADC40(u8* buffer, u32 size) {
    MovieThreadWork* work = (MovieThreadWork*)lbl_802F93A0;

    if (lbl_803CC17F != 0) {
        return;
    }
    lbl_803CC174 = buffer;
    lbl_803CC178 = size;
    if (AIGetDSPSampleRate() == 1) {
        lbl_803CBAE2 = 0xF0;
        lbl_803CBAE4 = 0x3C0;
    } else {
        lbl_803CBAE2 = 0xA0;
        lbl_803CBAE4 = 0x280;
    }
    HVQM4InitDecoder();
    lbl_803CC170 = NULL;
    lbl_803CC17C = 0;
    lbl_803CC190 = NULL;
    lbl_803CC180 = 0;
    lbl_803CC18C = AIRegisterDMACallback(fn_800AE5B8);
    C_MTXOrtho(work->projection, lbl_803CCEEC, lbl_803CCEF0, lbl_803CCEEC, lbl_803CCEF4,
               lbl_803CCEF8, lbl_803CCEFC);
    OSInitMessageQueue(&work->queue, work->messages, 8);
    OSCreateThread(&work->controlThread, fn_800AE8B8, NULL, work->controlStack + sizeof(work->controlStack),
                   sizeof(work->controlStack), 0x14, OS_THREAD_ATTR_DETACH);
    OSCreateThread(&work->decodeThread, MovDecodeThread, NULL, work->decodeStack + sizeof(work->decodeStack),
                   sizeof(work->decodeStack), 0x1F, OS_THREAD_ATTR_DETACH);
    OSResumeThread(&work->controlThread);
    OSResumeThread(&work->decodeThread);
    lbl_803CC17F = 1;
}

void fn_800ADD70(void) {
    f32 proj[7];
    Mtx mtx;
    MovieDecoder* player;
    s16* verts;

    player = lbl_803CC170;
    if (player != NULL) {
        GXGetProjectionv(proj);
        GXSetProjection(lbl_802FB1E0, GX_ORTHOGRAPHIC);
        GXInvalidateTexAll();
        GXLoadTexObj(&lbl_803C78A4, GX_TEXMAP0);
        GXInvalidateVtxCache();
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_INDEX8);
        GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S16, 0);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_U8, 0);
        lbl_803CC194 ^= 1;
        verts = lbl_803CBB00[lbl_803CC194];
        verts[0] = verts[9] = player->left;
        verts[1] = verts[4] = player->top;
        verts[3] = verts[6] = player->left + player->width - 1;
        verts[7] = verts[10] = player->top + player->height - 1;
        verts[2] = verts[5] = verts[8] = verts[11] = lbl_803CC184;
        DCFlushRange(verts, 0x18);
        GXSetArray(GX_VA_POS, verts, 6);
        GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
        GXSetNumChans(1);
        GXSetNumTexGens(1);
        GXSetNumTevStages(1);
        GXSetChanMatColor(GX_COLOR0A0, lbl_803CCEE8);
        GXSetTevOp(GX_TEVSTAGE0, GX_REPLACE);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
        PSMTXIdentity(mtx);
        GXLoadPosMtxImm(mtx, GX_PNMTX0);
        GXSetCurrentMtx(GX_PNMTX0);
        GXCallDisplayList(lbl_801112C0, 0x20);
        GXSetProjectionv(proj);
    }
}

/* A 4x4 RGBA8 tile stores the alpha and red pairs 32 bytes before green and blue. */
static inline void writeRGBA8Pair(MovieColorTable* table, u32* out, u8* y, s32 red, s32 green, s32 blue) {
    s32 left = table->y[y[0]];
    s32 right = table->y[y[1]];

    out[0] = 0xFF00FF00 | (table->clamp[left + red] << 16) | table->clamp[right + red];
    out[8] = ((u32)table->clamp[left + green] << 24) | (table->clamp[left + blue] << 16) |
             (table->clamp[right + green] << 8) | table->clamp[right + blue];
}

static inline void writeRGBA8Block(MovieColorTable* table, u32* out, u8* y, u8* bottom, u8 u, u8 v) {
    s32 red = table->redV[v];
    s32 green = table->greenV[v] + table->greenU[u];
    s32 blue = table->blueU[u];

    writeRGBA8Pair(table, out, y, red, green, blue);
    writeRGBA8Pair(table, out + 2, bottom, red, green, blue);
}

void YUV2RGB(u8* y, u32* dst, s32 width, s32 height) {
    MovieColorTable* table = &lbl_801102C0;
    u8* bottom;
    u8* u;
    u8* v;
    u32* row;
    s32 remaining;
    u8 offset;

    if (y == NULL) {
        OSReport(lbl_800E7B50);
        for (;;) {
        }
    }
    if (dst == NULL) {
        OSReport(lbl_800E7B74);
        for (;;) {
        }
    }
    u = y + width * height;
    v = u + (width >> 1) * (height >> 1);
    bottom = y + width;
    remaining = width;
    do {
        row = dst;
        offset = 0;
        do {
            dst = row;
            do {
                writeRGBA8Block(table, dst + offset, y, bottom, *u++, *v++);
                y += 2;
                bottom += 2;
                writeRGBA8Block(table, dst + offset + 1, y, bottom, *u++, *v++);
                y += 2;
                bottom += 2;
                if (offset == 4) {
                    __dcbf(dst, 0);
                    __dcbf(dst + 8, 0);
                }
                dst += 16;
            } while ((remaining -= 4) > 0);
            offset += 4;
            y = bottom;
            bottom += width;
            remaining = width;
        } while (offset <= 4);
    } while ((height -= 4) > 0);
    PPCSync();
}

static inline void writeRGB565Pair(MovieColorTable* table, u32* out, u8* y, s32 red, s32 green, s32 blue) {
    s32 left = table->y[y[0]];
    s32 right = table->y[y[1]];

    u32 a = ((table->clamp[left + red] & 0xF8) << 8) | ((table->clamp[left + green] & 0xFC) << 3) |
            ((table->clamp[left + blue] & 0xF8) >> 3);
    u32 b = ((table->clamp[right + red] & 0xF8) << 8) | ((table->clamp[right + green] & 0xFC) << 3) |
            ((table->clamp[right + blue] & 0xF8) >> 3);
    *out = (a << 16) | b;
}

static inline void writeRGB565Block(MovieColorTable* table, u32* out, u8* y, u8* bottom, u8 u, u8 v) {
    s32 red = table->redV[v];
    s32 green = table->greenV[v] + table->greenU[u];
    s32 blue = table->blueU[u];

    writeRGB565Pair(table, out, y, red, green, blue);
    writeRGB565Pair(table, out + 2, bottom, red, green, blue);
}

void YUV2RGB_(u8* y, u32* dst, s32 width, s32 height) {
    MovieColorTable* table = &lbl_801102C0;
    u8* bottom;
    u8* u;
    u8* v;
    u32* row;
    s32 remaining;
    u8 offset;

    if (y == NULL) {
        OSReport(lbl_800E7B50);
        for (;;) {
        }
    }
    if (dst == NULL) {
        OSReport(lbl_800E7B74);
        for (;;) {
        }
    }
    u = y + width * height;
    v = u + (width >> 1) * (height >> 1);
    bottom = y + width;
    remaining = width;
    do {
        row = dst;
        offset = 0;
        do {
            dst = row;
            do {
                writeRGB565Block(table, dst + offset, y, bottom, *u++, *v++);
                y += 2;
                bottom += 2;
                writeRGB565Block(table, dst + offset + 1, y, bottom, *u++, *v++);
                y += 2;
                bottom += 2;
                if (offset == 4) {
                    __dcbf(dst, 0);
                }
                dst += 8;
            } while ((remaining -= 4) > 0);
            offset += 4;
            y = bottom;
            bottom += width;
            remaining = width;
        } while (offset <= 4);
    } while ((height -= 4) > 0);
    PPCSync();
}

static inline void mixAudio(s16* out) {
    u8 volume = lbl_803CBAE0;
    u8 flags;
    MovieDecoder* player = lbl_803CC170;
    u32 size = lbl_803CBAE4;
    s16 sample;
    u32 i;
    u8* src;
    s16* dst;
    u32 offset;

    if (player != NULL && ((flags = player->flags) & 1) && !(flags & 8) && (player->mode & 1)) {
        src = player->audioRead;
        if (src >= player->audioWrite || (src + size <= player->audioWrite && !(flags & 2))) {
            dst = out;
            offset = 0;
            for (i = 0; i < size / 2; i++) {
                if (src + offset > player->audioEnd) {
                    src = player->audioStart - offset;
                }
                sample = *(s16*)(src + offset);
                offset += 2;
                *dst += (s16)((sample & 0x8000) + (((sample * lbl_801101C0[volume & 0x7F]) >> 15) & 0x7FFF));
                dst++;
            }
            player->audioRead += size;
            player->audioPosition += size;
            player->elapsed = OSGetTime();
            if (player->audioRead >= player->audioEnd) {
                player->audioRead = player->audioStart + (player->audioRead - player->audioEnd);
            }
        }
    }
}

void fn_800AE5B8(void) {
    s16* buf;
    s16* dma;
    BOOL enabled;

    lbl_803CC18C();
    lbl_803CC188 ^= 1;
    buf = (s16*)lbl_802F93E0[lbl_803CC188];
    dma = OSPhysicalToCached(AIGetDMAStartAddr());
    if (dma != NULL) {
        enabled = OSEnableInterrupts();
        DCInvalidateRange(dma, lbl_803CBAE4);
        mixAudio(dma);
        DCFlushRange(dma, lbl_803CBAE4);
        OSRestoreInterrupts(enabled);
    } else {
        AIInitDMA((u32)buf, lbl_803CBAE4);
        enabled = OSEnableInterrupts();
        memset(buf, 0, lbl_803CBAE4);
        mixAudio(buf);
        DCFlushRange(buf, lbl_803CBAE4);
        OSRestoreInterrupts(enabled);
    }
}

static inline void resetMoviePosition(MovieDecoder* movie) {
    movie->audioPosition = 0;
    movie->elapsed = 0;
    movie->timedFrames = 0;
    movie->decodeMicros = 0;
    movie->audioPackets = 0;
    movie->videoPackets = 0;
    movie->framePosition = 0;
    movie->blockIndex = 0;
    movie->audioRead = movie->audioWrite = movie->audioStart;
}

static inline BOOL startMovieBlock(MovieDecoder* movie, BOOL rewind) {
    BOOL enabled;

    if (rewind && !fn_800AF9B4(movie, 0x44)) {
        return FALSE;
    }
    if (!fn_800AF9B4(&movie->frameHeader, sizeof(movie->frameHeader))) {
        OSPanic(lbl_803CCF00, 0x355, lbl_800E7B98);
        return FALSE;
    }
    if ((movie->mode & 1) && movie->audioMode == 0xFF) {
        movie->mode &= ~1;
    }
    enabled = OSDisableInterrupts();
    resetMoviePosition(movie);
    movie->flags = 9;
    lbl_803CC180 = 0;
    OSRestoreInterrupts(enabled);
    return TRUE;
}

void* fn_800AE8B8(void* argument) {
    MovieDecoder* movie;
    OSMessage message;
    s32 i;

    for (;;) {
        OSReceiveMessage(&movieMessageQueue, &message, OS_MESSAGE_BLOCK);
        movie = lbl_803CC170;
        switch ((s32)message) {
        case 0:
            if (!MovStreamThread(movie)) {
                OSSendMessage(&movieMessageQueue, NULL, OS_MESSAGE_BLOCK);
            } else {
                lbl_803CC17D = 1;
            }
            break;
        case 1:
            startMovieBlock(movie, FALSE);
            break;
        case 2:
            movie->flags = 4;
            while (movie->decoding) {
                OSSleepThread(&g_Graphic.retraceQueue);
            }
            if (!lbl_803CC181) {
                fn_800A6C80();
                while (lbl_803C6CF8.cancel.bytes[1] != 1) {
                }
            }
            for (i = 0; i < 6; i++) {
                movie->planes[i].active = 0;
            }
            resetMoviePosition(movie);
            lbl_803CC170 = NULL;
            if (lbl_803CC181) {
                fn_800AFBF0();
            }
            break;
        case 3:
            lbl_803CC182 = 0;
            lbl_803CC17D = 0;
            break;
        case 4:
            lbl_803CC182 = 0;
            AIRegisterDMACallback(lbl_803CC18C);
            lbl_803CC18C = NULL;
            while (lbl_803CC17E) {
                OSSleepThread(&g_Graphic.retraceQueue);
            }
            lbl_803CC17F = 0;
            return NULL;
        }
    }
}

BOOL MovStreamThread(MovieDecoder* movie) {
    const char* messages = lbl_800E7B50;
    u32 i;

    lbl_803CC1A0 = 0;
    fn_800A6E24(movie->source, lbl_803CC174, lbl_803CC178);
    if (lbl_803CC181 != 0) {
        initMovieStream(-1, 0x10000);
        lbl_803CC174 = lbl_803C7A00.block;
        lbl_803CC178 = lbl_803C7A00.size;
    }
    if (!fn_800AF9B4(movie, 0x44)) {
        OSPanic(lbl_803CCF00, 0x2ED, messages + 0x74);
        return FALSE;
    }
    if (strncmp(messages + 0xA0, movie->signature, strlen(messages + 0xA0)) != 0) {
        for (i = 0; i != 0x44; ++i) {
        }
        OSPanic(lbl_803CCF00, 0x300, messages + 0xAC);
        return FALSE;
    }
    movie->audioMode = 0xFF;
    if (movie->sampleRate != 0) {
        if (movie->sampleRate == 48042) {
            if (AIGetDSPSampleRate() != 1) {
                OSPanic(lbl_803CCF00, 0x30B, messages + 0xDC);
                return FALSE;
            }
            movie->audioMode = 1;
        } else if (movie->sampleRate == 32028) {
            if (AIGetDSPSampleRate() != 0) {
                OSPanic(lbl_803CCF00, 0x313, messages + 0xDC);
                return FALSE;
            }
            movie->audioMode = 0;
        } else {
            OSPanic(lbl_803CCF00, 0x31A, messages + 0xDC);
            return FALSE;
        }
    }
    HVQM4InitSeqObj(&movie->video, movie->videoHeader);
    if (HVQM4BuffSize(&movie->video) == 0) {
        OSPanic(lbl_803CCF00, 0x324, messages + 0x11C);
        return FALSE;
    }
    movie->width = movie->video.width;
    movie->height = movie->video.height;
    movie->top = (480 - movie->height) >> 1;
    movie->left = (640 - movie->width) >> 1;
    return TRUE;
}

BOOL fn_800AED24(void) {
    return lbl_803CC19C == 0;
}

static inline void updateMovieClock(MovieDecoder* movie) {
    if (movie->mode & 1) {
        movie->currentFrame = (movie->audioPosition * 1000000 / (movie->sampleRate * 4) +
                               OSTicksToMicroseconds(OSGetTime() - movie->elapsed)) / movie->frameInterval;
    } else {
        movie->currentFrame = OSTicksToMicroseconds(OSGetTime() - movie->elapsed) / movie->frameInterval;
    }
}

void* MovDecodeThread(void* arg) {
    MovieDecoder* movie;
    s32 i;

    OSSuspendThread(&lbl_802FB220);
    lbl_803CC17E = 1;
    for (;;) {
        if (lbl_803CC17C) {
            break;
        }
        if ((movie = lbl_803CC170) == NULL || !(movie->flags & 1)) {
            continue;
        }
        movie->decoding = 1;
        lbl_803CC19C = fn_800AF1A8(movie);
        switch (lbl_803CC19C) {
        case 1:
            break;
        case 2:
            OSPanic(lbl_803CCF00, 0x27D, lbl_800E7B98);
            movie->flags = 4;
            movie->decoding = 0;
            break;
        case 3:
            if (movie->mode & 2) {
                do {
                    updateMovieClock(movie);
                    if (lbl_803CC17C) {
                        goto exitThread;
                    }
                } while (movie->currentFrame < movie->frameCount);
                for (i = 0; i < 6; i++) {
                    movie->planes[i].active = 0;
                }
                lbl_803CC1A0 = 0;
                if (!lbl_803CC181) {
                    fn_800A6E24(movie->source, lbl_803CC174, lbl_803CC178);
                } else {
                    primeMovieBuffer();
                    lbl_803CC174 = lbl_803C7A00.block;
                }
                if (!startMovieBlock(movie, TRUE)) {
                    movie->flags = 4;
                    lbl_803CC170 = NULL;
                }
            } else {
                do {
                    updateMovieClock(movie);
                    if (lbl_803CC17C) {
                        goto exitThread;
                    }
                } while (movie->currentFrame < movie->frameCount);
                lbl_803CC170 = NULL;
                movie->flags = 4;
            }
            break;
        }
        movie->decoding = 0;
    }

exitThread:
    lbl_803CC17E = 0;
    return NULL;
}

s32 fn_800AF1A8(MovieDecoder* movie) {
    u32 size;
    u32 frameOffset;
    u32 count;
    s32 type;
    s32 mode;
    OSTime start;
    u8* next;

    switch (lbl_803CC180) {
    case 0:
        if (movie->videoPackets == movie->frameHeader.frames && movie->audioPackets == movie->frameHeader.samples) {
            movie->framePosition += movie->frameHeader.frames;
            movie->blockIndex++;
            if (movie->blockIndex < movie->blockCount) {
                if (movie->flags == 4) {
                    return 0;
                }
                if (*lbl_803CBAF8[lbl_803CC181] < sizeof(movie->frameHeader)) {
                    movie->framePosition -= movie->frameHeader.frames;
                    movie->blockIndex--;
                    return 2;
                }
                if (!fn_800AF9B4(&movie->frameHeader, sizeof(movie->frameHeader))) {
                    return 2;
                }
                if (movie->flags == 4) {
                    return 0;
                }
                movie->audioPackets = 0;
                movie->videoPackets = 0;
            } else {
                return 3;
            }
        }
        lbl_803CC180++;
        /* fall through */
    case 1:
        if (*lbl_803CBAF8[lbl_803CC181] < sizeof(movie->packet)) {
            return 1;
        }
        if (!fn_800AF9B4(&movie->packet, sizeof(movie->packet))) {
            return 2;
        }
        if (movie->flags == 4) {
            return 0;
        }
        lbl_803CC180++;
        /* fall through */
    case 2:
        size = movie->packet.size;
        type = movie->packet.type;
        mode = movie->packet.mode;
        if (*lbl_803CBAF8[lbl_803CC181] < size) {
            return 1;
        }
        switch (type) {
        case 1:
            if (movie->flags == 4) {
                return 0;
            }
            if (!fn_800AF9B4(movie->videoData, 4)) {
                return 2;
            }
            frameOffset = *(u32*)movie->videoData;
            if (movie->flags == 4) {
                return 0;
            }
            if (!fn_800AF9B4(movie->videoData, size - 4)) {
                return 2;
            }
            if (movie->flags == 4) {
                return 0;
            }
            for (;;) {
                start = OSGetTime();
                if (movie->flags == 4) {
                    return 0;
                }
                switch (fn_800AF5FC(movie, mode, frameOffset)) {
                case 0:
                    if (movie->flags == 4) {
                        return 0;
                    }
                    movie->decodeMicros += OSTicksToMicroseconds(OSGetTime() - start);
                    movie->timedFrames++;
                    break;
                case 1:
                    return 1;
                case 2:
                    continue;
                case 3:
                    break;
                }
                break;
            }
            movie->videoPackets++;
            break;
        case 0:
            if (movie->flags == 4) {
                return 0;
            }
            if (!fn_800AF9B4(movie->audioData, 4)) {
                return 2;
            }
            count = *(u32*)movie->audioData;
            if (movie->flags == 4) {
                return 0;
            }
            if (!fn_800AF9B4(movie->audioData, size - 4)) {
                return 2;
            }
            if (movie->flags == 4) {
                return 0;
            }
            next = movie->audioWrite + count * 4;
            do {
                if (next >= movie->audioEnd) {
                    next -= movie->audioEnd - movie->audioRead;
                }
            } while (movie->audioWrite < movie->audioRead && next >= movie->audioRead);
            if (movie->flags == 4) {
                return 0;
            }
            fn_800DFDD4(movie->audioData, (s16*)movie->audioWrite, movie->channels, mode, count, movie->audio);
            next = (u8*)movie->audio[movie->channels - 1].dst;
            if (movie->flags == 4) {
                return 0;
            }
            movie->audioWrite = next;
            movie->audioPackets++;
            break;
        default:
            return 2;
        }
        break;
    }
    lbl_803CC180 = 0;
    return 0;
}

static inline u32 moviePlaybackFrame(MovieDecoder* movie) {
    u32 frame;

    if (movie->mode & 1) {
        frame = movie->audioPosition ?
            movie->audioPosition * 1000000 / (movie->sampleRate * 4) / movie->frameInterval : 0;
    } else {
        frame = movie->elapsed ? OSTicksToMicroseconds(OSGetTime() - movie->elapsed) / movie->frameInterval : 0;
    }
    return frame;
}

s32 fn_800AF5FC(MovieDecoder* movie, s32 frameType, u32 frameOffset) {
    u32 average;
    u32 current;
    u32 margin;
    u8 i;
    u8 found;
    MovieSlot* spare;

    if (movie->timedFrames != 0) {
        average = movie->decodeMicros / movie->timedFrames / movie->frameInterval;
    } else {
        average = 0;
    }
    current = moviePlaybackFrame(movie);
    margin = current != 0 ? average + 1 : 0;
    switch (frameType) {
    case 0x10:
    case 0x20:
        found = 0;
        for (i = 2; i < 6; i++) {
            if (movie->planePtrs[i]->active != 1 || current > movie->planePtrs[i]->frame) {
                spare = movie->planePtrs[i];
                movie->planePtrs[i] = movie->planePtrs[0];
                movie->planePtrs[0] = movie->planePtrs[1];
                movie->planePtrs[1] = spare;
                found = 1;
                break;
            }
        }
        if (!found) {
            return 2;
        }
        movie->planePtrs[1]->active = 0;
        if (current + margin > frameOffset + movie->framePosition) {
            return 3;
        }
        if ((u32)frameType == 0x10) {
            HVQM4DecodeIpic(&movie->video, movie->videoData, movie->planePtrs[1]->data);
        } else {
            if (!movie->planePtrs[0]->active) {
                return 3;
            }
            HVQM4DecodePpic(&movie->video, movie->videoData, movie->planePtrs[1]->data, movie->planePtrs[0]->data);
        }
        movie->planePtrs[1]->frame = frameOffset + movie->framePosition;
        if (movie->flags == 4) {
            return 0;
        }
        movie->planePtrs[1]->active = 1;
        break;
    case 0x30:
        if (!movie->planePtrs[0]->active) {
            return 3;
        }
        if (!movie->planePtrs[1]->active) {
            return 3;
        }
        if (current + margin > frameOffset + movie->framePosition) {
            return 3;
        }
        for (i = 2; i < 6; i++) {
            if (movie->planePtrs[i]->active != 1 || current > movie->planePtrs[i]->frame) {
                movie->planePtrs[i]->active = 0;
                HVQM4DecodeBpic(&movie->video, movie->videoData, movie->planePtrs[i]->data,
                    movie->planePtrs[0]->data, movie->planePtrs[1]->data);
                movie->planePtrs[i]->frame = frameOffset + movie->framePosition;
                if (movie->flags == 4) {
                    return 0;
                }
                movie->planePtrs[i]->active = 1;
                return 0;
            }
        }
        return 2;
    default:
        return 1;
    }
    return 0;
}

BOOL fn_800AF9B4(void* destination, u32 bytes) {
    u32 size;
    u8* first;
    u8* second;
    u8* read;
    u8* write;
    u32 offset;
    s32 freeBytes;
    s32 remaining;
    BOOL enabled;

    if (lbl_803CC1A0 + bytes > lbl_803CC1A4) {
        return FALSE;
    }
    while (*lbl_803CBAF8[lbl_803CC181] < bytes) {
        if (!isMovieStreamReady() && lbl_803CC181) {
            fn_800AFD4C();
        } else if (!lbl_803CC181) {
            OSSleepThread(&g_Graphic.retraceQueue);
        }
        if (lbl_803CC17C) {
            return FALSE;
        }
        if (lbl_803CC170 != NULL && lbl_803CC170->flags == 4) {
            return FALSE;
        }
    }
    enabled = OSDisableInterrupts();
    offset = lbl_803CC1A0 & 31;
    read = *lbl_803CBAE8[lbl_803CC181];
    write = *lbl_803CBAF0[lbl_803CC181];
    if (read < write) {
        first = read + offset;
        size = write - first;
        second = NULL;
    } else {
        first = read + offset;
        second = lbl_803CC174;
        size = lbl_803CC174 + lbl_803CC178 - first;
    }
    OSRestoreInterrupts(enabled);
    if (bytes < size) {
        memcpy(destination, first, bytes);
    } else {
        memcpy(destination, first, size);
        memcpy((u8*)destination + size, second, bytes - size);
    }
    size = ((lbl_803CC1A0 + bytes) & ~31) - (lbl_803CC1A0 & ~31);
    if (size != 0) {
        if (lbl_803CC181) {
            consumeMovieBuffer(size);
        } else {
            fn_800A6D10(size);
        }
        if (lbl_803CC181) {
            freeBytes = lbl_803C7A00.size - lbl_803C7A00.available;
            remaining = lbl_803CC1AC - lbl_803C79D4.totalRead;
            if (freeBytes > 0) {
                if (remaining > freeBytes) {
                    fn_800B0008(freeBytes & ~31);
                } else if (lbl_803CC1AC > lbl_803C79D4.totalRead) {
                    fn_800B0008(remaining);
                }
            }
            if (lbl_803C79D4.totalWritten < lbl_803CC1AC) {
                fn_800B0134(size);
            }
        }
    }
    lbl_803CC1A0 += bytes;
    return TRUE;
}

/* Two vertex buffers for the frame quad (lbl_803CBB00), the audio buffers,
 * the projection, the decode and control threads, their message queue and
 * their stacks. fn_800ADC40 reaches them through MovieThreadWork. */
u8 lbl_802FC8A0[0x2000];
u8 lbl_802FB8A0[0x1000] ATTRIBUTE_ALIGN(32);
OSMessageQueue movieMessageQueue;
OSMessage lbl_802FB850[8];
OSThread lbl_802FB538;
OSThread lbl_802FB220;
Mtx44 lbl_802FB1E0;
u8 lbl_802F93E0[2][0xF00] ATTRIBUTE_ALIGN(32);
s16 lbl_802F93C0[12] ATTRIBUTE_ALIGN(32);
s16 lbl_802F93A0[12] ATTRIBUTE_ALIGN(32);
