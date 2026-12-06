/*
 * Headhunter, Triton, Peeping Eye and Gorgon animations, Great Armor parts.
 *
 * Generated from the ROM (26 tables).
 * Struct fields that are zero are left out.
 * Tables that lie next to each other in the ROM share one file (link order).
 */
#include "types.h"
#include "data/data_118B48.h"

const struct SingleFrameAnimation sHeadhunterFrameAnim = { .count = 1, .format = 1, .duration = 120 };

const struct SingleFrameAnimation sHeadhunterAttackTipFrameAnim = { .count = 1, .format = 1, .frame = 81, .duration = 120 };

const struct SingleFrameAnimation sHeadhunterAttackSegmentFrameAnim = { .count = 1, .format = 1, .frame = 80, .duration = 120 };

const s8 sTritonSpearOffsets[32] = {
    -48, -47, -48, -47, -48, -47, -48, -47, -48, -47, -48, -47, -48, -46, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, -47, -46, -45, -44, -43, -42, -40, -37,
};

const struct SingleFrameAnimation sPeepingEyeFrameAnim = { .count = 1, .format = 1, .duration = 120 };

const struct SingleFrameAnimation sGorgonFrameAnim = { .count = 1, .format = 1, .duration = 120 };

const s8 sGorgonWalk[16] = {
    5, 10, 6, 10, 7, 20, 6, 10, 5, 10, 3, 10, 4, 20, 3, 10,
};

const s8 sGorgonTurn[12] = {
    7, 14, 8, 14, 9, 14, 10, 14, 11, 14, 12, 14,
};

const u8 sGreatArmorPartOrder[14] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13,
};

const u8 sGreatArmorFrames67[14] = {
    0, 1, 2, 3, 15, 5, 6, 7, 8, 9, 10, 11, 12, 13,
};

const u8 sGreatArmorFrames69[14] = {
    0, 1, 2, 3, 16, 5, 6, 7, 8, 9, 10, 11, 12, 13,
};

const u8 sGreatArmorAnchors[14] = {
    5, 2, 1, 6, 5, 5, 6, 6, 7, 6, 13, 13, 13, 10,
};

const s8 sGreatArmorChain[14] = {
    6, 5, 4, 0, 1, 7, 2, 3, 8, 9, 11, 13, 12, 10,
};

const s8 sGreatArmorWalkTimes0[3] = {
    30, 26, 22,
};

const s8 sGreatArmorWalkTimes1[3] = {
    24, 22, 20,
};

const s8 sGreatArmorWalkTimes2[3] = {
    30, 30, 30,
};

const s8 sGreatArmorAttackTimes0[3] = {
    48, 40, 40,
};

const s8 sGreatArmorAttackTimes1[3] = {
    40, 30, 30,
};

const s8 sGreatArmorAttackTimes3[3] = {
    36, 30, 30,
};

const s8 sGreatArmorAttackTimes4[3] = {
    26, 20, 20,
};

const s8 sGreatArmorAttackTimes5[3] = {
    14, 10, 10,
};

const s8 sGreatArmorAttackTimes6[3] = {
    32, 26, 26,
};

const s8 sGreatArmorAttackTimes7[3] = {
    48, 48, 48,
};

const s8 sGreatArmorAttackTimes8[3] = {
    24, 20, 20,
};

const u8 sGreatArmorPartTimers[14] = {
    134, 184, 178, 172, 68, 138, 150, 180, 176, 170, 108, 124, 80, 90,
};

const s16 sGreatArmorPartOffsets[14] = {
    -0x24, -0x10, -0x18, -8, -4, 0, -0x20, -0x10,
    -0x18, -8, -8, -8, -0x10, -0x10,
};

