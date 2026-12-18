#pragma once
#include <stdint.h>
#include <stdbool.h>

enum { SAPPY_RATE = 10512, SAPPY_FRAMES = 176, SAPPY_TABLE = 0x27cd38 };
/* base points at the original, unrelocated ROM bytes starting at offset. */
bool sappy_init(const uint8_t *base, unsigned offset, unsigned size);
void sappy_command(unsigned id);
void sappy_render(int16_t *stereo);
unsigned sappy_errors(void);
