# Phase 1: Unpacking & Memory Extraction

## 1. Custom Packer Analysis (`BEService.exe` / `BEService.exe`)

`BEService.exe` is packed with a custom two-section packer (`.packer0` at RVA `0x4493000`, `.packer1` at RVA `0x4494000`, entropy `8.00`). All 13 original PE sections (`0x1000`–`0x4485000`) have `SizeOfRawData = 0` on disk and are decompressed into memory at runtime.

### Unpacking Flow
1. **Entry Point (`0x1444942dd`):** Checks an initialization flag in `.packer0` (`[rip - 0x12e6]`).
2. **PEB / LDR Resolution (`0x14449438e`):** Reads `gs:[0x60]` (`PEB`) -> `+0x18` (`PEB_LDR_DATA`) -> `+0x10` (`InLoadOrderModuleList`), locates `KERNEL32.dll` and `ntdll.dll`, and parses their `IMAGE_EXPORT_DIRECTORY` (including forwarder checks for `'.'` at `0x144496e72`).
3. **Section Decompression:** For each section, calls `VirtualProtect(..., PAGE_READWRITE)`, allocates a `0x6ec8`-byte LZMA decoder state buffer via `VirtualAlloc`, decompresses the section payload, and restores section protections.
4. **Relocation & Header Fixup:** Patches pointer/vtable relocations in `.rdata` (`0x140034298..0x140051b00`) and PE header fields (`0x1400001b0`).
5. **OEP Transfer:** Jumps to `0x14441dc06` (inside the VM section `0x2e35000..0x4479000`), which chains through `0x14446dc0b -> 0x140006211`.

### Embedded Resources (`.rsrc`, 47.9 MB)
Unpacking `.rsrc` (`0x5c000`, `Size = 0x2dd7948`) revealed three embedded `RT_RCDATA` (`Type 10`) resources:
- **ID `101`** (`RVA 0x5c0c0`, `0x2818ef0` bytes): `BEDaisy.sys` x64 (`BEDaisy_x64.sys`).
- **ID `102`** (`RVA 0x2874fb0`, `0x4670b0` bytes): `BEDaisy.sys` ARM64 (`BEDaisy_arm64.sys`).
- **ID `103`** (`RVA 0x2cdc060`, `0x1578e8` bytes): Embedded auxiliary module.

## 2. Driver Emulation & Dumping (`BEDaisy_x64.sys` & `BEDaisy_arm64.sys`)

Neither `BEDaisy_x64.sys` nor `BEDaisy_arm64.sys` encrypts `.text` on disk; both use runtime VM protection and dynamic API/string decryption:
- **`BEDaisy_x64.sys` (`amd64-unpacked.sys`):** Uses `sidt` (`0x142798a31`) to obtain an `ntoskrnl.exe` ISR pointer and passes it to `RtlPcToFileHeader` (`0x140028820`) to locate `ntoskrnl.exe` base, then queries `ZwQuerySystemInformation(SystemModuleInformation = 0xb)` and `MmGetPhysicalAddress`/`MmMapIoSpace` on `.rdata` (`0x140026000`).
- **`BEDaisy_arm64.sys` (`arm64-unpacked.sys`):** Initializes `__security_cookie` (`0x140459000`, checked against default `0x2b992ddfa232` at `0x140465030`), decrypts ~120 `ntoskrnl.exe` and `FLTMGR.SYS` API names onto the stack, populates `BE_GLOBALS` (`0x140463040`), and completes `DriverEntry` cleanly.
