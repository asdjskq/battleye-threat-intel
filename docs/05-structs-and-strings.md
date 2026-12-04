# Phase 3C: Reconstructed Structs & Decrypted Strings

## 1. Internal Kernel Structs

See [`structs/battleye_structs.h`](../structs/battleye_structs.h) for the full C20 definitions:
- **`BE_GLOBALS` (`0x140463040` in ARM64):** Holds ~120 dynamically resolved `ntoskrnl.exe` and `FLTMGR.SYS` function pointers, `ProtectedProcessId` (`+0x3a8`), `LauncherProcessId` (`+0x238`), `ServiceProcessId` (`+0x3d8`), `ProtectedProcess` (`+0x578`), `ProcessTrackingList` (`+0x580`), `ModuleListHead` (`+0x010`), `SyncEvent` (`+0x400`), and `ProtectedProcessImageName[32]` (`+0x640`).
- **`BE_MODULE_ENTRY` (`0x228` bytes, PoolTag `'EB'`):** Singly-linked list node tracking loaded modules in the protected process (`ImageBase` at `+0x000`, `ImageSize` at `+0x008`, `ImageName[256]` at `+0x00c`, `Next` at `+0x220`).
- **`BE_PROCESS_TRACKING_ENTRY`:** Linked list node at `BE_GLOBALS+0x580` (`State` at `+0x418`, `NotifyEvent` at `+0x420`, `Next` at `+0x428`).

## 2. Decrypted Strings & APIs

### `BEDaisy_arm64.sys` (`arm64-unpacked.sys`) Runtime-Decrypted Strings
- `\Device\BattlEye`
- `\DosDevices\BattlEye`
- `363220` (ObRegisterCallbacks Altitude)
- `Driver`, `\Driver`, `\FileSystem`
- `BEDaisy.pdb` (`0x140458200`)
- All 120 dynamically resolved `ntoskrnl.exe` / `FLTMGR.SYS` APIs (including `ObRegisterCallbacks`, `PsSetCreateProcessNotifyRoutineEx`, `PsSetCreateThreadNotifyRoutine`, `PsSetLoadImageNotifyRoutine`, `FltRegisterFilter`, `MmCopyVirtualMemory`, `MmCopyMemory`, `MmMapIoSpace`, `ZwDeviceIoControlFile`, `ZwTraceControl`, `ExEnumHandleTable`).

### `BEDaisy_x64.sys` (`amd64-unpacked.sys`) Strings
- `BEDaisy.pdb` (`0x140028610`)
- `LibTomMath` (`0x140027638`), `sha512` (`0x140027130`), Base64 alphabet (`0x140028460`)
- `FltRegisterFilter`, `FltUnregisterFilter`, `FltStartFiltering`, `FltGetFileNameInformation`, `FltReleaseFileNameInformation`, `FltQueryInformationFile`, `FltGetRequestorProcessId`
- `NtReadVirtualMemory`, `NtWriteVirtualMemory`, `ZwSuspendThread`, `ZwGetContextThread`, `ZwProtectVirtualMemory`, `NtDeviceIoControlFile`

### `BEService.exe` (`service-unpacked.exe`) Strings
- `BEService.pdb` (`0x14004e728`)
- `\\.\pipe\BattlEye`, `SYSTEM\CurrentControlSet\Services\BEDaisy`, `32\WINTRUST.DLL`
- `%S1.battleye.com`, `arma2oa`, `arma3`, `Windows Test-Signing Mode not supported`, `Kernel Debugging enabled`, `Driver Init Error (%u)`, `Driver Load Error (%u)`
