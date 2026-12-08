# 调试复盘 / Debugging Review — 2026-12-07

> 项目：《恶魔城 晓月圆舞曲》Nintendo 3DS 原生双屏移植（简体中文）
> 仓库：https://github.com/sydpeng/cv-aos-3ds-cn
> 本文记录 M1（跑起来）阶段「真机运行时调试」的进展、已修复问题、当前阻塞点与下一步计划。

---

## 一、今日进展（一句话总结）

**游戏已经能在真机 3DS 上跑起来了**：加载 ROM → 初始化 → 进入游戏循环 → **敌人 AI 开始更新**（翼骷髅、格雷厄姆等敌人都开始跑逻辑了）。离「稳定出画面」只差最后一步。

## 二、启动序列崩溃逐个击破（已修复）

| # | 崩溃点 | 根因 | 修复 |
|---|---|---|---|
| 1 | 对象函数指针全为 NULL | `Obj_InstallCallbacks` 没被调用（thumb 回调没装） | 正确调用 `Obj_InstallCallbacks()` |
| 2 | 音频 `StartSong` 解引用 NULL | m4a 数据表 stub 全为零 → `.info` 为 NULL | 音频子系统整体 stub（m4a.c + sound.c） |
| 3 | SRAM 跳转拷贝的代码 | GBA「把代码拷到 IWRAM 再跳转」技巧失效 | `SetSramFastFunc` 改为直接指向 C 函数 |
| 4 | save data 读取崩溃 | 同上（SRAM 子系统） | save_data.c 18 个函数 stub |

## 三、关键 bug 修复

### 1. DMA 计数语义错误（重要）
GBA DMA 的计数寄存器 16 位，**计数 0 表示 0x10000（65536）**，我最初写成了 0x4000（16384），导致 `DMA_FILL_32(EWRAM_BASE, 256KB)` 只清零了 64KB，剩下 192KB 是垃圾数据。

### 2. 下屏控制台不刷新
`main_3ds.c` 缺少 `gfxFlushBuffers()`，printf 文字写进缓冲但从未刷到 LCD。已修复。

### 3. ROM 路径
ROM 查找改为：先找 `.3dsx` 同级目录的 `aos.gba`，再回退 SD 根目录 `sdmc:/aos.gba`（参考缩小帽的布局）。

---

## 四、当前阻塞问题（❗ 求大神一起看）

### 症状
真机崩溃，崩溃转储里出现**确定性的垃圾指针 `0xD96077FA`**（多次崩溃一致）。反汇编 + addr2line 定位到 `WingedSkeleton_UpdateFly`（敌人 AI），但代码转储里的指令在我的 `.text` 里**根本不存在**——说明 CPU 实际上**跳进了 `gRom`（ROM 数据缓冲区）把 ROM 数据当代码执行**，撞到「未定义指令」异常。

### 根因（已定位）
`.data` 段里有原始 GBA ROM 指针 `0x08xxxxxx`，分两种：

| 类型 | 特征 | 正确处理 |
|---|---|---|
| **数据指针** | 偶数地址（4 字节对齐） | 改成 `gRom + 偏移` |
| **函数指针** | 奇数地址（bit0=1，THUMB） | 映射到**原生 C 函数**，绝不能指向 gRom |

我现在的做法是「dumb remap」：启动时遍历 `.data`，把 `0x08xxxxxx` 统一改成 `gRom + 偏移`。**这会把函数指针也错改成 gRom 偏移，游戏调用时就跳进 ROM 数据 → 崩溃。**

参考权威文档（GBANoCable《decomp → native port》）：
> *words that hold addresses of functions must be rewritten to native functions; a data description tells you which words are safe to treat that way*

即：**必须有一份「数据描述」标明 `.data` 里每个 4 字节字是「数据指针」还是「函数指针」**，分别处理。我现在缺这份描述。

### 相关文件
- `port/port_rom.c` — 当前的「dumb remap」实现（`remap_rom_pointers()`）
- `gen_asset_offsets.py` — 已能解析 `cvaos_us.map`，可扩展生成「数据描述」
- `cvaos_us.map` — 反编译的符号表（含所有 ROM 函数/数据地址）

### 已验证的关键事实（供排查参考）
- `gEwramData` 正确等于 `gEwram`（0x00A82B48），无偏移 bug
- 代码是 **ARM 模式**（非 THUMB，Makefile 没加 `-mthumb`）
- `.data` 段实际含 `0x08xxxxxx`：约 1 个奇数(函数指针) + 若干偶数(数据指针)
- 崩溃转储格式（Luma3DS）：magic `0xDEADC0DE/0xDEADCAFE`，头 0x28 字节，寄存器转储 92 字节，代码转储 96 字节

---

## 五、下一步计划

### 近期（让游戏稳定出画面）
1. **生成「数据描述」**：扩展 `gen_asset_offsets.py`，用 `cvaos_us.map` 区分 `.data` 里每个 `0x08xxxxxx` 是函数还是数据地址
2. **精确重映射**：函数指针 → 原生函数符号表；数据指针 → `gRom + 偏移`
3. 验证真机不再跳进 ROM 数据
4. 检查 PPU 软件渲染是否正常出画面

### 中期（M1 完成）
5. 输入映射（3DS 按键 → GBA `REG_KEY_INPUT`）
6. 归档 SRAM 存档
7. 音频（用 agbplay 核心替换 m4a stub）

### 远期（M2/M3）
8. 双屏布局（下屏地图/图鉴/装备）
9. 简体中文（以美版为基线重新汉化）
10. CIA 打包 + Release 发布

---

## 六、构建 & 复现

```bash
# 环境
export DEVKITPRO=/opt/devkitpro
export DEVKITARM=/opt/devkitpro/devkitARM

# 构建
cd aos-decomp-fix && make -j8
# 产物：cv_aos_3ds.3dsx

# 真机部署（SD 卡）
#   /3ds/cv_aos_3ds/cv_aos_3ds.3dsx
#   /3ds/cv_aos_3ds/aos.gba        （美版 ROM，SHA-1 abd71fe0…）

# 崩溃转储分析
arm-none-eabi-addr2line -e cv_aos_3ds.elf -f -C <addr>
```
