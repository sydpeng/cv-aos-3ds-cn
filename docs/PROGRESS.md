# 进度复盘 / Progress Handoff

## 2026-12-14 交接 · profile17–27

**当前停在 M1.2。** profile24 实机已通过 8 个传送点及全部出房战斗，关闭 19 号转储。保留 profile16 作为早期性能对照。profile25 实机回归通过，profile26 换房、区域名和明暗过渡实机通过。profile27 三组战斗已完成 Azahar 回放，待实机对照。

| 版本 | 当日结果 |
|---|---|
| 17–18 | 优化仿射背景、窗口、亮度和水面混色。Azahar 地下水域样本从 29.9 提升到 59.8 FPS，Legion 完整外壳近身样本从 53.6–54.4 提升到 59.8 FPS。实机水面和连续换房正常，未测全程帧率 |
| 19–21 | 实机确认 6 艘船均可站立，Legion、Death、Graham、Chaos 和 Creaking Skull 均可击杀。大骷髅实机只掉回复球，守护魂入库、装备和发动由 Azahar 对照验证 |
| 22 | 校验 136 条物品记录、3 张图标表和 8 个传送目的地。实机固定道具、装备图标和 SELECT 原版圆形定位通过 |
| 23–24 | 独立包临时激活 8 个点并隔离存档。修复斗技场出门加载 Skull Millione 的崩溃。实机 8 间传送房出门后怪物加载和战斗均正常 |
| 25 | 优化传送室窗口混色和 BG3 绘制，修复 8bpp 背景越界读取。Azahar 斗技场到达动画采样由 19.9–29.9 提升至 59.8 FPS。实机传送包的传送问题已解决，正式版地下水道水面效果和移动平台均正常，未记录实机 FPS |
| 26 | 优化 4bpp 背景和全屏淡变终点。Azahar 1410 帧中 Work 超时从 2 帧降至 0 帧，区域名完整显示，实机回归通过 |
| 27 | Legion 近身、普通走廊及加压走廊每版共 3430 帧。两版均无 Work 超时，完整外壳近身平均耗时 11.63 → 11.07 ms |

### 下次从这里继续

1. 12 月 15 日先核对 profile27 的实机反馈。正式版和独立战斗包已写入 SD 卡并校验。按 Legion 完整外壳近身、普通走廊、加压走廊分别记录表现，优先复现异常，再结合下屏 FPS、Work、Peak 判断是否需要继续优化。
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
