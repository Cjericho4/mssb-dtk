#include "main/sound/File_0x80021308.h"
#include "main/sound/File_0x80021410.h"
#include "musyx/musyx.h"
#include "main/sound/File_0x800219b4.h"
#include "main/sound/sound.h"
#include "main/file/File_0x800a6304.h"
#include "main/sound/File_0x80062a94.h"
#include "Dolphin/os.h"
#include "main/system/memory_stack.h"
#include "main/system/scene_task_list.h"
#include "main/file/disk_read.h"
#include "main/file/dvd_cancel.h"
#include "main/file/dvdsys.h"
#include "static/UnknownHomes_Static.h"
#include "game/match_setup/match_loading.h"

// 0x800211F0-0x80021AA0: the sound-setup translation unit, one unit by its .data
// order (docs/splits.md, 2026-11-21): the former File_0x80021308.c,
// File_0x80021410.c and File_0x800219b4.c plus unowned functions that have no
// C yet.

void* sndHookMalloc(u32 size);
void sndHookFree(void* addr);

MatchFileDescriptor audioFileTable[48] = {
    {0, 0x2B060, 0x07742000, 0x2B060},
    {0, 0x415EA0, 0x0776D800, 0x415EA0},
    {0, 0x103340, 0x07B83800, 0x103340},
    {0, 0x29D520, 0x07C87000, 0x29D520},
    {0, 0x1364E0, 0x07F24800, 0x1364E0},
    {0, 0x2BB40, 0x0805B000, 0x2BB40},
    {0, 0x28800, 0x08087000, 0x28800},
    {0, 0x3DC00, 0x080AF800, 0x3DC00},
    {0, 0x39DC0, 0x080ED800, 0x39DC0},
    {0, 0x22260, 0x08127800, 0x22260},
    {0, 0x1B180, 0x0814A000, 0x1B180},
    {0, 0x21140, 0x08165800, 0x21140},
    {0, 0x2E080, 0x08187000, 0x2E080},
    {0, 0x29500, 0x081B5800, 0x29500},
    {0, 0x2FEA0, 0x081DF000, 0x2FEA0},
    {0, 0x2D360, 0x0820F000, 0x2D360},
    {0, 0x39DC0, 0x0823C800, 0x39DC0},
    {0, 0xF760, 0x08276800, 0xF760},
    {0, 0x23EA0, 0x08286000, 0x23EA0},
    {0, 0x26600, 0x082AA000, 0x26600},
    {0, 0x1D8C0, 0x082D0800, 0x1D8C0},
    {0, 0x21DE0, 0x082EE800, 0x21DE0},
    {0, 0x35100, 0x08310800, 0x35100},
    {0, 0x16F40, 0x08346000, 0x16F40},
    {0, 0x246A0, 0x0835D000, 0x246A0},
    {0, 0x13240, 0x08381800, 0x13240},
    {0, 0x2CB20, 0x08395000, 0x2CB20},
    {0, 0x20BE0, 0x083C2000, 0x20BE0},
    {0, 0x1D020, 0x083E3000, 0x1D020},
    {0, 0x190E0, 0x08400800, 0x190E0},
    {0, 0x26280, 0x0841A000, 0x26280},
    {0, 0x217A0, 0x08440800, 0x217A0},
    {0, 0x1A000, 0x08462000, 0x1A000},
    {0, 0x291C0, 0x0847C000, 0x291C0},
    {0, 0x16BA0, 0x084A5800, 0x16BA0},
    {0, 0x1A500, 0x084BC800, 0x1A500},
    {0, 0x1A060, 0x084D7000, 0x1A060},
    {0, 0x334600, 0x084F1800, 0x334600},
    {0, 0x1B65E0, 0x08826000, 0x1B65E0},
    {0, 0x47F20, 0x089DC800, 0x47F20},
    {0, 0x353E0, 0x08A24800, 0x353E0},
    {0, 0x20FA0, 0x08A5A000, 0x20FA0},
    {0, 0x444E0, 0x08A7B000, 0x444E0},
    {0, 0x145C0, 0x08ABF800, 0x145C0},
    {0, 0x44CA0, 0x08AD4000, 0x44CA0},
    {0, 0x10F6A0, 0x08B19000, 0x10F6A0},
    {0, 0x1622E0, 0x08C28800, 0x1622E0},
    {0, 0xEBF80, 0x08D8B000, 0xEBF80},
};

AudioFileDescriptors audioFileDescriptors = {
    {0},
    {0},
    {0},
    {0},
    {0},
    0,
    0x7F,
    0x7F,
    {0x7F, 0x7F, 0x7F},
    OS_SOUND_MODE_STEREO,
    1,
    TRUE,
};

u8 lbl_800EFBA4[0x10] = {0x46, 0x6E, 0x6E, 0x6E, 0x7F, 0x7F, 0x64, 0x64, 0x5A, 0x50, 0x64, 0x6E, 0x50};

SndConfig lbl_800EFBB4 = {64, 48, 16, 1, 1, 0x800000};

u32 lbl_800EFBC0[10] = {200000, 10000, 50000, 100000, 0, 80000, 127, 0, 120, 0};

SND_HOOKS sndHooks = {sndHookMalloc, sndHookFree};

u8 lbl_8015C740[0x21BE0];
u8 lbl_80158740[0x4000];
u8 sndHeapBuffer[0x40000];
void* sndHeapCursor;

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

/* Request handed to queueFileLoad (the ARAM load queue) for one audio group file. */
typedef struct AudioGroupRequest {
    /* 0x00 */ u32 fileIndex;
    /* 0x04 */ void (*onLoaded)(struct AudioGroupRequest*);
    /* 0x08 */ u8* status; // u16 at +0x10 is set to 1 when the file is ready
} AudioGroupRequest;

extern u32 sndPushGroup(void* prjData, s32 groupId, void* samples, void* sdir, void* pool);
extern BOOL queueFileLoad(void* src, void* dest, s32 kind, u32 param, void (*callback)(void*, void*, void*), void* key);

static inline void relocateAudioGroup(AudioGroupHeader* h) {
    h->projectData = (u8*)h->projectData + (u32)h;
    h->sampleDir = (u8*)h->sampleDir + (u32)h;
    h->pool = (u8*)h->pool + (u32)h;
    h->samples = (u8*)h->samples + (u32)h;
}

u8 fn_800211F0(void) {
    return lbl_800EFBC0[6];
}

void saveSoundSettings(void) {
    inningSetting._pad_23[0] = audioFileDescriptors.enableMusic;
    inningSetting._pad_23[1] = audioFileDescriptors.soundMode;
}

void setSoundOutputMode(u8 mode) {
    audioFileDescriptors._397 = mode ? mode : 1;
    audioFileDescriptors.soundMode = mode;
    sndOutputMode(mode);
    OSSetSoundMode(audioFileDescriptors.soundMode != OS_SOUND_MODE_MONO);
}

void restoreSoundOutputMode(u8 mode) {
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
    sndHeapCursor = sndHeapBuffer;
    sndSetHooks(&sndHooks);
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

void sndHookFree(void* addr) {
}

void* sndHookMalloc(u32 size) {
    void* block = sndHeapCursor;

    sndHeapCursor = (u8*)block + ((size + 0x1F) & ~0x1F);
    return block;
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

void freeAudioFile(s32 index) {
    freeMemoryBlock(audioFileDescriptors.files[index]);
}

BOOL popSoundGroupChecked(void) {
    return popSoundGroup();
}

BOOL pushSoundGroup(s32 groupId, AudioGroupHeader* header) {
    if (!sndPushGroup(header->projectData, groupId, header->samples, header->sampleDir, header->pool)) {
        return FALSE;
    }
    audioFileDescriptors._340[audioFileDescriptors.pushedGroupCount++] = groupId;
    return TRUE;
}

BOOL pushCommonSoundGroup(void) {
    AudioGroupHeader* header = audioFileDescriptors.files[0];

    if (sndPushGroup(header->projectData, 0x1E, header->samples, header->sampleDir, header->pool)) {
        audioFileDescriptors._340[audioFileDescriptors.pushedGroupCount++] = 0x1E;
    }
    return FALSE;
}

void onAudioGroupLoaded(void* src, void* dest, AudioGroupRequest* request);

void requestAudioGroupLoad(AudioGroupRequest* request) {
    *(u16*)(request->status + 0x10) = 0;
    queueFileLoad(&audioFileTable[request->fileIndex], NULL, 1, 0, (void (*)(void*, void*, void*))onAudioGroupLoaded, request);
}

void onAudioGroupLoaded(void* src, void* dest, AudioGroupRequest* request) {
    AudioGroupHeader** slot = (AudioGroupHeader**)audioFileDescriptors.files + request->fileIndex;

    *slot = dest;
    relocateAudioGroup(*slot);
    request->onLoaded(request);
    resizeMemoryBlock(*slot, (u8*)(*slot)->samples - (u8*)*slot);
    *(u16*)(request->status + 0x10) = 1;
}

void audioFileLoaderTask(void);

void startAudioFileLoaderTask(u8 fileIndex, void* callback) {
    DrawingSceneStruct* item = insertSceneTask(audioFileLoaderTask, 1);

    ((u8*)item)[0x18] = 0;
    ((u8*)item)[0x19] = fileIndex;
    *(void**)((u8*)item + 0x14) = callback;
    currentDrawingItem->state = 0;
}

void audioFileLoaderTask(void) {
    DrawingSceneStruct* item = currentDrawingItem;
    u8* it = (u8*)item;
    AudioGroupHeader* header;
    AudioGroupHeader** slot;

    switch (it[0x18]) {
    case 0:
        if (it[0x19] == 1) {
            if (audioFileDescriptors._399[0] != 0) {
                audioFileDescriptors.files[it[0x19]] = ARAMTransfer(&audioFileTable[it[0x19]], 0, 3, 0xB44000);
            } else {
                audioFileDescriptors.files[it[0x19]] = ARAMTransfer(&audioFileTable[it[0x19]], 0, 1, 0);
            }
        } else {
            audioFileDescriptors.files[it[0x19]] = ARAMTransfer(&audioFileTable[it[0x19]], 0, 1, 0);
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
        header = audioFileDescriptors.files[it[0x19]];
        relocateAudioGroup(header);
        it[0x18] = 2;
        it[0x1A] = 0;
        /* fall through */
    case 2:
        if ((*(s32 (**)(u8*))(it + 0x14))(it + 0x1A) == 0) {
            slot = (AudioGroupHeader**)&audioFileDescriptors.files[it[0x19]];
            resizeMemoryBlock(*slot, (u8*)(*slot)->samples - (u8*)*slot);
            *(u16*)((u8*)item->currentDrawingItem + 0x10) = 1;
            removeCurrentDrawingItem();
        }
        break;
    }
}

void trimAudioGroupToSamples(AudioGroupHeader** slot) {
    resizeMemoryBlock(*slot, (u8*)(*slot)->samples - (u8*)*slot);
}

void relocateAudioGroupHeader(AudioGroupHeader* header) {
    relocateAudioGroup(header);
}


void f_initSound(void) {
    u8 mode;

    *(u32*)lbl_80158740 = 0xABF16D9C;
    lbl_80158740[0] = 'S';
    lbl_80158740[1] = 'N';
    lbl_80158740[2] = 'D';
    lbl_80158740[3] = '@';
    initSound(&lbl_800EFBB4, NULL, lbl_8015C740, sizeof(lbl_8015C740));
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
