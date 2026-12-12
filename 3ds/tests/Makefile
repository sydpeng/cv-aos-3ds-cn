CC = cc
CFLAGS = -std=c11 -O1 -g -Wall -Wextra -fsanitize=address,undefined
CPPFLAGS = -I../include -I../port
TARGET = ../build/tests/test_ppu_affine

.PHONY: test
test: $(TARGET)
	./$(TARGET)

$(TARGET): test_ppu_affine.c ../port/port_ppu.c ../port/port_rom.c ../port/aos_memory.h ../include/types.h ../include/gba/display.h ../include/gba/memory.h
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) test_ppu_affine.c ../port/port_ppu.c ../port/port_rom.c -o $@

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
