# Phase 3A: Kernel Callbacks, Minifilter & IRP Dispatch

All kernel callback addresses and `DriverObject` dispatch pointers were extracted via Unicorn ARM64 emulation of `BEDaisy_arm64.sys` (`DriverEntry` at `0x140465000`) and verified by direct disassembly.

## 1. Kernel Callbacks (`BEDaisy_arm64.sys` / `arm64-unpacked.sys`)

| Callback Type | Registration API | Handler VA | Notes |
|---|---|---|---|
| Object Handle Pre-Op | `ObRegisterCallbacks` | `0x14044d670` | Version `0x100`, Count `2` (`PsProcessType`, `PsThreadType`), Altitude `363220`, Ops `0x3` (`CREATE \| DUPLICATE`), `PostOp = NULL` |
| Image Load Notify | `PsSetLoadImageNotifyRoutine` | `0x14044e230` | Tracks loaded modules in `BE_MODULE_ENTRY` list (`0x228` bytes, tag `'EB'`) for `ProtectedProcessId` |
| Thread Create Notify | `PsSetCreateThreadNotifyRoutine` | `0x14044e810` | Detects remote thread creation (`CreatorPid != ProtectedProcessId`), queries `ThreadQuerySetWin32StartAddress` (`9`), checks against `BE_MODULE_ENTRY` bounds |
| Process Create Notify | `PsSetCreateProcessNotifyRoutineEx` | `0x14044f3d0` | Tracks protected game process creation/termination, copies 32-byte `ImageFileName` to `BE_GLOBALS+0x640`, signals `SyncEvent` on exit |
| Filesystem Minifilter | `FltRegisterFilter` / `FltStartFiltering` | `0x1404636b0` (Handle) | Uses `FltGetFileNameInformation`, `FltReadFile`, `FltQueryInformationFile`, `FltGetRequestorProcess` |
| Registry Callback | `CmUnRegisterCallback` (resolved) | — | Dynamically resolved via `MmGetSystemRoutineAddress` |

## 2. Device & IRP Dispatch (`\Device\BattlEye`)

- **Device Name:** `\Device\BattlEye`
- **Symbolic Link:** `\DosDevices\BattlEye` (user-mode path `\\.\BattlEye`)
- **`DriverObject->MajorFunction` Table:**
  - `MajorFunction[0x00]` (`IRP_MJ_CREATE`): `0x14044fcf0` (returns `STATUS_SUCCESS` / `0x0`)
  - `MajorFunction[0x02]` (`IRP_MJ_CLOSE`): `0x14044fd50`
  - `MajorFunction[0x03]` (`IRP_MJ_READ`): `0x140450cc0` -> `0x140001a70` (VM handler)
  - `MajorFunction[0x04]` (`IRP_MJ_WRITE`): `0x140450fa0` -> `0x14021c484` (VM handler)
  - `MajorFunction[0x0E]` (`IRP_MJ_DEVICE_CONTROL`): `0x0` (Not registered; BattlEye uses `IRP_MJ_READ` and `IRP_MJ_WRITE` for buffered/direct packet IPC instead of `DeviceIoControl`)
  - `DriverUnload`: `0x14044f730` -> `0x140316ff8`
