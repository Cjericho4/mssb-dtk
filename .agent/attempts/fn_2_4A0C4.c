/* Nine differences. The control-code comparison and branch back to the start still differ. */
s32 fn_2_4A0C4(const u16* first, const u16* second) {
    for (;;) {
        s32 a = *first;
        s32 b;
        s32 difference;
        if ((a & 0xC000) - 0xC000 == 0) return -1;
        b = *second;
        if ((b & 0xC000) - 0xC000 == 0) return 1;
        if (a == 0x4000 && b == 0x4000) break;
        if (a == 0x4000) return -1;
        if (b == 0x4000) return 1;
        difference = a - b;
        if (difference != 0) return difference;
        first++;
        second++;
    }
    return 0;
}
