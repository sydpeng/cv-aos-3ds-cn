/*
 * Arachne leg frames, Golem part layouts and timers.
 *
 * Generated from the ROM (17 tables).
 * Struct fields that are zero are left out.
 * Tables that lie next to each other in the ROM share one file (link order).
 */
#include "types.h"
#include "data/data_118B48.h"

const u8 sArachneLegsFrames[] = {
    21, 21, 21, 21, 21, 21, 21, 21, 22, 22, 22, 22, 22, 22, 22, 23,
    23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 24, 24, 24,
    24, 24, 24, 24,
};

const u8 sGolemFrames[11] = {
    7, 8, 9, 11, 4, 5, 6, 7, 8, 9, 11,
};

const u8 sGolemFrames65[11] = {
    7, 8, 9, 11, 14, 5, 6, 7, 8, 9, 11,
};

const u8 sGolemFrames22[11] = {
    7, 8, 9, 11, 13, 12, 6, 7, 8, 9, 11,
};

const u8 sGolemFrames22Rare[11] = {
    7, 8, 9, 11, 15, 12, 6, 7, 8, 9, 11,
};

const u8 sGolemFrames50[11] = {
    19, 20, 22, 24, 21, 17, 18, 19, 20, 22, 24,
};

const u8 sGolemAnchors[11] = {
    1, 1, 3, 3, 4, 5, 6, 8, 8, 10, 10,
};

const s8 sGolemOrder[11] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10,
};

const s8 sGolemOrder50[11] = {
    0, 1, 2, 3, 5, 4, 6, 7, 8, 9, 10,
};

const u8 sGolemHopTimes[4] = {
    28, 20, 24, 24,
};

const u8 sGolemLandTimes[4] = {
    30, 24, 30, 30,
};

const s8 sGolemChain[11] = {
    6, 5, 4, 0, 1, 2, 3, 7, 8, 9, 10,
};

const u8 sGolemStompRaiseTimes[4] = {
    26, 21, 26, 26,
};

const u8 sGolemStompHoldTimes[4] = {
    18, 14, 18, 18,
};

const u8 sGolemPunchWindupTimes[4] = {
    28, 21, 28, 28,
};

const u8 sGolemPunchHoldTimes[4] = {
    20, 14, 20, 20,
};

const u8 sGolemDelay[4] = {
    40, 20, 40, 40,
};

