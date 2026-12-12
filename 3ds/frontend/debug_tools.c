#include <3ds.h>
#include <stdio.h>
#include <string.h>

#include "debug_tools.h"

/* 注意：不能同时包含 <3ds.h> 和 types.h（u32/s32 定义冲突），
 * 所以这里用显式类型声明内存缓冲区，不包含 aos_memory.h。 */
extern unsigned char gVram[96 * 1024];
extern unsigned char gPalram[1024];
extern unsigned char gOam[1024];
extern unsigned char gRegBase[1024];
extern unsigned int *ppu_get_framebuffer(void);

/* 写 24bpp BMP（BGR8 输入，自底向上），行对齐到 4 字节 */
static void write_bmp(const char *path, const u8 *bgr, int w, int h) {
    FILE *f = fopen(path, "wb");
    if (!f) return;
    int row = (w * 3 + 3) & ~3;   /* 每行字节数，对齐到 4 */
    int img = row * h;
    u8 hdr[54];
    memset(hdr, 0, sizeof(hdr));
    hdr[0] = 'B'; hdr[1] = 'M';
    u32 fsize = 54 + img;         memcpy(hdr + 2,  &fsize, 4);
    u32 off = 54;                 memcpy(hdr + 10, &off, 4);
    u32 hsz = 40;                 memcpy(hdr + 14, &hsz, 4);
    s32 ww = w;                   memcpy(hdr + 18, &ww, 4);
    s32 hh = h;                   memcpy(hdr + 22, &hh, 4);
    u16 planes = 1;               memcpy(hdr + 26, &planes, 2);
    u16 bpp = 24;                 memcpy(hdr + 28, &bpp, 2);
    u32 imgsz = img;              memcpy(hdr + 34, &imgsz, 4);
    fwrite(hdr, 1, 54, f);
    u8 pad[4] = {0};
    for (int y = h - 1; y >= 0; y--) {   /* BMP 自底向上 */
        fwrite(bgr + y * w * 3, 1, w * 3, f);
        fwrite(pad, 1, (size_t)(row - w * 3), f);
    }
    fclose(f);
}

/* L+R+A：截图（上/下屏）+ 内存 dump 到 SD 卡根目录 */
void debug_dump_check(void) {
    u32 keys = hidKeysDown();
    if (!((keys & KEY_L) && (keys & KEY_R) && (keys & KEY_A))) return;

    static int n = 0;
    char path[64];

    snprintf(path, sizeof(path), "sdmc:/aos-top-%d.bmp", n);
    u8 *top = gfxGetFramebuffer(GFX_TOP, GFX_LEFT, NULL, NULL);
    if (top) write_bmp(path, top, 240, 400);

    snprintf(path, sizeof(path), "sdmc:/aos-bottom-%d.bmp", n);
    u8 *bot = gfxGetFramebuffer(GFX_BOTTOM, GFX_LEFT, NULL, NULL);
    if (bot) write_bmp(path, bot, 240, 320);

    /* 内存：VRAM + PALRAM + OAM + IO 寄存器（供 addr2line/objdump 分析） */
    snprintf(path, sizeof(path), "sdmc:/aos-mem-%d.bin", n);
    FILE *f = fopen(path, "wb");
    if (f) {
        fwrite(gVram, 1, 96 * 1024, f);
        fwrite(gPalram, 1, 1024, f);
        fwrite(gOam, 1, 1024, f);
        fwrite(gRegBase, 1, 1024, f);
        fclose(f);
    }

    printf("Debug dump #%d -> sdmc:/aos-*-%d.*\n", n, n);
    gfxFlushBuffers();
    n++;
}
