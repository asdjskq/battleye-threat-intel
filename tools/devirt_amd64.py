import os, struct, pefile
from unicorn import *
from unicorn.x86_const import *
from capstone import *
from z3 import *

BASE_DIR = r"C:\Users\djsdss\Downloads\BattlEye"

REG_MAP = {
    "rax": UC_X86_REG_RAX, "rbx": UC_X86_REG_RBX, "rcx": UC_X86_REG_RCX,
    "rdx": UC_X86_REG_RDX, "rsi": UC_X86_REG_RSI, "rdi": UC_X86_REG_RDI,
    "rbp": UC_X86_REG_RBP, "rsp": UC_X86_REG_RSP,
    "r8": UC_X86_REG_R8,   "r9": UC_X86_REG_R9,   "r10": UC_X86_REG_R10,
    "r11": UC_X86_REG_R11, "r12": UC_X86_REG_R12, "r13": UC_X86_REG_R13,
    "r14": UC_X86_REG_R14, "r15": UC_X86_REG_R15,
}

def encode_jmp_rel32(src_va, dst_va):
    rel = dst_va - (src_va + 5)
    if -0x80000000 <= rel <= 0x7FFFFFFF:
        return b"\xE9" + struct.pack("<i", rel)
    return None

def fold_jump_sleds(buf, pe, md):
    """Fold unconditional jmp -> jmp chains at EP and across .pdata function starts."""
    ib = pe.OPTIONAL_HEADER.ImageBase
    folded = 0
    candidates = set()
    ep_rva = pe.OPTIONAL_HEADER.AddressOfEntryPoint
    if ep_rva:
        candidates.add(ep_rva)
    pdata_dir = pe.OPTIONAL_HEADER.DATA_DIRECTORY[3] # EXCEPTION
    if pdata_dir.VirtualAddress:
        pdata = buf[pdata_dir.VirtualAddress : pdata_dir.VirtualAddress + pdata_dir.Size]
        for i in range(0, len(pdata), 12):
            b, e, u = struct.unpack_from("<III", pdata, i)
            if 0 < b < len(buf) - 5:
                candidates.add(b)
    for b in sorted(candidates):
        if buf[b] == 0xE9:
            cur = b
            visited = {cur}
            for _ in range(32):
                if cur + 5 > len(buf) or buf[cur] != 0xE9:
                    break
                rel = struct.unpack_from("<i", buf, cur + 1)[0]
                nxt = cur + 5 + rel
                if nxt in visited or nxt < 0 or nxt + 5 > len(buf):
                    break
                visited.add(nxt)
                if buf[nxt] == 0xE9:
                    cur = nxt
                else:
                    if cur != b:
                        patch = encode_jmp_rel32(ib + b, ib + nxt)
                        if patch:
                            buf[b:b+5] = patch
                            folded += 1
                    break
    return folded

def resolve_computed_jumps(buf, pe, md):
    """Emulate .text obfuscated blocks to resolve deterministic jmp reg targets and fold into jmp rel32."""
    ib = pe.OPTIONAL_HEADER.ImageBase
    pdata_dir = pe.OPTIONAL_HEADER.DATA_DIRECTORY[3]
    if not pdata_dir.VirtualAddress:
        return 0, []

    uc = Uc(UC_ARCH_X86, UC_MODE_64)
    # Map first 0x60000 bytes (.text/.rdata/.data)
    map_sz = min(len(buf), 0x100000)
    uc.mem_map(ib, (map_sz + 0xFFF) & ~0xFFF, UC_PROT_ALL)
    uc.mem_write(ib, bytes(buf[:map_sz]))
    stack_base = 0x000000007FF00000
    uc.mem_map(stack_base, 0x20000, UC_PROT_ALL)

    pdata = buf[pdata_dir.VirtualAddress : pdata_dir.VirtualAddress + pdata_dir.Size]
    text_sec = pe.sections[0]
    text_end = text_sec.VirtualAddress + text_sec.Misc_VirtualSize

    folded = 0
    resolved_list = []

    for i in range(0, len(pdata), 12):
        b, e, u = struct.unpack_from("<III", pdata, i)
        if b < 0x1000 or b >= text_end or e <= b or (e - b) > 0x1000:
            continue
        code = bytes(buf[b:e])
        insns = list(md.disasm(code, ib + b))
        if not insns:
            continue
        # Look for blocks that have opaque/math instructions (smsw/pmovmskb/movmskps) and end in jmp reg
        has_obf = any(ins.mnemonic in ("smsw", "pmovmskb", "movmskps", "movmskpd", "packuswb", "packsswb") for ins in insns)
        if not has_obf:
            continue
        for idx, ins in enumerate(insns):
            if ins.mnemonic == "jmp" and ins.op_str in REG_MAP and idx >= 1:
                reg_name = ins.op_str
                # Try emulating from block start with 2 different initial register seeds to verify invariance!
                targets = set()
                for seed in (0x0, 0x1122334455667788):
                    uc.reg_write(UC_X86_REG_RSP, stack_base + 0x10000)
                    for rn, rid in REG_MAP.items():
                        if rn != "rsp":
                            uc.reg_write(rid, seed)
                    try:
                        uc.emu_start(ib + b, ins.address, count=400)
                        if uc.reg_read(UC_X86_REG_RIP) == ins.address:
                            targets.add(uc.reg_read(REG_MAP[reg_name]))
                    except UcError:
                        pass
                if len(targets) == 1:
                    tgt = next(iter(targets))
                    if ib <= tgt < ib + len(buf):
                        # Collect up to 3 dead instructions right before jmp reg that write to reg_name (or lea/mov/xchg) without side effects
                        patch_start = ins.address
                        total_sz = ins.size
                        k = idx - 1
                        while total_sz < 5 and k >= 0:
                            prev = insns[k]
                            if prev.address + prev.size != patch_start:
                                break
                            # Safe to fold if it only writes reg_name (lea/mov) and doesn't touch memory or flags needed later
                            if prev.mnemonic in ("lea", "mov") and prev.op_str.startswith(reg_name + ","):
                                patch_start = prev.address
                                total_sz += prev.size
                                k -= 1
                            else:
                                break
                        if total_sz >= 5:
                            patch = encode_jmp_rel32(patch_start, tgt)
                            if patch:
                                rva_patch = patch_start - ib
                                buf[rva_patch : rva_patch + total_sz] = patch + b"\x90" * (total_sz - 5)
                                folded += 1
                                resolved_list.append((ins.address, reg_name, tgt, True))
                                continue
                        resolved_list.append((ins.address, reg_name, tgt, False))
    return folded, resolved_list

def analyze_vm_entries(buf, pe, md):
    """Map .text -> VM entry call targets and enumerate VM section dispatchers."""
    ib = pe.OPTIONAL_HEADER.ImageBase
    pdata_dir = pe.OPTIONAL_HEADER.DATA_DIRECTORY[3]
    text_sec = pe.sections[0]
    text_end = text_sec.VirtualAddress + text_sec.Misc_VirtualSize
    vm_start = 0x31000 if len(buf) < 0x3000000 else 0x2e35000

    vm_entries = {}
    if pdata_dir.VirtualAddress:
        pdata = buf[pdata_dir.VirtualAddress : pdata_dir.VirtualAddress + pdata_dir.Size]
        for i in range(0, len(pdata), 12):
            b, e, u = struct.unpack_from("<III", pdata, i)
            if b < 0x1000 or b >= text_end or e <= b:
                continue
            for ins in md.disasm(bytes(buf[b:e]), ib + b):
                if ins.mnemonic in ("call", "jmp") and ins.op_str.startswith("0x14"):
                    try:
                        tgt = int(ins.op_str, 16)
                        if tgt >= ib + vm_start:
                            vm_entries.setdefault(tgt, []).append(ins.address)
                    except ValueError:
                        pass
    return vm_entries

def process_binary(in_name, out_name):
    in_path = os.path.join(BASE_DIR, in_name)
    out_path = os.path.join(BASE_DIR, out_name)
    pe = pefile.PE(in_path, fast_load=True)
    with open(in_path, "rb") as f:
        raw = bytearray(f.read())
    # If raw is file-mapped (BEDaisy_x64.sys), convert to VA-mapped buffer or patch at file offsets
    # Note: amd64-unpacked.sys and service-unpacked.exe already have PointerToRawData == VirtualAddress!
    md = Cs(CS_ARCH_X86, CS_MODE_64)
    sleds = fold_jump_sleds(raw, pe, md)
    folded_jmps, resolved = resolve_computed_jumps(raw, pe, md)
    vm_entries = analyze_vm_entries(raw, pe, md)

    with open(out_path, "wb") as f:
        f.write(raw)

    print(f"=== {in_name} -> {out_name} ===")
    print(f"  Jump sleds folded: {sleds}")
    print(f"  Computed jmp reg resolved: {len(resolved)} (folded to jmp rel32: {folded_jmps})")
    for addr, reg, tgt, patched in resolved[:10]:
        print(f"    {hex(addr)}: jmp {reg} -> {hex(tgt)} (patched={patched})")
    print(f"  Unique VM entry points called from .text: {len(vm_entries)}")
    top_vm = sorted(vm_entries.items(), key=lambda x: -len(x[1]))[:10]
    for tgt, callers in top_vm:
        print(f"    VM entry {hex(tgt)}: {len(callers)} callers (e.g. {hex(callers[0])})")

if __name__ == "__main__":
    process_binary("amd64-unpacked.sys", "amd64-devirted.sys")
    process_binary("service-unpacked.exe", "service-devirted.exe")
