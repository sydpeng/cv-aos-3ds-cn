# M0 环境准备与验证手册

> 目标：确认技术路线可行，消除两个最大未知数——
> ① `cvaos-decomp` 能否逐字节还原美版 ROM；② 中文 ROM 基于哪个版本。
> 完成标准见文末 checklist。

## 你的机器现状（2026-12-05 实测）

| 项 | 状态 |
|---|---|
| 系统 | macOS 26.6.2，Apple Silicon（arm64） |
| 已装 | brew、docker、make、g++(clang)、python3、git |
| 未装 | arm-none-eabi 工具链（`binutils-arm-none-eabi`） |

cvaos-decomp 官方只声明「在 Linux (Debian) 测试通过」。你在 macOS arm64 上，**推荐用 Docker 跑 Linux 容器**，最贴合上游环境、最不容易踩坑。

---

## 任务一：验证反编译能逐字节还原 ROM

### 第 0 步：准备 ROM（关键，且绝不入库）

你需要一份**自己合法转储**的 `Castlevania - Aria of Sorrow (USA)` ROM：

- 大小 **8,388,608** 字节；Game code `A2CE`
- 正确 ROM 的 SHA-1 应为 `abd71fe01ebb201bcc133074db1dd8c5253776c7`
- 把它改名为 `cvaos_us_baserom.gba`

校验：

```bash
shasum -a 1 cvaos_us_baserom.gba
# 期望输出: abd71fe01ebb201bcc133074db1dd8c5253776c7  cvaos_us_baserom.gba
```

> 若不一致，说明不是 USA v1.0，反编译会对不上，需换正确版本的 ROM。

### 第 1 步：准备 Docker 构建镜像

在 `cvaos-decomp` 的**上级目录**（例如 `~/Documents/`）新建 `Dockerfile`：

```dockerfile
FROM debian:bookworm

RUN apt-get update && apt-get install -y --no-install-recommends \
        build-essential binutils-arm-none-eabi git make python3 \
        flex bison libgmp-dev libmpfr-dev libmpc-dev texinfo \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /work
RUN git clone https://github.com/jiangzhengwenjz/agbcc
```

构建（Apple Silicon 上指定 amd64 平台，以兼容 GCC 2.95 的构建）：

```bash
docker build --platform linux/amd64 -t cvaos-build .
```

> 先确认 Docker Desktop 已启动：`docker info` 能正常输出即可。
> 若 amd64 模拟偏慢，可在 Docker Desktop 设置里开启
> 「Use Rosetta for x86/amd64 emulation」提速。

### 第 2 步：获取反编译源码 + 放入 ROM

```bash
git clone https://github.com/LoadsOfBytes/cvaos-decomp
# 把第 0 步的 cvaos_us_baserom.gba 放进 cvaos-decomp/ 根目录
```

### 第 3 步：在容器里构建 + 校验

```bash
docker run --platform linux/amd64 -it --rm \
  -v "$(pwd)/cvaos-decomp:/work/cvaos-decomp" \
  cvaos-build
```

进入容器后依次执行：

```bash
cd /work/agbcc && ./build.sh && ./install.sh /work/cvaos-decomp
cd /work/cvaos-decomp
(cd tools/preproc && make)
make extract     # 首次必做：从 baserom 提取 data/
make -j          # 构建 cvaos_us.gba
make check       # 校验 SHA-1，通过即证明逐字节还原
```

**通过标准**：`make check` 无报错，生成的 `cvaos_us.gba` 与 baserom 完全一致（SHA-1 `abd71fe0…`）。

### 备选：原生 macOS 路线（不推荐首选）

```bash
brew install arm-none-eabi-binutils
git clone https://github.com/jiangzhengwenjz/agbcc
cd agbcc && ./build.sh && ./install.sh /path/to/cvaos-decomp
```

> ⚠️ agbcc 编译的是 GCC 2.95 老编译器，在 Apple Silicon 上原生构建**可能失败**。
> 失败就回 Docker，别在原生路线上死磕。

---

## 任务二：确认中文 ROM 基于哪个版本

这决定「读玩家中文 ROM 文本」路线是否成立（美版反编译只匹配美版代码布局）。

1. 找汉化补丁：
   - [romhacking.net](https://www.romhacking.net/) 搜 "Aria of Sorrow"
   - gbatemp、[火花天龙剑](http://bbs.fireemblem.net/read.php?tid=11701) 等汉化论坛
2. 读补丁说明，确认它打的底版是 **USA** 还是 **JPN**（或欧版）。
3. 拿到补丁后，打到一个 USA ROM 上，记录 SHA-1。
4. 判断：
   - 补丁能直接打在 USA ROM 上、代码段不变 → 走「读玩家中文 ROM 文本」路线 ✅
   - 基于日版 → 代码布局不同，需重新评估（文本指针/编码要另做处理）
5. 结论写进 [docs/chinese-rom.md](docs/chinese-rom.md)。

---

## 完成标准（M0 判定）

- [ ] `make check` 通过（字节匹配）
- [ ] 中文 ROM 的底版版本已确认，并写入 `docs/chinese-rom.md`
- [ ] 已通读 `EstebanPdN/zelda-tmc-3ds` 的 `platform/3ds` 结构，列出「硬件层工作量清单」
