#include <3ds.h>
#include <stdio.h>
#include <string.h>

/* 游戏入口 AgbMain（src/main.c），由 decomp 提供 */
extern void AgbMain(void);
int rom_load(const char *arg0);
extern u32 *ppu_get_framebuffer(void);
extern void remap_rom_pointers(void);
#include "save_store.h"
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

/* 每 60 帧汇总一次，避免逐帧打印干扰计时。 */
extern unsigned ppu_path_flags;
extern unsigned char gRegBase[];
static u64 last_tick, elapsed[7];
static unsigned stage;

void frame_mark(void) {
    u64 now = svcGetSystemTick();
    if (last_tick && stage < 7) elapsed[stage] += now - last_tick;
    ++stage;
    last_tick = now;
}

static void record_present(void) {
    static unsigned frames;
    static bool ready;
    if (!ready || stage != 7) {
        ready = true;
        frames = 0;
        memset(elapsed, 0, sizeof(elapsed));
    } else if (++frames == 60) {
        double ms[7], total = 0;
        for (int i = 0; i < 7; ++i) {
            ms[i] = elapsed[i] / (60 * CPU_TICKS_PER_MSEC);
            total += ms[i];
        }
        const u16 *regs = (const u16 *)gRegBase;
        printf("\x1b[1;1H%5.1f FPS  %5.2f ms/frame     \n"
               "Game+input %5.2f  PPU %5.2f        \n"
               "OBJ+win %5.2f BG %5.2f FX %5.2f    \n"
               "Copy %5.2f Submit %5.2f Wait %5.2f   \n"
               "DISP %04X BLDCNT %04X Path %02X    ",
               1000 / total, total, ms[0], ms[1]+ms[2]+ms[3],
               ms[1], ms[2], ms[3], ms[4], ms[5], ms[6], regs[0], regs[0x50 / 2], ppu_path_flags);
        frames = 0;
        memset(elapsed, 0, sizeof(elapsed));
    }
    stage = 0;
}

void display_frame(void) {
    if (g_suspended) return;  /* 挂起期间跳过所有 gfx 操作（GPU 不可用） */
    u32 *src = ppu_get_framebuffer();                          /* 240x160 RGBA8888 (0xAABBGGRR) */
    u8 *fb = gfxGetFramebuffer(GFX_TOP, GFX_LEFT, NULL, NULL); /* RGBA8 */
    if (!fb) return;

    /* Each three output rows sample two source rows. Write the rotated LCD
     * framebuffer in contiguous columns, reusing repeated source columns. */
    u32 *dst = (u32 *)fb;
    for (unsigned x = 0; x < g_topH; ++x) {
        unsigned sx = x * 3 / 5;
        if (x && sx == (x - 1) * 3 / 5) {
            memcpy(dst, dst - g_topW, g_topW * sizeof(*dst));
            dst += g_topW;
            continue;
        }
        for (int y = 159; y > 0; y -= 2) {
            u32 a = __builtin_bswap32(src[y * 240 + sx]);
            u32 b = __builtin_bswap32(src[(y - 1) * 240 + sx]);
            *dst++ = a;
            *dst++ = b;
            *dst++ = b;
        }
    }
    frame_mark();
    gfxFlushBuffers();
    gfxScreenSwapBuffers(GFX_TOP, false);
    frame_mark();
    gspWaitForVBlank();  /* 帧同步（60Hz，防止撕裂） */
    frame_mark();
    record_present();
}

int main(int argc, char *argv[]) {
    gfxInit(GSP_RGBA8_OES, GSP_BGR8_OES, false);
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
    if (SaveStore_Load() != 0) {
        printf("Cannot read aos.sav or backup. Files preserved.\nPress START to exit.\n");
        while (aptMainLoop()) {
            hidScanInput();
            if (hidKeysDown() & KEY_START) break;
            gspWaitForVBlank();
        }
        gfxExit();
        return 1;
    }
    printf("Entering AgbMain...\n");
    gfxFlushBuffers(); /* 立即把下屏控制台文字刷到 LCD */

    AgbMain(); /* 游戏主循环，不返回 */

    gfxExit();
    return 0;
}
