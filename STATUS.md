# 项目进度 / Status

> 最后更新：2026-12-13
> 项目：《恶魔城 晓月圆舞曲》Nintendo 3DS 原生双屏移植（简体中文）
> 仓库：https://github.com/sydpeng/cv-aos-3ds-cn

## 总体进度

```
M0 立项验证  ✅ 完成
M1 跑起来    🔄 进行中（profile14 实机 P0 六项通过，profile16 待实机回归，M1.2 已有模拟器初测）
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
- [x] 启动、输入和游戏循环可运行，音频暂用占位实现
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
- [x] New3DS 加速
- [x] M1.1（P0）3DS HOME 挂起与恢复。实机探索、战斗及装备和魂菜单往返正常。
- [x] SRAM 主档与快速档读写、写后核对、备份及失败回滚
- [x] L+R+A 一键取证调试工具
- [ ] 仿射变换细节校准（真机/模拟器验证旋转缩放是否正确）
- [ ] M1.3 上屏裸眼 3D 技术验证（尚未实现）。建立 2D 性能基线后，在实机验证滑块、分层视差和关闭 3D 后的表现，记录帧耗时和可行性结论。详见[路线图](ROADMAP.md#m13-裸眼-3d-技术验证)。
- [ ] M1.4 接入基础音频并复测帧耗时

## M2 双屏 + 中文 ⬜

- [ ] 下屏城堡地图 / 完成度
- [ ] 下屏魂图鉴 / 敌人图鉴 / 装备
- [ ] 简体中文下屏 UI
- [ ] 中文剧情文本（⚠️ 汉化基于日版，需以美版为基线重新注入）

## M3 打磨发布 ⬜

- [ ] 根据 M1.3 实测结果开展全场景景深调校与兼容性回归
- [ ] 音频兼容性与性能调校
- [ ] 断电恢复、多槽复制与删除、通关档兼容性回归
- [ ] QoL（快速过场、敌人 HP/弱点、即时存档、随机化）
- [ ] CIA 打包 + GitHub Release 发布

---

## 当前验证范围与待办

| 基线 | 验证环境 | 已确认结果 |
|---|---|---|
| profile11 | Azahar，正常游戏路线 | 拾取 Grave Keeper 后经蝙蝠房间水道左门、红色走廊进入地下水域，可移动和战斗 |
| profile12 | 3DS 实机 | 击败怪物，拾取并更换装备、获取并装备魂后存档，完全退出再读档，装备、魂和怪物图鉴一致 |
| profile12 | Azahar 冷启动 | 女神像主档可反复读取，SLEEP 快速档读后清除，主档保留 |
| profile13 | Azahar 2127.1 定点测试包 | Skull Archer 箭矢命中扣血。地下水域第 1 号房间通过 6 个移动平台，向左换房后可攻击 |
| profile14 | 主机单测与 Azahar 模拟事件 | 4 轮 HOME/休眠单测及关闭分支通过。Azahar 独立测试包模拟挂起 5 次，期间帧计数和游戏计时不变。实机存档副本可普通保存、快速保存和冷启动读取快速档，主槽保留，装备、魂和记录区一致 |
| profile14 | Azahar 正式包 | 可读原有 profile12 主档，从存档室返回蝙蝠房间，攻击、开关菜单、后撤正常 |
| profile15 | Azahar 定点测试 | 大骷髅、大铠甲、大石像恢复关节动作。大石像投石运行至姿势 29 |
| profile16 | Azahar 分场回归 | 追加 9 场。确认死神换武器、Legion 拆壳、Graham 变身、Chaos 换房及 Julius 挥鞭。详见 [Boss 回归与性能样本](docs/BOSS_REVIEW.md) |

**profile16 候选版本**　代码提交 `77eed18`，3DSX 的 SHA-256 为 `d109b41870d10d4ba6afeb9c2ea4e31f6b57b4d28b29aadce2647b41a5c5a7de`。通过链接数据检查和七组主机测试。正式包不含定点出生、补血或注入伤害的测试钩子。尚未写入 SD 卡或完成实机验证。

**profile13 构建记录**　源码提交 [6a8b7d5](https://github.com/sydpeng/cv-aos-3ds-cn/commit/6a8b7d50853f1d6f322631d1cea82632c6742baa)，本次 3DSX 的 SHA-256 为 `2fc9cb482b2662212baaf75cdfa2c598c638ce45be17e19cfe3f48a777a1976b`。

**profile14 实机回归通过（6/6）**　3DSX 的 SHA-256 为 `755dddec7d22417a06504d6911da3fbd777cb342fcb134577bda202ac39b00fa`。

| 实机复测场景 | 玩家确认的结果 |
|---|---|
| 探索中按 HOME | 停留约 30 秒后正常返回 |
| 怪物攻击期间按 HOME | 返回后能继续战斗 |
| 装备、魂器菜单 | 反复往返 HOME 正常 |
| 存档兼容性 | 保存、完全退出并重新启动后读档正常 |
| Skull Archer | 箭矢可见，命中造成伤害 |
| 地下水域 | 移动平台正常，经过第 17 号转储对应的原崩溃位置未再崩溃 |

**当前边界**　profile13 定点包仅修改内存出生位置并禁写存档。profile14 模拟事件包使用独立存档副本。正式包不含上述测试入口。静态检查覆盖过 12 个区域、343 个房间和 725 条普通出口，尚未跑完全流程。实机流畅度有改善，窗口、明暗、区域名和水面等场景仍需按硬件测帧，未确认全程 60 FPS。

[构建与存档](platform/3ds/README.md) · [故障复盘与避坑](docs/DEBUGGING_REVIEW.md) · [复测优先级与验收条件](ROADMAP.md)

## 关键产物路径

| 项 | 路径 |
|---|---|
| 移植工程 | `3ds/`（`make` 产出 `.3dsx`） |
| 游戏源码（反编译） | `3ds/src/`+ `3ds/include/` |
| 平台层 | `3ds/port/`（含 port_ppu.c、port_rom.c、save_store.c） |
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

- **2026-12-13** 原生回调由链接器解析，已知 ROM 数据表按范围转换。旧的 ELF 链接后改写方案已停用。存档在游戏完成写入时提交到 SD 卡，避免依赖主循环退出。
