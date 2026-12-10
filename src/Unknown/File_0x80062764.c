#include "Unknown/File_0x800628d4.h"
#include "Unknown/mb_subfunc.h"
#include "static/UnknownHomes_Static.h"
#include "Unknown/File_0x80021410.h"
#include "Unknown/File_0x80062a94.h"

// 0x80062764-0x80062948: one translation unit by its .data (docs/splits.md,
// 2026-11-21): menu sound helpers (draw-item registration, audio group pushes, per-id
// sound-effect start) and playPlayerSelectedSound.

typedef struct DrawItemRequest {
    /* 0x00 */ s32 id;
    /* 0x04 */ void (*callback)(void);
    /* 0x08 */ void* item;
} DrawItemRequest;

void fn_8006282C(void);

// Per-character menu voice volumes (0x7F = full).
u8 lbl_80108B18[0x24] = {
    0x6E, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F,
    0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F,
    0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x00, 0x00,
};

// Per-sound-effect volumes for fn_80062890.
u8 lbl_80108B3C[0x48] = {
    0x4B, 0x7F, 0x46, 0x7F, 0x6B, 0x7F, 0x64, 0x6B, 0x75, 0x75, 0x7F, 0x5C,
    0x7F, 0x7F, 0x7F, 0x6B, 0x7F, 0x64, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F,
    0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x73, 0x7F, 0x7F, 0x7F, 0x7F,
    0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F,
    0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x6B, 0x69, 0x75, 0x7F, 0x7F, 0x7F,
    0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x00, 0x00, 0x00,
};

DrawItemRequest lbl_80108B84 = { 0x25, fn_8006282C, NULL };

extern u16 lbl_80108DF4[0x22];
extern u16 lbl_80108E38[];
extern void fn_800215F8(void* request);
extern void fn_80021518(s32 id, void* block);

void fn_80062764(void* item) {
    lbl_80108B84.item = item;
    fn_800215F8(&lbl_80108B84);
}

BOOL fn_80062794(SND_VOICEID voice) {
    return sndFXCheck(voice) != SND_ID_ERROR;
}

int pushDictionaryAudioGroup(void) {
    fn_80021518(0, audioFileDescriptors.files[5]);
    return 0;
}

int fn_800627F8(void) {
    fn_80021518(0x31, audioFileDescriptors.files[0x27]);
    return 0;
}

void fn_8006282C(void) {
    fn_80021518(0x20, audioFileDescriptors.files[0x26]);
}

int fn_8006285C(void) {
    fn_80021518(0x20, audioFileDescriptors.files[0x26]);
    return 0;
}

SND_VOICEID fn_80062890(int index) {
    return sndFXStartEx(lbl_80108E38[index], lbl_80108B3C[index], 0x3F, SND_STUDIO_DEFAULT);
}

static inline SND_VOICEID startMenuVoice(u8* vol, u16 id) {
    SND_VOICEID voice = sndFXStartEx(id, *vol, 0x3F, SND_STUDIO_DEFAULT);
    sndFXCtrl(voice, 0x5B, 0);
    return voice;
}

SND_VOICEID playPlayerSelectedSound(int charID) {
    Static_Stats_Tables.unk48AE = 1;
    return startMenuVoice(lbl_80108B18, lbl_80108DF4[findCharacterID(charID)]);
}

// Asks fn_8006295C to stop the second menu voice.
void fn_80062948(void) {
    menuMusic.stopping2 = TRUE;
}
