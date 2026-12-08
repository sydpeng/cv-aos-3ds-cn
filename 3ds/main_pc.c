#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <signal.h>
#include <execinfo.h>
#include <unistd.h>
#include "aos_memory.h"

/* 崩溃时打印回溯 */
static void segv_handler(int sig) {
    void *buf[30];
    int n = backtrace(buf, 30);
    fprintf(stderr, "\n=== SIGSEGV 回溯 ===\n");
    backtrace_symbols_fd(buf, n, 2);
    _exit(1);
}

/* 游戏入口（src/main.c），由 decomp 提供 */
extern void AgbMain(void);
extern u32 *ppu_get_framebuffer(void);
extern void remap_rom_pointers(void);

/* PC 版 ROM 加载：读入 gRom，并 mmap 到 0x08000000 让 ROM 数据指针直接可用 */
int rom_load(const char *arg0) {
    FILE *f = fopen("aos.gba", "rb");
    if (!f) {
        return -1;
    }
    size_t n = fread(gRom, 1, AOS_ROM_SIZE, f);
    fclose(f);
    if (n != AOS_ROM_SIZE)
        return -1;

    /* 把 ROM 映射到 GBA 的 ROM 基址 0x08000000 */
    void *p = mmap((void *)0x08000000, AOS_ROM_SIZE,
                   PROT_READ | PROT_WRITE, MAP_FIXED | MAP_ANON | MAP_PRIVATE, -1, 0);
    if (p != MAP_FAILED) {
        memcpy(p, gRom, AOS_ROM_SIZE);
        printf("ROM 已映射到 0x08000000\n");
    } else {
        printf("mmap 0x08000000 失败\n");
    }
    return 0;
}

/* headless 显示：每 120 帧把帧缓冲存到文件，方便本地检查画面 */
void display_frame(void) {
    static int frame = 0;
    frame++;
    if (frame == 120) {
        FILE *f = fopen("framebuffer.raw", "wb");
        if (f) {
            u32 *fb = ppu_get_framebuffer();
            fwrite(fb, 1, 240 * 160 * 4, f);
            fclose(f);
            printf("已保存 framebuffer.raw（第 120 帧）\n");
        }
    }
}

int main(int argc, char *argv[]) {
    setvbuf(stdout, NULL, _IONBF, 0);
    signal(SIGSEGV, segv_handler);
    signal(SIGBUS, segv_handler);
    printf("PC host build — Castlevania AoS\n");
    if (rom_load(argc > 1 ? argv[1] : "aos.gba") != 0) {
        printf("错误：找不到 aos.gba\n");
        return 1;
    }
    printf("ROM 加载完成，重映射指针...\n");
    remap_rom_pointers();
    printf("进入 AgbMain...\n");
    fflush(stdout);
    AgbMain(); /* 游戏主循环，不返回 */
    return 0;
}
