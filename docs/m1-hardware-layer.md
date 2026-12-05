# M1 硬件层工作量清单（AoS → 3DS）

> 调研日期：2026-12-05。来源：通读 [EstebanPdN/zelda-tmc-3ds](https://github.com/EstebanPdN/zelda-tmc-3ds) 的 `platform/3ds/` 结构。
> 结论：**GBA 通用硬件层可高度复用（GPL-3.0），真正要新写的是 AoS 特定部分。**

## 架构总览

「decomp 直编」：把 [cvaos-decomp](https://github.com/LoadsOfBytes/cvaos-decomp)（AoS 美版 C 源码）用 devkitARM 编译成 3DS 原生代码，再补一层「GBA→3DS 硬件抽象」，把游戏对 GBA 寄存器/内存的读写翻译成 3DS 的渲染/音频/输入/存档。

参考实现：Project Picori / zelda-tmc-3ds（GPL-3.0）的 `platform/3ds/source/`。

## 一、可复用（GBA 通用硬件层，从 Project Picori 改）

| 模块 | 参考文件（zelda-tmc-3ds） | 复用度 |
|---|---|---|
| PPU 软件渲染（tile/OBJ/背景/窗口/混合） | `port_ppu_3ds.c`（76KB） | 高 |
| PPU→GPU 呈现（PICA200/Citro3D） | `port_ppu_gpu_3ds.c` / `_model.c` / `.v.pica` | 高 |
| 音频 m4a PCM | `port_audio_3ds.c` + `ndsp_pcm_offload.c` | 高（AoS 同用 m4a/Sappy） |
| 音频 PSG | `ndsp_psg_offload.c` | 高 |
| 平台生命周期（HOME/睡眠/退出、New3DS 性能档） | `platform_3ds.c` + `main_3ds.c` | 高 |
| BIOS HLE / DMA / 定时器 / 按键 | 分布于 `platform_3ds.c` | 高 |
| 存档 | SRAM 映射到 SD 卡 | 中（AoS 用 SRAM 32KB） |

## 二、AoS 特定（要新写/改，真正的工作量）

| # | 任务 | 说明 | 工作量 |
|---|---|---|---|
| 1 | 构建工程 | 把 cvaos-decomp 接入 devkitARM/CMake，替换 Minish Cap 源码入口 | 中 |
| 2 | ROM 识别 | A2CE 美版哈希；预留 A2CJ 日版汉化 | 小 |
| 3 | 文本/字体 | AoS 美版文本表 + 字库渲染（⚠️ 中文=日版，见 chinese-rom.md） | 中 |
| 4 | 下屏内容 | 城堡地图/完成度、魂图鉴、装备（替换 MC 的地图下屏） | 大 |
| 5 | 存档格式 | AoS SRAM 32KB | 小 |
| 6 | 游戏特定 hook | cvaos-decomp 的 asset/save 入口适配 | 中 |
| 7 | PPU 特效核对 | AoS 用到的缩放/旋转/窗口/混合特效逐项测试 | 中 |

## 三、工具链 & 打包（M3 用）

| 项 | 说明 |
|---|---|
| devkitPro | devkitARM + libctru + Citro2D/Citro3D |
| 打包 | makerom + bannertool → CIA |
| 参考脚本 | `platform/3ds/build.sh` |

## 建议的 M1 顺序（目标：先证明"能跑"）

1. 装 devkitPro（macOS 用官方 pacman 安装脚本）
2. 搭最小 3DS 工程，把 cvaos-decomp 的 main 接进来，先不渲染，只求「编译通过 + 上屏画个色块」
3. 引入 PPU 软件渲染（从 Project Picori 改），让 AoS 标题画面出来
4. 接音频（m4a）
5. 接输入 + SRAM 存档
6. 完整跑通一个房间 → M1 完成
