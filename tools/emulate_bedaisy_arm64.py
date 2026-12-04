import os, struct, pefile
from unicorn import *
from unicorn.arm64_const import *

BASE_DIR = r"C:\Users\djsdss\Downloads\BattlEye"
SYS2_PATH = os.path.join(BASE_DIR, "BEDaisy_arm64.sys")

def main():
    pe = pefile.PE(SYS2_PATH, fast_load=False)
    ib = pe.OPTIONAL_HEADER.ImageBase
    sz = pe.OPTIONAL_HEADER.SizeOfImage
    ep = ib + pe.OPTIONAL_HEADER.AddressOfEntryPoint
    print(f"[*] BEDaisy_arm64.sys ImageBase={hex(ib)} SizeOfImage={hex(sz)} EP={hex(ep)}")

    uc = Uc(UC_ARCH_ARM64, UC_MODE_ARM)
    # Enable VFP/NEON (CPACR_EL1) just in case
    try:
        cpacr = uc.reg_read(UC_ARM64_REG_CPACR_EL1)
        uc.reg_write(UC_ARM64_REG_CPACR_EL1, cpacr | (3 << 20))
    except Exception:
        pass

    uc.mem_map(ib, (sz + 0xFFF) & ~0xFFF, UC_PROT_ALL)
    with open(SYS2_PATH, "rb") as f:
        raw = f.read()
    uc.mem_write(ib, raw[:pe.OPTIONAL_HEADER.SizeOfHeaders])
    for s in pe.sections:
        if s.SizeOfRawData > 0:
            uc.mem_write(ib + s.VirtualAddress, raw[s.PointerToRawData : s.PointerToRawData + s.SizeOfRawData])

    # Initialize __security_cookie at 0x140459000 to non-default value
    uc.mem_write(0x140459000, struct.pack("<Q", 0x123456789ABCDEF0))

    # Stack
    stack_base = 0x000000007FF00000
    uc.mem_map(stack_base, 0x100000, UC_PROT_ALL)
    sp = stack_base + 0xF0000
    uc.reg_write(UC_ARM64_REG_SP, sp)

    ret_sentinel = 0x00000000DEAD0000
    uc.mem_map(ret_sentinel, 0x1000, UC_PROT_ALL)
    uc.reg_write(UC_ARM64_REG_X30, ret_sentinel)

    # Fake DriverObject (X0) & RegistryPath (X1)
    drv_obj = 0x0000000080000000
    reg_path = 0x0000000080010000
    uc.mem_map(drv_obj, 0x20000, UC_PROT_ALL)
    reg_str = r"\Registry\Machine\System\CurrentControlSet\Services\BEDaisy".encode("utf-16le") + b"\x00\x00"
    uc.mem_write(reg_path + 0x100, reg_str)
    uc.mem_write(reg_path, struct.pack("<HHQ", len(reg_str)-2, len(reg_str), reg_path + 0x100))
    uc.reg_write(UC_ARM64_REG_X0, drv_obj)
    uc.reg_write(UC_ARM64_REG_X1, reg_path)

    # Map IAT stubs
    iat_base = 0x0000000090000000
    uc.mem_map(iat_base, 0x10000, UC_PROT_ALL)
    pool_next = 0x00000000A0000000
    def alloc_pool(sz):
        nonlocal pool_next
        asz = (sz + 0xFFF) & ~0xFFF
        if asz == 0: asz = 0x1000
        a = pool_next
        uc.mem_map(a, asz, UC_PROT_ALL)
        pool_next += asz + 0x10000
        return a
    iat_map = {}
    idx = 0
    for e in pe.DIRECTORY_ENTRY_IMPORT:
        dll = e.dll.decode()
        for imp in e.imports:
            name = imp.name.decode() if imp.name else f"Ord_{imp.ordinal}"
            stub = iat_base + idx * 16
            # ARM64 RET = 0xD65F03C0
            uc.mem_write(stub, struct.pack("<I", 0xD65F03C0))
            uc.mem_write(imp.address, struct.pack("<Q", stub))
            iat_map[stub] = (dll, name)
            idx += 1

    # Track writes to .text/.data
    writes = []
    def hook_write(uc, access, address, size, value, user_data):
        if ib <= address < ib + sz:
            if len(writes) < 30:
                writes.append((uc.reg_read(UC_ARM64_REG_PC), address, size, value))
    uc.hook_add(UC_HOOK_MEM_WRITE, hook_write)

    dyn_idx = 0
    dyn_base = iat_base + 0x2000
    def make_dyn_stub(name):
        nonlocal dyn_idx
        addr = dyn_base + dyn_idx * 16
        dyn_idx += 1
        uc.mem_write(addr, struct.pack("<I", 0xD65F03C0)) # RET
        iat_map[addr] = ("ntoskrnl_dyn", name)
        return addr

    def hook_code(uc, address, size, user_data):
        if address == ret_sentinel:
            print("[+] DriverEntry returned! X0 =", hex(uc.reg_read(UC_ARM64_REG_X0)))
            uc.emu_stop()
            return
        if address in iat_map:
            dll, name = iat_map[address]
            x0 = uc.reg_read(UC_ARM64_REG_X0)
            x1 = uc.reg_read(UC_ARM64_REG_X1)
            x2 = uc.reg_read(UC_ARM64_REG_X2)
            if name == "MmGetSystemRoutineAddress":
                ln, ml, buf = struct.unpack("<HH4xQ", uc.mem_read(x0, 16))
                fn = uc.mem_read(buf, ln).decode("utf-16le", "replace")
                stub = make_dyn_stub(fn)
                print(f"  [API] MmGetSystemRoutineAddress('{fn}') -> {hex(stub)}")
                uc.reg_write(UC_ARM64_REG_X0, stub)
            elif name == "FltGetRoutineAddress":
                out = bytearray()
                a = x0
                while len(out) < 128:
                    b = uc.mem_read(a, 1)[0]
                    if b == 0: break
                    out.append(b); a += 1
                fn = out.decode("latin1", "replace")
                stub = make_dyn_stub(fn)
                print(f"  [API] FltGetRoutineAddress('{fn}') -> {hex(stub)}")
                uc.reg_write(UC_ARM64_REG_X0, stub)
            elif name == "KeGetCurrentIrql":
                uc.reg_write(UC_ARM64_REG_X0, 0)
            elif name == "KeGetCurrentThread":
                uc.reg_write(UC_ARM64_REG_X0, 0x80020000)
            elif name == "__chkstk":
                pass
            elif name == "ExAllocatePoolWithTag" or name == "ExAllocatePool2" or name == "ExAllocatePool":
                sz = x1
                addr = alloc_pool(sz)
                print(f"  [DYN] {name}(size={hex(sz)}) -> {hex(addr)}")
                uc.reg_write(UC_ARM64_REG_X0, addr)
            elif name == "RtlInitUnicodeString":
                if x1:
                    out = bytearray()
                    a = x1
                    while len(out) < 512:
                        w = uc.mem_read(a, 2)
                        if w == b"\x00\x00": break
                        out.extend(w); a += 2
                    ln = len(out)
                    uc.mem_write(x0, struct.pack("<HH4xQ", ln, ln + 2, x1))
                    s = out.decode("utf-16le", "replace")
                    print(f"  [STR] RtlInitUnicodeString('{s}')")
                else:
                    uc.mem_write(x0, struct.pack("<HH4xQ", 0, 0, 0))
            elif name == "IoCreateDevice":
                # (DriverObject, DevExtSize, DeviceName, DeviceType, DevChars, Exclusive, *DeviceObject)
                dev_obj_ptr = uc.reg_read(UC_ARM64_REG_X6)
                dev_obj = alloc_pool(0x200)
                if x2:
                    ln, ml, buf = struct.unpack("<HH4xQ", uc.mem_read(x2, 16))
                    dname = uc.mem_read(buf, ln).decode("utf-16le", "replace")
                    print(f"  [DYN] IoCreateDevice(name='{dname}') -> {hex(dev_obj)}")
                uc.mem_write(dev_obj_ptr, struct.pack("<Q", dev_obj))
                uc.reg_write(UC_ARM64_REG_X0, 0)
            elif name == "IoCreateSymbolicLink":
                ln1, _, b1 = struct.unpack("<HH4xQ", uc.mem_read(x0, 16))
                ln2, _, b2 = struct.unpack("<HH4xQ", uc.mem_read(x1, 16))
                s1 = uc.mem_read(b1, ln1).decode("utf-16le", "replace")
                s2 = uc.mem_read(b2, ln2).decode("utf-16le", "replace")
                print(f"  [DYN] IoCreateSymbolicLink('{s1}' -> '{s2}')")
                uc.reg_write(UC_ARM64_REG_X0, 0)
            elif name == "RtlGetVersion":
                # OSVERSIONINFOW: dwMajorVersion=10, dwMinorVersion=0, dwBuildNumber=22621
                uc.mem_write(x0 + 4, struct.pack("<III", 10, 0, 22621))
                uc.reg_write(UC_ARM64_REG_X0, 0)
            elif name in ("ObRegisterCallbacks", "PsSetCreateProcessNotifyRoutineEx", "PsSetCreateThreadNotifyRoutine", "PsSetLoadImageNotifyRoutine", "CmRegisterCallbackEx"):
                print(f"  [CALLBACK] {name}(x0={hex(x0)}, x1={hex(x1)}, x2={hex(x2)})")
                if name == "ObRegisterCallbacks":
                    # OB_CALLBACK_REGISTRATION: Version(2), OpRegCount(2), Altitude(16), RegContext(8), OpReg(8)
                    ver, cnt = struct.unpack("<HH", uc.mem_read(x0, 4))
                    alt_ln, _, alt_buf = struct.unpack("<HH4xQ", uc.mem_read(x0 + 8, 16))
                    op_reg_ptr = struct.unpack("<Q", uc.mem_read(x0 + 0x20, 8))[0]
                    alt = uc.mem_read(alt_buf, alt_ln).decode("utf-16le", "replace") if alt_buf else ""
                    print(f"    -> Version={hex(ver)} Count={cnt} Altitude='{alt}' OpReg={hex(op_reg_ptr)}")
                    for i in range(min(cnt, 4)):
                        off = op_reg_ptr + i * 0x20
                        obj_t, ops, pre, post = struct.unpack("<Q4xI4xQQ", uc.mem_read(off, 0x20)) if False else (0,0,0,0)
                        # OB_OPERATION_REGISTRATION: ObjectType(8), Operations(4+4), PreOp(8), PostOp(8)
                        obj_t, ops, pre, post = struct.unpack("<QI4xQQ", uc.mem_read(off, 32))
                        print(f"       [{i}] Ops={hex(ops)} PreOp={hex(pre)} PostOp={hex(post)}")
                    if x1:
                        uc.mem_write(x1, struct.pack("<Q", 0xCAFEBABE))
                uc.reg_write(UC_ARM64_REG_X0, 0)
            else:
                print(f"  [DYN] {dll}!{name}(x0={hex(x0)}, x1={hex(x1)}, x2={hex(x2)})")
                uc.reg_write(UC_ARM64_REG_X0, 0)

    uc.hook_add(UC_HOOK_CODE, hook_code, None, iat_base, iat_base + 0x10000)
    uc.hook_add(UC_HOOK_CODE, hook_code, None, ret_sentinel, ret_sentinel + 16)

    def hook_unmapped(uc, access, address, size, value, user_data):
        print(f"[!] UNMAPPED access={access} addr={hex(address)} PC={hex(uc.reg_read(UC_ARM64_REG_PC))}")
        return False
    uc.hook_add(UC_HOOK_MEM_UNMAPPED, hook_unmapped)

    try:
        uc.emu_start(ep, ret_sentinel, count=50_000_000)
    except UcError as e:
        print(f"[!] UcError at PC={hex(uc.reg_read(UC_ARM64_REG_PC))}: {e}")

    print("[*] DriverObject MajorFunctions:")
    for i in range(28):
        ptr = struct.unpack("<Q", uc.mem_read(drv_obj + 0x70 + i * 8, 8))[0]
        if ptr:
            print(f"  MajorFunction[{i:#x}] = {hex(ptr)}")
    unload = struct.unpack("<Q", uc.mem_read(drv_obj + 0x68, 8))[0]
    if unload:
        print(f"  DriverUnload = {hex(unload)}")

    # Dump arm64-unpacked.sys (with initialized .data)
    dumped = bytearray(uc.mem_read(ib, sz))
    pe_dump = pefile.PE(data=dumped, fast_load=True)
    for s in pe_dump.sections:
        s.PointerToRawData = s.VirtualAddress
        s.SizeOfRawData = (s.Misc_VirtualSize + 0x1FF) & ~0x1FF
    out_arm = os.path.join(BASE_DIR, "arm64-unpacked.sys")
    with open(out_arm, "wb") as f:
        f.write(pe_dump.write())
    print(f"[+] Wrote {out_arm}")

    print(f"[*] PC at stop: {hex(uc.reg_read(UC_ARM64_REG_PC))}")
    print(f"[*] Writes to image ({len(writes)}):")
    for pc, addr, size, val in writes[:20]:
        print(f"  PC={hex(pc)} -> [{hex(addr)}] ({size}B) = {hex(val)}")

if __name__ == "__main__":
    main()
