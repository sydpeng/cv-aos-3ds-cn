#---------------------------------------------------------------------------------
# AoS 3DS 移植 Makefile（自定义，非 3ds_rules，便于 265 个源文件的构建）
#---------------------------------------------------------------------------------
ifeq ($(strip $(DEVKITARM)),)
$(error "请设置 DEVKITARM。export DEVKITARM=<path to>devkitARM")
endif
ifeq ($(strip $(DEVKITPRO)),)
$(error "请设置 DEVKITPRO。export DEVKITPRO=<path to>devkitPRO")
endif

TARGET := cv_aos_3ds
BUILD  := build

CC     := $(DEVKITARM)/bin/arm-none-eabi-gcc
OBJCOPY := $(DEVKITARM)/bin/arm-none-eabi-objcopy
NM     := $(DEVKITARM)/bin/arm-none-eabi-nm
3DSXTOOL := $(DEVKITPRO)/tools/bin/3dsxtool
CTRULIB := $(DEVKITPRO)/libctru

ARCH := -march=armv6k -mtune=mpcore -mfloat-abi=hard -mtp=soft

CFLAGS := -g -Wall -O2 -mword-relocations -ffunction-sections $(ARCH) \
          -DAOS_3DS -include aos_compat.h -Iinclude -Iport -I$(CTRULIB)/include

LDFLAGS := -specs=3dsx.specs $(ARCH) -Wl,-Map,$(TARGET).map \
           -Wl,--gc-sections -L$(CTRULIB)/lib

LIBS := -lcitro2d -lcitro3d -lctru -lm

# 所有源文件：src/**/*.c（反编译）+ port/*.c（平台层）+ frontend/*.c（3DS 前端）
# 排除 agb_print.c（GBA 调试打印，含 BIOS SWI 汇编，已由 port_bios.c stub AGBAssert）
CSRC := $(shell find src port frontend -name "*.c" ! -path "src/agb_print.c")
OBJS := $(patsubst %.c,$(BUILD)/%.o,$(CSRC))

.PHONY: all clean

all: $(TARGET).3dsx

$(BUILD)/port/sappy.o $(BUILD)/frontend/audio_3ds.o $(BUILD)/src/engine/sound.o: port/sappy.h include/constants/songs.h
$(BUILD)/frontend/audio_3ds.o $(BUILD)/frontend/lifecycle.o $(BUILD)/frontend/main_3ds.o \
$(BUILD)/stereo/frontend/main_3ds.o $(BUILD)/stereo/tests/perf_qa.o $(BUILD)/src/engine/sound.o: frontend/audio_3ds.h
$(BUILD)/port/port_rom.o $(BUILD)/src/engine/sound.o: port/aos_memory.h

$(BUILD)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(TARGET).elf: $(OBJS) port/port_assets.ld Makefile
	$(CC) $(LDFLAGS) -o $@ $(OBJS) $(LIBS) -Wl,-T,port/port_assets.ld

# 原生引用在链接时解析；此处不修改 ELF 中的游戏数据。
$(TARGET).3dsx: $(TARGET).elf
	$(3DSXTOOL) $< $@
	@echo "生成 $@"

clean:
	rm -rf $(BUILD) $(TARGET).elf $(TARGET).3dsx $(TARGET).map

.PHONY: check
check: $(TARGET).3dsx
	python3 tests/check_linked_data.py
	$(MAKE) -C tests test

# 独立 Boss 回归包。替换文件存档及玩家受伤模块，不覆盖正式目标。
BOSS_QA := $(BUILD)/boss_qa
BOSS_OBJS := $(filter-out $(BUILD)/port/save_store.o $(BUILD)/src/player/player_core.o $(BUILD)/src/main.o,$(OBJS))
.PHONY: boss-qa
boss-qa: $(BOSS_QA).3dsx

BOSS_WRAPS := GameModeResetUpdate Enemy_CheckHitPlayer Enemy_DropRewards SoulPickup_Create Pickup_Collect Player_RestoreHPAndMP
$(BOSS_QA).3dsx: $(BOSS_OBJS) tests/boss_qa.c src/player/player_core.c src/main.c Makefile port/port_assets.ld
	$(CC) $(CFLAGS) -DAOS_BOSS_QA -c src/main.c -o $(BOSS_QA)_main.o
	$(CC) $(CFLAGS) -DAOS_BOSS_QA -c src/player/player_core.c -o $(BOSS_QA)_player.o
	$(CC) $(CFLAGS) -DAOS_BOSS_QA -c tests/boss_qa.c -o $(BOSS_QA).o
	$(CC) $(subst $(TARGET).map,$(BOSS_QA).map,$(LDFLAGS)) $(foreach hook,$(BOSS_WRAPS),-Wl,--wrap=$(hook)) -o $(BOSS_QA).elf $(BOSS_OBJS) $(BOSS_QA)_main.o $(BOSS_QA)_player.o $(BOSS_QA).o $(LIBS) -Wl,-T,port/port_assets.ld
	$(3DSXTOOL) $(BOSS_QA).elf $@

.PHONY: check-boss-qa
check-boss-qa: boss-qa all
	$(NM) $(BOSS_QA).elf | grep -q ' T BossQA_RecordHit$$'
	$(NM) $(BOSS_QA).elf | grep -q ' T __wrap_GameModeResetUpdate$$'
	! grep -Fq '$(BUILD)/port/save_store.o' $(BOSS_QA).map
	grep -Fq '$(BUILD)/port/save_store.o' $(TARGET).map
	! $(NM) $(TARGET).elf | grep -E 'BossQA_|__wrap_GameModeResetUpdate'

# 传送回归包仅使用内存存档，保留正式版输入和传送逻辑。
WARP_QA := $(BUILD)/warp_qa
WARP_OBJS := $(filter-out $(BUILD)/port/save_store.o,$(OBJS))
.PHONY: warp-qa check-warp-qa
warp-qa: $(WARP_QA).3dsx

$(WARP_QA).3dsx: $(WARP_OBJS) $(WARP_QA).o Makefile port/port_assets.ld
	$(CC) $(subst $(TARGET).map,$(WARP_QA).map,$(LDFLAGS)) -Wl,--wrap=GameModeResetUpdate -Wl,--wrap=GameModeInGameUpdate -o $(WARP_QA).elf $(WARP_OBJS) $(WARP_QA).o $(LIBS) -Wl,-T,port/port_assets.ld
	$(3DSXTOOL) $(WARP_QA).elf $@

$(WARP_QA).o: tests/warp_qa.c Makefile
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@

check-warp-qa: warp-qa all
	$(NM) $(WARP_QA).elf | grep -q ' T __wrap_GameModeResetUpdate$$'
	$(NM) $(WARP_QA).elf | grep -q ' T __wrap_GameModeInGameUpdate$$'
	! grep -Fq '$(BUILD)/port/save_store.o' $(WARP_QA).map
	grep -Fq '$(BUILD)/port/save_store.o' $(TARGET).map
	! $(NM) $(TARGET).elf | grep -E '__wrap_GameMode(Reset|InGame)Update'
	python3 tests/check_linked_data.py

# 战斗性能回归使用独立入口和生命保护，复用 Boss 测试的无存档对象列表。
COMBAT_QA := $(BUILD)/combat_qa
.PHONY: check-combat-qa
$(COMBAT_QA).3dsx: $(BOSS_OBJS) tests/combat_qa.c src/player/player_core.c src/main.c Makefile port/port_assets.ld
	$(CC) $(CFLAGS) -DAOS_BOSS_QA -c src/main.c -o $(COMBAT_QA)_main.o
	$(CC) $(CFLAGS) -DAOS_BOSS_QA -c src/player/player_core.c -o $(COMBAT_QA)_player.o
	$(CC) $(CFLAGS) -DAOS_BOSS_QA -c tests/combat_qa.c -o $(COMBAT_QA).o
	$(CC) $(subst $(TARGET).map,$(COMBAT_QA).map,$(LDFLAGS)) -Wl,--wrap=GameModeResetUpdate -Wl,--wrap=GameModeInGameUpdate -o $(COMBAT_QA).elf $(BOSS_OBJS) $(COMBAT_QA)_main.o $(COMBAT_QA)_player.o $(COMBAT_QA).o $(LIBS) -Wl,-T,port/port_assets.ld
	$(3DSXTOOL) $(COMBAT_QA).elf $@

check-combat-qa: $(COMBAT_QA).3dsx all
	$(NM) $(COMBAT_QA).elf | grep -q ' T __wrap_GameModeInGameUpdate$$'
	$(NM) $(COMBAT_QA).elf | grep -q ' T BossQA_RecordHit$$'
	! grep -Fq 'build/port/save_store.o' $(COMBAT_QA).map
	! $(NM) $(TARGET).elf | grep -E 'BossQA_|__wrap_GameMode(InGame|Reset)Update'

# 自动测帧包独立编译前端，正式版不包含自动输入和日志写入。
PERF_QA := $(BUILD)/perf_qa
PERF_OBJS := $(filter-out $(BUILD)/frontend/main_3ds.o,$(BOSS_OBJS))
.PHONY: check-perf-qa
$(PERF_QA).3dsx: $(PERF_OBJS) tests/perf_qa.c frontend/main_3ds.c src/player/player_core.c src/main.c Makefile port/port_assets.ld
	$(CC) $(CFLAGS) -DAOS_BOSS_QA -c src/main.c -o $(PERF_QA)_main.o
	$(CC) $(CFLAGS) -DAOS_BOSS_QA -c src/player/player_core.c -o $(PERF_QA)_player.o
	$(CC) $(CFLAGS) -DAOS_PERF_QA -c frontend/main_3ds.c -o $(PERF_QA)_display.o
	$(CC) $(CFLAGS) -c tests/perf_qa.c -o $(PERF_QA).o
	$(CC) $(subst $(TARGET).map,$(PERF_QA).map,$(LDFLAGS)) -Wl,--wrap=GameModeResetUpdate -Wl,--wrap=lifecycle_read_keys -o $(PERF_QA).elf $(PERF_OBJS) $(PERF_QA)_main.o $(PERF_QA)_player.o $(PERF_QA)_display.o $(PERF_QA).o $(LIBS) -Wl,-T,port/port_assets.ld
	$(3DSXTOOL) $(PERF_QA).elf $@

check-perf-qa: $(PERF_QA).3dsx all
	$(NM) $(PERF_QA).elf | grep -q ' T PerfQA_Frame$$'
	! grep -Fq 'build/port/save_store.o' $(PERF_QA).map
	! $(NM) $(TARGET).elf | grep -E 'PerfQA_|__wrap_lifecycle_read_keys'

# M1.3 双眼原型单独链接，保留原 2D 目标和 profile28 测帧入口。
STEREO := $(BUILD)/stereo
STEREO_PERF := $(BUILD)/stereo_perf
STEREO_REPLACE := $(BUILD)/port/port_ppu.o $(BUILD)/port/port_intr.o $(BUILD)/frontend/main_3ds.o
STEREO_PORT := $(BUILD)/stereo/port/port_ppu.o $(BUILD)/stereo/port/port_intr.o
$(BUILD)/stereo/%.o: %.c port/stereo.h Makefile
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -DAOS_STEREO -c $< -o $@

$(STEREO).3dsx: $(filter-out $(STEREO_REPLACE),$(OBJS)) $(STEREO_PORT) $(BUILD)/stereo/frontend/main_3ds.o
	$(CC) $(subst $(TARGET).map,$(STEREO).map,$(LDFLAGS)) -o $(STEREO).elf $^ $(LIBS) -Wl,-T,port/port_assets.ld
	$(3DSXTOOL) $(STEREO).elf $@

$(STEREO_PERF).3dsx: $(filter-out $(STEREO_REPLACE),$(BOSS_OBJS)) $(STEREO_PORT) $(BUILD)/stereo/tests/perf_qa.o frontend/main_3ds.c src/main.c src/player/player_core.c
	$(CC) $(CFLAGS) -DAOS_BOSS_QA -c src/main.c -o $(STEREO_PERF)_main.o
	$(CC) $(CFLAGS) -DAOS_BOSS_QA -c src/player/player_core.c -o $(STEREO_PERF)_player.o
	$(CC) $(CFLAGS) -DAOS_STEREO -DAOS_PERF_QA -c frontend/main_3ds.c -o $(STEREO_PERF)_display.o
	$(CC) $(subst $(TARGET).map,$(STEREO_PERF).map,$(LDFLAGS)) -Wl,--wrap=GameModeResetUpdate -Wl,--wrap=lifecycle_read_keys -o $(STEREO_PERF).elf $(filter %.o,$^) $(STEREO_PERF)_main.o $(STEREO_PERF)_player.o $(STEREO_PERF)_display.o $(LIBS) -Wl,-T,port/port_assets.ld
	$(3DSXTOOL) $(STEREO_PERF).elf $@

.PHONY: check-stereo
check-stereo: $(STEREO).3dsx $(STEREO_PERF).3dsx all
	$(NM) $(STEREO).elf | grep -q ' T stereo_prepare$$'
	$(NM) $(STEREO_PERF).elf | grep -q ' T PerfQA_Frame$$'
	! $(NM) $(STEREO).elf | grep -E 'PerfQA_|BossQA_|__wrap_lifecycle_read_keys'
	! $(NM) $(TARGET).elf | grep -q ' T stereo_prepare$$'
	! grep -Fq 'build/port/save_store.o' $(STEREO_PERF).map
	grep -Fq 'build/port/save_store.o' $(STEREO).map
