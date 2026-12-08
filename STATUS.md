# 项目进度 / Status

> 最后更新：2026-12-08
> 项目：《恶魔城 晓月圆舞曲》Nintendo 3DS 原生双屏移植（简体中文）
> 仓库：https://github.com/sydpeng/cv-aos-3ds-cn

## 总体进度

```
M0 立项验证  ✅ 完成
M1 跑起来    🔄 进行中（已出画面，PPU 渲染细节校准中）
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

### 运行时 🔄（已出画面）
- [x] 真机加载 `.3dsx` + ROM（验证加载链路）
- [x] 启动序列（音频/SRAM/存档）崩溃全部修复（stub）
- [x] 修复 DMA 计数语义 bug（0 → 0x10000）
- [x] 软件 PPU 渲染 + 显示到上屏（raw-gfx 绕开 citro2d 着色器模拟 bug）
- [x] VBlank 游戏循环驱动（gspWaitForVBlank 60Hz 同步）
- [x] **游戏进入实体更新循环（敌人 AI 已开始跑）**
- [x] LZ77 解压修复（无限循环 + 长度字段 1→4 位）
- [x] gRom 指针重映射：精确扫 `.rodata` 区域（0x0E0334-0x4F0B14），避开图形假阳性
- [x] PPU 重构：text/affine/bitmap 三种 BG 独立渲染 + 多 screen block 寻址 + 优先级 + 仿射逆映射
- [x] **上屏显示游戏画面（Konami 标志/标题可见）**
- [ ] 输入映射（3DS 按键 → GBA 寄存器）
- [ ] 仿射变换细节校准 / HBlank 动态修改 / 窗口与颜色混合

## M2 双屏 + 中文 ⬜

- [ ] 下屏城堡地图 / 完成度
- [ ] 下屏魂图鉴 / 敌人图鉴 / 装备
- [ ] 简体中文下屏 UI
- [ ] 中文剧情文本（⚠️ 汉化基于日版，需以美版为基线重新注入）

## M3 打磨发布 ⬜

- [ ] 音频（接 agbplay 核心替代 m4a stub）
- [ ] SRAM 存档
- [ ] QoL（快速过场、敌人 HP/弱点、即时存档、随机化）
- [ ] CIA 打包 + GitHub Release 发布

---

## 当前阻塞（下一步）

**PPU 渲染细节**：画面已能显示游戏内容（Konami 标志/标题可见），但仿射背景的旋转缩放、同优先级覆盖、HBlank 动态修改、窗口与颜色混合仍需校准。排查顺序见 `3ds/WORKFLOW.md`。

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
