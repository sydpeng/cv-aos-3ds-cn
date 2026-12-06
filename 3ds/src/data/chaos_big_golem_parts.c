/*
 * Chaos (second form) shots and snake paths, Big Golem parts, Waiter Skeleton tray.
 *
 * Generated from the ROM (16 tables).
 * Struct fields that are zero are left out.
 * Tables that lie next to each other in the ROM share one file (link order).
 */
#include "types.h"
#include "data/data_118B48.h"

const struct ChaosAngleFrames sChaos2ShotAngleFrames = {
    .entries = {
        {
            0x16, 1,
        },
        {
            0x15, 1,
        },
        {
            0x14, 1,
        },
        {
            0x13, 0,
        },
        {
            0x14, 0,
        },
        {
            0x15, 0,
        },
        {
            0x16, 0,
        },
        {
            0x15, 2,
        },
        {
            0x14, 2,
        },
        {
            0x13, 3,
        },
        {
            0x14, 3,
        },
        {
            0x15, 3,
        },
        {
            0x16, 1,
        },
    },
};

const u8 sChaos2SnakeUnusedBytes[] = {
    48, 32, 48, 120, 192, 32, 192, 120,
};

const u16 sChaos2SnakePath0[] = {
    0x30, 0xD0, 0x30, 0xD0, 0xC0, 0xD0, 0xC0, 0xD0,
    0x80, 0xD0,
};

const u16 sChaos2SnakePath1[] = {
    0x58, 0x50, 0x80, 0x50, 0xA8, 0x50, 0x80, 0x30,
    0x80, 0x70, 0x70, 0x40, 0xA0, 0x60, 0x40, 0x60,
};

const u16 sChaos2SnakeUnusedPath[] = {
    0x30, 0x20, 0x30, 0x78, 0xC0, 0x20, 0xC0, 0x78,
    0x78, 0xFFD0, 0x78, 0xD0, 0xFFD0, 0x54, 0x120, 0x54,
};

const u16 sChaos2SnakePath2[] = {
    0x30, 0x20, 0, 0x30, 0x78, 0, 0xC0, 0x20,
    0, 0xC0, 0x78, 0, 0x78, 0xFFD0, 0, 0x78,
    0xD0, 0, 0xFFD0, 0x54, 0, 0x120, 0x54, 0,
};

const u8 sBigGolemFrames[14] = {
    9, 7, 2, 6, 2, 1, 9, 7, 2, 3, 4, 5, 8, 1,
};

const u8 sBigGolemAnchors[14] = {
    0, 1, 0, 3, 5, 5, 6, 7, 6, 9, 10, 11, 12, 12,
};

const s8 sBigGolemOrder[14] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13,
};

const s8 sBigGolemChain[14] = {
    3, 5, 4, 1, 2, 0, 7, 8, 6, 9, 10, 11, 13, 12,
};

const s8 sBigGolemOrderA[14] = {
    6, 8, 7, 3, 1, 2, 0, 4, 5, 9, 10, 11, 13, 12,
};

const s8 sBigGolemOrderB[14] = {
    0, 2, 1, 3, 7, 8, 6, 4, 5, 9, 10, 11, 13, 12,
};

const s8 sBigGolemOrderC[14] = {
    3, 1, 2, 0, 7, 8, 6, 4, 5, 9, 10, 11, 13, 12,
};

const u8 sBigGolemPartTimers[14] = {
    204, 178, 190, 172, 150, 68, 200, 180, 192, 134, 124, 108, 80, 90,
};

const s16 sBigGolemPartOffsets[14] = {
    -0xC, -0x20, -0x30, -0x18, -4, -4, -0xC, -0x20,
    -0x30, -0xC, -8, -8, -0x10, -0x10,
};

const struct PartOffset sWaiterSkeletonTrayOffsets[] = {
    { .index = 0xF8F8, .x = 16, .y = 16 },
    { .index = 0xFEFE, .x = 4, .y = 4 },
    { .index = 1, .x = -11, .y = -13 },
    { .index = 1, .x = -11, .y = -13 },
    { .x = 11, .y = -8 },
    { .x = 11, .y = -8 },
    { 0 },
    { .index = 0xFCFC, .x = 8, .y = 8 },
    { .index = 0xE8EE, .x = 2, .y = 2 },
    { .index = 3 },
    { .index = 0xFF },
    { .index = 3 },
    { .index = 0x109 },
    { .index = 0x20E },
    { .index = 0xFF },
    { .index = 0xF6F6, .x = 20, .y = 20 },
    { .index = 0xF8F8, .x = 16, .y = 16 },
    { .index = 0xF4F4, .x = 24, .y = 24 },
    { .index = 0xF8F8, .x = 16, .y = 16 },
    { .index = 0xE8E8, .x = 48, .y = 48 },
    { .index = 0xF0F0, .x = 32, .y = 32 },
    { .index = 0xECF2, .x = 28, .y = 20 },
    { .index = 0xF8CE, .x = 50, .y = 16 },
    { .index = 0xFCFC, .x = 8, .y = 8 },
};

