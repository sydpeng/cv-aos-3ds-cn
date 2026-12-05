# 3DS 平台说明（待完善）

> ⏳ 里程碑 M1 前填充。此目录将存放 3DS 平台相关的构建说明、Makefile / CMake、入口代码、以及「GBA→3DS 硬件层」实现。

## 计划中的内容

- **工具链**：devkitARM + ctrulib，`makerom` / `bannertool` 打包 `.cia`，`3dstool` 等。
- **构建产物**：`.cia`（供 FBI 安装），附带 `.3dsx`（homebrew launcher）用于调试。
- **硬件层模块**（参考 Project Picori 的 `platform/3ds`）：
  - PPU / 背景 / OBJ / 窗口 → 3DS GPU（citro2d/citro3d）或软件渲染
  - DMA、定时器、中断
  - 按键输入映射（实体按键 + 下屏触屏）
  - 音频（m4a/Sappy → 3DS DSP/csnd）
  - SRAM 存档 → SD 卡文件
  - BIOS HLE

## 参考结构（zelda-tmc-3ds）

- 平台层：[EstebanPdN/zelda-tmc-3ds](https://github.com/EstebanPdN/zelda-tmc-3ds) 的 `platform/3ds/`
- ROM 识别与文本配置：[frilxy/zelda-tmc-3ds-cn](https://github.com/frilxy/zelda-tmc-3ds-cn) 的 `port/port_rom_profile.c`
