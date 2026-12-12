# 项目进度 / Status

> 最后更新：2026-12-12
> 项目：《恶魔城 晓月圆舞曲》Nintendo 3DS 原生双屏移植（简体中文）
> 仓库：https://github.com/sydpeng/cv-aos-3ds-cn

## 总体进度

```
M0 立项验证  ✅ 完成
M1 跑起来    🔄 进行中（Azahar 已验证换房和僵尸战斗）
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
- [x] Azahar 中从标题、存档槽、姓名输入进入首个可操作房间，验证移动与跳跃
- [x] 向右进入 Castle Corridor，验证僵尸接触扣血、武器命中和伤害显示
- [x] HBlank 逐扫描行滚动（标题/菜单波浪滚动）
- [x] 窗口与颜色混合（window 0/1 + OBJ 窗口 + alpha/brighten/darken）
- [x] New3DS 加速 + HOME 挂起恢复(aptHook) + SRAM 存档读写
- [x] L+R+A 一键取证调试工具
- [ ] 仿射变换细节校准（真机/模拟器验证旋转缩放是否正确）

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

## 当前验证范围与待办

Azahar 2127.1 已验证美版 ROM 从新游戏到 Castle Corridor 首场战斗。后续房间、其他敌人及武器、3DS 真机上的同一路线仍待复测。下屏目前显示调试信息。音频、持久存档和中文双屏界面的进度见 M2、M3。

回归命令为 `make -C 3ds -j8 check`。人工复测步骤及故障记录见[调试复盘](docs/DEBUGGING_REVIEW.md)。

## 关键产物路径

| 项 | 路径 |
|---|---|
| 移植工程 | `3ds/`（`make` 产出 `.3dsx`） |
| 游戏源码（反编译） | `3ds/src/`（266 C 文件）+ `3ds/include/` |
| 平台层 | `3ds/port/`（9 文件，含 port_ppu.c / port_rom.c） |
| 3DS 前端 | `3ds/frontend/`（main_3ds.c / rom_loader.c / debug_tools.c） |
| 资产映射脚本 | `3ds/gen_asset_offsets.py` |
| 调试复盘 | `docs/DEBUGGING_REVIEW.md` |
| 文档 | `docs/` |

## 关键结论

- **美版 ROM**：SHA-1 `abd71fe01ebb201bcc133074db1dd8c5253776c7`
- **中文 ROM**：基于日版，M2 需以美版为基线重新汉化
- **硬件层**：PPU/m4a/DMA/BIOS 均 GBA 通用，可复用 Project Picori（GPL-3.0）

## 决策日志（为什么这么做，带日期）

> 原则：每个「为什么」记一条，避免以后重复踩同一个坑。新决策追加在末尾。

- **2026-12-08** 上屏显示用 **raw-gfx 直接写帧缓冲**（`gfxGetFramebuffer` + 90° 旋转 LUT），不用 citro2d：citro2d 在 Azahar 模拟器上 clear 正常但任何 shader draw（含纯色矩形）都不渲染，是模拟器着色器 bug；raw-gfx 稳定且真机/模拟器通用。
- **2026-12-08** 指针重映射分两段：**构建期** `patch_rom_pointers.py`（ELF 的 .data/.rodata，12 函数指针 + 152 数据指针）+ **运行时** `remap_rom_pointers()`（只扫 gRom 的 .rodata 区域 0x0E0334-0x4F0B14，20001 数据表指针）。原因是盲扫整个 gRom 会把图形压缩数据里的假阳性也重映射，导致花屏。
- **2026-12-08** 中文 ROM 底版基于**日版（A2CJ）**，但反编译基线是**美版**，所以 M2 汉化需以美版为基线重新注入中文文本。
- **2026-12-10** 开发知识用 **skill 文档**沉淀（`GBA_SKILL.md` / `DEVELOPMENT_SKILL.md`），不靠聊天记录记忆。
- **2026-12-12** 文档采用**单一事实来源**原则（学 tinaut1986/zelda-tmc-3ds 的 CLAUDE.md）：进度→根 STATUS.md、工作流→WORKFLOW.md、复盘→docs/DEBUGGING_REVIEW.md、bug→GitHub issue。
- **2026-12-12** 代码注释用**中文为主、关键术语保留英文**的方式（如「仿射 BG 的 P 矩阵（屏幕→纹理）」），与仓库文档风格一致。
- **2026-12-12** 参考项目优先顺序：tinaut1986/zelda-tmc-3ds（UI/渲染/调试工具/工作流范本）→ EasyRPG/DoomRPG 3DS → citro2d 官方示例。
