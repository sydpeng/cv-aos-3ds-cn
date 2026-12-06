/*
 * Generated from the ROM (13 tables).
 * Struct fields that are zero are left out.
 */
#include "types.h"
#include "data/data_0E0B68.h"

const u8 sSomaWallProbesStand[] = {
    3, 244, 236, 228,
};

const u8 sSomaWallProbesSet1[] = {
    3, 250, 242, 234,
};

const u8 sSomaWallProbesSet2[] = {
    3, 250, 240, 228,
};

const u8 sSomaWallProbesSet3[] = {
    1, 244,
};

const u8 sSomaWallProbesBat[] = {
    2, 250, 247, 1, 248,
};

const u8 sSomaWallProbesDash[] = {
    4, 242, 236, 224, 208,
};

const u8 sSomaOffsets[] = {
    1, 248, 0, 0,
};

const struct PlayerBodyBox sSomaStandingBodyBox[] = { { .x = 250, .y = 224, .width = 12, .height = 28 } };

const struct PlayerBodyBox sSomaAirborneBodyBox[] = { { .x = 250, .y = 224, .width = 12, .height = 28 } };

const struct PlayerBodyBox sSomaCrouchBodyBoxes[] = {
    { .x = 251, .y = 240, .width = 12, .height = 14 },
    { .x = 248, .y = 244, .width = 16, .height = 12 },
};

const struct PlayerBodyBox sSomaBatFormBodyBoxes[] = {
    { .x = 248, .y = 240, .width = 16, .height = 16 },
    { .x = 4, .y = 244, .width = 22, .height = 12 },
    { .x = 248, .y = 236, .width = 12, .height = 8 },
};

const u8 sSomaDiveAttackBoxFast[] = {
    6, 248, 20, 16,
};

const u8 sSomaDiveAttackBoxSlow[] = {
    250, 252, 12, 16, 0, 224, 44, 14,
};

