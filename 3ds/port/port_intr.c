#include "arm_callbacks.h"

/*
 * 中断主处理（原 crt0.s 的 ARM 中断分发器，代码会被 DMA 复制到 IWRAM 后运行）。
 * 原生 3DS 构建暂为 no-op，待 3DS 主循环与中断设施搭建后再实现。
 */
void _intr_main(void) {
}

/*
 * 从 THUMB 安装对象回调（原 arm_callbacks.s，安装 ARM 模式精灵绘制）。
 * 原生构建暂为 no-op，精灵绘制将直接走 C 函数指针。
 */
void __Obj_InstallCallbacks_from_thumb(void) {
}
