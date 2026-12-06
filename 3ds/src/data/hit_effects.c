/*
 * Hit effect table (not const: the code reloads it after stores).
 *
 * Generated from the ROM: sTextWindowScrollOffsets, sHitEffects
 * Struct fields that are zero are left out.
 * Tables that lie next to each other in the ROM share one file (link order).
 */
#include "types.h"
#include "data/data_4F1444.h"

u8 sTextWindowScrollOffsets[] = {
    1, 7, 1, 7, 1, 7, 1, 7, 1, 7, 1, 7, 1, 7, 1, 7,
    1, 7, 0, 0, 4, 0, 1, 0, 16, 7, 0, 0, 17, 7, 0, 0,
    18, 7, 0, 0, 19, 7, 0, 0,
};

const struct HitEffectEntry sHitEffects[] = {
    { .animation = 7, .palette = 8, .song = 0xA4 },
    { .animation = 13, .palette = 8, .song = 0x9E },
    { .animation = 1, .palette = 7, .song = 0xA1 },
    { .animation = 15, .palette = 6, .song = 0xA5 },
    { .animation = 16, .palette = 6, .song = 0xA8 },
    { .animation = 20, .palette = 7, .song = 0xA0 },
    { .animation = 22, .palette = 6, .song = 0xA6 },
    { .animation = 7, .palette = 8 },
};

