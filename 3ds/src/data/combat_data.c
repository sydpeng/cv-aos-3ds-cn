/*
 * sAttackPowerMultipliers, sStatusEffectApplications: generated from the ROM
 * (struct fields that are zero are left out).
 */
#include "types.h"
#include "data/data_0E0B68.h"

const u16 sAttackPowerMultipliers[] = {
    0, 0, 8, 16, 15, 0, 0, 0, // 0
    0, 0, 0, 0, // 8
};

const struct StatusEffectApplication sStatusEffectApplications[] = {
    [0] = {
        .initialCounter = 600,
        .soundId = 0xAE,
    },
    [1] = {
        .initialCounter = 600,
        .soundId = 0xAD,
    },
    [2] = {
        .initialCounter = 15,
        .soundId = 0xB1,
    },
};
