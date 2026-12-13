#ifndef GBA_MEMORY_H
#define GBA_MEMORY_H

#include "types.h"

#ifdef AOS_3DS
/* 原生 3DS 移植：GBA 内存区重定向到真实缓冲区（见 port/aos_memory.h） */
#include "aos_memory.h"
#define EWRAM_BASE  (void *)gEwram
#define IWRAM_BASE  (void *)gIwram
#define REG_BASE    (void *)gRegBase
#define PALRAM_BASE (void *)gPalram
#define PALRAM_OBJ  (void *)(gPalram + 0x200)
#define VRAM_BASE   (void *)gVram
#define VRAM_OBJ    (void *)(gVram + 0x10000)
#define OAM_BASE    (void *)gOam
#define ROM_BASE    (void *)gRom
#define SRAM_BASE   (void *)gSram
#define INTR_CHECK   (*(u16 *)(gIwram + 0x7FF8))
#define INTR_VECTOR  (*(void **)(gIwram + 0x7FFC))
#else
/* 原始 GBA 地址 */
#define EWRAM_BASE (void *)0x02000000
#define IWRAM_BASE (void *)0x03000000
#define REG_BASE (void *)0x04000000
#define PALRAM_BASE (void *)0x05000000
#define PALRAM_OBJ (void *)0x05000200
#define VRAM_BASE (void *)0x06000000
#define VRAM_OBJ (void *)0x06010000
#define OAM_BASE (void *)0x07000000
#define ROM_BASE (void *)0x08000000
#define SRAM_BASE (void *)0x0e000000
#define INTR_CHECK     (*(u16 *)0x03007FF8)
#define INTR_VECTOR    (*(void **)0x03007FFC)
#endif

#define EWRAM_SIZE (256 * 0x400)

#define IWRAM_SIZE (32 * 0x400)

#define PAL_ROW (16)
#define PAL_ROW_SIZE (PAL_ROW * 2)
#define COLORS_IN_PAL (16 * PAL_ROW)
#define PAL_SIZE (COLORS_IN_PAL * 2)
#define PALRAM_SIZE (PAL_SIZE * 2)

#define VRAM_SIZE (96 * 0x400)
#define VRAM_BG_SIZE (0x10000)
#define VRAM_OBJ_SIZE (0x8000)
#define BG_SCREEN_ADDR(n) (VRAM_BASE + (n) * 0x800) /* BG tilemap (screen) block n */
/* Integer forms for code that does address arithmetic on integers. */
#ifdef AOS_3DS
#define VRAM_ADDR ((uintptr_t)VRAM_BASE)
#define VRAM_OBJ_ADDR ((uintptr_t)VRAM_OBJ)
#else
#define VRAM_ADDR 0x06000000
#define VRAM_OBJ_ADDR 0x06010000
#endif
#define BG_SCREEN_ADDR_INT(n) (VRAM_ADDR + (n) * 0x800)

/* BG queue destinations are 16-bit byte offsets within background VRAM. */
static inline u16 BgVramOffset(const void *address)
{
    return (u16)((const u8 *)address - (const u8 *)VRAM_BASE);
}

static inline u16 BgVramAdvance(u16 offset, u32 step, u32 wrapMask)
{
    return (offset & ~wrapMask) | ((offset + step) & wrapMask);
}

#define OAM_SIZE 0x400

#define ROM_SIZE (32 * 0x100000)

#define SRAM_SIZE (32 * 0x400)

#endif /* GBA_MEMORY_H */
