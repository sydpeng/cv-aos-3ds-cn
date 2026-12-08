#!/usr/bin/env python3
"""gen_pc_sections.py — 从 PC 二进制提取 .data/.const 段地址，生成头文件供 remap 使用。"""
import subprocess, sys, re

BIN = sys.argv[1] if len(sys.argv) > 1 else 'cv_aos_pc'
OUT = sys.argv[2] if len(sys.argv) > 2 else 'port/pc_sections.h'

out = subprocess.run(['/opt/homebrew/opt/llvm/bin/llvm-objdump', '--section-headers', BIN],
                     capture_output=True, text=True).stdout

sections = {}
for line in out.splitlines():
    m = re.match(r'\s*\d+\s+(\S+)\s+([0-9a-fA-F]+)\s+([0-9a-fA-F]+)', line)
    if m:
        name = m.group(1)
        size = int(m.group(2), 16)   # 第2列是 size
        addr = int(m.group(3), 16)   # 第3列是 address
        sections.setdefault(name, []).append((addr, size))

# 取 __data 段（第一个）和所有 __const 段，计算最小起始和最大结束
data = sections.get('__data', [])
const = sections.get('__const', [])
all_sec = data + const
if not all_sec:
    print('未找到 __data/__const 段！', file=sys.stderr)
    sys.exit(1)

start = min(a for a, s in all_sec)
end = max(a + s for a, s in all_sec)

with open(OUT, 'w') as f:
    f.write(f'/* 自动生成：{BIN} 的 .data/.const 段地址 */\n')
    f.write(f'#define PC_SCAN_START 0x{start:X}ULL\n')
    f.write(f'#define PC_SCAN_END   0x{end:X}ULL\n')
print(f'生成 {OUT}: 0x{start:X} ~ 0x{end:X}')
