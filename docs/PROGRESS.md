# 进度复盘 / Progress Handoff

## 2026-12-20 · M1.4 正式验收

[profile35 复盘](M1.4-AUDIO.md)与[实机原始日志](profile35-hardware.txt)已归档。音乐、动作音效、场景切曲及 HOME 与合盖恢复四项通过。补齐中档插值后，41,400 帧无工作超时、长帧、DSP 丢帧、音频错误或队列耗尽。保留 `8f421d3` 作为 M1 整体回归基线。

### 下一步 · M1 收尾

1. 用独立存档副本串联标题、读档、战斗、换房、菜单、挂起、存档及重启读档。对照参考画面检查仿射精灵与 HUD。
2. 补测 SLEEP 快速档单次消费、主档重读及备份恢复。按[路线图](../ROADMAP.md)复核重点敌人、Boss 奖励与重入，标明未覆盖场景。
3. 汇总阻塞问题并确认 M1 整体验收范围。进入 M2 后先明确下屏地图、菜单及中文资源分工，START 菜单保持 2D。

## profile35 混音优化

[profile34 实机测帧与 profile35 回放](M1.4-AUDIO.md)已归档。profile34 九组均为 59.83 FPS，中档未触发插值。profile35 修正测帧覆盖、增加长帧与音频缓冲计数，两个包均已写卡校验。实机结果见上方验收记录。

## profile34 基础音频

[资源映射、Azahar 结果及实机步骤](M1.4-AUDIO.md)已归档。可玩版和测帧版已写入 SD 卡并逐字节校验。profile33 保留作音频接入前对照。该轮留下的中档插值覆盖缺口已在 profile35 补测。

## profile33 实机验收与交接

2026-12-18，M1.3 验收通过。左摇杆、蜡烛心形道具恢复 MP、标题景深、走廊射击、换房与明暗过渡均经实机确认。[三档日志](profile33-hardware.txt)与 SD 原件逐字节一致，九组共 41,400 帧无工作超时。详见[验收数据](../STATUS.md#profile33-实机验收)。

[M1.3 复盘](M1.3-REVIEW.md)记录了修复依据、验收范围与复测命令。下一步进入 M1.4 基础音频。保留 profile33 作为对照，复测中档插值负载、三档性能及 HOME 恢复。

### 左摇杆与心形道具

可玩版 cv_aos_profile33_stereo.3dsx 与测帧版 cv_aos_profile33_perf.3dsx 已写卡并核对。沿用 profile32 的标题和走廊检查步骤，三档回放写入 aos_profile33.log。测帧包使用脚本输入，摇杆请在可玩版测试。

- 左摇杆和十字键共用方向操作，支持斜向、方向加攻击和菜单选择。同轴冲突时十字键优先。HOME 或休眠返回时已推着的摇杆需先回中。主机输入测试和实机操作均通过。
- 普通蜡烛在苍真 MP 未满时可掉落心，满 MP 时可改掉金币。心恢复 MP，保留既有数值。Azahar 临时包在角色位置生成与蜡烛共用的 Pickup_CreateMana 道具，经碰撞拾取后，小心 MP 50→53，大心 50→65，接近上限 99→100，HP 始终 334/668。此验证未自动击碎蜡烛。实机可先消耗 MP 再打碎蜡烛，观察拾取瞬间的 MP 增量。

## profile32 标题与走廊复测

两个包已写入 NEW 3DS 的 3ds/ca_aos_3ds 目录，逐字节核对通过，待实机验证。profile31 仍为实机对照。

1. cv_aos_profile32_stereo.3dsx 沿用正常存档。观察日食动画，缓慢推动滑块再归零。检查 Logo、光标和文字是否清晰，跳过动画及自然淡出后选档应为 2D，读档进房后应恢复景深。
2. 在城堡走廊施放火球，检查命中位置、受击、往返换房、房间名和明暗过渡。复测 START 和 HOME 返回。
3. cv_aos_profile32_perf.3dsx 禁写存档。按零、中、最大档各完整运行一次，保留 SD 根目录 aos_profile32.log。固定路线不含标题，需另外观察标题动画流畅度。

## 2026-12-15 收工记录与下一步

M1.2 固定路线通过。M1.3 以 profile31 为实机对照，已确认滑块、视觉舒适度、存档提示、开关门、地下水域、START 和 HOME。见[问题与解决方案](DEBUGGING_REVIEW.md)及[三档计时](../STATUS.md#profile31-远景过渡试验)。

1. 下一轮先检查标题画面的背景、Logo、文字是否能独立分层，试做背景景深。文字和选择光标保持清晰，检查进出标题、归零及读档切换。START 暂停菜单继续保持 2D。
2. 补测城堡走廊射击轨迹与命中位置、连续换房及淡入淡出的图层稳定性。改动渲染后重复三档测帧，与 profile31 比较插值帧、工作峰值及超时数。
3. 记录适用范围与回退条件，完成 M1.3 验收后进入 M1.4 音频。全场景和多机型景深调校留到 M3。

独立待查项包括 player_core.c 的 statusEffectTimers 数组边界警告，以及 Cagnazzo、Lubicant、Boss 奖励与重入回归。保留现有存档和实机日志作为对照。

## profile31 实机复测

可玩版六项及三档测帧均通过，详见[实机结果](../STATUS.md#profile31-远景过渡试验)和[原始日志](profile31-hardware.txt)。以下步骤供复测使用。

1. 运行 cv_aos_profile31_stereo.3dsx，在城堡走廊慢推滑块再退回，检查背景跳动、模糊及最大档舒适度。Depth 仍显示粗档位。测试门开关、存档确认与取消、START 返回和水面。开始画面暂为 2D。
2. 运行 cv_aos_profile31_perf.3dsx，分别在零档、中间约 50%、最大档完整运行，期间保持滑块不动。测帧版禁写存档。SD 根目录 aos_profile31.log 中 fractional 统计实际分数插值帧，farPx 为最大远景视差。中档普通场景需确认 fractional 大于零。水域预期为零。

## profile30 实机复测

2026-12-15，两个测试包已写入 SD 卡 3ds/ca_aos_3ds/，保留 profile29 对照。profile30 已完成回归，详见[实机结果](../STATUS.md)。

1. 可玩版 cv_aos_profile30_stereo.3dsx 沿用正常存档。在城堡和地下水域分别从零档推至中档、最大档再回零。观察低档附近是否反复切换，记录下屏 Depth、舒适度和水域远景变化。普通区域前两档远景相同。检查水面、平台、菜单及 HOME 恢复。感觉不适即停止。
2. 测帧版 cv_aos_profile30_perf.3dsx 禁写游戏存档。启动前滑块归零，完整运行至自动退出。再将滑块推到最大，重新启动完成第二轮。两轮中途均不调滑块、不挂起。
3. SD 根目录 aos_profile30.log 追加每轮三行。零档应全部 stereo=0、depth=0、farPx=0。最高档预期 Julius、Water、Rooms 的 farPx 分别为 3、4、3。sliderMax 为场景内滑块采样峰值。与 profile29 对照工作耗时及超时帧数。

## profile29 裸眼 3D

2026-12-15，M1.3 首轮原型。上屏使用实体滑块，零档走单眼，非零分四档。下屏显示当前 Depth。使用 `make -C 3ds check-stereo` 构建并检查两个独立目标。

1. 可玩版 `cv_aos_profile29_stereo.3dsx` 对应 `3ds/build/stereo.3dsx`，读写原游戏存档。进入普通房间后按零、中、最大、零调滑块，注意远景方向、墙边露底、文字重影、主角和平台的相对位置。START 菜单及子页应保持 2D，在菜单内调整滑块并退出，检查是否恢复当前景深。另测 HOME 返回、换房、城堡入口和水面。
2. 测帧版 `cv_aos_profile29_perf.3dsx` 对应 `3ds/build/stereo_perf.3dsx`，禁写游戏存档。用同一掌机分别在零档、最大档完整运行一次，每次约 4 分钟或更长。每轮开始前调好滑块，中途不要动或挂起。两次结果追加到 SD 根目录 `aos_profile29.log`，请保留完整文件。profile28 已有的实机数据作为 2D 对照。
3. 在仓库根目录运行 `python3 3ds/tests/check_perf_log.py "/Volumes/NEW 3DS/aos_profile29.log"` 检查最后一轮。stereo 为该场景双眼绘制帧数，depth 为最高档位。剧情和切换会回到 2D，最大档回放应有部分帧为双眼。若全程为零，记录机型和下屏 Slider 或 2D only 提示。

[实机日志](profile29-hardware.txt)两轮共 27,600 帧，各场均为 59.83 FPS，工作超时为零。第一轮 Julius 有 29 帧启用 1 档，原因未确定。第二轮各场均达到过 4 档。详见[阶段数据](../STATUS.md)。

下一轮优先对比低、中档较小视差下的舒适度，保持 START 菜单、HUD 和水面在屏幕平面。单独检查地下水域远景分层。开机前将滑块推到底，复测 Julius 全程零档，若仍出现双眼帧，再检查零点输入和切档阈值。M1.3 暂不验收。

## profile28 实机测帧

2026-12-15，M1.2 固定路线实机验收通过。[实机日志](profile28-hardware.txt)记录 13,800 帧，三组均为 59.83 FPS，工作耗时峰值 8.28 ms。profile27 正式版继续用于正常游戏。profile28 是独立测试包，角色 30 级，受击后恢复 HP，自动补 MP，不链接游戏存档后端。不要用这个版本测试存档或正常难度。

1. 在 Homebrew Launcher 启动 `cv_aos_profile28_perf.3dsx`。保持与正常游戏一致的主机设置。约 4 分钟内无需按键，避免挂起或合盖。B + SELECT 可提前退出。
2. 自动依次进入浮空庭园 06 的 Julius 战、地下水域 01 的水面和双魂场景、城堡走廊 22 与 20 的往返战斗。走廊每次返回 22 后先向右移动，发动 Flame Demon 和 Buer，再向左离开。换房次数按房间定义变化统计。
3. 每个场景结束后向 SD 根目录 `aos_profile28.log` 追加一行。最后显示结果约 10 秒，按 A 可立即退出。若中途退出、写入失败或挂起导致帧数不足，重新完整运行一次。
4. 在仓库根目录检查日志，并记录主机型号及主观卡顿位置。示例挂载点为 `NEW 3DS`。

```sh
make -C 3ds check-perf-qa
python3 3ds/tests/check_perf_log.py "/Volumes/NEW 3DS/aos_profile28.log"
```

构建产物为 `3ds/build/perf_qa.3dsx`。检查脚本读取最后三行，核对顺序、帧数和场景覆盖。Work 为等待垂直同步前的每帧工作时间，maxWork 为其最大值，worst 为对应帧号，slow 统计 Work 超过 16.7 ms 的次数。Peak 含同步等待，正常同步时约 16.71 ms。日志能验证计时和场景状态，画面异常仍需实机观察。

### profile28 阶段交接

M1.3 上屏裸眼 3D 技术验证已启动。保留 profile28 作为 2D 对照，START 菜单保持 2D。另有 Cagnazzo、Lubicant、Boss 奖励与重入回归见[路线图](../ROADMAP.md)。

## 2026-12-14 交接 · profile17–27

**profile27 交接快照。** profile24 实机已通过 8 个传送点及全部出房战斗，关闭 19 号转储。保留 profile16 作为早期性能对照。profile25 实机回归通过，profile26 换房、区域名和明暗过渡实机通过。profile27 三组战斗已完成 Azahar 回放，12 月 15 日用户确认战斗及魂器优化实机回归通过。

| 版本 | 当日结果 |
|---|---|
| 17–18 | 优化仿射背景、窗口、亮度和水面混色。Azahar 地下水域样本从 29.9 提升到 59.8 FPS，Legion 完整外壳近身样本从 53.6–54.4 提升到 59.8 FPS。实机水面和连续换房正常，未测全程帧率 |
| 19–21 | 实机确认 6 艘船均可站立，Legion、Death、Graham、Chaos 和 Creaking Skull 均可击杀。大骷髅实机只掉回复球，守护魂入库、装备和发动由 Azahar 对照验证 |
| 22 | 校验 136 条物品记录、3 张图标表和 8 个传送目的地。实机固定道具、装备图标和 SELECT 原版圆形定位通过 |
| 23–24 | 独立包临时激活 8 个点并隔离存档。修复斗技场出门加载 Skull Millione 的崩溃。实机 8 间传送房出门后怪物加载和战斗均正常 |
| 25 | 优化传送室窗口混色和 BG3 绘制，修复 8bpp 背景越界读取。Azahar 斗技场到达动画采样由 19.9–29.9 提升至 59.8 FPS。实机传送包的传送问题已解决，正式版地下水道水面效果和移动平台均正常，未记录实机 FPS |
| 26 | 优化 4bpp 背景和全屏淡变终点。Azahar 1410 帧中 Work 超时从 2 帧降至 0 帧，区域名完整显示，实机回归通过 |
| 27 | Legion 近身、普通走廊及加压走廊每版共 3430 帧。两版均无 Work 超时，完整外壳近身平均耗时 11.63 → 11.07 ms |

### profile27 交接时的计划

1. 记录长时间连续战斗及换房的实机 FPS、Work 和 Peak，补齐 M1.2 性能数据。profile27 的实机反馈未包含逐帧计时。
2. 同机复测 Julius、地下水域，补测 Cagnazzo 和 Lubicant。先完成 2D 性能基线，再启动 M1.3。
3. M1.3 评估上屏裸眼 3D 的性能代价。START 暂停菜单及子页面保持 2D，检查文字重影及退出后的景深恢复。M2 下屏菜单迁移方案尚未定案。

在仓库根目录运行 `make -C 3ds check check-boss-qa check-warp-qa check-combat-qa`。正式版为 `3ds/cv_aos_3ds.3dsx`，战斗包为 `3ds/build/combat_qa.3dsx`，其他独立包为 `3ds/build/boss_qa.3dsx` 和 `3ds/build/warp_qa.3dsx`。实机包校验值和场景数据见[当前进度](../STATUS.md)，另见[排障记录](DEBUGGING_REVIEW.md)、[Boss 回归](BOSS_REVIEW.md)和[路线图](../ROADMAP.md)。

## 2026-12-05 历史快照

以下目录、分支和任务状态仅反映立项时的环境。
> 另见：[ROADMAP.md](../ROADMAP.md)（里程碑）、[docs/m0-setup.md](m0-setup.md)（环境手册）、[docs/feasibility.md](feasibility.md)（可行性）、[docs/chinese-rom.md](chinese-rom.md)（中文 ROM 调研）。

## 项目一句话

《恶魔城：晓月圆舞曲》Nintendo 3DS 原生双屏移植（简体中文），参考 zelda-tmc-3ds-cn 的「decomp 直编 + 自写硬件层」模式。

## 关键路径

| 项 | 路径 / 值 |
|---|---|
| 项目仓库（本地） | `~/Documents/cv-aos-3ds-cn`（已 `git init`，**尚未 push**） |
| 构建工作目录 | `~/Documents/aos-build` |
| Docker 镜像 | `cvaos-build:latest`（已构建成功，253MB） |
| 反编译源码 | `~/Documents/aos-build/cvaos-decomp`（已克隆） |

## 已完成 ✅

1. 可行性调研 → 可行，反编译已 100% 完成（[docs/feasibility.md](feasibility.md)）
2. 仓库骨架：README / ROADMAP / LICENSE(GPL-3.0) / THIRD-PARTY-LICENSES / .gitignore / docs/*
3. M0 环境手册（[docs/m0-setup.md](m0-setup.md)）
4. Docker 国内镜像加速已配置（Docker Engine → registry-mirrors）
5. Dockerfile 已创建（含 `ca-certificates`）
6. `cvaos-build` 镜像构建成功
7. `cvaos-decomp` 已克隆到 `~/Documents/aos-build/cvaos-decomp`
8. 中文 ROM 调研 → 汉化基于【日版】（[docs/chinese-rom.md](chinese-rom.md)）

## 当前卡点 ⏳（唯一阻塞）

**缺少原版美版 ROM**（`cvaos_us_baserom.gba`），导致 `make check` 无法进行。

需要的是未打补丁的 `Castlevania - Aria of Sorrow (USA)`：

- 大小 `8388608` 字节；游戏代码 `A2CE`
- SHA-1 `abd71fe01ebb201bcc133074db1dd8c5253776c7`

> ⚠️ 不是汉化 ROM（汉化基于日版 A2CJ，会校验失败）。合法获取：dump 自备卡带，或从已购《Castlevania Advance Collection》提取（仅个人备份）。

## 恢复后步骤（按顺序）

1. 获取美版 ROM，验证：
   ```bash
   stat -f%z "ROM.gba"        # 期望 8388608
   xxd -s 0xAC -l 4 "ROM.gba" # 期望 4132 4345 = A2CE
   shasum -a 1 "ROM.gba"      # 期望 abd71fe01ebb201bcc133074db1dd8c5253776c7
   ```
2. 改名放入：`cvaos_us_baserom.gba` → `~/Documents/aos-build/cvaos-decomp/`
3. 进容器构建 + 校验：
   ```bash
   cd ~/Documents/aos-build
   docker run --platform linux/amd64 -it --rm \
     -v "$(pwd)/cvaos-decomp:/work/cvaos-decomp" cvaos-build
   ```
   容器内依次执行：
   ```bash
   cd /work/agbcc && ./build.sh && ./install.sh /work/cvaos-decomp
   cd /work/cvaos-decomp
   (cd tools/preproc && make)
   make extract     # 首次必做，从 baserom 提取 data/
   make -j          # 构建 cvaos_us.gba
   make check       # 通过 = 逐字节还原成功
   ```
4. `make check` 通过 → M0 任务一完成。任务二（中文底版）已答：**日版**。剩下任务三：通读 zelda-tmc-3ds 的 `platform/3ds` 结构、列硬件层工作量清单。

## 命令速查

| 场景 | 命令 |
|---|---|
| 重建镜像（改了 Dockerfile） | `cd ~/Documents/aos-build && docker build --platform linux/amd64 -t cvaos-build .` |
| 拉镜像测加速是否可用 | `docker pull debian:bookworm` |
| 镜像源失效时换源 | 参考 [dongyubin/DockerHub](https://github.com/dongyubin/DockerHub) 实时列表 |

## 待办提醒（回来后）

- [ ] 获取并验证美版 ROM（唯一阻塞）
- [ ] `make check` 通过
- [ ] 把 `chinese-rom.md`、`PROGRESS.md` 最新版拷进项目（见下方 cp 命令）
- [ ] 项目 git 尚未提交/push（需先配 `user.name`/`user.email` 再 commit、关联 GitHub push）
