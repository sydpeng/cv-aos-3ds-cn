/*
 * sBreakablePropDrops, sBossRushRewards: generated from the ROM (struct fields
 * that are zero are left out).
 */
#include "types.h"
#include "data/data_4F1444.h"

const u8 sBreakablePropDrops[][4] = {
    [0] = { 0, 0, 0, 0 },
    [1] = { 0, 1, 0, 0 },
    [2] = { 1, 0, 0, 0 },
    [3] = { 1, 1, 0, 0 },
    [4] = { 1, 2, 0, 0 },
    [5] = { 1, 3, 0, 0 },
    [6] = { 1, 4, 0, 0 },
    [7] = { 1, 5, 0, 0 },
};

const struct BossRushReward sBossRushRewards[] = {
    [0] = {
        .maxValue = 14400,
        .item = 0x5B,
    },
    [1] = {
        .maxValue = 18000,
        .item = 0x5A,
    },
    [2] = {
        .maxValue = 21600,
        .item = 0x45,
    },
};
