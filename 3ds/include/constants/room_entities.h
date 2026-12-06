#ifndef ROOM_ENTITIES_CONSTANTS_H
#define ROOM_ENTITIES_CONSTANTS_H

/* struct RoomEntityRecord.kind: which spawn path RoomEntity_Spawn takes. */
#define ROOM_ENTITY_KIND_ENEMY         1 /* entityId indexes sEnemyData */
#define ROOM_ENTITY_KIND_OBJECT        2 /* entityId indexes sObjectUpdateFuncs / sObjectCreateFuncs */
#define ROOM_ENTITY_KIND_PICKUP_SOURCE 3
/* Items placed in a room. spawnParam0 is the collectedPickupFlags bit, the
 * item is entityId = ITEM_CATEGORY_* (spawnParam1 = index in the category)
 * or ROOM_ITEM_SOUL_BASE + SOUL_TYPE_* (spawnParam1 = soul number). */
#define ROOM_ENTITY_KIND_ITEM            4 /* Soma only, until collected */
#define ROOM_ENTITY_KIND_HARD_MODE_ITEM  5 /* as ITEM, only in hard mode; no souls */
#define ROOM_ENTITY_KIND_COMPLETION_ITEM 6 /* as ITEM, only with all souls and none of the item owned */

/* entityId of a soul container: ROOM_ITEM_SOUL_BASE + SOUL_TYPE_*. */
#define ROOM_ITEM_SOUL_BASE 5

/* Last record of every room entity list. */
#define ROOM_ENTITY_LIST_END { .x = 0x7FFF, .y = 0x7FFF }

/* Object ids (struct RoomEntityRecord.entityId for ROOM_ENTITY_KIND_OBJECT):
 * index into sObjectCreateFuncs / sObjectUpdateFuncs, named after the
 * create function. */
#define OBJECT_ID_GATE                      0
#define OBJECT_ID_PUSH_BLOCK_GROUP          1
#define OBJECT_ID_BOSS_DOOR                 2
#define OBJECT_ID_LINK_PLAY_DOOR            3
#define OBJECT_ID_ONE_WAY_BOSS_DOOR         4
#define OBJECT_ID_PROXIMITY_DOOR            5
#define OBJECT_ID_BARRIER_DOOR              6
#define OBJECT_ID_ROOM_EFFECT               7
#define OBJECT_ID_BREAKABLE_BLOCK           8
#define OBJECT_ID_CRUMBLING_WALL            9
#define OBJECT_ID_BOSS_SPAWNER              10 /* BossFlagEnemySpawner */
#define OBJECT_ID_FLAG_SPAWNER              11 /* GameFlagEnemySpawner */
#define OBJECT_ID_TRIGGER_ZONE              12
#define OBJECT_ID_SWINGING_PLATFORM         13
#define OBJECT_ID_BREAKABLE_PROP            14
#define OBJECT_ID_CANDLE                    15
#define OBJECT_ID_BOSS_RUSH_RESULT          16
#define OBJECT_ID_BOSS_RUSH_TIMER_STARTER   17
#define OBJECT_ID_ROOM_DECORATION           18
#define OBJECT_ID_WRECKING_BALL             19
#define OBJECT_ID_ROLLER                    20
#define OBJECT_ID_CHAOTIC_REALM_PORTAL      21
#define OBJECT_ID_CHAOTIC_REALM_VORTEX      22
#define OBJECT_ID_ELEVATOR                  23
#define OBJECT_ID_BREAKABLE_COIN_CONTAINER  24
#define OBJECT_ID_SPINNING_BLADE            25
#define OBJECT_ID_EMPTY_1A                  26
#define OBJECT_ID_CONVEYOR_SWITCH           27
#define OBJECT_ID_SAVE_POINT                28
#define OBJECT_ID_SAVE_WARP_ROOM_WALL       29
#define OBJECT_ID_EMPTY_1E                  30
#define OBJECT_ID_WARP_ROOM                 31
#define OBJECT_ID_EVENT_SCENE_CONTROLLER    32
#define OBJECT_ID_CRUSHER                   33
#define OBJECT_ID_INPUT_CHALLENGE_PLATFORM  34
#define OBJECT_ID_ARENA_ANIMATED_PROP       35
#define OBJECT_ID_FLICKERING_FLAME          36
#define OBJECT_ID_LEGION_WALKING_CORPSE     37
#define OBJECT_ID_POP_UP_TRAP               38
#define OBJECT_ID_POP_UP_TRAP_LARGE         39
#define OBJECT_ID_POP_UP_TRAP_SMALL         40
#define OBJECT_ID_VERTICAL_PLATFORM         41
#define OBJECT_ID_HORIZONTAL_PLATFORM       42
#define OBJECT_ID_GARDEN_ANIMATED_PROP      43
#define OBJECT_ID_DRIFTING_CLOUDS           44
#define OBJECT_ID_REACTIVE_PROP             45
#define OBJECT_ID_PROXIMITY_BURST           46
#define OBJECT_ID_JULIUS_ARENA_PROP         47
#define OBJECT_ID_LEAF_SPAWNER              48
#define OBJECT_ID_JULIUS_ARENA_DEBRIS       49
#define OBJECT_ID_CRUMBLING_PLATFORM        50
#define OBJECT_ID_SPARK_EMITTER             51
#define OBJECT_ID_PENDULUM_PLATFORM         52
#define OBJECT_ID_FLOOR_SWITCH_GATE         53
#define OBJECT_ID_ROTATING_PLATFORM         54
#define OBJECT_ID_SWING_DOOR                55
#define OBJECT_ID_COUNT                     56

#endif // ROOM_ENTITIES_CONSTANTS_H
