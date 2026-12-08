#!/usr/bin/env python3
"""
patch_rom_pointers.py — 构建期 patch：把 .data/.rodata 里的原始 GBA ROM 指针
(0x08xxxxxx) 直接改写成原生地址，绕开「运行时写只读 .rodata」的问题。

原理同 remap_rom_pointers()，但发生在链接后、3dsxtool 之前：
  - 函数指针（bit0=1）：查函数映射表 → 原生 ARM 函数（bit0=0）
  - 数据指针（bit0=0）：改成 gRom + 偏移

用法：
  python3 patch_rom_pointers.py <our_elf> <decomp_elf>
"""
import subprocess
import sys
import os
from collections import OrderedDict

NM = '/opt/devkitpro/devkitARM/bin/arm-none-eabi-nm'
OBJCOPY = '/opt/devkitpro/devkitARM/bin/arm-none-eabi-objcopy'
ROM_LO = 0x08000000
ROM_SIZE = 0x800000


def run(cmd):
    return subprocess.run(cmd, shell=True, capture_output=True, text=True).stdout


def parse_nm(elf):
    funcs = OrderedDict()  # addr -> name (T/t)
    for line in run(f'{NM} -n {elf}').splitlines():
        p = line.split()
        if len(p) >= 3 and p[1] in ('T', 't'):
            funcs[int(p[0], 16)] = p[2]
    return funcs


def find_enclosing(funcs, addr):
    best = None
    for start, name in funcs.items():
        if start <= addr and (best is None or start > best[0]):
            best = (start, name)
    return best


def read_section(elf, section):
    tmp = f'/tmp/aos_patch_{section}.bin'
    run(f'{OBJCOPY} -O binary --only-section={section} {elf} {tmp}')
    if not os.path.exists(tmp):
        return b''
    return open(tmp, 'rb').read()


def write_section(elf, section, data):
    tmp = f'/tmp/aos_patch_{section}.bin'
    open(tmp, 'wb').write(data)
    run(f'{OBJCOPY} --update-section {section}={tmp} {elf}')


def main():
    our_elf, decomp_elf = sys.argv[1], sys.argv[2]

    decomp_funcs = parse_nm(decomp_elf)          # ROM addr -> name
    our_funcs = parse_nm(our_elf)                # native addr -> name
    # name -> native addr
    native_by_name = {name: addr for addr, name in our_funcs.items()}
    # gRom 基址
    grom = 0
    for line in run(f'{NM} {our_elf}').splitlines():
        p = line.split()
        if len(p) >= 3 and p[1] in ('B', 'b') and p[2] == 'gRom':
            grom = int(p[0], 16)

    total_func = 0
    total_data = 0
    for sec in ('.data', '.rodata'):
        data = bytearray(read_section(our_elf, sec))
        if not data:
            continue
        changed = False
        for i in range(0, len(data) - 3, 4):
            val = int.from_bytes(data[i:i+4], 'little')
            if not (ROM_LO <= val < ROM_LO + ROM_SIZE):
                continue
            if val & 1:
                # 函数指针：清 bit0 → 找所属函数 → 原生函数
                enc = find_enclosing(decomp_funcs, val & ~1)
                if enc and enc[1] in native_by_name:
                    native = native_by_name[enc[1]]
                    data[i:i+4] = native.to_bytes(4, 'little')
                    total_func += 1
                    changed = True
            else:
                # 数据指针 → gRom + 偏移
                data[i:i+4] = (grom + (val - ROM_LO)).to_bytes(4, 'little')
                total_data += 1
                changed = True
        if changed:
            write_section(our_elf, sec, bytes(data))

    print(f'patch 完成：函数指针 {total_func} 个，数据指针 {total_data} 个')


if __name__ == '__main__':
    main()
