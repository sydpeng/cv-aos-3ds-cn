/*
 * Buer and Bael walk profiles, Alastor attack segments, Mandragora attack boxes.
 *
 * Generated from the ROM (6 tables).
 * Struct fields that are zero are left out.
 * Tables that lie next to each other in the ROM share one file (link order).
 */
#include "types.h"
#include "data/data_4F1444.h"

const s16 sBuerWalkProfile[] = {
    1, -0x18, 0x17, 0x14, 0, 0,
};

const s16 sBaelWalkProfile[] = {
    1, -0x18, 0x17, 0x14, 0, 0, -0xC, 0,
    0x400, 0x10, 0x2C, 0, 0x400, 8, -0x2C, -0x10,
    0x2C0, 0xC, 0x2C, 0x10, 0x2C0, 8, -0x2C, 0x10,
    0x540, 0xC, 0x2C, -0x14, 0x540, 8, -0x2C, 0,
    0x380, 0x10, 0x7FFF, 0, 0, 0, -8, 0,
    0x400, 8, 0x28, 0, 0x400, 8, -4, -4,
    0x600, 8, 0, 8, 0x200, 8, -0x20, -4,
    0x400, 8, 0x40, 0, 0x400, 8, 0x7FFF, 0,
    0, 0,
};

const s16 sAlastorAttackSegments[][4] = {
    {
        0x30, 8, 0, 0x18,
    },
    {
        8, -8, 0x3400, 8,
    },
    {
        8, 8, -0x3400, 8,
    },
    {
        -0x18, -8, 0x3400, 8,
    },
    {
        0x20, 0, 0, 8,
    },
    {
        -0x18, 2, -0x3400, 8,
    },
    {
        0x7FFF, 0, 0, 0,
    },
};

const s32 sAlastorAttackSets[][9] = {
    {
        0, 2, 0, 3, 0, 2, 0, 3,
        0,
    },
    {
        2, 2, 0, 0, 3, 3, 0, 0,
        2,
    },
    {
        0, 2, 3, 2, 0, 2, 3, 0,
        2,
    },
    {
        2, 2, 2, 0, 0, 0, 3, 3,
        3,
    },
};

const s32 sMandragoraAttackBox[] = {
    0x2020F0F0,
};

const s32 sMandragoraTerminalPartAttackBox[] = {
    -0x7E7F,
};

