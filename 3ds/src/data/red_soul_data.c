/*
 * sBladeSoulVariants, sSkillStudentWitchWalkProfile, sRedSoulShotInfo:
 * generated from the ROM (struct fields that are zero are left out).
 */
#include "types.h"
#include "data/data_4F0B18.h"

#ifndef AOS_PC
extern u8 sBladeSoulVariant0Gfx[];
#endif
#ifndef AOS_PC
extern u8 sBladeSoulVariant0Palette[];
#endif
#ifndef AOS_PC
extern u8 sBladeSoulVariant0SpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sBladeSoulVariant2Gfx[];
#endif
#ifndef AOS_PC
extern u8 sBladeSoulVariant2Palette[];
#endif
#ifndef AOS_PC
extern u8 sBladeSoulVariant2SpriteSheet[];
#endif

const struct BladeSoulVariant sBladeSoulVariants[] = {
    [0] = {
        .graphics = sBladeSoulVariant0Gfx,
        .palette = sBladeSoulVariant0Palette,
        .spriteSheet = sBladeSoulVariant0SpriteSheet,
    },
    [1] = {
        .graphics = sBladeSoulVariant0Gfx,
        .palette = sBladeSoulVariant0Palette,
        .spriteSheet = sBladeSoulVariant0SpriteSheet,
        .animFrame = 1,
    },
    [2] = {
        .graphics = sBladeSoulVariant2Gfx,
        .palette = sBladeSoulVariant2Palette,
        .spriteSheet = sBladeSoulVariant2SpriteSheet,
        .animFrame = 1,
        .sticksToWall = 1,
    },
};

const s16 sSkillStudentWitchWalkProfile[] = {
    /* sample count, top, bottom, half width, samples */
    1, -12, 0, 5, -7,
    0, /* alignment padding, not read */
};

const struct RedSoulShotInfo sRedSoulShotInfo[] = {
    [0] = {
        .velX = 0x10000,
        .velY = -0x24000,
        .accelY = 0x2000,
        .frame = 13,
        .song = 0xE3,
        .flags = 0x12,
    },
    [1] = {
        .velX = 0x20000,
        .velY = -0x18000,
        .accelY = 0x2000,
        .graphicsIndex = 1,
        .frame = 11,
        .song = 0xE5,
        .flags = 0x40A,
    },
    [2] = {
        .velX = 0x10000,
        .velY = -0x28000,
        .accelY = 0x2000,
        .animation = 2,
        .song = 0xE3,
        .flags = 0x23,
    },
    [3] = {
        .velX = 0x8000,
        .velY = -0x40000,
        .accelY = 0x2000,
        .graphicsIndex = 7,
        .song = 0xE6,
        .flags = 0x80,
        .spin = 0xB00,
    },
    [4] = {
        .velX = 0x10000,
        .velY = -0x20000,
        .accelY = 0x2000,
        .graphicsIndex = 18,
        .song = 0xE3,
        .flags = 0x280,
        .spin = 0x480,
    },
    [5] = {
        .velX = 0x12000,
        .velY = -0x1A000,
        .accelY = 0x2000,
        .graphicsIndex = 7,
        .frame = 3,
        .song = 0xE6,
        .flags = 0x44,
    },
    [6] = {
        .velX = 0x30000,
        .velY = -0x10000,
        .accelY = 0x2000,
        .graphicsIndex = 16,
        .song = 0xD1,
        .flags = 0x1,
    },
    [7] = {
        .velX = 0x28000,
        .velY = -0x20000,
        .accelY = 0x2000,
        .graphicsIndex = 17,
        .animation = 1,
        .param = 0x1,
        .flags = 0x101,
    },
};
