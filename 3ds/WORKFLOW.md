# 开发工作流 + 踩坑记录

## 工作流原则（每次遇到问题必须遵守）

1. **先查 git/网上现有解决方案**：3DS 开发者（EasyRPG、DoomRPG、citro2d/citro3d 官方示例）踩过的坑，网上基本都有现成方案。
2. **找到参考后交叉自检**：结合本地证据（日志、返回值、反汇编 addr2line/objdump）交叉验证，再动手改。
3. **不赌、不来回试同一个问题**：定位必须确定，一次改对。
4. **参考代码优先顺序**：
   - tinaut1986/zelda-tmc-3ds（缩小帽 3DS 移植，UI/渲染/调试工具/工作流的范本）
   - EasyRPG Player `src/platform/3ds/ui.cpp`（citro2d 纹理上传）
   - DoomRPG-RE-3DS `src/SDL_Video.c`（软件帧缓冲渲染 + 双缓冲 + 挂起恢复）
   - devkitPro/citro2d 官方 examples

## 单一事实来源（每个事实只放一个地方，不复制）

| 事实 | 唯一位置 |
|---|---|
| 进度 / 下一步 / 待办 / 优先级 | 根 `STATUS.md` |
| 决策及原因（为什么这么做） | 根 `STATUS.md`（决策日志，带日期） |
| bug（什么、哪个提交、查什么） | GitHub issue，**绝不复制到文档** |
| 工作流铁律 / 踩坑记录 | 本文件 `WORKFLOW.md` |
| 踩坑复盘 / 根因分析 | `docs/DEBUGGING_REVIEW.md`（权威）；`3ds/DEBUGGING_REVIEW.md` 是历史快照 |
| GBA 硬件知识 | `GBA_SKILL.md` |
| 移植 / 3DS 知识 | `DEVELOPMENT_SKILL.md` |

> 原则来自 tinaut1986/zelda-tmc-3ds 的 CLAUDE.md：「新会话从 STATUS.md + WORKFLOW.md 开始，只留在聊天里的事实 = 丢失」。

## 代码注释风格（中文 + 英文关键术语）

- **中文为主**：说明「为什么」和「做什么」用中文，让中文开发者能直接看懂。
- **关键术语保留英文**：寄存器名、宏、函数名、位名等不翻译，紧跟英文原文（如「仿射 BG 的 P 矩阵（屏幕→纹理）」「BG_WRAP（bit13）」「DMA_START_HBLANK」）。
- 示例：
  ```c
  /* 仿射背景：P 矩阵是「屏幕→纹理」映射 p = dx + P·q，遍历屏幕像素正查纹理坐标 */
  /* 8 位瓦片入口 + 旋转缩放；BG_WRAP(bit13) 控制环绕/透明 */
  ```
- 反编译继承的代码（`src/`）保持上游原样，不为了改注释而动它；只在自己改动的代码上加中文+英文注释。

## 已解决的坑

### 1. LZ77 解压无限循环（port_bios.c）
- 问题：`for(;;)` 无长度检查 + `lenBits=(header>>4)&0xF` 对 LZ77（首字节 0x10）算出 1，实际应 4。
- 解决：读 header 的 24 位长度（字节 1-3），`while(outCount<outLen)` 循环；长度字段固定 4 位（`&0xF`）。

### 2. gRom 重映射上界错误（port_rom.c）
- 问题：上界用 `0x09000000`（16MB），但 AoS ROM 只有 8MB（`0x08800000`），误把 2857 个非指针数据当指针重映射 → 越界野指针。
- 解决：上界改 `0x08800000`。

### 3. 上屏黑屏（显示链路，多因素叠加）
- 问题A：`GPU_RGBA8` 字节序坑 + `C3D_TexUpload`（异步 DMA）→ 纹理不显示。
- 问题B：`C3D_TexUpload` 放在 `C3D_FrameBegin` 之外。
- 问题C：**TOP 屏没显式双缓冲** → `C3D_FrameEnd` 帧缓冲交换不生效（DoomRPG 注释原文：forcing false = black top）。
- 最终方案（对齐 EasyRPG/DoomRPG）：
  - 纹理 `GPU_RGB8`（丢弃 alpha，无字节序歧义）
  - `C3D_SyncDisplayTransfer`（RGBA8→RGB8，同步可靠）+ 传输前 `GSPGPU_FlushDataCache`
  - `gfxSetDoubleBuffering(GFX_TOP, true)` ← 关键
  - subtex V 翻转：`top=1.0f, bottom=1.0f-h/H`
  - `C3D_TexSetWrap(CLAMP_TO_BORDER)` + `border=0xFFFFFFFF` + 缓冲区 `aligned(16)`

## 即将遇到的坑（已查到方案）

### 🔴 1. HOME 挂起/恢复（aptHook + aptMainLoop）
- 现象：我们主循环是 `while(1)` 没接 aptMainLoop，按 HOME 会挂起/崩溃。
- 方案：`aptHook(&cookie, hook, 0)` 注册 + `g_gfx_suspended` 标志；**钩子里只置标志、绝不调任何 gfx 函数**（钩子上下文 GPU 状态无效）。

### 🔴 2. gspEventThreadMain 崩溃（我们之前见过 0x32327EE5）
- 根因：挂起期间仍调 `gfxFlushBuffers`，与 GSP 事件线程竞争（DoomRPG dump 98~105，FAR 0xf4 同款）。
- 方案：挂起时跳过 present/flush；恢复时重取帧缓冲。

### 🟠 3. 恢复后帧缓冲地址会变
- DoomRPG 注释原文：On resume the OS hands back a DIFFERENT framebuffer address。
- 方案：每帧用 `gfxGetFramebuffer(GFX_TOP, GFX_LEFT, &w, &h)` 重新获取，不能一直用启动时缓存的指针。

### 🟠 4. 纹理 swizzle（Morton 序）
- 3DS 纹理是 8×8 Morton tile 序；用 `C3D_SyncDisplayTransfer`/`C3D_TexUpload` 自动处理，手动写纹理才需自己 swizzle。

### 🟡 5. 音频（M4A → CSND/DSP）
- m4a.c 36 个函数仍 stub（return 0），要接 3DS 的 CSND 或 DSP 音频服务。

### 🟡 6. 存档（SRAM → SD）
- gSram 目前只是内存缓冲，没写回 SD 卡，存档会丢。

### 🟡 7. New3DS CPU 加速
- `osSetSpeedupEnable(true)` 让 N3DS 跑 804MHz，对性能很关键。

## 诊断工具备忘
- 3DS 崩溃定位：Azahar 日志 `unmapped ... @ 0xADDR at PC 0xPC` → `arm-none-eabi-addr2line -e cv_aos_3ds.elf -f -C 0xPC`
- 反汇编：`arm-none-eabi-objdump -d --start-address=... --stop-address=...`
- 渲染器：Azahar 配置 `qt-config.ini` 的 `graphics_api`（0=软件 1=OpenGL 2=Vulkan）
- OCR 模拟器屏幕：macOS Vision 框架 `/tmp/ocr.swift`（只截 Azahar 窗口 `/tmp/azahar.png`）
