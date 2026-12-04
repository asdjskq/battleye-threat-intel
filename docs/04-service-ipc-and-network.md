# Phase 3B: Service IPC, Network, HWID & Cryptography

## 1. Service-to-Client & Service-to-Driver IPC

- **Client <-> Service (`BEService.exe`):**
  - **Named Pipe:** `\\.\pipe\BattlEye` (found in `.rdata` chunked string pool at `0x14004dfb0`).
  - **Service Lifecycle / Self-Update:** `cmd.exe /c net stop BEService&ping 127.0.0.1 -n 2&copy /y "%S" "%S"&net start BEService` (`0x14003d3f0`), `.new` (`0x14003d4f0`).
- **Service <-> Kernel Driver (`BEDaisy.sys`):**
  - **Registry Service Key:** `SYSTEM\CurrentControlSet\Services\BEDaisy` (`0x14004dfb0`).
  - **Device Channel:** `\\.\BattlEye` (`\DosDevices\BattlEye` -> `\Device\BattlEye`) via `CreateFileW`, `ReadFile` (`IRP_MJ_READ`), and `WriteFile` (`IRP_MJ_WRITE`).
  - **Driver Load Checks:** Enforces `"Windows Test-Signing Mode not supported"` (`0x14003d448`) and `"Kernel Debugging enabled"` (`0x14003d470`), reporting `"Driver Init Error (%u)"` (`0x14003d490`) and `"Driver Load Error (%u)"` (`0x14003d4a8`).

## 2. Network & Update Endpoints

- **Backend / Heartbeat Domain Pattern:** `%S1.battleye.com` (`0x14003d4d0`), formatted with game/product identifiers (e.g. `arma2oa` at `0x14003d3c8`, `arma3` at `0x14003d3d8`).

## 3. Cryptography, Hashing & Signature Verification

- **Dynamic API Resolution & Pointer Obfuscation (`BEService.exe`):**
  - `sub_14000C9BC` and `sub_14000DCE0` resolve encrypted DLL/API pairs via `sub_142E94CEF(dll_enc, len, key1, api_enc, len, key2)` (e.g., `&unk_14004D0D0`, len `13`, `0x4E034555EB1DFB7E`) and store rotated/XOR-obfuscated function pointers in `.data`: `__ROL8__(ptr ^ key, shift) + const`.
- **User-Mode MD5 (`service-unpacked.exe`):**
  - `MD5_Init` at `0x140001920` (`0x67452301`, `0xefcdab89`, `0x98badcfe`, `0x10325476`), `MD5_Update` at `0x140001950`, `MD5_Transform` at `0x140001020`.
  - Used for file/module hashing and HWID/heartbeat digest computation (exact HWID input components inside the VM section `0x2e35000..0x4479000` remain virtualized).
- **WinTrust SIP Verification (`service-unpacked.exe`):**
  - Verifies Authenticode/SIP signatures via `\Windows\System32\WINTRUST.DLL` and registry key `SOFTWARE\Microsoft\Cryptography\OID\EncodingType 0\CryptSIPDllVerifyIndirectData` with GUIDs `{C689AAB8-8E78-11D1-8C47-00C04FC295EE}` and `{DE351A43-8E59-11D0-8C47-00C04FC295EE}`.
- **Kernel Driver Crypto (`BEDaisy_x64.sys` / `amd64-unpacked.sys`):**
  - **SHA-512** (`K[0] = 0x428a2f98d728ae22` at `0x140027200`, `sha512` string at `0x140027130`) + **LibTomMath** (`0x140027638`) + **Base64** (`0x140028460`) for RSA signature verification of streamed modules/heartbeats.
  - **SHA-256** (`0x140027204` / `0x1400193ba`), **MD5/SHA-1** (`0x1400faaac`), **CRC32** (`0x1401a8283`), **FNV-1a 64-bit** (`0x14279c299`).
