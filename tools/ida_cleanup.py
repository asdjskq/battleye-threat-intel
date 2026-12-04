#!/usr/bin/env python3
"""
ida_cleanup.py — IDAPython Post-Lift Cleanup, Boundary Reconstruction & Hex-Rays Verification
Run via: idat.exe -A -S"ida_cleanup.py" BEDaisy_semantic.clean.sys
"""

import json
import os
import ida_auto
import ida_bytes
import ida_funcs
import ida_hexrays
import ida_name
import idc

PATCH_JSON = r"C:\Users\djsdss\Downloads\BattlEye\analysis\semantic_patches.json"
OUT_VERIFY = r"C:\Users\djsdss\Downloads\BattlEye\analysis\ida_cleanup_verify.txt"

ida_auto.auto_wait()

with open(PATCH_JSON, "r", encoding="utf-8") as f:
    report = json.load(f)

patched_funcs = set()
for p in report.get("patches", []):
    patch_va = int(p["patch_va"], 16)
    func_va = int(p["func_va"], 16)
    target_va = int(p["target_va"], 16)
    raw = bytes.fromhex(p["bytes_hex"])

    ida_bytes.del_items(patch_va, ida_bytes.DELIT_EXPAND, len(raw))
    ida_bytes.patch_bytes(patch_va, raw)
    idc.create_insn(patch_va)
    ida_bytes.set_cmt(patch_va, f"SSA+Z3+Keystone folded jmp -> {hex(target_va)} (DSE dead={p['dse_dead_stmts']})", 0)
    patched_funcs.add(func_va)

# Label VM entries & annotate exact context-slot -> architectural register aliases
for vm_va_hex, info in report.get("vm_context_maps", {}).items():
    vm_va = int(vm_va_hex, 16)
    ida_funcs.add_func(vm_va)
    ida_name.set_name(vm_va, f"BE_VM_Entry_{vm_va_hex}", ida_name.SN_FORCE)
    alias_summary = ", ".join(f"{k}={v}" for k, v in info["context_slots"].items())
    ida_bytes.set_cmt(vm_va, f"Frame={info['frame_alloc']} Slots: {alias_summary}", 1)

# Recreate function boundaries & run autoanalysis
for fva in sorted(patched_funcs):
    ida_funcs.del_func(fva)
    ida_bytes.del_items(fva, ida_bytes.DELIT_EXPAND, 0x250)
    ea = fva
    while ea < fva + 0x250:
        sz = idc.create_insn(ea)
        if sz <= 0:
            break
        if ida_bytes.get_byte(ea) == 0xE9: # Stop at our folded jmp rel32
            break
        ea += sz
    ida_funcs.add_func(fva)

ida_auto.auto_wait()

with open(OUT_VERIFY, "w", encoding="utf-8") as out:
    out.write("=== IDA 9.5 Semantic Cleanup Verification ===\n")
    out.write(f"Patched & reconstructed functions: {len(patched_funcs)}\n")
    out.write(f"VM context entries annotated: {len(report.get('vm_context_maps', {}))}\n\n")
    if ida_hexrays.init_hexrays_plugin():
        for fva in sorted(patched_funcs)[:5]:
            try:
                cfunc = ida_hexrays.decompile(fva)
                out.write(f"// === {ida_name.get_name(fva)} @ {hex(fva)} ===\n")
                out.write(str(cfunc) + "\n\n")
            except Exception as e:
                out.write(f"// === {hex(fva)} DECOMPILE ERROR: {e} ===\n\n")

idc.qexit(0)
