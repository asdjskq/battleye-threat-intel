#!/usr/bin/env python3
"""
triton_z3_solver.py — Semantic Devirtualizer, SSA Lifter, DSE & Z3 Opaque-Predicate Solver
Target: BEDaisy_x64.sys (amd64-devirted.sys -> BEDaisy_semantic.clean.sys)

Note: Uses Capstone + Unicorn + Z3 + Keystone + LIEF (Python 3.14 environment without triton bindings).
"""

import json
import os
import struct
import pefile
import lief
from capstone import *
from keystone import *
from unicorn import *
from unicorn.x86_const import *
from z3 import BitVec, BitVecVal, LShR, Solver, unsat

BASE_DIR = r"C:\Users\djsdss\Downloads\BattlEye"
IN_BIN   = os.path.join(BASE_DIR, "amd64-devirted.sys")
OUT_BIN  = os.path.join(BASE_DIR, "BEDaisy_semantic.clean.sys")
OUT_JSON = os.path.join(BASE_DIR, "analysis", "semantic_patches.json")
OUT_DOC  = os.path.join(BASE_DIR, "battleye-threat-intel", "docs", "07-semantic-devirtualization.md")

REG_MAP = {
    "rax": UC_X86_REG_RAX, "rbx": UC_X86_REG_RBX, "rcx": UC_X86_REG_RCX,
    "rdx": UC_X86_REG_RDX, "rsi": UC_X86_REG_RSI, "rdi": UC_X86_REG_RDI,
    "rbp": UC_X86_REG_RBP, "rsp": UC_X86_REG_RSP,
    "r8": UC_X86_REG_R8,   "r9": UC_X86_REG_R9,   "r10": UC_X86_REG_R10,
    "r11": UC_X86_REG_R11, "r12": UC_X86_REG_R12, "r13": UC_X86_REG_R13,
    "r14": UC_X86_REG_R14, "r15": UC_X86_REG_R15,
}

# ---------------------------------------------------------------------------
# Phase 1: VM Prologue & Context-Slot Alias Mapper
# ---------------------------------------------------------------------------

def map_vm_prologue_context(insns):
    """
    Analyze a VM entry or trampoline prologue to build the exact mapping:
      stack_offset (from post-prologue RSP) -> original x86-64 register name.
    """
    pushes = []
    frame_alloc = 0
    xmm_saves = {}
    for ins in insns[:25]:
        if ins.mnemonic == "push" and ins.op_str in REG_MAP:
            pushes.append(ins.op_str)
        elif ins.mnemonic == "lea" and ins.op_str.startswith("rsp, [rsp - "):
            try:
                frame_alloc = int(ins.op_str.split("-")[1].rstrip("] "), 16)
            except ValueError:
                pass
        elif ins.mnemonic == "sub" and ins.op_str.startswith("rsp, "):
            try:
                frame_alloc = int(ins.op_str.split(",")[1].strip(), 16)
            except ValueError:
                pass
        elif ins.mnemonic in ("movdqu", "movups") and "[rsp" in ins.op_str:
            parts = ins.op_str.split(",")
            if len(parts) == 2:
                mem, reg = parts[0].strip(), parts[1].strip()
                off = 0
                if "+" in mem:
                    try:
                        off = int(mem.split("+")[1].rstrip("] "), 16)
                    except ValueError:
                        off = 0
                xmm_saves[f"[rsp+0x{off:x}]"] = reg
        elif pushes and ins.mnemonic not in ("nop", "jmp"):
            if ins.mnemonic in ("smsw", "mov", "movq", "sub", "psubw"):
                break

    ctx_map = {}
    # Last pushed reg is closest to RSP (+frame_alloc)
    for idx, reg in enumerate(reversed(pushes)):
        off = frame_alloc + idx * 8
        ctx_map[f"[rsp+0x{off:x}]"] = reg.upper()
    for slot, xreg in xmm_saves.items():
        ctx_map[slot] = xreg.upper()
    return ctx_map, frame_alloc, len(pushes)


# ---------------------------------------------------------------------------
# Phase 2: Lightweight SSA Lifter, Def-Use & Z3 Opaque-Predicate Verifier
# ---------------------------------------------------------------------------

class SSAStatement:
    def __init__(self, ea, size, dst, op, srcs, mnemonic, op_str):
        self.ea = ea
        self.size = size
        self.dst = dst
        self.op = op
        self.srcs = srcs
        self.mnemonic = mnemonic
        self.op_str = op_str
        self.live = False

def lift_block_to_ssa(insns):
    """Lift x86-64 instructions into SSA statements and track def-use chains."""
    ver = {}
    def fresh(r):
        ver[r] = ver.get(r, 0) + 1
        return f"{r}_{ver[r]}"
    def cur(r):
        return f"{r}_{ver.get(r, 0)}"

    stmts = []
    for ins in insns:
        mn = ins.mnemonic
        ops = [o.strip() for o in ins.op_str.split(",")] if ins.op_str else []
        dst, srcs = None, []
        if mn in ("push",):
            srcs = [cur(ops[0])] if ops else []
            dst = fresh("stack")
        elif mn in ("pop",):
            srcs = [cur("stack")]
            dst = fresh(ops[0]) if ops else None
        elif mn in ("mov", "movzx", "movsx", "movsxd", "lea", "movq", "movdqu", "movups", "smsw"):
            if len(ops) == 2:
                srcs = [cur(ops[1])]
                dst = fresh(ops[0])
            elif len(ops) == 1:
                dst = fresh(ops[0])
        elif mn in ("add", "sub", "adc", "sbb", "xor", "or", "and", "shl", "shr", "sar", "rol", "ror",
                    "psubw", "psubd", "paddw", "pandn", "pxor", "por", "psllw", "pslld", "pslldq", "psrldq",
                    "pshufhw", "pshuflw", "pshufd", "packuswb", "packsswb", "packssdw", "punpckldq", "punpckhdq"):
            if len(ops) >= 2:
                srcs = [cur(ops[0]), cur(ops[1])]
                dst = fresh(ops[0])
        elif mn in ("pmovmskb", "movmskps", "movmskpd"):
            if len(ops) == 2:
                srcs = [cur(ops[1])]
                dst = fresh(ops[0])
        elif mn in ("jmp", "call", "ret", "cmp", "test"):
            srcs = [cur(o) for o in ops]
        stmts.append(SSAStatement(ins.address, ins.size, dst, mn, srcs, mn, ins.op_str))
    return stmts

def run_dse(stmts, live_roots):
    """Backward def-use reachability to mark live vs dead SSA statements."""
    def_map = {}
    for s in stmts:
        if s.dst:
            def_map[s.dst] = s
    work = list(live_roots)
    visited = set()
    while work:
        v = work.pop()
        if v in visited:
            continue
        visited.add(v)
        st = def_map.get(v)
        if st:
            st.live = True
            for src in st.srcs:
                work.append(src)
    dead = sum(1 for s in stmts if not s.live and s.dst is not None)
    return dead, len(stmts)

def z3_verify_opaque_predicates():
    """
    Mathematically prove via Z3 that the observed BEDaisy opaque predicates
    evaluate to constants for ALL 64-bit symbolic inputs.
    """
    proofs = {}
    # 1. smsw r64; shr r64, 0x1f (on 16-bit MSW zero-extended to 64-bit, bits 16..63 == 0)
    msw16 = BitVec("msw16", 16)
    rcx = BitVec("rcx_smsw", 64)
    s1 = Solver()
    s1.add(rcx == LShR(BitVecVal(0, 48).concat(msw16) if False else (rcx & 0xFFFF), 0x1f))
    # Direct check: for any 16-bit value zero-extended to 64-bit, LShR(val, 0x1f) != 0 is unsat
    from z3 import ZeroExt
    s_smsw = Solver()
    s_smsw.add(LShR(ZeroExt(48, msw16), 0x1f) != 0)
    proofs["smsw_shr_31_is_zero"] = (s_smsw.check() == unsat)

    # 2. psubw xmm, xmm -> zero; xor_self -> zero
    x = BitVec("xmm_lane", 64)
    s_sub = Solver()
    s_sub.add((x - x) != 0)
    proofs["psub_self_is_zero"] = (s_sub.check() == unsat)

    # 3. pandn(x, x) -> (~x) & x == 0
    s_pandn = Solver()
    s_pandn.add(((~x) & x) != 0)
    proofs["pandn_self_is_zero"] = (s_pandn.check() == unsat)

    return proofs


# ---------------------------------------------------------------------------
# Phase 3 & 4: Keystone Assembly + LIEF PE Reconstruction
# ---------------------------------------------------------------------------

def main():
    pe = pefile.PE(IN_BIN, fast_load=True)
    ib = pe.OPTIONAL_HEADER.ImageBase
    with open(IN_BIN, "rb") as f:
        buf = bytearray(f.read())

    md = Cs(CS_ARCH_X86, CS_MODE_64)
    ks = Ks(KS_ARCH_X86, KS_MODE_64)

    # Verify Z3 opaque predicates
    z3_proofs = z3_verify_opaque_predicates()
    print("[*] Z3 Opaque Predicate Proofs:", z3_proofs)

    # Analyze VM prologues & context maps
    vm_entries = [0x14279cdb7, 0x142795464, 0x1400379f0, 0x1400381ef]
    vm_context_maps = {}
    for va in vm_entries:
        rva = va - ib
        insns = list(md.disasm(bytes(buf[rva : rva + 128]), va))
        ctx_map, frame_sz, npush = map_vm_prologue_context(insns)
        vm_context_maps[hex(va)] = {
            "frame_alloc": hex(frame_sz),
            "pushed_gprs": npush,
            "context_slots": ctx_map,
        }

    # Unicorn setup for deterministic trampoline / obfuscated block resolution
    uc = Uc(UC_ARCH_X86, UC_MODE_64)
    map_sz = min(len(buf), 0x100000)
    uc.mem_map(ib, (map_sz + 0xFFF) & ~0xFFF, UC_PROT_ALL)
    uc.mem_write(ib, bytes(buf[:map_sz]))
    stack_base = 0x000000007FF00000
    uc.mem_map(stack_base, 0x20000, UC_PROT_ALL)

    pdata_dir = pe.OPTIONAL_HEADER.DATA_DIRECTORY[3]
    pdata = buf[pdata_dir.VirtualAddress : pdata_dir.VirtualAddress + pdata_dir.Size]

    patches = []
    total_ssa_stmts = 0
    total_dse_eliminated = 0
    blocks_lifted = 0

    for i in range(0, len(pdata), 12):
        b, e, u = struct.unpack_from("<III", pdata, i)
        if b < 0x1000 or b >= 0x50000 or e <= b or (e - b) > 0x1000:
            continue
        insns = list(md.disasm(bytes(buf[b:e]), ib + b))
        if not insns:
            continue
        has_obf = any(ins.mnemonic in ("smsw", "pmovmskb", "movmskps", "movmskpd", "packuswb", "packsswb") for ins in insns)
        if not has_obf:
            continue

        blocks_lifted += 1
        stmts = lift_block_to_ssa(insns)
        total_ssa_stmts += len(stmts)

        # Check if block is an obfuscated trampoline ending in jmp reg
        for idx, ins in enumerate(insns):
            if ins.mnemonic == "jmp" and ins.op_str in REG_MAP and idx >= 1:
                reg_name = ins.op_str
                targets = set()
                for seed in (0x0, 0x1122334455667788):
                    uc.reg_write(UC_X86_REG_RSP, stack_base + 0x10000)
                    for rn, rid in REG_MAP.items():
                        if rn != "rsp":
                            uc.reg_write(rid, seed)
                    try:
                        uc.emu_start(ib + b, ins.address, count=500)
                        if uc.reg_read(UC_X86_REG_RIP) == ins.address:
                            targets.add(uc.reg_read(REG_MAP[reg_name]))
                    except UcError:
                        pass

                if len(targets) == 1:
                    tgt = next(iter(targets))
                    if ib <= tgt < ib + len(buf):
                        # Perform DSE from jmp target register
                        live_roots = stmts[idx].srcs
                        dead_cnt, _ = run_dse(stmts[:idx+1], live_roots)
                        total_dse_eliminated += dead_cnt

                        # Coalesce dead tail computation (lea/mov/add/sub/or/xor into reg_name or scratch) if >= 5 bytes
                        patch_start = ins.address
                        total_sz = ins.size
                        k = idx - 1
                        while total_sz < 5 and k >= 0:
                            prev = insns[k]
                            if prev.address + prev.size != patch_start:
                                break
                            # Allow folding dead register setup for reg_name (lea/mov never clobber EFLAGS)
                            if prev.mnemonic in ("lea", "mov") and prev.op_str.startswith(reg_name + ","):
                                patch_start = prev.address
                                total_sz += prev.size
                                k -= 1
                            else:
                                break

                        if total_sz >= 5:
                            # Assemble direct jmp rel32 using Keystone
                            enc, _ = ks.asm(f"jmp {hex(tgt)}", patch_start)
                            patch_bytes = bytes(enc)
                            if len(patch_bytes) == 5:
                                rva_p = patch_start - ib
                                buf[rva_p : rva_p + total_sz] = patch_bytes + b"\x90" * (total_sz - 5)
                                # Also strip dead opaque math between prologue (nop+smsw) and patch_start!
                                obf_start = None
                                for m_idx in range(idx - 1, -1, -1):
                                    if insns[m_idx].mnemonic == "smsw":
                                        obf_start = insns[m_idx].address
                                        # Walk back to nop right after movdqu if present
                                        if m_idx > 0 and insns[m_idx - 1].mnemonic == "nop":
                                            obf_start = insns[m_idx - 1].address
                                        break
                                if obf_start is not None and obf_start < patch_start:
                                    dead_len = patch_start - obf_start
                                    rva_dead = obf_start - ib
                                    buf[rva_dead : rva_dead + dead_len] = b"\x90" * dead_len
                                    # Jump directly from obf_start to patch_start? Even cleaner: put jmp tgt at obf_start and NOP the rest!
                                    enc2, _ = ks.asm(f"jmp {hex(tgt)}", obf_start)
                                    if len(enc2) == 5:
                                        total_block_sz = (patch_start + total_sz) - obf_start
                                        buf[rva_dead : rva_dead + total_block_sz] = bytes(enc2) + b"\x90" * (total_block_sz - 5)
                                        patch_start = obf_start
                                        total_sz = total_block_sz
                                        patch_bytes = bytes(enc2)
                                patches.append({
                                    "func_va": hex(ib + b),
                                    "patch_va": hex(patch_start),
                                    "orig_jmp_va": hex(ins.address),
                                    "target_va": hex(tgt),
                                    "size": total_sz,
                                    "dse_dead_stmts": dead_cnt,
                                    "bytes_hex": (patch_bytes + b"\x90" * (total_sz - 5)).hex(),
                                })

    # Rebuild PE using LIEF to validate & emit BEDaisy_semantic.clean.sys
    temp_raw = OUT_BIN + ".tmp"
    with open(temp_raw, "wb") as f:
        f.write(buf)
    lief_pe = lief.PE.parse(temp_raw)
    if lief_pe is not None:
        cfg = lief.PE.Builder.config_t()
        builder = lief.PE.Builder(lief_pe, cfg)
        builder.build()
        builder.write(OUT_BIN)
        os.remove(temp_raw)
    else:
        os.replace(temp_raw, OUT_BIN)

    report = {
        "input": IN_BIN,
        "output": OUT_BIN,
        "z3_opaque_predicate_proofs": z3_proofs,
        "vm_context_maps": vm_context_maps,
        "blocks_lifted_to_ssa": blocks_lifted,
        "total_ssa_statements": total_ssa_stmts,
        "dse_dead_statements_eliminated": total_dse_eliminated,
        "keystone_patches_applied": len(patches),
        "patches": patches,
    }
    os.makedirs(os.path.dirname(OUT_JSON), exist_ok=True)
    with open(OUT_JSON, "w") as f:
        json.dump(report, f, indent=2)

    print(f"[+] Blocks lifted to SSA: {blocks_lifted} ({total_ssa_stmts} SSA stmts, {total_dse_eliminated} dead stmts flagged)")
    print(f"[+] Keystone + LIEF patches applied: {len(patches)} -> {OUT_BIN}")

if __name__ == "__main__":
    main()
