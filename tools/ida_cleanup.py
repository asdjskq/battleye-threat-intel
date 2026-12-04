#!/usr/bin/env python3
"""
ida_cleanup.py — IDAPython Post-Lift Cleanup, Boundary Reconstruction, Tail Attachment,
Stack-Delta Normalization & Iterative Hex-Rays Verification.

Run via: idat.exe -A -S"ida_cleanup.py" BEDaisy_semantic.clean.sys
"""

import json
import os
import re
import ida_auto
import ida_bytes
import ida_frame
import ida_funcs
import ida_hexrays
import ida_name
import ida_segment
import ida_ua
import idc

PATCH_JSON = r"C:\Users\djsdss\Downloads\BattlEye\analysis\semantic_patches.json"
OUT_VERIFY = r"C:\Users\djsdss\Downloads\BattlEye\analysis\ida_cleanup_verify.txt"

TARGET_PRIORITY_VAS = [0x14002e280, 0x1400381ef, 0x1400384a3]
JUMPOUT_RE = re.compile(r"JUMPOUT\((0x[0-9a-fA-F]+)")


def follow_and_create_cfg(start_va, max_blocks=256):
    """
    Follow every 0xE9 / 0xEB / jcc target via BFS from start_va (never stopping at 0xE9).
    Returns (visited_blocks: list[(blk_start, blk_end)], jmp_targets: set[int]).
    """
    visited_starts = set()
    queue = [start_va]
    blocks = []
    jmp_targets = set()

    seg = ida_segment.getseg(start_va)
    seg_start = seg.start_ea if seg else start_va - 0x10000
    seg_end = seg.end_ea if seg else start_va + 0x100000

    while queue and len(blocks) < max_blocks:
        ea = queue.pop(0)
        if ea in visited_starts or ea < seg_start or ea >= seg_end:
            continue
        visited_starts.add(ea)
        blk_start = ea
        cur = ea
        steps = 0
        while steps < 500 and cur < seg_end:
            steps += 1
            if not ida_bytes.is_code(ida_bytes.get_flags(cur)):
                ida_bytes.del_items(cur, ida_bytes.DELIT_SIMPLE, 16)
            sz = idc.create_insn(cur)
            if sz <= 0:
                break
            mnem = idc.print_insn_mnem(cur)
            if mnem == "jmp":
                op_type = idc.get_operand_type(cur, 0)
                if op_type in (idc.o_near, idc.o_far):
                    tgt = idc.get_operand_value(cur, 0)
                    jmp_targets.add(tgt)
                    if seg_start <= tgt < seg_end:
                        queue.append(tgt)
                cur += sz
                break
            elif mnem.startswith("j"):
                op_type = idc.get_operand_type(cur, 0)
                if op_type in (idc.o_near, idc.o_far):
                    tgt = idc.get_operand_value(cur, 0)
                    jmp_targets.add(tgt)
                    if seg_start <= tgt < seg_end:
                        queue.append(tgt)
                cur += sz
                if seg_start <= cur < seg_end:
                    queue.append(cur)
                break
            elif mnem in ("ret", "retn", "int"):
                cur += sz
                break
            cur += sz
        if cur > blk_start:
            blocks.append((blk_start, cur))
    return blocks, jmp_targets


def normalize_stack_deltas(fva, blocks):
    """Normalize stack deltas across VM prologues and epilogues."""
    pfn = ida_funcs.get_func(fva)
    if not pfn:
        return
    sp_delta = 0
    for blk_start, blk_end in blocks:
        ea = blk_start
        while ea < blk_end:
            sz = idc.get_item_size(ea)
            if sz <= 0:
                break
            mnem = idc.print_insn_mnem(ea)
            op0 = idc.print_operand(ea, 0)
            op1 = idc.print_operand(ea, 1)
            new_delta = sp_delta
            if mnem == "push":
                new_delta -= 8
            elif mnem == "pop":
                new_delta += 8
            elif mnem == "lea" and op0 == "rsp" and "rsp" in op1:
                m = re.search(r"([+-])\s*([0-9a-fA-F]+)h?", op1)
                if m:
                    val = int(m.group(2), 16) if op1.endswith("h") or "0x" in op1 or any(c in "abcdefABCDEF" for c in m.group(2)) else int(m.group(2), 16)
                    new_delta = sp_delta - val if m.group(1) == "-" else sp_delta + val
            elif mnem == "sub" and op0 == "rsp":
                val = idc.get_operand_value(ea, 1)
                if 0 < val < 0x10000:
                    new_delta -= val
            elif mnem == "add" and op0 == "rsp":
                val = idc.get_operand_value(ea, 1)
                if 0 < val < 0x10000:
                    new_delta += val

            if new_delta != sp_delta:
                sp_delta = new_delta
                try:
                    ida_frame.add_user_stkpnt(ea + sz, sp_delta)
                except Exception:
                    pass
            ea += sz


def reconstruct_function(fva):
    blocks, jmp_targets = follow_and_create_cfg(fva)
    ida_funcs.del_func(fva)
    ida_funcs.add_func(fva)
    pfn = ida_funcs.get_func(fva)
    if pfn:
        for blk_start, blk_end in blocks:
            if not ida_funcs.func_contains(pfn, blk_start):
                if ida_funcs.get_func(blk_start) is None:
                    if not ida_funcs.append_func_tail(pfn, blk_start, blk_end):
                        ida_funcs.add_func(blk_start, blk_end)
        normalize_stack_deltas(fva, blocks)
        ida_funcs.reanalyze_function(pfn)
    return blocks, jmp_targets


def main():
    ida_auto.auto_wait()

    with open(PATCH_JSON, "r", encoding="utf-8") as f:
        report = json.load(f)

    patched_funcs = set(TARGET_PRIORITY_VAS)
    for p in report.get("patches", []):
        patch_va = int(p["patch_va"], 16)
        func_va = int(p["func_va"], 16)
        target_va = int(p["target_va"], 16)
        raw = bytes.fromhex(p["bytes_hex"])

        ida_bytes.del_items(patch_va, ida_bytes.DELIT_EXPAND, len(raw))
        ida_bytes.patch_bytes(patch_va, raw)
        idc.create_insn(patch_va)
        ida_bytes.set_cmt(patch_va, f"SSA+Z3+Keystone folded -> {hex(target_va)} ({p.get('kind', '')})", 0)
        patched_funcs.add(func_va)

    # Label VM entries & annotate exact context-slot -> architectural register aliases
    for vm_va_hex, info in report.get("vm_context_maps", {}).items():
        vm_va = int(vm_va_hex, 16)
        ida_funcs.add_func(vm_va)
        ida_name.set_name(vm_va, f"BE_VM_Entry_{vm_va_hex}", ida_name.SN_FORCE)
        alias_summary = ", ".join(f"{k}={v}" for k, v in info["context_slots"].items())
        ida_bytes.set_cmt(vm_va, f"Frame={info['frame_alloc']} Slots: {alias_summary}", 1)

    # Reconstruct priority targets + ALL patched functions in .text & VM entries
    recon_targets = sorted(patched_funcs)
    for fva in recon_targets:
        reconstruct_function(fva)

    ida_auto.auto_wait()

    # Iterative Hex-Rays verification & JUMPOUT/None repair loop across ALL patched functions
    verify_list = list(TARGET_PRIORITY_VAS) + [f for f in recon_targets if f not in TARGET_PRIORITY_VAS]
    hx_ok = ida_hexrays.init_hexrays_plugin()
    verify_results = {}
    if hx_ok:
        for fva in verify_list:
            cfunc = None
            for attempt in range(3):
                try:
                    cfunc = ida_hexrays.decompile(fva)
                except Exception:
                    cfunc = None
                if cfunc is not None:
                    code_str = str(cfunc)
                    m_jo = JUMPOUT_RE.findall(code_str)
                    if not m_jo:
                        verify_results[fva] = (code_str, None)
                        break
                    pfn = ida_funcs.get_func(fva)
                    for jo_hex in m_jo:
                        jo_va = int(jo_hex, 16)
                        blocks, _ = follow_and_create_cfg(jo_va, max_blocks=32)
                        if pfn:
                            for bs, be in blocks:
                                if not ida_funcs.func_contains(pfn, bs):
                                    if ida_funcs.get_func(bs) is not None:
                                        ida_funcs.del_func(bs)
                                    ida_funcs.append_func_tail(pfn, bs, be)
                    if pfn:
                        ida_funcs.reanalyze_function(pfn)
                    ida_auto.auto_wait()
                    verify_results[fva] = (code_str, None)
                else:
                    reconstruct_function(fva)
                    ida_auto.auto_wait()
                    verify_results[fva] = (None, "Decompile returned None")

    jumpout_count = 0
    none_count = 0
    with open(OUT_VERIFY, "w", encoding="utf-8") as out:
        out.write("=== IDA 9.5 Semantic Cleanup Verification ===\n")
        out.write(f"Total patched functions in report: {len(patched_funcs)}\n")
        out.write(f"Reconstructed & verified functions: {len(verify_list)}\n")
        out.write(f"VM context entries annotated: {len(report.get('vm_context_maps', {}))}\n\n")
        for idx_v, fva in enumerate(verify_list):
            code_str, err = verify_results.get(fva, (None, "Not decompiled"))
            fname = ida_name.get_name(fva) or hex(fva)
            if code_str is None:
                none_count += 1
                out.write(f"// === {fname} @ {hex(fva)} ===\nNone ({err})\n\n")
            else:
                if "JUMPOUT(" in code_str:
                    jumpout_count += 1
                # Write full C for priority targets + first 25 + any failures, summary line for rest
                if fva in TARGET_PRIORITY_VAS or idx_v < 25 or "JUMPOUT(" in code_str:
                    out.write(f"// === {fname} @ {hex(fva)} ===\n{code_str}\n\n")
        out.write(f"=== SUMMARY: verified={len(verify_results)}, JUMPOUT={jumpout_count}, None={none_count} ===\n")

    idc.qexit(0)


if __name__ == "__main__":
    main()
