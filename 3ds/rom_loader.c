#include <stdio.h>
#include "aos_memory.h"

#define AOS_ROM_FILESIZE 8388608 /* AoS 美版 ROM 大小 */

/* 从 SD 卡读取 ROM 到 gRom 缓冲区 */
int rom_load(void) {
    FILE *f = fopen("sdmc:/aos.gba", "rb");
    if (!f) return -1;
    size_t n = fread(gRom, 1, AOS_ROM_SIZE, f);
    fclose(f);
    return (n == AOS_ROM_FILESIZE) ? 0 : -1;
}
