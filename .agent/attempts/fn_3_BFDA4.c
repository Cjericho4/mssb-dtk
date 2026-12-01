/* Change the rep_1E08.h count argument from u8 to s32. Uses Rep21F8Key from game/rep_21F8.h. */
typedef struct Rep1E08SpriteKey {
    f32 value, waveAmplitude;
    u16 curve : 4;
    u16 frame : 12;
    u8 phase, cycles;
} Rep1E08SpriteKey;

static inline u32 spriteKeyFrame(const Rep1E08SpriteKey* keys, s32 index) {
    return keys[index].frame;
}

f32 fn_3_BFDA4(Rep21F8Key* track, s32 count, s32 duration, u8 cursor, u8* cursorOut, f32 time) {
    Rep1E08SpriteKey* keys = (Rep1E08SpriteKey*)track;
    Rep1E08SpriteKey* next;
    Rep1E08SpriteKey* current;
    f32 span;
    f32 start;
    f32 delta;
    f32 elapsed;
    s32 direction;

    if (cursor < count - 1 && spriteKeyFrame(keys, cursor + 1) <= time) {
        direction = 1;
    } else if (cursor != 0 && spriteKeyFrame(keys, cursor) > time) {
        direction = -1;
    }
    while ((cursor < count - 1 && spriteKeyFrame(keys, cursor + 1) <= time) ||
           (cursor != 0 && spriteKeyFrame(keys, cursor) > time)) {
        cursor += direction;
    }

    if (cursor == count - 1) {
        span = duration - (s32)keys[cursor].frame;
        next = &keys[cursor];
    } else {
        span = (s32)keys[cursor + 1].frame - (s32)keys[cursor].frame;
        next = &keys[cursor + 1];
    }
    current = &keys[cursor];
    start = current->value;
    delta = next->value - start;
    elapsed = time - current->frame;
    switch (current->curve) {
    case 0:
        time = start + delta * elapsed / span;
        break;
    case 2:
        break;
    case 1: {
        f32 amplitude = current->waveAmplitude;
        f32 half = amplitude * lbl_3_rodata_1E64;
        u8 phase = current->phase;
        f32 offset = phase ? half : -half;
        u8 cycles = keys[cursor].cycles;
        if (cycles & 1) {
            if (phase) {
                delta -= amplitude;
            } else {
                delta += amplitude;
            }
        }
        time = half * cos(3.1415927f * (phase + elapsed * cycles / span)) +
               (start + offset + delta * elapsed / span);
        break;
    }
    }
    if (cursorOut != NULL) {
        *cursorOut = cursor;
    }
    return time;
}
