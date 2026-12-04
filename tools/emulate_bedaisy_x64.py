import os, struct, pefile
from unicorn import *
from unicorn.x86_const import *

BASE_DIR = r"C:\Users\djsdss\Downloads\BattlEye"
SYS1_PATH = os.path.join(BASE_DIR, "BEDaisy_x64.sys")
OUT_PATH = os.path.join(BASE_DIR, "amd64-unpacked.sys")

def build_fake_sys(base_addr, name, exports):
    buf = bytearray(0x20000)
    struct.pack_into("<H", buf, 0, 0x5A4D)
    struct.pack_into("<I", buf, 0x3C, 0x80)
    struct.pack_into("<I", buf, 0x80, 0x00004550)
    struct.pack_into("<HHIIIHH", buf, 0x84, 0x8664, 1, 0, 0, 0, 0xF0, 0x2022)
    opt_off = 0x98
    struct.pack_into("<HBB", buf, opt_off, 0x020B, 14, 0)
    struct.pack_into("<QII", buf, opt_off + 24, base_addr, 0x1000, 0x1000)
    struct.pack_into("<II", buf, opt_off + 56, 0x20000, 0x400)
    struct.pack_into("<I", buf, opt_off + 108, 16)
    exp_rva = 0x1000
    struct.pack_into("<II", buf, opt_off + 112, exp_rva, 0x2000)
    sorted_names = sorted(exports)
    n = len(sorted_names)
    aof_rva, aon_rva, aono_rva, str_off = 0x1040, 0x1800, 0x2000, 0x2400
    bname = name.encode("ascii") + b"\x00"
    buf[str_off:str_off+len(bname)] = bname
    dll_name_rva = str_off
    str_off += len(bname)
    struct.pack_into("<IIHHIIIIIII", buf, exp_rva, 0, 0, 0, 0, dll_name_rva, 1, n, n, aof_rva, aon_rva, aono_rva)
    stub_map = {}
    for idx, ename in enumerate(sorted_names):
        stub_rva = 0x8000 + idx * 16
        buf[stub_rva] = 0xC3
        struct.pack_into("<I", buf, aof_rva + idx * 4, stub_rva)
        struct.pack_into("<I", buf, aon_rva + idx * 4, str_off)
        struct.pack_into("<H", buf, aono_rva + idx * 2, idx)
        eb = ename.encode("ascii") + b"\x00"
        buf[str_off:str_off+len(eb)] = eb
        str_off += len(eb)
        stub_map[base_addr + stub_rva] = (name, ename)
    return bytes(buf), stub_map

def main():
    pe = pefile.PE(SYS1_PATH, fast_load=False)
    ib = pe.OPTIONAL_HEADER.ImageBase
    sz = pe.OPTIONAL_HEADER.SizeOfImage
    ep = ib + pe.OPTIONAL_HEADER.AddressOfEntryPoint
    print(f"[*] BEDaisy_x64.sys ImageBase={hex(ib)} SizeOfImage={hex(sz)} EP={hex(ep)}")

    uc = Uc(UC_ARCH_X86, UC_MODE_64)
    uc.mem_map(ib, (sz + 0xFFF) & ~0xFFF, UC_PROT_ALL)
    with open(SYS1_PATH, "rb") as f:
        raw = f.read()
    uc.mem_write(ib, raw[:pe.OPTIONAL_HEADER.SizeOfHeaders])
    for s in pe.sections:
        if s.SizeOfRawData > 0:
            uc.mem_write(ib + s.VirtualAddress, raw[s.PointerToRawData : s.PointerToRawData + s.SizeOfRawData])

    # Initialize __security_cookie at 0x14002a138 to non-default value
    uc.mem_write(0x14002a138, struct.pack("<Q", 0x123456789ABCDEF0))

    stack_base = 0x000000007FF00000
    uc.mem_map(stack_base, 0x100000, UC_PROT_ALL)
    rsp = stack_base + 0xF0000
    uc.reg_write(UC_X86_REG_RSP, rsp)
    ret_sentinel = 0x00000000DEAD0000
    uc.mem_map(ret_sentinel, 0x1000, UC_PROT_ALL)
    uc.mem_write(rsp, struct.pack("<Q", ret_sentinel))

    # Fake KPCR at GS_BASE
    kpcr = 0x0000000081000000
    uc.mem_map(kpcr, 0x10000, UC_PROT_ALL)
    uc.reg_write(UC_X86_REG_GS_BASE, kpcr)
    kthread = kpcr + 0x2000
    uc.mem_write(kpcr + 0x188, struct.pack("<Q", kthread)) # CurrentThread

    # Fake ntoskrnl.exe with comprehensive kernel exports
    nt_base = 0x0000000090000000
    nt_exports = [
        "RtlPcToFileHeader", "MmGetSystemRoutineAddress", "RtlInitUnicodeString",
        "RtlInitAnsiString", "RtlAnsiStringToUnicodeString", "RtlUnicodeStringToAnsiString",
        "RtlFreeUnicodeString", "RtlFreeAnsiString", "RtlGetVersion", "RtlRandomEx",
        "RtlImageNtHeader", "RtlCompareMemory", "RtlCopyMemory", "RtlZeroMemory",
        "ExAllocatePoolWithTag", "ExAllocatePool2", "ExAllocatePool", "ExFreePoolWithTag", "ExFreePool",
        "IoCreateDevice", "IoCreateSymbolicLink", "IoDeleteDevice", "IoDeleteSymbolicLink",
        "IofCompleteRequest", "IoGetCurrentProcess", "IoGetTopLevelIrp", "IoGetDeviceObjectPointer",
        "RtlCompareUnicodeString", "RtlEqualUnicodeString", "KeBugCheckEx",
        "KeInitializeEvent", "KeSetEvent", "KeInitializeMutex", "KeReleaseMutex",
        "KeWaitForSingleObject", "KeGetCurrentIrql", "KeGetCurrentThread",
        "ObRegisterCallbacks", "ObUnRegisterCallbacks", "ObReferenceObjectByHandle",
        "ObfReferenceObject", "ObfDereferenceObject", "ObOpenObjectByPointer", "ObQueryNameString",
        "PsCreateSystemThread", "PsTerminateSystemThread", "PsSetCreateProcessNotifyRoutineEx",
        "PsSetCreateThreadNotifyRoutine", "PsRemoveCreateThreadNotifyRoutine",
        "PsSetLoadImageNotifyRoutine", "PsRemoveLoadImageNotifyRoutine",
        "PsGetCurrentProcessId", "PsGetCurrentThreadId", "PsGetProcessId", "PsGetThreadId",
        "PsGetThreadProcessId", "PsLookupProcessByProcessId", "PsLookupThreadByThreadId",
        "PsGetThreadProcess", "PsGetProcessImageFileName", "PsGetProcessInheritedFromUniqueProcessId",
        "ZwOpenFile", "ZwQueryInformationFile", "ZwReadFile", "ZwClose", "ZwDeviceIoControlFile",
        "ZwOpenDirectoryObject", "ZwQueryDirectoryObject", "ZwQuerySystemInformation",
        "ZwQueryInformationThread", "ZwQueryInformationProcess", "ZwOpenProcess",
        "ZwSuspendThread", "ZwGetContextThread", "ZwProtectVirtualMemory",
        "NtReadVirtualMemory", "NtWriteVirtualMemory", "NtDeviceIoControlFile",
        "MmIsAddressValid", "ProbeForRead", "ProbeForWrite", "CmRegisterCallbackEx", "CmUnRegisterCallback",
        "IoQueryFileDosDeviceName", "PsAcquireProcessExitSynchronization", "PsReleaseProcessExitSynchronization",
        "ExfUnblockPushLock", "ExEnumHandleTable", "ZwQueryDirectoryObject", "ObOpenObjectByName",
        "MmProbeAndLockPages", "MmUnlockPages", "IoAllocateMdl", "IoFreeMdl", "ObReferenceObjectByName",
        "ZwOpenSection", "KeStackAttachProcess", "KeUnstackDetachProcess", "PsGetProcessPeb",
        "RtlWalkFrameChain", "KeInitializeApc", "KeInsertQueueApc", "ZwTerminateProcess",
        "MmUnmapViewOfSection", "PsSuspendProcess", "PsResumeProcess", "ZwCreateSection",
        "ZwMapViewOfSection", "ZwUnmapViewOfSection", "IoThreadToProcess", "ZwAllocateVirtualMemory",
        "ZwFreeVirtualMemory", "PsGetContextThread", "MmCopyVirtualMemory", "ZwOpenThread",
        "MmMapIoSpace", "MmUnmapIoSpace", "MmGetPhysicalAddress", "KeDelayExecutionThread",
        "PsGetProcessSessionId", "MmCopyMemory", "ZwTraceControl",
        "IoFileObjectType", "PsProcessType", "PsThreadType", "PsInitialSystemProcess",
        "IoDriverObjectType", "NtBuildNumber",
        "_stricmp", "_strnicmp", "wcsncmp", "wcslen", "_wcsnicmp", "wcsncat", "wcsstr", "_wcsicmp", "_wcslwr", "wcscmp",
    ]
    nt_bytes, nt_map = build_fake_sys(nt_base, "ntoskrnl.exe", nt_exports)
    uc.mem_map(nt_base, len(nt_bytes), UC_PROT_ALL)
    uc.mem_write(nt_base, nt_bytes)

    flt_base = 0x0000000091000000
    flt_exports = [
        "FltGetRoutineAddress", "FltRegisterFilter", "FltUnregisterFilter", "FltStartFiltering",
        "FltGetFileNameInformation", "FltReleaseFileNameInformation", "FltReadFile",
        "FltQueryInformationFile", "FltGetRequestorProcess", "FltGetRequestorProcessId",
    ]
    flt_bytes, flt_map = build_fake_sys(flt_base, "FLTMGR.SYS", flt_exports)
    uc.mem_map(flt_base, len(flt_bytes), UC_PROT_ALL)
    uc.mem_write(flt_base, flt_bytes)

    # Fake IDT & GDT so sidt / sgdt return valid ntoskrnl ISR pointers
    idt_base = 0x0000000082000000
    uc.mem_map(idt_base, 0x10000, UC_PROT_ALL)
    isr_addr = nt_base + 0x8000
    idt_entry = struct.pack("<HHHHI4x", isr_addr & 0xFFFF, 0x10, 0x8E00, (isr_addr >> 16) & 0xFFFF, (isr_addr >> 32) & 0xFFFFFFFF)
    uc.mem_write(idt_base, idt_entry * 256)
    uc.reg_write(UC_X86_REG_IDTR, (0, idt_base, 0xFFF, 0))
    uc.reg_write(UC_X86_REG_GDTR, (0, idt_base + 0x2000, 0xFF, 0))

    # Fake DriverObject (RCX) & RegistryPath (RDX)
    drv_obj = 0x0000000080000000
    reg_path = 0x0000000080010000
    uc.mem_map(drv_obj, 0x20000, UC_PROT_ALL)
    reg_str = r"\Registry\Machine\System\CurrentControlSet\Services\BEDaisy".encode("utf-16le") + b"\x00\x00"
    uc.mem_write(reg_path + 0x100, reg_str)
    uc.mem_write(reg_path, struct.pack("<HH4xQ", len(reg_str)-2, len(reg_str), reg_path + 0x100))
    uc.reg_write(UC_X86_REG_RCX, drv_obj)
    uc.reg_write(UC_X86_REG_RDX, reg_path)

    # Patch IAT
    iat_map = dict(nt_map)
    iat_map.update(flt_map)
    for e in pe.DIRECTORY_ENTRY_IMPORT:
        for imp in e.imports:
            name = imp.name.decode() if imp.name else f"Ord_{imp.ordinal}"
            for sa, (dn, fn) in nt_map.items():
                if fn == name:
                    uc.mem_write(imp.address, struct.pack("<Q", sa))
                    print(f"  [IAT] Patched {name} @ {hex(imp.address)} -> {hex(sa)}")

    pool_next = 0x00000000A0000000
    def alloc_pool(sz):
        nonlocal pool_next
        asz = (sz + 0xFFF) & ~0xFFF
        if asz == 0: asz = 0x1000
        a = pool_next
        uc.mem_map(a, asz, UC_PROT_ALL)
        pool_next += asz + 0x10000
        return a

    dyn_idx = 0
    dyn_base = nt_base + 0x10000
    def make_dyn_stub(name):
        nonlocal dyn_idx
        addr = dyn_base + dyn_idx * 16
        dyn_idx += 1
        uc.mem_write(addr, b"\xC3")
        iat_map[addr] = ("ntoskrnl_dyn", name)
        return addr

    def hook_code(uc, address, size, user_data):
        if address == ret_sentinel:
            print("[+] DriverEntry returned! RAX =", hex(uc.reg_read(UC_X86_REG_RAX)))
            uc.emu_stop()
            return
        if address in iat_map:
            dll, name = iat_map[address]
            rcx = uc.reg_read(UC_X86_REG_RCX)
            rdx = uc.reg_read(UC_X86_REG_RDX)
            r8  = uc.reg_read(UC_X86_REG_R8)
            r9  = uc.reg_read(UC_X86_REG_R9)
            if name == "RtlPcToFileHeader":
                # (PcValue, *BaseOfImage) -> returns BaseOfImage
                base_out = nt_base if rcx >= nt_base else ib
                if rdx:
                    uc.mem_write(rdx, struct.pack("<Q", base_out))
                uc.reg_write(UC_X86_REG_RAX, base_out)
                print(f"  [API] RtlPcToFileHeader({hex(rcx)}) -> {hex(base_out)}")
            elif name == "MmGetSystemRoutineAddress":
                ln, ml, buf = struct.unpack("<HH4xQ", uc.mem_read(rcx, 16))
                fn = uc.mem_read(buf, ln).decode("utf-16le", "replace")
                stub = make_dyn_stub(fn)
                print(f"  [API] MmGetSystemRoutineAddress('{fn}') -> {hex(stub)}")
                uc.reg_write(UC_X86_REG_RAX, stub)
            elif name == "FltGetRoutineAddress":
                out = bytearray()
                a = rcx
                while len(out) < 128:
                    b = uc.mem_read(a, 1)[0]
                    if b == 0: break
                    out.append(b); a += 1
                fn = out.decode("latin1", "replace")
                stub = make_dyn_stub(fn)
                print(f"  [API] FltGetRoutineAddress('{fn}') -> {hex(stub)}")
                uc.reg_write(UC_X86_REG_RAX, stub)
            elif name == "MmGetPhysicalAddress":
                uc.reg_write(UC_X86_REG_RAX, rcx)
            elif name == "MmMapIoSpace":
                uc.reg_write(UC_X86_REG_RAX, rcx)
            elif name == "RtlInitUnicodeString":
                if rdx:
                    out = bytearray()
                    a = rdx
                    while len(out) < 512:
                        w = uc.mem_read(a, 2)
                        if w == b"\x00\x00": break
                        out.extend(w); a += 2
                    ln = len(out)
                    uc.mem_write(rcx, struct.pack("<HH4xQ", ln, ln + 2, rdx))
                    print(f"  [STR] RtlInitUnicodeString('{out.decode('utf-16le', 'replace')}')")
                else:
                    uc.mem_write(rcx, struct.pack("<HH4xQ", 0, 0, 0))
            elif name in ("ExAllocatePoolWithTag", "ExAllocatePool2", "ExAllocatePool"):
                addr = alloc_pool(rdx)
                uc.reg_write(UC_X86_REG_RAX, addr)
            elif name == "ZwQuerySystemInformation":
                if rcx == 0xb: # SystemModuleInformation
                    needed = 8 + 2 * 296
                    if r9: uc.mem_write(r9, struct.pack("<I", needed))
                    if rdx == 0 or r8 < needed:
                        uc.reg_write(UC_X86_REG_RAX, 0xC0000004) # STATUS_INFO_LENGTH_MISMATCH
                    else:
                        uc.mem_write(rdx, struct.pack("<II", 2, 0))
                        # Entry 0: ntoskrnl.exe, Entry 1: FLTMGR.SYS (RTL_PROCESS_MODULE_INFORMATION = 296 bytes on x64)
                        for idx, (mbase, mpath) in enumerate([(nt_base, b"\\SystemRoot\\system32\\ntoskrnl.exe"), (flt_base, b"\\SystemRoot\\system32\\drivers\\FLTMGR.SYS")]):
                            off = rdx + 8 + idx * 296
                            struct.pack_into("<QQQIIHHH", uc_buf := bytearray(296), 0, 0, 0, mbase, 0x20000, 0, idx, 0, 0)
                            # FullPathName at +40 (256 bytes), OffsetToFileName at +38
                            fname_off = mpath.rfind(b"\\") + 1
                            struct.pack_into("<H", uc_buf, 38, fname_off)
                            uc_buf[40:40+len(mpath)] = mpath
                            uc.mem_write(off, bytes(uc_buf))
                        uc.reg_write(UC_X86_REG_RAX, 0)
                else:
                    uc.reg_write(UC_X86_REG_RAX, 0)
            elif name == "IoCreateDevice":
                # (DriverObject, DevExtSize, DeviceName, DeviceType, DevChars, Exclusive, *DeviceObject)
                rsp_cur = uc.reg_read(UC_X86_REG_RSP)
                dev_obj_ptr = struct.unpack("<Q", uc.mem_read(rsp_cur + 0x38, 8))[0]
                dev_obj = alloc_pool(0x200)
                if r8:
                    ln, ml, buf = struct.unpack("<HH4xQ", uc.mem_read(r8, 16))
                    dname = uc.mem_read(buf, ln).decode("utf-16le", "replace")
                    print(f"  [DYN] IoCreateDevice(name='{dname}') -> {hex(dev_obj)}")
                if dev_obj_ptr:
                    uc.mem_write(dev_obj_ptr, struct.pack("<Q", dev_obj))
                uc.reg_write(UC_X86_REG_RAX, 0)
            elif name == "IoCreateSymbolicLink":
                ln1, _, b1 = struct.unpack("<HH4xQ", uc.mem_read(rcx, 16))
                ln2, _, b2 = struct.unpack("<HH4xQ", uc.mem_read(rdx, 16))
                s1 = uc.mem_read(b1, ln1).decode("utf-16le", "replace")
                s2 = uc.mem_read(b2, ln2).decode("utf-16le", "replace")
                print(f"  [DYN] IoCreateSymbolicLink('{s1}' -> '{s2}')")
                uc.reg_write(UC_X86_REG_RAX, 0)
            elif name == "RtlGetVersion":
                uc.mem_write(rcx + 4, struct.pack("<III", 10, 0, 22621))
                uc.reg_write(UC_X86_REG_RAX, 0)
            elif name in ("ObRegisterCallbacks", "PsSetCreateProcessNotifyRoutineEx", "PsSetCreateThreadNotifyRoutine", "PsSetLoadImageNotifyRoutine", "CmRegisterCallbackEx"):
                print(f"  [CALLBACK] {name}(rcx={hex(rcx)}, rdx={hex(rdx)}, r8={hex(r8)})")
                if name == "ObRegisterCallbacks":
                    ver, cnt = struct.unpack("<HH", uc.mem_read(rcx, 4))
                    op_reg_ptr = struct.unpack("<Q", uc.mem_read(rcx + 0x20, 8))[0]
                    print(f"    -> Version={hex(ver)} Count={cnt} OpReg={hex(op_reg_ptr)}")
                    for i in range(min(cnt, 4)):
                        off = op_reg_ptr + i * 0x20
                        obj_t, ops, pre, post = struct.unpack("<QI4xQQ", uc.mem_read(off, 32))
                        print(f"       [{i}] Ops={hex(ops)} PreOp={hex(pre)} PostOp={hex(post)}")
                uc.reg_write(UC_X86_REG_RAX, 0)
            else:
                print(f"  [DYN] {dll}!{name}(rcx={hex(rcx)}, rdx={hex(rdx)}, r8={hex(r8)})")
                uc.reg_write(UC_X86_REG_RAX, 0)

    uc.hook_add(UC_HOOK_CODE, hook_code, None, nt_base, nt_base + 0x20000)
    uc.hook_add(UC_HOOK_CODE, hook_code, None, flt_base, flt_base + 0x20000)
    uc.hook_add(UC_HOOK_CODE, hook_code, None, ret_sentinel, ret_sentinel + 16)

    def hook_read(uc, access, address, size, value, user_data):
        if drv_obj <= address < drv_obj + 0x200 or kpcr <= address < kpcr + 0x400 or reg_path <= address < reg_path + 0x200:
            print(f"  [READ] @ {hex(address)} ({size}B) from RIP={hex(uc.reg_read(UC_X86_REG_RIP))}")
    uc.hook_add(UC_HOOK_MEM_READ, hook_read)

    def hook_unmapped(uc, access, address, size, value, user_data):
        rip = uc.reg_read(UC_X86_REG_RIP)
        rsp = uc.reg_read(UC_X86_REG_RSP)
        rdx = uc.reg_read(UC_X86_REG_RDX)
        print(f"[!] UNMAPPED access={access} addr={hex(address)} RIP={hex(rip)} RSP={hex(rsp)} RDX={hex(rdx)}")
        return False
    uc.hook_add(UC_HOOK_MEM_UNMAPPED, hook_unmapped)

    try:
        uc.emu_start(ep, ret_sentinel, count=50_000_000)
    except UcError as e:
        print(f"[!] UcError at RIP={hex(uc.reg_read(UC_X86_REG_RIP))}: {e}")

    # Check DriverObject->MajorFunction
    print("[*] DriverObject MajorFunctions:")
    for i in range(28):
        ptr = struct.unpack("<Q", uc.mem_read(drv_obj + 0x70 + i * 8, 8))[0]
        if ptr:
            print(f"  MajorFunction[{i:#x}] = {hex(ptr)}")
    unload = struct.unpack("<Q", uc.mem_read(drv_obj + 0x68, 8))[0]
    if unload:
        print(f"  DriverUnload = {hex(unload)}")

    # Dump amd64-unpacked.sys
    dumped = bytearray(uc.mem_read(ib, sz))
    pe_dump = pefile.PE(data=dumped, fast_load=True)
    for s in pe_dump.sections:
        s.PointerToRawData = s.VirtualAddress
        s.SizeOfRawData = (s.Misc_VirtualSize + 0x1FF) & ~0x1FF
    with open(OUT_PATH, "wb") as f:
        f.write(pe_dump.write())
    print(f"[+] Wrote {OUT_PATH}")

if __name__ == "__main__":
    main()
