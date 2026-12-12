# 调试复盘 / Debugging Review — 2026-12-08

12 月 11 日的 Castle Corridor 战斗复测及修复见[调试复盘](../docs/DEBUGGING_REVIEW.md)。以下为 12 月 8 日记录。

> 项目：《恶魔城 晓月圆舞曲》Nintendo 3DS 原生双屏移植（简体中文）
> 仓库：https://github.com/sydpeng/cv-aos-3ds-cn
> 本文记录 M1（跑起来）阶段「运行时调试」的进展、已修复问题、当前阻塞点与下一步计划。

---

## 一、今日进展（一句话总结）

**游戏已经出画面了**：加载 ROM → 初始化 → 进入游戏循环 → **Konami 标志/标题画面可见**。剩余 PPU 渲染细节（仿射变换精度、HBlank、窗口/混合）校准中。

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

## 四、指针重映射崩溃（✅ 已解决）与后续修复

### 指针重映射（已解决）
原「dumb remap」把 `.data` 里的函数指针也错改成 `gRom+偏移`，导致真机跳进 ROM 数据崩溃（`0xD96077FA`）。最终方案：

- **函数指针（bit0=1）** → 映射到原生 C 函数（`patch_rom_pointers.py` 构建期处理）
- **数据指针（bit0=0，在 `.data`/`.rodata`）** → `gRom + 偏移`（构建期 `patch_rom_pointers.py`）
- **数据指针（bit0=0，在 gRom 的 `.rodata` 区域 0x0E0334-0x4F0B14）** → 运行时精确扫 `.rodata` 区域重映射，避开 `.data` 图形压缩数据的假阳性

### 显示链路（已解决）
- 上屏黑屏：citro2d 着色器在模拟器（Azahar）渲染不出 → 改用 **raw-gfx 直接写 gfx 帧缓冲**
- 画面撕裂：补双缓冲 + `gspWaitForVBlank` 60Hz 同步 + LUT 消除每像素除法

### PPU 渲染（已重构）
- text/affine/bitmap 三种背景独立渲染函数
- 大尺寸 Text BG 多 screen block 寻址
- 同优先级 BG 覆盖顺序（BG0 在 BG1 之上）
- 仿射 BG：8 位瓦片入口 + 逆映射（含旋转中心）

### 当前阻塞（下一步）
仿射变换精度校准、HBlank 动态修改、窗口/颜色混合。排查顺序见 `WORKFLOW.md`。

---

## 五、下一步计划

### 近期（PPU 渲染校准到可玩）
1. **搭 parity 逐像素对比**：导出我们 PPU 的帧缓冲 + 原版 GBA（mGBA）帧缓冲，逐像素 diff，精确定位花屏
2. **仿射变换精度校准**（旋转中心、缩放参数）
3. **HBlank 动态修改**（BG 参数中途改写的反映）
4. **窗口 / 颜色混合**（半透明、淡入淡出）
5. 输入映射（3DS 按键 → GBA `REG_KEY_INPUT`）

### 中期（M1 完成）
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
