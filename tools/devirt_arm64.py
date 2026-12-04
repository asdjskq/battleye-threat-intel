import os, struct, pefile
from unicorn import *
from unicorn.arm64_const import *
from capstone import *

BASE_DIR = r"C:\Users\djsdss\Downloads\BattlEye"
IN_PATH = os.path.join(BASE_DIR, "arm64-unpacked.sys")
OUT_PATH = os.path.join(BASE_DIR, "arm64-devirted.sys")

ARM64_XREGS = [
    UC_ARM64_REG_X0, UC_ARM64_REG_X1, UC_ARM64_REG_X2, UC_ARM64_REG_X3,
    UC_ARM64_REG_X4, UC_ARM64_REG_X5, UC_ARM64_REG_X6, UC_ARM64_REG_X7,
    UC_ARM64_REG_X8, UC_ARM64_REG_X9, UC_ARM64_REG_X10, UC_ARM64_REG_X11,
    UC_ARM64_REG_X12, UC_ARM64_REG_X13, UC_ARM64_REG_X14, UC_ARM64_REG_X15,
    UC_ARM64_REG_X16, UC_ARM64_REG_X17, UC_ARM64_REG_X18, UC_ARM64_REG_X19,
    UC_ARM64_REG_X20, UC_ARM64_REG_X21, UC_ARM64_REG_X22, UC_ARM64_REG_X23,
    UC_ARM64_REG_X24, UC_ARM64_REG_X25, UC_ARM64_REG_X26, UC_ARM64_REG_X27,
    UC_ARM64_REG_X28, UC_ARM64_REG_X29, UC_ARM64_REG_X30,
]

def encode_arm64_b(src_va, dst_va):
    delta = dst_va - src_va
    if (delta & 3) != 0:
        return None
    imm26 = delta >> 2
    if -0x2000000 <= imm26 <= 0x1FFFFFF:
        return struct.pack("<I", 0x14000000 | (imm26 & 0x3FFFFFF))
    return None

def decode_arm64_b(word, pc):
    if (word & 0xFC000000) == 0x14000000:
        imm26 = word & 0x3FFFFFF
        if imm26 & 0x2000000:
            imm26 -= 0x4000000
        return pc + (imm26 << 2)
    return None

def main():
    pe = pefile.PE(IN_PATH, fast_load=True)
    ib = pe.OPTIONAL_HEADER.ImageBase
    with open(IN_PATH, "rb") as f:
        buf = bytearray(f.read())

    text_start = 0x1000
    text_end = 0x1000 + 0x456cb0

    # Pass 1: Fold b -> b chains
    b_folded = 0
    for rva in range(text_start, text_end, 4):
        w = struct.unpack_from("<I", buf, rva)[0]
        tgt = decode_arm64_b(w, ib + rva)
        if tgt is not None:
            cur = tgt
            visited = {ib + rva, cur}
            for _ in range(16):
                cur_rva = cur - ib
                if cur_rva < text_start or cur_rva + 4 > text_end:
                    break
                nw = struct.unpack_from("<I", buf, cur_rva)[0]
                ntgt = decode_arm64_b(nw, cur)
                if ntgt is None or ntgt in visited:
                    break
                visited.add(ntgt)
                cur = ntgt
            if cur != tgt:
                patch = encode_arm64_b(ib + rva, cur)
                if patch:
                    buf[rva:rva+4] = patch
                    b_folded += 1

    # Pass 2: Find all br xN (0xD61F0000 | (rn << 5)) in .text
    br_sites = []
    for rva in range(text_start, text_end, 4):
        w = struct.unpack_from("<I", buf, rva)[0]
        if (w & 0xFFFFFC1F) == 0xD61F0000:
            rn = (w >> 5) & 0x1F
            if rn <= 30:
                br_sites.append((ib + rva, rn))

    # Emulate window before each br xN in Unicorn ARM64 to see if target is deterministic
    uc = Uc(UC_ARCH_ARM64, UC_MODE_ARM)
    uc.mem_map(ib, (len(buf) + 0xFFF) & ~0xFFF, UC_PROT_ALL)
    uc.mem_write(ib, bytes(buf))
    stack_base = 0x000000007FF00000
    uc.mem_map(stack_base, 0x20000, UC_PROT_ALL)

    br_resolved = []
    br_folded = 0
    for va, rn in br_sites:
        # Try window sizes 32, 64, 128 instructions before va
        found_tgt = None
        for win in (64, 128, 32):
            start = max(ib + text_start, va - win * 4)
            targets = set()
            for seed in (0x0, 0x1122334455667788):
                uc.reg_write(UC_ARM64_REG_SP, stack_base + 0x10000)
                for rx in ARM64_XREGS:
                    uc.reg_write(rx, seed)
                try:
                    uc.emu_start(start, va, count=win + 10)
                    if uc.reg_read(UC_ARM64_REG_PC) == va:
                        targets.add(uc.reg_read(ARM64_XREGS[rn]))
                except UcError:
                    pass
            if len(targets) == 1:
                t = next(iter(targets))
                if ib + text_start <= t < ib + text_end and (t & 3) == 0:
                    found_tgt = t
                    break
        if found_tgt is not None:
            patch = encode_arm64_b(va, found_tgt)
            if patch:
                rva = va - ib
                buf[rva:rva+4] = patch
                br_folded += 1
                br_resolved.append((va, f"x{rn}", found_tgt))

    # Pass 3: Enumerate ARM64 VM stubs (mrs x0, nzcv = 0xd53b4200) and their (key1, key2, dispatcher)
    md = Cs(CS_ARCH_ARM64, CS_MODE_ARM)
    text = bytes(buf[text_start:text_end])
    vm_stubs = []
    off = 0
    while True:
        idx = text.find(b"\x00\x42\x3b\xd5", off)
        if idx == -1:
            break
        start = idx - 8
        if start >= 0 and start + 0x3C <= len(text):
            k1 = struct.unpack_from("<I", text, start + 0x2c)[0]
            k2 = struct.unpack_from("<I", text, start + 0x30)[0]
            bw = struct.unpack_from("<I", text, start + 0x38)[0]
            disp = decode_arm64_b(bw, ib + text_start + start + 0x38)
            vm_stubs.append((ib + text_start + start, k1, k2, disp))
        off = idx + 4

    with open(OUT_PATH, "wb") as f:
        f.write(buf)

    print(f"=== arm64-unpacked.sys -> arm64-devirted.sys ===")
    print(f"  b -> b chains folded: {b_folded}")
    print(f"  Total br xN in .text: {len(br_sites)}")
    print(f"  Deterministic br xN folded to direct b: {br_folded}")
    for va, reg, tgt in br_resolved[:15]:
        print(f"    {hex(va)}: br {reg} -> b {hex(tgt)}")
    print(f"  ARM64 VM stubs mapped: {len(vm_stubs)}")
    for va, k1, k2, disp in vm_stubs[:10]:
        print(f"    stub {hex(va)}: key1={hex(k1)} key2={hex(k2)} -> disp={hex(disp) if disp else None}")

if __name__ == "__main__":
    main()
