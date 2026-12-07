#include "arm_callbacks.h"

extern void ppu_render(void);
extern void display_frame(void);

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
 * 原生构建中改为：渲染一帧 + 显示（citro2d 帧同步提供 60Hz 节奏）。
 */
void VBlankIntrWait(void) {
    ppu_render();
    display_frame();
}
