# 可行性调研 / Feasibility Notes

> 调研日期：2026-12-05。记录立项前对「晓月圆舞曲 3DS 原生移植」可行性的判断与依据，供后续决策参考。

## 结论

**可行性高。** 最难的一环——反编译——已经完成（美版 100% 字节匹配、MIT 许可）。剩余工作量集中在「GBA→3DS 硬件层」与「中文集成」，这正与参考项目 [zelda-tmc-3ds-cn](https://github.com/frilxy/zelda-tmc-3ds-cn) 所做的一致。

## 现状盘点

| 资产 | 状态 | 对本项目的价值 | 许可 |
|---|---|---|---|
| [LoadsOfBytes/cvaos-decomp](https://github.com/LoadsOfBytes/cvaos-decomp) | 100% 字节匹配（SHA-1 `abd71fe0…`），`.text` 97.06% 由 C 生成 | **源码基础**，直接 fork | MIT |
| [testyourmine/cvaos](https://github.com/testyourmine/cvaos) | 上游反编译 | 结构来源 | MIT |
| [sergiomanzur/ariaOfSorrow-recomp](https://github.com/sergiomanzur/ariaOfSorrow-recomp) | PC/安卓静态重编译，功能丰富 | **仅参考** feature 清单、符号表、hook 思路 | PolyForm Noncommercial（**不可引入**） |
| [Zaxaerith/CastlevaniaAriaOfSorrowRecomp](https://github.com/Zaxaerith/CastlevaniaAriaOfSorrowRecomp) | Windows 静态重编译，已 cleanup | 仅参考 | PolyForm Noncommercial |
| **3DS 原生移植** | **暂无（调研时未发现）** | 本项目要填补的空白 | — |

## 两条技术路线对比

### 路线 A：decomp 直编 + 自写硬件层（✅ 采用，即 frilxy / Project Picori 模式）
- 把 cvaos-decomp 的 C 源码用 devkitARM 直接编译为 3DS 原生 ARM 代码；
- 自写/改写「GBA→3DS」硬件抽象层（PPU、OBJ/背景、DMA、定时器、按键、SRAM、BIOS HLE）。
- 优点：许可证干净（MIT decomp + 自写/GPL 硬件层）、可做深双屏/宽屏/QoL、完全原生。
- 缺点：硬件层工作量最大（预计数周～数月）。

### 路线 B：静态重编译（gbarecomp / AriaRecomp 模式）
- ❌ 不采用：gbarecomp 为 PolyForm Noncommercial，且无 3DS 目标平台，需先移植整个重编译器。

## 关键风险与未知

1. **中文 ROM 版本归属**（M0 必查）：cvaos-decomp 只匹配美版。汉化补丁若基于美版 → 可走「读玩家中文 ROM 文本」；若基于日版 → 代码布局不一致，需另想办法。见 [chinese-rom.md](chinese-rom.md)。
2. **音频引擎**：m4a/Sappy，与《缩小帽》同源，Project Picori 已踩过坑，复用度高。
3. **3DS 硬件层无现成 AoS 版**：需从 Project Picori 改写，是主要工作量。
4. **法律姿态**：CIA 不含 ROM/素材；剧情文本从玩家 ROM 读；项目非商用同人。

## 双屏卖点

《晓月圆舞曲》是银河城游戏，下屏可常驻：城堡地图 + 完成度、魂图鉴、敌人图鉴、装备状态。相比《缩小帽》地图，**价值更大**。AriaRecomp 已证明敌人 HP/弱点、图鉴、地图等数据均可读取。
