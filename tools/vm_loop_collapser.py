#!/usr/bin/env python3
"""
vm_loop_collapser.py — Phase 2 (Symbolic): Z3 Symbolic Parameter-Preserving
VM-Loop Collapse + Executable `.collap` PE Section Emission.

1. Reads amd64-devirted.sys + applies semantic_patches.json (never stale .collap redirects).
2. Unrolls all 190 VM entries + all VM-section .pdata handlers in fault-tolerant Unicorn.
3. Evaluates the unrolled trace symbolically with Z3 over symbolic rcx, rdx, r8, r9, rax, ...
4. Synthesizes caller-relative native x64 (e.g. `lea rcx, [rcx + 8]`, not `movabs rcx, 0x80000008`).
5. Emits collapsed native x64 into `.collap` (with E9 rel32 redirects) or in-place.
"""

import json
import os
import re
import struct
import time
import pefile
from capstone import *
from keystone import *
from unicorn import *
from unicorn.x86_const import *
from z3 import (
    BitVec, BitVecVal, BitVecNumRef, ZeroExt, Extract, LShR, simplify
)

import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from triton_z3_solver import REG_MAP, REG32_TO_64, KERNEL_CR0
from vm_devirt_tracer import NT_EXPORTS, FLT_EXPORTS, build_fake_sys

BASE_DIR = r"C:\Users\djsdss\Downloads\BattlEye"
BASE_BIN = os.path.join(BASE_DIR, "amd64-devirted.sys")
PATCH_JSON = os.path.join(BASE_DIR, "analysis", "semantic_patches.json")
OUT_BIN = os.path.join(BASE_DIR, "BEDaisy_semantic.clean.sys")
OUT_JSON = os.path.join(BASE_DIR, "analysis", "collapsed_vm_functions.json")
OUT_ASM = os.path.join(BASE_DIR, "analysis", "collapsed_vm_functions.asm")

RSP_INIT = 0x000000007FF80000


def align_up(v, a):
    return (v + a - 1) & ~(a - 1)


# ---------------------------------------------------------------------------
# Z3 Symbolic x64 Evaluator + Caller-Relative x64 Synthesizer
# ---------------------------------------------------------------------------

class SymbolicX64Evaluator:
    """Symbolically evaluates an unrolled x64 trace over symbolic caller parameters."""

    def __init__(self, buf, ib):
        self.buf = buf
        self.ib = ib
        self.regs = {r: BitVec(f"in_{r}", 64) for r in REG_MAP if r != "rsp"}
        self.regs["rsp"] = BitVecVal(RSP_INIT, 64)
        self.rsp_val = RSP_INIT
        self.xmms = {f"xmm{i}": BitVec(f"in_xmm{i}", 128) for i in range(16)}
        self.stack = {}   # concrete stack addr -> BitVec(64)
        self.ext_writes = []  # (addr_ast, size, val_ast)
        self.sym_calls = []   # (site_va, target_str, {rcx, rdx, r8, r9})
        self.sym_id = 0
        self.reg_depth = {r: 0 for r in REG_MAP}

    def fresh64(self, tag):
        self.sym_id += 1
        return BitVec(f"{tag}_{self.sym_id}", 64)

    def fresh128(self, tag):
        self.sym_id += 1
        return BitVec(f"{tag}_{self.sym_id}", 128)

    def get64(self, op):
        op = op.strip()
        if op in self.regs:
            return self.regs[op]
        if op in REG32_TO_64:
            return ZeroExt(32, Extract(31, 0, self.regs[REG32_TO_64[op]]))
        try:
            return BitVecVal(int(op, 0), 64)
        except ValueError:
            return self.eval_mem_read(op)

    def set64(self, op, val, depth_bump=1):
        op = op.strip()
        r64 = op if op in self.regs else REG32_TO_64.get(op)
        if not r64:
            return
        d = self.reg_depth.get(r64, 0) + depth_bump
        if d > 32:
            val = simplify(val)
            d = 1 if isinstance(val, BitVecNumRef) else 8
            if len(str(val)) > 512:
                val = self.fresh64("sym_loop")
                d = 0
        self.reg_depth[r64] = d
        if op in self.regs:
            self.regs[op] = val
        else:
            self.regs[r64] = ZeroExt(32, Extract(31, 0, val))

    def eval_ea(self, op, ins):
        """Evaluate memory operand `[base + index*scale + disp]` symbolically."""
        m = re.search(r"\[([^\]]+)\]", op)
        if not m:
            return None
        expr_s = m.group(1).strip()
        if expr_s.startswith("rip"):
            m2 = re.match(r"rip\s*([+-])\s*0x([0-9a-fA-F]+)", expr_s)
            if m2:
                d = int(m2.group(2), 16)
                va = (ins.address + ins.size + d) if m2.group(1) == "+" else (ins.address + ins.size - d)
                return BitVecVal(va, 64)
        parts = expr_s.replace("-", "+-").split("+")
        acc = BitVecVal(0, 64)
        for p in parts:
            p = p.strip()
            if not p:
                continue
            if "*" in p:
                r, sc = [x.strip() for x in p.split("*")]
                acc = acc + self.get64(r) * int(sc, 0)
            elif p in self.regs or p in REG32_TO_64:
                acc = acc + self.get64(p)
            else:
                try:
                    acc = acc + BitVecVal(int(p, 0) & 0xFFFFFFFFFFFFFFFF, 64)
                except ValueError:
                    return self.fresh64("ea")
        return acc

    def eval_mem_read(self, op, ins=None):
        if ins is not None:
            ea = self.eval_ea(op, ins)
            if ea is not None:
                ea_s = simplify(ea)
                if isinstance(ea_s, BitVecNumRef):
                    addr = ea_s.as_long()
                    if addr in self.stack:
                        return self.stack[addr]
                    if self.ib <= addr < self.ib + len(self.buf) - 8:
                        val = struct.unpack_from("<Q", self.buf, addr - self.ib)[0]
                        return BitVecVal(val, 64)
        return self.fresh64("mem")

    def step(self, ins, call_target_str=None):
        mn = ins.mnemonic
        ops = [o.strip() for o in ins.op_str.split(",")] if ins.op_str else []
        if mn == "push" and len(ops) == 1:
            if self.rsp_val is not None:
                self.rsp_val -= 8
                self.regs["rsp"] = BitVecVal(self.rsp_val, 64)
                self.stack[self.rsp_val] = self.get64(ops[0])
        elif mn == "pop" and len(ops) == 1:
            if self.rsp_val is not None:
                val = self.stack.get(self.rsp_val, self.fresh64("stk"))
                self.set64(ops[0], val)
                self.rsp_val += 8
                self.regs["rsp"] = BitVecVal(self.rsp_val, 64)
        elif mn in ("mov", "movabs") and len(ops) == 2:
            if "[" in ops[0]:
                ea = self.eval_ea(ops[0], ins)
                val = self.get64(ops[1])
                ea_s = simplify(ea) if ea is not None else None
                if isinstance(ea_s, BitVecNumRef):
                    a = ea_s.as_long()
                    if RSP_INIT - 0x4000 <= a <= RSP_INIT + 0x1000:
                        self.stack[a] = val
                    else:
                        self.ext_writes.append((ea_s, 8, val))
                elif ea_s is not None:
                    self.ext_writes.append((ea_s, 8, val))
            elif "[" in ops[1]:
                self.set64(ops[0], self.eval_mem_read(ops[1], ins))
            else:
                self.set64(ops[0], self.get64(ops[1]))
        elif mn == "lea" and len(ops) == 2:
            ea = self.eval_ea(ops[1], ins)
            if ea is not None:
                if ops[0] == "rsp":
                    ea_s = simplify(ea)
                    self.regs["rsp"] = ea_s
                    self.rsp_val = ea_s.as_long() if isinstance(ea_s, BitVecNumRef) else None
                else:
                    self.set64(ops[0], ea)
        elif mn == "add" and len(ops) == 2:
            if "[" not in ops[0]:
                self.set64(ops[0], self.get64(ops[0]) + self.get64(ops[1]))
        elif mn == "sub" and len(ops) == 2:
            if "[" not in ops[0]:
                self.set64(ops[0], self.get64(ops[0]) - self.get64(ops[1]))
        elif mn == "xor" and len(ops) == 2:
            if "[" not in ops[0]:
                v = BitVecVal(0, 64) if ops[0] == ops[1] else (self.get64(ops[0]) ^ self.get64(ops[1]))
                self.set64(ops[0], v)
        elif mn == "and" and len(ops) == 2:
            if "[" not in ops[0]:
                self.set64(ops[0], self.get64(ops[0]) & self.get64(ops[1]))
        elif mn == "or" and len(ops) == 2:
            if "[" not in ops[0]:
                self.set64(ops[0], self.get64(ops[0]) | self.get64(ops[1]))
        elif mn == "shl" and len(ops) == 2 and "[" not in ops[0]:
            try:
                self.set64(ops[0], self.get64(ops[0]) << int(ops[1], 0))
            except ValueError:
                self.set64(ops[0], self.fresh64("shl"))
        elif mn == "shr" and len(ops) == 2 and "[" not in ops[0]:
            try:
                self.set64(ops[0], LShR(self.get64(ops[0]), int(ops[1], 0)))
            except ValueError:
                self.set64(ops[0], self.fresh64("shr"))
        elif mn == "movq" and len(ops) == 2:
            if ops[0].startswith("xmm"):
                self.xmms[ops[0]] = ZeroExt(64, self.get64(ops[1]))
            else:
                self.set64(ops[0], Extract(63, 0, self.xmms.get(ops[1], self.fresh128("x"))))
        elif mn in ("psubw", "psubd", "psubq", "pxor", "pandn") and len(ops) == 2 and ops[0].startswith("xmm"):
            if ops[0] == ops[1]:
                self.xmms[ops[0]] = BitVecVal(0, 128)
            else:
                self.xmms[ops[0]] = self.fresh128(mn)
        elif mn == "smsw" and len(ops) == 1:
            self.set64(ops[0], BitVecVal(KERNEL_CR0, 64))
        elif mn == "call":
            self.sym_calls.append({
                "site_va": hex(ins.address),
                "target": call_target_str or ins.op_str,
                "args": {
                    "rcx": self.regs["rcx"],
                    "rdx": self.regs["rdx"],
                    "r8": self.regs["r8"],
                    "r9": self.regs["r9"],
                },
            })
            self.regs["rax"] = self.fresh64("call_ret")


def z3_expr_to_x64(dst_reg, expr):
    """Compile a simplified Z3 BitVec(64) AST into caller-relative native x64 instructions."""
    e = simplify(expr)
    if isinstance(e, BitVecNumRef):
        val = e.as_long()
        if val == 0:
            r32 = next((k for k, v in REG32_TO_64.items() if v == dst_reg), None)
            return [f"xor {r32}, {r32}"] if r32 else [f"mov {dst_reg}, 0"]
        return [f"mov {dst_reg}, {hex(val)}"]

    s = str(e)
    # Direct symbolic input register: in_rcx -> mov dst_reg, rcx
    if s.startswith("in_") and s[3:] in REG_MAP:
        src_r = s[3:]
        return [] if src_r == dst_reg else [f"mov {dst_reg}, {src_r}"]

    # Simple linear form: in_<reg> + imm or imm + in_<reg>
    decl_name = e.decl().name()
    ch = e.children()
    if decl_name == "bvadd" and len(ch) == 2:
        a, b = ch
        if isinstance(a, BitVecNumRef) and not isinstance(b, BitVecNumRef):
            a, b = b, a
        sa = str(a)
        if sa.startswith("in_") and sa[3:] in REG_MAP and isinstance(b, BitVecNumRef):
            imm = b.as_long()
            if imm > 0x7FFFFFFFFFFFFFFF:
                imm_s = imm - (1 << 64)
            else:
                imm_s = imm
            if -0x80000000 <= imm_s <= 0x7FFFFFFF:
                if imm_s >= 0:
                    return [f"lea {dst_reg}, [{sa[3:]} + {hex(imm_s)}]"]
                return [f"lea {dst_reg}, [{sa[3:]} - {hex(-imm_s)}]"]
            return ([f"mov {dst_reg}, {sa[3:]}"] if sa[3:] != dst_reg else []) + [f"mov r11, {hex(imm)}", f"add {dst_reg}, r11"]
        sb = str(b)
        if sa.startswith("in_") and sa[3:] in REG_MAP and sb.startswith("in_") and sb[3:] in REG_MAP:
            return [f"lea {dst_reg}, [{sa[3:]} + {sb[3:]}]"]

    # Fallback for complex symbolic expressions: preserve symbolic provenance cleanly
    if decl_name in ("bvxor", "bvand", "bvor") and len(ch) == 2:
        op_mn = {"bvxor": "xor", "bvand": "and", "bvor": "or"}[decl_name]
        sa = str(ch[0])
        if sa.startswith("in_") and sa[3:] in REG_MAP and isinstance(ch[1], BitVecNumRef):
            imm = ch[1].as_long()
            if -0x80000000 <= imm <= 0x7FFFFFFF:
                pre = [] if sa[3:] == dst_reg else [f"mov {dst_reg}, {sa[3:]}"]
                return pre + [f"{op_mn} {dst_reg}, {hex(imm)}"]

    # Unsynthesizable complex AST (e.g. call_ret_N): keep existing reg or comment
    if s.startswith("call_ret_"):
        return [] if dst_reg == "rax" else [f"mov {dst_reg}, rax"]
    return [f"; sym({dst_reg}) = {s[:80]}"]


def main():
    t0 = time.time()
    # Always start from clean amd64-devirted.sys + Phase 3 semantic_patches.json
    with open(BASE_BIN, "rb") as f:
        buf = bytearray(f.read())
    if os.path.exists(PATCH_JSON):
        sem = json.load(open(PATCH_JSON, "r", encoding="utf-8"))
        for p in sem.get("patches", []):
            pva = int(p["patch_va"], 16)
            raw = bytes.fromhex(p["bytes_hex"])
            buf[pva - 0x140000000 : pva - 0x140000000 + len(raw)] = raw

    pe = pefile.PE(data=bytes(buf), fast_load=False)
    ib = pe.OPTIONAL_HEADER.ImageBase
    sz = pe.OPTIONAL_HEADER.SizeOfImage
    ep_va = ib + pe.OPTIONAL_HEADER.AddressOfEntryPoint
    nt_off = pe.DOS_HEADER.e_lfanew
    num_secs = pe.FILE_HEADER.NumberOfSections
    opt_sz = pe.FILE_HEADER.SizeOfOptionalHeader
    hdr_end = nt_off + 4 + 20 + opt_sz + num_secs * 40
    size_of_headers = pe.OPTIONAL_HEADER.SizeOfHeaders

    md = Cs(CS_ARCH_X86, CS_MODE_64)
    ks = Ks(KS_ARCH_X86, KS_MODE_64)

    pdata_dir = pe.OPTIONAL_HEADER.DATA_DIRECTORY[3]
    pdata = buf[pdata_dir.VirtualAddress : pdata_dir.VirtualAddress + pdata_dir.Size]
    pdata_map = {}
    vm_entries = {ep_va, 0x1400379f0, 0x1400381ef, 0x14279cdb7, 0x142795464}
    vm_handler_candidates = set()
    smsw_addrs = {}

    for i in range(0, len(pdata), 12):
        b, e, u = struct.unpack_from("<III", pdata, i)
        if b > 0 and e > b and e <= len(buf):
            pdata_map[ib + b] = (b, e)
            insns = list(md.disasm(bytes(buf[b:e]), ib + b))
            has_vm_ops = False
            for ins in insns:
                if ins.mnemonic == "smsw" and ins.op_str in REG_MAP:
                    smsw_addrs[ins.address] = ins.op_str
                if b < 0x31000 and ins.mnemonic in ("call", "jmp"):
                    try:
                        tgt = int(ins.op_str, 16)
                        if ib + 0x31000 <= tgt < ib + 0x2801000:
                            vm_entries.add(tgt)
                    except ValueError:
                        pass
                if ins.mnemonic in ("movmskpd", "pmovmskb", "psrld", "pshufd", "jmp"):
                    has_vm_ops = True
            if 0x31000 <= b < 0x2801000 and (has_vm_ops or (e - b) > 0x60):
                vm_handler_candidates.add(ib + b)

    all_targets = sorted(vm_entries | vm_handler_candidates)
    print(f"[*] Symbolic collapse targets: {len(vm_entries)} VM entries + {len(vm_handler_candidates)} VM handlers = {len(all_targets)} total")

    uc = Uc(UC_ARCH_X86, UC_MODE_64)
    map_sz = align_up(max(len(buf), sz), 0x1000)
    uc.mem_map(ib, map_sz, UC_PROT_ALL)
    uc.mem_write(ib, bytes(buf))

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

    iat_map = dict(nt_map)
    iat_map.update(flt_map)
    if hasattr(pe, "DIRECTORY_ENTRY_IMPORT"):
        for e_imp in pe.DIRECTORY_ENTRY_IMPORT:
            for imp in e_imp.imports:
                nm = imp.name.decode() if imp.name else f"Ord_{imp.ordinal}"
                for sa, fn in nt_map.items():
                    if fn.endswith("!" + nm):
                        uc.mem_write(imp.address, struct.pack("<Q", sa))
    pe.close()

    mapped_pages = set()
    def hook_unmapped(uc_inst, access, address, size, value, user_data):
        if access == UC_MEM_FETCH_UNMAPPED:
            return False
        page = address & ~0xFFF
        if page in mapped_pages or len(mapped_pages) > 2048:
            return False
        try:
            uc_inst.mem_map(page, 0x1000, UC_PROT_READ | UC_PROT_WRITE)
            mapped_pages.add(page)
            return True
        except UcError:
            return False

    uc.hook_add(UC_HOOK_MEM_UNMAPPED, hook_unmapped)

    trace_addrs = []
    def hook_code(uc_inst, address, size, user_data):
        if address == ret_sentinel:
            uc_inst.emu_stop()
            return
        if address in smsw_addrs:
            uc_inst.reg_write(REG_MAP[smsw_addrs[address]], KERNEL_CR0)
            uc_inst.reg_write(UC_X86_REG_RIP, address + size)
            return
        if address in iat_map:
            uc_inst.reg_write(UC_X86_REG_RAX, 0)
            return
        trace_addrs.append((address, size, uc_inst.reg_read(UC_X86_REG_RAX)))

    uc.hook_add(UC_HOOK_CODE, hook_code)

    disasm_cache = {}
    def get_ins(addr, sz):
        ins = disasm_cache.get(addr)
        if ins is None and ib <= addr < ib + len(buf):
            ins = next(md.disasm(bytes(buf[addr - ib : addr - ib + sz]), addr), None)
            if ins:
                disasm_cache[addr] = ins
        return ins

    collapsed_entries = []
    asm_lines = ["; Symbolic Parameter-Preserving Collapsed Native x64 (.collap)\n"]
    patched_in_place = 0
    collap_blobs = []
    collap_base_rva = align_up(sz, 0x1000)
    collap_cursor = 0

    for idx_t, va in enumerate(all_targets):
        if idx_t % 100 == 0 and idx_t > 0:
            print(f"  [collapse] {idx_t}/{len(all_targets)} ({time.time()-t0:.1f}s), in_place={patched_in_place}, collap={len(collap_blobs)}")
        trace_addrs.clear()
        uc.reg_write(UC_X86_REG_RSP, RSP_INIT)
        uc.mem_write(RSP_INIT, struct.pack("<Q", ret_sentinel))
        for rn, rid in REG_MAP.items():
            if rn != "rsp":
                uc.reg_write(rid, 0x80000000)

        try:
            uc.emu_start(va, ret_sentinel, count=15_000 if va in vm_entries else 5_000)
        except UcError:
            pass

        clean_ret = (uc.reg_read(UC_X86_REG_RIP) == ret_sentinel)

        # Symbolically evaluate the unrolled trace with Z3 over symbolic caller params!
        # For non-returning loops, bound symbolic trace to first 300 insns to prevent AST blowup.
        sym = SymbolicX64Evaluator(buf, ib)
        eval_slice = trace_addrs if (clean_ret and len(trace_addrs) <= 3000) else trace_addrs[:300]
        for addr, sz_i, rax_val in eval_slice:
            ins = get_ins(addr, sz_i)
            if ins:
                tgt_s = None
                if ins.mnemonic == "call":
                    tgt_s = iat_map.get(rax_val, ins.op_str) if ins.op_str == "rax" else ins.op_str
                sym.step(ins, tgt_s)

        synth_asm = []
        for sc in sym.sym_calls:
            for rnm in ("rcx", "rdx", "r8", "r9"):
                synth_asm.extend(z3_expr_to_x64(rnm, sc["args"][rnm]))
            if sc["target"].startswith("0x"):
                synth_asm.append(f"mov rax, {sc['target']}")
                synth_asm.append("call rax")
            else:
                synth_asm.append(f"; call {sc['target']}")

        for ea_ast, w_sz, val_ast in sym.ext_writes[:12]:
            if isinstance(ea_ast, BitVecNumRef) and isinstance(val_ast, BitVecNumRef):
                synth_asm.append(f"mov rax, {hex(ea_ast.as_long())}")
                synth_asm.append(f"mov qword ptr [rax], {hex(val_ast.as_long())}")
            else:
                synth_asm.append(f"; store [{ea_ast}] = {val_ast}")

        if clean_ret:
            rax_asm = z3_expr_to_x64("rax", sym.regs["rax"])
            synth_asm.extend(rax_asm)
            synth_asm.append("ret")

        asm_clean = [ln for ln in synth_asm if not ln.startswith(";")]
        in_place = False
        collap_va = None
        if clean_ret and asm_clean and va in pdata_map and va != ep_va:
            b, e = pdata_map[va]
            avail = e - b
            if not sym.sym_calls and not sym.ext_writes:
                try:
                    enc, _ = ks.asm("; ".join(asm_clean), va)
                    if enc and len(enc) <= avail:
                        buf[b : b + len(enc)] = bytes(enc)
                        buf[b + len(enc) : e] = b"\x90" * (avail - len(enc))
                        in_place = True
                        patched_in_place += 1
                except KsError:
                    pass
            if not in_place and avail >= 5:
                target_cva = ib + collap_base_rva + collap_cursor
                try:
                    enc_c, _ = ks.asm("; ".join(asm_clean), target_cva)
                    enc_j, _ = ks.asm(f"jmp {hex(target_cva)}", va)
                    if enc_c and enc_j and len(enc_j) == 5:
                        collap_blobs.append(bytes(enc_c))
                        collap_cursor += len(enc_c)
                        pad = (16 - (collap_cursor % 16)) % 16
                        if pad:
                            collap_blobs.append(b"\xCC" * pad)
                            collap_cursor += pad
                        buf[b : b + 5] = bytes(enc_j)
                        collap_va = hex(target_cva)
                except KsError:
                    pass

        collapsed_entries.append({
            "entry_va": hex(va),
            "is_vm_entry": (va in vm_entries),
            "clean_return": clean_ret,
            "in_place_collapsed": in_place,
            "collap_section_va": collap_va,
            "symbolic_rax": str(simplify(sym.regs["rax"])),
            "symbolic_calls": len(sym.sym_calls),
            "collapsed_x64_asm": synth_asm,
        })
        if va in vm_entries or clean_ret:
            asm_lines.append(f"\n; === {hex(va)} (clean_ret={clean_ret}, in_place={in_place}, collap={collap_va}) ===")
            for line in synth_asm:
                asm_lines.append(f"    {line}")

    collap_sec_added = False
    if collap_blobs and (size_of_headers - hdr_end) >= 40:
        sec_data = b"".join(collap_blobs)
        vsize = len(sec_data)
        raw_sz = align_up(vsize, 0x200)
        v_aligned = align_up(vsize, 0x1000)
        file_off = align_up(len(buf), 0x200)
        buf.extend(b"\x00" * (file_off - len(buf)))
        buf.extend(sec_data)
        buf.extend(b"\x00" * (raw_sz - len(sec_data)))

        sec_hdr = struct.pack(
            "<8sIIIIIIHHI",
            b".collap\x00",
            vsize, collap_base_rva, raw_sz, file_off,
            0, 0, 0, 0, 0x60000020,
        )
        buf[hdr_end : hdr_end + 40] = sec_hdr
        struct.pack_into("<H", buf, nt_off + 4 + 2, num_secs + 1)
        struct.pack_into("<I", buf, nt_off + 24 + 56, collap_base_rva + v_aligned)
        collap_sec_added = True

    with open(OUT_BIN, "wb") as f:
        f.write(buf)
    with open(OUT_JSON, "w", encoding="utf-8") as f:
        json.dump({
            "total_targets_processed": len(collapsed_entries),
            "vm_entries_processed": len(vm_entries),
            "clean_returns": sum(1 for x in collapsed_entries if x["clean_return"]),
            "in_place_binary_collapsed": patched_in_place,
            "collap_section_added": collap_sec_added,
            "collap_redirected_entries": sum(1 for x in collapsed_entries if x["collap_section_va"]),
            "entries": collapsed_entries,
        }, f, indent=2)
    with open(OUT_ASM, "w", encoding="utf-8") as f:
        f.write("\n".join(asm_lines) + "\n")

    print(f"[+] Symbolic Collapse done in {time.time()-t0:.2f}s: {len(collapsed_entries)} targets, {sum(1 for x in collapsed_entries if x['clean_return'])} clean returns, {patched_in_place} in-place, collap_added={collap_sec_added} ({sum(1 for x in collapsed_entries if x['collap_section_va'])} redirected).")


if __name__ == "__main__":
    main()
