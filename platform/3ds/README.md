# 3DS 构建与运行

工程在仓库根目录的 [3ds/](../../3ds/)，入口为 `frontend/main_3ds.c`。当前用软件 PPU 渲染上屏，下屏显示调试信息。音频仍使用占位实现。

## 构建与检查

使用 devkitPro 的 devkitARM、libctru、citro2d、citro3d 和 3dsxtool。主机需要 GNU Make、Python 3、支持 ASan/UBSan 的 C 编译器。以下命令从仓库根目录运行，安装位置按本机调整。

```sh
export DEVKITPRO=/opt/devkitpro
export DEVKITARM="$DEVKITPRO/devkitARM"
make -B -C 3ds -j8 check
```

修改共享头文件后使用 `-B`，避免旧对象沿用过期的结构布局。保留同一次构建的 `3ds/cv_aos_3ds.elf` 和 `3ds/cv_aos_3ds.3dsx`，每次发布记录提交号与文件哈希。转储定位见[调试复盘](../../docs/DEBUGGING_REVIEW.md)。

## 运行与存档

1. 将 3DSX 放入 SD 卡的 `/3ds/ca_aos_3ds/`，也可用 Azahar 打开。把自备的美版 ROM 命名为 `aos.gba`，放在程序同目录或 SD 根目录。Azahar 使用自己的虚拟 SD 卡。
2. 升级前退出游戏，另行备份 SD 根目录的 `aos.sav` 和已有的 `aos.sav.bak`。同一张卡上的不同程序版本共用这些文件，单独改程序名不会隔离存档。
3. 在女神像保存主档。暂停菜单的 SLEEP 生成一次性快速档，加载后该槽清除，主档保留。验证时完整退出程序再启动，避免使用模拟器即时状态。
4. 如提示无法读取，先保全主档、备份和临时文件，再用副本排查。自动备份只保留上一份镜像，不能替代离线备份。

## 参考结构（zelda-tmc-3ds）

- 平台层：[EstebanPdN/zelda-tmc-3ds](https://github.com/EstebanPdN/zelda-tmc-3ds) 的 `platform/3ds/`
- ROM 识别与文本配置：[frilxy/zelda-tmc-3ds-cn](https://github.com/frilxy/zelda-tmc-3ds-cn) 的 `port/port_rom_profile.c`
