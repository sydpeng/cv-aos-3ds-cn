#ifndef AOS_MEMORY_H
#define AOS_MEMORY_H
#include <stdint.h>

#include "types.h"

/* GBA 内存区缓冲区大小（与 GBA 硬件一致） */
#define AOS_EWRAM_SIZE  (256 * 1024)
#define AOS_IWRAM_SIZE  (32 * 1024)
#define AOS_VRAM_SIZE   (96 * 1024)
#define AOS_PALRAM_SIZE (1024)
#define AOS_OAM_SIZE    (1024)
#define AOS_SRAM_SIZE   (32 * 1024)
#define AOS_REG_SIZE    (1024)            /* GBA I/O 寄存器区 0x04000000-0x040003FF */
#define AOS_ROM_SIZE    (8 * 1024 * 1024) /* 实际 AoS ROM 8MB */

enum { AOS_RODATA_START = 0x0E0334, AOS_RODATA_END = 0x4F0B14 };

extern u8 gEwram[AOS_EWRAM_SIZE];
extern u8 gIwram[AOS_IWRAM_SIZE];
extern u8 gVram[AOS_VRAM_SIZE];
extern u8 gPalram[AOS_PALRAM_SIZE];
extern u8 gOam[AOS_OAM_SIZE];
extern u8 gSram[AOS_SRAM_SIZE];
extern u8 gRegBase[AOS_REG_SIZE];
extern u8 gRom[AOS_ROM_SIZE];

/* ROM 内的指针表也可能位于未重映射的资源区。仅转换取出的地址。 */
static inline void *aos_rom_data_pointer(void *pointer) {
    uintptr_t address = (uintptr_t)pointer;
    if (address >= 0x08000000u && address < 0x08000000u + AOS_ROM_SIZE)
        return gRom + (address - 0x08000000u);
    return pointer;
}

#if defined(AOS_3DS) && !defined(AOS_PC)
void *aos_rom_payload(const void *pointer);
void aos_set_win1_lines(const s16 *lines);

/* 只有类型 0 的像素紧跟帧头。压缩资源和帧表在 +4 处保存已重映射的指针。 */
static inline void *aos_obj_frame_data(void *resource) {
    u8 *raw = aos_rom_payload(resource);
    return raw && raw[0] == 0 ? raw : resource;
}
#endif

#endif /* AOS_MEMORY_H */
