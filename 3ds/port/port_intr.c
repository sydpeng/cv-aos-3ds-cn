#include "arm_callbacks.h"
#include "aos_memory.h"
#include "../frontend/lifecycle.h"
#include <stdlib.h>

extern void ppu_render(void);
extern void display_frame(void);
/* 3DS 与 GBA 的低十位键位相同，GBA 低电平有效。 */
static void update_input(void) {
    int held = 0;
#ifdef AOS_3DS
    held = lifecycle_read_keys();
    if (held < 0) {
        lifecycle_exit();
        exit(0);
    }
#endif
    *(volatile u16 *)(gRegBase + 0x130) = 0x03FF ^ held;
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
 * 原生构建中改为：处理系统事件、扫描输入、渲染并显示。
 */
#ifdef AOS_3DS
extern void frame_mark(void);
#else
#define frame_mark() ((void)0)
#endif

void VBlankIntrWait(void) {
    update_input();
#ifdef AOS_STEREO
    extern void display_prepare_stereo(void);
    display_prepare_stereo();
#endif
    frame_mark();
    ppu_render();
    frame_mark();
    display_frame();

}
