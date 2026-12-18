# 2026-12-07 进度快照

当前进度见[仓库状态页](../STATUS.md)。以下保留当时的排查记录。

> 最后更新：2026-12-07
> 项目：《恶魔城 晓月圆舞曲》Nintendo 3DS 原生双屏移植（简体中文）
> 仓库：https://github.com/sydpeng/cv-aos-3ds-cn

## 总体进度

```
M0 立项验证  ✅ 完成
M1 跑起来    🔄 进行中（已进入游戏循环，指针重映射崩溃阻塞）
M2 双屏+中文 ⬜ 未开始
M3 打磨发布  ⬜ 未开始
```

---

## M0 立项验证 ✅

- [x] 可行性调研（cvaos-decomp 100% 字节匹配反编译，MIT）
- [x] `make check` 字节匹配验证通过（美版 SHA-1 `abd71fe0…`）
- [x] 中文 ROM 底版确认（基于**日版**，A2CJ）
- [x] 硬件层工作量清单

## M1 跑起来 🔄

### 编译与链接 ✅
- [x] devkitPro 工具链（devkitARM 16.1.0 + libctru）
- [x] 266 个 C 文件 99.6% 编译通过（21 处修复）
- [x] 内存映射 + port 层骨架（8 个 GBA 缓冲区）
- [x] 28+ 个 IWRAM/EWRAM 全局定义
- [x] 11 个 BIOS SWI HLE
- [x] 33 个 m4a 音频 stub + 中断 stub
- [x] 1558 个资产符号自动重映射
- [x] **成功链接产出 `.3dsx`**

### 运行时 🔄（真机已跑进游戏循环）
- [x] 真机加载 `.3dsx` + ROM（验证加载链路）
- [x] 启动序列（音频/SRAM/存档）崩溃全部修复（stub）
- [x] 修复 DMA 计数语义 bug（0 → 0x10000）
- [x] 软件 PPU 渲染 + citro2d 显示到上屏
- [x] VBlank 游戏循环驱动
- [x] **游戏进入实体更新循环（敌人 AI 已开始跑）**
- [ ] 输入映射（3DS 按键 → GBA 寄存器）
- [ ] ❗ **指针重映射崩溃**（函数指针 vs 数据指针未区分，详见 `docs/DEBUGGING_REVIEW.md`）

## M2 双屏 + 中文 ⬜

- [ ] 下屏城堡地图 / 完成度
- [ ] 下屏魂图鉴 / 敌人图鉴 / 装备
- [ ] 简体中文下屏 UI
- [ ] 中文剧情文本（⚠️ 汉化基于日版，需以美版为基线重新注入）

## M3 打磨发布 ⬜

- [ ] [profile34 已接入 Sappy 子集和 NDSP](../docs/M1.4-AUDIO.md)，profile34 已完成实机测帧，profile35 待复测
- [ ] SRAM 存档
- [ ] QoL（快速过场、敌人 HP/弱点、即时存档、随机化）
- [ ] CIA 打包 + GitHub Release 发布

---

## 当前阻塞（下一步）

**指针重映射**：`.data` 段的 `0x08xxxxxx` 需区分「数据指针」和「函数指针」，分别映射到 `gRom+偏移` 和原生函数。当前「dumb remap」把函数指针也错改了，导致真机跳进 ROM 数据崩溃（`0xD96077FA`）。

详细复盘、根因分析、排查线索见 **`docs/DEBUGGING_REVIEW.md`**。

## 关键产物路径

| 项 | 路径 |
|---|---|
| 移植工程 | `3ds/`（`make` 产出 `.3dsx`） |
| 游戏源码 | `3ds/src/`（266 C 文件） |
| port 层 | `3ds/port/`（9 文件，含 port_ppu.c / port_rom.c） |
| 资产映射脚本 | `3ds/gen_asset_offsets.py` |
| 调试复盘 | `docs/DEBUGGING_REVIEW.md` |
| 文档 | `docs/` |

## 关键结论

- **美版 ROM**：SHA-1 `abd71fe01ebb201bcc133074db1dd8c5253776c7`
- **中文 ROM**：基于日版，M2 需以美版为基线重新汉化
- **硬件层**：PPU/m4a/DMA/BIOS 均 GBA 通用，可复用 Project Picori（GPL-3.0）
- **当前状态**：能链接、能加载、能进游戏循环，但指针重映射崩溃阻塞出画面
