#include <string.h>
#include "mssbTypes.h"

// .text 0x8006C100-0x8006C398: one translation unit by its literal pool (docs/splits.md,
// 2026-11-20): derived-rating helpers. A record holds six s16 stat values (+0x00), six stat
// ids (+0x0C), a level id (+0x12) and a count (+0x13); each id picks a cap and a scale factor
// and the totals are clamped to 999 per stat and 9999 overall.

#define STAT_COUNT 6
#define STAT_CAP 999
#define TOTAL_CAP 9999

f32 lbl_801093E8[6] = { 0.29f, 3.3f, 0.3f, 20.0f, 9.1f, 8.3f };
s16 lbl_80109400[8] = { 7000, 6500, 6000, 5500, 5000, 4000, 0, 0 };
s16 lbl_80109410[8] = { 999, 9999, 9999, 9999, 99, 999, 999, 0 };
s16 lbl_803CB8E0[4] = { 999, 600, 200, 0 };
s16 lbl_803CB8E8[4] = { 15, 0, 0, 0 };

// Converts raw stat `id` through its cap and scale factor, clamped to 999.
static inline s16 scaledStat(u8* rec, u8 id) {
    s16 raw = ((s16*)rec)[id - 1];
    s16 value;

    if (raw > lbl_80109410[id]) {
        raw = lbl_80109410[id];
    }
    value = (s16)(raw * lbl_801093E8[id - 1]);
    if (value > STAT_CAP) {
        value = STAT_CAP;
    }
    return value;
}

u8 fn_8006C100(s16 value) {
    u32 i;

    i = 0;
    do {
        if (value >= lbl_80109400[i]) {
            return i;
        }
        i++;
    } while (i < 7);
    return 6;
}

static inline int sumStats(s16* stats) {
    int total = 0;
    s16* p = stats;
    u32 i = 0;

    do {
        i++;
        total += *p;
        p++;
    } while (i < STAT_COUNT);
    total += stats[6];
    total += stats[7];
    if ((s16)total > TOTAL_CAP) {
        total = TOTAL_CAP;
    }
    return total;
}

static inline void fillStats(s16* dst, u8* rec) {
    u32 i;
    s16 level;
    s16 count;

    i = 0;
    do {
        u8 id = rec[0xC + i];

        dst[id - 1] = scaledStat(rec, id);
        i++;
    } while (i < STAT_COUNT);
    level = lbl_803CB8E0[rec[0x12]];
    if (level > STAT_CAP) {
        level = STAT_CAP;
    }
    dst[6] = level;
    count = rec[0x13] * lbl_803CB8E8[0];
    if (count > STAT_CAP) {
        count = STAT_CAP;
    }
    dst[7] = count;
}

int fn_8006C13C(u8* rec) {
    s16 stats[8];

    fillStats(stats, rec);
    return sumStats(stats);
}

int fn_8006C268(s16* stats) {
    int total = 0;
    s16* p = stats;
    u32 i = 0;

    do {
        i++;
        total += *p;
        p++;
    } while (i < STAT_COUNT);
    total += stats[6];
    total += stats[7];
    if ((s16)total > TOTAL_CAP) {
        total = TOTAL_CAP;
    }
    return total;
}

void fn_8006C2B4(s16* dst, u8* rec) {
    u32 i;
    s16 level;
    s16 count;

    i = 0;
    do {
        u8 id = rec[0xC + i];

        dst[id - 1] = scaledStat(rec, id);
        i++;
    } while (i < STAT_COUNT);
    level = lbl_803CB8E0[rec[0x12]];
    if (level > STAT_CAP) {
        level = STAT_CAP;
    }
    dst[6] = level;
    count = rec[0x13] * lbl_803CB8E8[0];
    if (count > STAT_CAP) {
        count = STAT_CAP;
    }
    dst[7] = count;
}

// Clears a record to its defaults: stat ids 1-6 in order and level id 3.
void clearStatRecord(u8* rec) {
    u32 i;

    memset(rec, 0, 0x16);
    i = 0;
    do {
        rec[0xC + i] = i + 1;
        i++;
    } while (i < STAT_COUNT);
    rec[0x12] = 3;
}
