#include "debug_test_menu.h"
#include "core.h"
#include "bg_and_collision.h"
#include "room_entities.h"
#include "player_core.h"
#include "player_level.h"
#include "graphics.h"
#include "gameplay.h"
#include "entity_util.h"
#include "sound.h"
#include "gba.h"

#include "constants/main.h"

#include "data/interrupt_table.h"
#include "data/debug_font.h"

#include "structs/agb_sram.h"
#include "structs/ewram.h"
#include "structs/main.h"
#include "damage_numbers.h"
#include "hitbox.h"
#include "item_menu.h"
#include "math_anim.h"
#include "oam.h"
#include "obj_gfx.h"
#include "palette.h"
#include "pause_menu.h"
#include "text12.h"
#include "in_game.h"
#include "map_flags.h"
#include "map_screen.h"
#include "entity_common.h"
#include "data/data_118B48.h"
#include "data/data_4F1444.h"
#include "structs/entity_template.h"
#include "entity_hit.h"
#include "menu_common.h"
#include "enemy_common.h"
#include "constants/songs.h"
#include "constants/entity_states.h"

struct DebugTestMenuMenuEntry {
    u8 *label; // pointer to string
    s32 (*handler)(void);
}; /* size = 0x8 */
struct DebugTestMenuMenuEntry sDebugTestMenuMenuEntries[] = {
    [0] = {
        .label = "ENEMY",
        .handler = DebugTestMenu_EnemyTest
    },
    [1] = {
        .label = "SDTEST",
        .handler = DebugTestMenu_SoundTest
    },
    [2] = {
        .label = "START",
        .handler = DebugTestMenu_StartGame
    },
    [3] = {
        .label = "OBJTEST",
        .handler = DebugTestMenu_ObjTest
    }
};

const u8 pad_080e1f72[] = {0, 0};

const struct SolidObjectCallbackStorage sDebugPlatformCallbacks = {
    .flags = 1,
    .ceilingCorrection = SolidObject_NoCorrection,
    .floorCorrection = DebugPlatform_FloorCorrection,
    .wallRightCorrection = SolidObject_NoCorrection,
    .wallLeftCorrection = SolidObject_NoCorrection,
    .push = DebugPlatform_GetCarryVelocity,
};

extern const u16 sEnemyNameTextIds[];

/* States of DebugStartGame (entity->state). */
enum {
    DEBUG_START_GAME_STATE_LOAD = 0,
    DEBUG_START_GAME_STATE_PLAY = 1,
    DEBUG_START_GAME_STATE_ROOM_TRANSITION = 2,
};

/* States of DebugEnemyTest (entity->state). */
enum {
    DEBUG_ENEMY_TEST_STATE_DRAW = 0,
    DEBUG_ENEMY_TEST_STATE_SELECT = 1,
    DEBUG_ENEMY_TEST_STATE_LOAD = 2,
    DEBUG_ENEMY_TEST_STATE_SPAWN = 3,
    DEBUG_ENEMY_TEST_STATE_PLAY = 4,
    DEBUG_ENEMY_TEST_STATE_ROOM_TRANSITION = 5,
    DEBUG_ENEMY_TEST_STATE_PAUSE = 6,
    DEBUG_ENEMY_TEST_STATE_EXIT = 7,
};

/* States of DebugTestEnemy (entity->state). */
enum {
    DEBUG_TEST_ENEMY_STATE_INIT = 0,
    DEBUG_TEST_ENEMY_STATE_CIRCLE = 1,
    DEBUG_TEST_ENEMY_STATE_DEATH = 2,
};

/**
 * @brief 35930 | Debug test menu (debug menu entry "1967"): ENEMY / SDTEST / START / OBJTEST
 * 
 * @return s32 Game mode, -1 is no change, -2 is next game mode, else the specified game mode
 */
s32 GameModeDebugTestMenuUpdate(void)
{
    s32 gameMode;
    struct DebugTestMenuMenuEntry *option;
    u32 i;

    gameMode = GAME_MODE_SAME_MODE;
    option = sDebugTestMenuMenuEntries;

    switch (gEwramData->gameModeUpdateStage)
    {
        case 0:
            gEwramData->bgPalette.base[0][0] = 0xFFFF;
            gEwramData->bgPalette.uploaded = 0;
            gDisplayRegisters.bgCnt[0] = 0x1C00;

            for (i = 0; i < 4; i++)
            {
                BgCmdBuffer_WriteString(8, i * 2 + 4, 1, option->label);
                option += 1;
            }

            gEwramData->gameModeUpdateStage += 1;
            break;

        case 1:
            if (gEwramData->inputData.repeatedInput & KEY_DOWN)
            {
                if (gEwramData->gameModeSubStage < 3)
                {
                    gEwramData->gameModeSubStage += 1;
                }
            }
            else if (gEwramData->inputData.repeatedInput & KEY_UP)
            {
                if (gEwramData->gameModeSubStage != 0)
                {
                    gEwramData->gameModeSubStage -= 1;
                }
            }

            for (i = 0; i < 4; i++)
            {
                BgCmdBuffer_WriteString(6, i * 2 + 4, 1, " ");
            }

            BgCmdBuffer_WriteString(6, gEwramData->gameModeSubStage * 2 + 4, 1, "+");
            if (gEwramData->inputData.newInput & 1)
            {
                DMA_FILL_32(3, 0, &gEwramData->debugMenuWork, sizeof(gEwramData->debugMenuWork));
                gEwramData->gameState.subMode = gEwramData->gameState.subModeStep = gEwramData->gameState.subModeCounter = 0;
                gEwramData->gameModeUpdateStage += 1;
            }
            break;

        case 2:
            DMA_FILL_32(3, 0, BG_SCREEN_ADDR(28), 0x800);
            gEwramData->gameModeUpdateStage += 1;
            break;

        case 3:
            gameMode = sDebugTestMenuMenuEntries[gEwramData->gameModeSubStage].handler();
            break;
    }

    return gameMode;
}

const u8 pad_080e1f92[] = {0,0};

/**
 * @brief Unreferenced: every 100 calls create a DebugTestEnemy entity in the
 * first free of five slots, forgetting slots whose entity was freed.
 */
void DebugTestMenu_UpdateTestEnemySpawner(struct DebugEnemySpawnerState *spawner)
{
    s32 i;
    struct EwramData_EntityData *child;

    switch (spawner->state)
    {
        case 0:
            for (i = 0; i < 5; i++)
            {
                spawner->spawnedEntities[i] = NULL;
            }
            spawner->spawnCounter = 100;
            spawner->state += 1;
            break;

        case 1:
            if (spawner->spawnCounter++ < 100)
                break;

            spawner->spawnCounter = 0;

            for (i = 0; i < 5; i++)
            {
                if (spawner->spawnedEntities[i] == NULL)
                {
                    child = EntityCreateInRange(ENTITY_SLOT_OBJECT_FIRST, ENTITY_SLOT_OBJECT_LAST, DebugTestEnemy_Update);
                    if (child != NULL)
                    {
                        child->posX.part16.integer = 160 + i * 10;
                        child->posY.part16.integer = 0x50;
                        spawner->spawnedEntities[i] = child;
                        break;
                    }
                }
                else if (spawner->spawnedEntities[i]->updateFunc == NULL)
                {
                    spawner->spawnedEntities[i] = NULL;
                }
            }

            break;
    }
}

/**
 * @brief START entry: load room sRealm13 with level 99 and fixed souls
 * and equipment, then run entities, HUD and room transitions.
 */
s32 DebugTestMenu_StartGame(void)
{
    switch ((&gEwramData->debugMenuWork)->state)
    {
        case DEBUG_START_GAME_STATE_LOAD:
            gEwramData->gameState.currentRoomDefinition = &sRealm13;
            Player_SetLevel(0x63);
            Player_EquipSoulsAndRestore(5, 3, 2);
            Player_EquipItem(2, 0x19);
            Player_EquipItem(0, 8);
            Player_EquipItem(1, 0x24);
            return 4;

        case DEBUG_START_GAME_STATE_PLAY:
            Entity_UpdateAll();
            if (!gEwramData->paused)
            {
                InGame_UpdateTimerAndHud();
            }
            ScreenShake_Update();

            if (Room_IsPlayerInside(gEwramData->playerState.player) == 0)
            {
                RoomTransition_Begin(&gEwramData->gameState);
                (&gEwramData->debugMenuWork)->state = 2;
            }
            else
            {
                RoomEntity_SpawnOnScroll();
            }
            break;

        case DEBUG_START_GAME_STATE_ROOM_TRANSITION:
            Entity_UpdateAll();
            if (RoomTransition_Update(&gEwramData->gameState) != 0)
            {
                Map_MarkCurrentCell(&gEwramData->gameState);
                (&gEwramData->debugMenuWork)->state = 1;
            }
            break;
    }

    ItemIconCache_InvalidateUpload();
    return -1;
}

/**
 * @brief Change a menu value by one with the inc / dec keys and wrap it to
 * min..max.
 */
static inline void DebugTestMenu_AdjustValue(u32 incKey, u32 decKey, s16 *value, s16 min, s16 max)
{
    if (gEwramData->inputData.repeatedInput & incKey)
        *value += 1;
    else if (gEwramData->inputData.repeatedInput & decKey)
        *value -= 1;

    if (*value > max)
        *value = min;
    else if (*value < min)
        *value = max;
}

/**
 * @brief DebugTestMenu_AdjustValue with a second pair of keys that change the
 * value by ten.
 */
static inline void DebugTestMenu_AdjustValueFast(u32 incKey, u32 decKey, u32 inc10Key, u32 dec10Key,
                                                 s16 *value, s16 min, s16 max)
{
    if (gEwramData->inputData.repeatedInput & incKey)
        *value += 1;
    else if (gEwramData->inputData.repeatedInput & decKey)
        *value -= 1;

    if (gEwramData->inputData.repeatedInput & inc10Key)
        *value += 10;
    if (gEwramData->inputData.repeatedInput & dec10Key)
        *value -= 10;

    if (*value > max)
        *value = min;
    else if (*value < min)
        *value = max;
}

/**
 * @brief Change the selected enemy id (0..0x70) with Up/Down/Left/Right,
 * reprint its name, and on A or B choose 1 or 5 enemies; return 1 on a
 * choice.
 */
s32 DebugTestMenu_HandleEnemySelectInput(void)
{
    u8 pad[0x40];
    s16 *selection;
    s16 prevEnemy;

    selection = &(&gEwramData->debugMenuWork)->selection;
    prevEnemy = (&gEwramData->debugMenuWork)->selection;
    DebugTestMenu_AdjustValueFast(0x40, 0x80, 0x10, 0x20, selection, 0, 0x70); // UP, DOWN, RIGHT, LEFT

    if (prevEnemy != (&gEwramData->debugMenuWork)->selection)
    {
        Text8_SetRegion(0, 1, 0xF, 1);
        Text8_ClearRegion();
        Text8_Print((void *)Text_GetLocalizedEntry(sEnemyNameTextIds[(&gEwramData->debugMenuWork)->selection]), 0);
    }

    if (gEwramData->inputData.newInput & 1)
    {
        (&gEwramData->debugMenuWork)->spawnCount = 1;
        return 1;
    }

    if (gEwramData->inputData.newInput & 2)
    {
        (&gEwramData->debugMenuWork)->spawnCount = 5;
        return 1;
    }

    return 0;
}


/**
 * @brief ENEMY entry: choose an enemy from sEnemyData, load the test room
 * with a levelled player and spawn the chosen number of that enemy;
 * L+R returns to the selection.
 */
s32 DebugTestMenu_EnemyTest(void)
{
    u8 pad[0x40];
    s32 flip;
    s32 i;
    struct EwramData_EntityData *child;
    struct PlayerStatus *playerStatus;
    struct GameState *gameState;
    const struct EntityTemplate *enemy;
    s32 x;
    s32 halfWidth;
    struct BgLayerState *bg1Info;

    gameState = &gEwramData->gameState;
    playerStatus = &gEwramData->playerStatus;

    switch ((&gEwramData->debugMenuWork)->state)
    {
        case DEBUG_ENEMY_TEST_STATE_DRAW:
            Text_SetTileBuffer(VRAM_BASE);
            Text_SetForegroundColor(1);
            Text_SetBackgroundColor(0);
            Text8_SetRegion(0, 1, 0x10, 1);
            Text8_ClearRegion();
            Text8_Print((void *)Text_GetLocalizedEntry(sEnemyNameTextIds[(&gEwramData->debugMenuWork)->selection]), 0);
            HudMap_WriteTiles(8, 0xC, 0x1020, 0xA);
            (&gEwramData->debugMenuWork)->state = 1;
            /* fallthrough */
        case DEBUG_ENEMY_TEST_STATE_SELECT:
            if (DebugTestMenu_HandleEnemySelectInput() == 0)
            {
                break;
            }

            (&gEwramData->debugMenuWork)->state = 2;
        case DEBUG_ENEMY_TEST_STATE_LOAD:
            gEwramData->gameState.currentRoomDefinition = &sDebugTestMenuRoom;
            playerStatus->currentLevel = 0;
            InGame_InitScene();
            (&gEwramData->debugMenuWork)->state = 3;

            if (gEwramData->inputData.heldInput & KEY_R)
            {
                Player_SetLevel(0x1E);
            }
            else if (gEwramData->inputData.heldInput & KEY_L)
            {
                Player_SetLevel(0x14);
            }
            else if (gEwramData->inputData.heldInput & 8)
            {
                Player_SetLevel(0xA);
            }
            else if (gEwramData->inputData.heldInput & 4)
            {
                Player_SetLevel(0x32);
            }
            else
            {
                Player_SetLevel(0x63);
            }

            Player_EquipSoulsAndRestore(5, 4, 0);
            Player_EquipItem(2, 8);
            Player_EquipItem(0, 5);
            Player_EquipItem(1, 0x27);
            break;

        case DEBUG_ENEMY_TEST_STATE_SPAWN:
            Player_RestoreHPAndMP();

            for (i = 0; i < (&gEwramData->debugMenuWork)->spawnCount; i++)
            {
                child = EntityCreateInRange(ENTITY_SLOT_OBJECT_FIRST, ENTITY_SLOT_OBJECT_LAST, EntityUpdateNothing);
                if (child == NULL)
                    continue;

                x = (i << 5) + 0x100;
                halfWidth = ((u32)(&gEwramData->debugMenuWork)->spawnCount >> 1) << 5;
                x -= halfWidth;
                bg1Info = &gEwramData->bgInfo[1];
                child->posX.part16.integer = x - bg1Info->xPos.part16.integer;
                child->posY.part16.integer = 0x90 - bg1Info->yPos.part16.integer;

                flip = 0;
                if (child->posX.whole < gEwramData->playerState.player->posX.whole)
                {
                    flip = 1;
                }
                child->flipX = flip;
                child->scrollWithBg = 1;

                child->spawnParam0 = 0;
                child->spawnParam1 = 0;
                child->spawnIndex = 0;
                child->enemyId = (&gEwramData->debugMenuWork)->selection;
                child->drawFunc = Sprite_DrawEntity;
                enemy = &sEnemyData[(&gEwramData->debugMenuWork)->selection];
                child->hp = enemy->hp;
                child->updateFunc = enemy->updateFunc;
                enemy->createFunc(child);
            }

            (&gEwramData->debugMenuWork)->state = 4;
            break;

        case DEBUG_ENEMY_TEST_STATE_PLAY:
            Entity_UpdateAll();
            if (!(gEwramData->paused))
            {
                InGame_UpdateTimerAndHud();
            }
            ScreenShake_Update();

            if (Room_IsPlayerInside(gEwramData->playerState.player) == 0)
            {
                RoomTransition_Begin(&gEwramData->gameState);
                (&gEwramData->debugMenuWork)->state = 5;
            }
            else
            {
                RoomEntity_SpawnOnScroll();
            }

            if ((gEwramData->inputData.heldInput & (0x200 | 0x100)) == (0x200 | 0x100))
            {
                (&gEwramData->debugMenuWork)->state = 7;
                EntityDeleteAll();
                ObjTiles_Init();
                Obj_Init();
                Sprite_Init();
                Palette_Init();
                Text_Initialize();
            }
            else if ((gEwramData->inputData.newInput & 1) && gEwramData->paused)
            {
                PauseMenu_Enter(gameState);
                (&gEwramData->debugMenuWork)->state = 6;
            }
            else
            {
                ItemIconCache_InvalidateUpload();
            }
            break;

        case DEBUG_ENEMY_TEST_STATE_ROOM_TRANSITION:
            Entity_UpdateAll();
            if (RoomTransition_Update(&gEwramData->gameState) != 0)
            {
                (&gEwramData->debugMenuWork)->state = 3;
            }
            break;

        case DEBUG_ENEMY_TEST_STATE_PAUSE:
            if (PauseMenu_Update(gameState) != 0)
            {
                (&gEwramData->debugMenuWork)->state = 4;
            }
            break;

        case DEBUG_ENEMY_TEST_STATE_EXIT:
            DMA_FILL_32(3, 0, BG_SCREEN_ADDR(28), 0x800);
            DMA_FILL_32(3, 0, BG_SCREEN_ADDR(29), 0x800);
            DMA_FILL_32(3, 0, BG_SCREEN_ADDR(30), 0x800);
            DMA_FILL_32(3, 0, BG_SCREEN_ADDR(31), 0x800);
            gEwramData->bgPalette.base[0][0] = 0xFFFF;
            gEwramData->bgPalette.uploaded = 0;
            (&gEwramData->debugMenuWork)->state = 0;
            break;
    }

    return -1;
}

const u8 sDebugTestMenuGfx[] = {
    0x02, 0x04, 0x02, 0x01, 0xA4, 0x42, 0x1F, 0x08, 0xA8, 0x52, 0x1F, 0x08, 0xAC, 0x62, 0x1F, 0x08, 
    0xB0, 0x72, 0x1F, 0x08, 
};

/**
 * @brief OBJTEST viewer entity: show the sprite at sJuliusSpriteSheet and step
 * its animation index with Up/Down.
 */
void DebugTestMenuObjTestViewer_Update(struct EwramData_EntityData *entity)
{
    s32 gfx;

    switch (entity->state)
    {
        case OBJ_STATE_INIT:
            gfx = ObjGfx_LoadResource((u8 *)sDebugTestMenuGfx, 0);
            ObjPalette_LoadRange((u8 *)sJuliusEntityPalette, 0, 1, 0xA);
            Sprite_Attach(entity, (void *)sJuliusSpriteSheet, gfx, 0xA);
            entity->drawFunc = Sprite_DrawEntity;
            entity->subState = 0;
            Anim_StartIndexed(entity, 0, 1, 1);
            entity->state += 1;
            /* fallthrough */
        case OBJ_STATE_ACTIVE:
            if (gEwramData->inputData.newInput & KEY_UP)
            {
                entity->subState -= 1;
            }
            if (gEwramData->inputData.newInput & KEY_DOWN)
            {
                entity->subState += 1;
            }

            if (entity->animScriptIndex != entity->subState)
            {
                Anim_StartIndexed(entity, entity->subState, 1, 1);
            }
            break;
    }

    Anim_Update(entity);
}

struct DebugSoundCategory {
    u8 *label;
    s16 minSoundId;
    s16 maxSoundId;
}; /* size = 0x8 */
const struct DebugSoundCategory sDebugSoundCategories[] = {
    [0] = {
        .label = "BGM",
        .minSoundId = 0,
        .maxSoundId = 0x24
    },
    [1] = {
        .label = "EFF1",
        .minSoundId = 0x64,
        .maxSoundId = 0x170
    },
    [2] = {
        .label = "VOICE",
        .minSoundId = 0x190,
        .maxSoundId = 0x1EE
    }
};

/**
 * @brief SDTEST entry: pick BGM/EFF1/VOICE with Up/Down, change the id within
 * the category range, A plays it and B stops audio.
 */
s32 DebugTestMenu_SoundTest(void)
{
    u8 pad[0x40];
    s32 i;
    const struct DebugSoundCategory *entries;
    s32 selected;

    switch (gEwramData->debugMenuWork.state)
    {
        case OBJ_STATE_INIT:
            gEwramData->debugMenuWork.state = OBJ_STATE_ACTIVE;
            for (i = 0; i < 3; i++)
            {
                (&gEwramData->debugMenuWork)->entryValues[i] = sDebugSoundCategories[i].minSoundId;
            }
            /* fallthrough */
        case OBJ_STATE_ACTIVE:
            DebugTestMenu_AdjustValue(0x80, 0x40, &(&gEwramData->debugMenuWork)->selection, 0, 2); // DOWN, UP
            selected = (&gEwramData->debugMenuWork)->selection;
            entries = sDebugSoundCategories;
            // RIGHT, LEFT, R, L
            DebugTestMenu_AdjustValueFast(0x10, 0x20, 0x100, 0x200,
                &(&gEwramData->debugMenuWork)->entryValues[(&gEwramData->debugMenuWork)->selection],
                entries[selected].minSoundId, entries[selected].maxSoundId);
            if (gEwramData->inputData.newInput & 1)
            {
                PlaySong((&gEwramData->debugMenuWork)->entryValues[(&gEwramData->debugMenuWork)->selection]);
            }
            if (gEwramData->inputData.newInput & 2)
            {
                PlaySong(AUDIO_STOP);
            }
            break;
    }
    return -1;
}

/**
 * @brief OBJTEST entry: create the viewer entity and update entities.
 */
s32 DebugTestMenu_ObjTest(void)
{
    u8 pad[0x40];
    struct EwramData_EntityData *child;

    switch (gEwramData->debugMenuWork.state)
    {
        case OBJ_STATE_INIT:
            child = EntityCreateInRange(ENTITY_SLOT_OBJECT_FIRST, ENTITY_SLOT_OBJECT_LAST, DebugTestMenuObjTestViewer_Update);
            if (child != NULL)
            {
                child->posX.part16.integer = 0x80;
                child->posY.part16.integer = 0x50;
            }
            gEwramData->debugMenuWork.state = OBJ_STATE_ACTIVE;
            /* fallthrough */
        case OBJ_STATE_ACTIVE:
            Entity_UpdateAll();
            break;
    }

    return -1;
}

/**
 * @brief Unreferenced empty function.
 */
void DebugTestMenu_UnusedStub(void)
{
    return;
}

/**
 * @brief Carry callback of the debug platform: when flagged, copy its x
 * fraction to the player and return its x velocity.
 */
s32 DebugPlatform_GetCarryVelocity(struct EwramData_EntityData *entity)
{
    if ((u8) entity->ext.debug.platformCarrying == 0)
        return 0;

    gEwramData->playerState.player->posX.part16.fraction = entity->posX.part16.fraction;
    entity->ext.debug.platformCarrying = 0;
    return entity->velX.whole;
}

/**
 * @brief Take player attack damage; at zero HP start the falling death state
 * 2. Show the damage number.
 */
void DebugTestEnemy_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit)
{
    s32 attackPower;

    attackPower = (s16) Player_CalculateAttackPower(hit[2]);
    Hit_ResolveDamageWide(entity, (struct EwramData_EntityData *)attacker, hit, attackPower);
    entity->hitFlashTimer = 8;

    entity->hp -= attackPower;
    if ((s16)entity->hp <= 0)
    {
        entity->timer = 0x3C;
        entity->state = DEBUG_TEST_ENEMY_STATE_DEATH;
        entity->velY.whole = -Q16(0.25);
        entity->accelY.whole = 0x1000;
        entity->palette = entity->basePalette;
        Anim_SelectScript(entity, 2, 1);
    }

    Entity_ShowDamage(entity, attackPower, 0);
}

/**
 * @brief While alive and the hit-flash timer runs, alternate palette 4 and
 * return 1.
 */
s32 DebugTestEnemy_UpdateHitFlash(struct EwramData_EntityData *entity)
{
    if ((s16)entity->hp > 0)
    {
        if (entity->hitFlashTimer != 0)
        {
            entity->hitFlashTimer -= 1;
            if (entity->hitFlashTimer & 1)
            {
                entity->palette = 4;
            }
            else
            {
                entity->palette = entity->basePalette;
            }
            return 1;
        }
    }
    return 0;
}

/**
 * @brief Debug test enemy (100 HP): circle with a knockback impulse, on death
 * fall with random effects and delete itself.
 */
void DebugTestEnemy_Update(struct EwramData_EntityData *entity)
{
    struct HitResult result;
    s32 gfx;

    if (DebugTestEnemy_UpdateHitFlash(entity) != 0)
    {
        Hit_CheckWithPlayer(&result, entity);
        return;
    }

    switch (entity->state)
    {
        case DEBUG_TEST_ENEMY_STATE_INIT:
            gfx = ObjGfx_LoadResource((u8 *)sValkyrieGfx, 0);
            entity->basePalette = (u8) ObjPalette_FindOrLoad((void *)sValkyriePalette);
            Sprite_Attach(entity, (void *)sValkyrieSpriteSheet, gfx, (u32) entity->basePalette);
            Anim_Start(entity, (struct AnimScript *)(*(s32 *)sDebugTestEnemyAnimScripts), 0, 1);
            entity->state = DEBUG_TEST_ENEMY_STATE_CIRCLE;
            entity->scrollWithBg = 1;

            Hit_Enable(entity, 9, &DebugTestEnemy_OnPlayerContact, DebugTestEnemy_OnHit);
            Hit_SetTimerOverride(3, 0xA);
            HitBox_SetBodyRaw(entity, HITBOX(-10, -32, 20, 32));
            HitBox_SetAttackRaw(entity, HITBOX(-10, -32, 20, 32));

            entity->drawFunc = Sprite_DrawEntity;
            entity->hp = 0x64;
            entity->spriteLayer = 0x12;
            break;

        case DEBUG_TEST_ENEMY_STATE_CIRCLE:
            entity->posX.whole += entity->velX.whole;
            entity->posY.whole += entity->velY.whole;
            entity->ext.debug.testEnemyAngle += 0x400;
            entity->velY.whole = Sin(entity->ext.debug.testEnemyAngle);
            entity->velX.whole = Cos(entity->ext.debug.testEnemyAngle);

            if (entity->accelX.whole > 0)
            {
                entity->velX.whole += entity->accelX.whole;
                entity->accelX.whole -= Q16(0.5);
                if (entity->accelX.whole < 0)
                {
                    entity->accelX.whole = 0;
                }
            }
            else if (entity->accelX.whole < 0)
            {
                entity->velX.whole += entity->accelX.whole;
                entity->accelX.whole += Q16(0.5);
                if (entity->accelX.whole > 0)
                {
                    entity->accelX.whole = 0;
                }
            }
            break;

        case DEBUG_TEST_ENEMY_STATE_DEATH:
            entity->velY.whole += entity->accelY.whole;
            entity->posY.whole += entity->velY.whole;
            if (!(entity->timer & 7))
            {
                Effect_SpawnRandom(entity->posX.whole, entity->posY.whole, 0x80000, 0x80000, entity->spriteLayer - 1);
            }

            entity->timer -= 1;
            if (entity->timer == 0)
            {
                entity->deleteRequested = 1;
            }
            break;
    }

    if (entity->state != DEBUG_TEST_ENEMY_STATE_DEATH)
    {
        Hit_CheckWithPlayer(&result, entity);
    }
    Player_TrackEntity(entity);
    Anim_Update(entity);
}

/**
 * @brief Knock the player away and apply contact damage.
 */
void DebugTestEnemy_OnPlayerContact(struct EwramData_EntityData *entity)
{
    struct PlayerContactDamage subroutine_arg0;
    s32 knockbackX;

    subroutine_arg0.attack = 10;
    subroutine_arg0.attributes = 2;
    subroutine_arg0.unused = 0;
    subroutine_arg0.sourceX = entity->posX.whole;
    subroutine_arg0.sourceY = entity->posY.whole;
    subroutine_arg0.reaction = 3;

    knockbackX = -0x68000;
    if (gEwramData->playerState.player->posX.whole > entity->posX.whole)
    {
        knockbackX = -knockbackX;
    }
    Player_SetVelocityWithBraking(knockbackX, -0x30000);
    Player_ApplyContactDamage(&subroutine_arg0);
}
