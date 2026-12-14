#include <stdio.h>
#include <string.h>
#include "aos_memory.h"
#include "save_store.h"
#include "bg_and_collision.h"
#include "constants/areas.h"
#include "constants/enemy_ids.h"
#include "structs/entity_template.h"
#include "soul_inventory.h"
#include "constants/main.h"
#include "gba/keys.h"
#include "item_menu.h"
#include "player_level.h"
#include "player_soma.h"
#include "structs/ewram.h"

struct Encounter {
    const char *name;
    u8 area, room;
    u16 cameraY, x, y;
};

static const struct Encounter encounters[] = {
    {"Legion",         AREA_RESERVOIR,   37, 256, 95, 128},
    {"Death",          AREA_CLOCK_TOWER,  7,   0, 96, 128},
    {"Graham",         AREA_TOP_FLOOR,    4,   0, 80, 128},
    {"Chaos",          AREA_REALM,       20,   0, 80, 128},
    {"Creaking Skull", AREA_CORRIDOR,    10,   0, 96, 128},
};
enum { COUNT = sizeof(encounters) / sizeof(encounters[0]) };
static int selected, hits, fireHits;

typedef struct EwramData_EntityData Entity;
extern void GrahamFirstForm_Update(Entity *);
extern void GrahamSpreadProjectile_Update(Entity *);
extern void GrahamShotPart_Update(Entity *);
extern void GrahamSpiralProjectile_Update(Entity *);
extern void __real_Enemy_CheckHitPlayer(Entity *);

/* 只观察实际碰撞前后的变化，不主动触发伤害或切换阶段。 */
void __wrap_Enemy_CheckHitPlayer(Entity *entity)
{
    int before = hits;
    u16 hp = entity->hp;
    __real_Enemy_CheckHitPlayer(entity);
    if (encounters[selected].area != AREA_TOP_FLOOR) return;
    if (entity->updateFunc == GrahamFirstForm_Update && hp != entity->hp)
        printf("\x1b[14;1HGraham I  HP %d -> %d       ", hp, (s16)entity->hp);
    if (hits != before && (entity->updateFunc == GrahamSpreadProjectile_Update ||
                           entity->updateFunc == GrahamShotPart_Update ||
                           entity->updateFunc == GrahamSpiralProjectile_Update))
        printf("\x1b[15;1HFireball hits %d     ", ++fireHits);
}

/* 大骷髅的回复球与随机蓝魂是两种独立掉落。仅测试版可补生成缺失的魂。 */
static int forceSoul, checkingDrop, recoveryPending;
static Entity *skullSoul;
extern void __real_Enemy_DropRewards(Entity *);
extern Entity *__real_SoulPickup_Create(s32, s32, s32, s32, s32);
extern void __real_Pickup_Collect(Entity *);
extern void __real_Player_RestoreHPAndMP(void);

Entity *__wrap_SoulPickup_Create(s32 x, s32 y, s32 kind, s32 index, s32 stationary)
{
    Entity *pickup = __real_SoulPickup_Create(x, y, kind, index, stationary);
    if (checkingDrop) skullSoul = pickup;
    return pickup;
}

void __wrap_Enemy_DropRewards(Entity *enemy)
{
    if (enemy->enemyId != ENEMY_ID_CREAKING_SKULL || !enemy->spawnParam0) {
        __real_Enemy_DropRewards(enemy);
        return;
    }
    checkingDrop = 1;
    __real_Enemy_DropRewards(enemy);
    checkingDrop = 0;
    recoveryPending = 1;
    const struct EntityTemplate *info = &sEnemyData[ENEMY_ID_CREAKING_SKULL];
    int natural = skullSoul != NULL;
    if (!natural && forceSoul)
        skullSoul = __real_SoulPickup_Create((s16)enemy->posX.part16.integer,
            (s16)enemy->posY.part16.integer - 8, info->soulType, info->soulIndex - 1, 0);
    printf("\x1b[15;1HBlue soul   %s       ", natural ? "Normal drop" :
           skullSoul ? "Test drop" : forceSoul ? "Spawn failed" : "No drop");
}

void __wrap_Pickup_Collect(Entity *pickup)
{
    __real_Pickup_Collect(pickup);
    if (pickup == skullSoul) {
        const struct EntityTemplate *info = &sEnemyData[ENEMY_ID_CREAKING_SKULL];
        printf("\x1b[16;1HBlue #%d    Owned %d", info->soulIndex,
               SoulInventory_GetSoulTotal(info->soulType, info->soulIndex - 1));
        skullSoul = NULL;
    }
}

void __wrap_Player_RestoreHPAndMP(void)
{
    __real_Player_RestoreHPAndMP();
    if (recoveryPending) {
        printf("\x1b[17;1HRecovery orb   HP / MP restored");
        recoveryPending = 0;
    }
}

/* No persistent save backend is linked into this executable. */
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
    printf("\x1b[12;1HHits %d   Last damage %ld     ", ++hits, (long)damage);
}

s32 __wrap_GameModeResetUpdate(void)
{
    struct GameState *g = &gEwramData->gameState;
    u16 keys = gEwramData->inputData.newInput;
    if (keys & KEY_UP) selected = (selected + COUNT - 1) % COUNT;
    if (keys & KEY_DOWN) selected = (selected + 1) % COUNT;
    if (!gEwramData->gameModeUpdateStage || (keys & (KEY_UP | KEY_DOWN))) {
        gEwramData->gameModeUpdateStage = 1;
        printf("\x1b[2J\x1b[8;1H  BOSS TEST    /    PROFILE 21\n\n");
        for (int i = 0; i < COUNT; ++i)
            printf("  %c  %s\n", selected == i ? '>' : ' ', encounters[i].name);
        printf("\n  UP / DOWN   Select\n  A           Enter room\n\n  HP protected  |  Saves disabled\n");
        if (encounters[selected].area == AREA_CORRIDOR)
            printf("\n  R + A       Test blue soul drop\n");
        return GAME_MODE_SAME_MODE;
    }
    if (!(keys & KEY_A)) return GAME_MODE_SAME_MODE;

    const struct Encounter *boss = &encounters[selected];
    forceSoul = boss->area == AREA_CORRIDOR && (gEwramData->inputData.heldInput & KEY_R);
    checkingDrop = recoveryPending = 0;
    skullSoul = NULL;
    g->language = 1;
    g->systemFlags |= 2;
    Player_InitNewGameIfNeeded();
    Player_SetLevel(50);
    Player_EquipItem(2, 0x3a);
    gEwramData->playerStatus.weaponInventory[0x3a] = 1;
    gEwramData->playerStatus.currentHP = gEwramData->playerStatus.maxHP;
    gEwramData->playerStatus.currentMP = gEwramData->playerStatus.maxMP;
    g->currentArea = boss->area;
    g->currentRoom = boss->room;
    g->savedCameraX = 0;
    g->savedCameraY = boss->cameraY;
    g->savedPlayerX = boss->x;
    g->savedPlayerY = boss->y;
    g->roomData = GetRoomPointer(boss->area, boss->room);
    hits = fireHits = 0;
    printf("\x1b[2J\x1b[8;1HBOSS TEST  /  %s\nHP protected  |  Saves disabled\nSTART + SELECT   Boss list\n", boss->name);
    if (boss->area == AREA_CORRIDOR)
        printf("\x1b[14;1HDrop mode   %s", forceSoul ? "Guaranteed" : "Random");
    return GAME_MODE_IN_GAME;
}
