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

# 所有源文件：src/**/*.c + port/*.c + 顶层 main_3ds.c rom_loader.c
# 排除 agb_print.c（GBA 调试打印，含 BIOS SWI 汇编，已由 port_bios.c stub AGBAssert）
CSRC := $(shell find src port -name "*.c" ! -path "src/agb_print.c") main_3ds.c rom_loader.c
OBJS := $(patsubst %.c,$(BUILD)/%.o,$(CSRC))

.PHONY: all clean

all: $(TARGET).3dsx

$(BUILD)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(TARGET).elf: $(OBJS) port/port_assets.ld
	$(CC) $(LDFLAGS) -o $@ $(OBJS) $(LIBS) -Wl,-T,port/port_assets.ld

# 构建期 patch：链接后把 .data/.rodata 里的 GBA ROM 指针改写成原生地址
DECOMP_ELF := $(HOME)/Documents/aos-build/cvaos-decomp/cvaos_us.elf

$(TARGET).3dsx: $(TARGET).elf
	python3 patch_rom_pointers.py $(TARGET).elf $(DECOMP_ELF)
	$(3DSXTOOL) $< $@
	@echo "生成 $@"

clean:
	rm -rf $(BUILD) $(TARGET).elf $(TARGET).3dsx $(TARGET).map
