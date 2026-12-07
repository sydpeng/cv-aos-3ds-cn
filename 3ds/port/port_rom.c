#include "types.h"
#include "aos_memory.h"

/*
 * 启动时把「已编译段」(.rodata + .data) 里的原始 GBA ROM 指针
 * (0x08000000..0x08800000) 统一重映射为 gRom 缓冲内的原生指针。
 *
 * 这是 Project Picori Port_ResolveRomData 的运行时等价版：一次性修好所有
 * 编译进 C 数据表里的嵌入指针，避免逐处改源码。
 *
 * 注意：不触碰 .text（代码）和 gRom 本身（内含 ROM 代码，盲目改写会损坏）。
 * 地址硬编码（homebrew .3dsx 固定加载基址 0x00100000，见 readelf -S）。
 */
/* .data 段（可写）起点 0x00214000，终点 __bss_start__ = 0x0022cc08（readelf -S 实测） */
#define AOS_DATA_START 0x00214000u
#define AOS_BSS_START  0x0022cc08u

void remap_rom_pointers(void) {
    u32 romBase = (u32)gRom;
    u32 *p = (u32 *)AOS_DATA_START;
    u32 *end = (u32 *)AOS_BSS_START;

    for (; p < end; p++) {
        u32 v = *p;
        /* 只重映射数据指针(4字节对齐)。奇数地址(bit0=1)是 THUMB 函数指针，
         * 应指向原生函数，绝不能改成 gRom 偏移，否则调用会跳进 ROM 数据。 */
        if ((v & 1) == 0 && v >= 0x08000000u && v < 0x08000000u + AOS_ROM_SIZE) {
            *p = romBase + (v - 0x08000000u);
        }
    }
}
