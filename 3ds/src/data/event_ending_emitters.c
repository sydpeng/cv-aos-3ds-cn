/*
 * Generated from the ROM (8 tables).
 * Struct fields that are zero are left out.
 */
#include "types.h"
#include "data/data_0E5364.h"

const struct FragmentFrames sEventSceneEndingFragmentFrames = {
    .frame = {
        0xA, 0xB, 0xC,
    },
};

const struct BurstFrames sEventSceneEndingBurstFrames = {
    .frame = {
        0xC, 0xB, 0xC,
    },
};

const struct BurstAnimations sEventSceneEndingBurstAnimations = {
    .frame = {
        0, 2, 3, 2, 3,
    },
};

const struct BurstPosition sEventSceneEndingBurstPositions[15] = {
    { 0 },
    { .x = -0x14, .y = -0x32, .delay = 5 },
    { .x = 0xA, .y = -0x14, .delay = 5 },
    { .x = -0x1E, .y = 0x1E, .delay = 3 },
    { .x = 0x1E, .y = 0x14, .delay = 3 },
    { .x = 8, .delay = 2 },
    { .x = -0x14, .y = -0x2A, .delay = 2 },
    { .x = 0x12, .y = -0x14, .delay = 1 },
    { .x = -0x1E, .y = 0x26, .delay = 1 },
    { .x = 0x26, .y = 0x14, .delay = 1 },
    { .y = 8, .delay = 1 },
    { .x = -0xC, .y = -0x32, .delay = 1 },
    { .x = 0xA, .y = -0xC, .delay = 1 },
    { .x = -0x16, .y = 0x1E, .delay = 1 },
    { .x = 0x1E, .y = 0x1C, .delay = 1 },
};

const struct EffectStep sEventSceneEndingEmitterBSteps[] = {
    { .x = 0x2A, .y = 0xA, .delay = 1 },
    { .x = 0x1D, .y = 0x37, .delay = 1 },
    { .x = 0x27, .y = 0x2D, .delay = 1 },
    { .x = 0x18, .y = 0x32, .delay = 1 },
    { .x = 0x2F, .y = 0x23, .delay = 1 },
    { .x = 0x2A, .y = 0x1E, .delay = 1 },
    { .x = 0x39, .y = 0x19, .delay = 1 },
    { .x = 0x2F, .y = 0xF, .delay = 1 },
    { .x = 0x22, .y = 0x28, .delay = 1 },
    { .x = 0x34, .y = 0x14, .delay = 1 },
};

const struct EffectSequence sEventSceneEndingEmitterCSequence = {
    .steps = {
        { .delay = 32 },
        { .x = 0xFFEC, .y = 0xFFCE, .delay = 32 },
        { .x = 0xA, .y = 0xFFEC, .delay = 32 },
        { .x = 0xFFE2, .y = 0x1E, .delay = 32 },
        { .x = 0x1E, .y = 0x14, .delay = 32 },
    },
};

const struct EffectStep sEventSceneEndingEmitterDSteps[] = {
    { .x = 0xFFD3, .y = 8, .delay = 1 },
    { .x = 0xFFD8, .y = 0x14, .delay = 1 },
    { .x = 0xFFE2, .y = 0xFFF6, .delay = 1 },
    { .x = 0xFFD8, .delay = 1 },
    { .x = 0xFFC9, .y = 0x12, .delay = 1 },
    { .x = 0xFFCE, .y = 0xA, .delay = 1 },
    { .x = 0xFFDD, .y = 0x26, .delay = 1 },
    { .x = 0xFFDD, .y = 0xFFEE, .delay = 1 },
    { .x = 0xFFE2, .y = 0x1E, .delay = 1 },
    { .x = 0xFFD3, .y = 0x1C, .delay = 1 },
};

const struct EffectSequence sEventSceneEndingEmitterESequence = {
    .steps = {
        { .delay = 8 },
        { .x = 0xFFEC, .y = 0xFFE2, .delay = 8 },
        { .x = 0xA, .y = 0xFFEC, .delay = 8 },
        { .x = 0xFFE2, .y = 0x1E, .delay = 8 },
        { .x = 0x1E, .y = 0x14, .delay = 8 },
    },
};

