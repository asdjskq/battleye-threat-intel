# BattlEye Kernel & User-Mode Threat Intelligence & Devirtualization

Comprehensive static reverse engineering, Unicorn/Z3 devirtualization, symbolic VM-loop collapse, control-flow lifting, and IOC extraction for the three BattlEye targets (`BEService.exe` / `BEService.exe`, `BEDaisy_x64.sys` / `BEDaisy.sys` x64, and `BEDaisy_arm64.sys` / `BEDaisy.sys` ARM64).

> **Scope Note:** All analysis and devirtualization were performed **statically / offline without a live game or live kernel session**, representing the maximum recoverable static ceiling from the binaries alone.

## Target Matrix

| Original Binary | Role | Arch | Size (Bytes) | SHA-256 | Unpacked / Devirted Outputs |
|---|---|---|---|---|---|
| `BEService.exe` | `BEService.exe` (Custom Packed + VM) | x64 | 29,288,168 | `eb34d90021d6152c58fdea28c23f865e54c8fa1f2f14488b055732745e0bb317` | `service-unpacked.exe`, `service-devirted.exe` |
| `BEDaisy_x64.sys` | `BEDaisy.sys` Kernel Driver (XMM VM) | x64 | 42,045,168 | `a0b048716fb12fea0c7a1c79444cb07e3ca696aa5b466e965e54c9a578ed1d88` | `amd64-unpacked.sys`, `amd64-devirted.sys` |
| `BEDaisy_arm64.sys` | `BEDaisy.sys` Kernel Driver (ARM64 VM) | ARM64 | 4,616,368 | `6bae28881a288d50585a264991279dea64d0a888e9be8a6343f85fda42e524e2` | `arm64-unpacked.sys`, `arm64-devirted.sys` |

## Repository Structure

```text
battleye-threat-intel/
├── README.md                          # Overview, target matrix, and key findings
├── docs/
│   ├── 01-unpacking-and-packing.md    # Custom .packer1 LZMA unpacker & Unicorn emulation
│   ├── 02-vm-devirtualization.md      # AMD64 XMM VM & ARM64 MBA/x29 VM devirtualization
│   ├── 03-kernel-callbacks-and-irp.md # Kernel callbacks, minifilter, and IRP_MJ_READ/WRITE
│   ├── 04-service-ipc-and-network.md  # Service IPC, pipe, network endpoints, crypto
│   ├── 05-structs-and-strings.md      # Reconstructed C structs & decrypted strings
│   ├── 06-detection-vectors.md        # Driver load, thread/module, handle & env checks
│   └── 07-semantic-devirtualization.md # SSA context maps, Z3 proofs & DSE results
├── decompiled/
│   ├── bedaisy_arm64_callbacks.c      # IDA Pro 9.5 Hex-Rays C output (ARM64 callbacks)
│   ├── bedaisy_arm64_deep.c           # IDA Pro 9.5 Hex-Rays C output (24 clean ARM64 funcs)
│   ├── bedaisy_x64_top.c              # IDA Pro 9.5 Hex-Rays C output (top 15 BEDaisy_x64 funcs)
│   ├── beservice_x64_functions.c      # IDA Pro 9.5 Hex-Rays C output (BEService MD5)
│   └── beservice_x64_deep.c           # IDA Pro 9.5 Hex-Rays C output (top 20 BEService funcs)
├── iocs/
│   └── iocs.json                      # Machine-readable IOCs
├── structs/
│   └── battleye_structs.h             # Reconstructed C20 kernel & service structs
└── tools/                             # Unicorn/Capstone/Z3 analysis & devirt scripts
```

## Key Highlights

- **Custom Packer (`BEService.exe`):** `.packer0`/`.packer1` walks `PEB->Ldr->InLoadOrderModuleList`, allocates `0x6ec8`-byte LZMA decoder state per section via `VirtualAlloc`, decompresses all 13 sections (including 47.9 MB `.rsrc` containing embedded x64 and ARM64 `BEDaisy.sys` resources `101` and `102`), patches relocations, and transfers control to OEP `0x14441dc06`.
- **Dual-Architecture VMs:**
  - **AMD64 (`BEDaisy_x64.sys`, `BEService.exe`):** Custom XMM-state VM (`xmm6`/`xmm7`/`xmm8`, `[rsp+0x230..]` virtual registers) with `smsw`/`pmovmskb`/`movmskps` opaque predicates and computed `jmp reg` dispatchers.
  - **ARM64 (`BEDaisy_arm64.sys`):** 11 VM dispatchers (`0x14032c97c`, `0x14032e980`, `0x14033163c`, `0x14034cfec`, etc.) entered via 571 `mrs x0, nzcv` stubs, using `x29` as VM context pointer (`[x29+0x15c]` handler state), `x22`/`x0`/`x15`/`x2` as VIP, MBA constant obfuscation, and 1,332 `br xN` handler exits.
- **Kernel Telemetry & Protection:** Registers `ObRegisterCallbacks` (Altitude `363220`), `PsSetCreateProcessNotifyRoutineEx`, `PsSetLoadImageNotifyRoutine`, `PsSetCreateThreadNotifyRoutine`, and `FltRegisterFilter`. Uses `\Device\BattlEye` / `\DosDevices\BattlEye` with `IRP_MJ_READ` and `IRP_MJ_WRITE` rather than `IRP_MJ_DEVICE_CONTROL`.
