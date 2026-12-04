#pragma once
#include <stdint.h>

// Reconstructed from arm64-unpacked.sys (BEDaisy_arm64.sys) and amd64-unpacked.sys (BEDaisy_x64.sys)
// Global struct base: 0x140463040 (ARM64)

typedef struct _BE_MODULE_ENTRY {
    uint64_t ImageBase;           // +0x000
    uint32_t ImageSize;           // +0x008
    uint16_t ImageName[256];      // +0x00C (wchar_t[256], truncated to tail 0x200 bytes)
    uint8_t  Reserved[0x14];      // +0x20C
    struct _BE_MODULE_ENTRY* Next;// +0x220
} BE_MODULE_ENTRY;                // Size: 0x228 (PoolTag: 'EB' / 0x4542)

typedef struct _BE_DRIVER_LOAD_ENTRY {
    uint8_t  Header[0x102];             // +0x000
    uint16_t DosImagePath[256];         // +0x102 (+258, from IoQueryFileDosDeviceName)
    uint8_t  Pad_302[0x206];            // +0x302
    uint64_t ImageBase;                 // +0x508 (+1288)
    uint32_t ImageSize;                 // +0x510 (+1296)
    uint32_t AddressOfEntryPoint;       // +0x514 (+1300)
    uint32_t TimeDateStamp;             // +0x518 (+1304)
    uint32_t OptionalHdrField_AC;       // +0x51C (+1308)
    uint8_t  Pad_520[0x8];              // +0x520
    struct _BE_DRIVER_LOAD_ENTRY* Next; // +0x528 (+1320 = 165 * 8)
} BE_DRIVER_LOAD_ENTRY;                 // Size: 0x530 (1328 bytes, PoolTag: 'EB' / 0x4542)

typedef struct _BE_PROCESS_TRACKING_ENTRY {
    uint8_t  ProcessData[0x418];  // +0x000
    uint32_t State;               // +0x418 (1 = active/complete, 0 = pending)
    uint32_t Pad;                 // +0x41C
    void*    NotifyEvent;         // +0x420 (PKEVENT signaled on exit)
    struct _BE_PROCESS_TRACKING_ENTRY* Next; // +0x428
} BE_PROCESS_TRACKING_ENTRY;

typedef struct _BE_GLOBALS {
    uint8_t  Header[0x10];                           // +0x000
    BE_MODULE_ENTRY* ModuleListHead;                 // +0x010 (x22 base in LoadImage/CreateThread)
    void*    RtlImageNtHeader;                       // +0x018
    void*    KeWaitForSingleObject;                  // +0x020
    void*    IofCompleteRequest;                     // +0x028
    uint64_t Reserved_030;                           // +0x030
    void*    ZwOpenSection;                          // +0x038
    void*    ZwClose;                                // +0x040
    uint64_t Reserved_048;                           // +0x048
    void*    PsGetProcessInheritedFromUniqueProcessId;// +0x050
    void*    ZwUnmapViewOfSection;                   // +0x058
    uint8_t  Pad_060[0x120];                         // +0x060
    void*    PsGetCurrentThreadId;                   // +0x180
    void*    PsGetProcessSessionId;                  // +0x188
    void*    KeDelayExecutionThread;                 // +0x190
    uint64_t Reserved_198[2];                        // +0x198
    void*    FltReadFile;                            // +0x1A8
    uint8_t  Pad_1B0[0x30];                          // +0x1B0
    void*    ZwTraceControl;                         // +0x1E0
    void*    PsCreateSystemThread;                   // +0x1E8
    uint64_t Reserved_1F0;                           // +0x1F0
    void*    PsInitialSystemProcess;                 // +0x1F8
    void*    RtlFreeUnicodeString;                   // +0x200
    void*    RtlAnsiStringToUnicodeString;           // +0x208
    uint64_t Reserved_210;                           // +0x210
    void*    _stricmp;                               // +0x218
    void*    FltReleaseFileNameInformation;          // +0x220
    void*    ExfUnblockPushLock;                     // +0x228
    BE_MODULE_ENTRY* ModuleListTail;                 // +0x230
    uint64_t LauncherProcessId;                      // +0x238
    void*    KeInitializeEvent;                      // +0x240
    void*    ObQueryNameString;                      // +0x248
    void*    KeSetEvent;                             // +0x250
    void*    PsAcquireProcessExitSynchronization;    // +0x258
    uint8_t  Pad_260[0xA0];                          // +0x260
    void*    ExFreePoolWithTag;                      // +0x308
    void*    IoGetTopLevelIrp;                       // +0x310
    void*    IoThreadToProcess;                      // +0x318
    void*    PsGetProcessImageFileName;              // +0x320
    void*    wcsncat;                                // +0x328
    void*    PsGetCurrentProcessId;                  // +0x330
    void*    MmUnmapViewOfSection;                   // +0x338
    void*    ExAllocatePool;                         // +0x340
    void*    ZwAllocateVirtualMemory;                // +0x348
    void*    MmUnlockPages;                          // +0x350
    void*    _strnicmp;                              // +0x358
    void*    PsProcessType;                          // +0x360
    void*    ObOpenObjectByPointer;                  // +0x368
    void*    RtlUnicodeStringToAnsiString;           // +0x370
    uint64_t Reserved_378;                           // +0x378
    void*    ZwOpenThread;                           // +0x380
    void*    ObRegisterCallbacks;                    // +0x388
    void*    FltStartFiltering;                      // +0x390
    void*    ObfDereferenceObject;                   // +0x398
    void*    FltGetFileNameInformation;              // +0x3A0
    uint64_t ProtectedProcessId;                     // +0x3A8
    void*    RtlCompareUnicodeString;                // +0x3B0
    void*    RtlRandomEx;                            // +0x3B8
    void*    ZwMapViewOfSection;                     // +0x3C0
    void*    IoGetCurrentProcess;                    // +0x3C8
    void*    FltRegisterFilter;                      // +0x3D0
    uint64_t ServiceProcessId;                       // +0x3D8
    void*    ObReferenceObjectByName;                // +0x3E0
    void*    MmCopyVirtualMemory;                    // +0x3E8
    uint64_t Reserved_3F0;                           // +0x3F0
    void*    PsRemoveLoadImageNotifyRoutine;         // +0x3F8
    uint8_t  SyncEvent[0x18];                        // +0x400 (KEVENT)
    uint8_t  Pad_418[0x20];                          // +0x418
    void*    PsGetProcessId;                         // +0x438
    void*    PsSetCreateProcessNotifyRoutineEx;      // +0x440
    void*    PsSetLoadImageNotifyRoutine;            // +0x448
    void*    KeInitializeApc;                        // +0x450
    void*    ExEnumHandleTable;                      // +0x458
    void*    ZwQuerySystemInformation;               // +0x460
    void*    ExAllocatePoolWithTag;                  // +0x468
    void*    IoCreateSymbolicLink;                   // +0x470
    uint64_t Reserved_478;                           // +0x478
    void*    PsResumeProcess;                        // +0x480
    void*    ProbeForWrite;                          // +0x488
    void*    PsGetThreadProcess;                     // +0x490
    void*    ObOpenObjectByName;                     // +0x498
    uint64_t Reserved_4A0;                           // +0x4A0
    void*    ZwCreateSection;                        // +0x4A8
    void*    ZwOpenDirectoryObject;                  // +0x4B0
    void*    MmMapIoSpace;                           // +0x4B8
    void*    wcsncmp;                                // +0x4C0
    void*    ObReferenceObjectByHandle;              // +0x4C8
    void*    IoDeleteSymbolicLink;                   // +0x4D0
    uint64_t Reserved_4D8;                           // +0x4D8
    void*    PsReleaseProcessExitSynchronization;    // +0x4E0
    uint8_t  Pad_4E8[0x90];                          // +0x4E8
    void*    ProtectedProcess;                       // +0x578 (PEPROCESS)
    BE_PROCESS_TRACKING_ENTRY* ProcessTrackingList;  // +0x580
    uint8_t  Pad_588[0xB8];                          // +0x588
    char     ProtectedProcessImageName[32];          // +0x640
} BE_GLOBALS;

// User-mode MD5 context observed in service-unpacked.exe @ 0x140001920
typedef struct _BE_MD5_CTX {
    uint64_t Count;      // +0x00
    uint32_t State[4];   // +0x08 (0x67452301, 0xefcdab89, 0x98badcfe, 0x10325476)
    uint8_t  Buffer[64]; // +0x18
} BE_MD5_CTX;
