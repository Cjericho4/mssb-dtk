/* See game__game__rep_1F58.md. Update the owned fn_3_C0D10 prototype to match. */
void fn_3_C0D10(s32 slot, u8 red, u8 green, u8 blue, u8 alpha) {
    u8* second = lbl_3_bss_9D40 + 1;
    s32 offset = slot * 16;
    u8* first = lbl_3_bss_9D40 + offset;
    first[0] = alpha;
    second[offset] = red;
    ((u16*)first)[1] = ((u16*)first)[0];
    ((u32*)first)[1] = ((u32*)first)[0];
    {
        u8* source = first;
        first += 8;
        memcpy(first, source, 8);
    }
    {
        s32 gbOffset = offset + 32;
        u8* gb = lbl_3_bss_9D40 + gbOffset;
        u8* row = (u8*)((u32)lbl_3_bss_9D40 + offset);
        gb[0] = green;
        second[gbOffset] = blue;
        *(u16*)(row + 34) = ((u16*)gb)[0];
        *(u32*)(row + 36) = ((u32*)gb)[0];
        memcpy(row + 40, gb, 8);
    }
    DCStoreRange(lbl_3_bss_9D40, sizeof(lbl_3_bss_9D40));
}
