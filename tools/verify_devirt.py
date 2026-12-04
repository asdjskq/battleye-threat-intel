import os, struct, pefile
from capstone import *

BASE_DIR = r"C:\Users\djsdss\Downloads\BattlEye"

def verify_pair(unpacked, devirted, arch):
    p1 = os.path.join(BASE_DIR, unpacked)
    p2 = os.path.join(BASE_DIR, devirted)
    pe1 = pefile.PE(p1, fast_load=True)
    pe2 = pefile.PE(p2, fast_load=True)
    with open(p1, "rb") as f: b1 = f.read()
    with open(p2, "rb") as f: b2 = f.read()
    assert len(b1) == len(b2), f"Size mismatch {unpacked} vs {devirted}"
    ib = pe2.OPTIONAL_HEADER.ImageBase

    diffs = []
    i = 0
    while i < len(b1):
        if b1[i] != b2[i]:
            start = i
            while i < len(b1) and b1[i] != b2[i]:
                i += 1
            diffs.append((start, i - start))
        else:
            i += 1

    md = Cs(CS_ARCH_X86, CS_MODE_64) if arch == "x64" else Cs(CS_ARCH_ARM64, CS_MODE_ARM)
    print(f"=== Verify {unpacked} -> {devirted} ({len(diffs)} patched sites) ===")
    ok = 0
    for off, sz in diffs:
        va = ib + off
        # For x64, align to instruction start if needed; for ARM64 align to 4 bytes
        if arch == "arm64":
            aligned = off & ~3
            ins = next(md.disasm(b2[aligned:aligned+4], ib + aligned), None)
            if ins and ins.mnemonic == "b":
                ok += 1
            else:
                print(f"  [WARN] ARM64 patch @ {hex(ib+aligned)}: {ins}")
        else:
            # Check if patched bytes start with E9 (jmp rel32) or 90 (nop)
            if b2[off] == 0xE9:
                ins = next(md.disasm(b2[off:off+5], va), None)
                if ins and ins.mnemonic == "jmp":
                    ok += 1
                    continue
            # Also check if E9 started 1-4 bytes earlier (when first byte matched)
            found_e9 = False
            for back in range(1, 5):
                if off - back >= 0 and b2[off - back] == 0xE9:
                    ins = next(md.disasm(b2[off-back:off-back+5], va - back), None)
                    if ins and ins.mnemonic == "jmp":
                        ok += 1
                        found_e9 = True
                        break
            if not found_e9:
                print(f"  [WARN] x64 patch @ {hex(va)} ({sz}B): {b2[off:off+sz].hex()}")
    print(f"  Verified clean branch/jmp patches: {ok}/{len(diffs)}")

if __name__ == "__main__":
    verify_pair("amd64-unpacked.sys", "amd64-devirted.sys", "x64")
    verify_pair("service-unpacked.exe", "service-devirted.exe", "x64")
    verify_pair("arm64-unpacked.sys", "arm64-devirted.sys", "arm64")
