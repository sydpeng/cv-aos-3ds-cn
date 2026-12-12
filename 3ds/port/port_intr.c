#include "arm_callbacks.h"
#include "aos_memory.h"
#include "../frontend/debug_tools.h"
#include <stdio.h>

extern void ppu_render(void);
extern void display_frame(void);
extern u32 *ppu_get_framebuffer(void);

#ifndef AOS_PC
/* 3DS 按键位（与 GBA 一致；不引 <3ds.h> 以免其 u32/s32 与 types.h 冲突） */
#define KEY_A      (1 << 0)
#define KEY_B      (1 << 1)
#define KEY_SELECT (1 << 2)
#define KEY_START  (1 << 3)
#define KEY_DRIGHT (1 << 4)
#define KEY_DLEFT  (1 << 5)
#define KEY_DUP    (1 << 6)
#define KEY_DDOWN  (1 << 7)
#define KEY_R      (1 << 8)
#define KEY_L      (1 << 9)

/* libctru hid 输入接口（手动声明，避免 include <3ds.h>） */
extern void hidScanInput(void);
extern u32 hidKeysHeld(void);
#endif

/*
 * 3DS 按键 → GBA REG_KEY_INPUT。
 * GBA 按键寄存器是低电平有效（0=按下，1=未按），初始值 0x03FF = 全部未按。
 * 3DS 与 GBA 的按键位完全一致（A=bit0, B=bit1, ... L=bit9），1:1 映射。
 */
static void update_input(void) {
#ifdef AOS_PC
    /* PC 无输入，全部未按 */
    *(volatile u16 *)(gRegBase + 0x130) = 0x03FF;
#else
    hidScanInput();
    u32 held = hidKeysHeld();
    u16 keys = 0x03FF; /* 全部未按 */

    if (held & KEY_A)      keys &= ~(1 << 0);
    if (held & KEY_B)      keys &= ~(1 << 1);
    if (held & KEY_SELECT) keys &= ~(1 << 2);
    if (held & KEY_START)  keys &= ~(1 << 3);
    if (held & KEY_DRIGHT) keys &= ~(1 << 4);
    if (held & KEY_DLEFT)  keys &= ~(1 << 5);
    if (held & KEY_DUP)    keys &= ~(1 << 6);
    if (held & KEY_DDOWN)  keys &= ~(1 << 7);
    if (held & KEY_R)      keys &= ~(1 << 8);
    if (held & KEY_L)      keys &= ~(1 << 9);

    *(volatile u16 *)(gRegBase + 0x130) = keys;
#endif
}

/*
 * 中断主处理（原 crt0.s 的 ARM 中断分发器，代码会被 DMA 复制到 IWRAM 后运行）。
 * 原生 3DS 构建暂为 no-op。
 */
void _intr_main(void) {
}

/*
 * 从 THUMB 安装对象回调（原 arm_callbacks.s 切到 ARM 模式后跳转 Obj_InstallCallbacks）。
 * 原生构建直接调用 C 实现，无需 ARM 模式切换。
 */
extern void Obj_InstallCallbacks(void);
void __Obj_InstallCallbacks_from_thumb(void) {
    Obj_InstallCallbacks();
}

/*
 * 等待 VBlank：原 GBA 每帧等待垂直消隐同步。
 * 原生构建中改为：扫描输入 + 渲染一帧 + 显示（citro2d 帧同步提供 60Hz 节奏）。
 */
void VBlankIntrWait(void) {
    update_input();
    debug_dump_check();  /* L+R+A 一键取证 */
    ppu_render();
    display_frame();

    /* 调试：每 60 帧打印一次，含帧缓冲统计和瓦片/调色板内容 */
    static int d = 0;
    if ((d % 60) == 0 && d < 600) {
        u32 *fb = ppu_get_framebuffer();
        u32 nonblack = 0;
        u32 center = 0;
        for (int i = 0; i < 240 * 160; i++)
            if ((fb[i] & 0x00FFFFFF) != 0) nonblack++;
        center = fb[80 * 240 + 120];
        u16 *map = (u16 *)(gVram + 0xE000);  /* BG0 tilemap (screenBase=28) */
        u16 *pal = (u16 *)gPalram;
        printf("VBlank %d dispcnt=%04x bg0cnt=%04x bg2cnt=%04x 非黑=%d 中心=%08x\n", d,
               *(volatile u16 *)(gRegBase + 0x000),
               *(volatile u16 *)(gRegBase + 0x008),
               *(volatile u16 *)(gRegBase + 0x00C),
               nonblack, center);
        printf("  map=%04x %04x %04x %04x pal=%04x %04x %04x %04x\n",
               map[0], map[1], map[2], map[3], pal[0], pal[1], pal[2], pal[3]);
    }
    d++;
}
