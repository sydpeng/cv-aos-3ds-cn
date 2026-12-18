#include <3ds.h>
#include <stdio.h>
#include <string.h>
#include "lifecycle.h"
#include "audio_3ds.h"
#ifdef AOS_STEREO
#include "stereo.h"
static bool stereo_supported;
#endif
#include "save_store.h"

/* 游戏入口 AgbMain（src/main.c），由 decomp 提供 */
extern void AgbMain(void);
int rom_load(const char *arg0);
extern u32 *ppu_get_framebuffer(void);
extern void remap_rom_pointers(void);

static u16 g_topW = 240, g_topH = 400;

/* 每 60 帧汇总一次，避免逐帧打印干扰计时。 */
extern unsigned ppu_path_flags;
extern unsigned char gRegBase[];
static u64 last_tick, elapsed[7], frame_ticks, work_ticks;
static unsigned stage;
static bool timing_ready;

void reset_frame_timing(void) {
    last_tick = 0;
    stage = 0;
    timing_ready = false;  /* 丢弃跨越挂起的采样窗口。 */
}

void frame_mark(void) {
    u64 now = svcGetSystemTick();
    if (last_tick && stage < 7) {
        elapsed[stage] += now - last_tick;
        frame_ticks += now - last_tick;
        if (stage == 5) work_ticks = frame_ticks;  /* 尚未等待 VBlank */
    }
    ++stage;
    last_tick = now;
}

static void record_present(void) {
    static unsigned frames, over_budget, work_over;
    static u64 peak;
#ifdef AOS_PERF_QA
    extern void PerfQA_Frame(u64 total, u64 work, u32 ticks_per_ms);
    if (timing_ready && stage == 7)
        PerfQA_Frame(frame_ticks, work_ticks, CPU_TICKS_PER_MSEC);
#endif
    if (frame_ticks > peak) peak = frame_ticks;
    if (frame_ticks * 10 > 167ULL * CPU_TICKS_PER_MSEC) ++over_budget;
    if (work_ticks * 10 > 167ULL * CPU_TICKS_PER_MSEC) ++work_over;
    frame_ticks = work_ticks = 0;
    if (!timing_ready || stage != 7) {
        timing_ready = true;
        frames = over_budget = work_over = 0;
        peak = 0;
        memset(elapsed, 0, sizeof(elapsed));
    } else if (++frames == 60) {
        double ms[7], total = 0;
        for (int i = 0; i < 7; ++i) {
            ms[i] = elapsed[i] / (60 * CPU_TICKS_PER_MSEC);
            total += ms[i];
        }
        const u16 *regs = (const u16 *)gRegBase;
#ifdef AOS_STEREO
        printf("\x1b[7;1HP35  Depth %d/4  %s  %s    ", stereo_active_depth(),
               stereo_supported ? "Slider" : "2D only", audio_ready() ? "NDSP" : "Audio OFF");
#endif
        printf("\x1b[1;1H%5.1f FPS  %5.2f ms/frame     \n"
               "Game+input %5.2f  PPU %5.2f        \n"
               "OBJ+win %5.2f BG %5.2f FX %5.2f    \n"
               "Copy %5.2f Submit %5.2f Wait %5.2f   \n"
               "DISP %04X BLDCNT %04X Path %02X    \n"
               "Peak %5.2f  >16.7ms %2u/60 Work %2u/60 ",
               1000 / total, total, ms[0], ms[1]+ms[2]+ms[3],
               ms[1], ms[2], ms[3], ms[4], ms[5], ms[6], regs[0], regs[0x50 / 2], ppu_path_flags,
               (double)peak / CPU_TICKS_PER_MSEC, over_budget, work_over);
        frames = over_budget = work_over = 0;
        peak = 0;
        memset(elapsed, 0, sizeof(elapsed));
    }
    stage = 0;
}

#ifdef AOS_STEREO

void display_prepare_stereo(void) {
    float slider = stereo_supported ? osGet3DSliderState() : 0;
#ifdef AOS_PERF_QA
    extern void PerfQA_Slider(float raw);
    PerfQA_Slider(slider);
    slider = stereo_perf_slider(slider);
#endif
    stereo_prepare(slider);
}
#endif

static void copy_eye(const u32 *src, u8 *fb) {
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
}

void display_frame(void) {
    bool stereo = false;
#ifdef AOS_STEREO
    const u32 *right = stereo_right_buffer();
    if (gfxIs3D() != (right != NULL)) gfxSet3D(right != NULL);
    if (right) {
        u8 *fb = gfxGetFramebuffer(GFX_TOP, GFX_RIGHT, NULL, NULL);
        if (fb) {
            copy_eye(right, fb);
            stereo = true;
        }
    }
#endif
    u8 *left = gfxGetFramebuffer(GFX_TOP, GFX_LEFT, NULL, NULL);
    if (!left) return;
    copy_eye(ppu_get_framebuffer(), left);
    frame_mark();
    gfxFlushBuffers();
    gfxScreenSwapBuffers(GFX_TOP, stereo);
    frame_mark();
    gspWaitForVBlank();  /* 帧同步（60Hz，防止撕裂） */
    frame_mark();
    record_present();
}

int main(int argc, char *argv[]) {
    gfxInit(GSP_RGBA8_OES, GSP_BGR8_OES, false);
    osSetSpeedupEnable(true);                  /* New3DS 804MHz 加速（Old3DS 无副作用） */
    lifecycle_init();
    gfxSet3D(false);
#ifdef AOS_STEREO
    if (R_SUCCEEDED(cfguInit())) {
        u8 model;
        stereo_supported = R_SUCCEEDED(CFGU_GetSystemModel(&model)) &&
                           model != CFG_MODEL_2DS && model != CFG_MODEL_N2DSXL;
        cfguExit();
    }
#endif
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
        lifecycle_exit();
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
        lifecycle_exit();
        return 1;
    }
    printf("Entering AgbMain...\n");
    gfxFlushBuffers(); /* 立即把下屏控制台文字刷到 LCD */

    AgbMain(); /* 游戏主循环，不返回 */

    lifecycle_exit();
    return 0;
}
