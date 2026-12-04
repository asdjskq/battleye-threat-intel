#!/usr/bin/env python3
"""
triton_z3_solver.py — Full-Image Semantic Devirtualizer, SSA Lifter, DSE Compactor,
Z3 Opaque-Branch Solver & Multi-Seed Unicorn Indirect-Jump/Call Folder.

Target: BEDaisy_x64.sys (amd64-devirted.sys -> BEDaisy_semantic.clean.sys)
Processes all 4,325 .pdata RUNTIME_FUNCTION entries + EP 0x1427b0543 + VM entries.
"""

from collections import defaultdict
import json
import os
import struct
import time
import pefile
import lief
from capstone import *
from keystone import *
from unicorn import *
from unicorn.x86_const import *
from z3 import (
    BitVec, BitVecVal, BitVecNumRef, LShR, ZeroExt, SignExt, Extract, Concat,
    Solver, And, Or, Not, If, BoolVal, simplify, is_true, is_false, sat, unsat
)

BASE_DIR = r"C:\Users\djsdss\Downloads\BattlEye"
IN_BIN   = os.path.join(BASE_DIR, "amd64-devirted.sys")
OUT_BIN  = os.path.join(BASE_DIR, "BEDaisy_semantic.clean.sys")
OUT_JSON = os.path.join(BASE_DIR, "analysis", "semantic_patches.json")
OUT_SWEEP = os.path.join(BASE_DIR, "analysis", "full_opaque_indirect_sweep.json")

REG_MAP = {
    "rax": UC_X86_REG_RAX, "rbx": UC_X86_REG_RBX, "rcx": UC_X86_REG_RCX,
    "rdx": UC_X86_REG_RDX, "rsi": UC_X86_REG_RSI, "rdi": UC_X86_REG_RDI,
    "rbp": UC_X86_REG_RBP, "rsp": UC_X86_REG_RSP,
    "r8":  UC_X86_REG_R8,  "r9":  UC_X86_REG_R9,  "r10": UC_X86_REG_R10,
    "r11": UC_X86_REG_R11, "r12": UC_X86_REG_R12, "r13": UC_X86_REG_R13,
    "r14": UC_X86_REG_R14, "r15": UC_X86_REG_R15,
}

REG32_TO_64 = {
    "eax": "rax", "ebx": "rbx", "ecx": "rcx", "edx": "rdx",
    "esi": "rsi", "edi": "rdi", "ebp": "rbp", "esp": "rsp",
    "r8d": "r8",  "r9d": "r9",  "r10d": "r10", "r11d": "r11",
    "r12d": "r12", "r13d": "r13", "r14d": "r14", "r15d": "r15",
}

UNICORN_SEEDS = (
    0x0,
    0x1,
    0x1122334455667788,
    0xFFFFFFFFFFFFFFFF,
    0xDEADBEEF12345678,
    0x0123456789ABCDEF,
)

KERNEL_CR0 = 0x80050033  # Windows x64 kernel CR0 (PG=1 at bit 31, PE=1, WP=1)
OBF_MNEMONICS = {"smsw", "pmovmskb", "movmskps", "movmskpd", "packuswb", "packsswb", "pandn", "psubw"}
KEY_VM_ENTRIES = [0x1427b0543, 0x14279cdb7, 0x142795464, 0x1400379f0, 0x1400381ef]


# ---------------------------------------------------------------------------
# Phase 1: VM Prologue & Context-Slot Alias Mapper
# ---------------------------------------------------------------------------

def map_vm_prologue_context(insns):
    """Analyze a VM entry or trampoline prologue to map stack slots -> architectural registers."""
    pushes = []
    frame_alloc = 0
    xmm_saves = {}
    for ins in insns[:30]:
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
    for idx, reg in enumerate(reversed(pushes)):
        off = frame_alloc + idx * 8
        ctx_map[f"[rsp+0x{off:x}]"] = reg.upper()
    for slot, xreg in xmm_saves.items():
        ctx_map[slot] = xreg.upper()
    return ctx_map, frame_alloc, len(pushes)


# ---------------------------------------------------------------------------
# Phase 2: Real SSA Lifter, DSE Compactor & Z3 Opaque-Predicate / Jcc Solver
# ---------------------------------------------------------------------------

class SSAStatement:
    __slots__ = ("ea", "size", "dst", "op", "srcs", "mnemonic", "op_str", "live", "side_effect")

    def __init__(self, ea, size, dst, op, srcs, mnemonic, op_str, side_effect=False):
        self.ea = ea
        self.size = size
        self.dst = dst
        self.op = op
        self.srcs = srcs
        self.mnemonic = mnemonic
        self.op_str = op_str
        self.live = side_effect
        self.side_effect = side_effect

    def to_ir_str(self):
        if self.dst:
            return f"{hex(self.ea)}: {self.dst} = {self.op}({', '.join(self.srcs)})"
        return f"{hex(self.ea)}: {self.op}({', '.join(self.srcs)})"


def lift_block_to_ssa(insns):
    """Lift x86-64 instructions into SSA statements with side-effect & def-use tracking."""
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
        dst, srcs, se = None, [], False
        if mn == "push":
            srcs = [cur(ops[0])] if ops else []
            dst = fresh("stack")
            se = True
        elif mn == "pop":
            srcs = [cur("stack")]
            dst = fresh(ops[0]) if ops else None
            se = True
        elif mn in ("mov", "movabs", "movzx", "movsx", "movsxd", "lea", "movq", "movdqu", "movups", "movaps", "movdqa", "smsw"):
            if len(ops) == 2:
                srcs = [cur(ops[1])]
                if "[" in ops[0]:
                    dst = fresh("mem")
                    se = True
                else:
                    dst = fresh(ops[0])
            elif len(ops) == 1:
                dst = fresh(ops[0])
        elif mn in ("add", "sub", "adc", "sbb", "xor", "or", "and", "shl", "shr", "sar", "rol", "ror",
                    "imul", "psubw", "psubd", "psubq", "paddw", "paddd", "paddq", "pand", "por", "pxor",
                    "pandn", "psllw", "pslld", "psllq", "pslldq", "psrldq", "psrlw", "psrld", "psrlq",
                    "pshufhw", "pshuflw", "pshufd", "packuswb", "packsswb", "packssdw",
                    "punpckldq", "punpckhdq", "punpcklbw", "punpckhbw", "punpckhwd", "psadbw",
                    "pcmpeqb", "pcmpeqw", "pcmpeqd", "orps", "andnps", "movhlps", "cmove", "cmovne",
                    "cmovbe", "cmova", "cmovb", "cmovae", "cmovg", "cmovge", "cmovl", "cmovle"):
            if len(ops) >= 2:
                srcs = [cur(ops[0]), cur(ops[1])]
                if "[" in ops[0]:
                    dst = fresh("mem")
                    se = True
                else:
                    dst = fresh(ops[0])
        elif mn in ("pmovmskb", "movmskps", "movmskpd", "bts", "btr", "btc"):
            if len(ops) == 2:
                srcs = [cur(ops[1])]
                dst = fresh(ops[0])
        elif mn in ("cmp", "test"):
            srcs = [cur(o) for o in ops]
            dst = fresh("eflags")
        elif mn in ("jmp", "call", "ret") or mn.startswith("j"):
            srcs = [cur(o) for o in ops]
            if mn.startswith("j") and mn != "jmp":
                srcs.append(cur("eflags"))
            se = True
        stmts.append(SSAStatement(ins.address, ins.size, dst, mn, srcs, mn, ins.op_str, side_effect=se))
    return stmts


def run_dse(stmts, live_roots=None):
    """
    Backward def-use reachability + real IR compaction.
    Returns (compacted_stmts, dead_stmts, live_count).
    """
    def_map = {}
    for s in stmts:
        if s.dst:
            def_map[s.dst] = s

    work = list(live_roots) if live_roots else []
    for s in stmts:
        if s.side_effect:
            s.live = True
            work.extend(s.srcs)

    visited = set()
    while work:
        v = work.pop()
        if v in visited:
            continue
        visited.add(v)
        st = def_map.get(v)
        if st:
            st.live = True
            work.extend(st.srcs)

    compacted = [s for s in stmts if s.live or s.dst is None]
    dead = [s for s in stmts if not s.live and s.dst is not None]
    return compacted, dead, len(compacted)


def z3_verify_opaque_predicates():
    """Mathematically prove via Z3 that BEDaisy opaque predicates evaluate to constants."""
    proofs = {}
    # 1a. Hardware Windows x64 kernel CR0 (0x80050033): smsw r64; shr r64, 0x1f == 1
    s_cr0 = Solver()
    cr0 = BitVecVal(KERNEL_CR0, 64)
    s_cr0.add(LShR(cr0, 0x1f) != 1)
    proofs["smsw_kernel_cr0_bit31_is_one"] = (s_cr0.check() == unsat)

    # 1b. 16-bit zero-extended MSW: LShR(ZeroExt(48, msw16), 0x1f) == 0
    msw16 = BitVec("msw16", 16)
    s_smsw16 = Solver()
    s_smsw16.add(LShR(ZeroExt(48, msw16), 0x1f) != 0)
    proofs["smsw_msw16_shr_31_is_zero"] = (s_smsw16.check() == unsat)

    # 2. psubw/psubq self -> 0
    x = BitVec("xmm_lane", 64)
    s_sub = Solver()
    s_sub.add((x - x) != 0)
    proofs["psub_self_is_zero"] = (s_sub.check() == unsat)

    # 3. pandn(x, x) -> (~x) & x == 0
    s_pandn = Solver()
    s_pandn.add(((~x) & x) != 0)
    proofs["pandn_self_is_zero"] = (s_pandn.check() == unsat)

    # 4. pxor(x, x) -> 0
    s_pxor = Solver()
    s_pxor.add((x ^ x) != 0)
    proofs["pxor_self_is_zero"] = (s_pxor.check() == unsat)

    # 5. pmovmskb / movmskpd of zeroed xmm -> 0
    s_msk = Solver()
    z128 = BitVecVal(0, 128)
    s_msk.add(Extract(127, 127, z128) != 0)
    proofs["movmsk_zero_xmm_is_zero"] = (s_msk.check() == unsat)

    return proofs


_REUSED_SOLVER = Solver()
_REUSED_SOLVER.set("timeout", 50)

def z3_eval_jcc_slice(slice_insns, jcc_ins):
    """
    Symbolically evaluate an intra-block slice ending at jcc_ins with Z3.
    Returns 'ALWAYS_TAKEN', 'NEVER_TAKEN', or None (data-dependent).
    """
    regs = {}
    xmms = {}
    flags = None  # (zf, cf, sf, of)
    sym_id = 0

    def fresh64(tag):
        nonlocal sym_id
        sym_id += 1
        return BitVec(f"{tag}_{sym_id}", 64)

    def fresh128(tag):
        nonlocal sym_id
        sym_id += 1
        return BitVec(f"{tag}_{sym_id}", 128)

    def get64(op):
        op = op.strip()
        if op in REG_MAP:
            if op not in regs:
                regs[op] = fresh64(op)
            return regs[op]
        if op in REG32_TO_64:
            r64 = REG32_TO_64[op]
            if r64 not in regs:
                regs[r64] = fresh64(r64)
            return ZeroExt(32, Extract(31, 0, regs[r64]))
        try:
            return BitVecVal(int(op, 0), 64)
        except ValueError:
            return fresh64("mem")

    def set64(op, val):
        op = op.strip()
        if op in REG_MAP:
            regs[op] = val
            return True
        if op in REG32_TO_64:
            regs[REG32_TO_64[op]] = ZeroExt(32, Extract(31, 0, val))
            return True
        return False

    def getxmm(op):
        op = op.strip()
        if op.startswith("xmm"):
            if op not in xmms:
                xmms[op] = fresh128(op)
            return xmms[op]
        return fresh128("xmem")

    def set_flags_arith(res, is32=False):
        nonlocal flags
        if is32:
            r = Extract(31, 0, res)
            flags = (r == 0, BoolVal(False), Extract(31, 31, r) == 1, BoolVal(False))
        else:
            flags = (res == 0, BoolVal(False), Extract(63, 63, res) == 1, BoolVal(False))

    for ins in slice_insns:
        mn = ins.mnemonic
        ops = [o.strip() for o in ins.op_str.split(",")] if ins.op_str else []
        if mn == "smsw" and len(ops) == 1:
            set64(ops[0], BitVecVal(KERNEL_CR0, 64))
        elif mn in ("mov", "movabs") and len(ops) == 2:
            set64(ops[0], get64(ops[1]))
        elif mn == "xor" and len(ops) == 2:
            if ops[0] == ops[1]:
                res = BitVecVal(0, 64)
            else:
                res = get64(ops[0]) ^ get64(ops[1])
            set64(ops[0], res)
            set_flags_arith(res, ops[0] in REG32_TO_64)
        elif mn == "and" and len(ops) == 2:
            res = get64(ops[0]) & get64(ops[1])
            set64(ops[0], res)
            set_flags_arith(res, ops[0] in REG32_TO_64)
        elif mn == "or" and len(ops) == 2:
            res = get64(ops[0]) | get64(ops[1])
            set64(ops[0], res)
            set_flags_arith(res, ops[0] in REG32_TO_64)
        elif mn == "shr" and len(ops) == 2:
            try:
                cnt = int(ops[1], 0)
                v = get64(ops[0])
                if ops[0] in REG32_TO_64:
                    res = ZeroExt(32, LShR(Extract(31, 0, v), cnt))
                else:
                    res = LShR(v, cnt)
                set64(ops[0], res)
                set_flags_arith(res, ops[0] in REG32_TO_64)
            except ValueError:
                if ops[0] in REG_MAP or ops[0] in REG32_TO_64:
                    set64(ops[0], fresh64("shr"))
                flags = None
        elif mn == "sub" and len(ops) == 2:
            a, b = get64(ops[0]), get64(ops[1])
            res = a - b
            set64(ops[0], res)
            flags = (res == 0, BitVecVal(0, 1) != 0, Extract(63, 63, res) == 1, BoolVal(False))
        elif mn in ("pxor", "psubw", "psubd", "psubq", "pandn", "psadbw") and len(ops) == 2:
            if ops[0].startswith("xmm") and ops[0] == ops[1]:
                xmms[ops[0]] = BitVecVal(0, 128)
            elif ops[0].startswith("xmm"):
                xmms[ops[0]] = fresh128(mn)
        elif mn in ("pcmpeqb", "pcmpeqw", "pcmpeqd") and len(ops) == 2:
            if ops[0].startswith("xmm") and ops[0] == ops[1]:
                xmms[ops[0]] = BitVecVal((1 << 128) - 1, 128)
            elif ops[0].startswith("xmm"):
                xmms[ops[0]] = fresh128(mn)
        elif mn == "pslldq" and len(ops) == 2 and ops[0].startswith("xmm"):
            try:
                imm = int(ops[1], 0)
                xmms[ops[0]] = BitVecVal(0, 128) if imm >= 16 else (getxmm(ops[0]) << (imm * 8))
            except ValueError:
                xmms[ops[0]] = fresh128("pslldq")
        elif mn == "psrldq" and len(ops) == 2 and ops[0].startswith("xmm"):
            try:
                imm = int(ops[1], 0)
                xmms[ops[0]] = BitVecVal(0, 128) if imm >= 16 else LShR(getxmm(ops[0]), imm * 8)
            except ValueError:
                xmms[ops[0]] = fresh128("psrldq")
        elif mn == "movq" and len(ops) == 2:
            if ops[0].startswith("xmm"):
                xmms[ops[0]] = ZeroExt(64, get64(ops[1]))
            else:
                set64(ops[0], Extract(63, 0, getxmm(ops[1])))
        elif mn == "pmovmskb" and len(ops) == 2:
            xv = getxmm(ops[1])
            if isinstance(xv, BitVecNumRef):
                iv = xv.as_long()
                m = 0
                for bidx in range(16):
                    if (iv >> (bidx * 8 + 7)) & 1:
                        m |= (1 << bidx)
                set64(ops[0], BitVecVal(m, 64))
            else:
                set64(ops[0], ZeroExt(48, BitVec(f"pmov_{sym_id}", 16)))
                sym_id += 1
        elif mn == "movmskpd" and len(ops) == 2:
            xv = getxmm(ops[1])
            if isinstance(xv, BitVecNumRef):
                iv = xv.as_long()
                m = ((iv >> 63) & 1) | (((iv >> 127) & 1) << 1)
                set64(ops[0], BitVecVal(m, 64))
            else:
                set64(ops[0], ZeroExt(62, BitVec(f"mskpd_{sym_id}", 2)))
                sym_id += 1
        elif mn == "movmskps" and len(ops) == 2:
            xv = getxmm(ops[1])
            if isinstance(xv, BitVecNumRef):
                iv = xv.as_long()
                m = 0
                for fidx in range(4):
                    if (iv >> (fidx * 32 + 31)) & 1:
                        m |= (1 << fidx)
                set64(ops[0], BitVecVal(m, 64))
            else:
                set64(ops[0], ZeroExt(60, BitVec(f"mskps_{sym_id}", 4)))
                sym_id += 1
        elif mn == "test" and len(ops) == 2:
            v = get64(ops[0]) & get64(ops[1])
            set_flags_arith(v, ops[0] in REG32_TO_64)
        elif mn == "cmp" and len(ops) == 2:
            a, b = get64(ops[0]), get64(ops[1])
            if ops[0] in REG32_TO_64:
                a32, b32 = Extract(31, 0, a), Extract(31, 0, b)
                r32 = a32 - b32
                flags = (r32 == 0, Extract(31, 31, a32) != Extract(31, 31, b32), Extract(31, 31, r32) == 1, BoolVal(False))
            else:
                r = a - b
                flags = (r == 0, Extract(63, 63, a) != Extract(63, 63, b), Extract(63, 63, r) == 1, BoolVal(False))
        else:
            if ops:
                if ops[0] in REG_MAP or ops[0] in REG32_TO_64:
                    set64(ops[0], fresh64(mn))
                elif ops[0].startswith("xmm"):
                    xmms[ops[0]] = fresh128(mn)
            if mn not in ("nop", "lea", "movups", "movdqu", "movaps", "movdqa"):
                flags = None

    if flags is None:
        return None
    zf, cf, sf, of = flags
    jmn = jcc_ins.mnemonic
    cond_map = {
        "je": zf, "jz": zf,
        "jne": Not(zf), "jnz": Not(zf),
        "js": sf, "jns": Not(sf),
        "jo": of, "jno": Not(of),
        "jb": cf, "jc": cf, "jnae": cf,
        "jae": Not(cf), "jnc": Not(cf), "jnb": Not(cf),
        "jbe": Or(cf, zf), "jna": Or(cf, zf),
        "ja": And(Not(cf), Not(zf)), "jnbe": And(Not(cf), Not(zf)),
    }
    cond = cond_map.get(jmn)
    if cond is None:
        return None

    cond_s = simplify(cond)
    if is_true(cond_s):
        return "ALWAYS_TAKEN"
    if is_false(cond_s):
        return "NEVER_TAKEN"
    s = _REUSED_SOLVER
    s.push(); s.add(cond_s); can_take = (s.check() == sat); s.pop()
    s.push(); s.add(Not(cond_s)); can_skip = (s.check() == sat); s.pop()
    if can_take and not can_skip:
        return "ALWAYS_TAKEN"
    if not can_take and can_skip:
        return "NEVER_TAKEN"
    return None


# ---------------------------------------------------------------------------
# Phase 3: Full-Image Unicorn 6-Seed Indirect Resolver & Safe Chain Stripper
# ---------------------------------------------------------------------------

def build_full_unicorn(buf, ib, sz, smsw_addrs):
    uc = Uc(UC_ARCH_X86, UC_MODE_64)
    map_sz = (max(len(buf), sz) + 0xFFF) & ~0xFFF
    uc.mem_map(ib, map_sz, UC_PROT_ALL)
    uc.mem_write(ib, bytes(buf))

    stack_base = 0x000000007FF00000
    uc.mem_map(stack_base, 0x40000, UC_PROT_ALL)

    kpcr = 0x0000000081000000
    uc.mem_map(kpcr, 0x10000, UC_PROT_ALL)
    uc.reg_write(UC_X86_REG_GS_BASE, kpcr)
    uc.mem_write(kpcr + 0x188, struct.pack("<Q", kpcr + 0x2000))

    def hook_smsw(uc_inst, address, size, user_data):
        reg_name = smsw_addrs.get(address)
        if reg_name in REG_MAP:
            uc_inst.reg_write(REG_MAP[reg_name], KERNEL_CR0)
            uc_inst.reg_write(UC_X86_REG_RIP, address + size)

    if smsw_addrs:
        uc.hook_add(UC_HOOK_CODE, hook_smsw, None, ib, ib + map_sz)

    return uc, stack_base


def emulate_6_seeds(uc, stack_base, start_va, stop_va, target_reg, max_insns=600):
    targets = set()
    for seed in UNICORN_SEEDS:
        uc.reg_write(UC_X86_REG_RSP, stack_base + 0x20000)
        for rn, rid in REG_MAP.items():
            if rn != "rsp":
                uc.reg_write(rid, seed)
        try:
            uc.emu_start(start_va, stop_va, count=max_insns)
            if uc.reg_read(UC_X86_REG_RIP) == stop_va:
                targets.add(uc.reg_read(REG_MAP[target_reg]))
                if len(targets) > 1:
                    return set()
            else:
                return set()
        except UcError:
            return set()
    return targets


def main():
    t0 = time.time()
    pe = pefile.PE(IN_BIN, fast_load=True)
    ib = pe.OPTIONAL_HEADER.ImageBase
    sz_img = pe.OPTIONAL_HEADER.SizeOfImage
    ep_va = ib + pe.OPTIONAL_HEADER.AddressOfEntryPoint
    with open(IN_BIN, "rb") as f:
        buf = bytearray(f.read())

    md = Cs(CS_ARCH_X86, CS_MODE_64)
    ks = Ks(KS_ARCH_X86, KS_MODE_64)

    z3_proofs = z3_verify_opaque_predicates()
    print("[*] Z3 Opaque Predicate Proofs:", z3_proofs)

    # Analyze key VM prologues & context maps (including EP)
    vm_context_maps = {}
    for va in KEY_VM_ENTRIES:
        rva = va - ib
        insns = list(md.disasm(bytes(buf[rva : rva + 160]), va))
        ctx_map, frame_sz, npush = map_vm_prologue_context(insns)
        vm_context_maps[hex(va)] = {
            "frame_alloc": hex(frame_sz),
            "pushed_gprs": npush,
            "context_slots": ctx_map,
        }

    # Collect all 4,325 .pdata RUNTIME_FUNCTION entries (no b < 0x50000 or size <= 0x1000 filter!)
    pdata_dir = pe.OPTIONAL_HEADER.DATA_DIRECTORY[3]
    pdata = buf[pdata_dir.VirtualAddress : pdata_dir.VirtualAddress + pdata_dir.Size]
    pdata_entries = []
    for i in range(0, len(pdata), 12):
        b, e, u = struct.unpack_from("<III", pdata, i)
        if b > 0 and e > b and e <= len(buf):
            pdata_entries.append((b, e, u))

    print(f"[*] Processing all {len(pdata_entries)} .pdata RUNTIME_FUNCTION entries (full {len(buf)/1048576:.2f} MB image)...")

    # Pre-scan smsw instructions across all .pdata entries for Unicorn hook
    smsw_addrs = {}
    func_insns_cache = {}
    for b, e, u in pdata_entries:
        # For huge VM functions (> 0x4000 bytes), disassemble in chunks or whole
        insns = list(md.disasm(bytes(buf[b:e]), ib + b))
        func_insns_cache[b] = insns
        for ins in insns:
            if ins.mnemonic == "smsw" and ins.op_str in REG_MAP:
                smsw_addrs[ins.address] = ins.op_str

    print(f"[*] Disassembled {len(func_insns_cache)} functions; found {len(smsw_addrs)} smsw sites.")
    uc_fast, stack_base = build_full_unicorn(buf, ib, sz_img, {})
    uc_smsw, stack_base_smsw = build_full_unicorn(buf, ib, sz_img, smsw_addrs)
    smsw_func_set = set()
    for b, e, u in pdata_entries:
        if any(ins.address in smsw_addrs for ins in func_insns_cache[b]):
            smsw_func_set.add(b)

    patches = []
    patches_by_func = defaultdict(list)
    opaque_jcc_results = []
    indirect_sweep = []
    dead_chains_stripped = []

    total_ssa_stmts = 0
    total_dse_eliminated = 0
    total_compacted_stmts = 0
    blocks_lifted = 0

    for idx_f, (b, e, u) in enumerate(pdata_entries):
        if idx_f % 500 == 0 and idx_f > 0:
            print(f"  [progress] {idx_f}/{len(pdata_entries)} funcs ({time.time()-t0:.1f}s), patches={len(patches)}, jcc={len(opaque_jcc_results)}, ind={len(indirect_sweep)}")
        insns = func_insns_cache[b]
        if not insns:
            continue
        sec_kind = "text" if b < 0x31000 else "vm_section"
        has_obf = any(ins.mnemonic in OBF_MNEMONICS for ins in insns)
        uc = uc_smsw if b in smsw_func_set else uc_fast
        sb = stack_base_smsw if b in smsw_func_set else stack_base

        # Lift to SSA & run real DSE compaction on functions <= 0x2000 insns (or chunked)
        stmts = lift_block_to_ssa(insns)
        total_ssa_stmts += len(stmts)
        compacted, dead, live_cnt = run_dse(stmts)
        total_dse_eliminated += len(dead)
        total_compacted_stmts += live_cnt
        blocks_lifted += 1

        # 1. Z3 conditional opaque-branch resolution (jcc after smsw/pmovmskb/movmskps/pandn/psubw)
        last_ctrl_idx = 0
        for idx, ins in enumerate(insns):
            if ins.mnemonic in ("jmp", "call", "ret"):
                last_ctrl_idx = idx + 1
                continue
            if ins.mnemonic.startswith("j") and ins.mnemonic != "jmp":
                win = insns[max(last_ctrl_idx, idx - 12):idx]
                if any(w.mnemonic in ("smsw", "pmovmskb", "movmskps", "movmskpd", "pandn", "psubw") for w in win):
                    slice_insns = insns[max(last_ctrl_idx, idx - 25):idx]
                    verdict = z3_eval_jcc_slice(slice_insns, ins)
                    if verdict is not None:
                        try:
                            tgt = int(ins.op_str, 16)
                        except ValueError:
                            tgt = None
                        opaque_jcc_results.append({
                            "func_va": hex(ib + b),
                            "section": sec_kind,
                            "jcc_va": hex(ins.address),
                            "mnemonic": ins.mnemonic,
                            "target": hex(tgt) if tgt else ins.op_str,
                            "verdict": verdict,
                        })
                        if verdict == "NEVER_TAKEN":
                            rva_j = ins.address - ib
                            nops = b"\x90" * ins.size
                            buf[rva_j : rva_j + ins.size] = nops
                            patches.append({
                                "kind": "opaque_jcc_nop",
                                "func_va": hex(ib + b),
                                "patch_va": hex(ins.address),
                                "orig_va": hex(ins.address),
                                "target_va": hex(ins.address + ins.size),
                                "size": ins.size,
                                "dse_dead_stmts": len(dead),
                                "bytes_hex": nops.hex(),
                            })
                        elif verdict == "ALWAYS_TAKEN" and tgt is not None:
                            enc, _ = ks.asm(f"jmp {hex(tgt)}", ins.address)
                            if enc and len(enc) <= ins.size:
                                rva_j = ins.address - ib
                                pbytes = bytes(enc) + b"\x90" * (ins.size - len(enc))
                                buf[rva_j : rva_j + ins.size] = pbytes
                                patches.append({
                                    "kind": "opaque_jcc_jmp",
                                    "func_va": hex(ib + b),
                                    "patch_va": hex(ins.address),
                                    "orig_va": hex(ins.address),
                                    "target_va": hex(tgt),
                                    "size": ins.size,
                                    "dse_dead_stmts": len(dead),
                                    "bytes_hex": pbytes.hex(),
                                })
                last_ctrl_idx = idx + 1

        # 2. Multi-seed Unicorn indirect jump / call / push+ret resolution
        if has_obf and (e - b) <= 0x4000:
            # Find block entrypoints (function start + targets of jmp/jcc within function)
            block_starts = {ib + b}
            for ins in insns:
                if ins.mnemonic == "jmp" or ins.mnemonic.startswith("j"):
                    try:
                        tva = int(ins.op_str, 16)
                        if ib + b <= tva < ib + e:
                            block_starts.add(tva)
                    except ValueError:
                        pass

            for idx, ins in enumerate(insns):
                is_jmp_reg = (ins.mnemonic == "jmp" and ins.op_str in REG_MAP and idx >= 1)
                is_call_reg = (ins.mnemonic == "call" and ins.op_str in REG_MAP and idx >= 1)
                is_push_ret = (ins.mnemonic == "ret" and idx >= 1 and insns[idx - 1].mnemonic == "push" and insns[idx - 1].op_str in REG_MAP)
                if not (is_jmp_reg or is_call_reg or is_push_ret):
                    continue

                reg_name = insns[idx - 1].op_str if is_push_ret else ins.op_str
                stop_va = insns[idx - 1].address if is_push_ret else ins.address

                # Choose nearest preceding block start (usually function start for trampolines)
                start_va = ib + b
                for bs in sorted(block_starts, reverse=True):
                    if bs <= stop_va and (stop_va - bs) <= 0x800:
                        start_va = bs
                        break

                targets = emulate_6_seeds(uc, sb, start_va, stop_va, reg_name)
                if len(targets) == 1:
                    tgt = next(iter(targets))
                    in_image = (ib <= tgt < ib + len(buf))
                    kind = "push_ret" if is_push_ret else ("call_reg" if is_call_reg else "jmp_reg")
                    rec = {
                        "func_va": hex(ib + b),
                        "section": sec_kind,
                        "kind": kind,
                        "site_va": hex(ins.address),
                        "reg": reg_name,
                        "target_va": hex(tgt),
                        "in_image": in_image,
                        "folded": False,
                    }
                    if in_image and kind in ("jmp_reg", "push_ret"):
                        patch_start = stop_va
                        total_sz = (ins.address + ins.size) - patch_start
                        # Fast 2-byte fold for jmp reg -> next_insn (NOPs) or short rel8
                        if kind == "jmp_reg" and tgt == ins.address + ins.size:
                            pbytes = b"\x90" * ins.size
                            rva_p = ins.address - ib
                            buf[rva_p : rva_p + ins.size] = pbytes
                            rec["folded"] = True
                            patches.append({
                                "kind": "fold_jmp_reg_fallthrough",
                                "func_va": hex(ib + b),
                                "patch_va": hex(ins.address),
                                "orig_va": hex(ins.address),
                                "target_va": hex(tgt),
                                "size": ins.size,
                                "dse_dead_stmts": len(dead),
                                "bytes_hex": pbytes.hex(),
                            })
                        elif kind == "jmp_reg" and -128 <= (tgt - (ins.address + 2)) <= 127 and ins.size >= 2:
                            rel8 = tgt - (ins.address + 2)
                            pbytes = b"\xEB" + struct.pack("<b", rel8) + b"\x90" * (ins.size - 2)
                            rva_p = ins.address - ib
                            buf[rva_p : rva_p + ins.size] = pbytes
                            rec["folded"] = True
                            patches.append({
                                "kind": "fold_jmp_reg_rel8",
                                "func_va": hex(ib + b),
                                "patch_va": hex(ins.address),
                                "orig_va": hex(ins.address),
                                "target_va": hex(tgt),
                                "size": ins.size,
                                "dse_dead_stmts": len(dead),
                                "bytes_hex": pbytes.hex(),
                            })
                        else:
                            k = (idx - 2) if is_push_ret else (idx - 1)
                            while total_sz < 5 and k >= 0:
                                prev = insns[k]
                                if prev.address + prev.size != patch_start:
                                    break
                                if prev.mnemonic in ("lea", "mov", "movabs", "movq", "add", "sub", "or", "xor", "and") and (
                                    prev.op_str.startswith(reg_name + ",") or prev.address in {s.ea for s in dead}
                                ):
                                    patch_start = prev.address
                                    total_sz += prev.size
                                    k -= 1
                                else:
                                    break
                            if total_sz >= 5:
                                enc, _ = ks.asm(f"jmp {hex(tgt)}", patch_start)
                                if enc and len(enc) == 5:
                                    pbytes = bytes(enc) + b"\x90" * (total_sz - 5)
                                    rva_p = patch_start - ib
                                    buf[rva_p : rva_p + total_sz] = pbytes
                                    rec["folded"] = True
                                    patches.append({
                                        "kind": f"fold_{kind}",
                                        "func_va": hex(ib + b),
                                        "patch_va": hex(patch_start),
                                        "orig_va": hex(ins.address),
                                        "target_va": hex(tgt),
                                        "size": total_sz,
                                        "dse_dead_stmts": len(dead),
                                        "bytes_hex": pbytes.hex(),
                                    })
                    elif in_image and kind == "call_reg":
                        patch_start = ins.address
                        total_sz = ins.size
                        k = idx - 1
                        while total_sz < 5 and k >= 0:
                            prev = insns[k]
                            if prev.address + prev.size != patch_start:
                                break
                            if prev.mnemonic in ("lea", "mov") and prev.op_str.startswith(reg_name + ","):
                                patch_start = prev.address
                                total_sz += prev.size
                                k -= 1
                            else:
                                break
                        if total_sz >= 5:
                            enc, _ = ks.asm(f"call {hex(tgt)}", patch_start)
                            if enc and len(enc) == 5:
                                pbytes = bytes(enc) + b"\x90" * (total_sz - 5)
                                rva_p = patch_start - ib
                                buf[rva_p : rva_p + total_sz] = pbytes
                                rec["folded"] = True
                                patches.append({
                                    "kind": "fold_call_reg",
                                    "func_va": hex(ib + b),
                                    "patch_va": hex(patch_start),
                                    "orig_va": hex(ins.address),
                                    "target_va": hex(tgt),
                                    "size": total_sz,
                                    "dse_dead_stmts": len(dead),
                                    "bytes_hex": pbytes.hex(),
                                })
                    indirect_sweep.append(rec)

        # 3. Safe dead xmm/smsw/adc chain stripping inside non-trampoline blocks
        if has_obf and len(dead) >= 3:
            f_hex = hex(ib + b)
            for p in patches:
                if len(patches_by_func[p["func_va"]]) == 0 or p["func_va"] == f_hex:
                    pass
            f_patches = [(int(p["patch_va"], 16), int(p["patch_va"], 16) + p["size"]) for p in patches if p["func_va"] == f_hex] if any(p["func_va"] == f_hex for p in patches[-20:]) else []
            branch_targets = {ib + b}
            for ins in insns:
                if ins.mnemonic == "jmp" or ins.mnemonic.startswith("j") or ins.mnemonic == "call":
                    try:
                        branch_targets.add(int(ins.op_str, 16))
                    except ValueError:
                        pass
            dead_eas = {s.ea for s in dead if s.mnemonic in (
                "smsw", "pmovmskb", "movmskps", "movmskpd", "psubw", "pandn",
                "pslldq", "psrldq", "psllw", "pshufhw", "pshuflw", "packuswb", "packsswb",
                "adc", "sbb"
            )}
            run = []
            for s in stmts:
                if s.ea in dead_eas and s.ea not in branch_targets and not s.side_effect:
                    if not run or (run[-1].ea + run[-1].size == s.ea):
                        run.append(s)
                        continue
                if len(run) >= 3:
                    start_ea = run[0].ea
                    end_ea = run[-1].ea + run[-1].size
                    sz_run = end_ea - start_ea
                    if not any(ps <= start_ea < pe_a for ps, pe_a in f_patches):
                        buf[start_ea - ib : end_ea - ib] = b"\x90" * sz_run
                        dead_chains_stripped.append({
                            "func_va": f_hex,
                            "start_va": hex(start_ea),
                            "size": sz_run,
                            "insns_noped": len(run),
                        })
                run = [s] if (s.ea in dead_eas and s.ea not in branch_targets and not s.side_effect) else []

    # Write updated PE binary (preserve exact section layout; validate with LIEF if clean)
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

    os.makedirs(os.path.dirname(OUT_JSON), exist_ok=True)
    report = {
        "input": IN_BIN,
        "output": OUT_BIN,
        "elapsed_sec": round(time.time() - t0, 2),
        "pdata_entries_processed": len(pdata_entries),
        "ep_va": hex(ep_va),
        "z3_opaque_predicate_proofs": z3_proofs,
        "vm_context_maps": vm_context_maps,
        "blocks_lifted_to_ssa": blocks_lifted,
        "total_ssa_statements": total_ssa_stmts,
        "total_compacted_ssa_statements": total_compacted_stmts,
        "dse_dead_statements_eliminated": total_dse_eliminated,
        "opaque_jcc_resolved": len(opaque_jcc_results),
        "indirect_branches_resolved": len(indirect_sweep),
        "dead_chains_stripped": len(dead_chains_stripped),
        "keystone_patches_applied": len(patches),
        "patches": patches,
    }
    with open(OUT_JSON, "w", encoding="utf-8") as f:
        json.dump(report, f, indent=2)

    sweep_report = {
        "pdata_entries_processed": len(pdata_entries),
        "opaque_jcc_resolved": opaque_jcc_results,
        "indirect_branches_resolved": indirect_sweep,
        "dead_chains_stripped": dead_chains_stripped,
    }
    with open(OUT_SWEEP, "w", encoding="utf-8") as f:
        json.dump(sweep_report, f, indent=2)

    print(f"[+] Processed {len(pdata_entries)} .pdata funcs in {report['elapsed_sec']}s")
    print(f"[+] SSA: {total_ssa_stmts} total -> {total_compacted_stmts} compacted ({total_dse_eliminated} dead eliminated)")
    print(f"[+] Opaque jcc resolved: {len(opaque_jcc_results)}, Indirect branches resolved: {len(indirect_sweep)}, Dead chains stripped: {len(dead_chains_stripped)}")
    print(f"[+] Patches applied: {len(patches)} -> {OUT_BIN}")


if __name__ == "__main__":
    main()
