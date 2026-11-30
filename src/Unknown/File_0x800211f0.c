#include "Unknown/File_0x80021308.h"
#include "Unknown/File_0x80021410.h"
#include "musyx/musyx.h"
#include "Unknown/File_0x800219b4.h"
#include "Unknown/sound.h"
#include "Unknown/File_0x800a6304.h"
#include "Unknown/File_0x80062a94.h"
#include "Dolphin/os.h"
#include "Unknown/File_0x800acf14.h"
#include "Unknown/File_0x800b0a14.h"
#include "Unknown/File_0x800a64e0.h"
#include "Unknown/File_0x800a7568.h"
#include "Unknown/dvdsys.h"
#include "static/UnknownHomes_Static.h"

// 0x800211F0-0x80021AA0: the sound-setup translation unit, one unit by its .data
// order (docs/splits.md, 2026-11-21): the former File_0x80021308.c,
// File_0x80021410.c and File_0x800219b4.c plus unowned functions that have no
// C yet.

extern SND_HOOKS lbl_803CB7D8;
extern u8 lbl_80118740[0x40000];
extern void* lbl_803CBC40;
extern u32 lbl_800EFBC0[10];
extern u8 audioFileTable[];

/* Header of a loaded audio group file: four offsets (relocated to pointers once loaded)
 * that sndPushGroup takes. */
typedef struct AudioGroupHeader {
    /* 0x00 */ void* projectData;
    /* 0x04 */ u32 _04;
    /* 0x08 */ void* sampleDir;
    /* 0x0C */ u32 _0C;
    /* 0x10 */ void* pool;
    /* 0x14 */ u32 _14;
    /* 0x18 */ void* samples;
} AudioGroupHeader;

/* Request handed to fn_80022CB4 (the ARAM load queue) for one audio group file. */
typedef struct AudioGroupRequest {
    /* 0x00 */ u32 fileIndex;
    /* 0x04 */ void (*onLoaded)(struct AudioGroupRequest*);
    /* 0x08 */ u8* status; // u16 at +0x10 is set to 1 when the file is ready
} AudioGroupRequest;

extern u32 sndPushGroup(void* prjData, s32 groupId, void* samples, void* sdir, void* pool);
extern BOOL fn_80022CB4(void* src, void* dest, s32 kind, u32 param, void (*callback)(void*, void*, void*), void* key);

static inline void relocateAudioGroup(AudioGroupHeader* h) {
    h->projectData = (u8*)h->projectData + (u32)h;
    h->sampleDir = (u8*)h->sampleDir + (u32)h;
    h->pool = (u8*)h->pool + (u32)h;
    h->samples = (u8*)h->samples + (u32)h;
}

u8 fn_800211F0(void) {
    return lbl_800EFBC0[6];
}

void fn_80021204(void) {
    inningSetting._pad_23[0] = audioFileDescriptors.enableMusic;
    inningSetting._pad_23[1] = audioFileDescriptors.soundMode;
}

void fn_80021228(u8 mode) {
    audioFileDescriptors._397 = mode ? mode : 1;
    audioFileDescriptors.soundMode = mode;
    sndOutputMode(mode);
    OSSetSoundMode(audioFileDescriptors.soundMode != OS_SOUND_MODE_MONO);
}

void fn_8002128C(u8 mode) {
    audioFileDescriptors._397 = mode ? mode : 1;
    if (OSGetSoundMode() == OS_SOUND_MODE_MONO) {
        mode = SND_OUTPUTMODE_MONO;
    } else if (mode != SND_OUTPUTMODE_SURROUND) {
        mode = SND_OUTPUTMODE_STEREO;
    }
    audioFileDescriptors.soundMode = mode;
    sndOutputMode(mode);
}

void soundOrMusicRelated(void) {
    lbl_803CBC40 = lbl_80118740;
    sndSetHooks(&lbl_803CB7D8);
    audioFileDescriptors.reverb.tempDisableFX = FALSE;
    audioFileDescriptors.reverb.time = 2.0f;
    audioFileDescriptors.reverb.preDelay = 0.1f;
    audioFileDescriptors.reverb.damping = 0.5f;
    audioFileDescriptors.reverb.coloration = 1.0f;
    audioFileDescriptors.reverb.crosstalk = 0.0f;
    audioFileDescriptors.reverb.mix = 0.8f;
    sndAuxCallbackPrepareReverbHI(&audioFileDescriptors.reverb);
    audioFileDescriptors.chorus.baseDelay = 5;
    audioFileDescriptors.chorus.variation = 0;
    audioFileDescriptors.chorus.period = 500;
    sndAuxCallbackPrepareChorus(&audioFileDescriptors.chorus);
    sndSetAuxProcessingCallbacks(SND_STUDIO_DEFAULT, sndAuxCallbackReverbHI, &audioFileDescriptors.reverb, 0xFF, 0,
                                 sndAuxCallbackChorus, &audioFileDescriptors.chorus, 0xFF, 0);
}

void fn_800213F4(void) {
}

void fn_800213F8(u32 size) {
    lbl_803CBC40 = (u8*)lbl_803CBC40 + ((size + 0x1F) & ~0x1F);
}

static inline BOOL popSoundGroup(void) {
    if (sndPopGroup() == FALSE) {
        return FALSE;
    }
    audioFileDescriptors.pushedGroupCount--;
    return TRUE;
}

BOOL maybeLoadsGameSoundFiles(void) {
    s8 i;

    for (i = (s8)audioFileDescriptors.pushedGroupCount - 1; i > 0; i--) {
        if (!popSoundGroup()) {
            return FALSE;
        }
    }
    return TRUE;
}

void fn_8002149C(s32 index) {
    fn_800ACFB0(audioFileDescriptors.files[index + 1]);
}

BOOL fn_800214D0(void) {
    return popSoundGroup();
}

BOOL fn_80021518(s32 groupId, AudioGroupHeader* header) {
    if (!sndPushGroup(header->projectData, groupId, header->samples, header->sampleDir, header->pool)) {
        return FALSE;
    }
    audioFileDescriptors._340[audioFileDescriptors.pushedGroupCount++] = groupId;
    return TRUE;
}

BOOL fn_8002158C(void) {
    AudioGroupHeader* header = audioFileDescriptors.files[1];

    if (sndPushGroup(header->projectData, 0x1E, header->samples, header->sampleDir, header->pool)) {
        audioFileDescriptors._340[audioFileDescriptors.pushedGroupCount++] = 0x1E;
    }
    return FALSE;
}

void fn_80021650(void* src, void* dest, AudioGroupRequest* request);

void fn_800215F8(AudioGroupRequest* request) {
    *(u16*)(request->status + 0x10) = 0;
    fn_80022CB4(audioFileTable + request->fileIndex * 16, NULL, 1, 0, (void (*)(void*, void*, void*))fn_80021650, request);
}

void fn_80021650(void* src, void* dest, AudioGroupRequest* request) {
    AudioGroupHeader** slot = (AudioGroupHeader**)&audioFileDescriptors.files[request->fileIndex];

    *++slot = dest;
    relocateAudioGroup(*slot);
    request->onLoaded(request);
    fn_800ACF78(*slot, (u8*)(*slot)->samples - (u8*)*slot);
    *(u16*)(request->status + 0x10) = 1;
}

void audioFileLoaderTask(void);

void fn_800216F8(u8 fileIndex, void* callback) {
    DrawingSceneStruct* item = insertGraphicDrawingFunction(audioFileLoaderTask, 1);

    ((u8*)item)[0x18] = 0;
    ((u8*)item)[0x19] = fileIndex;
    *(void**)((u8*)item + 0x14) = callback;
    currentDrawingItem->state = 0;
}

void audioFileLoaderTask(void) {
    DrawingSceneStruct* item = currentDrawingItem;
    u8* it = (u8*)item;
    AudioGroupHeader* header;

    switch (it[0x18]) {
    case 0:
        if (it[0x19] == 1) {
            if (audioFileDescriptors._399[0] != 0) {
                audioFileDescriptors.files[it[0x19] + 1] = ARAMTransfer(audioFileTable + it[0x19] * 16, 0, 3, 0xB44000);
            } else {
                audioFileDescriptors.files[it[0x19] + 1] = ARAMTransfer(audioFileTable + it[0x19] * 16, 0, 1, 0);
            }
        } else {
            audioFileDescriptors.files[it[0x19] + 1] = ARAMTransfer(audioFileTable + it[0x19] * 16, 0, 1, 0);
        }
        it[0x18] = 1;
        break;
    case 1:
        if (lbl_803C6CF8.cancel.bytes[1] != 1) {
            break;
        }
        if (gDataDecompressorValues.ShouldWriteDataFlag != 0) {
            break;
        }
        header = audioFileDescriptors.files[it[0x19] + 1];
        relocateAudioGroup(header);
        it[0x18] = 2;
        it[0x1A] = 0;
        /* fall through */
    case 2:
        if ((*(s32 (**)(u8*))(it + 0x14))(it + 0x1A) == 0) {
            header = audioFileDescriptors.files[it[0x19] + 1];
            fn_800ACF78(header, (u8*)header->samples - (u8*)header);
            *(u16*)((u8*)item->currentDrawingItem + 0x10) = 1;
            removeCurrentDrawingItem();
        }
        break;
    }
}

void fn_80021954(AudioGroupHeader** slot) {
    fn_800ACF78(*slot, (u8*)(*slot)->samples - (u8*)*slot);
}

void fn_80021980(AudioGroupHeader* header) {
    relocateAudioGroup(header);
}

extern u8 lbl_80158740[0x4000];
extern u8 lbl_8015C740[0x21BE0];
extern u8 lbl_800EFBB4[0xC];

void f_initSound(void) {
    u8 mode;

    *(u32*)lbl_80158740 = 0xABF16D9C;
    lbl_80158740[0] = 'S';
    lbl_80158740[1] = 'N';
    lbl_80158740[2] = 'D';
    lbl_80158740[3] = '@';
    initSound((SndConfig*)lbl_800EFBB4, NULL, lbl_8015C740, sizeof(lbl_8015C740));
    jukeboxStop();
    fn_800A648C();
    mode = OSGetSoundMode();
    audioFileDescriptors._397 = mode == OS_SOUND_MODE_MONO ? 1 : mode;
    audioFileDescriptors.soundMode = mode;
    sndOutputMode(mode);
    OSSetSoundMode(audioFileDescriptors.soundMode != OS_SOUND_MODE_MONO);
    sndVolume(audioFileDescriptors.musicVolume, 0, SND_MUSIC_VOLGROUPS);
    sndVolume(audioFileDescriptors.fxVolume, 0, SND_FX_VOLGROUPS);
}
