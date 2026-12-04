# Phase 2: Virtual Machine Devirtualization

## 1. AMD64 Architecture (`BEDaisy_x64.sys` & `service-unpacked.exe`)

Both `BEDaisy_x64.sys` and `service-unpacked.exe` share the same custom **XMM-state VM** and `.text` obfuscation engine:

- **`.text` Opaque Predicates & Computed Jumps:**
  - Blocks save `rax`, `rcx`, `rdx`, `rbp`, `xmm0..xmm4`, execute `smsw`, `pmovmskb`, `movmskps`, `movmskpd`, `packuswb`, `adc`/`sbb` sequences, and jump via `jmp reg`.
  - Using Unicorn x64 emulation (`devirt_amd64.py`), **101** computed `jmp reg` targets were resolved in `amd64-unpacked.sys` (**13** folded directly to `jmp rel32` + `nop` padding) and **67** in `service-unpacked.exe` (**9** folded directly to `jmp rel32`).
- **XMM VM Context & Dispatcher:**
  - **Virtual Register Bank:** `[rsp + 0x230 .. +0x2b0]` (indexed via `lea r8, [rsp+0x230]; or rcx, r8`).
  - **VM State / Opcode Bits:** `xmm6`, `xmm7`, `xmm8` shifted and extracted via `psrld`, `pshufd`, `pshufhw`, `pmovmskb`, `movmskpd`.
  - **VM Entry Points:** `189` unique VM entry points called from `.text` in `amd64-unpacked.sys` (top: `0x1400379f0`, `0x1400381ef`, `0x140036b88`) and `517` in `service-unpacked.exe`.
  - **Native Call Bridge:** `0x14279d0eb: call rax` with fast-fail check `0x14279d113: jne 0x14279d08c` (`int 0x29`).

## 2. ARM64 Architecture (`BEDaisy_arm64.sys` / `arm64-unpacked.sys`)

`BEDaisy_arm64.sys` uses an ARM64 VM with Mixed Boolean-Arithmetic (MBA) constant obfuscation:

- **VM Entry Stubs (571 total) & Push-All-Register Dispatchers (27 total):**
  Every virtualized block begins with a `0x3c`-byte stub (`sub sp, sp, #0x40; str x0, [sp]; mrs x0, nzcv; str x0, [sp, #0x10]`), loads two 32-bit keys (`key1`, `key2`) via `adr x0, ...; ldr w0, [x0]` into `[sp+0x30]` and `[sp+0x20]`, pops `x0`, and branches to one of **11** primary stub dispatchers (out of **27** total `str x0, [sp, #-0x10]!; str x1, [sp, #-0x10]!` VM dispatchers across `0x140001000..0x14044c000`, see [`iocs/vm_sections.json`](../iocs/vm_sections.json)):
  - `0x14032c97c` (323 stubs)
  - `0x14032e980` (93 stubs)
  - `0x14033163c` (70 stubs)
  - `0x140346fe0` (18 stubs), `0x14032a978` (18 stubs), `0x14034cfec` (15 stubs), `0x140342fd8` (15 stubs), `0x140344fdc` (11 stubs), `0x14002f31c` (5 stubs), `0x1403259b0` (2 stubs), `0x14000d5f8` (1 stub).
- **ARM64 VM Context & Handler Dispatch (1,332 `br xN` exits):**
  - `x29`: VM Context Pointer (`[x29 + 0x15c]` holds handler state/PC offset).
  - `x22` / `x0` / `x15` / `x2`: VM Instruction Pointer (VIP), advancing by `#4`, `#6`, or `#8` bytes per handler.
  - Each handler reads a signed 32-bit offset (`ldr wN, [VIP]; sxtw xM, wN`), updates `[x29 + 0x15c]`, and dispatches via `br xN`.
- **MBA Obfuscation:** Dispatchers compute `ImageBase` (`0x140000000`) and bytecode offsets using `a ^ b = (a | b) - (a & b)` and `a + b = (a ^ b) + 2*(a & b)` identities.
- **Branch Folding (`devirt_arm64.py`):** Folded `3` `b -> b` chains, mapped all `571` VM stubs, and cataloged all `1,332` `br xN` handler dispatch sites.

## 3. Verification (`verify_devirt.py`)

Differential verification between unpacked and devirted binaries confirmed:
- `amd64-unpacked.sys` -> `amd64-devirted.sys`: **14/14** patched sites verified as clean `jmp rel32` (`E9`) with NOP padding.
- `service-unpacked.exe` -> `service-devirted.exe`: **13/13** patched sites verified (9 `E9` + 4 trailing `90` NOPs).
- `arm64-unpacked.sys` -> `arm64-devirted.sys`: **3/3** `.text` `b` patches verified as valid 4-byte ARM64 branch instructions.
