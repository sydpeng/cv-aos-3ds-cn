# 进度复盘 / Progress Handoff

> 2026-12-13 交接请先读[当前进度](../STATUS.md)、[复盘与排障](DEBUGGING_REVIEW.md)和[下一步计划](../ROADMAP.md)。实机基线为 profile14，M1.1 P0 六项通过。profile15–16 的 [Boss 回归](BOSS_REVIEW.md) 已完成两轮 Azahar 定点测试。下次从 profile16 实机复测和 M1.2 固定路线计时开始。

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
