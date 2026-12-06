/*
 * Generated from the ROM (7 tables).
 * Struct fields that are zero are left out.
 */
#include "types.h"
#include "data/data_118B48.h"

const struct GrahamSpawnTable sGrahamSpawnTable = {
    .coordinate = {
        0x3C, 0x32, 0x78, 0x32, 0xB4, 0x32, 0x3C, 0x64,
        0x78, 0x64,
    },
};

const struct Wait16 sGrahamSidePartRiseWait = {
    .t = {
        0x11, 5, 5, 5, 0x11, 5, 5, 5,
        0x11, 5, 5, 5, 0x11, 5, 5, 5,
    },
};

const struct Wait8 sGrahamSidePartWaitA = {
    .t = {
        0x80, 0x40, 0xF0, 0xF0, 0x40, 0x40, 0x20, 0x20,
    },
};

const struct Wait8 sGrahamSidePartWaitB = {
    .t = {
        0x40, 0x80, 0x10, 0x10, 0x10, 0x40, 0xF0, 0xF0,
    },
};

const s16 sGrahamAttackerPositions[32][2] = {
    {
        4, -0xC,
    },
    {
        8, -0xA,
    },
    {
        0xC, -8,
    },
    {
        0x10, -6,
    },
    {
        0x14, -4,
    },
    {
        0x18, -4,
    },
    {
        0x1C, -4,
    },
    {
        0x20, -3,
    },
    {
        0x1C, -2,
    },
    {
        0x18, -1,
    },
    {
        0x14, 0,
    },
    {
        0x10, 1,
    },
    {
        0xC, 2,
    },
    {
        8, 3,
    },
    {
        4, 4,
    },
    {
        0, 4,
    },
    {
        -4, 4,
    },
    {
        -8, 3,
    },
    {
        -0xC, 2,
    },
    {
        -0x10, 1,
    },
    {
        -0x14, 0,
    },
    {
        -0x18, -1,
    },
    {
        -0x1C, -2,
    },
    {
        -0x20, -3,
    },
    {
        -0x1C, -4,
    },
    {
        -0x18, -4,
    },
    {
        -0x14, -4,
    },
    {
        -0x10, -6,
    },
    {
        -0xC, -8,
    },
    {
        -8, -0xA,
    },
    {
        -4, -0xB,
    },
    {
        0, -0xC,
    },
};

const u8 sGrahamPartSteps[] = {
    0, 5, 4, 8, 4, 3, 12, 3, 2, 16, 2, 0, 20, 0, 0, 0,
};

const struct BurstOffset sBossDefeatBurstOffsets[4][15] = {
    {
        { 0 },
        { .y = 2 },
        { .y = 4 },
        { .y = 6 },
        { .x = 0xFF },
        { .x = 0xFF },
        { .x = 0xFF },
        { .x = 0xFF },
        { .x = 0xFF },
        { .x = 0xFF },
        { .x = 0xFF },
        { .x = 0xFF },
        { .x = 0xFF },
        { .x = 0xFF },
        { .x = 0xFF },
    },
    {
        { .x = 0xFF },
        { .x = 0xFF },
        { .x = 0xFF },
        { .x = 2, .y = 4 },
        { .x = 4, .y = 5 },
        { .x = 4, .y = 6 },
        { .x = 5, .y = 7 },
        { .x = 0xFF },
        { .x = 0xFF },
        { .x = 0xFF },
        { .x = 0xFF },
        { .x = 0xFF },
        { .x = 0xFF },
        { .x = 0xFF },
        { .x = 0xFF },
    },
    {
        { .x = 0xFF },
        { .x = 0xFF },
        { .x = 0xFF },
        { .x = 0xFF },
        { .x = 2, .y = 2 },
        { .x = 3 },
        { .x = 4, .y = -2 },
        { .x = 6, .y = -1 },
        { .x = 7 },
        { .x = 8, .y = 1 },
        { .x = 8, .y = 3 },
        { .x = 8, .y = 5 },
        { .x = 0xFF },
        { .x = 0xFF },
        { .x = 0xFF },
    },
    {
        { .x = 0xFF },
        { .x = 0xFF },
        { .x = 0xFF },
        { .x = 0xFF },
        { .x = 0xFF },
        { .x = 0xFF },
        { .x = 0xFF },
        { .x = 2, .y = -2 },
        { .x = 2, .y = -3 },
        { .x = 3, .y = -3 },
        { .x = 4, .y = -3 },
        { .x = 6, .y = -5 },
        { .x = 8, .y = -4 },
        { .x = 0xA, .y = -3 },
        { .x = 0xC, .y = -3 },
    },
};

