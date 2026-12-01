/* 25 differences. Retail places the backwards-copy pointer setup past the return. */
u16* fn_2_49F7C(u16* text, s32 capacity, u16 code, s32 position) {
    u16* end = text;
    s32 length;
    u16* cursor;
    while (*end != 0x4000) end++;
    length = end - text;
    if (length < position || code == 0x4000 || length + 2 > capacity) return NULL;
    for (cursor = text + length; length >= position; length--, cursor--) {
        cursor[1] = cursor[0];
    }
    text[position] = code;
    return text;
}
