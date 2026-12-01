/* Best pass: four display differences including the branch label, with the same comparisons. */
BOOL fn_2_145C(const u16* first, const u16* second) {
    u32 left, right;
    do {
        left = *first++;
        right = *second++;
        if (left != right) return FALSE;
    } while (right != 0x4000);
    return TRUE;
}
