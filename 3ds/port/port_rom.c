#include "types.h"
#include "aos_memory.h"
#include <stdint.h>
#include <string.h>

#ifdef AOS_PC
#include <stdio.h>

#define ROM_LO 0x08000000ULL
#define ROM_HI 0x08800000ULL /* AoS ROM 实际 8MB，上界用 8MB 而非 16MB，避免误伤 8~16MB 的非指针数据 */

/*
 * 运行时指针重映射：把 .data/.rodata 里的原始 GBA ROM 数据指针 (0x08xxxxxx, bit0=0)
 * 改写成 gRom + 偏移。
 * .data/.const 段紧挨在 gRom(__common) 前面（约 194KB），从 gRom 往前扫 512KB 覆盖它们。
 */
void remap_rom_pointers(void) {
    u32 n = 0;
    /* 1. 重映射 .data/.rodata 里的数据指针 */
    for (uintptr_t p = (uintptr_t)gRom - 0x80000; p < (uintptr_t)gRom; p += 4) {
        u32 v = *(u32 *)p;
        if (v >= ROM_LO && v < ROM_HI && !(v & 1)) {
            *(u32 *)p = (u32)((uintptr_t)gRom + (v - ROM_LO));
            n++;
        }
    }
    /* 2. 重映射 gRom 数据里的指针（ROM 内部 0x08xxxxxx 指针 → gRom + 偏移） */
    u32 m = 0;
    for (uintptr_t p = (uintptr_t)gRom; p < (uintptr_t)gRom + AOS_ROM_SIZE; p += 4) {
        u32 v = *(u32 *)p;
        if (v >= ROM_LO && v < ROM_HI && !(v & 1)) {
            *(u32 *)p = (u32)((uintptr_t)gRom + (v - ROM_LO));
            m++;
        }
    }
    printf("重映射数据指针 %u 个（段）+ %u 个（ROM）\n", n, m);
}
#else
/*
 * 3DS 运行时：只重映射 gRom 的 .rodata 区域（数据表，含 0x08xxxxxx 指针）。
 * .data 区域（0x4F0B14 起）是图形压缩数据，含大量假阳性，绝不能重映射。
 * .rodata 范围来自参考反编译的段布局（0x080e0334 - 0x084f0b14）。
 */
enum { RODATA_START = AOS_RODATA_START, RODATA_END = AOS_RODATA_END };
static _Alignas(4) u8 rawRodata[RODATA_END - RODATA_START];

/* Packed tile and sprite records may have the same bit pattern as a ROM pointer. */
void *aos_rom_payload(const void *pointer) {
    uintptr_t offset = (uintptr_t)pointer - (uintptr_t)(gRom + RODATA_START);
    if (offset < sizeof(rawRodata)) return rawRodata + offset;
    return (void *)pointer;
}

static void remap_data_range(u32 start, u32 end) {
    for (u32 p = start; p < end; p += 4) {
        u32 v = *(u32 *)(gRom + p);
        if (v >= 0x08000000 && v < 0x08800000 && !(v & 1))
            *(u32 *)(gRom + p) = (u32)(uintptr_t)aos_rom_data_pointer((void *)(uintptr_t)v);
    }
}

void remap_rom_pointers(void) {
    memcpy(rawRodata, gRom + RODATA_START, sizeof(rawRodata));
    remap_data_range(RODATA_START, RODATA_END);
    /* Adjacent pointer tables: weapon graphics (47), sheets (47), attack poses (5). */
    remap_data_range(0x4F10C0, 0x4F124C);
    /* sParticleAnimEntries[4..8] 每项 8 字节，仅后 4 字节是动画指针。
     * 不扫描前面的内嵌帧数据，避免把普通帧误改成地址。 */
    for (u32 p = 0x5251CC; p <= 0x5251EC; p += 8)
        remap_data_range(p, p + 4);
    remap_data_range(0x5251F4, 0x5251F8); /* sPlayerFlashInfo */
    remap_data_range(0x525498, 0x5254A0); /* sParticleTemplateLists */
    /* sPauseMenuBgMaps 的 8 个元数据指针，紧随其后的是 GBA Thumb 函数表。 */
    remap_data_range(0x5254A0, 0x5254C0);
    /* sMenuCursorPalette 指向菜单 OBJ 的调色板资源，包含手指和页面标题。 */
    remap_data_range(0x5254FC, 0x525500);
    /* 只转换指针表，表间的关节坐标、角度和动画帧保留原值。 */
    remap_data_range(0x5265F8, 0x526608); /* sLegionWalkingCorpsePoints */
    /* Chaos 结局：两组粒子帧、对应的帧表指针和六步渐变。只转换指针字段。 */
    for (u32 i = 0; i < 6; ++i) {
        u32 offset = i * 8;
        remap_data_range(0x526848 + offset, 0x52684C + offset);
        remap_data_range(0x526878 + offset, 0x52687C + offset);
        remap_data_range(0x526924 + offset, 0x526928 + offset);
    }
    remap_data_range(0x5268AC, 0x5268B0);
    remap_data_range(0x5268B4, 0x5268B8);
    /* 对话表跳过首字计数。9 组窗口资源各含图块、调色板和背景元数据指针。 */
    remap_data_range(0x5269E0, 0x5269FC); /* sConversationTextTable.lists */
    remap_data_range(0x526C78, 0x526CE4); /* sTextWindowGfx */
    remap_data_range(0x527048, 0x5270CC); /* sGolemPartPoses */
    remap_data_range(0x527354, 0x5273D8); /* sGolemPartAngles */
    remap_data_range(0x52778C, 0x52781C); /* sGreatArmorPartPoses */
    remap_data_range(0x527B7C, 0x527C0C); /* sGreatArmorPartAngles */
    remap_data_range(0x527C1C, 0x527C30); /* sDevilPartPoses */
    remap_data_range(0x527CD0, 0x527CE4); /* sDevilPartAngles */
    remap_data_range(0x527FD8, 0x52804C); /* sCreakingSkullPartPoses */
    remap_data_range(0x5280B0, 0x528124); /* sCreakingSkullPartAngles */
    remap_data_range(0x528148, 0x528168); /* sStolasPartPoses */
    remap_data_range(0x5281A8, 0x5281C8); /* sStolasPartAngles */
    remap_data_range(0x52844C, 0x5284A4); /* sBigGolemPartPoses */
    remap_data_range(0x52858C, 0x528604); /* sBigGolemPartAngles */
    /* Skull Archer 三种射击模式指向 ROM 中的帧号和高度序列。 */
    remap_data_range(0x528614, 0x528620);
    remap_data_range(0x5286C8, 0x5286DC); /* sMinotaurAxeFrames */
    /* Skull Millione、Cagnazzo、Lubicant：每个 0x14 字节记录仅首字为精灵表指针。 */
    for (u32 i = 0; i < 3; ++i) {
        u32 sheet = 0x52883C + i * 0x14;
        remap_data_range(sheet, sheet + 4);
    }
}
#endif
