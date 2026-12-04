# Detection & Prevention Vectors

All vectors below are directly observed in [`decompiled/bedaisy_arm64_callbacks.c`](../decompiled/bedaisy_arm64_callbacks.c), `service-unpacked.exe`, and `amd64-unpacked.sys`.

## 1. Kernel Driver Load Telemetry (`BE_LoadImageNotifyRoutine` @ `0x14044e230`)
- When `ProcessId == 0` (kernel driver load), `BEDaisy` calls `IoQueryFileDosDeviceName(ImageInfo->FileObject, &dosName)`.
- Allocates a `1328`-byte `BE_DRIVER_LOAD_ENTRY` (pool tag `'EB'` / `0x4542`), recording:
  - DOS image path (`+258`, up to 256 `wchar_t`s)
  - `ImageBase` (`+1288`) and `ImageSize` (`+1296`)
  - If `MmIsAddressValid(ImageBase)` succeeds: PE `AddressOfEntryPoint` (`+1300`), `TimeDateStamp` (`+1304`), and `CheckSum`/`OptionalHeader+0xAC` (`+1308`)
- Appends the entry to two driver-load queues (`qword_1404631F0`, `qword_140463548`) for service/server inspection.

## 2. User-Mode Module Allowlist (`BE_LoadImageNotifyRoutine`, `ProcessId == ProtectedProcessId`)
- Tracks every image mapped into `ProtectedProcessId` (`qword_1404633E8`) in `BE_MODULE_ENTRY` (`552` / `0x228` bytes, list head `qword_140463050`).

## 3. Remote Thread & Unbacked Code Detection (`BE_CreateThreadNotifyRoutine` @ `0x14044e810`)
- Triggers on thread creation (`Create == TRUE`) inside `ProtectedProcessId` when `PsGetThreadProcessId(KeGetCurrentThread()) != ProtectedProcessId`.
- Opens the target thread (`PsLookupThreadByThreadId` -> `ObOpenObjectByPointer(..., 0x200)`), queries `ZwQueryInformationThread(..., ThreadQuerySetWin32StartAddress = 9, ...)`, and checks whether the start address lies within `[ImageBase, ImageBase + ImageSize)` of any tracked `BE_MODULE_ENTRY`.

## 4. Handle Access Stripping (`BE_ObPreOperationCallback` @ `0x14044d670`)
- Registered on `PsProcessType` and `PsThreadType` at Altitude `363220` (`OB_OPERATION_HANDLE_CREATE | OB_OPERATION_HANDLE_DUPLICATE`).
- Strips `DesiredAccess` (`*v2 &= 0xFFFFFFE7`, `*v2 &= ~1083`, `*v2 &= ~2u`) for non-whitelisted callers (whitelists observed: `"BlackCipher64."`, `"VeiledExperts-"`).

## 5. System Thread & Hidden Thread Scanner (`sub_14044ECE0` @ `0x14044ece0`)
- Queries `ZwQuerySystemInformation(SystemProcessInformation = 5)` and locates `System` (`PsInitialSystemProcess`).
- **Hidden Thread Sweep:** Brute-forces TIDs `0..0xFFFC` (`j += 4`) via `PsLookupThreadByThreadId` to find `System` threads missing from `SYSTEM_PROCESS_INFORMATION`, querying `ThreadQuerySetWin32StartAddress` (`9`) and `ThreadTimes` (`1`).
- **Unbacked StartAddress Code Dump:** Checks each `System` thread `StartAddress` against `g_DriverLoadQueueHead2` (`BE_DRIVER_LOAD_ENTRY` bounds). For unbacked/unknown start addresses, if `MmIsAddressValid(StartAddress)` is true, copies **64 bytes** (`v50..v57`) of code at `StartAddress` and queues a **91-byte** telemetry packet via `sub_14044E660(&v48, 91)`.

## 6. Minifilter `'MZ'` PE-Open Monitor (`sub_140451060` @ `0x140451060`)
- When `FltGetRequestorProcess(Data) == g_ProtectedProcess`, calls `FltReadFile` for 2 bytes at offset `0` and checks for `0x5A4D` (`'MZ'`).
- On match, resolves the path via `IoQueryFileDosDeviceName` or `FltGetFileNameInformation` and queues a `1072`-byte record at `qword_1404635C0`.

## 7. Environment, Signature & Self-Integrity Checks
- **Boot Configuration:** Blocks `"Windows Test-Signing Mode not supported"` (`0x14003d448`) and `"Kernel Debugging enabled"` (`0x14003d470`) in `BEService.exe`.
- **Signature & Hashing:** `BEService.exe` uses `WINTRUST.DLL` (`CryptSIPDllVerifyIndirectData`) and `MD5` (`0x140001920`); `BEDaisy_x64.sys` embeds `SHA-512` + `LibTomMath` + `Base64`, `SHA-256`, `CRC32`, and checks `.rdata` via `MmGetPhysicalAddress` + `MmMapIoSpace`.
