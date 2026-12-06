/*
 * Balore hand steering parameters, Chronomage and Dead Warrior walk profiles.
 *
 * Generated from the ROM (5 tables).
 * Struct fields that are zero are left out.
 * Tables that lie next to each other in the ROM share one file (link order).
 */
#include "types.h"
#include "data/data_4F1444.h"

const struct BaloreFlightSteeringParameters sBaloreHandBSteeringParams0[] = {
    {
        .offsetX = 0x70,
        .targetAngle = 0xF800,
        .turnStep = 0x40,
        .targetRadius = 0x4C0000,
        .radiusStep = 0x10000,
        .targetSpeed = 0x20000,
        .stepSpeed = 0x2000,
    },
};

const struct BaloreFlightSteeringParameters sBaloreHandBSteeringParams1[] = {
    {
        .offsetX = 0x98,
        .targetAngle = 0xF800,
        .turnStep = 0x40,
        .targetRadius = 0x4C0000,
        .radiusStep = 0x20000,
        .targetSpeed = 0x8000,
        .stepSpeed = 0x4000,
    },
};

const struct BaloreFlightSteeringParameters sBaloreHandBSteeringParams2[] = {
    {
        .offsetY = 0xFFF8,
        .targetAngle = 0x1000,
        .turnStep = 0x60,
        .targetRadius = 0x260000,
        .radiusStep = 0x8000,
        .targetSpeed = 0x40000,
        .stepSpeed = 0x2000,
    },
};

const s16 sChronomageWalkProfile[] = {
    /* sample count, top, bottom, half width, samples */
    1, -16, -1, 5, -9,
    0, /* alignment padding, not read */
};

const s16 sDeadWarriorWalkProfile[] = {
    /* sample count, top, bottom, half width, samples */
    1, -20, -1, 7, -10,
    0, /* alignment padding, not read */
};

