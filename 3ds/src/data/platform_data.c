/*
 * Generated from the ROM (10 tables).
 * Struct fields that are zero are left out.
 */
#include "types.h"
#include "data/data_0E5364.h"
#include "structs/ewram.h"

void RotatingPlatform_CeilingCorrection();
void RotatingPlatform_FloorCorrection();
void RotatingPlatform_WallRightCorrection();
void RotatingPlatform_WallLeftCorrection();
void RotatingPlatform_GetCarryVelocity();

const struct FourBoxes sVerticalPlatformBoxes = {
    .box = {
        0xC2000F0, 0xC2000F0, 0xC20F8F0, 0xC20F8F0,
    },
};

const struct FourBoxes sHorizontalPlatformBoxes = {
    .box = {
        0xC2000F0, 0xC2000F0, 0xC20F8F0, 0xC20F8F0,
    },
};

const u16 sJuliusArenaPropXs[3] = {
    0x30, 0x78, 0xA8,
};

const u16 sJuliusArenaPropYs[3] = {
    0x38, 0x48, 0x30,
};

const u16 sJuliusArenaDebrisXs[4] = {
    0x48, 0x48, 0x9C, 0x9C,
};

const u16 sJuliusArenaDebrisYs[4] = {
    0x1A, 0x2C, 0x1A, 0x2C,
};

const u16 sJuliusArenaDebrisAnims[4] = {
    0, 1, 0, 1,
};

const struct JuliusArenaDebrisWords sJuliusArenaDebrisValues = {
    .v = {
        0x3C, 0x78, 0xF0, 0x168,
    },
};

const struct CrumblingPlatformBoxes sCrumblingPlatformBoxes = {
    .box = {
        0x82000F0, 0x81000F8,
    },
};

const struct SolidObjectCallbackStorage sRotatingPlatformSolidCallbacks = {
    .flags = 1,
    .ceilingCorrection = RotatingPlatform_CeilingCorrection,
    .floorCorrection = RotatingPlatform_FloorCorrection,
    .wallRightCorrection = RotatingPlatform_WallRightCorrection,
    .wallLeftCorrection = RotatingPlatform_WallLeftCorrection,
    .push = RotatingPlatform_GetCarryVelocity,
};

