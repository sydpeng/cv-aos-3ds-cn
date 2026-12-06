#include "aos_memory.h"

/* GBA 内存区缓冲区定义。ROM 内容在运行时由 ROM 加载器填充。 */
u8 gEwram[AOS_EWRAM_SIZE];
u8 gIwram[AOS_IWRAM_SIZE];
u8 gVram[AOS_VRAM_SIZE];
u8 gPalram[AOS_PALRAM_SIZE];
u8 gOam[AOS_OAM_SIZE];
u8 gSram[AOS_SRAM_SIZE];
u8 gRegBase[AOS_REG_SIZE];
u8 gRom[AOS_ROM_SIZE];
