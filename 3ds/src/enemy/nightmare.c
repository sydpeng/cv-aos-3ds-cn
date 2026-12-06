/*
 * Nightmare.
 */
#include "core.h"
#include "bg_and_collision.h"
#include "player_core.h"
#include "graphics.h"
#include "gameplay.h"
#include "entity_util.h"
#include "sound.h"
#include "structs/ewram.h"
#include "effects.h"
#include "enemy_common.h"
#include "entity_common.h"
#include "hitbox.h"
#include "math_anim.h"
#include "obj_gfx.h"
#include "obj_palette.h"
#include "data/data_118B48.h"
#include "data/data_4F1444.h"
#include "entity_hit.h"
#include "constants/songs.h"

void Nightmare_Draw(struct EwramData_EntityData *);
void Nightmare_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit);
void Nightmare_UpdateRun(struct EwramData_EntityData *);
s32 Nightmare_UpdateDeath(struct EwramData_EntityData *);

/* States of Nightmare (entity->state). */
enum {
    NIGHTMARE_STATE_START = 0,
    NIGHTMARE_STATE_RUN = 1,
    NIGHTMARE_STATE_DEATH = 2,
    NIGHTMARE_STATE_PREVIEW = 3,
};

/* entity->subState of Nightmare_UpdateRun */
enum {
    NIGHTMARE_RUN_START = 0,
    NIGHTMARE_RUN_ACCELERATE = 1,
    NIGHTMARE_RUN_BRAKE = 2,
};

/* entity->subState of Nightmare_UpdateDeath */
enum {
    NIGHTMARE_DEATH_START = 0,
    NIGHTMARE_DEATH_FLY = 1,
};

/**
 * @brief Alive state (1): accelerate, brake with particles and reverse
 * direction. Select animation and hit box changes from the entity variant.
 */
void Nightmare_UpdateRun(struct EwramData_EntityData *entity)
{
    s32 timer;
    struct EwramData_EntityData *effect;
    Entity_Walk(entity, entity->ext.nightmare.runSpeed, sNightmareWalkProfile, 4);
    switch (entity->subState)
    {
    case NIGHTMARE_RUN_START:
        entity->ext.nightmare.runSpeed = 0;
        entity->subState = NIGHTMARE_RUN_ACCELERATE;
        /* fall through */
    case NIGHTMARE_RUN_ACCELERATE:
        if ((u8)((u32)entity->timer % 25) == 0 && Entity_IsInRect(entity, -0x40, -0x40, 0x170, 0x120)) PlaySong(0x7D);
        entity->timer++;
        if ((s32)entity->ext.nightmare.runSpeed <= 0x27FFF) entity->ext.nightmare.runSpeed += 0x4000;
        if (++entity->ext.nightmare.runTimer > 0x50)
        {
            Anim_StartIndexed(entity, (u16)(entity->spawnParam0 + 2), 0, 0);
            if (entity->spawnParam0 == 0)
            {
                HitBox_SetBodyRaw(entity, HITBOX(-8, -32, 16, 24));
                HitBox_SetAttackRaw(entity, HITBOX(-8, -32, 16, 24));
            }
            PlaySong(0x127);
            entity->subState = NIGHTMARE_RUN_BRAKE;
            entity->timer = 0;
        }
        break;
    case NIGHTMARE_RUN_BRAKE:
        if ((s32)entity->ext.nightmare.runSpeed > 0) entity->ext.nightmare.runSpeed -= 0x1000;
        timer = entity->timer;
        timer++;
        entity->timer = timer;
        if (!(timer & 3))
        {
            s32 x = entity->posX.whole;
            s32 y = entity->posY.whole;
            effect = Effect_SpawnShared(x, y, (RandomNumberGenerator() & 1) + 4, 6);
            if (effect != NULL)
            {
                effect->drawSkip = 1;
                effect->velX.whole = Q16(0.5);
                if (entity->flipX) effect->velX.whole = -effect->velX.whole;
            }
        }
        if (entity->animFlags & ANIM_FLAG_FINISHED)
        {
            entity->ext.nightmare.runTimer = 0;
            Anim_StartIndexed(entity, (u16)entity->spawnParam0, 0, 1);
            if (entity->spawnParam0 == 0)
            {
                HitBox_SetBodyRaw(entity, HITBOX(-16, -32, 56, 24));
                HitBox_SetAttackRaw(entity, HITBOX(-16, -32, 56, 24));
            }
            entity->subState = NIGHTMARE_RUN_START;
            entity->flipX ^= 1;
        }
        break;
    }
}

/**
 * @brief Death state (2): stop the two stored afterimage entities, launch
 * backward and upward, flash and emit particles. Return nonzero on the
 * existing bounds or animation/timer removal condition.
 */
s32 Nightmare_UpdateDeath(struct EwramData_EntityData *entity)
{
    s32 timer;
    s32 x;
    s32 y;
    switch (entity->subState)
    {
    case NIGHTMARE_DEATH_START:
        if ((u8)entity->ext.nightmareEffect.index0 != 0)
        {
            Entity_EndIfActive(&gEwramData->entityData[(u8)entity->ext.nightmareEffect.index0]);
            entity->ext.nightmareEffect.index0 = 0;
        }
        if (entity->ext.nightmareEffect.index1 != 0)
        {
            Entity_EndIfActive(&gEwramData->entityData[entity->ext.nightmareEffect.index1]);
            entity->ext.nightmareEffect.index1 = 0;
        }
        Anim_StartIndexed(entity, (u16)(entity->spawnParam0 + 2), 0, 0);
        entity->subState = NIGHTMARE_DEATH_FLY;
        entity->velX.whole = -Q16(2.5);
        if (entity->flipX) entity->velX.whole = -entity->velX.whole;
        entity->velY.whole = -Q16(2.5);
        entity->accelY.whole = Q16(0.125);
        entity->timer = 0;
        /* fall through */
    case NIGHTMARE_DEATH_FLY:
        if (entity->timer <= 0x27)
        {
            if (Entity_GetVisibilityPattern(0x28 - entity->timer)) entity->palette = 5;
            else entity->palette = entity->basePalette;
        }
        timer = entity->timer;
        timer++;
        entity->timer = timer;
        if (!(timer & 7)) PlaySong(SE_ENEMY_DEATH);
        if (!(entity->timer & 3))
        {
            s32 offsetX = RandomSigned(0x10) << 16;
            s32 offsetY;
            x = entity->posX.whole;
            x += offsetX;
            offsetY = RandomSigned(0x10);
            offsetY -= 0x20;
            offsetY <<= 16;
            y = entity->posY.whole;
            y += offsetY;
            Effect_SpawnShared(x, y, 1, 7);
        }
        EntityAccelerateAndMove(entity, 0x80000);
        if (!Entity_IsInRect(entity, -0x80, -0x40, 0x1F0, 0x120) || ((entity->animFlags & ANIM_FLAG_FINISHED) && entity->timer <= 0x80)) return 1;
        break;
    }
    return 0;
}

/* Nightmare initialisation and state dispatch. */
void EnemyNightmareCreate(struct EwramData_EntityData *entity)
{
    if (!Entity_LoadGraphics(entity, sNightmareGfx, sNightmarePalette, 0, sNightmareSpriteSheet))
    {
        EntityDelete(entity);
        return;
    }
    Enemy_ResetFromTemplate(entity);
    entity->spriteLayer = 9;
    if (gEwramData->gameState.bestiaryPreview)
    {
        entity->spawnParam0 = 1;
        Anim_StartIndexed(entity, 1, 0, 1);
        Anim_Update(entity);
        entity->state = NIGHTMARE_STATE_PREVIEW;
        return;
    }
    Anim_StartIndexed(entity, (u16)entity->spawnParam0, 0, 1);
    Anim_Update(entity);
    entity->drawFunc = Nightmare_Draw;
    if (entity->spawnParam0 == 0)
    {
        Hit_Enable(entity, 8, Enemy_OnContact, Nightmare_OnHit);
        HitBox_SetBodyRaw(entity, HITBOX(-16, -32, 56, 24));
        HitBox_SetAttackRaw(entity, HITBOX(-16, -32, 56, 24));
    }
    else
    {
        Hit_EnableContact(entity, 8, Enemy_OnContact, Nightmare_OnHit);
        HitBox_SetBodyRaw(entity, HITBOX(-16, -32, 56, 24));
        HitBox_SetAttackRaw(entity, HITBOX(0, -60, 16, 32));
    }
    Entity_SnapToGround(entity);
    entity->posY.part16.integer++;
    entity->scrollWithBg = 1;
    entity->state = NIGHTMARE_STATE_START;
    entity->ext.nightmare.runTimer = 0x28;
}

void EnemyNightmareUpdate(struct EwramData_EntityData *entity)
{
    struct HitResult result;
    s32 enabled = 1;
    struct EwramData_EntityData *effect;
    entity->ext.nightmare.roomX = GetEntityRoomXPositionInteger(entity);
    entity->ext.nightmare.roomY = GetEntityRoomYPositionInteger(entity);
    Entity_HideAboveY(entity, -0x20);
    if (!(entity->enemyFlags & ENEMY_FLAG_DEFEATED))
    {
        if (!Entity_IsInRect(entity, -0x100, -0x60, 0x2F0, 0x160)) return;
        Player_TrackEntity(entity);
        if (entity->spawnParam0 == 0)
        {
            enabled = Entity_IsTimeStopped(entity) == 0;
        }
    }
    if (Enemy_IsStunned(entity))
    {
        if (entity->state == NIGHTMARE_STATE_DEATH) return;
        Hit_CheckWithPlayer(&result, entity);
        if (entity->spawnParam0 == 0) Player_QueueEntity(entity, 0);
        return;
    }
    if (entity->spawnParam0 == 0 && entity->state == NIGHTMARE_STATE_RUN) Player_QueueEntity(entity, enabled);
    switch (entity->state)
    {
    case NIGHTMARE_STATE_START:
        effect = Afterimage_Create(entity, 0, 0xC, 1);
        if (effect != NULL) entity->ext.nightmareEffect.index0 = ENTITY_INDEX(effect);
        effect = Afterimage_Create(entity, 0, 6, 0);
        if (effect != NULL) entity->ext.nightmareEffect.index1 = ENTITY_INDEX(effect);
        entity->state = NIGHTMARE_STATE_RUN;
        entity->stage = 0;
        entity->subState = 0;
        /* fall through */
    case NIGHTMARE_STATE_RUN:
        Nightmare_UpdateRun(entity);
        break;
    case NIGHTMARE_STATE_DEATH:
        if (Nightmare_UpdateDeath(entity))
        {
            EntityDelete(entity);
            return;
        }
        break;
    case NIGHTMARE_STATE_PREVIEW:
        Anim_Update(entity);
        return;
    }
    if (entity->state != NIGHTMARE_STATE_DEATH) Hit_CheckWithPlayer(&result, entity);
    Anim_Update(entity);
}

/**
 * @brief Apply enemy damage; on defeat drop rewards, restore the palette and
 * enter death NIGHTMARE_STATE_DEATH with the substate counters reset. Same as
 * HeadStackSegment_OnHit.
 */
void Nightmare_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit)
{
    if (Enemy_TakeDamage(entity, attacker, hit))
    {
        Enemy_DropRewards(entity);
        entity->palette = entity->basePalette;
        entity->state = NIGHTMARE_STATE_DEATH;
        entity->stage = 0;
        entity->subState = 0;
    }
}

/**
 * @brief Draw at the cached room coordinates relative to background 1,
 * then restore both full position values.
 */
void Nightmare_Draw(struct EwramData_EntityData *entity)
{
    s32 oldX = entity->posX.whole;
    s32 oldY = entity->posY.whole;
    struct BgLayerState *bg = &gEwramData->bgInfo[1];

    entity->posX.part16.integer = entity->ext.nightmare.roomX - bg->xPos.part16.integer;
    entity->posY.part16.integer = entity->ext.nightmare.roomY - bg->yPos.part16.integer;
    Sprite_DrawEntity(entity);
    entity->posX.whole = oldX;
    entity->posY.whole = oldY;
}
