/*
 * Walk profiles and part layouts of Man Eater, Killer Mantle, Cockatrice, Death,
 * Evil Butcher, Kicker Skeleton, Slime and Skeleton.
 *
 * Generated from the ROM (11 tables).
 * Struct fields that are zero are left out.
 * Tables that lie next to each other in the ROM share one file (link order).
 */
#include "types.h"
#include "data/data_4F1444.h"

const u8 sManEaterPartSlots[][4] = {
    {
        7, 2, 0, 0,
    },
    {
        4, 1, 0, 0,
    },
    {
        1, 0, 0, 0,
    },
};

const s16 sKillerMantleWalkProfile[] = {
    /* sample count, top, bottom, half width, samples */
    1, -8, 8, 4, 0,
    0, /* alignment padding, not read */
};

const s16 sCockatriceFamilyWalkProfile[] = {
    /* sample count, top, bottom, half width, samples */
    2, -40, -1, 12, -15, -30,
};

const struct ArmPose sDeathWeaponArmPoses[] = {
    { .angle = 0x3000, .dy = 0xFFDA },
    { .flag = 1 },
    { .angle = 0x2800, .dx = 8, .dy = 0xFFD2 },
    { .angle = 0x2400, .dx = 0xFFFE, .dy = 0xFFE2 },
    { .angle = 0x5400, .dx = 0xFFFC, .dy = 0xFFDE, .layer = 1 },
    { .angle = 0x3000, .dx = 0x10, .dy = 0xFFD8 },
};

const s16 sEvilButcherWalkProfile[] = {
    /* sample count, top, bottom, half width, samples */
    1, -30, -1, 6, -7,
    0, /* alignment padding, not read */
};

const s16 sKickerSkeletonWalkProfile[] = {
    /* sample count, top, bottom, half width, samples */
    2, -10, 16, 6, 6, -10,
};

const s16 sSlimeWalkProfile[] = {
    /* sample count, top, bottom, half width, samples */
    3, -4, 5, 5, -1, 0, 1,
};

const u16 sSlimeSurfaceTurnTargets[] = {
    0, 0xC000, 0x8000, 0x4000, 0,
};

const struct PartPoint sSkeletonPartPoints[] = {
    { .dx = -6, .dy = 16 },
    { .dx = -6, .dy = 16 },
    { .dx = 11, .dy = -8 },
    { .dx = 11, .dy = -8 },
    { .dx = 11, .dy = -8 },
    { 0 },
    { .dx = -6, .dy = 16 },
};

const s16 sSkeletonWalkProfile[] = {
    1, -0x1E, -1, 8, -0xF,
};

const s8 sSkeletonDeathPieceOffsets[][6] = {
    {
        0, -30, 27, 16, 64, 60,
    },
    {
        0, -5, 23, 16, 49, 38,
    },
    {
        0, -3, 25, 17, 48, 23,
    },
    {
        4, -5, 21, 12, 56, 43,
    },
    {
        4, -2, 22, 18, 51, 40,
    },
    {
        -4, -5, 24, 24, 50, 33,
    },
    {
        -4, -2, 26, 12, 40, 26,
    },
    {
        -4, -5, 18, 12, 40, 34,
    },
    {
        0, 0, -12, -1, 0, 0,
    },
    {
        0, 4, 16, 0, 44, 0,
    },
    {
        0, 0, 0, 4, 8, 0,
    },
    {
        -44, -1, -16, -1, -64, 2,
    },
    {
        12, 0, 44, 0, 16, 0,
    },
    {
        -64, 2, 8, 0, -44, -1,
    },
    {
        16, 0, 64, 5, 12, 0,
    },
    {
        44, 0, -20, -1, 64, 5,
    },
    {
        8, 0, -44, -1, 0, 0,
    },
    {
        -128, 3, 16, 0, -1, 127,
    },
    {
        0, 0, 0, 0, 0, 0,
    },
    {
        -8, -1, 0, 0, 0, 4,
    },
    {
        8, 0, 40, 0, 0, 0,
    },
    {
        0, 4, 8, 0, -4, -1,
    },
    {
        -4, -1, 0, 6, 8, 0,
    },
    {
        0, 0, 8, 0, 0, 2,
    },
    {
        8, 0, -32, -1, -4, -1,
    },
    {
        0, 4, 8, 0, 64, 0,
    },
    {
        0, 0, 0, 4, 8, 0,
    },
    {
        -1, 127, 0, 0, 0, 0,
    },
};

