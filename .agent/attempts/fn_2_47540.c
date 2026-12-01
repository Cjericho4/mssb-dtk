/* 21 register differences. Bank sizes, alignment and four actor buffers agree. */
typedef struct MenusPreviewBanks {
    u8* slots[5];
} MenusPreviewBanks;

void fn_2_47540(void) {
    u32 size3 = 0;
    u32 size2 = 0;
    u32 size5 = 0;
    u32 size4 = 0;
    s32 i;
    u8* buffer;
    for (i = 0; i < 4; i++) {
        MenusAnimationResource* row = &lbl_2_data_12EC0[i * 19];
        u32 size = row[4].size & 0x0FFFFFFF;
        if (size4 < size) size4 = size;
        size = row[3].size & 0x0FFFFFFF;
        if (size3 < size) size3 = size;
        size = row[5].size & 0x0FFFFFFF;
        if (size5 < size) size5 = size;
        size = row[2].size & 0x0FFFFFFF;
        if (size2 < size) size2 = size;
    }
    g_hugeAnimStruct.field114_0x2c98 = size4 = (size4 + 31) & ~31;
    g_hugeAnimStruct.field113_0x2c94 = size3 = (size3 + 31) & ~31;
    g_hugeAnimStruct.field115_0x2c9c = size5 = (size5 + 31) & ~31;
    g_hugeAnimStruct.field112_0x2c90 = size2 = (size2 + 31) & ~31;
    buffer = _OSAllocFromHeap(32, 4 * (size4 + (size3 + size5 + size2)));
    g_hugeAnimStruct.animBankPtr = (struct AnimBank*)buffer;
    for (i = 0; i < 4; i++) {
        ((MenusPreviewBanks*)&g_hugeAnimStruct.field135_0x2cec)[i].slots[0] = buffer;
        buffer += size4;
        ((MenusPreviewBanks*)&g_hugeAnimStruct.field135_0x2cec)[i].slots[1] = buffer;
        buffer += size3;
        ((MenusPreviewBanks*)&g_hugeAnimStruct.field135_0x2cec)[i].slots[2] = buffer;
        buffer += size5;
        ((MenusPreviewBanks*)&g_hugeAnimStruct.field135_0x2cec)[i].slots[3] = buffer;
        buffer += size2;
        g_hugeAnimStruct.fielderStructs[i].slots[0] = NULL;
        g_hugeAnimStruct.fielderStructs[i].slots[3] = NULL;
        g_hugeAnimStruct.fielderStructs[i].slots[4] = NULL;
        g_hugeAnimStruct.fielderStructs[i].slots[1] = NULL;
        g_hugeAnimStruct.fielderStructs[i].slots[2] = NULL;
    }
}
