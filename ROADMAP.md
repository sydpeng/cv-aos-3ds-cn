# 路线图 / Roadmap

> 里程碑说明：每个里程碑都有明确的「完成标准」。打勾项为已完成。

## M0 — 立项验证（1–2 周）

目标：确认技术路线可行，消除最大的两个未知数。

- [ ] Clone [LoadsOfBytes/cvaos-decomp](https://github.com/LoadsOfBytes/cvaos-decomp)，跑通 `make check`，确认能逐字节还原美版 ROM（SHA-1 `abd71fe01ebb201bcc133074db1dd8c5253776c7`）
- [ ] **确认中文 ROM 的版本归属**：调查现有的《晓月圆舞曲》汉化补丁基于美版还是日版（决定「读中文 ROM 文本」路线是否可行）。见 [docs/chinese-rom.md](docs/chinese-rom.md)
- [ ] 通读 [EstebanPdN/zelda-tmc-3ds](https://github.com/EstebanPdN/zelda-tmc-3ds) 的 `platform/3ds` 与 `port/` 结构，摸清「GBA→3DS 硬件层」要做哪些事
- [ ] 确认 3DS 工具链（devkitARM + ctrulib + makerom/bannertool）就绪

**完成标准**：能回答「中文 ROM 走哪条路」+「硬件层工作量清单」。

## M1 — 跑起来（2–6 周）

目标：让游戏在 3DS 上以**原生代码**跑起来，先不追求中文和双屏。

- [ ] 搭建 3DS 构建工程，把 cvaos-decomp 的 C 源码编译为 3DS ARM 目标
- [ ] 实现最小 GBA→3DS 硬件层：上屏出画面、PPU 基本渲染、按键输入、进游戏
- [ ] 音频（m4a/Sappy）基本播放
- [ ] SRAM 存档读写（映射到 SD 卡）

**完成标准**：能从标题界面进入游戏、操作角色、画面音频基本正常（无需中文/双屏）。

## M2 — 双屏 + 中文（4–8 周）

目标：复刻 frilxy 模式的核心价值。

- [ ] 下屏 UI：城堡地图（完成度）、魂图鉴、敌人图鉴、装备/状态
- [ ] 下屏简体中文界面、字体（参考 Fusion Pixel / GNU Unifont 的授权方式）
- [ ] 读取玩家自备中文 ROM 的剧情文本，按哈希识别 ROM、区分原版/汉化存档
- [ ] 独立存档（原版与汉化版分开）

**完成标准**：中文剧情 + 中文下屏地图/图鉴 + 触屏交互，可用 FBI 安装的 CIA。

## M3 — 打磨与发布（4–8 周）

目标：把「现代游玩体验」做足。

- [ ] 显示方式：宽屏 / 点对点 / 模糊 / 双线性，可选裸眼 3D 景深
- [ ] QoL：快速过场、敌人 HP/弱点、即时存档、回溯、加速（参考 AriaRecomp 挑高性价比项）
- [ ] 种子化随机化模式（魂/敌人/道具），独立存档
- [ ] CIA 打包、应用内更新器、诊断导出（L+R+A）
- [ ] Release 发布 + 安装说明 + 常见问题

**完成标准**：正式版 CIA 发布，包含上述核心 QoL 与中文双屏体验。
