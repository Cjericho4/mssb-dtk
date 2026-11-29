#include "Unknown/gap_800A6870.h"

// .text:0x800A6870 size:0x20
s32 fn_800A6870(u8 flag, s32 value) {
    s32 old;

    lbl_803C6CF8.unk6D8 = flag;
    old = lbl_803C6CF8.unk6D0;
    if (flag) {
        lbl_803C6CF8.unk6D0 = value;
    }
    return old;
}

// .text:0x800A6890 size:0x44
void fn_800A6890(u32 request) {
    if (lbl_803C6CF8.running == 0) lbl_803C6CF8.state = 3;
    else OSSignalSemaphore(&lbl_803C6CF8.semaphore);
}

// .text:0x800A68D4 size:0x2C
void fn_800A68D4(u32 request) {
    OSResumeThread(&lbl_803C6CF8.thread);
}

// .text:0x800A6900 size:0x380
s32 DVDGetDriveStatus(void);
s32 DVDGetCommandBlockStatus(Gap800A6870CommandBlock* block);
s32 DVDCancel(Gap800A6870CommandBlock* block);
void DCInvalidateRange(void* address, u32 bytes);
void SetReadParameters(Gap800A6870Source* source, void* memory, void* output, BOOL segments);
void OSReport(const char* message, ...);
extern const char lbl_800E7730[];

static inline void postLoaderARAMRead(Gap800A6870Load* load) {
    DCInvalidateRange((void*)load->readCursor, load->pending);
    ARQPostRequest(&lbl_803C6CF8.requests[load->requestIndex], 2000, 1, 0, load->aramCursor,
                   load->readCursor, (load->pending + 31) & ~31, fn_800A68D4);
    load->requestIndex = (load->requestIndex + 1) % 4;
    load->aramCursor += (load->pending + 31) & ~31;
}

void* fn_800A6900(void* param) {
    Gap800A6870SleepQueue* waiters = &lbl_803C7420.waiters;
    Gap800A6870Load* load = &lbl_803C6CF8;
    Gap800A6870Decompressor* decoder = &gDataDecompressorValues;
    Gap800A6870Thread* reader = &load->thread;
    u8* stack = lbl_802EAF80.stacks[1];
    s8 commandStatus;
    for (;;) {
        OSSleepThread(waiters);
        load->unk722 = DVDGetDriveStatus();
        load->unk_0x6CC->callback[1 + load->unk722]();
        if (load->unk6D8 && load->state == 2 && load->timeout != 0) {
            switch ((s32)(u8)load->unk722) {
            case 0: load->timeout--; break;
            default: load->timeout = load->unk6D0; break;
            }
        }
        switch ((s32)load->state) {
        case 0:
        case 4:
            break;
        case 1:
            commandStatus = DVDGetCommandBlockStatus(load->block);
            if (!((commandStatus == 0) | (commandStatus == 10))) break;
            load->readOffset = 0;
            load->readCursor = load->start;
            load->running = load->fileSize;
            if (load->unk6D8) load->timeout = load->unk6D0;
            DVDFastOpen(load->entryNumber, (Gap800A6870DVDFile*)load->block);
            if (load->state3 == 0) {
                SetReadParameters(load->source, load->memory, (void*)load->end, 1);
            } else if (load->state3 == 3) {
                SetReadParameters(load->source, load->memory, (void*)load->end, 2);
                load->aramCursor = load->aramStart;
            }
            load->pending = load->running >= 0x8000 ? 0x8000 : load->running;
            if (load->state3 == 3) {
                postLoaderARAMRead(load);
            } else {
                DVDReadAsyncPrio(load->block, (void*)load->start, load->pending, load->fileOffset, fn_800A7A80, 2);
            }
            load->state = 2;
            break;
        case 2:
            if (load->state3 != 0 && load->state3 != 3) break;
            if (!decoder->active) {
                DCFlushRangeNoSync((void*)load->end, decoder->outputSize);
                if (load->memory != NULL) {
                    fn_800ACF14(load->memory);
                    load->memory = NULL;
                }
                load->stateWord = 1;
            } else if (decoder->error != 0 || (load->unk6D8 && load->timeout == 0)) {
                DVDCancel(load->block);
                OSCancelThread(&gDataDecompressorValues.thread);
                StartThreadForReadingFromDisk();
                OSCancelThread(reader);
                OSCreateThread(reader, fn_800A77A0, NULL, stack, 0x1000, 8, 1);
                OSResumeThread(reader);
                load->state = 1;
                OSReport(lbl_800E7730, load->entryNumber, load->source->offset, decoder->error);
            }
            break;
        case 3:
            load->stateWord = 1;
            if (load->memory != NULL) {
                fn_800ACF14(load->memory);
                load->memory = NULL;
            }
            break;
        }
    }
}

// .text:0x800A6C80 size:0x90
typedef void (*CancelCallback)(s32 result, Gap800A6870CommandBlock* block);
static inline CancelCallback cancelCallback(u8 state) {
    if (state == 0 || state == 3) return fn_800A75EC;
    return fn_800A7670;
}
void fn_800A6C80(void) {
    lbl_803C6CF8.stateBytes[0] = 0;
    lbl_803C6CF8.unk722 = 0;
    if ((s32)lbl_803C6CF8.stateBytes[1] != 1) {
        DVDCancelAsync(lbl_803C6CF8.block, cancelCallback(lbl_803C6CF8.state3));
        ARQRemoveOwnerRequest(2000);
    }
    lbl_803C6CF8.running = 0;
    lbl_803C6CF8.unk710 = 0;
}

// .text:0x800A6D10 size:0x114
#define GAP800A6870_READ_CHUNK 0x4000
/* Requests the next disc read into the ring: up to one chunk, limited by the free space before
   the read cursor (or the end of the buffer) and by the bytes left in the file. */
static inline void loadNextChunk(void) {
    s32 length;
    s32 room;

    if (lbl_803C6CF8.writeCursor >= lbl_803C6CF8.readCursor) {
        room = lbl_803C6CF8.end - lbl_803C6CF8.writeCursor;
    } else {
        room = lbl_803C6CF8.readCursor - lbl_803C6CF8.writeCursor;
    }
    if (room > lbl_803C6CF8.running) {
        room = lbl_803C6CF8.running;
    }
    length = (room < GAP800A6870_READ_CHUNK) ? room : GAP800A6870_READ_CHUNK;
    if (length != 0) {
        DVDReadAsyncPrio(lbl_803C6CF8.block, (void*)lbl_803C6CF8.writeCursor, length,
                         lbl_803C6CF8.fileOffset + lbl_803C6CF8.readOffset, fn_800A6F94, 2);
    }
}

// Consumes `count` loaded bytes from the loader's ring and, if reading had stalled on a full
// ring, restarts it (state 4).
void fn_800A6D10(u32 count) {
    BOOL enabled = OSDisableInterrupts();

    lbl_803C6CF8.readCursor += count;
    if (lbl_803C6CF8.readCursor >= lbl_803C6CF8.end) {
        lbl_803C6CF8.readCursor -= lbl_803C6CF8.size;
    }
    lbl_803C6CF8.unk710 -= count;
    if (lbl_803C6CF8.unk723 != 0) {
        lbl_803C6CF8.state = 4;
        lbl_803C6CF8.unk723 = 0;
        loadNextChunk();
    }
    OSRestoreInterrupts(enabled);
}

// .text:0x800A6E24 size:0x170
// Starts streaming `source` into the ring buffer at `buffer` (`size` bytes): cancels a load in
// progress, resets the ring, opens the file and requests the first chunk (state 4).
void fn_800A6E24(Gap800A6870Source* source, u32 buffer, s32 size) {
    lbl_803C6CF8.stateBytes[0] = 0;
    lbl_803C6CF8.unk722 = 0;
    if ((s32)lbl_803C6CF8.stateBytes[1] != 1) {
        DVDCancelAsync(lbl_803C6CF8.block, cancelCallback(lbl_803C6CF8.state3));
        ARQRemoveOwnerRequest(2000);
    }
    lbl_803C6CF8.source = source;
    lbl_803C6CF8.readOffset = 0;
    lbl_803C6CF8.fileOffset = source->offset;
    lbl_803C6CF8.fileSize = (source->size + 0x1F) & ~0x1F;
    lbl_803C6CF8.running = lbl_803C6CF8.fileSize;
    lbl_803C6CF8.writeCursor = buffer;
    lbl_803C6CF8.readCursor = buffer;
    lbl_803C6CF8.start = buffer;
    lbl_803C6CF8.unk710 = 0;
    lbl_803C6CF8.unk723 = 0;
    lbl_803C6CF8.size = size;
    lbl_803C6CF8.end = buffer + size;
    while ((s32)lbl_803C6CF8.stateBytes[1] != 1) {
    }
    DVDFastOpen(lbl_803C6CF8.entryNumber, (Gap800A6870DVDFile*)lbl_803C6CF8.block);
    lbl_803C6CF8.stateWord = 0x400;
    loadNextChunk();
}

// .text:0x800A6F94 size:0x148
// DVD read callback of the loader: accounts for the bytes read (wrapping the write cursor), then
// stalls if the ring is full, finishes at the end of the file or requests the next chunk. A
// cancelled read (-3) closes the file.
void fn_800A6F94(s32 result, struct Gap800A6870CommandBlock* block) {
    if (result > 0) {
        lbl_803C6CF8.unk710 += result;
        lbl_803C6CF8.readOffset += result;
        lbl_803C6CF8.writeCursor += result;
        lbl_803C6CF8.running -= result;
        if (lbl_803C6CF8.writeCursor == lbl_803C6CF8.end) {
            lbl_803C6CF8.writeCursor = lbl_803C6CF8.start;
        }
        if (lbl_803C6CF8.unk710 == lbl_803C6CF8.size) {
            lbl_803C6CF8.unk723 = 1;
            lbl_803C6CF8.state = 0;
        } else if (lbl_803C6CF8.readOffset == lbl_803C6CF8.fileSize) {
            lbl_803C6CF8.stateWord = 1;
        } else {
            loadNextChunk();
        }
    } else if (result == -3) {
        lbl_803C6CF8.state = 0;
        DVDClose((Gap800A6870StreamFile*)block); /* the command block heads the DVD file info */
    }
}

// .text:0x800A70DC size:0x430
void ARAMTransfer(void) {
    return;
}

// .text:0x800A750C size:0x38
/* FAKEMATCH: fn_800A8E30 calls these two instead of inlining them. */
#pragma dont_inline on
BOOL fn_800A750C(s32 unused, Gap800A6870DVDFile* file) {
    return DVDFastOpen(lbl_803C6CF8.entryNumber, file) != 0;
}

// .text:0x800A7544 size:0x24
s32 ConvertPathToEntryNum(Gap800A6870File* file) {
    return DVDConvertPathToEntrynum(file->path);
}
#pragma dont_inline off

// .text:0x800A7568 size:0x84
void fn_800A7568(void) {
    void (*callback)(s32 result, struct Gap800A6870CommandBlock* block);
    lbl_803C6CF8.stateBytes[0] = 0;
    lbl_803C6CF8.unk722 = 0;
    switch (lbl_803C6CF8.stateBytes[1]) {
    case 1:
        break;
    default:
        if (lbl_803C6CF8.state3 == 0 || lbl_803C6CF8.state3 == 3) {
            callback = fn_800A75EC;
        } else {
            callback = fn_800A7670;
        }
        DVDCancelAsync(lbl_803C6CF8.block, callback);
        ARQRemoveOwnerRequest(2000);
        break;
    }
}

// .text:0x800A75EC size:0x84
void fn_800A75EC(s32 result, struct Gap800A6870CommandBlock* block) {
    Gap800A6870Decompressor* dec;
    Gap800A6870Load* load;
    OSCancelThread(&gDataDecompressorValues.thread);
    StartThreadForReadingFromDisk();
    dec = &gDataDecompressorValues;
    lbl_803C6CF8.stateWord = 1;
    if (dec->buffer != NULL) {
        fn_800ACF14(dec->buffer);
        dec->buffer = NULL;
    }
    load = &lbl_803C6CF8;
    if (load->memory != NULL) {
        fn_800ACF14(load->memory);
        load->memory = NULL;
    }
}

// .text:0x800A7670 size:0x4C
void fn_800A7670(s32 result, struct Gap800A6870CommandBlock* block) {
    Gap800A6870Load* load = &lbl_803C6CF8;
    load->stateWord = 1;
    if (load->memory != NULL) {
        fn_800ACF14(load->memory);
        load->memory = NULL;
    }
}

// .text:0x800A76BC size:0xE4
// Sets up the disc loader: initialises the DVD library, resets the loader state and starts its
// two threads (fn_800A6900 at priority 14, fn_800A77A0 at priority 8).
void fn_800A76BC(void) {
    /* Non-matching: the target keeps the address of lbl_802EAF80 in r31 from the prologue and
       reaches the stacks and the file info from it (addi r6, r31, 0x1000; addi r6, r6, 0x1000),
       the signature of file-static objects defined in this unit. As an extern struct the
       offsets fold into the address load; a local pointer is propagated away. Needs the unit's
       .bss split so the stacks and file info can be defined here. */
    DVDInit();
    lbl_803C6CF8.stateWord = 1;
    gDataDecompressorValues.buffer = NULL;
    lbl_803C6CF8.memory = NULL;
    lbl_803C6CF8.block = &lbl_802EAF80.file;
    lbl_803C6CF8.unk_0x6CC = &lbl_8010F420;
    OSCreateThread(&lbl_803C6CF8.loadThread, fn_800A6900, NULL,
                   lbl_802EAF80.stacks[1] + sizeof(lbl_802EAF80.stacks[1]),
                   sizeof(lbl_802EAF80.stacks[1]), 14, 1);
    OSResumeThread(&lbl_803C6CF8.loadThread);
    OSCreateThread(&lbl_803C6CF8.thread, fn_800A77A0, NULL,
                   lbl_802EAF80.stacks[0] + sizeof(lbl_802EAF80.stacks[0]),
                   sizeof(lbl_802EAF80.stacks[0]), 8, 1);
    OSResumeThread(&lbl_803C6CF8.thread);
    lbl_803C6CF8.unk6D8 = 0;
}

// .text:0x800A77A0 size:0x2E0
void* fn_800A77A0(void* param) {
    return NULL;
}

// .text:0x800A7A80 size:0x54
void fn_800A7A80(s32 result, Gap800A6870CommandBlock* block) {
    if (result == -3) {
        lbl_803C6CF8.running = 0;
        lbl_803C6CF8.pending = 0;
    } else if (result != -1) {
        OSResumeThread(&lbl_803C6CF8.thread);
    }
}

// .text:0x800A7AD4 size:0x4
void fn_800A7AD4(void) {
    return;
}

// .text:0x800A7AD8 size:0xD4
// Builds the 8x8-cell font: fills the cell origin table (17 columns by 7 rows, written
// backwards), flushes it, and sets up the 128x128 CI4 texture with its 16-colour palette.
void fn_800A7AD8(void) {
    /* Non-matching: the end pointer is formed in one addi (target: `addi r3, r31, 0` then
       `addi r3, r3, 0xEE`), which also shifts two instructions. */
    Gap800A6870Font* font = &lbl_802ECFC0;
    u8* cell = font->cells + sizeof(font->cells);
    s32 x;
    s32 y;

    y = 0x38;
    do {
        x = 0x88;
        y -= 8;
        do {
            x -= 8;
            cell[-2] = x;
            cell[-1] = y;
            cell -= 2;
        } while (x > 0);
    } while (y > 0);
    DCFlushRangeNoSync(cell, 0x100);
    GXInitTlutObj(&font->tlut, lbl_80110060, 2, 16);
    GXInitTexObjCI(&font->texture, lbl_8010F460, 128, 128, 8, 0, 0, 0, 0);
    GXInitTexObjLOD(&font->texture, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
}

// .text:0x800A7BAC size:0x5C
void fn_800A7BAC(u8 flag) {
    if (flag) {
        lbl_803C7420.unk397 = 2;
    } else {
        lbl_803C7420.unk397 = 0;
    }
    PPCSync();
    OSWakeupThread(&lbl_803C7420.queue380);
}

// .text:0x800A7C08 size:0x144
// Draw thread: each time it is woken it takes over GX, sets the viewport for the render mode
// (jittered by field when field rendering) and runs the callbacks of the current pass, then
// signals drawDone. Never returns.
void fn_800A7C08(void) {
    GXRenderModeObj* mode;
    Gap800A6870DrawNode* node;
    u32 link;

    lbl_803C7420.unk397 = 0;
    for (;;) {
        OSSleepThread(&lbl_803C7420.queue380);
        GXSetCurrentGXThread();
        mode = lbl_803C7420.renderMode;
        lbl_803C7420.paused = 1;
        if (mode->field_rendering) {
            GXSetViewportJitter(0.0f, 0.0f, mode->fbWidth, mode->efbHeight, 0.0f, 1.0f, VIGetNextField());
        } else {
            GXSetViewport(0.0f, 0.0f, mode->fbWidth, mode->efbHeight, 0.0f, 1.0f);
        }
        GXInvalidateVtxCache();
        node = (Gap800A6870DrawNode*)lbl_803C7420.heads;
        for (;;) {
            link = node->link;
            if (link == 0) {
                break;
            }
            if (!(link & 1) && (link & 2) == lbl_803C7420.unk397 && node->callback != NULL) {
                node->callback(node);
            }
            node = (Gap800A6870DrawNode*)(link & ~3);
        }
        lbl_803C7420.paused = 0;
        OSSignalSemaphore(&lbl_803C7420.drawDone);
    }
}

// .text:0x800A7D4C size:0x30
void fn_800A7D4C(s32 index, Gap800A6870PoolNode* node) {
    node->pointer = lbl_803C7420.heads[index] >> 2;
    lbl_803C7420.heads[index] = (u32)node | 1;
}

// .text:0x800A7D7C size:0x34
void fn_800A7D7C(Gap800A6870PoolNode* nodes, u32 count) {
    lbl_803C7420.heads = (u32*)nodes;
    count--;
    do {
        nodes->next = (u32)&nodes[1] | 1;
        nodes++;
    } while (--count != 0);
    nodes->next = 0;
}

// .text:0x800A7DB0 size:0x50
void fn_800A7DB0(void) {
    OSSleepThread(&lbl_803C7420.waiters);
    GXSetColorUpdate(1);
    VIFlush();
    GXDrawDone();
    GXCopyDisp(lbl_803C7420.framebuffer, 1);
}

static inline void configureDisplayCopy(GXRenderModeObj* mode) {
    VIConfigure(mode);
    VIFlush();
    VIWaitForRetrace();
    VIWaitForRetrace();
    GXSetPixelFmt(0, 0);
    GXSetDispCopySrc(0, 0, lbl_803C7420.renderMode->fbWidth, lbl_803C7420.renderMode->efbHeight);
    GXSetDispCopyDst(lbl_803C7420.renderMode->fbWidth, lbl_803C7420.renderMode->xfbHeight);
    GXSetDispCopyYScale((f32)lbl_803C7420.renderMode->xfbHeight / (f32)lbl_803C7420.renderMode->efbHeight);
    GXSetScissor(0, 0, lbl_803C7420.renderMode->fbWidth, lbl_803C7420.renderMode->efbHeight);
    GXSetCopyFilter(lbl_803C7420.renderMode->aa, lbl_803C7420.renderMode->sample_pattern, 1,
                    lbl_803C7420.renderMode->vfilter);
}

// .text:0x800A7E00 size:0x110
// Sets the video mode: NTSC 480 interlaced with 16 lines of vertical overscan trimmed, then the
// GX copy source/destination, Y scale, scissor and copy filter that go with it.
void fn_800A7E00(void) {
    GXAdjustForOverscan(&GXNtsc480Int, &lbl_803C7420.renderModeObj, 0, 16);
    lbl_803C7420.renderMode = &lbl_803C7420.renderModeObj;
    configureDisplayCopy(&lbl_803C7420.renderModeObj);
}

// .text:0x800A7F10 size:0x1D8
void fn_800A7F10(BOOL resetMode) {
    if (resetMode) {
        fn_800A7E00();
    } else {
        configureDisplayCopy(lbl_803C7420.renderMode);
    }
}

// .text:0x800A80E8 size:0x3DC
// Starts the draw thread, picks the render mode (`mode`, or the TV format's default trimmed by
// `overscan` lines), carves the framebuffer, the GX FIFO (`fifoSize` bytes) and the heap out of
// the arena, and sets up VI and GX for the first frame.
void initRenderMode(GXRenderModeObj* mode, u32 fifoSize, u32 overscan) {
    u8* arenaLo;
    u8* arenaHi;
    u8* memory;
    u32 size;
    GXColor clearColor;

    lbl_803C7420.period = 0;
    lbl_803C7420.counter = 0;
    OSCreateThread(&lbl_803C7420.drawThread, (void* (*)(void*))fn_800A7C08, NULL, lbl_802ED140 + sizeof(lbl_802ED140),
                   sizeof(lbl_802ED140), 12, 1);
    OSInitThreadQueue(&lbl_803C7420.queue380);
    OSInitSemaphore(&lbl_803C7420.drawDone, 0);
    OSResumeThread(&lbl_803C7420.drawThread);
    OSInitThreadQueue(&lbl_803C7420.waiters);
    VIInit();
    if (mode != NULL) {
        lbl_803C7420.renderMode = mode;
    } else {
        switch (VIGetTvFormat()) {
            case 0:
                lbl_803C7420.renderMode = &GXNtsc480IntDf;
                break;
            case 1:
                lbl_803C7420.renderMode = &GXPal528IntDf;
                break;
            case 2:
                lbl_803C7420.renderMode = &GXMpal480IntDf;
                break;
            default:
                OSPanic(lbl_800E77C8, 0x60, lbl_800E77D4);
                break;
        }
        GXAdjustForOverscan(lbl_803C7420.renderMode, &lbl_803C7420.renderModeObj, 0, (u16)overscan);
        lbl_803C7420.renderMode = &lbl_803C7420.renderModeObj;
    }
    arenaLo = OSGetArenaLo();
    arenaHi = OSGetArenaHi();
    size = (u16)((lbl_803C7420.renderMode->fbWidth + 15) & ~15) * lbl_803C7420.renderMode->xfbHeight * 2;
    lbl_803C7420.framebuffer = (u8*)(((u32)arenaLo + 0x1F) & ~0x1F);
    memory = (u8*)(((u32)lbl_803C7420.framebuffer + size + 0x1F) & ~0x1F);
    lbl_803C7420.fifoBase = memory;
    lbl_803C7420.fifo = GXInit(memory, fifoSize);
    memory += fifoSize;
    fn_800AD054((s32)memory, (s32)arenaHi);
    lbl_803C7420.heapStart = memory;
    lbl_803C7420.heapEnd = arenaHi;
    lbl_803C7420.heapSize = (arenaHi - memory + 0x1F) & ~0x1F;
    OSSetArenaLo(arenaHi);
    VIConfigure(lbl_803C7420.renderMode);
    VISetPreRetraceCallback((void (*)(u32))fn_800A84C4);
    if (lbl_803C7420.renderMode->aa) {
        GXSetPixelFmt(2, 0);
    } else {
        GXSetPixelFmt(0, 0);
    }
    GXSetDispCopySrc(0, 0, lbl_803C7420.renderMode->fbWidth, lbl_803C7420.renderMode->efbHeight);
    GXSetDispCopyDst(lbl_803C7420.renderMode->fbWidth, lbl_803C7420.renderMode->xfbHeight);
    GXSetDispCopyYScale((f32)lbl_803C7420.renderMode->xfbHeight / (f32)lbl_803C7420.renderMode->efbHeight);
    GXSetCopyFilter(lbl_803C7420.renderMode->aa, lbl_803C7420.renderMode->sample_pattern, 1,
                    lbl_803C7420.renderMode->vfilter);
    GXSetDispCopyGamma(0);
    GXCopyDisp(lbl_803C7420.framebuffer, 1);
    VISetNextFrameBuffer(lbl_803C7420.framebuffer);
    VIFlush();
    VIWaitForRetrace();
    if (lbl_803C7420.renderMode->viTVmode & 1) {
        VIWaitForRetrace();
    }
    GXSetScissorBoxOffset(0, 0);
    GXSetScissor(0, 0, lbl_803C7420.renderMode->fbWidth, lbl_803C7420.renderMode->efbHeight);
    GXSetViewport(0.0f, 0.0f, (f32)lbl_803C7420.renderMode->fbWidth, (f32)lbl_803C7420.renderMode->xfbHeight, 0.0f,
                  1.0f);
    clearColor = lbl_803CBAD0;
    GXSetCopyClear(clearColor, 0xFFFFFF);
    GXSetBlendMode(1, 4, 5, 0);
    VISetBlack(0);
}

// .text:0x800A84C4 size:0x54
void fn_800A84C4(void) {
    if (lbl_803C7420.paused == 0) {
        if ((s8)--lbl_803C7420.counter < 0) {
            lbl_803C7420.counter = lbl_803C7420.period;
            OSWakeupThread(&lbl_803C7420.waiters);
        }
    }
}

// .text:0x800A8518 size:0x19C
/* Music stream command: 1, 2 and 3 call fn_800A88D8 with 1, 2 and 0; 4 and 5 step to the next
   / previous queued stream (cancelling the disc stream first when one is playing, which
   finishes in fn_800A9034 / fn_800A8FDC). Returns 0 while the player is busy (state 3), else 1;
   with nothing queued it does nothing. */
static inline s32 streamCommand(s32 command) {
    Gap800A6870Stream* current = lbl_803CC154;
    Gap800A6870Stream* stream;
    BOOL enabled;

    if (current != NULL) {
        if (lbl_803CC148 == 3) {
            return 0;
        }
        switch (command) {
        case 1:
            fn_800A88D8(1);
            break;
        case 2:
            fn_800A88D8(2);
            break;
        case 3:
            fn_800A88D8(0);
            break;
        case 4:
            if (lbl_803CC148 != 3 && current != NULL) {
                lbl_803CC144 = lbl_803CC148;
                lbl_803CC148 = 3;
                if (lbl_803CC144 == 1) {
                    AISetStreamVolLeft(0);
                    AISetStreamVolRight(0);
                    DVDCancelStreamAsync(&lbl_802EF170, fn_800A9034);
                } else {
                    enabled = OSDisableInterrupts();
                    stream = lbl_803CC154;
                    if (stream != NULL && stream->next != NULL) {
                        lbl_803CC154 = stream->next;
                    }
                    OSRestoreInterrupts(enabled);
                    lbl_803CC148 = lbl_803CC144;
                }
            }
            break;
        case 5:
            if (lbl_803CC148 != 3 && current != NULL) {
                lbl_803CC144 = lbl_803CC148;
                lbl_803CC148 = 3;
                if (lbl_803CC144 == 1) {
                    AISetStreamVolLeft(0);
                    AISetStreamVolRight(0);
                    DVDCancelStreamAsync(&lbl_802EF140, fn_800A8FDC);
                } else {
                    enabled = OSDisableInterrupts();
                    stream = lbl_803CC154;
                    if (stream != NULL && stream->previous != NULL) {
                        lbl_803CC154 = stream->previous;
                    }
                    OSRestoreInterrupts(enabled);
                    lbl_803CC148 = lbl_803CC144;
                }
            }
            break;
        }
    }
    return 1;
}

// Sends one music stream command; returns 0 while the player is busy, else 1.
s32 fn_800A8518(s32 command) {
    return streamCommand(command);
}

// .text:0x800A86B4 size:0x1B0
// Sends a music stream command, retrying while the player is busy.
void fn_800A86B4(s32 command) {
    while (!streamCommand(command)) {
    }
}

// .text:0x800A8864 size:0x14
u16 fn_800A8864(void) {
    return (lbl_803CC135 << 8) | lbl_803CC134;
}

// .text:0x800A8878 size:0x48
void fn_800A8878(u8 left, u8 right) {
    lbl_803CC135 = left;
    lbl_803CC134 = right;
    if ((u32)lbl_803CC148 == 1) {
        AISetStreamVolLeft(left);
        AISetStreamVolRight(right);
    }
}

// .text:0x800A88C0 size:0x8
Gap800A6870Stream* fn_800A88C0(void) {
    return lbl_803CC154;
}

// .text:0x800A88C8 size:0x8
s32 fn_800A88C8(void) {
    return lbl_803CC148;
}

// .text:0x800A88D0 size:0x8
s32 fn_800A88D0(void) {
    return lbl_803CC140;
}

// .text:0x800A88D8 size:0x1D8
// Moves the music stream player to `state`: 0 stop (cancels the disc stream), 1 play (resumes
// from pause, or prepares the current stream), 2 pause, 4 prepare from idle. Nothing happens
// when it is already there or busy (state 3).
#pragma dont_inline on
void fn_800A88D8(s32 state) {
    Gap800A6870Stream* stream;

    if (lbl_803CC148 == state || lbl_803CC148 == 3) {
        return;
    }
    switch (state) {
    case 0:
        if (lbl_803CC154 != NULL) {
            lbl_803CC148 = 3;
            AISetStreamVolLeft(0);
            AISetStreamVolRight(0);
            DVDCancelStreamAsync(&lbl_802EF1A0, fn_800A908C);
        }
        break;
    case 1:
        if (lbl_803CC148 == 2) {
            AISetStreamVolLeft(lbl_803CC135);
            AISetStreamVolRight(lbl_803CC134);
            AIResetStreamSampleCount();
            AISetStreamTrigger(lbl_803CC138);
            AISetStreamPlayState(1);
            lbl_803CC148 = 1;
            stream = lbl_803CC154;
            /* FAKEMATCH: the retail code tests the stream twice (an inlined notify helper inside
               the caller's own guard; a real inline is not expanded under dont_inline). */
            if (stream != NULL) {
                if (stream != NULL && stream->callback != NULL && (stream->flags & 1)) {
                    stream->callback(stream->flags & 1);
                }
            }
        } else if (lbl_803CC154 != NULL) {
            lbl_803CC148 = 3;
            DVDPrepareStreamAsync(&lbl_803CC154->file, 0, 0, fn_800A9424);
        } else {
            lbl_803CC148 = 1;
        }
        lbl_803CC12C = 0;
        break;
    case 4:
        if (lbl_803CC148 == 0) {
            if (lbl_803CC154 != NULL) {
                lbl_803CC148 = 3;
                DVDPrepareStreamAsync(&lbl_803CC154->file, 0, 0, fn_800A93AC);
            }
            lbl_803CC12C = 0;
        }
        break;
    case 2:
        AISetStreamPlayState(0);
        if (lbl_803CC148 == 1) {
            lbl_803CC148 = 2;
        }
        stream = lbl_803CC154;
        if (stream != NULL && stream->callback != NULL && (stream->flags & 4)) {
            stream->callback(stream->flags & 4);
        }
        break;
    }
}

#pragma dont_inline reset

// .text:0x800A8AB0 size:0x8
void fn_800A8AB0(s32 value) {
    lbl_803CC140 = value;
}

// .text:0x800A8AB8 size:0xC0
/* Stops stream playback, closes every queued stream file, empties the queue and runs the
   pending stop callback (fn_800A90E4's body). */
static inline void closeAllStreams(void) {
    Gap800A6870Stream* stream;

    AISetStreamPlayState(0);
    for (stream = lbl_803CC150; stream != NULL; stream = stream->next) {
        DVDClose(&stream->file);
    }
    lbl_803CC150 = NULL;
    lbl_803CC14C = NULL;
    lbl_803CC154 = NULL;
    lbl_803CC148 = 0;
    if (lbl_803CC128 != NULL) {
        lbl_803CC128();
        lbl_803CC128 = NULL;
    }
    lbl_803CC148 = 0;
    lbl_803CC130 = 0;
}

// Stops the music stream and calls `callback` when done: if a stream is playing (state 1) the
// disc stream is cancelled first and fn_800A90E4 finishes the job, otherwise it is done here.
void fn_800A8AB8(void (*callback)(void)) {
    u32 state;

    if (lbl_803CC148 == 3) {
        return;
    }
    state = lbl_803CC148;
    lbl_803CC128 = callback;
    lbl_803CC148 = 3;
    if (state == 1) {
        DVDCancelStreamAsync(&lbl_802EF1D0, fn_800A90E4);
        return;
    }
    closeAllStreams();
}

// .text:0x800A8B78 size:0x144
// Closes a queued stream and unlinks it from the stream list (head lbl_803CC150, tail
// lbl_803CC14C; the tail's next points back at the head while looping is on). Returns 2 without
// doing anything if it is the stream being played, else 0.
s32 fn_800A8B78(Gap800A6870Stream* stream) {
    BOOL enabled;

    if (stream == lbl_803CC154) {
        return 2;
    }
    enabled = OSDisableInterrupts();
    DVDClose(&stream->file);
    if (stream == lbl_803CC150 && stream == lbl_803CC14C) {
        lbl_803CC150 = NULL;
        lbl_803CC14C = NULL;
        OSRestoreInterrupts(enabled);
        return 0;
    }
    if (stream == lbl_803CC150) {
        lbl_803CC150 = stream->next;
        lbl_803CC150->previous = NULL;
        if ((u32)lbl_803CC140 == 1) {
            lbl_803CC14C->next = lbl_803CC150;
        }
        OSRestoreInterrupts(enabled);
        return 0;
    }
    if (stream == lbl_803CC14C) {
        lbl_803CC14C = stream->previous;
        lbl_803CC14C->next = NULL;
        if ((u32)lbl_803CC140 == 1) {
            lbl_803CC14C->next = lbl_803CC150;
        }
        OSRestoreInterrupts(enabled);
        return 0;
    }
    if (stream->previous != NULL && stream->next != NULL) {
        stream->previous->next = stream->next;
        stream->next->previous = stream->previous;
    }
    OSRestoreInterrupts(enabled);
    return 0;
}

// .text:0x800A8CBC size:0x174
// fn_800A8E30 with a guard: when bit 0 of `checkQueued` is set and `stream` is already on the
// stream list it returns 0x100 instead of queueing it twice. Otherwise opens the stream file
// and appends it to the list (1 if the file cannot be opened, else 0).
s32 LoadFile(Gap800A6870File* name, Gap800A6870Stream* stream, u32 flags, void (*callback)(u32 flags),
             u32 checkQueued) {
    Gap800A6870Stream* queued;
    s32 entryNumber;
    BOOL start;
    BOOL enabled;

    if ((checkQueued & 1) && lbl_803CC150 != NULL) {
        for (queued = lbl_803CC150; queued != NULL; queued = queued->next) {
            if (queued == stream) {
                return 0x100;
            }
        }
    }
    start = FALSE;
    entryNumber = lbl_803C6CF8.entryNumber;
    lbl_803C6CF8.entryNumber = ConvertPathToEntryNum(name);
    if (!fn_800A750C((s32)name, (Gap800A6870DVDFile*)&stream->file)) {
        return 1;
    }
    lbl_803C6CF8.entryNumber = entryNumber;
    enabled = OSDisableInterrupts();
    stream->name = name;
    stream->flags = flags;
    stream->callback = callback;
    if (lbl_803CC150 == NULL) {
        lbl_803CC150 = stream;
        lbl_803CC14C = stream;
        stream->previous = NULL;
        stream->next = NULL;
        if (lbl_803CC148 == 1) {
            start = TRUE;
        }
    } else {
        lbl_803CC14C->next = stream;
        stream->previous = lbl_803CC14C;
        lbl_803CC154 = stream;
        stream->next = NULL;
    }
    if (lbl_803CC154 == NULL) {
        lbl_803CC154 = stream;
    }
    OSRestoreInterrupts(enabled);
    if (stream != NULL && stream->callback != NULL && (stream->flags & 8)) {
        stream->callback(stream->flags & 8);
    }
    if (start) {
        lbl_803CC148 = 3;
        DVDPrepareStreamAsync(&lbl_803CC154->file, 0, 0, fn_800A9424);
    }
    return 0;
}

// .text:0x800A8E30 size:0x138
// Opens the stream file `name` into `stream` and appends it to the stream list; if nothing was
// queued and the player is idle (state 1) it starts preparing it. The callback is told at once
// when flag 8 is set. Returns 1 if the file cannot be opened, else 0.
s32 fn_800A8E30(Gap800A6870File* name, Gap800A6870Stream* stream, u32 flags, void (*callback)(u32 flags)) {
    BOOL start = FALSE;
    s32 entryNumber = lbl_803C6CF8.entryNumber;
    BOOL enabled;

    lbl_803C6CF8.entryNumber = ConvertPathToEntryNum(name);
    if (!fn_800A750C((s32)name, (Gap800A6870DVDFile*)&stream->file)) {
        return 1;
    }
    lbl_803C6CF8.entryNumber = entryNumber;
    enabled = OSDisableInterrupts();
    stream->name = name;
    stream->flags = flags;
    stream->callback = callback;
    if (lbl_803CC150 == NULL) {
        lbl_803CC150 = stream;
        lbl_803CC14C = stream;
        stream->previous = NULL;
        stream->next = NULL;
        if (lbl_803CC148 == 1) {
            start = TRUE;
        }
    } else {
        lbl_803CC14C->next = stream;
        stream->previous = lbl_803CC14C;
        lbl_803CC154 = stream;
        stream->next = NULL;
    }
    if (lbl_803CC154 == NULL) {
        lbl_803CC154 = stream;
    }
    OSRestoreInterrupts(enabled);
    if (stream != NULL && stream->callback != NULL && (stream->flags & 8)) {
        stream->callback(stream->flags & 8);
    }
    if (start) {
        lbl_803CC148 = 3;
        DVDPrepareStreamAsync(&lbl_803CC154->file, 0, 0, fn_800A9424);
    }
    return 0;
}

// .text:0x800A8F68 size:0x74
void fn_800A8F68(void) {
    lbl_803CC148 = 0;
    *(volatile s32*)&lbl_803CC140 = 0;
    *(volatile s32*)&lbl_803CC13C = 0;
    *(volatile u32*)&lbl_803CC138 = 12000;
    lbl_803CC135 = 255;
    lbl_803CC154 = NULL;
    lbl_803CC150 = NULL;
    lbl_803CC14C = NULL;
    lbl_803CC134 = 255;
    AISetStreamVolLeft(0);
    AISetStreamVolRight(0);
    AIRegisterStreamCallback(fn_800A9168);
    AIResetStreamSampleCount();
    AISetStreamPlayState(0);
}

// .text:0x800A8FDC size:0x58
void fn_800A8FDC(void) {
    BOOL enabled;
    Gap800A6870Stream* stream;
    AISetStreamPlayState(0);
    enabled = OSDisableInterrupts();
    stream = lbl_803CC154;
    if (stream != NULL && stream->previous != NULL) lbl_803CC154 = stream->previous;
    OSRestoreInterrupts(enabled);
    lbl_803CC148 = 0;
    fn_800A88D8(lbl_803CC144);
}

// .text:0x800A9034 size:0x58
void fn_800A9034(void) {
    BOOL enabled;
    Gap800A6870Stream* stream;
    AISetStreamPlayState(0);
    enabled = OSDisableInterrupts();
    stream = lbl_803CC154;
    if (stream != NULL && stream->next != NULL) lbl_803CC154 = stream->next;
    OSRestoreInterrupts(enabled);
    lbl_803CC148 = 0;
    fn_800A88D8(lbl_803CC144);
}

// .text:0x800A908C size:0x58
void fn_800A908C(void) {
    u32 flags;
    AISetStreamPlayState(0);
    if (lbl_803CC154 != NULL && lbl_803CC154->callback != NULL) {
        if ((flags = lbl_803CC154->flags & 2) != 0) lbl_803CC154->callback(flags);
    }
    lbl_803CC148 = 0;
}

// .text:0x800A90E4 size:0x84
void fn_800A90E4(void) {
    Gap800A6870Stream* stream;
    AISetStreamPlayState(0);
    for (stream = lbl_803CC150; stream != NULL; stream = stream->next) {
        DVDClose(&stream->file);
    }
    lbl_803CC150 = NULL;
    lbl_803CC14C = NULL;
    lbl_803CC154 = NULL;
    lbl_803CC148 = 0;
    if (lbl_803CC128 != NULL) {
        lbl_803CC128();
        lbl_803CC128 = NULL;
    }
    lbl_803CC148 = 0;
    lbl_803CC130 = 0;
}

// .text:0x800A9168 size:0x48
void fn_800A9168(u32 trigger) {
    AISetStreamTrigger(trigger + lbl_803CC138);
    if ((u32)lbl_803CC154 != 0) DVDGetStreamPlayAddrAsync(&lbl_802EF200, fn_800A91B0);
}

// .text:0x800A91B0 size:0x1FC
static inline void stopMovieStream(void) {
    AISetStreamVolLeft(0);
    AISetStreamVolRight(0);
    AISetStreamPlayState(0);
}

static inline void prepareMovieStream(void) {
    stopMovieStream();
    DVDPrepareStreamAsync(&lbl_803CC154->file, 0, 0, fn_800A9424);
}

void fn_800A91B0(s32 address, Gap800A6870CommandBlock* block) {
    Gap800A6870Stream* stream;
    u32 event;
    *(volatile s32*)&lbl_803CC13C = address;
    if (*(volatile u32*)&lbl_803CC12C != 0) {
        lbl_803CC12C = 0;
        stream = lbl_803CC154;
        if (stream != NULL && stream->callback != NULL && (event = stream->flags & 0x10) != 0) {
            stream->callback(event);
        }
        lbl_803CC148 = 3;
        switch (*(volatile s32*)&lbl_803CC140) {
        case 0:
            if (lbl_803CC154 != NULL) {
                if (lbl_803CC154->next != NULL) {
                    lbl_803CC154 = lbl_803CC154->next;
                    prepareMovieStream();
                } else {
                    lbl_803CC154 = lbl_803CC150;
                    stopMovieStream();
                    lbl_803CC148 = 0;
                }
            }
            break;
        case 1:
            if (lbl_803CC154 != NULL) {
                if (lbl_803CC154->next != NULL) {
                    lbl_803CC154 = lbl_803CC154->next;
                    prepareMovieStream();
                } else {
                    lbl_803CC154 = lbl_803CC150;
                    prepareMovieStream();
                }
            }
            break;
        case 2:
            if (lbl_803CC154 != NULL) {
                prepareMovieStream();
            }
            break;
        }
    } else {
        DVDGetStreamErrorStatusAsync(&lbl_802EF230, fn_800A94A8);
    }
}

// .text:0x800A93AC size:0x78
void fn_800A93AC(void) {
    Gap800A6870Stream* stream;
    AISetStreamVolLeft(0);
    AISetStreamVolRight(0);
    AISetStreamPlayState(0);
    DVDStopStreamAtEndAsync(&lbl_802EF260, NULL);
    stream = lbl_803CC154;
    lbl_803CC148 = 2;
    if (stream != NULL && stream->callback != NULL && (stream->flags & 0x20)) {
        stream->callback(stream->flags & 0x20);
    }
}

// .text:0x800A9424 size:0x84
void fn_800A9424(void) {
    Gap800A6870Stream* stream;
    AISetStreamVolLeft(lbl_803CC135);
    AISetStreamVolRight(lbl_803CC134);
    AIResetStreamSampleCount();
    AISetStreamTrigger(lbl_803CC138);
    AISetStreamPlayState(1);
    DVDStopStreamAtEndAsync(&lbl_802EF290, NULL);
    stream = lbl_803CC154;
    lbl_803CC148 = 1;
    if (stream != NULL && stream->callback != NULL && (stream->flags & 1)) {
        stream->callback(stream->flags & 1);
    }
}

// .text:0x800A94A8 size:0x1C
void fn_800A94A8(s32 status, Gap800A6870CommandBlock* block) {
    if ((u8)status == 0) {
        lbl_803CC12C = 1;
        lbl_803CC13C = 0;
    }
}

// .text:0x800A94C4 size:0x5C
void fn_800A94C4(void) {
    u32 mask = 0;
    Gap800A6870Pad* p = lbl_803C77B8;
    s32 i = 0;
    do {
        if (p->err == 0) {
            mask |= 0x80000000 >> i;
        }
        i++;
        p++;
    } while (i < 4);
    PADRecalibrate(mask);
}

// .text:0x800A9520 size:0x2B0
void fn_800A9520(void) {
    return;
}
