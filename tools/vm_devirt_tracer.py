#!/usr/bin/env python3
"""
vm_devirt_tracer.py — Phase 1: Fault-Tolerant VM Tracer (UC_HOOK_MEM_UNMAPPED auto-mapper),
Backward Symbolic/Concrete Slicer for all `call rax` & `vm_call_reg` sites,
Dynamic Import/Encrypted-String Mapper, and Per-Function CFG/IR Generator.

Processes all 4,325 .pdata RUNTIME_FUNCTION entries + EP 0x1427b0543 + all 190 VM entries
+ all 185 `call rax` callsites + all 765 `vm_call_reg` callsites.
"""

import json
import os
import re
import struct
import time
import pefile
from capstone import *
from unicorn import *
from unicorn.x86_const import *

import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from triton_z3_solver import (
    REG_MAP, KERNEL_CR0, map_vm_prologue_context, lift_block_to_ssa, run_dse
)

BASE_DIR = r"C:\Users\djsdss\Downloads\BattlEye"
IN_BIN = os.path.join(BASE_DIR, "BEDaisy_semantic.clean.sys")
FALLBACK_BIN = os.path.join(BASE_DIR, "amd64-devirted.sys")

OUT_INVENTORY = os.path.join(BASE_DIR, "analysis", "vm_function_inventory.json")
OUT_CFG_IR = os.path.join(BASE_DIR, "analysis", "vm_devirt_cfg_ir.jsonl")
OUT_HANDLER_TABLE = os.path.join(BASE_DIR, "analysis", "vm_handler_table.json")
OUT_BRIDGE_MAP = os.path.join(BASE_DIR, "analysis", "native_bridge_map.json")

VREG_RE = re.compile(r"\[rsp\s*\+\s*0x([0-9a-fA-F]+)\]")
XMM_STATE_RE = re.compile(r"\bxmm(?:6|7|8)\b")
RIP_MEM_RE = re.compile(r"\[rip\s*([+-])\s*0x([0-9a-fA-F]+)\]")

NT_EXPORTS = [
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
    "ExfUnblockPushLock", "ExEnumHandleTable", "ObOpenObjectByName",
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

FLT_EXPORTS = [
    "FltGetRoutineAddress", "FltRegisterFilter", "FltUnregisterFilter", "FltStartFiltering",
    "FltGetFileNameInformation", "FltReleaseFileNameInformation", "FltReadFile",
    "FltQueryInformationFile", "FltGetRequestorProcess", "FltGetRequestorProcessId",
]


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
    buf[str_off:str_off + len(bname)] = bname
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
        buf[str_off:str_off + len(eb)] = eb
        str_off += len(eb)
        stub_map[base_addr + stub_rva] = f"{name}!{ename}"
    return bytes(buf), stub_map


def build_cfg_and_ir(b, e, ib, insns):
    """Build devirtualized basic-block CFG and compacted SSA IR for a function."""
    if not insns:
        return [], []
    leaders = {insns[0].address}
    for idx, ins in enumerate(insns):
        if ins.mnemonic == "jmp" or ins.mnemonic.startswith("j") or ins.mnemonic == "ret":
            if idx + 1 < len(insns):
                leaders.add(insns[idx + 1].address)
            if ins.mnemonic == "jmp" or ins.mnemonic.startswith("j"):
                try:
                    tva = int(ins.op_str, 16)
                    if ib + b <= tva < ib + e:
                        leaders.add(tva)
                except ValueError:
                    pass

    bbs = []
    cur_insns = []
    for ins in insns:
        if ins.address in leaders and cur_insns:
            bbs.append(cur_insns)
            cur_insns = [ins]
        else:
            cur_insns.append(ins)
    if cur_insns:
        bbs.append(cur_insns)

    cfg_blocks = []
    edges = []
    for bb_idx, bb_insns in enumerate(bbs):
        stmts = lift_block_to_ssa(bb_insns)
        compacted, dead, _ = run_dse(stmts)
        last = bb_insns[-1]
        succs = []
        if last.mnemonic == "jmp":
            try:
                tva = int(last.op_str, 16)
                succs.append(("jmp", hex(tva)))
            except ValueError:
                succs.append(("jmp_ind", last.op_str))
        elif last.mnemonic.startswith("j"):
            try:
                tva = int(last.op_str, 16)
                succs.append(("jcc_true", hex(tva)))
            except ValueError:
                pass
            if bb_idx + 1 < len(bbs):
                succs.append(("jcc_false", hex(bbs[bb_idx + 1][0].address)))
        elif last.mnemonic != "ret":
            if bb_idx + 1 < len(bbs):
                succs.append(("fallthrough", hex(bbs[bb_idx + 1][0].address)))

        for ekind, dst in succs:
            edges.append({"src": hex(bb_insns[0].address), "dst": dst, "kind": ekind})

        cfg_blocks.append({
            "bb_va": hex(bb_insns[0].address),
            "insn_count": len(bb_insns),
            "compacted_ir_count": len(compacted),
            "dead_eliminated": len(dead),
            "ir": [s.to_ir_str() for s in compacted[:60]],
        })
    return cfg_blocks, edges


def backward_slice_call_reg(insns, call_idx, target_reg, ib, iat_by_va, data_ptr_map, func_starts):
    """
    Backward symbolic/concrete slice from `call <target_reg>` (up to 40 insns back)
    to determine target provenance: IAT slot, .data global ptr, stack/vreg slot, or concrete constant.
    """
    cur_reg = target_reg
    const_val = None
    provenance = []
    start_idx = max(0, call_idx - 200)
    for k in range(call_idx - 1, start_idx - 1, -1):
        ins = insns[k]
        mn = ins.mnemonic
        if mn == "call" and cur_reg == "rax":
            tgt_s = ins.op_str.strip()
            return {"resolved": f"returned_from_call_{tgt_s}", "via": "call_ret_rax", "slice": provenance + [f"{hex(ins.address)}: call {tgt_s}"]}
        ops = [o.strip() for o in ins.op_str.split(",")] if ins.op_str else []
        if len(ops) < 1:
            continue
        dst = ops[0]
        if dst != cur_reg:
            continue
        provenance.append(f"{hex(ins.address)}: {mn} {ins.op_str}")
        if mn in ("mov", "movabs", "lea") and len(ops) == 2:
            src = ops[1]
            m = RIP_MEM_RE.search(src)
            if m:
                disp = int(m.group(2), 16)
                rip_next = ins.address + ins.size
                target_mem = rip_next + disp if m.group(1) == "+" else rip_next - disp
                if target_mem in iat_by_va:
                    return {"resolved": iat_by_va[target_mem], "via": "iat_rip", "mem_va": hex(target_mem), "slice": provenance}
                if target_mem in data_ptr_map:
                    return {"resolved": data_ptr_map[target_mem], "via": "data_ptr_rip", "mem_va": hex(target_mem), "slice": provenance}
                return {"resolved": f"global_ptr_{hex(target_mem)}", "via": "rip_mem", "mem_va": hex(target_mem), "slice": provenance}
            if src in REG_MAP:
                cur_reg = src
                continue
            try:
                const_val = int(src, 0)
                if const_val in func_starts:
                    return {"resolved": f"internal_func_{hex(const_val)}", "via": "const_imm", "slice": provenance}
                return {"resolved": f"const_{hex(const_val)}", "via": "const_imm", "slice": provenance}
            except ValueError:
                pass
            if "[rsp" in src:
                return {"resolved": f"stack_slot_{src}", "via": "stack_vreg", "slice": provenance}
            return {"resolved": f"mem_{src}", "via": "indirect_mem", "slice": provenance}
        elif mn == "movq" and len(ops) == 2 and ops[1].startswith("xmm"):
            return {"resolved": f"xmm_state_{ops[1]}", "via": "xmm_bridge", "slice": provenance}
        elif mn in ("add", "sub", "or", "xor", "and") and len(ops) == 2:
            continue
        else:
            break
    if cur_reg in ("rcx", "rdx", "r8", "r9"):
        return {"resolved": f"caller_arg_{cur_reg}", "via": "abi_arg_reg", "slice": provenance}
    return {"resolved": f"vreg_or_callee_saved_{cur_reg}", "via": "register_state", "slice": provenance}


def trace_unicorn_vm_and_bridges(bin_path, buf, pe, md, func_bounds, smsw_addrs, call_rax_sites, vm_call_reg_sites, vm_entry_vas):
    ib = pe.OPTIONAL_HEADER.ImageBase
    sz = pe.OPTIONAL_HEADER.SizeOfImage
    ep = ib + pe.OPTIONAL_HEADER.AddressOfEntryPoint

    uc = Uc(UC_ARCH_X86, UC_MODE_64)
    map_sz = (max(len(buf), sz) + 0xFFF) & ~0xFFF
    uc.mem_map(ib, map_sz, UC_PROT_ALL)
    uc.mem_write(ib, buf[:map_sz])
    uc.mem_write(0x14002a138, struct.pack("<Q", 0x123456789ABCDEF0))

    stack_base = 0x000000007FF00000
    uc.mem_map(stack_base, 0x100000, UC_PROT_ALL)
    ret_sentinel = 0x00000000DEAD0000
    uc.mem_map(ret_sentinel, 0x1000, UC_PROT_ALL)

    kpcr = 0x0000000081000000
    uc.mem_map(kpcr, 0x10000, UC_PROT_ALL)
    uc.reg_write(UC_X86_REG_GS_BASE, kpcr)
    uc.mem_write(kpcr + 0x188, struct.pack("<Q", kpcr + 0x2000))

    nt_base = 0x0000000090000000
    nt_bytes, nt_map = build_fake_sys(nt_base, "ntoskrnl.exe", NT_EXPORTS)
    uc.mem_map(nt_base, len(nt_bytes), UC_PROT_ALL)
    uc.mem_write(nt_base, nt_bytes)

    flt_base = 0x0000000091000000
    flt_bytes, flt_map = build_fake_sys(flt_base, "FLTMGR.SYS", FLT_EXPORTS)
    uc.mem_map(flt_base, len(flt_bytes), UC_PROT_ALL)
    uc.mem_write(flt_base, flt_bytes)

    idt_base = 0x0000000082000000
    uc.mem_map(idt_base, 0x10000, UC_PROT_ALL)
    isr_addr = nt_base + 0x8000
    idt_entry = struct.pack("<HHHHI4x", isr_addr & 0xFFFF, 0x10, 0x8E00, (isr_addr >> 16) & 0xFFFF, (isr_addr >> 32) & 0xFFFFFFFF)
    uc.mem_write(idt_base, idt_entry * 256)
    uc.reg_write(UC_X86_REG_IDTR, (0, idt_base, 0xFFF, 0))
    uc.reg_write(UC_X86_REG_GDTR, (0, idt_base + 0x2000, 0xFF, 0))

    drv_obj = 0x0000000080000000
    reg_path = 0x0000000080010000
    uc.mem_map(drv_obj, 0x20000, UC_PROT_ALL)
    reg_str = r"\Registry\Machine\System\CurrentControlSet\Services\BEDaisy".encode("utf-16le") + b"\x00\x00"
    uc.mem_write(reg_path + 0x100, reg_str)
    uc.mem_write(reg_path, struct.pack("<HH4xQ", len(reg_str) - 2, len(reg_str), reg_path + 0x100))

    iat_map = dict(nt_map)
    iat_map.update(flt_map)
    iat_by_va = {}
    pe_full = pefile.PE(bin_path, fast_load=False)
    if hasattr(pe_full, "DIRECTORY_ENTRY_IMPORT"):
        for e_imp in pe_full.DIRECTORY_ENTRY_IMPORT:
            dll_n = e_imp.dll.decode("latin1", "replace")
            for imp in e_imp.imports:
                nm = imp.name.decode() if imp.name else f"Ord_{imp.ordinal}"
                iat_by_va[imp.address] = f"{dll_n}!{nm}"
                for sa, fn in nt_map.items():
                    if fn.endswith("!" + nm):
                        uc.mem_write(imp.address, struct.pack("<Q", sa))

    pool_next = 0x00000000A0000000
    def alloc_pool(psz):
        nonlocal pool_next
        asz = max(0x1000, (psz + 0xFFF) & ~0xFFF)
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
        iat_map[addr] = f"ntoskrnl_dyn!{name}"
        return addr

    # On-demand page-fault auto-mapper (UC_HOOK_MEM_UNMAPPED)
    auto_mapped_pages = set()
    page_fault_count = 0

    def hook_unmapped(uc_inst, access, address, size, value, user_data):
        nonlocal page_fault_count
        if access == UC_MEM_FETCH_UNMAPPED:
            return False
        page = address & ~0xFFF
        if page >= 0x7FFFFFFFFFFF0000:
            return False
        if page in auto_mapped_pages or page_fault_count > 2048:
            return False
        try:
            uc_inst.mem_map(page, 0x1000, UC_PROT_READ | UC_PROT_WRITE)
            auto_mapped_pages.add(page)
            page_fault_count += 1
            return True
        except UcError:
            return False

    uc.hook_add(UC_HOOK_MEM_UNMAPPED, hook_unmapped)

    # Track .data writes of dynamic API stubs
    data_ptr_map = {}
    data_start = ib + 0x2a000
    data_end = ib + 0x2e000

    def hook_data_write(uc_inst, access, address, size, value, user_data):
        if size == 8 and value in iat_map:
            data_ptr_map[address] = iat_map[value]

    uc.hook_add(UC_HOOK_MEM_WRITE, hook_data_write, None, data_start, data_end)

    current_trace_tag = "EP"
    decrypted_strings = []
    dynamic_apis = []
    call_rax_events = []
    call_rax_set = set(call_rax_sites)
    vm_call_reg_set = {s["va"] for s in vm_call_reg_sites}
    func_starts = {ib + b for b, _, _ in func_bounds}

    def hook_code(uc_inst, address, size, user_data):
        if address == ret_sentinel:
            uc_inst.emu_stop()
            return
        if address in smsw_addrs:
            rn = smsw_addrs[address]
            uc_inst.reg_write(REG_MAP[rn], KERNEL_CR0)
            uc_inst.reg_write(UC_X86_REG_RIP, address + size)
            return
        if address in call_rax_set or address in vm_call_reg_set:
            reg_nm = "rax"
            if address in vm_call_reg_set:
                for s in vm_call_reg_sites:
                    if s["va"] == address:
                        reg_nm = s["reg"]
                        break
            tgt_val = uc_inst.reg_read(REG_MAP[reg_nm])
            rcx = uc_inst.reg_read(UC_X86_REG_RCX)
            rdx = uc_inst.reg_read(UC_X86_REG_RDX)
            r8 = uc_inst.reg_read(UC_X86_REG_R8)
            r9 = uc_inst.reg_read(UC_X86_REG_R9)
            api_name = iat_map.get(tgt_val)
            if not api_name and tgt_val in func_starts:
                api_name = f"internal_func_{hex(tgt_val)}"
            elif not api_name and ib <= tgt_val < ib + map_sz:
                api_name = f"internal_loc_{hex(tgt_val)}"
            elif not api_name:
                api_name = "unresolved"
            call_rax_events.append({
                "trace_entry": current_trace_tag,
                "callsite_va": hex(address),
                "reg": reg_nm,
                "target": hex(tgt_val),
                "resolved_api": api_name,
                "args": {"rcx": hex(rcx), "rdx": hex(rdx), "r8": hex(r8), "r9": hex(r9)},
            })
        if address in iat_map:
            full_name = iat_map[address]
            name = full_name.split("!", 1)[1]
            rcx = uc_inst.reg_read(UC_X86_REG_RCX)
            rdx = uc_inst.reg_read(UC_X86_REG_RDX)
            r8 = uc_inst.reg_read(UC_X86_REG_R8)
            r9 = uc_inst.reg_read(UC_X86_REG_R9)
            if name == "RtlPcToFileHeader":
                if rcx < 0x10000:
                    base_out = 0
                elif rcx >= nt_base:
                    base_out = nt_base
                else:
                    base_out = ib
                if rdx:
                    try:
                        uc_inst.mem_write(rdx, struct.pack("<Q", base_out))
                    except UcError:
                        pass
                uc_inst.reg_write(UC_X86_REG_RAX, base_out)
            elif name == "MmGetSystemRoutineAddress":
                try:
                    ln, _, pbuf = struct.unpack("<HH4xQ", uc_inst.mem_read(rcx, 16))
                    fn = uc_inst.mem_read(pbuf, min(ln, 256)).decode("utf-16le", "replace")
                    stub = make_dyn_stub(fn)
                    dynamic_apis.append({"entry": current_trace_tag, "resolver": name, "api": fn, "stub": hex(stub)})
                    uc_inst.reg_write(UC_X86_REG_RAX, stub)
                except UcError:
                    uc_inst.reg_write(UC_X86_REG_RAX, 0)
            elif name == "FltGetRoutineAddress":
                try:
                    raw_s = uc_inst.mem_read(rcx, 128)
                    fn = raw_s.split(b"\x00", 1)[0].decode("latin1", "replace")
                    stub = make_dyn_stub(fn)
                    dynamic_apis.append({"entry": current_trace_tag, "resolver": name, "api": fn, "stub": hex(stub)})
                    uc_inst.reg_write(UC_X86_REG_RAX, stub)
                except UcError:
                    uc_inst.reg_write(UC_X86_REG_RAX, 0)
            elif name == "RtlInitUnicodeString":
                try:
                    if rdx:
                        raw_w = uc_inst.mem_read(rdx, 512)
                        idx0 = raw_w.find(b"\x00\x00")
                        if idx0 != -1:
                            idx0 += (idx0 % 2)
                            raw_w = raw_w[:idx0]
                        s_val = raw_w.decode("utf-16le", "replace")
                        uc_inst.mem_write(rcx, struct.pack("<HH4xQ", len(raw_w), len(raw_w) + 2, rdx))
                        decrypted_strings.append({"entry": current_trace_tag, "api": name, "string": s_val})
                except UcError:
                    pass
            elif name == "RtlInitAnsiString":
                try:
                    if rdx:
                        raw_a = uc_inst.mem_read(rdx, 256).split(b"\x00", 1)[0]
                        s_val = raw_a.decode("latin1", "replace")
                        uc_inst.mem_write(rcx, struct.pack("<HH4xQ", len(raw_a), len(raw_a) + 1, rdx))
                        decrypted_strings.append({"entry": current_trace_tag, "api": name, "string": s_val})
                except UcError:
                    pass
            elif name in ("ExAllocatePoolWithTag", "ExAllocatePool2", "ExAllocatePool"):
                uc_inst.reg_write(UC_X86_REG_RAX, alloc_pool(rdx if rdx < 0x1000000 else 0x10000))
            elif name == "ZwQuerySystemInformation":
                if rcx == 0xb:
                    needed = 8 + 2 * 296
                    try:
                        if r9: uc_inst.mem_write(r9, struct.pack("<I", needed))
                        if rdx == 0 or r8 < needed:
                            uc_inst.reg_write(UC_X86_REG_RAX, 0xC0000004)
                        else:
                            uc_inst.mem_write(rdx, struct.pack("<II", 2, 0))
                            for idx_m, (mbase, mpath) in enumerate([(nt_base, b"\\SystemRoot\\system32\\ntoskrnl.exe"), (flt_base, b"\\SystemRoot\\system32\\drivers\\FLTMGR.SYS")]):
                                off = rdx + 8 + idx_m * 296
                                uc_buf = bytearray(296)
                                struct.pack_into("<QQQIIHHH", uc_buf, 0, 0, 0, mbase, 0x20000, 0, idx_m, 0, 0)
                                struct.pack_into("<H", uc_buf, 38, mpath.rfind(b"\\") + 1)
                                uc_buf[40:40 + len(mpath)] = mpath
                                uc_inst.mem_write(off, bytes(uc_buf))
                            uc_inst.reg_write(UC_X86_REG_RAX, 0)
                    except UcError:
                        uc_inst.reg_write(UC_X86_REG_RAX, 0)
                else:
                    uc_inst.reg_write(UC_X86_REG_RAX, 0)
            elif name == "IoCreateDevice":
                try:
                    rsp_cur = uc_inst.reg_read(UC_X86_REG_RSP)
                    dev_obj_ptr = struct.unpack("<Q", uc_inst.mem_read(rsp_cur + 0x38, 8))[0]
                    dev_obj = alloc_pool(0x200)
                    if r8:
                        ln, _, pbuf = struct.unpack("<HH4xQ", uc_inst.mem_read(r8, 16))
                        dname = uc_inst.mem_read(pbuf, min(ln, 256)).decode("utf-16le", "replace")
                        decrypted_strings.append({"entry": current_trace_tag, "api": "IoCreateDevice", "string": dname})
                    if dev_obj_ptr:
                        uc_inst.mem_write(dev_obj_ptr, struct.pack("<Q", dev_obj))
                except UcError:
                    pass
                uc_inst.reg_write(UC_X86_REG_RAX, 0)
            elif name == "IoCreateSymbolicLink":
                try:
                    ln1, _, b1 = struct.unpack("<HH4xQ", uc_inst.mem_read(rcx, 16))
                    ln2, _, b2 = struct.unpack("<HH4xQ", uc_inst.mem_read(rdx, 16))
                    s1 = uc_inst.mem_read(b1, min(ln1, 256)).decode("utf-16le", "replace")
                    s2 = uc_inst.mem_read(b2, min(ln2, 256)).decode("utf-16le", "replace")
                    decrypted_strings.append({"entry": current_trace_tag, "api": "IoCreateSymbolicLink", "string": f"{s1} -> {s2}"})
                except UcError:
                    pass
                uc_inst.reg_write(UC_X86_REG_RAX, 0)
            elif name == "MmIsAddressValid":
                uc_inst.reg_write(UC_X86_REG_RAX, 1 if rcx >= 0x10000 else 0)
            elif name in ("ObRegisterCallbacks", "PsSetCreateProcessNotifyRoutineEx", "PsSetCreateThreadNotifyRoutine", "PsSetLoadImageNotifyRoutine", "CmRegisterCallbackEx"):
                dynamic_apis.append({"entry": current_trace_tag, "resolver": "CallbackReg", "api": name, "stub": hex(rcx)})
                uc_inst.reg_write(UC_X86_REG_RAX, 0)
            elif name == "RtlGetVersion":
                try:
                    uc_inst.mem_write(rcx + 4, struct.pack("<III", 10, 0, 22621))
                except UcError:
                    pass
                uc_inst.reg_write(UC_X86_REG_RAX, 0)
            else:
                uc_inst.reg_write(UC_X86_REG_RAX, 0)

    uc.hook_add(UC_HOOK_CODE, hook_code, None, ib, ib + map_sz)
    uc.hook_add(UC_HOOK_CODE, hook_code, None, nt_base, nt_base + 0x20000)
    uc.hook_add(UC_HOOK_CODE, hook_code, None, flt_base, flt_base + 0x20000)
    uc.hook_add(UC_HOOK_CODE, hook_code, None, ret_sentinel, ret_sentinel + 16)

    def run_from(tag, start_va, max_insns):
        nonlocal current_trace_tag
        current_trace_tag = tag
        rsp = stack_base + 0x80000
        uc.reg_write(UC_X86_REG_RSP, rsp)
        uc.mem_write(rsp, struct.pack("<Q", ret_sentinel))
        uc.reg_write(UC_X86_REG_RCX, drv_obj)
        uc.reg_write(UC_X86_REG_RDX, reg_path)
        uc.reg_write(UC_X86_REG_R8, 0x10000)
        uc.reg_write(UC_X86_REG_R9, 0x10000)
        try:
            uc.emu_start(start_va, ret_sentinel, count=max_insns)
        except UcError:
            pass

    # 1. Trace from EP (0x1427b0543) and DriverEntry (0x140011cff)
    run_from(hex(ep), ep, 50_000_000)
    run_from("0x140011cff", 0x140011cff, 50_000_000)

    # Check IRP MajorFunction handlers populated on DriverObject
    irp_handlers = {}
    for i in range(28):
        ptr = struct.unpack("<Q", uc.mem_read(drv_obj + 0x70 + i * 8, 8))[0]
        if ptr:
            irp_handlers[f"MajorFunction[{i:#x}]"] = hex(ptr)
    unload = struct.unpack("<Q", uc.mem_read(drv_obj + 0x68, 8))[0]
    if unload:
        irp_handlers["DriverUnload"] = hex(unload)

    # 2. Trace from every unique VM entry point
    for v_va in vm_entry_vas:
        run_from(hex(v_va), v_va, 40_000)

    # 3. Scan .data for any populated dynamic API pointers
    for addr in range(data_start, data_end, 8):
        val = struct.unpack("<Q", uc.mem_read(addr, 8))[0]
        if val in iat_map:
            data_ptr_map[addr] = iat_map[val]

    return {
        "irp_handlers": irp_handlers,
        "dynamic_apis": dynamic_apis,
        "decrypted_strings": decrypted_strings,
        "call_rax_events": call_rax_events,
        "iat_by_va": iat_by_va,
        "data_ptr_map": data_ptr_map,
        "auto_mapped_pages_count": len(auto_mapped_pages),
    }


def main():
    t0 = time.time()
    bin_path = IN_BIN if os.path.exists(IN_BIN) else FALLBACK_BIN
    pe = pefile.PE(bin_path, fast_load=True)
    ib = pe.OPTIONAL_HEADER.ImageBase
    ep_va = ib + pe.OPTIONAL_HEADER.AddressOfEntryPoint
    with open(bin_path, "rb") as f:
        buf = f.read()

    md = Cs(CS_ARCH_X86, CS_MODE_64)
    pdata_dir = pe.OPTIONAL_HEADER.DATA_DIRECTORY[3]
    pdata = buf[pdata_dir.VirtualAddress : pdata_dir.VirtualAddress + pdata_dir.Size]

    entries = []
    for i in range(0, len(pdata), 12):
        b, e, u = struct.unpack_from("<III", pdata, i)
        if b > 0 and e > b and e <= len(buf):
            entries.append((b, e, u))

    print(f"[*] Enumerating all {len(entries)} .pdata functions from {os.path.basename(bin_path)}...")

    smsw_addrs = {}
    call_rax_sites = []
    vm_call_reg_sites = []
    call_site_slices = {}
    vm_entries_from_text = set([ep_va, 0x1400379f0, 0x1400381ef, 0x14279cdb7, 0x142795464])
    inventory = []
    handler_table = []
    func_starts = {ib + b for b, _, _ in entries}

    os.makedirs(os.path.dirname(OUT_CFG_IR), exist_ok=True)
    with open(OUT_CFG_IR, "w", encoding="utf-8") as ir_out:
        for idx, (b, e, u) in enumerate(entries):
            if idx % 1000 == 0 and idx > 0:
                print(f"  [lift] {idx}/{len(entries)} ({time.time()-t0:.1f}s)")
            insns = list(md.disasm(buf[b:e], ib + b))
            sec_kind = "text_or_init" if b < 0x31000 else "vm_section"

            ctx_map, frame_sz, npush = map_vm_prologue_context(insns) if insns else ({}, 0, 0)
            vregs_used = sorted({f"[rsp+0x{int(m, 16):x}]" for ins in insns for m in VREG_RE.findall(ins.op_str) if 0x230 <= int(m, 16) <= 0x2b0})
            xmm_state_ops = []
            func_call_rax = []
            dispatchers = []

            for i_ins, ins in enumerate(insns):
                if ins.mnemonic == "smsw" and ins.op_str in REG_MAP:
                    smsw_addrs[ins.address] = ins.op_str
                if ins.mnemonic == "call" and ins.op_str in REG_MAP:
                    if ins.op_str == "rax":
                        call_rax_sites.append(ins.address)
                        func_call_rax.append(hex(ins.address))
                    if sec_kind == "vm_section":
                        vm_call_reg_sites.append({"va": ins.address, "reg": ins.op_str, "func_va": hex(ib + b)})
                    call_site_slices[ins.address] = (insns, i_ins, ins.op_str, hex(ib + b))
                if sec_kind == "text_or_init" and ins.mnemonic in ("call", "jmp"):
                    try:
                        tgt = int(ins.op_str, 16)
                        if ib + 0x31000 <= tgt < ib + 0x2801000:
                            vm_entries_from_text.add(tgt)
                    except ValueError:
                        pass
                if XMM_STATE_RE.search(ins.op_str) and ins.mnemonic in (
                    "psrld", "psrlq", "psrldq", "pshufd", "pshufhw", "pshuflw",
                    "pmovmskb", "movmskpd", "movmskps", "movq", "pxor", "psubw"
                ):
                    xmm_state_ops.append(f"{hex(ins.address)}: {ins.mnemonic} {ins.op_str}")
                if ins.mnemonic == "jmp" and ins.op_str in REG_MAP:
                    dispatchers.append(f"{hex(ins.address)}: jmp {ins.op_str}")

            cfg_blocks, edges = build_cfg_and_ir(b, e, ib, insns)
            rec = {
                "func_va": hex(ib + b),
                "func_end": hex(ib + e),
                "size": e - b,
                "section": sec_kind,
                "frame_alloc": hex(frame_sz),
                "pushed_gprs": npush,
                "context_slots": ctx_map,
                "vregs_230_2b0": vregs_used,
                "xmm678_opcode_ops_count": len(xmm_state_ops),
                "dispatchers": dispatchers[:32],
                "call_rax_sites": func_call_rax,
                "basic_blocks_count": len(cfg_blocks),
                "edges_count": len(edges),
            }
            inventory.append(rec)

            ir_out.write(json.dumps({
                "func_va": hex(ib + b),
                "section": sec_kind,
                "entry": hex(ib + b),
                "dispatcher": dispatchers[:16],
                "vregs_used": vregs_used,
                "xmm_opcode_ops": xmm_state_ops[:32],
                "call_rax_sites": func_call_rax,
                "edges": edges[:128],
                "basic_blocks": cfg_blocks[:64],
            }) + "\n")

            if xmm_state_ops or vregs_used or func_call_rax:
                handler_table.append({
                    "vm_func": hex(ib + b),
                    "handlers": [bb["bb_va"] for bb in cfg_blocks[:16]],
                    "virtual_opcodes": xmm_state_ops[:16],
                    "vreg_bank_slots": vregs_used,
                    "call_rax_bridges": func_call_rax,
                })

    print(f"[*] Fault-tolerant Unicorn trace from EP + {len(vm_entries_from_text)} VM entries...")
    trace_res = trace_unicorn_vm_and_bridges(
        bin_path, buf, pe, md, entries, smsw_addrs, call_rax_sites, vm_call_reg_sites, sorted(vm_entries_from_text)
    )

    dyn_by_site = {}
    for ev in trace_res["call_rax_events"]:
        dyn_by_site.setdefault(ev["callsite_va"], []).append(ev)

    bridge_map = []
    resolved_count = 0
    for cs_va in sorted(set(call_rax_sites)):
        cs_hex = hex(cs_va)
        hits = dyn_by_site.get(cs_hex, [])
        insns_f, i_ins, reg_nm, f_hex = call_site_slices[cs_va]
        bslice = backward_slice_call_reg(
            insns_f, i_ins, reg_nm, ib, trace_res["iat_by_va"], trace_res["data_ptr_map"], func_starts
        )
        targets = list({h["resolved_api"] for h in hits}) if hits else [bslice["resolved"]]
        if targets and not targets[0].endswith("_unresolved"):
            resolved_count += 1
        bridge_map.append({
            "callsite_va": cs_hex,
            "func_va": f_hex,
            "is_primary_bridge": (cs_va == 0x14279d0eb),
            "dynamic_hits": len(hits),
            "resolved_targets": targets,
            "backward_slice": bslice,
            "sample_events": hits[:10],
        })

    with open(OUT_INVENTORY, "w", encoding="utf-8") as f:
        json.dump({
            "binary": bin_path,
            "ep_va": hex(ep_va),
            "total_pdata_functions": len(inventory),
            "text_or_init_functions": sum(1 for x in inventory if x["section"] == "text_or_init"),
            "vm_section_functions": sum(1 for x in inventory if x["section"] == "vm_section"),
            "auto_mapped_pages_count": trace_res["auto_mapped_pages_count"],
            "irp_handlers": trace_res["irp_handlers"],
            "dynamic_apis": trace_res["dynamic_apis"],
            "decrypted_strings": trace_res["decrypted_strings"],
            "functions": inventory,
        }, f, indent=2)

    with open(OUT_HANDLER_TABLE, "w", encoding="utf-8") as f:
        json.dump({
            "total_vm_handler_entries": len(handler_table),
            "entries": handler_table,
        }, f, indent=2)

    with open(OUT_BRIDGE_MAP, "w", encoding="utf-8") as f:
        json.dump({
            "total_call_rax_callsites": len(bridge_map),
            "call_rax_provenance_resolved": resolved_count,
            "dynamic_call_rax_events": len(trace_res["call_rax_events"]),
            "auto_mapped_pages_count": trace_res["auto_mapped_pages_count"],
            "callsites": bridge_map,
        }, f, indent=2)

    print(f"[+] Done in {time.time()-t0:.2f}s! Inventory={len(inventory)}, CallRaxSites={len(bridge_map)} (provenance={resolved_count}), DynEvents={len(trace_res['call_rax_events'])}, AutoPages={trace_res['auto_mapped_pages_count']}")


if __name__ == "__main__":
    main()
