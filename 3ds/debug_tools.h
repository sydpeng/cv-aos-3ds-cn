#pragma once

/*
 * 真机调试工具：L+R+A 一键取证。
 * 截图（上屏/下屏 BMP）+ 内存 dump（VRAM/PALRAM/OAM/IO 寄存器）写到 SD 卡。
 * 由 VBlankIntrWait 每帧调用一次。
 */
void debug_dump_check(void);
