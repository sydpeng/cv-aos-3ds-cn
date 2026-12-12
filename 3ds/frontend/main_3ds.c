#include <3ds.h>
#include <stdio.h>
#include <string.h>

/* 游戏入口 AgbMain（src/main.c），由 decomp 提供 */
extern void AgbMain(void);
int rom_load(const char *arg0);
extern u32 *ppu_get_framebuffer(void);
extern void remap_rom_pointers(void);
/* 不能包含 aos_memory.h（其 types.h 与 <3ds.h> 的 u32/s32 冲突），显式声明 SRAM */
extern unsigned char gSram[32 * 1024];

static u16 g_topW = 240, g_topH = 400;
static bool g_suspended = false;          /* HOME 挂起标志 */
static aptHookCookie g_apt_cookie;

/* HOME 挂起/恢复钩子：只置标志，绝不调任何 gfx 函数（钩子上下文 GPU 状态无效） */
static void apt_hook(APT_HookType hook, void *param) {
    switch (hook) {
        case APTHOOK_ONSUSPEND: g_suspended = true;  break;
        case APTHOOK_ONRESTORE: g_suspended = false; break;
        default: break;
    }
}

/* SRAM 存档：启动时加载、每次挂起前保存到 SD 卡（sdmc:/aos.sav） */
static void sram_load(void) {
    FILE *f = fopen("sdmc:/aos.sav", "rb");
    if (f) { fread(gSram, 1, 32 * 1024, f); fclose(f); }
}
static void sram_save(void) {
    FILE *f = fopen("sdmc:/aos.sav", "wb");
    if (f) { fwrite(gSram, 1, 32 * 1024, f); fclose(f); }
}

void display_frame(void) {
    if (g_suspended) return;  /* 挂起期间跳过所有 gfx 操作（GPU 不可用） */
    u32 *src = ppu_get_framebuffer();                          /* 240x160 RGBA8888 (0xAABBGGRR) */
    u8 *fb = gfxGetFramebuffer(GFX_TOP, GFX_LEFT, NULL, NULL); /* BGR8 */
    if (!fb) return;

    /* 预计算缩放/旋转的源坐标查找表，消除每像素除法 */
    static u16 sx_lut[800];
    static u16 sy_lut[800];
    static int inited = 0;
    if (!inited) {
        for (int i = 0; i < g_topH; i++) sx_lut[i] = i * 240 / g_topH;
        for (int i = 0; i < g_topW; i++) sy_lut[i] = (g_topW - 1 - i) * 160 / g_topW;
        inited = 1;
    }

    for (int fx = 0; fx < g_topW; fx++) {
        const u32 *srow = src + sy_lut[fx] * 240;
        u8 *drow = &fb[fx * 3];
        for (int fy = 0; fy < g_topH; fy++) {
            u32 px = srow[sx_lut[fy]];
            u8 *dst = &drow[fy * g_topW * 3];
            dst[0] = (px >> 16) & 0xFF; /* B */
            dst[1] = (px >> 8) & 0xFF;  /* G */
            dst[2] = px & 0xFF;         /* R */
        }
    }
    gfxFlushBuffers();   /* 刷新下屏控制台 */
    gfxSwapBuffers();    /* 上屏双缓冲交换 */
    gspWaitForVBlank();  /* 帧同步（60Hz，防止撕裂） */
}

int main(int argc, char *argv[]) {
    gfxInitDefault();
    osSetSpeedupEnable(true);                  /* New3DS 804MHz 加速（Old3DS 无副作用） */
    aptHook(&g_apt_cookie, apt_hook, NULL);    /* HOME 挂起/恢复 */
    gfxSet3D(false);                          /* 强制 2D 模式，上屏帧缓冲为 240×400 */
    gfxSetDoubleBuffering(GFX_TOP, true);     /* 上屏双缓冲，防撕裂 */
    gfxSetDoubleBuffering(GFX_BOTTOM, false); /* 下屏控制台单缓冲 */
    gfxGetFramebuffer(GFX_TOP, GFX_LEFT, &g_topW, &g_topH);

    consoleInit(GFX_BOTTOM, NULL);
    printf("Castlevania: AoS 3DS port\n");
    printf("TOP fb: %dx%d\n", g_topW, g_topH);
    printf("Loading ROM (sdmc:/aos.gba)...\n");

    if (rom_load(argc > 0 ? argv[0] : NULL) != 0) {
        printf("ERROR: failed to load ROM\n");
        printf("Press START to exit.\n");
        while (aptMainLoop()) {
            hidScanInput();
            if (hidKeysDown() & KEY_START) break;
            gspWaitForVBlank();
        }
        gfxExit();
        return 1;
    }

    printf("ROM loaded. Remapping pointers...\n");
    remap_rom_pointers();
    sram_load();  /* 加载存档（sdmc:/aos.sav） */
    printf("Entering AgbMain...\n");
    gfxFlushBuffers(); /* 立即把下屏控制台文字刷到 LCD */

    AgbMain(); /* 游戏主循环，不返回 */

    sram_save(); /* 退出前保存存档 */
    gfxExit();
    return 0;
}
