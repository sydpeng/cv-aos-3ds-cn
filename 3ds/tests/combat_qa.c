#include <stdio.h>
#include <string.h>
#include "aos_memory.h"
#include "bg_and_collision.h"
#include "constants/areas.h"
#include "constants/main.h"
#include "gba/keys.h"
#include "player_core.h"
#include "player_level.h"
#include "player_soma.h"
#include "save_store.h"
#include "soul_inventory.h"

typedef struct EwramData_EntityData Entity;
extern void EnemyZombieUpdate(Entity *);
extern s32 __real_GameModeInGameUpdate(void);

enum { LEGION, CORRIDOR, CROWD, SCENE_COUNT };
static const char *const scenes[SCENE_COUNT] = {
    "Legion / Flame Demon + Buer",
    "Corridor / Flame Demon + Buer",
    "Crowd x8 / Lightning Doll + Death"
};
static int selected, hits;

int SaveStore_Load(void)
{
    memset(gSram, 0, sizeof(gSram));
    return 0;
}

int SaveStore_Commit(void)
{
    return 0;
}

void BossQA_RecordHit(s32 damage)
{
    printf("\x1b[15;1HHits %d  Last damage %ld    ", ++hits, (long)damage);
}

s32 __wrap_GameModeResetUpdate(void)
{
    struct GameState *g = &gEwramData->gameState;
    u16 keys = gEwramData->inputData.newInput;
    if (keys & KEY_UP) selected = (selected + SCENE_COUNT - 1) % SCENE_COUNT;
    if (keys & KEY_DOWN) selected = (selected + 1) % SCENE_COUNT;
    if (!gEwramData->gameModeUpdateStage || (keys & (KEY_UP | KEY_DOWN))) {
        gEwramData->gameModeUpdateStage = 1;
        printf("\x1b[2J\x1b[8;1HCOMBAT TEST  /  PROFILE 27\n\n");
        for (int i = 0; i < SCENE_COUNT; ++i)
            printf(" %c %s\n", i == selected ? '>' : ' ', scenes[i]);
        printf("\nUP / DOWN   Select     A   Start\nHP / MP protected  |  Saves disabled\n");
        return GAME_MODE_SAME_MODE;
    }
    if (!(keys & KEY_A)) return GAME_MODE_SAME_MODE;

    hits = 0;
    g->language = 1;
    g->systemFlags |= 2;
    Player_InitNewGameIfNeeded();
    Player_SetLevel(30);
    int red = selected == CROWD ? 45 : 44;
    int blue = selected == CROWD ? 24 : 4;
    SoulInventory_AddAmountToSoulTotal(0, red - 1, 1);
    SoulInventory_AddAmountToSoulTotal(1, blue - 1, 1);
    Player_EquipSoulsAndRestore(red, blue, 0);
    g->currentArea = selected == LEGION ? AREA_RESERVOIR : AREA_CORRIDOR;
    g->currentRoom = selected == LEGION ? 37 : 22;
    g->savedCameraX = 0;
    g->savedCameraY = selected == LEGION ? 256 : 0;
    g->savedPlayerX = 95;
    g->savedPlayerY = 128;
    g->roomData = GetRoomPointer(g->currentArea, g->currentRoom);
    printf("\x1b[2J\x1b[8;1H%s\nHP / MP protected  |  Saves disabled\n"
           "UP + B   Red soul     R   Blue soul\nSTART + SELECT   Scene list\n", scenes[selected]);
    return GAME_MODE_IN_GAME;
}

s32 __wrap_GameModeInGameUpdate(void)
{
    s32 result = __real_GameModeInGameUpdate();
    gEwramData->playerStatus.currentMP = gEwramData->playerStatus.maxMP;
    /* 仅加压场景修改走廊 22 房间的僵尸生成器，保留原版生成间隔。 */
    struct GameState *g = &gEwramData->gameState;
    if (selected == CROWD && g->currentRoomDefinition == GetRoomPointer(AREA_CORRIDOR, 22)) {
        Entity *entities = gEwramData->entityData;
        for (unsigned i = 0; i < sizeof(gEwramData->entityData) / sizeof(*entities); ++i)
            if (entities[i].updateFunc == EnemyZombieUpdate && entities[i].state == 3)
                entities[i].spawnParam0 = 8;
    }
    return result;
}
