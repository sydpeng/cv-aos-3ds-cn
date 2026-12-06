# M1 阶段 1 行动方案：让 cvaos-decomp 用 devkitARM 编译通过

> 日期：2026-12-06。依据：通读 [zelda-tmc-3ds](https://github.com/EstebanPdN/zelda-tmc-3ds) 源码（ARCHITECTURE.md / DECOMP-ONBOARDING.md / DEVELOPMENT.md）+ 检查 cvaos-decomp 的寄存器/内存访问方式。

## 一、核心架构认知（最重要）

zelda-tmc-3ds 是 **「双构建」(dual-build)** 架构，同一份 C 源码产出两个完全不同的二进制：

| 构建目标 | 编译器 | 硬件层 | 产出 |
|---|---|---|---|
| ROM 构建（`xmake rom`） | agbcc + arm-none-eabi | GBA 真机直访 | 逐字节匹配的 .gba |
| 原生构建（3DS/PC） | devkitARM / 宿主编译器 | port 层（软件 PPU、音频、stub） | .3dsx / 可执行文件 |

**关键缝（seam）**：用 `#ifdef` 守卫（zelda-tmc-3ds 叫 `PC_PORT`）区分两套硬件访问——ROM 构建走 GBA 寄存器直访，原生构建走 port 层重定向。同一份 `.c` 两种都满足。

**对 AoS 的含义**：cvaos-decomp 现在只有「ROM 构建」。我们要给它加一个「3DS 原生构建」，等价于把 Project Picori 为《缩小帽》做的事，对《晓月》做一遍。

## 二、关键正面发现（降低了难度）

检查 cvaos-decomp 的寄存器/内存访问，发现它**高度集中**，不需要满世界改 C：

| 机制 | 文件 | 原生构建时 |
|---|---|---|
| 寄存器基址 `REG_BASE=0x04000000` | `include/gba/memory.h` | 改成指向「寄存器影子数组」 |
| 寄存器名 `REG_DISPCNT` 等 | `include/gba/display.h` | 换成原生定义 |
| 内存基址 `EWRAM_BASE/IWRAM_BASE/ROM_BASE` | `include/gba/memory.h` | 指向真实 RAM 缓冲区 `gEwram[]/gIwram[]` + 载入的 ROM |
| 读写宏 `READ_16/WRITE_16` | `include/io.h` | 路由到 port 层 |
| 地址绑符号 `CAST_TO_ARRAY(...EWRAM_BASE+0x1000)` | `include/macros.h` | 重定向到缓冲区偏移 |

**这跟 Project Picori 的做法完全一致**（`gEwram[]/gIwram[]` + `Port_ReadU16/U32` 间接访问）。所以阶段1的「硬件重定向」主要是改这几个头文件，而不是逐个文件改。

## 三、阶段 1 目标

让 cvaos-decomp 的 C 源码用 **devkitARM (GCC 16)** 编译 + 链接成一个 `.3dsx`。**不要求能运行、不要求画面**——用 stub 顶替所有 GBA 专属部分。目的是先打通「C 源码 → 3DS 目标」这条编译链路。

## 四、阶段 1 具体步骤

1. **清理**：`src/` 下的 `.s`/`.o` 是 agbcc 构建产物（非源码），`make clean` 清掉。
2. **新建 3DS 工程骨架**：用 `3ds_rules` 模板建一个空目标，能链出 `.3dsx`（已会用）。
3. **接入 C 源码**：把 cvaos-decomp 的 `src/**.c` 加进 3DS 目标（devkitARM 编译，**不用 agbcc**），定义 `AOS_3DS` 宏（对应 `PC_PORT`）。
4. **硬件重定向（核心）**：改写 `include/gba/memory.h`、`display.h`、`io.h`、`macros.h`，把寄存器/内存访问路由到影子缓冲区和 port 层。
5. **asm 符号写 stub**：
   - `crt0.s`、`rom_header.s`：不需要（用 3DS 启动）
   - `libagbsyscall.s`（BIOS SWI）：HLE 成 C 函数（memcpy/memset/解压/中断等待等）
   - `m4a0.s`（音频核心）：先空 stub
   - 精灵绘制 ARM 代码（`.s`）：先空 stub
   - `arm_callbacks.s`、`sound_data.s`：stub
6. **修 agbcc 习惯**（编译错误逐个清）：C89 声明前置、`bool32`、多字符常量、位域打包、agbcc 特定写法。
7. **链接成功**：所有符号解析 → 产出 `.3dsx`（哪怕运行黑屏也算达成阶段1）。

## 五、风险与难点（诚实）

- 直接寄存器/内存访问点虽然集中在头文件，但**数量可能不少**，需逐个核对；
- asm stub 的数量与复杂度未知（m4a0 音频核心最硬）；
- 编译错误可能成百上千，需逐个修（AI 可大幅加速这个环节）；
- **整体规模**：这是「Project Picori 版晓月」，预计数月的工程，阶段1只是第一步。

## 六、参考

- [zelda-tmc-3ds docs/ARCHITECTURE.md](https://github.com/EstebanPdN/zelda-tmc-3ds/blob/main/docs/ARCHITECTURE.md)
- [zelda-tmc-3ds docs/DECOMP-ONBOARDING.md](https://github.com/EstebanPdN/zelda-tmc-3ds/blob/main/docs/DECOMP-ONBOARDING.md)
- 本地克隆：`~/Documents/deepseek-harness/default-workspace/zelda-tmc-3ds-ref/`（工作区）
- cvaos-decomp：`~/Documents/aos-build/cvaos-decomp/`（重点是 `include/gba/`、`include/io.h`、`include/macros.h`）

## 七、建议的第一个动作

阶段 1 步骤 2+3 起步：搭一个 3DS 目标，先只编译**一个** cvaos-decomp 的 C 文件（比如 `src/main.c`），看看 devkitARM 报什么错，用报错清单来摸清「原生化」到底要改多少。摸清后再批量推进。
