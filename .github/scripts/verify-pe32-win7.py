#!/usr/bin/env python3
"""Verify that a Windows PE file is a 32-bit (x86) PE32 executable that targets
Windows 7 or earlier (as required for Amin's Windows 7 SP1 32-bit PC).

Checks (hard failures, exit code 1):
  * DOS header "MZ" and "PE\\0\\0" signature
  * COFF Machine == 0x014c (IMAGE_FILE_MACHINE_I386)
  * OptionalHeader Magic == 0x10b (PE32, 32-bit)
  * not a DLL (IMAGE_FILE_DLL clear) and IMAGE_FILE_32BIT_MACHINE set
  * MajorOperatingSystemVersion.MinorOperatingSystemVersion <= 6.1
  * MajorSubsystemVersion.MinorSubsystemVersion <= 6.1
  * Subsystem == 2 (Windows GUI)
  * no dependency on a VC++ redistributable / UCRT DLL (vcruntime*, msvcp1*,
    ucrtbase, api-ms-win-crt-*); the exe must be statically linked to the CRT

Also prints: file size, SHA-256, header fields and the imported DLL names.

Usage: python verify-pe32-win7.py <path-to-exe>
"""

import hashlib
import os
import struct
import sys

IMAGE_FILE_RELOCS_STRIPPED = 0x0001
IMAGE_FILE_EXECUTABLE_IMAGE = 0x0002
IMAGE_FILE_32BIT_MACHINE = 0x0100
IMAGE_FILE_DLL = 0x2000

SUBSYSTEMS = {1: "NATIVE", 2: "WINDOWS_GUI", 3: "WINDOWS_CUI"}


def u16(b, o):
    return struct.unpack_from("<H", b, o)[0]


def u32(b, o):
    return struct.unpack_from("<I", b, o)[0]


def rva_to_off(rva, sections):
    for vaddr, vsize, raw_ptr, raw_size in sections:
        span = max(vsize, raw_size)
        if vaddr <= rva < vaddr + span:
            return raw_ptr + (rva - vaddr)
    return None


def read_cstr(b, off):
    if off is None or off < 0 or off >= len(b):
        return None
    end = b.find(b"\x00", off)
    if end < 0:
        end = len(b)
    return b[off:end].decode("ascii", "replace")


def fmt_version(major, minor):
    return "{}.{}".format(major, minor)


def main(path):
    data = open(path, "rb").read()
    size = len(data)
    sha256 = hashlib.sha256(data).hexdigest()
    failures = []

    def check(cond, ok_msg, fail_msg):
        if cond:
            print("  [ OK ] " + ok_msg)
        else:
            print("  [FAIL] " + fail_msg)
            failures.append(fail_msg)

    print("PE32 x86 / Windows 7 verification")
    print("  File:   " + os.path.abspath(path))
    print("  Size:   {:,} bytes ({:.2f} MiB)".format(size, size / (1024.0 * 1024.0)))
    print("  SHA256: " + sha256)

    if size < 0x40 or data[:2] != b"MZ":
        print("  [FAIL] not a PE file (missing MZ header)")
        return 1
    e_lfanew = u32(data, 0x3C)
    if e_lfanew + 0x18 > size or data[e_lfanew:e_lfanew + 4] != b"PE\x00\x00":
        print("  [FAIL] missing PE signature at e_lfanew=0x{:x}".format(e_lfanew))
        return 1

    coff = e_lfanew + 4
    machine = u16(data, coff)
    num_sections = u16(data, coff + 2)
    size_opt = u16(data, coff + 16)
    characteristics = u16(data, coff + 18)
    opt = coff + 20
    if opt + size_opt > size or size_opt < 0x60:
        print("  [FAIL] truncated optional header")
        return 1

    magic = u16(data, opt)
    linker_major = data[opt + 2]
    linker_minor = data[opt + 3]
    entry_point = u32(data, opt + 16)
    image_base = u32(data, opt + 28)
    os_major, os_minor = u16(data, opt + 40), u16(data, opt + 42)
    img_major, img_minor = u16(data, opt + 44), u16(data, opt + 46)
    sub_major, sub_minor = u16(data, opt + 48), u16(data, opt + 50)
    size_of_image = u32(data, opt + 56)
    subsystem = u16(data, opt + 68)
    dll_chars = u16(data, opt + 70)
    num_rva = u32(data, opt + 92)

    print("  e_lfanew:               0x{:x}".format(e_lfanew))
    print("  COFF.Machine:           0x{:04x}".format(machine))
    print("  OptionalHeader.Magic:   0x{:03x}".format(magic))
    print("  COFF.Characteristics:   0x{:04x}".format(characteristics))
    print("  Linker version:         {}.{}".format(linker_major, linker_minor))
    print("  ImageBase:              0x{:x}".format(image_base))
    print("  AddressOfEntryPoint:    0x{:x}".format(entry_point))
    print("  MajorOSVersion:         {}".format(fmt_version(os_major, os_minor)))
    print("  MajorImageVersion:      {}".format(fmt_version(img_major, img_minor)))
    print("  MajorSubsystemVersion:  {}".format(fmt_version(sub_major, sub_minor)))
    print("  Subsystem:              {} ({})".format(subsystem, SUBSYSTEMS.get(subsystem, "?")))
    print("  DllCharacteristics:     0x{:04x}".format(dll_chars))
    print("  SizeOfImage:            0x{:x}".format(size_of_image))
    print("  Sections:               {}".format(num_sections))

    sections = []
    sec_off = opt + size_opt
    for i in range(num_sections):
        o = sec_off + i * 40
        if o + 40 > size:
            break
        name = data[o:o + 8].rstrip(b"\x00").decode("ascii", "replace")
        vsize = u32(data, o + 8)
        vaddr = u32(data, o + 12)
        raw_size = u32(data, o + 16)
        raw_ptr = u32(data, o + 20)
        sections.append((vaddr, vsize, raw_ptr, raw_size))
        print("    section {:10s} VA=0x{:08x} VSize=0x{:08x} RawPtr=0x{:08x} RawSize=0x{:08x}".format(
            name, vaddr, vsize, raw_ptr, raw_size))

    # Data directories: index 1 = Import Table, 13 = Delay Import Descriptor
    imports, delay_imports = [], []
    if num_rva > 1 and opt + 96 + 16 <= size:
        imp_rva, _imp_size = u32(data, opt + 96 + 8), u32(data, opt + 96 + 12)
        if imp_rva:
            off = rva_to_off(imp_rva, sections)
            while off is not None and off + 20 <= size:
                oft, ts, fwd, name_rva, ft = struct.unpack_from("<5I", data, off)
                if oft == 0 and name_rva == 0 and ft == 0:
                    break
                name = read_cstr(data, rva_to_off(name_rva, sections))
                if name:
                    imports.append(name)
                off += 20
    if num_rva > 13 and opt + 96 + 13 * 8 + 8 <= size:
        d_rva, _d_size = u32(data, opt + 96 + 13 * 8), u32(data, opt + 96 + 13 * 8 + 4)
        if d_rva:
            off = rva_to_off(d_rva, sections)
            while off is not None and off + 32 <= size:
                attrs, name_rva = u32(data, off), u32(data, off + 4)
                if attrs == 0 and name_rva == 0:
                    break
                if attrs & 1:
                    name = read_cstr(data, rva_to_off(name_rva, sections))
                else:
                    name = read_cstr(data, rva_to_off(name_rva - image_base, sections))
                if name:
                    delay_imports.append(name)
                off += 32

    print("  Imports:       " + (", ".join(sorted(set(imports))) or "(none)"))
    print("  Delay imports: " + (", ".join(sorted(set(delay_imports))) or "(none)"))

    print("Checks:")
    check(machine == 0x014C, "Machine == 0x014c (IMAGE_FILE_MACHINE_I386)",
          "Machine is 0x{:04x}, expected 0x014c (x86)".format(machine))
    check(magic == 0x10B, "OptionalHeader.Magic == 0x10b (PE32)",
          "OptionalHeader.Magic is 0x{:x}, expected 0x10b (PE32)".format(magic))
    check((characteristics & IMAGE_FILE_32BIT_MACHINE) != 0,
          "IMAGE_FILE_32BIT_MACHINE set",
          "IMAGE_FILE_32BIT_MACHINE is not set")
    check((characteristics & IMAGE_FILE_EXECUTABLE_IMAGE) != 0,
          "IMAGE_FILE_EXECUTABLE_IMAGE set",
          "IMAGE_FILE_EXECUTABLE_IMAGE is not set")
    check((characteristics & IMAGE_FILE_DLL) == 0,
          "not a DLL (IMAGE_FILE_DLL clear)",
          "file is a DLL (IMAGE_FILE_DLL set)")
    check((os_major, os_minor) <= (6, 1),
          "MajorOperatingSystemVersion {} <= 6.1".format(fmt_version(os_major, os_minor)),
          "MajorOperatingSystemVersion {} > 6.1 (not Windows 7 compatible)".format(
              fmt_version(os_major, os_minor)))
    check((sub_major, sub_minor) <= (6, 1),
          "MajorSubsystemVersion {} <= 6.1".format(fmt_version(sub_major, sub_minor)),
          "MajorSubsystemVersion {} > 6.1 (not Windows 7 compatible)".format(
              fmt_version(sub_major, sub_minor)))
    check(subsystem == 2, "Subsystem == 2 (WINDOWS_GUI)",
          "Subsystem is {}, expected 2 (WINDOWS_GUI)".format(subsystem))

    bad = []
    for name in imports + delay_imports:
        low = name.lower()
        if low.startswith("vcruntime") or low.startswith("msvcp1") or low == "ucrtbase.dll" \
                or low.startswith("api-ms-win-crt"):
            bad.append(name)
    check(not bad,
          "no dynamic CRT / VC++ redistributable dependency",
          "imports a dynamic CRT DLL: " + ", ".join(sorted(set(bad))))

    print("")
    if failures:
        print("RESULT: FAIL ({} check(s) failed)".format(len(failures)))
        for f in failures:
            print("  - " + f)
        return 1
    print("RESULT: PASS - PE32 x86 (i386) executable, Windows 7 compatible headers")
    print("  Size:   {:,} bytes ({:.2f} MiB)".format(size, size / (1024.0 * 1024.0)))
    print("  SHA256: " + sha256)
    return 0


if __name__ == "__main__":
    if len(sys.argv) != 2:
        print("usage: python verify-pe32-win7.py <exe>", file=sys.stderr)
        sys.exit(2)
    sys.exit(main(sys.argv[1]))
