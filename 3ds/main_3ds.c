#include <3ds.h>
#include <stdio.h>

/* 游戏入口 AgbMain（src/main.c），由 decomp 提供 */
extern void AgbMain(void);
int rom_load(void);

int main(int argc, char *argv[]) {
    gfxInitDefault();
    consoleInit(GFX_TOP, NULL);

    printf("Castlevania: AoS 3DS native port\n");
    printf("Loading ROM from sdmc:/aos.gba ...\n");

    if (rom_load() != 0) {
        printf("ERROR: failed to load ROM (sdmc:/aos.gba)\n");
        printf("Press START to exit.\n");
        while (aptMainLoop()) {
            hidScanInput();
            if (hidKeysDown() & KEY_START) break;
            gspWaitForVBlank();
        }
        gfxExit();
        return 1;
    }

    printf("ROM loaded. Entering AgbMain...\n");

    AgbMain(); /* 游戏主循环，不返回 */

    gfxExit();
    return 0;
}
