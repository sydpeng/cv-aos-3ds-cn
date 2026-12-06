/*
 * Walk profiles of Minotaur, Axe Armor, Disc Armor and Bomber Armor; Balore hand steering.
 *
 * Generated from the ROM (10 tables).
 * Struct fields that are zero are left out.
 * Tables that lie next to each other in the ROM share one file (link order).
 */
#include "types.h"
#include "data/data_4F1444.h"

const s16 sMinotaurWalkProfile[] = {
    /* sample count, top, bottom, half width, samples */
    3, -50, -1, 8, -15, -31, -47,
    0, /* alignment padding, not read */
};

const s16 sAxeArmorWalkProfile[] = {
    /* sample count, top, bottom, half width, samples */
    2, -40, -1, 6, -7, -24,
};

const s16 sDiscArmorWalkProfile[] = {
    /* sample count, top, bottom, half width, samples */
    2, -40, -1, 6, -7, -24,
    1, -16, 16, 12, 0,
    0, /* alignment padding, not read */
};

const s16 sBomberRockArmorWalkProfile[] = {
    /* sample count, top, bottom, half width, samples */
    2, -40, -1, 6, -7, -24,
};

const s16 sBomberArmorBombWalkProfile[] = {
    /* sample count, top, bottom, half width, samples */
    1, -8, 8, 6, 0,
    1, -16, 16, 12, 0,
};

const struct BaloreFlightSteeringParameters sBaloreHandSteeringParams0[] = {
    {
        .turnStep = 0x80,
        .targetRadius = 0x260000,
        .radiusStep = 0x10000,
        .targetSpeed = 0x8000,
        .stepSpeed = 0x4000,
    },
};

const struct BaloreFlightSteeringParameters sBaloreHandSteeringParams1[] = {
    {
        .offsetX = 0x30,
        .offsetY = 0x10,
        .targetAngle = 0x1000,
        .turnStep = 0x50,
        .targetRadius = 0x4C0000,
        .radiusStep = 0x10000,
        .targetSpeed = 0x8000,
        .stepSpeed = 0x6000,
    },
};

const struct BaloreFlightSteeringParameters sBaloreHandSteeringParams2[] = {
    {
        .offsetX = 0xFFF0,
        .turnStep = 0x20,
        .targetRadius = 0x320000,
        .radiusStep = 0x3000,
        .targetSpeed = 0x8000,
        .stepSpeed = 0x4000,
    },
};

const struct BaloreFlightSteeringParameters sBaloreHandSwipeParams[] = {
    {
        .offsetX = 0x70,
        .offsetY = 0x10,
        .turnStep = 0x80,
        .targetRadius = 0x4C0000,
        .radiusStep = 0x6000,
        .targetSpeed = 0x20000,
        .stepSpeed = 0x1400,
    },
};

const struct BaloreFlightSteeringParameters sBaloreHandSteeringParams3[] = {
    {
        .offsetX = 0x70,
        .offsetY = 0xFFF0,
        .targetAngle = 0xF000,
        .turnStep = 0x80,
        .targetRadius = 0x4C0000,
        .radiusStep = 0x6000,
        .targetSpeed = 0x20000,
        .stepSpeed = 0x1800,
    },
};

