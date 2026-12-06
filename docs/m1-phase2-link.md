# M1 阶段2 链接分析：cvaos-decomp 需要补的外部符号

> 日期：2026-12-06。方法：编译全部 265 个 .c 成 .o，`nm` 求「被引用但全 C 代码未定义」的外部符号。
> 结论：**95% 的缺口是 ROM 素材（可自动重映射），真正要手写的仅 ~76 个符号。**

## 总体数字

- 外部符号总数：**1645**
- 分类：

| 类别 | 数量 | 占比 | 处理方式 |
|---|---|---|---|
| 游戏资产（`sXxxGfx/Palette/SpriteSheet/RoomBgMap/RoomGfx/RoomPalette/...`） | ~1561 | 95% | ROM 运行时加载 + 偏移重映射 |
| m4a/Sappy 音频引擎（`MP2K_*`/`m4a*`/`SoundMain`/`MPlay*`） | 33 | 2% | HLE 或 stub |
| IWRAM 全局缓冲（`gDisplayRegisters`/`gOamBuffer`/`gIwramData`/`gObj*` 等） | 28 | 2% | 链接脚本定义为内存缓冲 |
| GBA BIOS SWI（`CpuSet`/`Div`/`Sqrt`/`LZ77UnCompWram`/`IntrWait` 等） | 12 | <1% | HLE（C 实现） |
| libgcc（`__aeabi_*`/`__divsi3` 等） | 11 | <1% | 链接器自动提供 |
| libc（`memcpy`/`memset`/`sprintf`） | 3 | <1% | newlib 自动提供 |

## 关键洞察

1. **游戏资产符号名自带 ROM 地址**：`sRoomBgMap_0811DB1C` → `0x0811DB1C`。可写脚本扫描 ROM、按地址提取素材、生成「符号 → 内存地址」的重映射表，**无需手写**。这正是 zelda-tmc-3ds 的 `src/offsets/*/assets/` + `port_offset_remap` 机制。

2. **功能代码 100% 可移植**：游戏逻辑（265 个 .c）全部编译通过，零功能改写。

3. **手写工作量收敛到 ~76 个符号**：
   - 12 个 BIOS SWI → C 实现（`CpuSet`/`CpuFastSet`/`Div`/`Mod`/`Sqrt`/`ArcTan2`/`LZ77UnCompWram`/`IntrWait`/`VBlankIntrWait`/`SoftReset`/`AGBAssert`/`BgAffineSet` 等）
   - 33 个 m4a → 先用 stub（无声音跑起来），后接 agbplay/ndsp（参考 zelda-tmc-3ds 的 `port_m4a_*` + agbplay_core）
   - 28 个 IWRAM 缓冲 → 在原生链接脚本里按 `linker.ld` 的布局定义

## 与 Project Picori 架构的对应

| 本项目需求 | zelda-tmc-3ds 对应 |
|---|---|
| ROM 加载 + 资产重映射 | `port_rom.c` + `port_offset_remap` + `src/offsets/*/assets/` |
| EWRAM/IWRAM 缓冲 | `port_gba_mem.c` 的 `gEwram[]`/`gIwram[]` |
| BIOS HLE | `port_linked_stubs.c` / `port_gameplay_stubs.c` |
| m4a 音频 | `port_m4a_*` + `src/third_party/agbplay_core` |

## 下一步（阶段2 实施顺序）

1. **内存映射**：定义 `gEwram[256KB]`、`gIwram[32KB]`、VRAM/PAL/OAM 缓冲 + ROM 缓冲
2. **ROM 加载器**：从 SD 卡读 `.gba`，验证 SHA-1
3. **资产自动重映射**：写脚本扫描 1561 个资产符号 → 生成符号表
4. **BIOS HLE**：实现 12 个 SWI 函数
5. **m4a stub**：33 个函数先空实现
6. **IWRAM 缓冲**：28 个全局按 linker.ld 布局定义
7. **原生链接脚本** + 3DS main → 链接产出 `.3dsx`
