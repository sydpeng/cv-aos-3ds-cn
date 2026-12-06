/*
 * Generated from the ROM: sNemesisScriptedAttackSteps, sNemesisAttackSets
 * Struct fields that are zero are left out.
 */
#include "types.h"
#include "data/data_4F1444.h"

const struct NemesisAttackStep sNemesisScriptedAttackSteps[] = {
    { .dx = 0x30, .dy = 8, .frames = 0x18 },
    { .dx = 8, .dy = -8, .rotation = 0x3400, .frames = 8 },
    { .dx = 8, .dy = 8, .rotation = -0x3400, .frames = 8 },
    { .dx = -0x18, .dy = -4, .rotation = 0x3000, .frames = 8 },
    { .dx = 0x20, .frames = 8 },
    { .dx = -0x18, .dy = 4, .rotation = -0x3000, .frames = 8 },
    { .dx = 0x7FFF },
};

const s32 sNemesisAttackSets[][9] = {
    {
        1, 0, 0, 2, 1, 1, 0, 2,
        2,
    },
    {
        0, 1, 2, 1, 0, 1, 2, 1,
        0,
    },
    {
        0, 1, 0, 1, 0, 2, 2, 2,
        2,
    },
    {
        2, 2, 1, 1, 0, 0, 1, 1,
        2,
    },
};

