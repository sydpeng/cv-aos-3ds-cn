#include <stdio.h>
#include <string.h>
#include "aos_memory.h"

#define AOS_ROM_FILESIZE 8388608 /* AoS 美版 ROM 大小 */

/*
 * 从 SD 卡读取 ROM 到 gRom 缓冲区。
 *
 * 查找顺序（参考缩小帽：把 ROM 放在 .3dsx 同一级目录）：
 *   1. <可执行文件目录>/aos.gba   （argv[0] 所在目录，如 /3ds/cv_aos_3ds/aos.gba）
 *   2. sdmc:/aos.gba              （SD 卡根目录，兜底）
 */
int rom_load(const char *arg0) {
    FILE *f = NULL;
    char path[300];

    if (arg0 != NULL) {
        const char *slash = strrchr(arg0, '/');
        if (slash != NULL) {
            int dirlen = (int)(slash - arg0);
            if (dirlen > 0 && dirlen < (int)sizeof(path) - 16) {
                snprintf(path, sizeof(path), "%.*s/aos.gba", dirlen, arg0);
                f = fopen(path, "rb");
            }
        }
    }

    if (f == NULL)
        f = fopen("sdmc:/aos.gba", "rb");

    if (f == NULL)
        return -1;

    size_t n = fread(gRom, 1, AOS_ROM_SIZE, f);
    fclose(f);
    return (n == AOS_ROM_FILESIZE) ? 0 : -1;
}
