#include "main/movie/movie.h"
#include "main/file/File_0x800a6304.h"

#define ALIGN32(x) (((x) + 31) & ~31)

u8 lbl_803CC1A8 = 0;
u32 lbl_803CC1AC = 0;

ARQRequest lbl_803C78C4[2];
ARQRequest lbl_803C7994[2];
MovieRing lbl_803C79D4;
MovieBuffer lbl_803C7A00;

// mwld lays out a file's commons in first-use order. This unreferenced leaf
// uses them in the target's order before any other function; mwld
// dead-strips it.
static void movieStream_commonOrder(void) {
    lbl_803C78C4[0].owner = 0;
    lbl_803C7994[0].owner = 0;
    lbl_803C79D4.busy = 0;
    lbl_803C7A00.streamSize = 0;
}

void fn_800AFBF0(void) {
    fn_800A63C8();
}

static inline BOOL fillMovieBuffer(MovieBuffer* buf, u32 aligned, u32 first, u32 second, u8* wrap) {
    aramReadMovieData((u8*)buf->write, first);
    while (lbl_803C79D4.busy != 0) {
    }
    if (second != 0) {
        aramReadMovieData(wrap, second);
        while (lbl_803C79D4.busy != 0) {
        }
    }
    if (buf->write + aligned < buf->end) {
        buf->write += first;
    } else {
        buf->write = (u32)buf->block + second;
    }
    buf->available += aligned;
    if (lbl_803C79D4.totalRead > lbl_803CC1AC) {
        memset((void*)(buf->write - (lbl_803C79D4.totalRead - lbl_803CC1AC)), 0, lbl_803C79D4.totalRead - lbl_803CC1AC);
    }
    return TRUE;
}

static inline u32 splitMovieRead(MovieBuffer* buf, u32 aligned, u32* second, u8** wrap) {
    u32 first;

    if (buf->write + aligned > buf->end) {
        first = buf->end - buf->write;
        *wrap = buf->block;
        *second = aligned - first;
    } else {
        first = aligned;
        *wrap = NULL;
        *second = 0;
    }
    return first;
}

static inline BOOL refillMovieBuffer(u32 size) {
    MovieBuffer* buf = &lbl_803C7A00;
    u32 aligned = ALIGN32(size);
    u32 first;
    u32 second;
    u8* wrap;

    if (buf->available >= buf->size) {
        return TRUE;
    }
    first = splitMovieRead(buf, aligned, &second, &wrap);
    return fillMovieBuffer(buf, aligned, first, second, wrap);
}

void primeMovieBuffer(void) {
    MovieBuffer* buf = &lbl_803C7A00;
    MovieRing* ring = &lbl_803C79D4;

    ring->writePos = ring->start;
    ring->readPos = ring->start;
    ring->totalRead = 0;
    buf->write = (u32)buf->block;
    buf->pos = (u32)buf->block;
    buf->available = 0;
    buf->consumed = 0;
    refillMovieBuffer(buf->size);
}

static inline BOOL sendMovieChunks(u32 size, u32 first, u32 second, u8* src, u8* wrap) {
    if (size >= first) {
        aramWriteMovieData(src, size);
    } else {
        aramWriteMovieData(src, first);
        while (lbl_803C79D4.busy != 0) {
        }
        aramWriteMovieData(wrap, second);
    }
    while (lbl_803C79D4.busy != 0) {
    }
    if (size != 0) {
        fn_800A6D10(size);
    }
    return TRUE;
}

/* The decoder samples readPtr once with interrupts disabled. */
static inline BOOL streamToAram(u32 size) {
    BOOL enabled;
    u32 first;
    u32 second;
    u8* src;
    u8* wrap;

    while (lbl_803C6CF8.streamDone < size) {
    }
    enabled = OSDisableInterrupts();
    src = lbl_803C6CF8.readPtr;
    if (src + size < lbl_803C7A00.streamStart + lbl_803C7A00.streamSize) {
        first = size;
        wrap = NULL;
        second = 0;
    } else {
        first = (lbl_803C7A00.streamStart + lbl_803C7A00.streamSize) - src;
        wrap = lbl_803C7A00.streamStart;
        second = size - first;
    }
    OSRestoreInterrupts(enabled);
    return sendMovieChunks(size, first, second, src, wrap);
}

BOOL fn_800AFD4C(void) {
    MovieRing* ring = &lbl_803C79D4;
    u32 size;

    if (ring->ready != 0) {
        return TRUE;
    }
    if (ring->size > ring->totalWritten + 0x4000) {
        size = 0x4000;
    } else {
        size = ring->size - ring->totalWritten;
    }
    streamToAram(size);
    if (lbl_803C79D4.totalWritten >= ring->size) {
        refillMovieBuffer(lbl_803C7A00.size);
        (void)lbl_803C79D4.totalWritten;
        fn_800A6C80();
        while (lbl_803C6CF8.cancel.bytes[1] != 1) {
        }
        ring->ready = 1;
        return TRUE;
    }
    return TRUE;
}

BOOL isMovieStreamReady(void) {
    return lbl_803C79D4.ready;
}

void consumeMovieBuffer(u32 n) {
    MovieBuffer* buf = &lbl_803C7A00;

    buf->pos += n;
    if (buf->pos >= buf->end) {
        buf->pos -= buf->size;
    }
    buf->available -= n;
    buf->consumed += n;
}

BOOL fn_800B0008(u32 size) {
    MovieBuffer* buf = &lbl_803C7A00;
    u32 aligned = ALIGN32(size);
    u32 first;
    u32 second;
    u8* wrap;

    if (buf->available >= buf->size) {
        return TRUE;
    }
    first = splitMovieRead(buf, aligned, &second, &wrap);
    return fillMovieBuffer(buf, aligned, first, second, wrap);
}

BOOL fn_800B0134(u32 size) {
    BOOL enabled;
    u32 first;
    u32 second;
    u8* src;
    u8* wrap;

    while (lbl_803C6CF8.streamDone < size) {
    }
    enabled = OSDisableInterrupts();
    if (lbl_803C6CF8.readPtr + size < lbl_803C7A00.streamStart + lbl_803C7A00.streamSize) {
        src = lbl_803C6CF8.readPtr;
        first = size;
        wrap = NULL;
        second = 0;
    } else {
        first = (lbl_803C7A00.streamStart + lbl_803C7A00.streamSize) - lbl_803C6CF8.readPtr;
        src = lbl_803C6CF8.readPtr;
        wrap = lbl_803C7A00.streamStart;
        second = size - first;
    }
    OSRestoreInterrupts(enabled);
    return sendMovieChunks(size, first, second, src, wrap);
}

void aramReadMovieData(u8* dest, u32 size) {
    MovieRing* ring = &lbl_803C79D4;
    u32 first;
    u32 second;
    u32 end;

    if (size != 0) {
        end = ring->readPos + size;
        if (end > ring->end) {
            first = ring->end - ring->readPos;
            second = size - first;
        } else {
            first = size;
            second = 0;
        }
        if (second != 0) {
            end = ring->start + second;
        }
        if ((ring->writePos > ring->readPos && end > ring->writePos) ||
            (ring->writePos < ring->readPos && end > ring->writePos && second != 0)) {
            ring->busy = 3;
            return;
        }
        ring->readStep = size;
        ring->busy = 2;
        DCInvalidateRange(dest, first);
        ARQPostRequest(&lbl_803C78C4[0], 0, ARQ_TYPE_ARAM_TO_MRAM, ARQ_PRIORITY_HIGH, ring->readPos, (u32)dest, first,
                       fn_800B0390);
        DCInvalidateRange(dest, first);
        if (second != 0) {
            while (ring->busy != 0) {
            }
            ring->busy = 2;
            DCInvalidateRange(dest + first, second);
            ARQPostRequest(&lbl_803C78C4[1], 0, ARQ_TYPE_ARAM_TO_MRAM, ARQ_PRIORITY_HIGH, ring->start, (u32)dest + first,
                           second, fn_800B0390);
            DCInvalidateRange(dest + first, second);
        }
    }
}

void fn_800B0390(u32 request) {
    MovieRing* ring = &lbl_803C79D4;

    ring->readPos += ring->readStep;
    if (ring->readPos >= ring->end) {
        ring->readPos -= ring->size;
    }
    lbl_803C79D4.filled -= ring->readStep;
    lbl_803C79D4.totalRead += ring->readStep;
    lbl_803C79D4.busy = 0;
}

void aramWriteMovieData(u8* src, u32 size) {
    MovieRing* ring = &lbl_803C79D4;
    u32 first;
    u32 second;
    u32 end;

    if (ring->writePos + size > ring->end) {
        first = ring->end - ring->writePos;
        second = size - first;
    } else {
        first = size;
        second = 0;
    }
    if (second != 0) {
        end = ring->start + second;
    } else {
        end = ring->writePos + size;
    }
    if ((ring->writePos > ring->readPos && end > ring->readPos && second != 0) ||
        (ring->writePos < ring->readPos && end > ring->readPos)) {
        ring->busy = 3;
        return;
    }
    if (lbl_803C79D4.filled > lbl_803C79D4.size) {
        while (TRUE) {
        }
    }
    ring->writeStep = size;
    lbl_803CC1A8++;
    ring->busy = 1;
    DCFlushRangeNoSync(src, first);
    ARQPostRequest(&lbl_803C7994[0], 0, ARQ_TYPE_MRAM_TO_ARAM, ARQ_PRIORITY_HIGH, (u32)src, ring->writePos, first,
                   fn_800B0580);
    if (second != 0) {
        while (ring->busy != 0) {
        }
        ring->busy = 1;
        DCFlushRangeNoSync(src + first, second);
        ARQPostRequest(&lbl_803C7994[1], 0, ARQ_TYPE_MRAM_TO_ARAM, ARQ_PRIORITY_HIGH, (u32)src + first, ring->start,
                       second, fn_800B0580);
    }
}

void fn_800B0580(u32 request) {
    MovieRing* ring = &lbl_803C79D4;

    ring->writePos += ring->writeStep;
    if (ring->writePos >= ring->end) {
        ring->writePos -= ring->size;
    }
    lbl_803C79D4.totalWritten += ring->writeStep;
    lbl_803C79D4.filled += ring->writeStep;
    lbl_803C79D4.busy = 0;
}

void initMovieStream(s32 aramSize, u32 size) {
    MovieRing* ring = &lbl_803C79D4;
    MovieBuffer* buf = &lbl_803C7A00;

    lbl_803CC1A8 = 0;
    memset(ring, 0, sizeof(MovieRing));
    if (aramSize == -1) {
        ring->size = lbl_803CC1AC < lbl_803C6780.tempValue ? lbl_803CC1AC : lbl_803C6780.tempValue;
    } else {
        ring->size = lbl_803CC1AC < aramSize ? lbl_803CC1AC : aramSize;
    }
    ring->size = ALIGN32(ring->size);
    ring->readPos = ring->writePos = ring->start = fn_800A6418(ring->size);
    ring->end = ring->start + ring->size;
    ARQSetChunkSize(0x1000);
    ARQFlushQueue();
    size = ALIGN32(size);
    buf->streamSize = lbl_803C6CF8.streamSize;
    buf->streamStart = lbl_803C6CF8.bufEnd - lbl_803C6CF8.streamSize;
    buf->streamSize = lbl_803C6CF8.streamSize;
    buf->block = _OSAllocFromHeap(32, size);
    buf->end = (u32)buf->block + size;
    buf->write = (u32)buf->block;
    buf->pos = (u32)buf->block;
    buf->size = size;
    buf->available = 0;
    buf->consumed = 0;
}
