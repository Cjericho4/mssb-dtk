#include "Unknown/gap_800AD780.h"
#include "stl/string.h"
#include "Dolphin/ai.h"

// .text:0x800AD780 size:0xB0
/* Movie state word: 0xC0000000 for no movie, 4 when flag 4 is set, the disc error
   (0xA0000000 for -1, otherwise the code with the top bit) or the low flags. */
static inline u32 movieStatus(Gap800AD780Movie* movie) {
    if (movie == NULL) {
        return 0xC0000000;
    }
    if (movie->flags & 4) {
        return 4;
    }
    switch (lbl_803C6CF8.error) {
    case 0:
        break;
    case -1:
        return 0xA0000000;
    default:
        return lbl_803C6CF8.error | 0x80000000;
    }
    if (movie->flags & 2) {
        return movie->flags & 0x12;
    }
    if (movie->flags & 1) {
        return 1;
    }
    return 0;
}

/* TRUE when the movie is idle: status 0, or status 4 while lbl_803CC170 is clear. */
static inline BOOL movieIdle(Gap800AD780Movie* movie) {
    u32 status = movieStatus(movie);

    if (status == 0) {
        return TRUE;
    }
    if (status == 4 && lbl_803CC170 == 0) {
        return TRUE;
    }
    return FALSE;
}

// TRUE when the movie is idle.
BOOL fn_800AD780(Gap800AD780Movie* movie) {
    return movieIdle(movie);
}

// .text:0x800AD830 size:0xE4
/* Posts message 2 to the movie thread's queue unless the movie is idle. */
static inline void movieRequestPause(Gap800AD780Movie* movie) {
    if (!movieIdle(movie)) {
        OSSendMessage(&lbl_802FB870, 2, 0);
    }
}

// Posts message 2 to the movie thread's queue unless the movie is idle.
void fn_800AD830(Gap800AD780Movie* movie) {
    movieRequestPause(movie);
}

// .text:0x800AD914 size:0x48
void fn_800AD914(Gap800AD780Movie* movie) {
    if (movie->flags & 1) {
        movie->flags = 2;
        movie->startTime = OSGetTime();
    }
}

// .text:0x800AD95C size:0x98
void fn_800AD95C(Gap800AD780Movie* movie, u8 mode) {
    if (movie != NULL) {
        if (movie->flags == 0 || movie->flags == 4) {
            movie->mode = mode;
            OSSendMessage(&lbl_802FB870, 1, 0);
        } else if (movie->flags & 2) {
            movie->flags = 1;
            movie->elapsed += OSGetTime() - movie->startTime;
        }
    }
}

// .text:0x800AD9F4 size:0x108
// Stops a movie: message 2 first if it is running (flags 1 or 2) and not idle, then message 3.
void fn_800AD9F4(Gap800AD780Movie* movie) {
    if (movie != NULL) {
        if (movie->flags & 3) {
            movieRequestPause(movie);
        }
        OSSendMessage(&lbl_802FB870, 3, 0);
    }
}

// .text:0x800ADAFC size:0x8
s32 fn_800ADAFC(void) {
    return lbl_803CC17D;
}

// .text:0x800ADB04 size:0xF8
// Starts playing a movie from `source` unless one is already loading: binds the source and the
// six plane pointers, wakes the movie thread and sends it message 0. Returns FALSE if busy.
BOOL fn_800ADB04(Gap800AD780MovieSource* source, Gap800AD780Movie* movie, u8 unk1B8, u8 flag) {
    s32 i;
    u32 value;

    if (fn_800ADAFC()) {
        return FALSE;
    }
    lbl_803CC181 = flag;
    lbl_803CC170 = movie;
    movie->source = source;
    value = source->unk_0xC;
    lbl_803CC1A4 = value;
    if (lbl_803CC181 != 0) {
        lbl_803CC1AC = value;
        if (lbl_803C7A00.block != NULL) {
            fn_800ACFB0(lbl_803C7A00.block);
        }
    }
    for (i = 0; i < 6; i++) {
        lbl_803CC170->planePtrs[i] = &lbl_803CC170->planes[i];
    }
    lbl_803CC170->unk_0x1B8 = unk1B8;
    if (lbl_803CC17E == 0) {
        OSResumeThread(&lbl_802FB220);
    }
    OSSendMessage(&lbl_802FB870, 0, 0);
    return TRUE;
}

// .text:0x800ADBFC size:0x44
void fn_800ADBFC(void) {
    if (lbl_803CC17F != 0) {
        lbl_803CC17C = 1;
        OSSendMessage(&lbl_802FB870, 4, 0);
    }
}

// .text:0x800ADC40 size:0x130
void fn_800ADC40(void) {
    return;
}

// .text:0x800ADD70 size:0x1F0
void fn_800ADD70(void) {
    return;
}

// .text:0x800ADF60 size:0x338
void YUV2RGB(void) {
    return;
}

// .text:0x800AE298 size:0x320
void YUV2RGB_(void) {
    return;
}

// .text:0x800AE5B8 size:0x300
void fn_800AE5B8(void) {
    return;
}

// .text:0x800AE8B8 size:0x260
static inline void resetMoviePosition(Gap800AD780Movie* movie) {
    movie->audioPosition = 0;
    movie->elapsed = 0;
    movie->unk184 = 0;
    movie->unk188 = 0;
    movie->unk190 = 0;
    movie->unk18C = 0;
    movie->framePosition = 0;
    movie->audioRead = movie->audioWrite = movie->audioStart;
}

void* fn_800AE8B8(void* argument) {
    Gap800AD780Movie* movie;
    s32 message;
    BOOL enabled;
    s32 i;
    for (;;) {
        OSReceiveMessage(&lbl_802FB870, &message, 1);
        movie = lbl_803CC170;
        switch (message) {
        case 0:
            if (!MovStreamThread(movie)) {
                OSSendMessage(&lbl_802FB870, 0, 1);
            } else {
                lbl_803CC17D = 1;
            }
            break;
        case 1:
            if (!fn_800AF9B4(movie->frameHeader, sizeof(movie->frameHeader))) {
                OSPanic(lbl_803CCF00, 0x355, lbl_800E7B98);
                break;
            }
            if ((movie->mode & 1) && movie->audioMode == 0xFF) {
                movie->mode &= ~1;
            }
            enabled = OSDisableInterrupts();
            resetMoviePosition(movie);
            movie->flags = 9;
            lbl_803CC180 = 0;
            OSRestoreInterrupts(enabled);
            break;
        case 2:
            movie->flags = 4;
            while (movie->decoding) {
                OSSleepThread(&lbl_803C7420.waiters);
            }
            if (!lbl_803CC181) {
                fn_800A6C80();
                while (lbl_803C6CF8.state != 1) {}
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
                OSSleepThread(&lbl_803C7420.waiters);
            }
            lbl_803CC17F = 0;
            return NULL;
        }
    }
}

// .text:0x800AEB18 size:0x20C
typedef struct Gap800AD780MovieMessages {
    char nullSource[0x24];
    char nullTarget[0x24];
    char decodeError[0x2C];
    char streamError[0x2C];
    char version[0xC];
    char invalidVersion[0x30];
    char invalidRate[0x40];
    char noWorkspace[0x44];
} Gap800AD780MovieMessages;
extern const Gap800AD780MovieMessages lbl_800E7B50;
extern const char lbl_803CCF00[8];
extern u32 lbl_803CC1A0;
extern void* lbl_803CC174;
extern u32 lbl_803CC178;
void fn_800A6E24(Gap800AD780MovieSource* source, u32 buffer, s32 size);
void fn_800E4AE8(Gap800AD780MovieVideo* video, u8* header);
u32 fn_800E4B1C(Gap800AD780MovieVideo* video);

BOOL MovStreamThread(Gap800AD780Movie* movie) {
    const Gap800AD780MovieMessages* messages = &lbl_800E7B50;
    u32 i;
    lbl_803CC1A0 = 0;
    fn_800A6E24(movie->source, (u32)lbl_803CC174, lbl_803CC178);
    if (lbl_803CC181 != 0) {
        fn_800B05E4(-1, 0x10000);
        lbl_803CC174 = lbl_803C7A00.block;
        lbl_803CC178 = lbl_803C7A00.size;
    }
    if (!fn_800AF9B4(movie, 0x44)) {
        OSPanic(lbl_803CCF00, 0x2ED, messages->streamError);
        return FALSE;
    }
    if (strncmp(messages->version, movie->signature, strlen(messages->version)) != 0) {
        for (i = 0; i != 0x44; ++i) {}
        OSPanic(lbl_803CCF00, 0x300, messages->invalidVersion);
        return FALSE;
    }
    movie->audioMode = 0xFF;
    if (movie->sampleRate != 0) {
        if (movie->sampleRate == 48042) {
            if (AIGetDSPSampleRate() != 1) {
                OSPanic(lbl_803CCF00, 0x30B, messages->invalidRate);
                return FALSE;
            }
            movie->audioMode = 1;
        } else if (movie->sampleRate == 32028) {
            if (AIGetDSPSampleRate() != 0) {
                OSPanic(lbl_803CCF00, 0x313, messages->invalidRate);
                return FALSE;
            }
            movie->audioMode = 0;
        } else {
            OSPanic(lbl_803CCF00, 0x31A, messages->invalidRate);
            return FALSE;
        }
    }
    fn_800E4AE8(&movie->video, movie->videoHeader);
    if (fn_800E4B1C(&movie->video) == 0) {
        OSPanic(lbl_803CCF00, 0x324, messages->noWorkspace);
        return FALSE;
    }
    movie->width = movie->video.width;
    movie->height = movie->video.height;
    movie->top = (480 - movie->height) >> 1;
    movie->left = (640 - movie->width) >> 1;
    return TRUE;
}

// .text:0x800AED24 size:0x10
BOOL fn_800AED24(void) {
    return lbl_803CC19C == 0;
}

// .text:0x800AED34 size:0x474
void MovDecodeThread(void) {
    return;
}

// .text:0x800AF1A8 size:0x454
void fn_800AF1A8(void) {
    return;
}

// .text:0x800AF5FC size:0x3B8
void fn_800E4FF4(Gap800AD780MovieVideo* video, u8* compressed, u8* destination);
void fn_800E591C(Gap800AD780MovieVideo* video, u8* compressed, u8* destination, u8* previous);
void fn_800E5940(Gap800AD780MovieVideo* video, u8* compressed, u8* destination, u8* previous, u8* next);

static inline u32 moviePlaybackFrame(Gap800AD780Movie* movie) {
    u32 frame;
    if (movie->mode & 1) {
        frame = movie->audioPosition ? movie->audioPosition * 1000000 / (movie->sampleRate * 4) / movie->frameInterval : 0;
    } else {
        frame = movie->elapsed ? OSTicksToMicroseconds(OSGetTime() - movie->elapsed) / movie->frameInterval : 0;
    }
    return frame;
}

s32 fn_800AF5FC(Gap800AD780Movie* movie, s32 frameType, u32 frameOffset) {
    u32 average;
    u32 current;
    u32 margin;
    u8 i;
    u8 found;
    Gap800AD780MoviePlane* spare;
    if (movie->unk184 != 0) {
        average = movie->unk188 / movie->unk184 / movie->frameInterval;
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
        if (current + margin > frameOffset + (u32)movie->framePosition) {
            return 3;
        }
        if ((u32)frameType == 0x10) {
            fn_800E4FF4(&movie->video, movie->videoData, movie->planePtrs[1]->data);
        } else {
            if (!movie->planePtrs[0]->active) {
                return 3;
            }
            fn_800E591C(&movie->video, movie->videoData, movie->planePtrs[1]->data, movie->planePtrs[0]->data);
        }
        movie->planePtrs[1]->frame = frameOffset + (u32)movie->framePosition;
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
        if (current + margin > frameOffset + (u32)movie->framePosition) {
            return 3;
        }
        for (i = 2; i < 6; i++) {
            if (movie->planePtrs[i]->active != 1 || current > movie->planePtrs[i]->frame) {
                movie->planePtrs[i]->active = 0;
                fn_800E5940(&movie->video, movie->videoData, movie->planePtrs[i]->data,
                    movie->planePtrs[0]->data, movie->planePtrs[1]->data);
                movie->planePtrs[i]->frame = frameOffset + (u32)movie->framePosition;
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

// .text:0x800AF9B4 size:0x23C
extern u8** lbl_803CBAE8[2]; /* read cursor for each source */
extern u8** lbl_803CBAF0[2]; /* write cursor */
extern u32* lbl_803CBAF8[2]; /* available bytes */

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
        if (!fn_800AFFB0() && lbl_803CC181) {
            fn_800AFD4C();
        } else if (!lbl_803CC181) {
            OSSleepThread(&lbl_803C7420.waiters);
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
        size = (u8*)lbl_803CC174 + lbl_803CC178 - first;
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
            fn_800AFFC0(size);
        } else {
            fn_800A6D10(size);
        }
        if (lbl_803CC181) {
            freeBytes = lbl_803C7A00.size - lbl_803C7A00.remaining;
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

// .text:0x800AFBF0 size:0x20
void fn_800AFBF0(void) {
    fn_800A63C8();
}

// Pulls `size` bytes (rounded up to 32) from the stream ring into the lbl_803C7A00 buffer at
// its fill position, in two pieces when they wrap past the end, and waits for each transfer.
// Bytes read past the stream's length (lbl_803CC1AC) are zeroed. Does nothing once full.
static inline BOOL ringFill(u32 size, Gap800AD780State* transfer) {
    Gap800AD780Ring* ring = &lbl_803C7A00;
    u32 firstSize;
    u32 secondSize;
    u32 second;
    Gap800AD780State* state;

    size = (size + 0x1F) & ~0x1F;
    if (ring->remaining >= ring->size) {
        return TRUE;
    }
    if (ring->unk14 + size > ring->end) {
        firstSize = ring->end - ring->unk14;
        second = (u32)ring->block;
        secondSize = size - firstSize;
    } else {
        firstSize = size;
        second = 0;
        secondSize = 0;
    }
    fn_800B0230((u8*)ring->unk14, firstSize);
    state = transfer;
    while (state->busy != 0) {
    }
    if (secondSize != 0) {
        fn_800B0230((u8*)second, secondSize);
        while (state->busy != 0) {
        }
    }
    if (ring->unk14 + size < ring->end) {
        ring->unk14 = ring->unk14 + firstSize;
    } else {
        ring->unk14 = (u32)ring->block + secondSize;
    }
    ring->remaining += size;
    if (lbl_803C79D4.totalRead > lbl_803CC1AC) {
        memset((void*)(ring->unk14 - (lbl_803C79D4.totalRead - lbl_803CC1AC)), 0,
               lbl_803C79D4.totalRead - lbl_803CC1AC);
    }
    return TRUE;
}

// .text:0x800AFC10 size:0x13C
// Restarts the stream ring from the beginning of its ARAM buffer and refills the main-memory
// buffer.
void fn_800AFC10(void) {
    Gap800AD780Ring* ring = &lbl_803C7A00;
    Gap800AD780State* state = &lbl_803C79D4;

    state->writeCursor = state->start;
    state->readCursor = state->start;
    state->totalRead = 0;
    ring->unk14 = (u32)ring->block;
    ring->cursor = (u32)ring->block;
    ring->remaining = 0;
    ring->consumed = 0;
    ringFill(ring->size, &lbl_803C79D4);
}

static inline Gap800AD780State* feedStreamRing(u32 size) {
    Gap800AD780State* transfer;
    BOOL enabled;
    u32 firstSize;
    u32 secondSize;
    u32 first;
    u32 second;
    u32 cursor;
    u32 start;

    while (lbl_803C6CF8.filled < size) {
    }
    enabled = OSDisableInterrupts();
    cursor = lbl_803C6CF8.readCursor;
    start = lbl_803C7A00.start;
    if (cursor + size < start + lbl_803C7A00.length) {
        first = cursor;
        firstSize = size;
        second = 0;
        secondSize = 0;
    } else {
        firstSize = start + lbl_803C7A00.length - cursor;
        first = cursor;
        second = start;
        secondSize = size - firstSize;
    }
    OSRestoreInterrupts(enabled);
    if (size >= firstSize) {
        fn_800B03F4((u8*)first, size);
    } else {
        fn_800B03F4((u8*)first, firstSize);
        while (lbl_803C79D4.busy != 0) {
        }
        fn_800B03F4((u8*)second, secondSize);
    }
    transfer = &lbl_803C79D4;
    while (transfer->busy != 0) {
    }
    if (size != 0) {
        fn_800A6D10(size);
    }
    return transfer;
}

// .text:0x800AFD4C size:0x264
BOOL fn_800AFD4C(void) {
    Gap800AD780State* state = &lbl_803C79D4;
    Gap800AD780State* transfer;
    u32 size;
    if (state->unk28) {
        return TRUE;
    }
    if (state->size > state->totalWritten + 0x4000) {
        size = 0x4000;
    } else {
        size = state->size - state->totalWritten;
    }
    transfer = feedStreamRing(size);
    if (lbl_803C79D4.totalWritten >= state->size) {
        ringFill(lbl_803C7A00.size, transfer);
        (void)lbl_803C79D4.totalWritten;
        fn_800A6C80();
        while (lbl_803C6CF8.state != 1) {
        }
        state->unk28 = 1;
        return TRUE;
    }
    return TRUE;
}

// .text:0x800AFFB0 size:0x10
BOOL fn_800AFFB0(void) {
    return lbl_803C79D4.unk28;
}

// .text:0x800AFFC0 size:0x48
void fn_800AFFC0(u32 count) {
    Gap800AD780Ring* ring = &lbl_803C7A00;
    ring->cursor += count;
    if (ring->cursor >= ring->end) ring->cursor -= ring->size;
    ring->remaining -= count;
    ring->consumed += count;
}

// .text:0x800B0008 size:0x12C
/* FAKEMATCH: same body as the ringFill inline (fn_800AFC10 has it inlined); calling the inline
   here changes the registers. */
BOOL fn_800B0008(u32 size) {
    Gap800AD780Ring* ring = &lbl_803C7A00;
    u32 firstSize;
    u32 secondSize;
    u32 second;
    Gap800AD780State* state;

    size = (size + 0x1F) & ~0x1F;
    if (ring->remaining >= ring->size) {
        return TRUE;
    }
    if (ring->unk14 + size > ring->end) {
        firstSize = ring->end - ring->unk14;
        second = (u32)ring->block;
        secondSize = size - firstSize;
    } else {
        firstSize = size;
        second = 0;
        secondSize = 0;
    }
    fn_800B0230((u8*)ring->unk14, firstSize);
    state = &lbl_803C79D4;
    while (state->busy != 0) {
    }
    if (secondSize != 0) {
        fn_800B0230((u8*)second, secondSize);
        while (state->busy != 0) {
        }
    }
    if (ring->unk14 + size < ring->end) {
        ring->unk14 = ring->unk14 + firstSize;
    } else {
        ring->unk14 = (u32)ring->block + secondSize;
    }
    ring->remaining += size;
    if (lbl_803C79D4.totalRead > lbl_803CC1AC) {
        memset((void*)(ring->unk14 - (lbl_803C79D4.totalRead - lbl_803CC1AC)), 0,
               lbl_803C79D4.totalRead - lbl_803CC1AC);
    }
    return TRUE;
}

// .text:0x800B0134 size:0xFC
// Feeds `size` loaded bytes to the stream ring, in two pieces when they wrap past the end of the
// lbl_803C7A00 buffer, waits for each transfer to finish and consumes them from the loader.
BOOL fn_800B0134(u32 size) {
    BOOL enabled;
    u32 firstSize;
    u32 secondSize;
    u32 first;
    u32 second;
    u32 cursor;
    u32 start;

    while (lbl_803C6CF8.filled < size) {
    }
    enabled = OSDisableInterrupts();
    cursor = lbl_803C6CF8.readCursor;
    start = lbl_803C7A00.start;
    if (cursor + size < start + lbl_803C7A00.length) {
        first = cursor;
        firstSize = size;
        second = 0;
        secondSize = 0;
    } else {
        firstSize = start + lbl_803C7A00.length - cursor;
        first = cursor;
        second = start;
        secondSize = size - firstSize;
    }
    OSRestoreInterrupts(enabled);
    if (size >= firstSize) {
        fn_800B03F4((u8*)first, size);
    } else {
        fn_800B03F4((u8*)first, firstSize);
        while (lbl_803C79D4.busy != 0) {
        }
        fn_800B03F4((u8*)second, secondSize);
    }
    while (lbl_803C79D4.busy != 0) {
    }
    if (size != 0) {
        fn_800A6D10(size);
    }
    return TRUE;
}

// .text:0x800B0230 size:0x160
// Starts reading `size` bytes from the ring's ARAM buffer into memory at `address`, as two ARQ
// requests when the read wraps past the end. Sets busy to 3 instead if the read would pass the
// write cursor.
void fn_800B0230(u8* address, u32 size) {
    u32 firstSize;
    u32 secondSize;
    u32 endPos;
    Gap800AD780State* state = &lbl_803C79D4;

    if (size != 0) {
        endPos = state->readCursor + size;
        if (endPos > state->end) {
            firstSize = state->end - state->readCursor;
            secondSize = size - firstSize;
        } else {
            firstSize = size;
            secondSize = 0;
        }
        if (secondSize != 0) {
            endPos = state->start + secondSize;
        }
        if ((state->writeCursor > state->readCursor && endPos > state->writeCursor) ||
            (state->writeCursor < state->readCursor && endPos > state->writeCursor && secondSize != 0)) {
            state->busy = 3;
        } else {
            state->readStep = size;
            state->busy = 2;
            DCInvalidateRange(address, firstSize);
            ARQPostRequest(&lbl_803C78C4[0], 0, 1, 1, state->readCursor, (u32)address, firstSize, fn_800B0390);
            DCInvalidateRange(address, firstSize);
            if (secondSize != 0) {
                while (state->busy != 0) {
                }
                state->busy = 2;
                DCInvalidateRange(address + firstSize, secondSize);
                ARQPostRequest(&lbl_803C78C4[1], 0, 1, 1, state->start, (u32)address + firstSize, secondSize, fn_800B0390);
                DCInvalidateRange(address + firstSize, secondSize);
            }
        }
    }
}

// .text:0x800B0390 size:0x64
// Finishes a read from the ring: advances the read cursor by readStep (wrapping at the end),
// updates the fill and total counters and clears the busy flag.
void fn_800B0390(u32 request) {
    lbl_803C79D4.readCursor += lbl_803C79D4.readStep;
    if (lbl_803C79D4.readCursor >= lbl_803C79D4.end) {
        lbl_803C79D4.readCursor -= lbl_803C79D4.size;
    }
    lbl_803C79D4.filled -= lbl_803C79D4.readStep;
    lbl_803C79D4.totalRead += lbl_803C79D4.readStep;
    lbl_803C79D4.busy = 0;
}

// .text:0x800B03F4 size:0x18C
// Starts writing `size` bytes from memory at `address` into the ring's ARAM buffer, as two ARQ
// requests when the write wraps past the end. Sets busy to 3 instead if the write would pass
// the read cursor; hangs if the ring is overfull.
void fn_800B03F4(u8* address, u32 size) {
    Gap800AD780State* state = &lbl_803C79D4;
    u32 firstSize;
    u32 secondSize;
    u32 endPos;

    if (state->writeCursor + size > state->end) {
        firstSize = state->end - state->writeCursor;
        secondSize = size - firstSize;
    } else {
        firstSize = size;
        secondSize = 0;
    }
    if (secondSize != 0) {
        endPos = state->start + secondSize;
    } else {
        endPos = state->writeCursor + size;
    }
    if ((state->writeCursor > state->readCursor && endPos > state->readCursor && secondSize != 0) ||
        (state->writeCursor < state->readCursor && endPos > state->readCursor)) {
        state->busy = 3;
    } else {
        if (lbl_803C79D4.filled > lbl_803C79D4.size) {
            for (;;) {
            }
        }
        state->writeStep = size;
        lbl_803CC1A8++;
        state->busy = 1;
        DCFlushRangeNoSync(address, firstSize);
        ARQPostRequest(&lbl_803C7994[0], 0, 0, 1, (u32)address, state->writeCursor, firstSize, fn_800B0580);
        if (secondSize != 0) {
            while (state->busy != 0) {
            }
            state->busy = 1;
            DCFlushRangeNoSync(address + firstSize, secondSize);
            ARQPostRequest(&lbl_803C7994[1], 0, 0, 1, (u32)address + firstSize, state->start, secondSize,
                           fn_800B0580);
        }
    }
}

// .text:0x800B0580 size:0x64
// Finishes a write to the ring: advances the write cursor by writeStep (wrapping at the end),
// updates the total and fill counters and clears the busy flag.
void fn_800B0580(u32 request) {
    lbl_803C79D4.writeCursor += lbl_803C79D4.writeStep;
    if (lbl_803C79D4.writeCursor >= lbl_803C79D4.end) {
        lbl_803C79D4.writeCursor -= lbl_803C79D4.size;
    }
    lbl_803C79D4.totalWritten += lbl_803C79D4.writeStep;
    lbl_803C79D4.filled += lbl_803C79D4.writeStep;
    lbl_803C79D4.busy = 0;
}

// .text:0x800B05E4 size:0x140
// Sets up the stream ring: an ARAM buffer of `aramSize` bytes (-1 = all free ARAM), never more
// than the stream length lbl_803CC1AC, and a main-memory buffer of `bufferSize` bytes; both are
// rounded up to 32. The ring's source range is the loader's buffer.
void fn_800B05E4(s32 aramSize, u32 bufferSize) {
    Gap800AD780State* state = &lbl_803C79D4;
    Gap800AD780Ring* ring = &lbl_803C7A00;

    lbl_803CC1A8 = 0;
    memset(state, 0, sizeof(Gap800AD780State));
    if (aramSize == -1) {
        state->size = (lbl_803CC1AC < data_803C6780.free) ? lbl_803CC1AC : data_803C6780.free;
    } else {
        state->size = (lbl_803CC1AC < (u32)aramSize) ? lbl_803CC1AC : (u32)aramSize;
    }
    state->size = (state->size + 0x1F) & ~0x1F;
    state->start = fn_800A6418(state->size);
    state->writeCursor = state->start;
    state->readCursor = state->start;
    state->end = state->start + state->size;
    ARQSetChunkSize(0x1000);
    ARQFlushQueue();
    bufferSize = (bufferSize + 0x1F) & ~0x1F;
    ring->length = lbl_803C6CF8.size;
    ring->start = lbl_803C6CF8.end - lbl_803C6CF8.size;
    ring->length = lbl_803C6CF8.size;
    ring->block = _OSAllocFromHeap(32, bufferSize);
    ring->end = (u32)ring->block + bufferSize;
    ring->unk14 = (u32)ring->block;
    ring->cursor = (u32)ring->block;
    ring->size = bufferSize;
    ring->remaining = 0;
    ring->consumed = 0;
}

// .text:0x800B0724 size:0xD8
void makeLookAtMatrix(Mtx view, Vec* eye, Vec* up, Vec* target) {
    if (eye->x == target->x && eye->z == target->z) {
        view[0][0] = -1.0f;
        view[0][1] = 0.0f;
        view[0][2] = 0.0f;
        view[0][3] = eye->x;
        if (eye->y - target->y <= 0.0f) {
            view[1][0] = 0.0f;
            view[1][1] = 0.0f;
            view[1][2] = -1.0f;
            view[1][3] = eye->z;
            view[2][0] = 0.0f;
            view[2][1] = -1.0f;
            view[2][2] = 0.0f;
            view[2][3] = eye->y;
        } else {
            view[1][0] = 0.0f;
            view[1][1] = 0.0f;
            view[1][2] = 1.0f;
            view[1][3] = -eye->z;
            view[2][0] = 0.0f;
            view[2][1] = 1.0f;
            view[2][2] = 0.0f;
            view[2][3] = -eye->y;
        }
    } else {
        C_MTXLookAt(view, eye, up, target);
    }
}

// .text:0x800B07FC size:0x38
void soundQuit(void) {
    Gap800AD780Hooks hooks = { SndAlloc, fn_800B0934 };
    sndSetHooks(&hooks);
    sndQuit();
}

// .text:0x800B0834 size:0x100
// Starts the audio hardware and MusyX: the sound heap takes `size` bytes at `memory`, `config`
// (the defaults if NULL) gives the sndInit limits, and the output mode follows the console's
// mono/stereo setting.
void initSound(Gap800AD780SndConfig* config, u8* aiStack, u8* memory, u32 size) {
    Gap800AD780Hooks hooks = { SndAlloc, (void (*)(u8*))SndFree };

    AIInit(aiStack);
    ARInit(NULL, 0);
    ARQInit();
    if (config == NULL) {
        config = &lbl_801112F0;
    }
    lbl_803CBB10->top = (u32)memory;
    lbl_803CBB10->end = (u32)(memory + size);
    lbl_803CBB10->free = (u32)(memory + size) - (u32)memory;
    sndSetHooks(&hooks);
    if (sndInit(config->voices, config->music, config->sfx, config->studios, config->flags, config->aramSize) != 0) {
        OSPanic("sound.c", 0x116, "gYd_MusyXInit()::Failed to sndInit().");
    }
    if (OSGetSoundMode() == 0) {
        sndOutputMode(0);
    } else {
        sndOutputMode(1);
    }
}

// .text:0x800B0934 size:0x4
void fn_800B0934(u8* memory) {
    return;
}

// .text:0x800B0938 size:0x64
// Frees the most recent SndAlloc block (the sound heap is a stack): any other block is a fatal
// error that reports and hangs.
void SndFree(void* ptr) {
    /* Non-matching: registers only (the block end is summed in r0 instead of r3). */
    Gap800AD780SndBlock* block = (Gap800AD780SndBlock*)ptr - 1;
    u32 base = block->base;

    if (base + block->size != lbl_803CBB10->top) {
        OSReport(lbl_800E7CD8);
        for (;;) {
        }
    }
    lbl_803CBB10->top = base;
    lbl_803CBB10->free = lbl_803CBB10->end - lbl_803CBB10->top;
}

// .text:0x800B099C size:0x78
// Allocates `size` bytes (rounded up to 4) from the sound heap at the next 32-byte boundary
// that leaves room for the 8-byte block header; running out is a fatal error that reports and
// hangs.
u8* SndAlloc(u32 size) {
    /* Non-matching: registers only. */
    Gap800AD780SndHeap* heap;
    u32 top;
    u32 end;
    u32 total;
    s32 remaining;
    u8* ptr;

    size = (size + 3) & ~3;
    heap = lbl_803CBB10;
    top = heap->top;
    end = heap->end;
    ptr = (u8*)((top + 0x27) & ~0x1F);
    total = (u32)ptr - top + size;
    size += (u32)ptr; /* now the new top of the heap */
    remaining = end - size;
    if (remaining < 0) {
        OSReport(lbl_800E7CEC);
        for (;;) {
        }
    }
    ((Gap800AD780SndBlock*)ptr - 1)->base = top;
    ((Gap800AD780SndBlock*)ptr - 1)->size = total;
    lbl_803CBB10->free = remaining;
    lbl_803CBB10->top = size;
    return ptr;
}

// .text:0x800B0A14 size:0x48
void fn_800B0A14_removeQueue(void) {
    /* FAKEMATCH: the temporaries make each link load `previous` before `next`. */
    Gap800AD780QueueNode* previous;
    Gap800AD780QueueNode* next;

    if (lbl_803CC1B2 == 0) return;
    previous = lbl_803CC1B8->previous;
    next = lbl_803CC1B8->next;
    previous->next = next;
    previous = lbl_803CC1B8->previous;
    next = lbl_803CC1B8->next;
    next->previous = previous;
    lbl_803CC1B8->active = 0;
    lbl_803CC1B2--;
}

// .text:0x800B0A5C size:0xD0
void fn_800B0A5C_insertQueue(void) {
    return;
}

// .text:0x800B0B2C size:0xBC
// Same reset as resetAllDrawingStructs, then points all six draw-script nodes' callbacks at nop_function.
void resetAllDrawingStructs_tonop(void) {
    /* Non-matching: registers / ordering only. The target loads the pair pointer straight into r5
       with the count right after it and builds the last loop's pointer in r0 then copies it
       (addi r0; mr r4, r0); this source puts that copy on the first loop instead, as
       resetAllDrawingStructs wants. Init order, separate pointer/counter variables, a shared base
       pointer, an inline for the last loop and for/while forms (which unroll) do not move it. */
    s32 count;
    Gap800AD780QueueNode* node;
    node = lbl_803C7A24;
    count = GAP800AD780_DRAW_SCRIPT_COUNT;
    do {
        node[0].previous = NULL;
        node[0].next = &node[1];
        node[0].root = &lbl_80111300;
        node[0].unk_0x10 = 0;
        node[0].unk_0x12 = 0;
        node[1].previous = &node[0];
        node[1].next = NULL;
        node[1].root = &lbl_80111300;
        node[1].unk_0x10 = 0;
        node[1].unk_0x12 = 0xFFFF;
        node += 2;
    } while (--count != 0);
    node = &lbl_803C7A24[GAP800AD780_DRAW_SCRIPT_COUNT * 2];
    count = GAP800AD780_QUEUE_NODE_COUNT - GAP800AD780_DRAW_SCRIPT_COUNT * 2;
    do {
        node->active = 0;
        node++;
    } while (--count != 0);
    lbl_803CC1B2 = 0;
    lbl_803CC1B0 = 0;
    lbl_803CC1B4 = 5;
    node = lbl_803C7A24;
    count = GAP800AD780_DRAW_SCRIPT_COUNT * 2;
    do {
        node->callback = nop_function;
        node++;
    } while (--count != 0);
}

// .text:0x800B0BE8 size:0x98
// Relinks the three draw-script (head, tail) pairs, frees the rest of the node pool and clears the queue state.
void resetAllDrawingStructs(void) {
    s32 count;
    Gap800AD780QueueNode* node;
    node = lbl_803C7A24;
    count = GAP800AD780_DRAW_SCRIPT_COUNT;
    do {
        node[0].previous = NULL;
        node[0].next = &node[1];
        node[0].root = &lbl_80111300;
        node[0].unk_0x10 = 0;
        node[0].unk_0x12 = 0;
        node[1].previous = &node[0];
        node[1].next = NULL;
        node[1].root = &lbl_80111300;
        node[1].unk_0x10 = 0;
        node[1].unk_0x12 = 0xFFFF;
        node += 2;
    } while (--count != 0);
    node = &lbl_803C7A24[GAP800AD780_DRAW_SCRIPT_COUNT * 2];
    count = GAP800AD780_QUEUE_NODE_COUNT - GAP800AD780_DRAW_SCRIPT_COUNT * 2;
    do {
        node->active = 0;
        node++;
    } while (--count != 0);
    lbl_803CC1B2 = 0;
    lbl_803CC1B0 = 0;
    lbl_803CC1B4 = 5;
}

// .text:0x800B0C80 size:0x34
void fn_800B0C80(void (*callback)(void)) {
    s32 count;
    Gap800AD780QueueNode* script;
    if (callback == NULL) callback = nop_function;
    count = GAP800AD780_DRAW_SCRIPT_COUNT;
    script = lbl_803C7A24;
    do {
        script->callback = callback;
        script += 2;
    } while (--count != 0);
}

// .text:0x800B0CB4 size:0x4
void nop_function(void) {
    return;
}

// .text:0x800B0CB8 size:0x70
void RunDrawScripts_with_stack_variables(void) {
    Gap800AD780DrawContext initial;
    Gap800AD780DrawContext context;
    Gap800AD780QueueNode* script;
    lbl_803CC1B8 = &lbl_80111300;
    lbl_80111300.withContext(&initial);
    script = &lbl_803C7A24[lbl_803CC1B0 * 2];
    do {
        lbl_803CC1B8 = script;
        script->withContext(&context);
        script = script->next;
    } while (script != NULL);
}

// .text:0x800B0D28 size:0x10
void fn_800B0D28(s32 value) {
    lbl_803CC1D8[0] = value;
    lbl_803CC1D8[1] = value;
}

// .text:0x800B0D38 size:0x30
void fn_800B0D38(s32 index, void (*callback)(void)) {
    if (index < 0) return;
    if (index >= lbl_803CBB30) return;
    lbl_80111340.previous[index].callback = callback;
    lbl_80111340.current[index].callback = callback;
}

// .text:0x800B0D68 size:0x414
void AllocateSprite(void) {
    return;
}
