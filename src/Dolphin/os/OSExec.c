#include "Dolphin/os.h"
#include "stl/stdio.h"
#include "string.h"
#include "Dolphin/hw_regs.h"

static int lbl_803CBD98;
static int CachedApploaderAddr;
char lbl_8010BFC0[] = "2004/02/01";

typedef struct
{
    u32 _00[0x800];
} ArgsStruct;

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

static void ReadDisc(void *addr, s32 len, s32 offset)
{
    DVDCommandBlock bloc;

    DVDReadAbsAsyncPrio(&bloc, addr, len, offset, 0, 0);

    while (DVDGetCommandBlockStatus(&bloc))
    {
        if (!DVDCheckDisk())
        {
            __OSDoHotReset(0);
        }
    }
}

void Callback(void)
{
    lbl_803CBD98 = 1;
}
extern u32 OS_RESET_CODE AT_ADDRESS(0x800030F0);
extern int OS_APPLOADER_ADDR AT_ADDRESS(0x800030F4);

typedef struct
{
    int _00;
    int _04;
    int _08;
    int _0c;
    int _10;
    int _14;
} ApploaderStruct;

#define APPLOADER_ADDR ((void *)0x81200000)
extern int IPL_ADDR AT_ADDRESS(0x81300000);

void __OSGetExecParams(void *outParams)
{
    if (0x80000000 <= OS_RESET_CODE)
    {
        memcpy(outParams, (void *)OS_RESET_CODE, 0x1c);
    }
    else
    {
        *(u32 *)outParams = 0;
    }
}

u32 GetApploaderPosition(void)
{
    u32 stackManip;
    if (CachedApploaderAddr)
    {
        return CachedApploaderAddr;
    }

    if (OS_APPLOADER_ADDR)
    {
        DVDCommandBlock bloc;
        void *ptr = (void *)OSAllocFromArenaLo(0x40, 0x20);
        DVDReadAbsAsyncPrio(&bloc, ptr, 0x40, OS_APPLOADER_ADDR, 0, 0);

        while (DVDGetCommandBlockStatus(&bloc))
        {
            if (!DVDCheckDisk())
            {
                __OSDoHotReset(0);
            }
        }

        CachedApploaderAddr = OS_APPLOADER_ADDR + ((u32 *)ptr)[0xe];
    }
    else
    {
        CachedApploaderAddr = 0x2440;
    }

    return CachedApploaderAddr;
}

#pragma dont_inline on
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
typedef runFunc (*AppGetEntryFunc)(void);
typedef void (*AppEntryFunc)(AppInitFunc *init, AppGetNextFunc *getNext, AppGetEntryFunc *getEntry);

static void __OSBootDolSimple(u32 doloffset, u32 restartCode, void *regionStart, void *regionEnd, BOOL argsUseDefault, s32 argc, char **argv)
{
    OSExecParams *params;
    void *dolEntry;
    OSExecParams *paramsWork;
    OSAppLoaderHeader *header;
    DVDCommandBlock block;
    BOOL enabled;
    u32 offset;
    u32 length;
    void *addr;
    AppGetEntryFunc appGetEntry;
    AppGetNextFunc appGetNext;
    AppInitFunc appInit;
    DVDCommandBlock block2;

    enabled = OSDisableInterrupts();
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
    lbl_803CBD98 = FALSE;
    __DVDPrepareResetAsync(Callback);
    __OSMaskInterrupts(0xffffffe0);
    __OSUnmaskInterrupts(0x400);
    OSEnableInterrupts();
    while (lbl_803CBD98 != TRUE)
    {
        if (!DVDCheckDisk())
        {
            __OSDoHotReset(0);
        }
    }
    if (!__OSIsGcam && (DVDGetCurrentDiskID()->streaming ? TRUE : FALSE))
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

    header = (OSAppLoaderHeader *)OSAllocFromArenaLo(sizeof(OSAppLoaderHeader), 32);
    ReadDisc(header, sizeof(OSAppLoaderHeader), GetApploaderPosition());
    ReadDisc(APPLOADER_ADDR, ROUND_UP(header->size, 32), GetApploaderPosition() + sizeof(OSAppLoaderHeader));
    ICInvalidateRange(APPLOADER_ADDR, ROUND_UP(header->size, 32));

    if (strncmp(header->date, lbl_8010BFC0, 10) > 0 ? TRUE : FALSE)
    {
        if (doloffset == 0xffffffff)
        {
            int apploaderPos = CachedApploaderAddr;
            if (!apploaderPos)
            {
                if (OS_APPLOADER_ADDR)
                {
                    DVDCommandBlock bloc;
                    void *ptr = (void *)OSAllocFromArenaLo(0x40, 0x20);
                    DVDReadAbsAsyncPrio(&bloc, ptr, 0x40, OS_APPLOADER_ADDR, 0, 0);
                    while (DVDGetCommandBlockStatus(&bloc))
                    {
                        if (!DVDCheckDisk())
                        {
                            __OSDoHotReset(0);
                        }
                    }
                    CachedApploaderAddr = OS_APPLOADER_ADDR + ((u32 *)ptr)[0xe];
                }
                else
                {
                    CachedApploaderAddr = 0x2440;
                }
                apploaderPos = CachedApploaderAddr;
            }
            doloffset = apploaderPos + header->size;
            doloffset += sizeof(OSAppLoaderHeader);
        }
        params->bootDol = doloffset;
        ((AppEntryFunc)header->entry)(&appInit, &appGetNext, &appGetEntry);

        paramsWork = (OSExecParams *)OSAllocFromArenaLo(sizeof(OSExecParams), 1);
        memcpy(paramsWork, params, sizeof(OSExecParams));
        OS_RESET_CODE = (u32)paramsWork;
        appInit(OSReport);
        OSSetArenaLo(paramsWork);
        while (appGetNext(&addr, &length, &offset))
        {
            DVDCommandBlock bloc;
            DVDReadAbsAsyncPrio(&bloc, addr, length, offset, 0, 0);
            while (DVDGetCommandBlockStatus(&bloc))
            {
                if (!DVDCheckDisk())
                {
                    __OSDoHotReset(0);
                }
            }
        }
        dolEntry = appGetEntry();

        paramsWork = (OSExecParams *)OSAllocFromArenaLo(sizeof(OSExecParams), 1);
        memcpy(paramsWork, params, sizeof(OSExecParams));
        OS_RESET_CODE = (u32)paramsWork;
        __PIRegs[9] = 7;
        OSDisableInterrupts();
        Run((runFunc)dolEntry);
        return;
    }

    BOOT_REGION_START = (u32)regionStart;
    BOOT_REGION_END = (u32)regionEnd;
    BOOT_REGION_UNK = 1;
    DVDReadAbsAsyncPrio(&block2, (void *)OS_BOOTROM_ADDR, ROUND_UP(header->rebootSize, 32), GetApploaderPosition() + sizeof(OSAppLoaderHeader) + header->size, 0, 0);
    while (DVDGetCommandBlockStatus(&block2))
    {
        if (!DVDCheckDisk())
        {
            __OSDoHotReset(0);
        }
    }
    ICInvalidateRange((void *)OS_BOOTROM_ADDR, ROUND_UP(header->rebootSize, 32));
    OSDisableInterrupts();
    ICFlashInvalidate();
    Run((runFunc)OS_BOOTROM_ADDR);
}

void __OSBootDol(u32 a, u32 b, u32 *data)
{
    char buff[0x10];
    ArgsStruct *ppcVar3;
    int count, i;
    void *start, *end;

    OSGetSaveRegion(&start, &end);

    sprintf(buff, "%d", a);

    count = 0;
    if (data)
    {
        while (data[count])
        {
            count++;
        }
    }

    ppcVar3 = (ArgsStruct *)OSAllocFromArenaLo((count + 2) * sizeof(u32), 1);
    ppcVar3->_00[0] = (u32)buff;

    count++;
    for (i = 1; i < count; i++)
    {
        ppcVar3->_00[i] = data[i - 1];
    }

    __OSBootDolSimple(0xffffffff, b, start, end, FALSE, count, (char **)ppcVar3);
}
#pragma dont_inline reset