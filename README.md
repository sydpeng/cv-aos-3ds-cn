# 恶魔城：晓月圆舞曲 3DS 简体中文版

> Castlevania: Aria of Sorrow — Nintendo 3DS 原生双屏移植（简体中文）

把 GBA 经典银河城游戏《恶魔城：晓月圆舞曲》（美版）移植到 Nintendo 3DS，参考 [zelda-tmc-3ds-cn](https://github.com/frilxy/zelda-tmc-3ds-cn) 的移植模式：**反编译源码原生编译 + 自写 GBA→3DS 硬件层**，提供简体中文下屏界面，并支持读取玩家自备的中文 ROM 文本。

**M1.4 基础音频已通过实机验收。** [profile35 验收与复盘](docs/M1.4-AUDIO.md)覆盖音乐、音效、场景切换、HOME 和合盖恢复，三档九组均为 59.83 FPS。下一步开展 [M1 整体回归](ROADMAP.md)。

 [profile33 实机验收](STATUS.md#profile33-实机验收)覆盖可玩版及三档测帧。详见 [M1.3 复盘与复测方法](docs/M1.3-REVIEW.md)。

**M1.2 固定路线实机验收通过。** profile24 实机已通过全部 8 个传送点及出房战斗回归。地下水域 6 艘船均可站立，固定道具、装备图标、SELECT 原版圆形定位和 [5 场 Boss 击杀](docs/BOSS_REVIEW.md)已通过实机验证。profile25、26 实机复测传送、地下水道、换房、区域名称及明暗过渡均正常。profile27 已完成 Legion 近身、普通怪群和加压怪群的 Azahar 回放，战斗及魂器优化已通过实机回归。profile28 [三条实机路线](docs/PROGRESS.md#profile28-实机测帧)均为 59.83 FPS，13,800 帧中工作耗时超过 16.7 ms 的帧数为零。详见[项目进度](STATUS.md)和[调试复盘](docs/DEBUGGING_REVIEW.md)。

> [!IMPORTANT]
> **法律声明**：本项目是非官方同人移植，与 Konami、任天堂无隶属关系。《恶魔城》及《晓月圆舞曲》相关的游戏内容、美术、音乐、文本等权利归 Konami 等权利人所有。**本仓库不包含任何 ROM、GBA BIOS、游戏素材或游戏文本。** 要运行游戏，你必须自备合法取得的《Castlevania: Aria of Sorrow (USA)》ROM；要玩中文剧情，还需自备已应用中文汉化补丁的 ROM。

---

## 目标与特性规划

> 以下功能均为**计划中**（`🅟`），随里程碑逐步落地。实际顺序以 [ROADMAP.md](ROADMAP.md) 为准。

| 类别 | 功能 | 状态 |
|---|---|---|
| 双屏 | 下屏显示城堡地图与完成度、魂图鉴、敌人图鉴、装备状态 | 🅟 M2 |
| 中文 | 下屏简体中文 UI、菜单、地图、图鉴 | 🅟 M2 |
| 中文 | 剧情/对话/游戏内文本从玩家自备的中文 ROM 读取 | 🅟 M2 |
| 画面 | 上屏原生渲染，宽屏 / 点对点 / 模糊 / 双线性等显示方式 | 🅟 M3 |
| 画面 | 上屏裸眼 3D（可选），实体滑块调节景深 | M1.3 已验收，M3 全场景调校 |
| QoL | 快速过场/快速文本、敌人 HP/弱点显示、命中判定查看 | 🅟 M3 |
| QoL | 即时存档、回溯（rewind）、加速 | 🅟 M3 |
| 玩法 | 种子化随机化模式（魂/敌人/道具），独立存档 | 🅟 M3 |
| 平台 | CIA 打包、FBI 安装、应用内更新器、诊断导出 | 🅟 M3 |

下屏地图是银河城游戏的核心体验，相比《缩小帽》的移植，**晓月圆舞曲的双屏潜力更大**：地图完成度、魂收集进度、图鉴都能常驻下屏，无需反复暂停切换。

## 技术路线

采用与 Project Picori / zelda-tmc-3ds 相同的「**decomp 直编**」路线，**不使用** gbarecomp 静态重编译（其核心引擎为 PolyForm Noncommercial 许可）：

1. **反编译源码**：基于 [LoadsOfBytes/cvaos-decomp](https://github.com/LoadsOfBytes/cvaos-decomp)（100% 字节匹配的美版 C 反编译，MIT 许可）；
2. **GBA→3DS 硬件层**：自己实现/改写一层硬件抽象，把游戏对 GBA 寄存器（PPU、OBJ/背景、DMA、定时器、按键、SRAM 存档、BIOS HLE）的读写翻译为 3DS 原生渲染、音频与输入，参考 Project Picori 的 `platform/3ds` 结构；
3. **中文集成**：下屏中文 UI 由本项目提供；剧情文本从玩家放入的中文 ROM 读取（通过哈希识别 ROM，按对应编码显示），区分原版与汉化版存档。

## 上游与参考

| 项目 | 用途 | 许可 |
|---|---|---|
| [LoadsOfBytes/cvaos-decomp](https://github.com/LoadsOfBytes/cvaos-decomp) | 美版 100% 字节匹配 C 反编译，移植的源码基础 | MIT |
| [testyourmine/cvaos](https://github.com/testyourmine/cvaos) | 反编译上游 | MIT |
| [frilxy/zelda-tmc-3ds-cn](https://github.com/frilxy/zelda-tmc-3ds-cn) | 移植模式、双屏设计、中文 ROM 集成参考 | GPL-3.0 |
| [EstebanPdN/zelda-tmc-3ds](https://github.com/EstebanPdN/zelda-tmc-3ds) / Project Picori | GBA→3DS 硬件层与平台代码参考 | GPL-3.0 |
| [sergiomanzur/ariaOfSorrow-recomp](https://github.com/sergiomanzur/ariaOfSorrow-recomp) | **仅参考**功能清单与符号表/hook 思路，**不引入其代码** | PolyForm Noncommercial |
| [agbcc](https://github.com/jiangzhengwenjz/agbcc) | 反编译用的 GCC 2.95 时代编译器 | GPL（GCC 派生） |

详见 [THIRD-PARTY-LICENSES.md](THIRD-PARTY-LICENSES.md)。

## 构建

在仓库根目录运行 `make -B -C 3ds -j8 check`，生成 `3ds/cv_aos_3ds.3dsx`。工具链、ROM 路径及存档备份见 [3DS 构建与运行](platform/3ds/README.md)。CIA 打包仍在规划中。

## 里程碑

见 [ROADMAP.md](ROADMAP.md)。

## 进度

见 [STATUS.md](STATUS.md)。

## 许可

本项目源码采用 **GPL-3.0**，见 [LICENSE](LICENSE)。第三方代码、字体与库各自遵循对应许可，见 [THIRD-PARTY-LICENSES.md](THIRD-PARTY-LICENSES.md)。本项目不授予任何人对 Konami / 任天堂知识产权（角色、美术、音乐、文本等）的权利。
