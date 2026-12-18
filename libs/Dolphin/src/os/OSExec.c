#include "Dolphin/os.h"
#include "stl/stdio.h"
#include "string.h"
#include "Dolphin/hw_regs.h"

static int Prepared;
static int CachedApploaderAddr;

#define ARG_SIZE 0x2000
BOOL PackArgs(void *arglist, int argc, char *argv[])
{
    long numArgs;
    char *pArgList;
    char *ptr;
    char **list;
    u32 i;

    pArgList = (char *)arglist;
    memset(pArgList, 0, ARG_SIZE);

    if (!argc)
    {
        ((u32 *)pArgList)[2] = 0;
    }
    else
    {
        numArgs = argc;
        ptr = pArgList + ARG_SIZE;

        while (--argc >= 0)
        {
            ptr -= strlen(argv[argc]) + 1;
            strcpy(ptr, argv[argc]);
            argv[argc] = (char *)(ptr - pArgList);
        }

        ptr = (char *)pArgList + ROUND_DOWN(ptr - pArgList, 4);
        ptr -= (numArgs + 1) * 4;
        list = (char **)ptr;

        for (i = 0; i < numArgs + 1; i++)
            list[i] = argv[i];

        ptr -= sizeof(int);
        *(int *)ptr = numArgs;

        ((u32 *)pArgList)[2] = ptr - pArgList;
    }

    return TRUE;
}

typedef void (*runFunc)(void);
#ifdef __MWERKS__ // clang-format off
ASM void Run(register runFunc v)
{
    fralloc    
    bl ICFlashInvalidate
    sync
    isync
    mtlr v
    blr
}
#endif // clang-format on

typedef struct
{
    u32 valid;
    u32 restartCode;
    u32 bootDol;
    void *regionStart;
    void *regionEnd;
    BOOL argsUseDefault;
    void *argsAddr;
} OSExecParams;

extern OSExecParams *__OSExecParams AT_ADDRESS(0x800030F0);
extern s32 __OSAppLoaderOffset AT_ADDRESS(0x800030F4);

static void __OSSetExecParams(const OSExecParams *params, OSExecParams *addr);

static void StartDol(const OSExecParams *params, void *entry)
{
    OSExecParams *paramsWork = OSAllocFromArenaLo(sizeof(OSExecParams), 1);

    __OSSetExecParams(params, paramsWork);
    __PIRegs[9] = 7;

    OSDisableInterrupts();
    Run((runFunc)entry);
}

static void ReadDisc(void *addr, s32 length, s32 offset)
{
    DVDCommandBlock block;

    DVDReadAbsAsyncPrio(&block, addr, length, offset, NULL, 0);

    while (DVDGetCommandBlockStatus(&block))
    {
        if (!DVDCheckDisk())
        {
            __OSDoHotReset(0);
        }
    }
}

void Callback(s32 result, DVDCommandBlock *block)
{
    Prepared = TRUE;
}

static BOOL IsStreamEnabled(void)
{
    if (DVDGetCurrentDiskID()->streaming)
    {
        return TRUE;
    }

    return FALSE;
}

void __OSGetExecParams(OSExecParams *params)
{
    if (0x80000000 <= (u32)__OSExecParams)
    {
        memcpy(params, __OSExecParams, sizeof(OSExecParams));
    }
    else
    {
        params->valid = FALSE;
    }
}

static void __OSSetExecParams(const OSExecParams *params, OSExecParams *addr)
{
    memcpy(addr, params, sizeof(OSExecParams));
    __OSExecParams = addr;
}

static void StopStreaming(void)
{
    DVDCommandBlock block;

    if (!__OSIsGcam && IsStreamEnabled())
    {
        AISetStreamVolLeft(0);
        AISetStreamVolRight(0);
        DVDCancelStreamAsync(&block, NULL);

        while (DVDGetCommandBlockStatus(&block))
        {
            if (!DVDCheckDisk())
            {
                __OSDoHotReset(0);
            }
        }

        AISetStreamPlayState(0);
    }
}

static int GetApploaderPosition(void)
{
    u32 *tgcHeader;
    s32 apploaderOffsetInTGC;

    if (CachedApploaderAddr != 0)
    {
        return CachedApploaderAddr;
    }

    if (__OSAppLoaderOffset != 0)
    {
        tgcHeader = OSAllocFromArenaLo(0x40, 32);
        ReadDisc(tgcHeader, 0x40, __OSAppLoaderOffset);
        apploaderOffsetInTGC = tgcHeader[14];
        CachedApploaderAddr = __OSAppLoaderOffset + apploaderOffsetInTGC;
    }
    else
    {
        CachedApploaderAddr = 0x2440;
    }
    return CachedApploaderAddr;
}

typedef struct
{
    char date[16];
    u32 entry;
    u32 size;
    u32 rebootSize;
    u32 reserved;
} OSAppLoaderHeader;

typedef void (*AppInitFunc)(void (*report)(const char *, ...));
typedef BOOL (*AppGetNextFunc)(void **addr, u32 *length, u32 *offset);
typedef void *(*AppGetEntryFunc)(void);
typedef void (*AppEntryFunc)(AppInitFunc *init, AppGetNextFunc *getNext, AppGetEntryFunc *getEntry);

#define APPLOADER_ADDR ((void *)0x81200000)

static OSAppLoaderHeader *LoadApploader(void)
{
    OSAppLoaderHeader *header;

    header = (OSAppLoaderHeader *)OSAllocFromArenaLo(sizeof(OSAppLoaderHeader), 32);
    ReadDisc(header, sizeof(OSAppLoaderHeader), GetApploaderPosition());
    ReadDisc(APPLOADER_ADDR, OSRoundUp32B(header->size), GetApploaderPosition() + 0x20);
    ICInvalidateRange(APPLOADER_ADDR, OSRoundUp32B(header->size));
    return header;
}

static void *LoadDol(const OSExecParams *params, AppEntryFunc getInterface)
{
    AppInitFunc appInit;
    AppGetNextFunc appGetNext;
    AppGetEntryFunc appGetEntry;
    void *addr;
    u32 length;
    u32 offset;
    OSExecParams *paramsWork;

    getInterface(&appInit, &appGetNext, &appGetEntry);
    paramsWork = (OSExecParams *)OSAllocFromArenaLo(sizeof(OSExecParams), 1);
    __OSSetExecParams(params, paramsWork);
    appInit(OSReport);
    OSSetArenaLo(paramsWork);

    while (appGetNext(&addr, &length, &offset) != 0)
    {
        ReadDisc(addr, length, offset);
    }

    return appGetEntry();
}

static BOOL IsNewApploader(OSAppLoaderHeader *header)
{
    return strncmp(header->date, "2004/02/01", 10) > 0 ? TRUE : FALSE;
}

static void __OSBootDolSimple(u32 doloffset, u32 restartCode, void *regionStart, void *regionEnd, BOOL argsUseDefault, s32 argc, char **argv)
{
    OSExecParams *params;
    void *dolEntry;
    OSAppLoaderHeader *header;

    OSDisableInterrupts();
    params = (OSExecParams *)OSAllocFromArenaLo(sizeof(OSExecParams), 1);
    params->valid = TRUE;
    params->restartCode = restartCode;
    params->regionStart = regionStart;
    params->regionEnd = regionEnd;
    params->argsUseDefault = argsUseDefault;

    if (!argsUseDefault)
    {
        params->argsAddr = OSAllocFromArenaLo(ARG_SIZE, 1);
        PackArgs(params->argsAddr, argc, argv);
    }

    DVDInit();
    DVDSetAutoInvalidation(TRUE);
    DVDResume();

    Prepared = FALSE;

    __DVDPrepareResetAsync(Callback);
    __OSMaskInterrupts(0xFFFFFFE0);
    __OSUnmaskInterrupts(0x400);
    OSEnableInterrupts();

    while (Prepared != TRUE)
    {
        if (!DVDCheckDisk())
        {
            __OSDoHotReset(0);
        }
    }

    StopStreaming();

    header = LoadApploader();
    if (IsNewApploader(header))
    {
        if (doloffset == 0xFFFFFFFF)
        {
            doloffset = (GetApploaderPosition() + 0x20) + header->size;
        }

        params->bootDol = doloffset;
        dolEntry = LoadDol(params, (AppEntryFunc)header->entry);
        StartDol(params, dolEntry);
    }
    else
    {
        BOOT_REGION_START = (u32)regionStart;
        BOOT_REGION_END = (u32)regionEnd;
        BOOT_REGION_UNK = 1;

        ReadDisc((void *)OS_BOOTROM_ADDR, OSRoundUp32B(header->rebootSize), (GetApploaderPosition() + 0x20) + header->size);
        ICInvalidateRange((void *)OS_BOOTROM_ADDR, OSRoundUp32B(header->rebootSize));
        OSDisableInterrupts();
        ICFlashInvalidate();
        Run((runFunc)OS_BOOTROM_ADDR);
    }
}

void __OSBootDol(u32 doloffset, u32 restartCode, const char **argv)
{
    char doloffInString[20];
    s32 argvlen;
    char **argvToPass;
    s32 i;
    void *saveStart;
    void *saveEnd;

    OSGetSaveRegion(&saveStart, &saveEnd);
    sprintf(doloffInString, "%d", doloffset);
    argvlen = 0;

    if (argv != NULL)
    {
        while (argv[argvlen] != NULL)
        {
            argvlen++;
        }
    }

    argvlen++;
    argvToPass = OSAllocFromArenaLo((argvlen + 1) * sizeof(char *), 1);
    *argvToPass = doloffInString;

    for (i = 1; i < argvlen; i++)
    {
        argvToPass[i] = (char *)argv[i - 1];
    }

    __OSBootDolSimple(0xFFFFFFFF, restartCode, saveStart, saveEnd, FALSE, argvlen, argvToPass);
}
