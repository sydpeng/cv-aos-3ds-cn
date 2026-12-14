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
