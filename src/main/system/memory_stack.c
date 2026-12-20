#include "main/system/memory_stack.h"

#define HEADER(block) ((MemoryStackHeader*)(block) - 1)
#define ROUND_UP4(n) (((n) + 3) & ~3)

MemoryStack memoryUsedOrStorage;

void freeAlignedMemoryBlock(void* block) {
    memoryUsedOrStorage.hi = HEADER(block)->prevEnd;
    memoryUsedOrStorage.freeSize = memoryUsedOrStorage.hi - memoryUsedOrStorage.lo;
}

void* allocateAlignedMemoryBlock(int alignment, int size) {
    u8* hi = memoryUsedOrStorage.hi;
    u8* block = (u8*)((u32)(hi - ROUND_UP4(size)) & -alignment);
    u8* newHi = block - sizeof(MemoryStackHeader);
    s32 freeSize = newHi - memoryUsedOrStorage.lo;
    MemoryStackHeader* header = HEADER(block);

    header->prevEnd = hi;
    header->size = hi - newHi;
    memoryUsedOrStorage.freeSize = freeSize;
    memoryUsedOrStorage.hi = newHi;
    return block;
}

void resizeMemoryBlock(void* block, int size) {
    u8* prev = HEADER(block)->prevEnd;
    s32 blockSize;

    size = ROUND_UP4(size);
    blockSize = (u8*)block - prev;
    size += blockSize;
    blockSize = size;
    memoryUsedOrStorage.lo = prev + blockSize;
    memoryUsedOrStorage.freeSize = memoryUsedOrStorage.hi - memoryUsedOrStorage.lo;
    HEADER(block)->size = blockSize;
}

void freeMemoryBlock(void* block) {
    memoryUsedOrStorage.lo = HEADER(block)->prevEnd;
    memoryUsedOrStorage.freeSize = memoryUsedOrStorage.hi - memoryUsedOrStorage.lo;
}

void* _OSAllocFromHeap(s32 alignment, s32 size) {
    u32 rounded;
    u8* lo;
    u8* block;
    s32 used;
    s32 freeSize;
    MemoryStackHeader* header;

    rounded = ROUND_UP4(size);
    lo = memoryUsedOrStorage.lo;
    block = (u8*)(-alignment & ((u32)lo + alignment + (sizeof(MemoryStackHeader) - 1)));
    used = block - lo;
    used += rounded;
    rounded += (u32)block;
    freeSize = memoryUsedOrStorage.hi - (u8*)rounded;
    header = HEADER(block);
    header->prevEnd = lo;
    header->size = used;
    memoryUsedOrStorage.freeSize = freeSize;
    memoryUsedOrStorage.lo = (u8*)rounded;
    return block;
}

void setMemoryStackHi(void* hi) {
    memoryUsedOrStorage.hi = hi;
    memoryUsedOrStorage.freeSize = memoryUsedOrStorage.hi - memoryUsedOrStorage.lo;
}

void setMemoryStackLo(void* lo) {
    memoryUsedOrStorage.lo = lo;
    memoryUsedOrStorage.freeSize = memoryUsedOrStorage.hi - memoryUsedOrStorage.lo;
}

void setMemoryStackRange(int lo, int hi) {
    memoryUsedOrStorage.lo = (u8*)lo;
    memoryUsedOrStorage.hi = (u8*)hi;
    memoryUsedOrStorage.freeSize = hi - lo;
}
