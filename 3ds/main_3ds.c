#include <3ds.h>
#include <stdio.h>
#include <string.h>
#include <citro2d.h>

/* 游戏入口 AgbMain（src/main.c），由 decomp 提供 */
extern void AgbMain(void);
int rom_load(const char *arg0);
extern u32 *ppu_get_framebuffer(void);
extern void remap_rom_pointers(void);

static C3D_RenderTarget *gTop;
static C3D_Tex gFbTex;
static u32 gFbUpload[256 * 160];
static Tex3DS_SubTexture gSubtex;
static C2D_Image gFbImg;

/* 每帧：把 240×160 帧缓冲上传到 GPU 纹理并显示到上屏（拉伸到 400×240） */
void display_frame(void) {
    u32 *fb = ppu_get_framebuffer();
    for (int y = 0; y < 160; y++)
        memcpy(&gFbUpload[y * 256], &fb[y * 240], 240 * sizeof(u32));

    C3D_TexUpload(&gFbTex, gFbUpload);

    C3D_FrameBegin(C3D_FRAME_SYNCDRAW);
    C2D_TargetClear(gTop, C2D_Color32(0, 0, 0, 255));
    C2D_SceneBegin(gTop);
    C2D_DrawImageAt(gFbImg, 0, 0, 0.5f, NULL, 400.0f / 240.0f, 240.0f / 160.0f);
    C3D_FrameEnd(0);
    gfxFlushBuffers(); /* 刷新下屏控制台（调试打印可见） */
}

int main(int argc, char *argv[]) {
    gfxInitDefault();
    C3D_Init(C3D_DEFAULT_CMDBUF_SIZE);
    C2D_Init(C2D_DEFAULT_MAX_OBJECTS);
    C2D_Prepare();

    gTop = C2D_CreateScreenTarget(GFX_TOP, GFX_LEFT);
    C3D_TexInit(&gFbTex, 256, 160, GPU_RGBA8);
    C3D_TexSetFilter(&gFbTex, GPU_NEAREST, GPU_NEAREST);

    memset(&gSubtex, 0, sizeof(gSubtex));
    gSubtex.width = 240;
    gSubtex.height = 160;
    gSubtex.left = 0.0f;
    gSubtex.top = 0.0f;
    gSubtex.right = 240.0f / 256.0f;
    gSubtex.bottom = 1.0f;

    gFbImg.tex = &gFbTex;
    gFbImg.subtex = &gSubtex;

    consoleInit(GFX_BOTTOM, NULL);
    printf("Castlevania: AoS 3DS port\n");
    printf("Loading ROM (sdmc:/aos.gba)...\n");

    if (rom_load(argc > 0 ? argv[0] : NULL) != 0) {
        printf("ERROR: failed to load ROM\n");
        printf("Press START to exit.\n");
        while (aptMainLoop()) {
            hidScanInput();
            if (hidKeysDown() & KEY_START) break;
            gspWaitForVBlank();
        }
        C2D_Fini();
        C3D_Fini();
        gfxExit();
        return 1;
    }

    printf("ROM loaded. Remapping pointers...\n");
    remap_rom_pointers();
    printf("Entering AgbMain...\n");
    gfxFlushBuffers(); /* 立即把下屏控制台文字刷到 LCD */

    AgbMain(); /* 游戏主循环，不返回 */

    C2D_Fini();
    C3D_Fini();
    gfxExit();
    return 0;
}
