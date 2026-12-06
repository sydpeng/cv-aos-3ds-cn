/*
 * Graham (boss): scene and defeat scene, combat body, overlays, side parts, attackers, first form, spread / shot / spiral projectiles and breakup.
 */
#include "core.h"
#include "graham_entity.h"
#include "in_game.h"
#include "music.h"
#include "player_level.h"
#include "structs/ewram.h"
#include "graphics.h"
#include "sound.h"
#include "graham_projectile.h"
#include "gameplay.h"
#include "map_screen.h"
#include "map_flags.h"
#include "gba/dma.h"
#include "structs/main.h"
#include "structs/entity_render_flags.h"
#include <string.h>
#include "player_core.h"
#include "boss_defeat.h"
#include "effects.h"
#include "enemy_common.h"
#include "entity_common.h"
#include "math_anim.h"
#include "oam.h"
#include "obj_gfx.h"
#include "obj_palette.h"
#include "palette.h"
#include "shop_update.h"
#include "data/data_118B48.h"
#include "data/data_4F1444.h"
#include "entity_inline.h"
#include "hitbox.h"
#include "damage_numbers.h"
#include "red_soul_skills_shared.h"
#include "entity_hit.h"
#include "constants/room_entities.h"
#include "constants/songs.h"
#include "constants/hit_flags.h"
#include "constants/entity_states.h"


s32 Graham_CreateSceneObject(struct EwramData_EntityData *, s32);
struct EwramData_EntityData *Graham_CreateCombatBody(struct EwramData_EntityData *owner);
struct EwramData_EntityData *GrahamFirstForm_Create(struct EwramData_EntityData *owner);
void GrahamSceneProjectile_Update(struct EwramData_EntityData *);
void GrahamSceneProjectile_OnContact(struct EwramData_EntityData *entity);
void Graham_SpawnBreakupEffect(s32, s32);
void GrahamCombatBody_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit);
void GrahamCombatBody_Update(struct EwramData_EntityData *);
struct EwramData_EntityData *Graham_CreateBodyOverlay(struct EwramData_EntityData *);
s32 GrahamPart_UpdatePaletteSequence(struct EwramData_EntityData *, s32);
void GrahamBodyOverlay_Update(struct EwramData_EntityData *);
struct EwramData_EntityData *Graham_CreateSidePart(struct EwramData_EntityData *, s32);
struct EwramData_EntityData *Graham_CreateAttacker(struct EwramData_EntityData *);
void GrahamSidePart_Update(struct EwramData_EntityData *);
void GrahamAttacker_OnHit(struct EwramData_EntityData *, s32, u16 *);
void GrahamAttacker_Update(struct EwramData_EntityData *);
void GrahamAttacker_UpdateDeath(struct EwramData_EntityData *);
struct EwramData_EntityData *GrahamAttacker_CreateAttackEffect(struct EwramData_EntityData *);
void GrahamDeathSpark_Update(struct EwramData_EntityData *);
void GrahamAttackEffect_Update(struct EwramData_EntityData *);
void GrahamFirstForm_OnHit(struct EwramData_EntityData *, s32, u16 *);
void GrahamFirstForm_Update(struct EwramData_EntityData *);
void GrahamFirstForm_UpdateTransition(struct EwramData_EntityData *);
void GrahamFirstForm_UpdateAttacks(struct EwramData_EntityData *);
void GrahamFirstForm_UpdateAlternateAttack(struct EwramData_EntityData *);
s32 Graham_SpawnSpreadProjectiles(struct EwramData_EntityData *entity);
s32 Graham_CreateShotPair(struct EwramData_EntityData *owner, s32 low);
s32 Graham_SpawnSpiralProjectiles(struct EwramData_EntityData *owner, s32 reverse);
void GrahamTransitionPart_Update(struct EwramData_EntityData *);
s32 GrahamPart_TakeDamage(struct EwramData_EntityData *, s32, u16 *);
void GrahamSpreadProjectile_Update(struct EwramData_EntityData *);
void GrahamSpreadProjectile_DamagePlayerOnContact(struct EwramData_EntityData *entity);
void GrahamSpreadProjectile_OnHit(struct EwramData_EntityData *entity);
void GrahamShotPart_Update(struct EwramData_EntityData *);
void GrahamSpiralProjectile_Update(struct EwramData_EntityData *);
void Graham_UpdateAlreadyDefeated(struct EwramData_EntityData *);
void Graham_UpdateBestiaryPreview(struct EwramData_EntityData *);
void Graham_UpdateAlreadyDefeated(struct EwramData_EntityData *entity);
void Graham_UpdateBestiaryPreview(struct EwramData_EntityData *entity);
s32 GrahamPart_TakeDamage(struct EwramData_EntityData *entity, s32 attacker, u16 *hit);

/* States of Graham (entity->state). */
enum {
    GRAHAM_STATE_INTRO = 1,
    GRAHAM_STATE_ALREADY_DEFEATED = 2,
    GRAHAM_STATE_FIGHT = 3,
    GRAHAM_STATE_PREVIEW = 208,
    GRAHAM_STATE_DEFEAT = 240,
};

/* entity->subState of Graham_UpdateDefeatScene */
enum {
    GRAHAM_DEFEAT_DIALOGUE = 0,
    GRAHAM_DEFEAT_START_BREAKUP = 1,
    GRAHAM_DEFEAT_BREAKUP = 2,
    GRAHAM_DEFEAT_UNLOAD = 3,
    GRAHAM_DEFEAT_WAIT_SCENE = 4,
    GRAHAM_DEFEAT_END = 5,
    GRAHAM_DEFEAT_ESCAPE = 6,
};

/* States of GrahamSceneProjectile (entity->state). */
enum {
    GRAHAM_SCENE_PROJECTILE_STATE_ACTIVE = 0,
    GRAHAM_SCENE_PROJECTILE_STATE_EXPIRE = 1,
};

/* States of GrahamPart (entity->state). */
enum {
    GRAHAM_PART_STATE_APPEAR = 0,
    GRAHAM_PART_STATE_ACTIVE = 1,
    GRAHAM_PART_STATE_ATTACK = 2,
    GRAHAM_PART_STATE_PREVIEW = 208,
    GRAHAM_PART_STATE_DEFEAT = 224,
    GRAHAM_PART_STATE_DEATH = 240,
};

/* States of GrahamFirstForm (entity->state). */
enum {
    GRAHAM_FIRST_FORM_STATE_TELEPORT = 3,
    GRAHAM_FIRST_FORM_STATE_TRANSITION = 5,
    GRAHAM_FIRST_FORM_STATE_ATTACK = 6,
    GRAHAM_FIRST_FORM_STATE_PREVIEW = 208,
    GRAHAM_FIRST_FORM_STATE_SPIRAL_ATTACK = 224,
};

/* entity->subState of GrahamFirstForm_Update */
enum {
    GRAHAM_TELEPORT_START = 0,
    GRAHAM_TELEPORT_WAIT = 1,
    GRAHAM_TELEPORT_REAPPEAR = 2,
};

/* entity->subState of GrahamFirstForm_UpdateAttacks */
enum {
    GRAHAM_ATTACK_START = 0,
    GRAHAM_ATTACK_TURN = 1,
    GRAHAM_ATTACK_RAISE = 2,
    GRAHAM_ATTACK_CHOOSE = 3,
    GRAHAM_ATTACK_SPREAD = 4,
    GRAHAM_ATTACK_PAIRS = 5,
    GRAHAM_ATTACK_ALTERNATING_PAIRS = 6,
    GRAHAM_ATTACK_TURN_BETWEEN = 7,
    GRAHAM_ATTACK_RECOVER = 8,
};

/* entity->subState of GrahamFirstForm_UpdateTransition */
enum {
    GRAHAM_TRANSITION_SCENE = 0,
    GRAHAM_TRANSITION_LOAD_GRAPHICS = 1,
    GRAHAM_TRANSITION_TRANSFORM = 2,
    GRAHAM_TRANSITION_WAIT_PART = 3,
    GRAHAM_TRANSITION_DELETE = 4,
};

/* States of GrahamSpread (entity->state). */
enum {
    GRAHAM_SPREAD_STATE_INIT = 0,
    GRAHAM_SPREAD_STATE_FLY = 1,
    GRAHAM_SPREAD_STATE_REMOVE = 240,
};

/* States of GrahamShotPart (entity->state). */
enum {
    GRAHAM_SHOT_PART_STATE_INIT = 0,
    GRAHAM_SHOT_PART_STATE_DELAY = 1,
    GRAHAM_SHOT_PART_STATE_FLY = 2,
    GRAHAM_SHOT_PART_STATE_REMOVE = 240,
};

/* States of GrahamSpiral (entity->state). */
enum {
    GRAHAM_SPIRAL_STATE_INIT = 0,
    GRAHAM_SPIRAL_STATE_DELAY = 1,
    GRAHAM_SPIRAL_STATE_GROW = 2,
    GRAHAM_SPIRAL_STATE_SPIRAL = 3,
    GRAHAM_SPIRAL_STATE_SHRINK = 4,
    GRAHAM_SPIRAL_STATE_REMOVE = 240,
};

/* States of GrahamBreakup (entity->state). */
enum {
    GRAHAM_BREAKUP_STATE_INIT = 0,
    GRAHAM_BREAKUP_STATE_DELAY = 1,
    GRAHAM_BREAKUP_STATE_EMIT = 2,
    GRAHAM_BREAKUP_STATE_EMIT_2 = 3,
    GRAHAM_BREAKUP_STATE_RESTORE = 4,
};

/* Graham encounter setup, including character/event dependent scene paths. */
void EnemyGrahamCreate(struct EwramData_EntityData *entity)
{
    if (gEwramData->gameState.stateFlags & STATE_ENDING_SEQUENCE)
    {
        entity->deleteRequested = 1;
        return;
    }
    {
        struct BgLayerState *camera = &gEwramData->bgInfo[1];
        entity->posX.whole = 0x780000 - camera->xPos.whole;
        entity->posY.whole = 0x8F0000 - camera->yPos.whole;
    }
    if (entity->spawnParam0 == 1)
    {
        if (!gEwramData->gameState.bestiaryPreview && gEwramData->playerStatus.currentCharacter != 1)
        {
            entity->ext.graham.flags |= GRAHAM_FLAG_SCENE_OBJECTS;
            if (gEwramData->gameState.bossEventFlags & BOSS_DEFEATED_GRAHAM)
            {
                Graham_CreateSceneObject(entity, 5);
                entity->state = GRAHAM_STATE_ALREADY_DEFEATED;
                entity->stage = 0;
                entity->subState = 0;
                return;
            }
            Game_SetMenusEnabled(0);
            entity->state = GRAHAM_STATE_INTRO;
            entity->stage = 0;
            entity->subState = 0;
            return;
        }
    }
    if (!gEwramData->gameState.bestiaryPreview)
    {
        Game_SetMenusEnabled(1);
        Player_SetSelectedTarget(entity);
        gEwramData->gameState.stateFlags |= STATE_BOSS_FIGHT;
    }
    Enemy_ResetFromTemplate(entity);
    entity->spriteLayer = 20;
    if (gEwramData->gameState.bestiaryPreview)
    {
        entity->posX.part16.integer -= 56;
        entity->posY.part16.integer -= 64;
        Graham_CreateCombatBody(entity);
        entity->state = GRAHAM_STATE_PREVIEW;
        entity->stage = 0;
        entity->subState = 0;
        return;
    }
    if ((gEwramData->gameState.bossEventFlags & BOSS_DEFEATED_GRAHAM) && gEwramData->gameState.bossRushMode == 0)
    {
        EntityDelete(entity);
        return;
    }
    Music_SetCurrent(MUS_BATTLE_FOR_THE_THRONE);
    GrahamFirstForm_Create(entity);
    entity->state = GRAHAM_STATE_FIGHT;
    entity->stage = 0;
    entity->subState = 0;
}

/**
 * @brief Create the indexed scene object 0x20 when owner/global flags
 * allow it, store slot links and set its event bit. Return 1 on success
 * or 0 when gated or allocation fails.
 */
s32 Graham_CreateSceneObject(struct EwramData_EntityData *entity, s32 index)
{
    const struct RoomEntityRecord *info = &sGrahamSceneObjects[index];
    struct EwramData_EntityData *object;
    s32 facing;
    if (!(entity->ext.graham.flags & GRAHAM_FLAG_SCENE_OBJECTS))
        return 0;
    if (gEwramData->gameState.stateFlags & STATE_PLAYER_DEAD)
        return 0;
    object = EntityCreateInRange(ENTITY_SLOT_OBJECT_FIRST, ENTITY_SLOT_OBJECT_LAST, EntityUpdateNothing);
    if (!object)
        return 0;
    entity->ext.grahamScene.objectIndex = ENTITY_INDEX(object);
    ENTITY_PARENT_INDEX(object) = ENTITY_INDEX(entity);
    if (index == 0 || index == 5)
    {
        s32 x = info->x << 16;
        struct BgLayerState *bg = &gEwramData->bgInfo[1];
        object->posX.whole = x - bg->xPos.whole;
        object->posY.whole = (info->y << 16) - bg->yPos.whole;
    }
    else
    {
        object->posX.whole = entity->posX.whole;
        object->posY.whole = entity->posY.whole;
    }
    facing = 0;
    if (object->posX.whole < gEwramData->playerState.player->posX.whole)
        facing = 1;
    object->flipX = facing;
    object->scrollWithBg = 1;
    object->spawnParam0 = info->spawnParam0;
    object->spawnParam1 = info->spawnParam1;
    object->spawnIndex = index;
    object->enemyId = OBJECT_ID_EVENT_SCENE_CONTROLLER;
    object->drawFunc = Sprite_DrawEntity;
    object->updateFunc = EventSceneControllerUpdate;
    EventSceneControllerCreate(object);
    gEwramData->gameState.roomEntitySpawn.spawnedFlags[index >> 5] |= 1 << (index & 31);
    return 1;
}

/**
 * @brief Root intro state (1): gate menus, create the temporary scene helper,
 * pause player input and start scene entry 0, then reinitialize the encounter
 * on scene completion.
 */
void Graham_UpdateIntro(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *object = &gEwramData->entityData[(u8)entity->ext.grahamScene.objectIndex];
    struct EwramData_EntityData *helper = &gEwramData->entityData[entity->ext.grahamScene.helperIndex];
    Game_SetMenusEnabled(0);
    switch (entity->stage)
    {
    case 0:
    {
        struct BgLayerState *camera;
        helper = Entity_CreateFromObjectTable(4);
        entity->ext.grahamScene.helperIndex = ENTITY_INDEX(helper);
        helper->flipX = 1;
        camera = &gEwramData->bgInfo[1];
        helper->posX.part16.integer = 120 - camera->xPos.part16.integer;
        helper->posY.part16.integer = 191 - camera->yPos.part16.integer;
        entity->timer = 80;
        entity->stage++;
        break;
    }
    case 1:
        SetPlayerInput(2, 0);
        if (--entity->timer == 255)
            entity->stage++;
        break;
    case 2:
        if (!(gEwramData->gameState.stateFlags & STATE_DOOR_ACTIVE))
        {
            entity->hidden = 1;
            helper->deleteRequested = 1;
            Graham_CreateSceneObject(entity, 0);
            entity->stage++;
        }
        break;
    case 3:
        if (!object)
        {
            entity->spawnParam0 = 0;
            EnemyGrahamCreate(entity);
        }
        else if (object->state == 128)
        {
            entity->spawnParam0 = 0;
            gEwramData->gameState.stateFlags &= ~STATE_MUSIC_COMMAND_SENT;
            EnemyGrahamCreate(entity);
        }
        break;
    }
}

/**
 * @brief Root state (3): wait for flag 4, create the later combat body,
 * then watch its defeat flag. Drop root rewards and enter defeat
 * scene GRAHAM_STATE_DEFEAT when that linked body is defeated.
 */
void Graham_UpdatePhaseMonitor(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *child = &gEwramData->entityData[entity->ext.grahamScene.childIndex];
    s32 state = entity->subState;
    switch (state)
    {
    case 0:
        if (entity->ext.graham.flags & GRAHAM_FLAG_FIRST_FORM_DONE)
        {
            PlaySong(0x1DD);
            Graham_CreateCombatBody(entity);
            entity->subState = 1;
            entity->stage = state;
        }
        break;
    case 1:
        if (child->enemyId == entity->enemyId && child && (child->enemyFlags & ENEMY_FLAG_DEFEATED))
        {
            Enemy_DropRewards(entity);
            entity->state = GRAHAM_STATE_DEFEAT;
            entity->stage = 0;
            entity->subState = 0;
        }
        break;
    }
}

/**
 * @brief Create an animated scene projectile at pixel coordinates with
 * randomized initial angle, optional homing/contact callback and
 * mode-dependent lifetime. Return the entity or NULL.
 */
struct EwramData_EntityData *Graham_CreateSceneProjectile(s32 xInput, s32 yInput, s32 homing)
{
    u16 x = xInput;
    u16 y = yInput;
    struct EwramData_EntityData *effect = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, GrahamSceneProjectile_Update);
    if (effect)
    {
        s32 graphics;
        s32 targetX, targetY;
        u8 *kind;
        effect->spriteLayer = 3;
        graphics = ObjGfx_Find(sCommonObjectGfx);
        Sprite_Attach(effect, sCommonObjectSpriteSheet, graphics, 5);
        Anim_StartIndexed(effect, 6, 0, 1);
        Anim_Update(effect);
        effect->stage = 1;
        effect->drawFunc = Sprite_DrawEntity;
        if (homing)
        {
            Hit_Enable(effect, 11, GrahamSceneProjectile_OnContact, 0);
            effect->hit.flags |= HIT_NO_DAMAGE;
            HitBox_SetAttackRaw(effect, HITBOX(-6, -6, 12, 12));
        }
        else
        {
            effect->hit.flags |= HIT_NO_ATTACK;
            effect->hit.flags |= HIT_NO_DAMAGE;
        }
        {
            effect->posX.part16.integer = x;
            effect->posY.part16.integer = y;
            effect->scrollWithBg = 1;
            effect->group = 64;
            kind = &effect->ext.grahamShot.homing;
            *kind = homing;
            targetX = gEwramData->playerState.player->posX.whole;
            targetY = gEwramData->playerState.player->posY.whole;
            targetY -= ((RandomNumberGenerator() & 0x7F) << 12);
            targetY -= 0x80000;
            effect->ext.grahamShot.angle = Entity_AngleToPointWide(effect, targetX, targetY);
            effect->ext.grahamShot.angle = (effect->ext.grahamShot.angle + (RandomNumberGenerator() & 0xFFFF)) & 0xFFFF;
            effect->ext.grahamShot.turn = 0;
            effect->ext.grahamShot.speed = 0x30000;
            if (*kind)
                effect->timer = 200;
            else
                effect->timer = 16;
        }
    }
    return effect;
}

/**
 * @brief Ramp turn rate and speed, optionally steer toward the player,
 * move and check contact. Request deletion after the configured
 * lifetime and final eight-update countdown.
 */
void GrahamSceneProjectile_Update(struct EwramData_EntityData *entity)
{
    struct HitResult result;
    if (entity->state <= GRAHAM_SCENE_PROJECTILE_STATE_EXPIRE)
    {
        if (entity->ext.grahamShot.homing)
        {
            struct EwramData_EntityData *player = gEwramData->playerState.player;
            entity->ext.grahamShot.angle = Entity_StepAngleTowardPoint(entity, player->posX.whole, player->posY.whole - 0x100000,
                entity->ext.grahamShot.angle, entity->ext.grahamShot.turn);
        }
        entity->ext.grahamShot.turn += 42;
        if (entity->ext.grahamShot.turn > 0x4000)
            entity->ext.grahamShot.turn = 0x4000;
        entity->ext.grahamShot.speed += 0x1800;
        if (entity->ext.grahamShot.speed > 0x80000)
            entity->ext.grahamShot.speed = 0x80000;
        {
            s32 sine = Cos(entity->ext.grahamShot.angle);
            s32 speed = entity->ext.grahamShot.speed;
            entity->velX.whole = (sine >> 8) * (speed >> 8);
        }
        {
            s32 sine = Sin(entity->ext.grahamShot.angle);
            s32 speed = entity->ext.grahamShot.speed;
            entity->velY.whole = (sine >> 8) * (speed >> 8);
        }
        entity->posX.whole += entity->velX.whole;
        entity->posY.whole += entity->velY.whole;
    }
    Hit_CheckWithPlayer(&result, entity);
    switch (entity->state)
    {
    case GRAHAM_SCENE_PROJECTILE_STATE_ACTIVE:
        if (--entity->timer == 0)
        {
            entity->timer = 8;
            entity->state++;
        }
        break;
    case GRAHAM_SCENE_PROJECTILE_STATE_EXPIRE:
        if (--entity->timer == 0)
            entity->deleteRequested = 1;
        break;
    default:
        entity->timer++;
        break;
    }
    if (entity->stage)
        Anim_Update(entity);
}

/**
 * @brief Animate an effect following its owner pointer at fixed offsets.
 * Request deletion when the owner pointer is NULL or animation completes.
 */
void GrahamPlayerEffect_Update(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *owner = entity->ext.particleAttach.parent;
    if (!owner)
    {
        entity->deleteRequested = 1;
        return;
    }
    {
        switch (entity->state)
        {
        case OBJ_STATE_INIT:
        {
            s32 graphics;
            if ((RandomNumberGenerator() & 3) == 0)
                PlaySong(0x16D);
            graphics = ObjGfx_Find(sCommonObjectGfx);
            Sprite_Attach(entity, sCommonObjectSpriteSheet, graphics, entity->palette);
            Anim_StartIndexed(entity, (u8)entity->ext.particleAttach.anim, 0, 0);
            entity->drawFunc = Sprite_DrawEntity;
            entity->scrollWithBg = 1;
            entity->state++;
        }
        case OBJ_STATE_ACTIVE:
            entity->posX.whole = owner->posX.whole + entity->accelX.whole;
            entity->posY.whole = owner->posY.whole + entity->accelY.whole;
            break;
        }
        if (Anim_Update(entity) == 3)
            entity->deleteRequested = 1;
    }
}

/**
 * @brief Cycle through five table emitters, add randomized pixel offsets
 * and create one scene projectile. Select homing from the owner timer
 * modulo six; advance the emitter counter.
 */
void Graham_SpawnSceneProjectile(struct EwramData_EntityData *entity)
{
    struct GrahamSpawnTable positions = sGrahamSpawnTable;
    u16 counter = entity->ext.grahamEmitter.counter;
    u16 index = counter % 5;
    u16 x = positions.coordinate[index * 2];
    s32 *ys = &positions.coordinate[1];
    u16 y;
    ys += index * 2;
    y = *ys;
    entity->ext.grahamEmitter.counter = counter + 1;
    if ((u8)(entity->timer % 6) == 0)
    {
        s32 random = RandomNumberGenerator();
        s32 finalX = x + 16;
        s32 finalY;
        finalX -= (random & 31);
        finalX = (u32)finalX << 16;
        finalX >>= 16;
        random = RandomNumberGenerator();
        finalY = y + 16;
        finalY -= (random & 31);
        finalY = (u32)finalY << 16;
        finalY >>= 16;
        Graham_CreateSceneProjectile(finalX, finalY, 1);
    }
    else
    {
        s32 random = RandomNumberGenerator();
        s32 finalX = x + 16;
        s32 finalY;
        finalX -= (random & 31);
        finalX = (u32)finalX << 16;
        finalX >>= 16;
        random = RandomNumberGenerator();
        finalY = y + 16;
        finalY -= (random & 31);
        finalY = (u32)finalY << 16;
        finalY >>= 16;
        Graham_CreateSceneProjectile(finalX, finalY, 0);
    }
}

/**
 * @brief Root defeat state (0xF0): coordinate dialogue objects, palette/
 * graphics cleanup, timed effects and character-dependent exit events.
 * Gate menus and player input through the existing scene progression.
 */
void Graham_UpdateDefeatScene(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *object = &gEwramData->entityData[(u8)entity->ext.grahamScene.objectIndex];
    if (gEwramData->gameState.stateFlags & STATE_PLAYER_DEAD) return;
    switch (entity->subState)
    {
    case GRAHAM_DEFEAT_DIALOGUE:
    {
        s32 inner = entity->stage;
        switch (inner)
        {
        case 0:
            if (gEwramData->gameState.bossRushMode == 0)
            {
                gEwramData->gameState.stateFlags |= 0x20;
                DMA_FILL_32(3, inner, (u8 *)VRAM_BASE + 0x4000, 0x2000);
                gEwramData->gameState.stateFlags |= 0x10000;
                if ((entity->ext.graham.flags & GRAHAM_FLAG_SOUL_SET) ? Graham_CreateSceneObject(entity, 3) : Graham_CreateSceneObject(entity, 7))
                {
                    entity->stage++;
                    entity->ext.graham.flags |= GRAHAM_FLAG_DEFEAT_START;
                    break;
                }
            }
            entity->subState++;
            entity->stage = inner;
            entity->ext.graham.flags |= GRAHAM_FLAG_DEFEAT_START;
            break;
        case 1:
            if (object && (!object->updateFunc || object->enemyId != 32))
            {
                entity->subState++;
                entity->stage = 0;
            }
            break;
        }
        break;
    }
    case GRAHAM_DEFEAT_START_BREAKUP:
        entity->ext.graham.flags |= GRAHAM_FLAG_BREAKUP;
        entity->timer = 140;
        if (gEwramData->playerStatus.currentCharacter == 1)
            PlaySong(0x1DE);
        else
            PlaySong(0x1DB);
        entity->subState++;
        entity->stage = 0;
        break;
    case GRAHAM_DEFEAT_BREAKUP:
        if (entity->timer == 32)
            Graham_SpawnBreakupEffect(entity->posX.whole, entity->posY.whole - 0x80000);
        if (--entity->timer == 255)
        {
            entity->subState++;
            entity->stage = 0;
            entity->ext.graham.flags |= GRAHAM_FLAG_DEFEAT_DONE;
            gEwramData->gameState.stateFlags &= ~STATE_BOSS_FIGHT;
        }
        break;
    case GRAHAM_DEFEAT_UNLOAD:
        if (entity->stage == 0)
        {
            s32 i = 0;
            u8 *graphics = sGrahamGfx2;
            for (; i < 4; i++)
            {
                gEwramData->gameState.sharedObjPaletteSources[i] = 0;
                gEwramData->gameState.sharedObjPaletteVariants[i] = 0;
            }
            ObjGfx_Unload(ObjGfx_Find(graphics));
            ObjGfx_Unload(ObjGfx_Find(sGrahamGfx3));
            gEwramData->gameState.bossEventFlags |= BOSS_DEFEATED_GRAHAM;
            PlaySong(SONG_MUTE);
            entity->timer = 64;
            entity->stage++;
        }
        if (--entity->timer == 255)
        {
            entity->ext.graham.flags |= GRAHAM_FLAG_DEFEAT_DONE;
            gEwramData->gameState.stateFlags &= ~STATE_BOSS_FIGHT;
            if (gEwramData->gameState.bossRushMode == 0)
            {
                if (gEwramData->playerStatus.currentCharacter == 1)
                {
                    entity->subState = GRAHAM_DEFEAT_ESCAPE;
                    entity->stage = 0;
                }
                else if (entity->ext.graham.flags & GRAHAM_FLAG_SOUL_SET)
                {
                    if (Graham_CreateSceneObject(entity, 4))
                    {
                        struct EwramData_EntityData *projectile = Graham_CreateSceneProjectile((s16)entity->posX.part16.integer,
                            (s16)(entity->posY.part16.integer - 16), 1);
                        entity->ext.grahamScene.defeatProjectileIndex = ENTITY_INDEX(projectile);
                        gEwramData->gameState.stateFlags &= ~STATE_ENDING_SEQUENCE;
                        entity->subState++;
                        entity->stage = 0;
                    }
                    else
                    {
                        entity->subState += 2;
                        entity->stage = 0;
                    }
                }
                else if (Graham_CreateSceneObject(entity, 1))
                {
                    entity->subState++;
                    entity->stage = 0;
                    Sound_PlayTracked(0x16C);
                }
                else
                {
                    entity->subState += 2;
                    entity->stage = 0;
                }
            }
            else
            {
                entity->subState += 2;
                entity->stage = 0;
            }
        }
        break;
    case GRAHAM_DEFEAT_WAIT_SCENE:
        if (object)
        {
            if (entity->ext.graham.flags & GRAHAM_FLAG_SOUL_SET)
            {
                struct EwramData_EntityData *projectile = &gEwramData->entityData[(u16)entity->ext.grahamScene.defeatProjectileIndex];
                if (!projectile->updateFunc && object->subState == 3)
                    object->timer = (u32)projectile->updateFunc;
                if ((u8)(entity->timer % 3) == 0)
                {
                    if (object->subState <= 6 || (object->subState == 7 && object->stage <= 1))
                    {
                        if (object->subState == 7 && object->stage == 1)
                            entity->timer = 7;
                        else if (object->subState <= 4)
                            entity->timer = 7;
                        Graham_SpawnSceneProjectile(entity);
                    }
                }
                entity->timer++;
            }
            if (object->state == 128)
            {
                u16 flag = entity->ext.graham.flags & GRAHAM_FLAG_SOUL_SET;
                if (flag)
                {
                    entity->subState++;
                    entity->stage = 0;
                }
                else
                {
                    entity->subState += 2;
                    entity->stage = flag;
                }
            }
        }
        break;
    case GRAHAM_DEFEAT_END:
        if (entity->stage == 0)
        {
            Player_SetSelectedTarget(0);
            gEwramData->gameState.stateFlags &= ~STATE_BOSS_FIGHT;
            entity->stage++;
        }
        Game_SetMenusEnabled(1);
        break;
    case GRAHAM_DEFEAT_ESCAPE:
    {
        s32 inner;
        s32 jitterX, jitterY;
        SetPlayerInput(1, 0);
        inner = entity->stage;
        if (inner == 0)
        {
            Sound_StopTracked(0x16C);
            Sound_PlayTracked(0x105);
            entity->timer = inner;
            BgPalette_StartColorFade(31, 31, 31, 0x10000, inner, 255);
            ObjPalette_StartColorFade(31, 31, 31, 0x10000, inner, 255);
            entity->stage++;
        }
        else if (inner == 1)
        {
            if (entity->timer == 100)
                PlaySong(MUSIC_PLAYER_MUTE(1));
            if (!BgPalette_GetPendingFades())
                entity->stage++;
        }
        else if (inner == 2)
        {
            if (gEwramData->playerStatus.currentCharacter == 0)
                gEwramData->gameState.stateFlags |= STATE_ENDING_GRAHAM;
            else
                gEwramData->gameState.stateFlags |= STATE_ENDING_JULIUS;
            gEwramData->startPauseEnabled = 0;
            gEwramData->gameState.stateFlags |= STATE_ROOM_JUMP_NO_PAUSE;
            RoomJump_SetDestination(&sEndingRoomDefinition, 0, 0, 0, 0);
            RoomJump_Begin(&gEwramData->gameState);
            Player_SetSelectedTarget(0);
            gEwramData->gameState.stateFlags &= ~STATE_BOSS_FIGHT;
            gDisplayRegisters.bldCnt = 0;
            entity->stage++;
        }
        jitterX = (s8)(RandomNumberGenerator() % 3);
        jitterY = (s8)(RandomNumberGenerator() % 3);
        ScreenShake_RequestOffset(2, jitterX, jitterY);
        break;
    }
    }
    if (gEwramData->gameState.bossRushMode == 0)
    {
        if (!(entity->ext.graham.flags & GRAHAM_FLAG_SOUL_SET) && entity->subState > GRAHAM_DEFEAT_UNLOAD)
        {
            u32 timer = entity->timer;
            if ((u8)(timer % 3) == 0)
            {
                entity->timer = 7;
                Graham_SpawnSceneProjectile(entity);
                entity->timer = timer;
            }
            entity->timer++;
        }
        if ((entity->subState == GRAHAM_DEFEAT_BREAKUP || entity->subState == GRAHAM_DEFEAT_UNLOAD) && gEwramData->gameState.bossRushMode == 0)
        {
            s32 input = 0;
            s32 x = 170;
            if ((s8)Player_GetZoneAroundX(x, 60, 30) == 1)
            {
                s32 playerX = (s16)gEwramData->playerState.player->posX.part16.integer;
                input = x < playerX ? 32 : 16;
            }
            if (input == 0)
                gEwramData->playerState.player->flipX = 1;
            SetPlayerInput(1, input);
        }
    }
    if (entity->subState != GRAHAM_DEFEAT_END)
        Game_SetMenusEnabled(0);
    else
        Game_SetMenusEnabled(1);
}

/**
 * @brief Create the later linked combat body, set combat fields and root slot
 * link, then create its subordinate parts.
 *
 * The special 0xD0 path, as in the original, does not define a return value.
 */
struct EwramData_EntityData *Graham_CreateCombatBody(struct EwramData_EntityData *owner)
{
    u8 *gfx2 = sGrahamPalette2;
    u8 *gfx3 = sGrahamSpriteSheet2;
    u8 *gfx1 = sGrahamGfx2;
    struct EwramData_EntityData *e = Entity_CreateObject(GrahamCombatBody_Update);
    if (e == NULL) return NULL;
    if (!Entity_LoadGraphics(e, gfx1, gfx2, 0, gfx3))
    {
        EntityDelete(e);
        return NULL;
    }
    ENTITY_PARENT_INDEX(e) = ENTITY_INDEX(owner);
    e->spriteLayer = owner->spriteLayer;
    e->flipX = owner->flipX;
    e->posX.whole = owner->posX.whole;
    e->posY.whole = owner->posY.whole;
    e->scrollWithBg = 1;
    e->enemyId = owner->enemyId;
    e->hp = 2000;
    e->mp = owner->mp;
    e->attack = owner->attack;
    e->defense = 110;
    e->enemyFlags |= ENEMY_FLAG_TARGET_PLAYER;
    owner->ext.grahamScene.childIndex = ENTITY_INDEX(e);
    Anim_StartIndexed(e, 1, 0, 1);
    Anim_Update(e);
    Graham_CreateBodyOverlay(e);

    if (gEwramData->gameState.bestiaryPreview)
    {
        e->state = GRAHAM_PART_STATE_PREVIEW;
        e->stage = 0;
        e->subState = 0;
    }
    else
    {
        Entity_EnableBoxes(e, NULL, GrahamCombatBody_OnHit);
        e->hit.flags |= HIT_NO_ATTACK;
        return e;
    }
}

/**
 * @brief Mirror root identity/event flags, run the palette entry sequence
 * and animate/check contact while active. On root defeat flags enter
 * the fade state or request deletion. Bestiary only animates.
 */
void GrahamCombatBody_Update(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *owner = &gEwramData->entityData[ENTITY_PARENT_INDEX(entity)];
    if (entity->state == GRAHAM_PART_STATE_PREVIEW)
    {
        Anim_Update(entity);
        return;
    }
    if (owner)
    {
        if (owner->enemyId != entity->enemyId)
            entity->deleteRequested = 1;
        entity->ext.graham.flags = owner->ext.graham.flags;
        if (entity->ext.graham.flags & GRAHAM_FLAG_DEFEAT_DONE)
            entity->deleteRequested = 1;
        if (entity->deleteRequested)
            return;
    }
    {
        s32 state = entity->state;
        switch (state)
        {
        case GRAHAM_PART_STATE_APPEAR:
            if (GrahamPart_UpdatePaletteSequence(entity, 1))
            {
                entity->state = GRAHAM_PART_STATE_ACTIVE;
                entity->stage = state;
                entity->subState = state;
            }
            break;
        case GRAHAM_PART_STATE_ACTIVE:
            if (entity->ext.graham.flags & GRAHAM_FLAG_DEFEAT_START)
            {
                entity->state = GRAHAM_PART_STATE_DEFEAT;
                entity->stage = 0;
                entity->subState = 0;
            }
            Anim_Update(entity);
            Enemy_CheckHitPlayer(entity);
            break;
        case GRAHAM_PART_STATE_DEFEAT:
            if (entity->ext.graham.flags & GRAHAM_FLAG_BREAKUP)
                entity->objMode = 1;
            break;
        }
    }
}

/**
 * @brief Create the body overlay with shared combat fields, create two side
 * parts and the linked attacker, and store side pointers.
 *
 * The special 0xD0 path, as in the original, does not define a return value.
 */
struct EwramData_EntityData *Graham_CreateBodyOverlay(struct EwramData_EntityData *owner)
{
    u8 *gfx2 = sGrahamPalette2;
    u8 *gfx3 = sGrahamSpriteSheet2;
    u8 *gfx1 = sGrahamGfx2;
    struct EwramData_EntityData *e = Entity_CreateObject(GrahamBodyOverlay_Update);
    if (e == NULL) return NULL;
    if (!Entity_LoadGraphics(e, gfx1, gfx2, 0, gfx3))
    {
        EntityDelete(e);
        return NULL;
    }
    ENTITY_PARENT_INDEX(e) = ENTITY_INDEX(owner);
    e->spriteLayer = owner->spriteLayer + 1;
    e->flipX = owner->flipX;
    e->posX.whole = owner->posX.whole;
    e->posY.whole = owner->posY.whole;
    e->scrollWithBg = 1;
    e->hp = owner->hp;
    e->mp = owner->mp;
    e->attack = owner->attack;
    e->defense = owner->defense;
    e->enemyFlags |= ENEMY_FLAG_NAME_SHOWN;
    e->enemyFlags |= ENEMY_FLAG_TARGET_PLAYER;
    e->enemyId = owner->enemyId;
    Anim_StartIndexed(e, 0, 0, 1);
    Anim_Update(e);
    e->ext.graham.sidePart0 = (s32)Graham_CreateSidePart(e, 0);
    GRAHAM_SIDE_PART_1(e) = (s32)Graham_CreateSidePart(e, 1);
    Graham_CreateAttacker(e);

    if (gEwramData->gameState.bestiaryPreview)
    {
        e->state = GRAHAM_PART_STATE_PREVIEW;
        e->stage = 0;
        e->subState = 0;
    }
    else
    {

        return e;
    }
}

/* Linked part mirrors its parent, fades, and coordinates the two limb sounds. */
/* The original reads the adjacent mode/substate bytes as one halfword. */
#define STATE_WORD(e) (*(u16 *)&(e)->state)
/**
 * @brief Mirror body flags, run its palette sequence and coordinate
 * sounds from both side parts using combined state/substate reads.
 * Enter the fade state when owner defeat flags are set.
 */
void GrahamBodyOverlay_Update(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *owner = &gEwramData->entityData[ENTITY_PARENT_INDEX(entity)];
    u32 mode = entity->state;
    if (mode == 0xD0)
    {
        Anim_Update(entity);
        return;
    }
    if (owner)
    {
        if (owner->enemyId != entity->enemyId)
        {
            entity->deleteRequested = 1;
            return;
        }
        entity->ext.graham.flags = owner->ext.graham.flags;
        if ((entity->ext.graham.flags & GRAHAM_FLAG_DEFEAT_START) && mode <= 0xDF)
        {
            entity->enemyFlags |= ENEMY_FLAG_DEFEATED;
            entity->state = GRAHAM_PART_STATE_DEFEAT;
            entity->stage = 0;
            entity->subState = 0;
        }
    }
    {
        s32 state = entity->state;
        switch (state)
        {
        case GRAHAM_PART_STATE_APPEAR:
            if (GrahamPart_UpdatePaletteSequence(entity, 0))
            {
                entity->state = GRAHAM_PART_STATE_ACTIVE;
                entity->stage = state;
                entity->subState = state;
            }
            break;
        case GRAHAM_PART_STATE_ACTIVE:
            if (entity->ext.graham.flags & GRAHAM_FLAG_DEFEAT_START)
            {
                entity->state = GRAHAM_PART_STATE_DEFEAT;
                entity->stage = 0;
                entity->subState = 0;
            }
            else
                Anim_Update(entity);
            break;
        case GRAHAM_PART_STATE_DEFEAT:
            if (entity->ext.graham.flags & GRAHAM_FLAG_BREAKUP)
                entity->objMode = 1;
            return;
        }
    }
    {
        struct EwramData_EntityData *first = (void *)entity->ext.graham.sidePart0;
        struct EwramData_EntityData *second;
        if (first->stage == 8)
        {
            if (first->state == GRAHAM_PART_STATE_ATTACK && first->subState == 1)
            {
                second = (void *)GRAHAM_SIDE_PART_1(entity);
                if (second->stage == 8 && second->state == GRAHAM_PART_STATE_ATTACK && second->subState == 1)
                    PlaySong(0x10E);
                else
                    PlaySong(0x10F);
                return;
            }
        }
        second = (void *)GRAHAM_SIDE_PART_1(entity);
        if (second->stage == 8 && second->state == GRAHAM_PART_STATE_ATTACK && second->subState == 1)
            PlaySong(0x10F);
    }
}

/**
 * @brief Create a side-selected linked part with graphics and contact boxes.
 *
 * The original defines its return value only on allocation failure and the
 * ordinary success path. Graphics failure and the special 0xD0 mode leave the
 * return value unspecified.
 */
struct EwramData_EntityData *Graham_CreateSidePart(struct EwramData_EntityData *owner, s32 side)
{
    u8 *gfx2 = sGrahamPalette2;
    u8 *gfx3 = sGrahamSideSpriteSheet;
    u8 *gfx1 = sGrahamGfx3;
    struct EwramData_EntityData *e = Entity_CreateObject(GrahamSidePart_Update);
    if (e == NULL)
        return NULL;
    if (!Entity_LoadGraphics(e, gfx1, gfx2, 0, gfx3))
    {
        EntityDelete(e);
        return 0;
    }
    ENTITY_PARENT_INDEX(e) = ENTITY_INDEX(owner);
    e->spriteLayer = owner->spriteLayer - 3;
    e->flipX = side;
    e->posX.whole = owner->posX.whole;
    e->posY.whole = owner->posY.whole;
    e->scrollWithBg = 1;
    e->enemyFlags |= ENEMY_FLAG_TARGET_PLAYER;
    e->attack = owner->attack;
    e->enemyId = owner->enemyId;
    e->ext.grahamPart.side = side;
    Anim_StartIndexed(e, 0, 0, 1);
    Anim_Update(e);
    if (gEwramData->gameState.bestiaryPreview)
    {
        e->state = GRAHAM_PART_STATE_PREVIEW;
        e->stage = 0;
        e->subState = 0;
    }
    else
    {
        Entity_EnableBoxes(e, Enemy_OnContact, 0);
        e->hit.flags |= HIT_NO_DAMAGE;
        return e;
    }
}

/**
 * @brief Mirror owner flags and run palette entry, table-timed waits and a
 * 16-step vertical motion pattern with effects and contact checks.
 */
void GrahamSidePart_Update(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *owner = &gEwramData->entityData[ENTITY_PARENT_INDEX(entity)];
    struct Wait16 rise = sGrahamSidePartRiseWait;
    s32 m = 0x10;
    struct Wait8 waitA = sGrahamSidePartWaitA;
    struct Wait8 waitB = sGrahamSidePartWaitB;
    u32 mode = entity->state;
    s32 x, y, dx, r;

    if (mode == 0xD0)
    {
        Anim_Update(entity);
        return;
    }
    if (owner)
    {
        if (owner->enemyId != entity->enemyId)
        {
            entity->deleteRequested = 1;
            return;
        }
        entity->ext.graham.flags = owner->ext.graham.flags;
        if ((entity->ext.graham.flags & GRAHAM_FLAG_DEFEAT_START) && mode <= 0xDF)
        {
            entity->state = GRAHAM_PART_STATE_DEFEAT;
            entity->stage = 0;
            entity->subState = 0;
        }
    }
    {
        s32 state = entity->state;
        switch (state)
        {
        case GRAHAM_PART_STATE_APPEAR:
            if (GrahamPart_UpdatePaletteSequence(entity, 1))
            {
                entity->state = GRAHAM_PART_STATE_ACTIVE;
                entity->stage = state;
                entity->subState = state;
            }
            break;
        case GRAHAM_PART_STATE_ACTIVE:
            switch (entity->subState)
            {
            case 0:
                if (entity->stage == 0)
                {
                    if (entity->animScriptIndex)
                        Anim_StartIndexed(entity, 0, 0, 1);
                    entity->timer = 0x80;
                    entity->stage++;
                }
                if (--entity->timer == 0xFF)
                {
                    entity->subState++;
                    entity->stage = 0;
                }
                break;
            case 1:
            {
                if (entity->ext.grahamPart.side)
                    entity->timer = waitA.t[entity->ext.grahamPart.step];
                else
                    entity->timer = waitB.t[entity->ext.grahamPart.step];
                if (++entity->ext.grahamPart.step != 1 && entity->ext.grahamPart.step > 7)
                {
                    entity->ext.grahamPart.step = 0;
                    entity->ext.grahamPart.side = 1 - entity->ext.grahamPart.side;
                }
                entity->subState++;
                entity->stage = 0;
            }
            case 2:
                if (--entity->timer == 0xFF)
                {
                    entity->subState++;
                    entity->stage = 0;
                }
                break;
            case 3:
            {
                u16 busy = *(u16 *)&owner->animStep;
                if (busy == 0 && owner)
                {
                    entity->state = GRAHAM_PART_STATE_ATTACK;
                    entity->stage = busy;
                    entity->subState = busy;
                    if (entity->animScriptIndex != 1)
                        Anim_StartIndexed(entity, 1, 0, 0);
                }
                break;
            }
            }
            break;
        case GRAHAM_PART_STATE_ATTACK:
            switch (entity->subState)
            {
            case 0:
                entity->velY.whole = Q16(1);
                entity->stage = 0;
                entity->subState++;
                entity->ext.grahamPart.flash = 16;
            case 1:
                entity->timer = rise.t[entity->stage] - 1;
                entity->subState++;
            case 2:
                if (entity->ext.grahamPart.flash)
                {
                    if ((s16)(entity->ext.grahamPart.flash % 3) == 0)
                    {
                        dx = -0x380000;
                        if (!entity->flipX)
                            dx = -dx;
                        r = RandomNumberGenerator();
                        x = entity->posX.whole + dx;
                        x -= 0x40000;
                        x += r & 0x7FFFF;
                        r = RandomNumberGenerator();
                        y = entity->posY.whole;
                        y -= 0x40000;
                        y += r & 0x7FFFF;
                        Effect_CreateFromTable(x, y, 0, -0x2000, 4, 9);
                    }
                    entity->ext.grahamPart.flash--;
                }
                if (--entity->timer == 0xFF)
                {
                    entity->posY.whole += entity->velY.whole;
                    if ((u8)++entity->stage == m)
                    {
                        entity->ext.grahamPart.flash = 0;
                        if (entity->animScriptIndex)
                            Anim_StartIndexed(entity, 0, 0, 1);
                        entity->state = GRAHAM_PART_STATE_ACTIVE;
                        entity->stage = 0;
                        entity->subState = 1;
                    }
                    else
                    {
                        if ((entity->stage % 4) == 0)
                            entity->velY.whole = -entity->velY.whole;
                        entity->subState--;
                    }
                }
                break;
            }
            break;
        case GRAHAM_PART_STATE_DEFEAT:
            if (entity->ext.graham.flags & GRAHAM_FLAG_BREAKUP)
                entity->objMode = 1;
            return;
        }
    }
    if (entity->state)
    {
        Entity_AnimateWithBoxes(entity);
        Enemy_CheckHitPlayer(entity);
    }
}

/**
 * @brief Create the linked attacker with doubled owner HP and parameter 0x512,
 * shared identity and its own hit callback.
 *
 * The special 0xD0 path, as in the original, does not define a return value.
 */
struct EwramData_EntityData *Graham_CreateAttacker(struct EwramData_EntityData *owner)
{
    u8 *gfx2 = sGrahamPalette2;
    u8 *gfx3 = sGrahamSpriteSheet2;
    u8 *gfx1 = sGrahamGfx3;
    struct EwramData_EntityData *e = Entity_CreateObject(GrahamAttacker_Update);
    if (e == NULL) return NULL;
    if (!Entity_LoadGraphics(e, gfx1, gfx2, 0, gfx3))
    {
        EntityDelete(e);
        return NULL;
    }
    ENTITY_PARENT_INDEX(e) = ENTITY_INDEX(owner);
    e->spriteLayer = owner->spriteLayer - 2;
    e->flipX = owner->flipX;
    e->posX.whole = owner->posX.whole;
    e->posY.whole = owner->posY.whole;
    e->scrollWithBg = 1;
    e->enemyFlags |= ENEMY_FLAG_NAME_SHOWN;
    e->enemyFlags |= ENEMY_FLAG_TARGET_PLAYER;
    e->enemyId = owner->enemyId;
    e->hp = (s16)owner->hp * 2;
    e->mp = owner->mp * 2;
    e->attack = owner->attack;
    e->defense = owner->defense * 2 / 3;
    Anim_StartIndexed(e, 2, 0, 1);
    Anim_Update(e);

    if (gEwramData->gameState.bestiaryPreview)
    {
        e->state = GRAHAM_PART_STATE_PREVIEW;
        e->stage = 0;
        e->subState = 0;
    }
    else
    {
        Entity_EnableBoxes(e, NULL, GrahamAttacker_OnHit);
        e->hit.flags |= HIT_NO_ATTACK;
        return e;
    }
}

#define STATE(e, value) \
    { \
        (e)->state = value; \
        (e)->stage = 0; \
        (e)->subState = 0; \
    }

/**
 * @brief Wait, move toward target X and sequence an attack effect with
 * timed recovery. Dispatch its death routine at GRAHAM_PART_STATE_DEATH and mirror
 * owner defeat progression; bestiary only animates.
 */
void GrahamAttacker_Update(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *owner = &gEwramData->entityData[ENTITY_PARENT_INDEX(entity)];
    u32 mode = entity->state;
    if (mode == 0xD0)
    {
        Anim_Update(entity);
        return;
    }
    if (mode == 0xF0)
    {
        GrahamAttacker_UpdateDeath(entity);
        return;
    }
    if (owner != NULL)
    {
        if (owner->enemyId != entity->enemyId)
        {
            entity->deleteRequested = 1;
            return;
        }
        if ((owner->ext.graham.flags & GRAHAM_FLAG_DEFEAT_START) && mode <= 0xDF)
            STATE(entity, 0xE0);
    }
    {
        s32 state = entity->state;
        switch (state)
        {
        case GRAHAM_PART_STATE_APPEAR:
            if (entity->subState == 0)
            {
                entity->subState++;
                entity->timer = 0x40;
                entity->objMode = 1;
            }
            if (--entity->timer == 0xFF)
            {
                entity->objMode = 0;
                entity->state = GRAHAM_PART_STATE_ACTIVE;
                entity->stage = state;
                entity->subState = state;
            }
            break;
        case GRAHAM_PART_STATE_ACTIVE:
            if (entity->subState == 0)
            {
                s32 distance;
                Anim_StartIndexed(entity, 2, 0, 1);
                Entity_FaceTarget(entity);
                if (Entity_GetTargetOffsetX(entity) < 0)
                    distance = -Entity_GetTargetOffsetX(entity);
                else
                    distance = Entity_GetTargetOffsetX(entity);
                if (entity->flipX)
                {
                    entity->velX.whole = Q16(3);
                    entity->accelX.whole = 0;
                }
                else
                {
                    entity->velX.whole = -Q16(3);
                    entity->accelX.whole = 0;
                }
                entity->timer = distance / (entity->velX.whole < 0 ? -entity->velX.whole : entity->velX.whole);
                entity->subState++;
                entity->stage = 0;
            }
            if (--entity->timer == 0xFF)
                STATE(entity, 2)
            else
            {
                entity->posX.whole += entity->velX.whole;
                entity->posY.whole += entity->velY.whole;
                entity->velX.whole += entity->accelX.whole;
                entity->velY.whole += entity->accelY.whole;
            }
            break;
        case GRAHAM_PART_STATE_ATTACK:
            switch (entity->subState)
            {
            case 0:
                switch (entity->stage)
                {
                case 0:
                    if (entity->animScriptIndex != 5) Anim_StartIndexed(entity, 5, 0, 0);
                    entity->stage++;
                case 1:
                    if (entity->animDone)
                    {
                        PlaySong(0x111);
                        entity->subState++;
                        entity->stage = 0;
                    }
                    break;
                }
                break;
            case 1:
                switch (entity->stage)
                {
                case 0:
                    if (entity->animScriptIndex != 3) Anim_StartIndexed(entity, 3, 0, 1);
                    GrahamAttacker_CreateAttackEffect(entity);
                    entity->timer = 0x80;
                    entity->stage++;
                case 1:
                    if (entity->timer == 0x60) PlaySong(0x110);
                    if (--entity->timer == 0xFF) STATE(entity, 1);
                    break;
                }
                break;
            }
            break;
        case GRAHAM_PART_STATE_DEFEAT:
            STATE(entity, 0xF0);
            return;
        }
    }
    Entity_AnimateWithBoxes(entity);
    Enemy_CheckHitPlayer(entity);
}

static inline void SpawnSpark(struct EwramData_EntityData *entity, s32 dx, s32 dy, u8 pri)
{
    struct EwramData_EntityData *effect;
    s32 x, y, priority;
    x = (dx << 16) + entity->posX.whole;
    y = (dy << 16) + entity->posY.whole;
    y -= 0x460000;
    priority = pri - 1;

    effect = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, GrahamDeathSpark_Update);
    if (effect != NULL)
    {
        effect->posX.whole = x;
        effect->posY.whole = y;
        effect->flipX = RandomNumberGenerator() % 2;
        effect->spriteLayer = priority;
    }
}
static inline void SpawnSpark2(struct EwramData_EntityData *entity, s32 dx, s32 dy, u8 pri)
{
    struct EwramData_EntityData *effect;
    s32 x, y, priority;
    x = (dx << 16) + entity->posX.whole;
    y = (dy << 16) + entity->posY.whole;
    y -= 0x460000;
    priority = pri - 1;

    effect = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, GrahamDeathSpark_Update);
    if (effect != NULL)
    {
        effect->posX.whole = x;
        effect->posY.whole = y;
        effect->flipX = RandomNumberGenerator() % 2;
        effect->spriteLayer = priority;
    }
}

/**
 * @brief Remove the linked attack effect, wait for owner flags and emit 32
 * table-positioned sparks/particles followed by a final burst. Request
 * deletion.
 */
void GrahamAttacker_UpdateDeath(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *part = &gEwramData->entityData[entity->ext.grahamScene.childIndex];
    struct EwramData_EntityData *owner = &gEwramData->entityData[ENTITY_PARENT_INDEX(entity)];
    s16 positions[32][2];

    memcpy(positions, sGrahamAttackerPositions, sizeof(positions));
    switch (entity->subState)
    {
    case 0:
        Anim_StartIndexed(entity, 3, 0, 1);
        if (part->enemyId == entity->enemyId && part != NULL)
            part->deleteRequested = 1;
        entity->objMode = 1;
        entity->timer = 2;
        entity->subState++;
        entity->stage = 0;
    case 1:
        if (!(owner->enemyFlags & ENEMY_FLAG_DEFEATED) || owner == NULL || (owner->ext.graham.flags & GRAHAM_FLAG_BREAKUP))
        {
            entity->subState++;
            entity->stage = 0;
        }
        break;
    case 2:
    {
        if (--entity->timer == 0xFF)
        {
            PlaySong(SE_ENEMY_DEATH);
            SpawnSpark2(entity, positions[entity->stage][0], positions[entity->stage][1], entity->spriteLayer);
            Effect_SpawnRisingParticle(entity->posX.whole + (positions[entity->stage][0] << 16),
                entity->posY.whole + ((positions[entity->stage][1] - 0x46) << 16), entity->spriteLayer - 1, 0);
            if (++entity->stage == 0x20)
            {
                entity->subState++;
                entity->stage = 0;
            }
            else
                entity->timer = 2;
        }
    }
    break;
    case 3:
        if (entity->stage == 0)
        {
            entity->timer = 0x20;
            entity->stage++;
        }
        if (--entity->timer == 0xFF)
        {
            entity->subState++;
            entity->stage = 0;
        }
        break;
    case 4:
    {
        s32 i;
        for (i = 0; i < 32; i += 4)
        {
            PlaySong(0x77);
            SpawnSpark(entity, positions[i][0], positions[i][1], entity->spriteLayer);
        }
        entity->deleteRequested = 1;
    }
    break;
    }
}

/**
 * @brief Create an animated damaging effect linked to the attacker with five-
 * quarters owner damage. Return it or NULL after failure cleanup.
 */
struct EwramData_EntityData *GrahamAttacker_CreateAttackEffect(struct EwramData_EntityData *owner)
{
    u8 *palette = sGrahamPalette2;
    u8 *animation = sGrahamSpriteSheet2;
    u8 *graphics = sGrahamGfx3;
    struct EwramData_EntityData *part = Entity_CreateObject(GrahamAttackEffect_Update);
    if (part == NULL)
        return NULL;
    if (Entity_LoadGraphics(part, graphics, palette, 1, animation))
    {
        ENTITY_PARENT_INDEX(part) = ENTITY_INDEX(owner);
        part->spriteLayer = owner->spriteLayer - 1;
        part->flipX = owner->flipX;
        part->posX.whole = owner->posX.whole;
        part->posY.whole = owner->posY.whole;
        part->scrollWithBg = 1;
        owner->ext.grahamScene.childIndex = ENTITY_INDEX(part);
        {
            u8 v_ = part->enemyFlags;
            {
                register u32 z_ asm("r7");
                asm("" : "=r"(z_) : "0"(0));
            }
            part->enemyFlags = v_ | ENEMY_FLAG_NAME_SHOWN;
        } /* FAKEMATCH: dead "movs r7, #0" of the original (graphics = 0) */

        part->enemyFlags |= ENEMY_FLAG_TARGET_PLAYER;
        part->enemyId = owner->enemyId;
        {
            s32 m_ = owner->attack * 5;
            s32 s_ = m_ >> 2;
            asm("" ::"r"(m_));
            part->attack = s_;
        } /* FAKEMATCH: m_ outlives the shift, so the result gets its own reg */
        Anim_StartIndexed(part, 4, 0, 1);
        Anim_Update(part);
        Entity_EnableBoxes(part, Entity_OnPlayerContactDamage, 0);
        part->hit.flags |= HIT_NO_DAMAGE;
        return part;
    }
    else
    {
        EntityDelete(part);
        return NULL;
    }
}

/**
 * @brief Create the initial linked combat entity, copy root identity and
 * configure its HP, graphics and callbacks. Return the entity in the gameplay
 * branch or NULL on allocation/graphics failure.
 */
struct EwramData_EntityData *GrahamFirstForm_Create(struct EwramData_EntityData *owner)
{
    u8 *gfx2 = sGrahamPalette1;
    u8 *gfx3 = sGrahamSpriteSheet1;
    u8 *gfx1 = sGrahamGfx1;
    struct EwramData_EntityData *e = Entity_CreateObject(GrahamFirstForm_Update);
    if (e == NULL) return NULL;
    if (!Entity_LoadGraphics(e, gfx1, gfx2, 0, gfx3))
    {
        EntityDelete(e);
        return NULL;
    }
    ENTITY_PARENT_INDEX(e) = ENTITY_INDEX(owner);
    e->spriteLayer = owner->spriteLayer - 1;
    e->flipX = owner->flipX;
    e->posX.whole = owner->posX.whole;
    e->posY.whole = owner->posY.whole;
    e->scrollWithBg = 1;
    e->state = GRAHAM_FIRST_FORM_STATE_TELEPORT;
    e->stage = 0;
    e->subState = 0;
    e->enemyFlags |= ENEMY_FLAG_TARGET_PLAYER;
    e->hp = 1500;
    e->mp = owner->mp / 2;
    e->attack = 60;
    e->defense = 100;
    e->enemyId = owner->enemyId;
    e->spawnIndex = owner->spawnIndex;
    e->enemyFlags = owner->enemyFlags | ENEMY_FLAG_TARGET_PLAYER;
    Anim_StartIndexed(e, 0, 0, 1);
    Anim_Update(e);
    if (gEwramData->gameState.bestiaryPreview)
    {
        e->state = GRAHAM_FIRST_FORM_STATE_PREVIEW;
        e->stage = 0;
        e->subState = 0;
    }
    else
    {
        Entity_SnapToGround(e);
        Entity_EnableBoxes(e, Enemy_OnContact, GrahamFirstForm_OnHit);
        return e;
    }
}

/* Graham core: vanish/reappear palette sequence, reposition, then combat. */
#define SET_PALETTE(n) ObjPalette_LoadRange(sGrahamPalette1, n, 1, entity->palette)
/**
 * @brief Dispatch first-form teleport/reappearance GRAHAM_FIRST_FORM_STATE_TELEPORT, attacks in
 * GRAHAM_FIRST_FORM_STATE_ATTACK/0xE0 and transition GRAHAM_FIRST_FORM_STATE_TRANSITION. Apply palette events, target
 * facing, hit-box animation and contact checks; bestiary only animates.
 */
void GrahamFirstForm_Update(struct EwramData_EntityData *entity)
{
    if (entity->state == GRAHAM_FIRST_FORM_STATE_PREVIEW)
    {
        Anim_Update(entity);
        return;
    }
    if (entity->state == GRAHAM_FIRST_FORM_STATE_TRANSITION)
    {
        GrahamFirstForm_UpdateTransition(entity);
        return;
    }
    switch (entity->state)
    {
    case GRAHAM_FIRST_FORM_STATE_TELEPORT:
    {
        s32 state = entity->subState;
        switch (state)
        {
        case GRAHAM_TELEPORT_START:
            if (entity->animScriptIndex != 0)
                Anim_StartIndexed(entity, 0, 0, 1);
            if (entity->ext.graham.flags & GRAHAM_FLAG_FIRST_FORM_HIT)
            {
                entity->hp = 1500;
                entity->subState += 2;
                entity->stage = 0;
            }
            else
            {
                entity->timer = 16;
                entity->subState++;
                entity->stage = state;
            }
            break;
        case GRAHAM_TELEPORT_WAIT:
            if (--entity->timer == 255)
            {
                entity->subState++;
                entity->stage = 0;
            }
            break;
        case GRAHAM_TELEPORT_REAPPEAR:
            switch (entity->stage)
            {
            case 0:
                entity->posY.part16.integer -= 32;
                entity->stage++;
            case 1:
            {
                u8 *frame;
                if (entity->animScriptIndex != 6)
                    Anim_StartIndexed(entity, 6, 0, 0);
                frame = &entity->animStep;
                if (*frame == 2) SET_PALETTE(3);
                if (*frame == 3) SET_PALETTE(2);
                if (*frame == 4) SET_PALETTE(1);
                if (*frame == 21) SET_PALETTE(0);
                if (entity->animDone)
                {
                    Entity_FaceTarget(entity);
                    if (entity->ext.graham.flags & GRAHAM_FLAG_FIRST_FORM_HIT)
                    {
                        struct BgLayerState *camera = &gEwramData->bgInfo[1];
                        entity->posX.whole = 0x780000 - camera->xPos.whole;
                    }
                    else
                    {
                        u32 x = RandomNumberGenerator() % 160;
                        struct BgLayerState *camera;
                        x += 40;
                        camera = &gEwramData->bgInfo[1];
                        x -= camera->xPos.part16.integer;
                        entity->posX.part16.integer = x;
                    }
                    entity->stage++;
                    SET_PALETTE(1);
                }
                break;
            }
            case 2:
            {
                u8 *frame;
                if (entity->animScriptIndex != 5)
                    Anim_StartIndexed(entity, 5, 0, 0);
                frame = &entity->animStep;
                if (*frame <= 14)
                    Entity_FaceTarget(entity);
                if (*frame == 19) SET_PALETTE(2);
                if (*frame == 20) SET_PALETTE(3);
                if (*frame == 21) SET_PALETTE(0);
                if (entity->animDone)
                {
                    SET_PALETTE(0);
                    if (entity->animScriptIndex != 0)
                        Anim_StartIndexed(entity, 0, 0, 1);
                    entity->posY.part16.integer += 32;
                    entity->stage++;
                    entity->timer = state;
                }
                break;
            }
            case 3:
                if (--entity->timer == 255)
                {
                    u16 mask = entity->ext.graham.flags & state;
                    if (mask)
                    {
                        entity->state = GRAHAM_FIRST_FORM_STATE_SPIRAL_ATTACK;
                        entity->stage = 0;
                        entity->subState = 0;
                    }
                    else
                    {
                        entity->state = GRAHAM_FIRST_FORM_STATE_ATTACK;
                        entity->stage = mask;
                        entity->subState = mask;
                    }
                }
                break;
            }
            break;
        }
        break;
    }
    case GRAHAM_FIRST_FORM_STATE_ATTACK:
        GrahamFirstForm_UpdateAttacks(entity);
        break;
    case GRAHAM_FIRST_FORM_STATE_SPIRAL_ATTACK:
        GrahamFirstForm_UpdateAlternateAttack(entity);
        break;
    }
    Entity_AnimateWithBoxes(entity);
    Enemy_CheckHitPlayer(entity);
}

/**
 * @brief Attack state (6): turn toward the target, choose spread or paired
 * projectile volleys with timed recovery and optional mid-volley turns,
 * then return to teleport GRAHAM_FIRST_FORM_STATE_TELEPORT.
 */
void GrahamFirstForm_UpdateAttacks(struct EwramData_EntityData *entity)
{
    s32 remaining;
    switch (entity->subState)
    {
    case GRAHAM_ATTACK_START:
    {
        s32 facing = Entity_IsFacingTarget(entity);
        if (!facing)
        {
            entity->subState = GRAHAM_ATTACK_TURN;
            entity->stage = facing;
        }
        else
        {
            entity->subState = GRAHAM_ATTACK_RAISE;
            entity->stage = 0;
        }
        break;
    }
    case GRAHAM_ATTACK_TURN:
        if (entity->animScriptIndex != 7)
            Anim_StartIndexed(entity, 7, 0, 0);
        if (entity->animDone)
        {
            entity->flipX = 1 - entity->flipX;
            entity->subState = GRAHAM_ATTACK_RAISE;
            entity->stage = 0;
        }
        break;
    case GRAHAM_ATTACK_RAISE:
        if (entity->animScriptIndex != 2)
            Anim_StartIndexed(entity, 2, 0, 0);
        if (entity->animDone)
        {
            entity->subState = GRAHAM_ATTACK_CHOOSE;
            entity->stage = 0;
        }
        break;
    case GRAHAM_ATTACK_CHOOSE:
    {
        s32 random;
        if (entity->animScriptIndex != 1)
            Anim_StartIndexed(entity, 1, 0, 1);
        random = RandomNumberGenerator() & 1;
        if (!random)
        {
            entity->timer = 16;
            PlaySong(0x1D9);
            entity->subState = GRAHAM_ATTACK_SPREAD;
            entity->stage = random;
        }
        else
        {
            if (!(RandomNumberGenerator() % 3))
            {
                PlaySong(0x1D7);
                entity->timer = 0;
                entity->subState = GRAHAM_ATTACK_PAIRS;
                entity->stage = 4;
            }
            else
            {
                PlaySong(0x1D8);
                entity->timer = 0;
                entity->subState = GRAHAM_ATTACK_ALTERNATING_PAIRS;
                entity->stage = 2;
                if (!(RandomNumberGenerator() & 1))
                    entity->ext.grahamTurn.volleySide = 0;
                else
                    entity->ext.grahamTurn.volleySide = 1;
            }
        }
        break;
    }
    case GRAHAM_ATTACK_SPREAD:
        if (--entity->timer == 255)
        {
            PlaySong(0x7A);
            Graham_SpawnSpreadProjectiles(entity);
            entity->timer = 64;
            entity->subState = GRAHAM_ATTACK_RECOVER;
            entity->stage = 0;
        }
        break;
    case GRAHAM_ATTACK_PAIRS:
        if (--entity->timer == 255)
        {
            remaining = entity->stage;
            if (!remaining)
            {
                entity->subState = GRAHAM_ATTACK_RECOVER;
                entity->stage = remaining;
                entity->timer = 32;
                break;
            }
            Graham_CreateShotPair(entity, 0);
            entity->timer = 24;
            entity->stage--;
        }
        else if (entity->timer <= 7 && entity->stage && !Entity_IsFacingTarget(entity))
        {
            entity->ext.grahamTurn.resume = 5;
            entity->subState = GRAHAM_ATTACK_TURN_BETWEEN;
        }
        break;
    case GRAHAM_ATTACK_ALTERNATING_PAIRS:
        if (--entity->timer == 255)
        {
            remaining = entity->stage;
            if (!remaining)
            {
                entity->subState = GRAHAM_ATTACK_RECOVER;
                entity->stage = remaining;
                entity->timer = 32;
                break;
            }
            if (entity->ext.grahamTurn.volleySide)
            {
                if (remaining != 2)
                {
                    Graham_CreateShotPair(entity, 0);
                    entity->timer = 48;
                    entity->stage--;
                    break;
                }
                Graham_CreateShotPair(entity, 1);
            }
            else if (remaining != 2)
                Graham_CreateShotPair(entity, 1);
            else
                Graham_CreateShotPair(entity, 0);
            entity->timer = 48;
            entity->stage--;
        }
        else if (entity->timer <= 7 && entity->stage && !Entity_IsFacingTarget(entity))
        {
            entity->ext.grahamTurn.resume = 6;
            entity->subState = GRAHAM_ATTACK_TURN_BETWEEN;
        }
        break;
    case GRAHAM_ATTACK_TURN_BETWEEN:
        if (entity->animScriptIndex != 7)
            Anim_StartIndexed(entity, 7, 0, 1);
        if (entity->animDone)
        {
            if (entity->animScriptIndex != 1)
                Anim_StartIndexed(entity, 1, 0, 1);
            entity->flipX = 1 - entity->flipX;
            entity->subState = entity->ext.grahamTurn.resume;
        }
        break;
    case GRAHAM_ATTACK_RECOVER:
        if (--entity->timer == 255)
        {
            entity->state = GRAHAM_FIRST_FORM_STATE_TELEPORT;
            entity->stage = 0;
            entity->subState = 0;
        }
        break;
    }
}

/**
 * @brief Alternate attack state (0xE0): face the target and periodically
 * spawn the spiral pattern with alternating direction.
 */
void GrahamFirstForm_UpdateAlternateAttack(struct EwramData_EntityData *entity)
{
    s32 state = entity->subState;
    switch (state)
    {
    case 0:
        if (entity->animScriptIndex != 1)
            Anim_StartIndexed(entity, 1, 0, 1);
        entity->subState++;
        entity->stage = state;
        entity->timer = state;
        break;
    case 1:
        Entity_FaceTarget(entity);
        if (--entity->timer == 255)
        {
            if ((state &= entity->stage) && !(RandomNumberGenerator() & 3))
                PlaySong(0x1D9);
            else
                PlaySong(0x10C);
            Graham_SpawnSpiralProjectiles(entity, entity->stage & 1);
            entity->timer = 160;
            entity->stage++;
        }
        break;
    }
}

/**
 * @brief Create the animated transition part above the first form and store
 * both owner/child links.
 */
void GrahamFirstForm_CreateTransitionPart(struct EwramData_EntityData *entity)
{
    u8 *sprite = sGrahamPalette2;
    u8 *animation = sGrahamFirstFormSpriteSheet;
    u8 *graphics = sGrahamFirstFormGfx;
    struct EwramData_EntityData *effect = Entity_CreateObject(GrahamTransitionPart_Update);
    if (!Entity_LoadGraphics(effect, graphics, sprite, 5, animation))
    {
        EntityDelete(effect);
        return;
    }
    ENTITY_PARENT_INDEX(effect) = ENTITY_INDEX(entity);
    effect->spriteLayer = entity->spriteLayer - 1;
    effect->flipX = entity->flipX;
    effect->posX.whole = entity->posX.whole;
    effect->posY.whole = entity->posY.whole - 0x300000;
    effect->scrollWithBg = 1;
    effect->hidden = 1;
    entity->ext.grahamScene.childIndex = ENTITY_INDEX(effect);
    Anim_StartIndexed(effect, 1, 1, 0);
    Anim_Update(effect);
}

/**
 * @brief Transition state (5): coordinate scene objects, replace graphics
 * and animate the transformation with a linked part. Set root flag 4
 * when that part finishes, free graphics and wait for its removal.
 */
void GrahamFirstForm_UpdateTransition(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *part = &gEwramData->entityData[entity->ext.grahamScene.childIndex];
    struct EwramData_EntityData *owner = &gEwramData->entityData[ENTITY_PARENT_INDEX(entity)];
    struct EwramData_EntityData *object = &gEwramData->entityData[(u8)owner->ext.grahamScene.objectIndex];
    switch (entity->subState)
    {
    case GRAHAM_TRANSITION_SCENE:
        switch (entity->stage)
        {
        case 0:
            entity->timer = 0x20;
            entity->stage++;
        case 1:
            if (--entity->timer == 0xFF)
                entity->stage++;
            break;
        case 2:
        {
            s32 created;
            if (owner->ext.graham.flags & GRAHAM_FLAG_SOUL_SET)
                created = Graham_CreateSceneObject(owner, 2);
            else
                created = Graham_CreateSceneObject(owner, 6);
            if (created)
                entity->stage++;
            else
                entity->stage += 2;
        }
            if (entity->animScriptIndex != 0)
                Anim_StartIndexed(entity, 0, 0, 1);
            entity->timer = 0x40;
            break;
        case 3:
            if (object != NULL && (!object->updateFunc || object->enemyId != 0x20))
            {
                entity->subState = GRAHAM_TRANSITION_LOAD_GRAPHICS;
                entity->stage = 0;
            }
            break;
        case 4:
            if (--entity->timer == 0xFF)
            {
                entity->subState = GRAHAM_TRANSITION_LOAD_GRAPHICS;
                entity->stage = 0;
            }
            break;
        }
        break;
    case GRAHAM_TRANSITION_LOAD_GRAPHICS:
    {
        s32 i;
        s32 graphics;
        u8 *palette, *animation, *graphicsData;
        s8 slot;
        for (i = 0; i <= 3; i++)
        {
            gEwramData->gameState.sharedObjPaletteSources[i] = 0;
            gEwramData->gameState.sharedObjPaletteVariants[i] = 0;
        }
        Sprite_Free(entity, 1);
        graphicsData = sGrahamFirstFormGfx;
        palette = sGrahamPalette2;
        animation = sGrahamFirstFormSpriteSheet;
        graphics = ObjGfx_LoadResource(graphicsData, 1);
        if (graphics >= 0)
        {
            slot = ObjPalette_FindOrLoadVariant(palette, 6);
            if (slot >= 0)
            {
                entity->basePalette = slot;
                Sprite_Attach(entity, animation, graphics, entity->basePalette);
                entity->drawFunc = Sprite_DrawEntity;
            }
        }
        Anim_StartIndexed(entity, 0, 1, 0);
        Anim_Update(entity);
        entity->subState = GRAHAM_TRANSITION_TRANSFORM;
        entity->stage = 0;
        GrahamFirstForm_CreateTransitionPart(entity);
        entity->posY.part16.integer -= 0x1A;
        PlaySong(0x1DC);
    }
    break;
    case GRAHAM_TRANSITION_TRANSFORM:
        if (entity->animStep == 0x11)
            ObjPalette_LoadRange(sGrahamPalette2, 7, 1, entity->palette);
        if (entity->animStep == 0x19)
        {
            PlaySong(0xFE);
            ObjPalette_LoadRange(sGrahamPalette2, 8, 1, entity->palette);
        }
        if (entity->animStep == 0x21)
            ObjPalette_LoadRange(sGrahamPalette2, 5, 1, entity->palette);
        if (entity->animStep <= 0x17 && entity->animTimer == 0)
            entity->posY.part16.integer--;
        if (entity->animStep == 0x29)
            part->hidden = 0;
        if (entity->animDone)
        {
            entity->hidden = 1;
            entity->subState = GRAHAM_TRANSITION_WAIT_PART;
            entity->stage = 0;
        }
        break;
    case GRAHAM_TRANSITION_WAIT_PART:
        if (part->animDone)
        {
            owner->ext.graham.flags |= GRAHAM_FLAG_FIRST_FORM_DONE;
            entity->subState = GRAHAM_TRANSITION_DELETE;
            entity->stage = 0;
            Sprite_Free(entity, 1);
        }
        return;
    case GRAHAM_TRANSITION_DELETE:
        if (!part->updateFunc)
            entity->deleteRequested = 1;
        return;
    }
    if (!entity->hidden)
        Anim_Update(entity);
}

/* Hit callback with an equipped-souls check. */

#define SET_STATE(e, s) \
    { \
        (e)->state = (s); \
        (e)->stage = 0; \
        (e)->subState = 0; \
    }

/* 0 when exactly this red/blue/yellow soul set is equipped */
static inline s32 SoulsDiffer(u8 red, u8 blue, u8 yellow)
{
    struct PlayerStatus *equip = &gEwramData->playerStatus;
    s32 differ = 0;

    if (equip->equippedRedSoul != red)
        return 1;
    if (equip->equippedBlueSoul != blue)
        return 1;
    if (equip->equippedYellowSoul != yellow)
        differ = 1;
    return differ;
}

/**
 * @brief Apply linked-part damage. First HP exhaustion sets flag 2 and
 * restarts teleport; later exhaustion starts GRAHAM_FIRST_FORM_STATE_TRANSITION. On
 * that transition, equipment soul IDs 0x2C/2/7 set root flag 8.
 */
void GrahamFirstForm_OnHit(struct EwramData_EntityData *entity, s32 hit, u16 *data)
{
    struct EwramData_EntityData *owner = &gEwramData->entityData[(u8)ENTITY_PARENT_INDEX(entity)];

    if (GrahamPart_TakeDamage(entity, hit, data))
    {
        if (!(entity->ext.graham.flags & GRAHAM_FLAG_FIRST_FORM_HIT))
        {
            entity->ext.graham.flags |= GRAHAM_FLAG_FIRST_FORM_HIT;
            SET_STATE(entity, 3);
        }
        else
        {
            SET_STATE(entity, 5);
            if (!SoulsDiffer(0x2C, 2, 7))
                owner->ext.graham.flags |= GRAHAM_FLAG_SOUL_SET;
        }
    }
    PlaySong(0x1DA);
}

/**
 * @brief Create three damaging projectiles at the owner with indexed launch
 * slopes. Return success.
 */
s32 Graham_SpawnSpreadProjectiles(struct EwramData_EntityData *entity)
{
    /* graphics pointers are loaded before the loop in the original */
    u8 *gfx2 = sGrahamPalette1;
    u8 *gfx3 = sGrahamSpriteSheet1;
    u8 *gfx1 = sGrahamGfx1;
    struct EwramData_EntityData *parts[3];
    struct EwramData_EntityData **p;
    s32 ok = 1;
    s32 i;

    i = 0;
    p = parts;
    while (i < 3)
    {
        *p = Entity_CreateObject(GrahamSpreadProjectile_Update);
        if (*p == NULL)
        {
            ok = 0;
            break;
        }
        if (!Entity_LoadGraphics(*p, gfx1, gfx2, 4, gfx3))
        {
            ok = 0;
            goto fail;
        }
        ENTITY_PARENT_INDEX((*p)) = ENTITY_INDEX(entity);
        (*p)->spriteLayer = entity->spriteLayer - 1;
        (*p)->flipX = 1 - entity->flipX;
        (*p)->posX.whole = entity->posX.whole;
        (*p)->posY.whole = entity->posY.whole - 0x200000;
        (*p)->scrollWithBg = 1;
        (*p)->attack = 0x46;
        (*p)->ext.grahamSpread.index = i;
        Anim_StartIndexed(*p, 8, 0, 1);
        Anim_Update(*p);
        Entity_EnableBoxes(*p++, GrahamSpreadProjectile_DamagePlayerOnContact, GrahamSpreadProjectile_OnHit);
        i++;
    }
    if (!ok)
    {
    fail:
        for (p = parts, i = 2; i >= 0; p++, i--)
        {
            if (*p != NULL)
                EntityDelete(*p);
        }
    }
    return ok;
}

/**
 * @brief Launch along one of three slopes and check player contact.
 * On owner defeat, hit state or screen exit, spawn an effect and
 * request removal.
 */
void GrahamSpreadProjectile_Update(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *owner = &gEwramData->entityData[ENTITY_PARENT_INDEX(entity)];
    s32 state;
    if ((s16)owner->hp <= 0)
    {
        entity->hit.flags |= HIT_NO_ATTACK;
        entity->state = GRAHAM_SPREAD_STATE_REMOVE;
    }
    state = entity->state;
    switch (state)
    {
    case GRAHAM_SPREAD_STATE_INIT:
    {
        entity->velX.whole = Q16(1.5);
        if (entity->flipX)
            entity->velX.whole = -entity->velX.whole;
        switch ((u8)entity->ext.grahamSpread.index)
        {
        case 0: entity->velY.whole = -0x3800; break;
        case 1: entity->velY.whole = state; break;
        case 2: entity->velY.whole = 0x3800; break;
        }
        entity->state++;
        entity->stage = 0;
        entity->subState = 0;
    }
    case GRAHAM_SPREAD_STATE_FLY:
        entity->posX.whole += entity->velX.whole;
        entity->posY.whole += entity->velY.whole;
        entity->velX.whole += entity->accelX.whole;
        entity->velY.whole += entity->accelY.whole;
        if (EntityIsOutsideScreen(entity, 4))
        {
            entity->state = GRAHAM_SPREAD_STATE_REMOVE;
            entity->stage = 0;
            entity->subState = 0;
        }
        break;
    case GRAHAM_SPREAD_STATE_REMOVE:
        Effect_SpawnAt(entity->posX.whole, entity->posY.whole, entity->spriteLayer - 1);
        entity->deleteRequested = 1;
        return;
    }
    Anim_Update(entity);
    Enemy_CheckHitPlayer(entity);
}

/**
 * @brief Create a plain firing effect and delayed affine shot at the selected
 * height. Return success.
 */
s32 Graham_CreateShotPair(struct EwramData_EntityData *owner, s32 low)
{
    u8 *graphics = sGrahamGfx1;
    u8 *pal = sGrahamSpriteSheet1;
    s32 success = 1;
    s32 i = 0;
    struct EwramData_EntityData *parts[2];
    struct EwramData_EntityData **p = parts;
    while (i <= 1)
    {
        {
            struct EwramData_EntityData *spawned = Entity_CreateObject(GrahamShotPart_Update);
            *p = spawned;
            if (!spawned)
            {
                success = 0;
                break;
            }
            if (!Entity_LoadGraphics(spawned, graphics, sGrahamShotPalette, 0, pal))
            {
                success = 0;
                goto fail;
            }
        }
        ENTITY_PARENT_INDEX((*p)) = ENTITY_INDEX(owner);
        (*p)->spriteLayer = owner->spriteLayer - 1;
        (*p)->flipX = owner->flipX;
        (*p)->posX.whole = owner->posX.whole;
        if (low)
            (*p)->posY.whole = owner->posY.whole - 0x100000;
        else
            (*p)->posY.whole = owner->posY.whole - 0x200000;
        (*p)->scrollWithBg = 1;
        (*p)->attack = 0x50;
        (*p)->ext.grahamShot.partIndex = i;
        if ((u8)(*p)->ext.grahamShot.partIndex == 0)
            Anim_StartIndexed(*p, 4, 0, 0);
        else
        {
            s32 matrix = ObjAffine_Alloc(1);

            if (matrix < 0)
            {
                success = 0;
                Anim_StartIndexed(*p, 3, 0, 1);
                (*p)->hidden = 1;
            }
            else
            {
                (*p)->affineIndex = matrix;
                (*p)->affine = 1;
                ObjAffine_Set(0x10000, 0x10000, 0x10000, 0, 0, (*p)->affineIndex);
                Anim_StartIndexed(*p, 3, 0, 1);
                (*p)->hidden = 1;
            }
        }
        Anim_Update(*p);
        Entity_EnableBoxes(*p, Enemy_OnContact, 0);
        (*p++)->hit.flags |= HIT_NO_DAMAGE;
        i++;
    }
    if (!success)
    {
    fail:
        p = parts;
        i = 2;
        do
        {
            if (*p != NULL) EntityDelete(*p);
            p++;
            i--;
        } while (i >= 0);
    }
    return success;
}

/**
 * @brief Index 0 animates the firing effect; index 1 waits, then reveals
 * a rotating accelerating projectile with randomized trail effects.
 * Release the affine slot in its removal state.
 */
void GrahamShotPart_Update(struct EwramData_EntityData *entity)
{
    if ((u8)entity->ext.grahamSpread.index == 0)
    {
        if (entity->animDone)
        {
            PlaySong(0x10D);
            entity->deleteRequested = 1;
            return;
        }
    }
    else
    {
        switch (entity->state)
        {
        case GRAHAM_SHOT_PART_STATE_INIT:
            entity->hidden = 1;
            entity->timer = 26;
            if (!entity->flipX)
                entity->posX.part16.integer -= 10;
            else
                entity->posX.part16.integer += 10;
            entity->state++;
            entity->stage = 0;
            entity->subState = 0;
        case GRAHAM_SHOT_PART_STATE_DELAY:
            if (--entity->timer == 255)
            {
                if (entity->flipX)
                {
                    entity->velX.whole = Q16(0.125);
                    entity->accelX.whole = 0xE00;
                }
                else
                {
                    entity->velX.whole = -Q16(0.125);
                    entity->accelX.whole = -0xE00;
                }
                entity->state++;
                entity->stage = 0;
                entity->subState = 0;
                entity->hidden = 0;
            }
            break;
        case GRAHAM_SHOT_PART_STATE_FLY:
        {
            s32 step, angle;
            entity->posX.whole += entity->velX.whole;
            entity->posY.whole += entity->velY.whole;
            entity->velX.whole += entity->accelX.whole;
            entity->velY.whole += entity->accelY.whole;
            entity->ext.grahamSpread.step = 0x2C0;
            if (!entity->flipX)
                entity->ext.grahamSpread.step = -entity->ext.grahamSpread.step;
            entity->ext.grahamSpread.angle += entity->ext.grahamSpread.step;
            angle = (s16)entity->ext.grahamSpread.angle;
            ObjAffine_Set(angle, 0x10000, 0x10000, entity->flipX, 0, entity->affineIndex);
            if ((u8)(entity->timer % 10) == 0)
            {
                s32 offset = (10 - RandomNumberGenerator() % 20) << 16;
                s32 x = entity->posX.whole;
                s32 y = entity->posY.whole - offset;
                Effect_SpawnAt(x, y, entity->spriteLayer - 1);
                Effect_SpawnRisingParticle(entity->posX.whole, entity->posY.whole - offset, entity->spriteLayer - 1, 0);
            }
            entity->timer++;
            if (EntityIsOutsideScreen(entity, 4))
            {
                entity->state = GRAHAM_SHOT_PART_STATE_REMOVE;
                entity->stage = 0;
                entity->subState = 0;
            }
            break;
        }
        case GRAHAM_SHOT_PART_STATE_REMOVE:
            ObjAffine_Free(entity->affineIndex);
            entity->deleteRequested = 1;
            return;
        }
    }
    if (!entity->hidden)
    {
        Anim_Update(entity);
        Enemy_CheckHitPlayer(entity);
    }
}

/**
 * @brief Create three hidden affine projectiles with indexed orbit phase
 * and optional reversed rotation. Return success, preserving original
 * allocation and failure-cleanup behavior.
 */
s32 Graham_SpawnSpiralProjectiles(struct EwramData_EntityData *owner, s32 reverse)
{
    u8 *animation = sGrahamSpriteSheet1;
    s32 success = 1;
    s32 i;
    struct EwramData_EntityData *parts[6];
    struct EwramData_EntityData **p;
    owner->ext.grahamSpiral.count = 3;
    i = 0;
    p = parts;
    while (i < owner->ext.grahamSpiral.count)
    {
        *p = Entity_CreateObject(GrahamSpiralProjectile_Update);
        if (!*p)
        {
            success = 0;
            break;
        }
        if (!Entity_LoadGraphics(*p, sGrahamGfx1, sGrahamShotPalette, 0, animation))
        {
            success = 0;
            goto fail;
        }
        ENTITY_PARENT_INDEX((*p)) = ENTITY_INDEX(owner);
        (*p)->spriteLayer = owner->spriteLayer - 1;
        (*p)->flipX = owner->flipX;
        (*p)->posX.whole = owner->posX.whole;
        (*p)->posY.whole = owner->posY.whole - 0x200000;
        (*p)->scrollWithBg = 1;
        (*p)->ext.grahamSpiral.count = owner->ext.grahamSpiral.count;
        (*p)->attack = 0x50;
        (*p)->ext.grahamSpiral.index = i;
        GRAHAM_SPIRAL_SPIN((*p)) = 0xAA;
        (*p)->ext.grahamSpiral.rotationSpeed = 0x2C0;
        if (reverse)
        {
            GRAHAM_SPIRAL_SPIN((*p)) = -GRAHAM_SPIRAL_SPIN((*p));
            (*p)->ext.grahamSpiral.rotationSpeed = -(*p)->ext.grahamSpiral.rotationSpeed;
        }
        {
            s32 matrix = ObjAffine_Alloc(1);
            if (matrix < 0)
                success = 0;
            else
            {
                (*p)->affineIndex = matrix;
                (*p)->affine = 1;
                ObjAffine_Set(0x10000, 0, 0, 0, 0, (*p)->affineIndex);
            }
        }
        Anim_StartIndexed(*p, 3, 0, 1);
        (*p)->hidden = 1;
        Anim_Update(*p);
        Entity_EnableBoxes(*p, Enemy_OnContact, 0);
        (*p++)->hit.flags |= HIT_NO_DAMAGE;
        i++;
    }
    if (!success)
    {
    fail:
        i = 0;
        if (i < owner->ext.grahamSpiral.count)
        {
            p = parts;
            do
            {
                if (*p != NULL) EntityDelete(*p);
                p++;
                i++;
            } while (i < owner->ext.grahamSpiral.count);
        }
    }
    return success;
}

#undef ANGLE

/**
 * @brief Grow an affine projectile, then move in an expanding spiral relative
 * to the owner with trail effects. Shrink on owner transition or free the slot
 * on removal.
 */
void GrahamSpiralProjectile_Update(struct EwramData_EntityData *entity)
{
    s32 index, sin, cos, radius;
    struct EwramData_EntityData *owner = &gEwramData->entityData[ENTITY_PARENT_INDEX(entity)];
    if (entity->state != GRAHAM_SPIRAL_STATE_REMOVE && entity->state != GRAHAM_SPIRAL_STATE_SHRINK && owner->state == GRAHAM_FIRST_FORM_STATE_TRANSITION && owner != NULL)
    {
        entity->hit.flags |= HIT_NO_ATTACK;
        STATE(entity, 4);
    }
    {
        s32 state = entity->state;
        switch (state)
        {
        case GRAHAM_SPIRAL_STATE_INIT:
            *(u8 *)(ENTITY_RENDER_FLAGS_ADDRESS(entity)) &= 0xDF;
            entity->timer = 0x1A;
            entity->state = GRAHAM_SPIRAL_STATE_GROW;
            entity->stage = state;
            entity->subState = state;
        case GRAHAM_SPIRAL_STATE_DELAY:
            if (--entity->timer == 0xFF)
            {
                STATE(entity, 2);
                entity->hidden = 0;
            }
            break;
        case GRAHAM_SPIRAL_STATE_GROW:
            /* The original tests for nonzero, so the first ordinary update
             * skips this block; do not reverse this condition. */
            if (entity->subState != 0)
            {

                entity->ext.grahamSpiral.radius = 0x200000;
                entity->ext.grahamSpiral.angle = 0;
                index = (u8)entity->ext.grahamSpiral.index;
                sin = Sin(index * (ANGLE_360 / entity->ext.grahamSpiral.count));
                cos = Sin(index * (ANGLE_360 / entity->ext.grahamSpiral.count) + ANGLE_90 + entity->ext.grahamSpiral.angle);
                radius = GRAHAM_SPIRAL_RADIUS_PIXELS(entity);
                sin *= radius;
                cos *= radius;
                entity->posX.whole = owner->posX.whole + cos;
                {
                    s32 dy = sin - 0x400000;

                    entity->posY.whole = owner->posY.whole + dy + 0x200000;
                }
                entity->subState++;
            }
            if (entity->ext.grahamSpiral.scale <= 0xFFFF) entity->ext.grahamSpiral.scale += 0x800;
            ObjAffine_Set(entity->ext.grahamSpiral.rotation, entity->ext.grahamSpiral.scale, entity->ext.grahamSpiral.scale, entity->flipX, 0, entity->affineIndex);
            if (entity->ext.grahamSpiral.scale == 0x10000)
            {
                STATE(entity, 3);
                PlaySong(0x10D);
                entity->timer = 0;
            }
            break;
        case GRAHAM_SPIRAL_STATE_SPIRAL:
        {

            index = (u8)entity->ext.grahamSpiral.index;
            sin = Sin(index * (ANGLE_360 / entity->ext.grahamSpiral.count) + entity->ext.grahamSpiral.angle);
            cos = Sin(index * (ANGLE_360 / entity->ext.grahamSpiral.count) + ANGLE_90 + entity->ext.grahamSpiral.angle);
            radius = entity->ext.grahamSpiral.radius >> 16;
            sin *= radius;
            cos *= radius;
            entity->posX.whole = owner->posX.whole + cos;
            entity->posY.whole = sin + owner->posY.whole - 0x200000;
            entity->ext.grahamSpiral.radius += 0x8000;
            entity->ext.grahamSpiral.angle += GRAHAM_SPIRAL_SPIN(entity);
            if (entity->ext.grahamSpiral.scale <= 0xFFFF) entity->ext.grahamSpiral.scale += 0x800;
            entity->ext.grahamSpiral.rotation += entity->ext.grahamSpiral.rotationSpeed;
            ObjAffine_Set(entity->ext.grahamSpiral.rotation, 0x10000, 0x10000, entity->flipX, 0, entity->affineIndex);
            if (EntityIsOutsideScreen(entity, 4)) STATE(entity, 0xF0);
            if (!(entity->timer & 0xF) && entity->timer > 0x20)
            {
                s32 offset = (10 - RandomNumberGenerator() % 20) << 16;
                Effect_SpawnAt(entity->posX.whole, entity->posY.whole - offset, entity->spriteLayer - 1);
                Effect_SpawnRisingParticle(entity->posX.whole, entity->posY.whole - offset, entity->spriteLayer - 1, 0);
            }
            entity->timer++;
        }
        break;
        case GRAHAM_SPIRAL_STATE_SHRINK:
            if (entity->timer++ & 2)
                entity->palette = 4;
            else
                entity->palette = entity->basePalette;
            entity->ext.grahamSpiral.scale -= 0x800;
            if (entity->ext.grahamSpiral.scale >= 0)
            {
                if (entity->ext.grahamSpiral.scale <= 0) STATE(entity, 0xF0);
                ObjAffine_Set(entity->ext.grahamSpiral.rotation, entity->ext.grahamSpiral.scale, entity->ext.grahamSpiral.scale, entity->flipX, 0, entity->affineIndex);
            }
            break;
        case GRAHAM_SPIRAL_STATE_REMOVE:
            ObjAffine_Free(entity->affineIndex);
            entity->deleteRequested = 1;
            return;
        }
    }
    Anim_Update(entity);
    if (!entity->hidden && entity->state > GRAHAM_SPIRAL_STATE_GROW && entity->state != GRAHAM_SPIRAL_STATE_SHRINK)
        Enemy_CheckHitPlayer(entity);
}

/**
 * @brief Unreferenced defeat effect next to GrahamBreakupFragment_Update: emit
 * BossDefeatParticle_Update particles in timed waves from the 4x15 offset table
 * sBossDefeatBurstOffsets.
 */
void BossDefeat_EmitParticleWavesUnused(struct EwramData_EntityData *entity)
{
    struct BurstOffset offsets[4][15];
    memcpy(offsets, sBossDefeatBurstOffsets, sizeof(offsets));
    switch (entity->state)
    {
    case 0:
        entity->timer = 8;
        entity->accelX.whole = Q16(2);
        entity->state++;
    case 1:
        if (entity->timer == 0)
        {
            entity->timer = 0x80;
            entity->state++;
            break;
        }
        entity->timer--;
        break;
    case 2:
        if (!(entity->timer % 32))
        {
            BgPalette_StartColorFade(0x1F, 0x1F, 0x1F, 0, 0x10000, 0x20);
            ObjPalette_StartColorFade(0x1F, 0x1F, 0x1F, 0x4000, 0x10000, 0x10);
        }
        {
            u8 timer = *(vu8 *)&entity->timer;
            if (timer == 0)
            {
                entity->timer = 0x40;
                entity->state++;
                break;
            }
            if ((u8)((u32)entity->timer % 3) == 0 && entity->stage <= 14)
            {
                s32 row, side;
                for (row = 0; row <= 3; row++)
                {
                    if (offsets[row][entity->stage].x != 0xFF)
                    {
                        for (side = 0; side <= 1; side++)
                        {
                            struct EwramData_EntityData *effect;
                            if (row == 0 && side == 0) continue;
                            effect = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, BossDefeatParticle_Update);
                            if (effect != NULL)
                            {
                                effect->scrollWithBg = 1;
                                if (side == 0)
                                    effect->posX.whole = entity->posX.whole + (offsets[row][entity->stage].x << 19);
                                else
                                    effect->posX.whole = entity->posX.whole - (offsets[row][entity->stage].x << 19);
                                effect->posY.whole = entity->posY.whole + (offsets[row][entity->stage].y << 19);
                                effect->velY.whole = Q16(0.25);
                                effect->accelY.whole -= Q16(0.125);
                                effect->spriteLayer = 0x11;
                            }
                        }
                    }
                }
                entity->stage++;
                timer = entity->timer;
            }
            entity->accelX.whole -= 0x600;
            entity->timer = timer - 1;
        }
        break;
    case 3:
        if (entity->timer == 0)
        {
            s32 col, row, side;
            for (col = 0; col <= 14; col++)
            {
                for (row = 0; row <= 3; row++)
                {
                    struct BurstOffset *offset;
                    if (((struct BurstOffset *)((u8 *)offsets + (row * 15 * 4 + col * 4)))->x == 0xFF) continue;
                    side = 0;
                    offset = (struct BurstOffset *)((u8 *)offsets + (row * 15 * 4 + col * 4));
                    for (; side <= 1; side++)
                    {
                        struct EwramData_EntityData *effect;
                        if (row == 0 && side == 0) continue;
                        effect = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, BossDefeatParticle_Update);
                        if (effect != NULL)
                        {
                            effect->scrollWithBg = 1;
                            if (side == 0)
                                effect->posX.whole = entity->posX.whole + (offset->x << 19);
                            else
                                effect->posX.whole = entity->posX.whole - (offset->x << 19);
                            effect->posY.whole = entity->posY.whole + (offset->y << 19);
                            effect->velY.whole = Q16(0.25);
                            effect->accelY.whole -= Q16(0.125);
                            effect->spriteLayer = 0x11;
                        }
                    }
                }
            }
            entity->timer = 0x40;
            entity->state++;
        }
        else
            entity->timer--;
        break;
    case 4:
        if (entity->timer == 0)
        {
            BossDefeat_RestoreEffectTiles();
            EntityDelete(entity);
            return;
        }
        entity->timer--;
        break;
    }
    if (!entity->roomActive) BossDefeat_RestoreEffectTiles();
}

/**
 * @brief Unreferenced defeat effect next to GrahamBreakupFragment_Update: a
 * timed sine-shaped sweep that emits falling BossDefeatParticle_Update
 * particles.
 */
void BossDefeat_EmitSweepParticlesUnused(struct EwramData_EntityData *entity)
{
    s32 timer;
    switch (entity->state)
    {
    case 0:
        entity->timer = 8;
        entity->accelX.whole = Q16(2);
        entity->state++;
    case 1:
        timer = entity->timer;
        if (timer != 0)
            goto tick;
        entity->timer = 64;
        entity->state++;
        break;
    case 2:
        if (entity->timer != 0)
        {
            if ((entity->timer & 3) == 0)
            {
                struct EwramData_EntityData *particle = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, BossDefeatParticle_Update);
                if (particle)
                {
                    s32 random, width, centerX;
                    s32 jitterY, positionY, sweepY;
                    particle->scrollWithBg = 1;
                    random = RandomSigned(4);
                    width = entity->accelX.whole;
                    centerX = entity->posX.whole;

                    particle->posX.whole = centerX + (SweepWave(entity) < 0 ? random - ((-SweepWave(entity)) >> 16) : (SweepWave(entity) >> 16) + random) * width;
                    jitterY = (u32)RandomSigned(16) << 16;
                    jitterY += 0x180000;
                    positionY = entity->posY.whole + jitterY;
                    sweepY = entity->timer << 14;
                    sweepY -= 0x80000;
                    particle->posY.whole = positionY + sweepY;
                    particle->velY.whole = Q16(0.25);
                    particle->accelY.whole -= Q16(0.125);
                    if ((entity->timer & 7) == 0)
                        PlaySong(0x77);
                }
            }
            entity->accelX.whole -= 0x600;
            timer = entity->timer;
            entity->timer = timer - 1;
            break;
        }
        else
        {
            if (!(gEwramData->gameState.stateFlags & STATE_PLAYER_DEAD))
            {
                BgPalette_StopColorFade();
                ObjPalette_StopColorFade();
            }
            entity->timer = 64;
            entity->state++;
        }
        break;
    case 3:
        timer = entity->timer;
        if (timer == 0) goto finished;
    tick:
        entity->timer = timer - 1;
        break;
    finished:
        BossDefeat_RestoreEffectTiles();
        EntityDelete(entity);
        return;
    }
    if (!entity->roomActive)
        BossDefeat_RestoreEffectTiles();
}

/**
 * @brief Wait for a random delay while hidden, then reveal, move under
 * acceleration and delete when the fragment animation completes.
 */
void GrahamBreakupFragment_Update(struct EwramData_EntityData *entity)
{
    switch (entity->state)
    {
    case 0:
    {
        s32 graphics = ObjGfx_Find(sCommonObjectGfx);
        Sprite_Attach(entity, sDefeatParticleSpriteSheet, graphics, 6);
        Anim_StartIndexed(entity, 0, 0, 0);
        entity->drawFunc = Sprite_DrawEntity;
        entity->spriteLayer = 16;
        entity->objMode = 1;
        entity->state++;
        entity->timer = RandomNumberGenerator() % 32;
        entity->hidden = 1;
    }
    case 1:
        if (--entity->timer == 255)
        {
            entity->hidden = 0;
            entity->state++;
        }
        break;
    case 2:
        EntityAccelerateAndMove(entity, 0x80000);
        if (Anim_Update(entity) == 3)
            EntityDelete(entity);
        break;
    }
}

/**
 * @brief Wait, emit mirrored fragments from the 4-by-15 point table with
 * palette flashes, then run the existing effect cleanup callback
 * and remove after its final countdown.
 */
void GrahamBreakup_Update(struct EwramData_EntityData *entity)
{
    struct FragmentPoint positions[4][15];
    memcpy(positions, sGrahamBreakupFragmentPoints, sizeof positions);
    switch (entity->state)
    {
    case GRAHAM_BREAKUP_STATE_INIT:
        entity->timer = 8;
        entity->accelX.whole = Q16(2);
        entity->state++;
    case GRAHAM_BREAKUP_STATE_DELAY:
        if (entity->timer != 0)
        {
            entity->timer--;
            break;
        }
        entity->timer = 128;
        entity->state += 2;
        break;
    case GRAHAM_BREAKUP_STATE_EMIT:
    case GRAHAM_BREAKUP_STATE_EMIT_2:
    {
        s32 column, row, mirror;
        if ((entity->timer % 32) == 0)
        {
            BgPalette_StartColorFade(31, 31, 31, 0, 0x10000, 32);
            ObjPalette_StartColorFade(31, 31, 31, 0x4000, 0x10000, 16);
        }
        for (column = 0; column < 15; column++)
        {
            for (row = 0; row < 4; row++)
            {
                if (positions[row][column].x != 255)
                {
                    for (mirror = 0; mirror < 2; mirror++)
                    {
                        if (row != 0 || mirror != 0)
                        {
                            struct EwramData_EntityData *particle = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, GrahamBreakupFragment_Update);
                            if (particle)
                            {
                                particle->scrollWithBg = 1;
                                if (mirror == 0)
                                    particle->posX.whole = entity->posX.whole + (s32)((u32)positions[row][column].x << 19);
                                else
                                    particle->posX.whole = entity->posX.whole - (s32)((u32)positions[row][column].x << 19);
                                particle->posY.whole = entity->posY.whole + (s32)((u32)positions[row][column].y << 19);
                                particle->velY.whole = Q16(0.25);
                                particle->accelY.whole -= Q16(0.125);
                                particle->spriteLayer = 17;
                            }
                        }
                    }
                }
            }
        }
        entity->timer = 64;
        entity->state++;
        break;
    }
    case GRAHAM_BREAKUP_STATE_RESTORE:
        if (entity->timer != 0)
        {
            entity->timer--;
            break;
        }
        BossDefeat_RestoreEffectTiles();
        EntityDelete(entity);
        return;
        entity->timer--;
        break;
    }
    if (!entity->roomActive)
        BossDefeat_RestoreEffectTiles();
}

/* Dispatch Graham's scene, combat, defeat and special presentation states. */
void EnemyGrahamUpdate(struct EwramData_EntityData *entity)
{
    if (entity->state == GRAHAM_STATE_INTRO)
        Graham_UpdateIntro(entity);
    else if (entity->state == GRAHAM_STATE_ALREADY_DEFEATED)
        Graham_UpdateAlreadyDefeated(entity);
    else if (entity->state == GRAHAM_STATE_DEFEAT)
        Graham_UpdateDefeatScene(entity);
    else if (entity->state == GRAHAM_STATE_PREVIEW)
        Graham_UpdateBestiaryPreview(entity);
    else
    {
        switch (entity->state)
        {
        case GRAHAM_STATE_FIGHT:
            Graham_UpdatePhaseMonitor(entity);
            break;
        }
    }
}

/**
 * @brief GRAHAM_STATE_ALREADY_DEFEATED: nothing to do.
 */
void Graham_UpdateAlreadyDefeated(struct EwramData_EntityData *entity)
{
}

/**
 * @brief GRAHAM_STATE_PREVIEW (0xD0) callback; intentionally performs no
 * actions. Linked presentation entities update independently.
 */
void Graham_UpdateBestiaryPreview(struct EwramData_EntityData *entity)
{
}

/**
 * @brief Apply enemy damage; on defeat mark flag 2 and select GRAHAM_PART_STATE_DEFEAT
 * with substate counters reset.
 */
void GrahamCombatBody_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit)
{
    if (Enemy_TakeDamage(entity, attacker, hit))
    {
        entity->state = GRAHAM_PART_STATE_DEFEAT;
        entity->stage = 0;
        entity->subState = 0;
        entity->enemyFlags |= ENEMY_FLAG_DEFEATED;
    }
}

/**
 * @brief Apply the shared linked-part damage helper; on defeat select
 * GRAHAM_PART_STATE_DEATH with substate counters reset.
 */
void GrahamAttacker_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit)
{
    if (GrahamPart_TakeDamage(entity, attacker, hit))
    {
        entity->state = GRAHAM_PART_STATE_DEATH;
        entity->stage = 0;
        entity->subState = 0;
    }
}

/**
 * @brief Select removal GRAHAM_SPREAD_STATE_REMOVE and reset its counters.
 */
void GrahamSpreadProjectile_OnHit(struct EwramData_EntityData *entity)
{
    entity->state = GRAHAM_SPREAD_STATE_REMOVE;
    entity->stage = 0;
    entity->subState = 0;
}

/**
 * @brief Request deletion when the attack animation is done; otherwise
 * animate with hit boxes and check player contact.
 */
void GrahamAttackEffect_Update(struct EwramData_EntityData *entity)
{
    if (entity->animDone)
    {
        entity->deleteRequested = 1;
    }
    else
    {
        Entity_AnimateWithBoxes(entity);
        Enemy_CheckHitPlayer(entity);
    }
}

/**
 * @brief Resolve damage, apply hit flash, subtract signed HP damage and
 * show its number 64 pixels higher while restoring full position values.
 * Return nonzero when HP is exhausted. Shared by linked combat entities.
 */
s32 GrahamPart_TakeDamage(struct EwramData_EntityData *entity, s32 attacker, u16 *hit)
{
    s32 damage = Hit_ResolveDamageWide(entity, (struct EwramData_EntityData *)attacker, hit, (s16)Player_CalculateAttackPower(hit[2]));
    s32 oldX;
    s32 oldY;

    entity->hitFlashTimer = 8;
    {
        u16 hp = entity->hp;
        damage = (s16)damage;
        entity->hp = hp - damage;
    }
    oldX = entity->posX.whole;
    oldY = entity->posY.whole;
    entity->posY.whole = oldY - 0x400000;
    Entity_ShowDamage(entity, (s16)damage, 0);
    entity->posX.whole = oldX;
    entity->posY.whole = oldY;
    if ((s16)entity->hp <= 0)
        return 1;
    return 0;
}

/* Five cumulative timer thresholds select one of two palette sequences. */
static inline s32 AfterThreshold(s32 index)
{ return index + 1; }
/**
 * @brief Use five cumulative timer thresholds to load one of two palette
 * sequences selected by kind. Advance the substate and return nonzero
 * after the final step; preserve the byte timer comparison and indexing.
 */
s32 GrahamPart_UpdatePaletteSequence(struct EwramData_EntityData *entity, s32 kind)
{
    u8 steps[15];
    s32 finished = 0;
    s32 timer;
    s32 index;
    memcpy(steps, sGrahamPartSteps, 15);
    timer = entity->timer++;
    index = entity->subState * 3;
    if ((u8)timer >= steps[index])
    {
        s32 next;
        ObjPalette_LoadRange(sGrahamPalette2, steps[kind + AfterThreshold(index)], 1, entity->palette);
        next = entity->subState + 1;
        if (next <= 4)
            entity->subState = next;
        else
            finished = 1;
    }
    return finished;
}

/**
 * @brief Create the breakup controller at the supplied fixed-point
 * position and begin palette fades plus the existing display effect
 * setup. Do nothing further if controller allocation fails.
 */
void Graham_SpawnBreakupEffect(s32 x, s32 y)
{
    struct EwramData_EntityData *child = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, GrahamBreakup_Update);

    if (child != NULL)
    {
        BgPalette_StartColorFade(0x1F, 0x1F, 0x1F, 0, 0x10000, 0x20);
        ObjPalette_StartColorFade(0x1F, 0x1F, 0x1F, 0x4000, 0x10000, 0x10);
        BossDefeat_LoadEffectTiles();
        child->posX.whole = x;
        child->posY.whole = y;
        child->scrollWithBg = 1;
        child->roomActive = 1;
    }
}

/**
 * @brief Request projectile deletion and create the animation-12 effect
 * linked to the current player at a fixed upward offset, if allocation
 * and the player pointer permit it.
 */
void GrahamSceneProjectile_OnContact(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *player;
    struct EwramData_EntityData *effect;
    s32 kind, offset;
    s32 zero;
    entity->deleteRequested = 1;
    player = gEwramData->playerState.player;
    zero = 0;
    kind = 12;
    offset = -0x100000;
    if (player != 0)
    {
        effect = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, GrahamPlayerEffect_Update);
        if (effect != 0)
        {
            effect->ext.particleAttach.anim = kind;
            effect->ext.particleAttach.parent = player;
            effect->palette = 5;
            effect->accelX.whole = zero;
            effect->accelY.whole = offset;
            effect->posX.whole = player->posX.whole;
            effect->posY.whole = player->posY.whole + offset;
            effect->spriteLayer = kind;
        }
    }
}

/**
 * @brief Attach shared effect graphics, play animation 1 and rise;
 * delete on animation completion.
 */
void GrahamDeathSpark_Update(struct EwramData_EntityData *entity)
{
    switch (entity->state)
    {
    case OBJ_STATE_INIT:
    {
        s32 gfx = ObjGfx_Find(sCommonObjectGfx);

        Sprite_Attach(entity, sCommonObjectSpriteSheet, gfx, 7);
        Anim_StartIndexed(entity, 1, 0, 0);
        entity->scrollWithBg = 1;
        entity->drawFunc = Sprite_DrawEntity;
        entity->state++;
        break;
    }
    case OBJ_STATE_ACTIVE:
        entity->posY.whole -= 0x8000;
        break;
    }
    if (Anim_Update(entity) == 3)
        EntityDelete(entity);
}

/**
 * @brief Animate while visible. When the animation is done, advance to
 * the next state, hide and request deletion.
 */
void GrahamTransitionPart_Update(struct EwramData_EntityData *entity)
{
    switch (entity->state)
    {
    case 0:
        if (entity->animDone)
        {
            entity->state = 1;
            entity->stage = 0;
            entity->subState = 0;
        }
        break;
    case 1:
        entity->hidden = 1;
        entity->deleteRequested = 1;
        break;
    }
    if (!entity->hidden)
        Anim_Update(entity);
}

/**
 * @brief Apply stored damage with effect type 2 and zero flags, then
 * select removal GRAHAM_SPREAD_STATE_REMOVE with counters reset.
 */
void GrahamSpreadProjectile_DamagePlayerOnContact(struct EwramData_EntityData *entity)
{
    struct PlayerContactDamage contactDamage;

    contactDamage.attributes = 2;
    contactDamage.unused = 0;
    contactDamage.attack = entity->attack;
    contactDamage.reaction = 0;
    contactDamage.sourceX = entity->posX.whole;
    contactDamage.sourceY = entity->posY.whole;
    Player_ApplyContactDamage(&contactDamage);
    entity->state = GRAHAM_SPREAD_STATE_REMOVE;
    entity->stage = 0;
    entity->subState = 0;
}
