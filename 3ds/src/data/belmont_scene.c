/*
 * Belmont: walk profile, scene objects and melee sounds.
 *
 * Generated from the ROM (3 tables).
 * Struct fields that are zero are left out.
 * Tables that lie next to each other in the ROM share one file (link order).
 */
#include "types.h"
#include "data/data_4F1444.h"
#include "constants/room_entities.h"

const s16 sBelmontMoveProfile[] = {
    1, -0x10, 0, 6, -8, 0,
};

const struct RoomEntityRecord sBelmontSceneObjects[] = {
    { .x = 0x84, .y = 0xAF, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_EVENT_SCENE_CONTROLLER, .spawnParam0 = 0x13 },
    { .x = 0x84, .y = 0xAF, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_EVENT_SCENE_CONTROLLER, .spawnParam0 = 0x14, .spawnParam1 = 0x39 },
    { .x = 0x84, .y = 0xAF, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_EVENT_SCENE_CONTROLLER, .spawnParam0 = 0x15 },
};

const u16 sBelmontMeleeSounds[] = {
    0x1DF, 0x1E0,
};

