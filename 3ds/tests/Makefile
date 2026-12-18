CC = cc
CFLAGS = -std=c11 -O1 -g -Wall -Wextra -fsanitize=address,undefined
CPPFLAGS = -I../include -I../port
TARGET = ../build/tests/test_ppu_affine

.PHONY: test
test: $(TARGET)
	./$(TARGET)

$(TARGET): test_ppu_affine.c ../port/port_ppu.c ../port/port_rom.c ../port/aos_memory.h ../include/types.h ../include/gba/display.h ../include/gba/memory.h
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -DAOS_PPU_TEST test_ppu_affine.c ../port/port_ppu.c ../port/port_rom.c -o $@

LZTEST = ../build/tests/test_lz77
.PHONY: test-lz77
test: test-lz77
test-lz77: $(LZTEST)
	./$(LZTEST)

$(LZTEST): test_lz77.c ../port/port_bios.c ../include/syscalls.h ../include/types.h
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -std=gnu11 test_lz77.c ../port/port_bios.c -lm -o $@

ENEMYTEST = ../build/tests/test_enemy_collision
.PHONY: test-enemy
test: test-enemy
test-enemy: $(ENEMYTEST)
	./$(ENEMYTEST)

$(ENEMYTEST): test_enemy_collision.c ../include/entity_common.h ../include/sprite_slot.h ../include/structs/ewram.h
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -std=gnu11 -DAOS_3DS $< -o $@

ROOMTEST = ../build/tests/test_room_bg
.PHONY: test-room-bg
test: test-room-bg
test-room-bg: $(ROOMTEST)
	./$(ROOMTEST)

$(ROOMTEST): test_room_bg.c ../include/room_bg.h ../include/bg_effects.h ../include/math_anim.h ../include/structs/ewram.h
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -std=gnu11 -DAOS_3DS $< -o $@

ifeq ($(shell uname -s),Darwin)
SOUL_LDFLAGS = -Wl,-dead_strip
else
SOUL_LDFLAGS = -Wl,--gc-sections
endif
SOULTEST = ../build/tests/test_soul_list
.PHONY: test-soul-list
test: test-soul-list
test-soul-list: $(SOULTEST)
	./$(SOULTEST)

$(SOULTEST): test_soul_list.c ../src/menu/soul_list.c ../src/player/soul_inventory.c ../include/soul_inventory.h ../include/soul_menu.h ../include/constants/soul_types.h ../include/structs/ewram.h
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -std=gnu11 -DAOS_3DS -ffunction-sections $(SOUL_LDFLAGS) test_soul_list.c ../src/menu/soul_list.c ../src/player/soul_inventory.c -o $@

SAVETEST = ../build/tests/test_save
.PHONY: test-save
test: test-save
test-save: $(SAVETEST)
	./$(SAVETEST)

$(SAVETEST): test_save.c ../port/save_store.c ../port/save_store.h ../port/aos_memory.h
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -std=gnu11 -DSAVE_STORE_TEST test_save.c ../port/save_store.c -o $@

LIFETEST = ../build/tests/test_lifecycle
.PHONY: test-lifecycle
test: test-lifecycle
test-lifecycle: $(LIFETEST)
	./$(LIFETEST)

$(LIFETEST): test_lifecycle.c fakes/3ds.h ../frontend/lifecycle.c ../frontend/lifecycle.h ../frontend/debug_tools.h ../frontend/audio_3ds.h
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -Ifakes test_lifecycle.c ../frontend/lifecycle.c -o $@

PLATFORMTEST = ../build/tests/test_platform
.PHONY: test-platform
test: test-platform
test-platform: $(PLATFORMTEST)
	./$(PLATFORMTEST)

$(PLATFORMTEST): test_platform.c ../src/player/player_core.c ../include/player_physics.h ../include/structs/ewram.h
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -std=gnu11 -DAOS_3DS -ffunction-sections -fno-sanitize-recover=undefined $(SOUL_LDFLAGS) test_platform.c ../src/player/player_core.c -o $@

STEREOTEST = ../build/tests/test_stereo
.PHONY: test-stereo
test: test-stereo
test-stereo: $(STEREOTEST)
	./$(STEREOTEST)

$(STEREOTEST): test_stereo.c ../port/port_ppu.c ../port/stereo.h
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -DAOS_PPU_TEST -DAOS_STEREO test_stereo.c ../port/port_ppu.c -o $@

AUDIOTEST = ../build/tests/test_audio
.PHONY: test-audio
test: test-audio
test-audio: $(AUDIOTEST)
	./$(AUDIOTEST)

$(AUDIOTEST): test_audio.c ../port/sappy.c ../port/sappy.h ../include/constants/songs.h
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -std=gnu11 test_audio.c ../port/sappy.c -lm -o $@
