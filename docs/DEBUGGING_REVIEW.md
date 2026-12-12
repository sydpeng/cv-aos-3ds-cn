# M1 运行时调试复盘

## 2026-12-12 · 同步远端后的复测

整合远端的 HBlank/VBlank DMA 传输和仿射精灵支持，将普通、仿射精灵接入同一套图块取样、窗口与混合逻辑。新增双倍尺寸仿射精灵的中心像素和边界用例。全量重编译后，`make -B -C 3ds -j8 check` 通过；Azahar 冷启动再次走通开场和换房，复现僵尸接触扣血与挥刀命中，本次运行日志未出现未映射访问。

## 2026-12-11 · 从新游戏到 Castle Corridor

使用美版 ROM，在 Azahar 2127.1 开启 CPU JIT 的配置下冷启动。已走通标题、存档槽、姓名输入、开场和首个房间，角色能移动、跳跃并向右换房。进入 Castle Corridor 后，僵尸接触使玩家 HP 从 320 降到 313，画面显示 7 点伤害。挥刀命中僵尸时出现 17 点伤害、受击特效和 Zombie 名称。修正版在这段路线的日志中没有出现未映射访问，下屏也没有再报告 `BAD TARGET`。

| 复现位置与症状 | 根因 | 修复与回归检查 |
|---|---|---|
| 标题转场出错，部分精灵与文本显示异常 | 链接后补丁改写了菜单模式表；ROM 地址转换也可能命中形似指针的图形记录 | 移除链接后改写，对比目标文件和 ELF 的模式表；保留原始精灵数据，解析文本地址。补充 LZ77 和 PPU 像素测试 |
| 跳过开场后黑屏，JIT 出现递归栈溢出 | 解释器中的返回地址指向事件控制器调用点。角色和场景初始化路径仍可能跳到 GBA 函数地址 | 通过原生函数分派，检查两个角色初始化函数和 32 组场景回调的链接地址 |
| 清除 HUD 时出现 76 次未映射写入 | 整数形式的背景地址仍指向 GBA 显存 | 使用移植层显存缓冲区，检查 HUD 图块和 OBJ 地址 |
| 生成僵尸时从 `0x804` 开始按 16 字节间隔读取 | 碰撞框统计把内联动画步当作精灵帧表指针 | 从当前精灵槽的帧表读取各帧碰撞框数，覆盖多帧和空帧表 |
| 敌人索敌时重复显示 `BAD TARGET` | 固定地址上限排除了随 EWRAM 重定位的有效玩家 | 按实际实体数组的边界和槽位对齐检查，覆盖首尾、越界和错位地址 |
| 挥刀期间图块加载和精灵绘制出现未映射读取 | 武器图块、精灵表、攻击姿势三张表仍存有 GBA 地址 | 仅转换这段已知指针表，测试三张表的首尾项和区间相邻数据 |

### 如何复测

1. 配置 devkitARM、libctru、3dsxtool、Python 3 和宿主 C 编译器，在仓库根目录运行 `make -C 3ds -j8 check`。检查菜单及回调链接、LZ77、PPU 像素、实体池和碰撞框用例。
2. 将自备美版 ROM 放到模拟 SD 卡的 `sdmc:/aos.gba`，用 Azahar 冷启动 `3ds/cv_aos_3ds.3dsx`。新建角色，经过开场后向右进入 Castle Corridor。
3. 等僵尸起身，先走近并观察玩家受伤前后的 HP，再面向僵尸挥刀，检查敌人位置的伤害数字。同步检查下屏和本次 Azahar 日志。
4. 如再次出现黑屏，记录构建对应的 ELF 与故障 PC；JIT 日志不足时用解释器复现，再用 `arm-none-eabi-addr2line -ifiC -e 3ds/cv_aos_3ds.elf <PC>` 定位。

此次战斗复测覆盖首个走廊和初始武器。后续房间、其他武器及真机战斗仍待验证；音频、存档持久化与下屏中文界面仍在项目待办中。

---

## 2026-12-08 · 历史记录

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
