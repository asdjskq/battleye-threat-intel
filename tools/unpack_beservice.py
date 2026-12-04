import os
import struct
import pefile
from unicorn import *
from unicorn.x86_const import *

BASE_DIR = r"C:\Users\djsdss\Downloads\BattlEye"
EXE_PATH = os.path.join(BASE_DIR, "BEService.exe")
OUT_PATH = os.path.join(BASE_DIR, "service-unpacked.exe")

def build_fake_dll(base_addr, name, exports):
    """Build a minimal valid x64 PE DLL in memory with an export directory."""
    buf = bytearray(0x20000)
    # DOS header
    struct.pack_into("<H", buf, 0, 0x5A4D)
    struct.pack_into("<I", buf, 0x3C, 0x80)
    # PE signature + FileHeader + OptionalHeader64
    struct.pack_into("<I", buf, 0x80, 0x00004550)
    struct.pack_into("<HHIIIHH", buf, 0x84, 0x8664, 1, 0, 0, 0, 0xF0, 0x2022)
    opt_off = 0x84 + 20
    struct.pack_into("<HBB", buf, opt_off, 0x020B, 14, 0)
    struct.pack_into("<QII", buf, opt_off + 24, base_addr, 0x1000, 0x1000)
    struct.pack_into("<II", buf, opt_off + 56, 0x20000, 0x400)
    struct.pack_into("<I", buf, opt_off + 108, 16) # NumberOfRvaAndSizes
    # Export directory at RVA 0x1000, size 0x2000 (stubs at 0x8000 outside export dir!)
    exp_rva = 0x1000
    struct.pack_into("<II", buf, opt_off + 112, exp_rva, 0x2000)
    
    # Sort exports by name (required for binary search by GetProcAddress)
    sorted_names = sorted(exports.keys())
    n = len(sorted_names)
    
    # Layout inside 0x1000..:
    # 0x1000: IMAGE_EXPORT_DIRECTORY (40 bytes)
    # 0x1040: AddressOfFunctions (4*n)
    # 0x1200: AddressOfNames (4*n)
    # 0x1400: AddressOfNameOrdinals (2*n)
    # 0x1600: DLL name + export names
    # 0x3000: Stubs (each 16 bytes: ret = 0xC3)
    
    aof_rva = 0x1040
    aon_rva = 0x1200
    aono_rva = 0x1400
    str_off = 0x1600
    
    dll_name_rva = str_off
    bname = name.encode("ascii") + b"\x00"
    buf[str_off:str_off+len(bname)] = bname
    str_off += len(bname)
    
    struct.pack_into("<IIHHIIIIIII", buf, exp_rva,
                     0, 0, 0, 0, dll_name_rva, 1,
                     n, n, aof_rva, aon_rva, aono_rva)
    
    stub_map = {}
    for idx, ename in enumerate(sorted_names):
        stub_rva = 0x8000 + idx * 16
        buf[stub_rva] = 0xC3 # ret
        struct.pack_into("<I", buf, aof_rva + idx * 4, stub_rva)
        struct.pack_into("<I", buf, aon_rva + idx * 4, str_off)
        struct.pack_into("<H", buf, aono_rva + idx * 2, idx)
        eb = ename.encode("ascii") + b"\x00"
        buf[str_off:str_off+len(eb)] = eb
        str_off += len(eb)
        stub_map[base_addr + stub_rva] = (name, ename)
    return bytes(buf), stub_map

def main():
    pe = pefile.PE(EXE_PATH, fast_load=True)
    image_base = pe.OPTIONAL_HEADER.ImageBase
    size_of_image = pe.OPTIONAL_HEADER.SizeOfImage
    ep = image_base + pe.OPTIONAL_HEADER.AddressOfEntryPoint
    
    print(f"[*] ImageBase={hex(image_base)} SizeOfImage={hex(size_of_image)} EP={hex(ep)}")
    
    uc = Uc(UC_ARCH_X86, UC_MODE_64)
    # Map target image
    uc.mem_map(image_base, (size_of_image + 0xFFF) & ~0xFFF, UC_PROT_ALL)
    
    with open(EXE_PATH, "rb") as f:
        raw = f.read()
    # Copy headers
    hdr_sz = pe.OPTIONAL_HEADER.SizeOfHeaders
    uc.mem_write(image_base, raw[:hdr_sz])
    # Copy sections with RawSize > 0
    for s in pe.sections:
        if s.SizeOfRawData > 0:
            data = raw[s.PointerToRawData : s.PointerToRawData + s.SizeOfRawData]
            uc.mem_write(image_base + s.VirtualAddress, data)
            
    # Map Stack
    stack_base = 0x000000007FF00000
    stack_size = 0x100000
    uc.mem_map(stack_base, stack_size, UC_PROT_ALL)
    rsp = stack_base + stack_size - 0x2000
    uc.reg_write(UC_X86_REG_RSP, rsp)
    # Return address sentinel
    ret_sentinel = 0x00000000DEAD0000
    uc.mem_map(ret_sentinel, 0x1000, UC_PROT_ALL)
    uc.mem_write(ret_sentinel, b"\xF4" * 16) # hlt
    uc.mem_write(rsp, struct.pack("<Q", ret_sentinel))
    
    # Map TEB / PEB / LDR
    sys_base = 0x00007FF800000000
    uc.mem_map(sys_base, 0x100000, UC_PROT_ALL)
    teb = sys_base + 0x0000
    peb = sys_base + 0x2000
    ldr = sys_base + 0x4000
    
    uc.reg_write(UC_X86_REG_GS_BASE, teb)
    uc.mem_write(teb + 0x30, struct.pack("<Q", teb))
    uc.mem_write(teb + 0x60, struct.pack("<Q", peb))
    uc.mem_write(peb + 0x10, struct.pack("<Q", image_base))
    uc.mem_write(peb + 0x18, struct.pack("<Q", ldr))
    
    # Fake DLLs
    k32_base = 0x00007FF810000000
    nt_base  = 0x00007FF820000000
    
    k32_exports = [
        "VirtualAlloc", "VirtualFree", "VirtualProtect", "VirtualQuery",
        "LoadLibraryA", "LoadLibraryW", "LoadLibraryExA", "LoadLibraryExW",
        "GetProcAddress", "GetModuleHandleA", "GetModuleHandleW",
        "ExitProcess", "TerminateProcess", "GetCurrentProcess",
        "IsDebuggerPresent", "CheckRemoteDebuggerPresent",
        "GetTickCount", "GetTickCount64", "QueryPerformanceCounter",
        "Sleep", "RtlAddFunctionTable", "GetLastError", "SetLastError",
        "CreateThread", "WaitForSingleObject", "CloseHandle",
        "HeapAlloc", "HeapFree", "GetProcessHeap",
        "InitializeCriticalSection", "EnterCriticalSection", "LeaveCriticalSection",
    ]
    nt_exports = [
        "NtAllocateVirtualMemory", "NtProtectVirtualMemory", "NtFreeVirtualMemory",
        "NtQueryInformationProcess", "NtSetInformationThread",
        "RtlAddFunctionTable", "RtlAllocateHeap", "RtlFreeHeap",
        "LdrLoadDll", "LdrGetProcedureAddress", "NtClose",
    ]
    
    k32_bytes, k32_map = build_fake_dll(k32_base, "KERNEL32.dll", {k: k for k in k32_exports})
    nt_bytes, nt_map = build_fake_dll(nt_base, "ntdll.dll", {k: k for k in nt_exports})
    
    uc.mem_map(k32_base, len(k32_bytes), UC_PROT_ALL)
    uc.mem_write(k32_base, k32_bytes)
    uc.mem_map(nt_base, len(nt_bytes), UC_PROT_ALL)
    uc.mem_write(nt_base, nt_bytes)
    
    stub_lookup = {}
    stub_lookup.update(k32_map)
    stub_lookup.update(nt_map)
    
    # Build LDR_DATA_TABLE_ENTRY list (InLoadOrderModuleList at ldr+0x10)
    # Entry 0: BEService.exe, Entry 1: ntdll.dll, Entry 2: KERNEL32.dll
    e0 = sys_base + 0x5000
    e1 = sys_base + 0x5200
    e2 = sys_base + 0x5400
    head = ldr + 0x10
    
    def write_ldr_entry(addr, flink, blink, dll_base, full_name, base_name):
        uc.mem_write(addr + 0x00, struct.pack("<QQ", flink, blink)) # InLoadOrderLinks
        uc.mem_write(addr + 0x10, struct.pack("<QQ", flink + 0x10, blink + 0x10)) # InMemoryOrderLinks
        uc.mem_write(addr + 0x20, struct.pack("<QQ", flink + 0x20, blink + 0x20)) # InInitializationOrderLinks
        uc.mem_write(addr + 0x30, struct.pack("<Q", dll_base))
        # UNICODE_STRING FullDllName at +0x48, BaseDllName at +0x58
        fb = full_name.encode("utf-16le") + b"\x00\x00"
        bb = base_name.encode("utf-16le") + b"\x00\x00"
        uc.mem_write(addr + 0x100, fb)
        uc.mem_write(addr + 0x180, bb)
        uc.mem_write(addr + 0x48, struct.pack("<HHQ", len(fb)-2, len(fb), addr + 0x100))
        uc.mem_write(addr + 0x58, struct.pack("<HHQ", len(bb)-2, len(bb), addr + 0x180))

    uc.mem_write(head, struct.pack("<QQ", e0, e2)) # InLoadOrderModuleList
    uc.mem_write(ldr + 0x20, struct.pack("<QQ", e0 + 0x10, e2 + 0x10))
    uc.mem_write(ldr + 0x30, struct.pack("<QQ", e0 + 0x20, e2 + 0x20))
    
    write_ldr_entry(e0, e1, head, image_base, r"C:\Windows\System32\BEService.exe", "BEService.exe")
    write_ldr_entry(e1, e2, e0, nt_base, r"C:\Windows\System32\ntdll.dll", "ntdll.dll")
    write_ldr_entry(e2, head, e1, k32_base, r"C:\Windows\System32\KERNEL32.dll", "KERNEL32.dll")
    
    # Dynamic heap & dynamic DLLs
    next_alloc = 0x0000010000000000
    next_dll_base = 0x00007FF830000000
    loaded_dlls = {"kernel32.dll": k32_base, "ntdll.dll": nt_base, "BEService.exe": image_base}
    dynamic_stubs = {}
    resolved_iat = [] # (dll, name, stub_addr)
    
    def alloc_mem(size):
        nonlocal next_alloc
        sz = (size + 0xFFF) & ~0xFFF
        if sz == 0: sz = 0x1000
        addr = next_alloc
        uc.mem_map(addr, sz, UC_PROT_ALL)
        next_alloc += sz + 0x10000
        return addr

    def get_or_load_dll(dll_name):
        nonlocal next_dll_base
        key = dll_name.lower()
        if not key.endswith(".dll") and not key.endswith(".exe"):
            key += ".dll"
        if key in loaded_dlls:
            return loaded_dlls[key]
        base = next_dll_base
        next_dll_base += 0x100000
        uc.mem_map(base, 0x10000, UC_PROT_ALL)
        loaded_dlls[key] = base
        print(f"  [API] LoadLibrary({dll_name}) -> {hex(base)}")
        return base

    def read_cstr(addr):
        if addr == 0: return ""
        out = bytearray()
        while True:
            b = uc.mem_read(addr, 1)[0]
            if b == 0 or len(out) > 260: break
            out.append(b)
            addr += 1
        return out.decode("latin1", "replace")

    def read_wstr(addr):
        if addr == 0: return ""
        out = bytearray()
        while True:
            b = uc.mem_read(addr, 2)
            if b == b"\x00\x00" or len(out) > 520: break
            out.extend(b)
            addr += 2
        return out.decode("utf-16le", "replace")

    next_dyn_stub = sys_base + 0x40000
    def make_dyn_stub(dll_name, func_name):
        nonlocal next_dyn_stub
        addr = next_dyn_stub
        next_dyn_stub += 16
        uc.mem_write(addr, b"\xC3")
        dynamic_stubs[addr] = (dll_name, func_name)
        resolved_iat.append((dll_name, func_name, addr))
        return addr

    oep_hit = None
    packer_start = image_base + 0x4494000
    packer_end = image_base + 0x6080000

    def hook_code(uc, address, size, user_data):
        nonlocal oep_hit
        if address in stub_lookup or address in dynamic_stubs:
            dll_name, func_name = stub_lookup.get(address) or dynamic_stubs[address]
            rcx = uc.reg_read(UC_X86_REG_RCX)
            rdx = uc.reg_read(UC_X86_REG_RDX)
            r8  = uc.reg_read(UC_X86_REG_R8)
            r9  = uc.reg_read(UC_X86_REG_R9)
            
            ret = 0
            if func_name == "VirtualAlloc":
                sz = rdx
                addr = rcx if rcx != 0 else alloc_mem(sz)
                print(f"  [API] VirtualAlloc({hex(rcx)}, {hex(rdx)}, {hex(r8)}, {hex(r9)}) -> {hex(addr)}")
                ret = addr
            elif func_name == "VirtualProtect":
                print(f"  [API] VirtualProtect({hex(rcx)}, {hex(rdx)}, {hex(r8)})")
                ret = 1
            elif func_name == "VirtualFree":
                ret = 1
            elif func_name in ("LoadLibraryA", "GetModuleHandleA"):
                s = read_cstr(rcx)
                ret = get_or_load_dll(s)
            elif func_name in ("LoadLibraryW", "GetModuleHandleW"):
                s = read_wstr(rcx)
                ret = get_or_load_dll(s)
            elif func_name == "LoadLibraryExA":
                s = read_cstr(rcx)
                ret = get_or_load_dll(s)
            elif func_name == "LoadLibraryExW":
                s = read_wstr(rcx)
                ret = get_or_load_dll(s)
            elif func_name == "GetProcAddress":
                mod_base = rcx
                dll_n = next((k for k, v in loaded_dlls.items() if v == mod_base), f"mod_{hex(mod_base)}")
                if rdx < 0x10000:
                    fname = f"Ordinal_{rdx}"
                else:
                    fname = read_cstr(rdx)
                # Check if in k32_map/nt_map
                found = None
                for sa, (dn, fn) in stub_lookup.items():
                    if dn.lower() == dll_n.lower() and fn == fname:
                        found = sa
                        break
                if found:
                    resolved_iat.append((dll_n, fname, found))
                    ret = found
                else:
                    ret = make_dyn_stub(dll_n, fname)
                if len(resolved_iat) <= 30 or len(resolved_iat) % 50 == 0:
                    print(f"  [API] GetProcAddress({dll_n}, {fname}) -> {hex(ret)} (count={len(resolved_iat)})")
            elif func_name == "IsDebuggerPresent":
                ret = 0
            elif func_name == "GetTickCount":
                ret = 1000
            elif func_name == "GetTickCount64":
                ret = 1000
            elif func_name == "QueryPerformanceCounter":
                uc.mem_write(rcx, struct.pack("<Q", 12345678))
                ret = 1
            elif func_name == "NtProtectVirtualMemory":
                ret = 0
            elif func_name == "NtAllocateVirtualMemory":
                sz = struct.unpack("<Q", uc.mem_read(r9, 8))[0]
                addr = alloc_mem(sz)
                uc.mem_write(rdx, struct.pack("<Q", addr))
                ret = 0
            elif func_name in ("RtlAddFunctionTable", "GetLastError"):
                ret = 1 if func_name == "RtlAddFunctionTable" else 0
            elif func_name == "GetProcessHeap":
                ret = sys_base + 0x80000
            elif func_name in ("HeapAlloc", "RtlAllocateHeap"):
                ret = alloc_mem(r8)
            else:
                print(f"  [API] Unhandled {dll_name}!{func_name}({hex(rcx)}, {hex(rdx)}, {hex(r8)}, {hex(r9)})")
                ret = 1
            uc.reg_write(UC_X86_REG_RAX, ret)
            return

        if address == ret_sentinel:
            print("[!] Hit return sentinel!")
            uc.emu_stop()
            return

        if image_base <= address < packer_start:
            print(f"[+] Reached unpacked OEP: {hex(address)}!")
            oep_hit = address
            uc.emu_stop()
            return

    def hook_unmapped(uc, access, address, size, value, user_data):
        rip = uc.reg_read(UC_X86_REG_RIP)
        rax = uc.reg_read(UC_X86_REG_RAX)
        rcx = uc.reg_read(UC_X86_REG_RCX)
        rdx = uc.reg_read(UC_X86_REG_RDX)
        print(f"[!] UNMAPPED access={access} addr={hex(address)} size={size} RIP={hex(rip)} RAX={hex(rax)} RCX={hex(rcx)} RDX={hex(rdx)}")
        return False

    uc.hook_add(UC_HOOK_MEM_UNMAPPED, hook_unmapped)
    # Targeted code hooks so Unicorn JIT runs at full speed on packer1 decompression!
    uc.hook_add(UC_HOOK_CODE, hook_code, None, image_base, packer_start - 1)
    uc.hook_add(UC_HOOK_CODE, hook_code, None, k32_base + 0x8000, k32_base + 0x10000)
    uc.hook_add(UC_HOOK_CODE, hook_code, None, nt_base + 0x8000, nt_base + 0x10000)
    uc.hook_add(UC_HOOK_CODE, hook_code, None, sys_base + 0x40000, sys_base + 0x80000)
    uc.hook_add(UC_HOOK_CODE, hook_code, None, ret_sentinel, ret_sentinel + 16)
    
    try:
        print("[*] Starting emulation...", flush=True)
        uc.emu_start(ep, ret_sentinel, count=0)
    except UcError as e:
        rip = uc.reg_read(UC_X86_REG_RIP)
        print(f"[!] UcError at RIP={hex(rip)}: {e}")
    
    print(f"[*] Emulation finished. OEP={hex(oep_hit) if oep_hit else None}, resolved_iat={len(resolved_iat)}")
    
    if oep_hit:
        # Dump full image from memory
        dumped = bytearray(uc.mem_read(image_base, size_of_image))
        # Fix PE header: set RawAddress = VirtualAddress, RawSize = VirtualSize for all sections, update OEP
        pe_dump = pefile.PE(data=dumped, fast_load=True)
        for s in pe_dump.sections:
            s.PointerToRawData = s.VirtualAddress
            s.SizeOfRawData = (s.Misc_VirtualSize + 0x1FF) & ~0x1FF
        pe_dump.OPTIONAL_HEADER.AddressOfEntryPoint = oep_hit - image_base
        out_bytes = pe_dump.write()
        with open(OUT_PATH, "wb") as f:
            f.write(out_bytes)
        print(f"[+] Wrote {OUT_PATH} ({len(out_bytes)} bytes)")
        # Save resolved IAT log
        with open(os.path.join(BASE_DIR, "analysis", "diddy_exe_iat.txt"), "w") as f:
            for dn, fn, sa in resolved_iat:
                f.write(f"{dn}!{fn} @ {hex(sa)}\n")

if __name__ == "__main__":
    main()
