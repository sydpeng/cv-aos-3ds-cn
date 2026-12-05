# 第三方许可 / Third-Party Licenses

本项目（`cv-aos-3ds-cn`）自身代码采用 GPL-3.0。它构建于、并可能参考以下上游与第三方组件之上，各组件保留其自身许可；许可不同的组件以其自身条款为准。

| 组件 | 作者 / 仓库 | 用途 | 许可 |
|---|---|---|---|
| cvaos-decomp | [LoadsOfBytes/cvaos-decomp](https://github.com/LoadsOfBytes/cvaos-decomp) | 美版 100% 字节匹配 C 反编译（移植源码基础） | MIT |
| cvaos | [testyourmine/cvaos](https://github.com/testyourmine/cvaos) | 反编译上游 | MIT |
| agbcc | [jiangzhengwenjz/agbcc](https://github.com/jiangzhengwenjz/agbcc) | GCC 2.95 时代的 GBA 编译器 | GPL（GCC 派生） |
| gbafix | cvaos-decomp `tools/gbafix` | 构建工具 | GPL-3.0 |
| preproc | YamaArashi | 反编译预处理工具 | MIT |
| zelda-tmc-3ds / Project Picori | [EstebanPdN/zelda-tmc-3ds](https://github.com/EstebanPdN/zelda-tmc-3ds) 等 | GBA→3DS 硬件层与平台代码参考 | GPL-3.0 |
| zelda-tmc-3ds-cn | [frilxy/zelda-tmc-3ds-cn](https://github.com/frilxy/zelda-tmc-3ds-cn) | 移植模式 / 中文 ROM 集成参考 | GPL-3.0 |
| AriaRecomp | [sergiomanzur/ariaOfSorrow-recomp](https://github.com/sergiomanzur/ariaOfSorrow-recomp) | **仅参考**功能清单与符号表，**不引入其代码** | PolyForm Noncommercial |
| m4a 声音引擎 / GBA 库 | 来自反编译上游，沿用 GBA 反编译社区惯例 | 游戏内音频与底层库 | 见上游 |

## 许可证要点

- **cvaos-decomp（MIT）**：允许复用、修改、再分发，保留版权声明即可。本移植对反编译源码的改动/适配受 MIT 约束；本项目整体若融合了 GPL-3.0 组件（如 Project Picori 派生的硬件层），则以 GPL-3.0 作为整体许可。
- **agbcc**：源自 GCC 2.95，受 GPL 约束，仅作为构建工具链使用，不随仓库分发产物。
- **AriaRecomp**：其核心引擎 `gbarecomp` 为 PolyForm Noncommercial 1.0.0，**不可用于本项目**（会污染许可证），仅阅读其 README 以了解可行的功能方向与符号/结构体信息。
- **Konami / 任天堂**：`Castlevania`、`Aria of Sorrow` 及相关角色、美术、音乐、文本的知识产权归其权利人所有，本仓库不包含、也不授予任何相关权利。

> 引入任何新的第三方代码/字体/库前，请在本文件登记其许可，并确认与 GPL-3.0 兼容。
