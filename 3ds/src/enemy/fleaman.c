/*
 * Fleaman.
 */
#include "fleaman.h"
#include "graphics.h"
#include "structs/ewram.h"
#include "core.h"
#include "sound.h"
#include "player_core.h"
#include "enemy_common.h"
#include "entity_common.h"
#include "math_anim.h"
#include "obj_palette.h"
#include "hitbox.h"
#include "damage_numbers.h"
#include "entity_hit.h"
#include "bg_and_collision.h"

void Fleaman_UpdateMovement(struct EwramData_EntityData *entity);
void Fleaman_UpdateDeath(struct EwramData_EntityData *entity);

/* EnemyFleamanUpdate. */

/* States of Fleaman (entity->state), named after the update function the dispatcher calls. */
enum {
    FLEAMAN_STATE_MOVEMENT = 1,
    FLEAMAN_STATE_FALL = 2,
    FLEAMAN_STATE_PREVIEW = 3,
    FLEAMAN_STATE_DEATH = 255,
};

/* entity->subState of Fleaman_UpdateMovement */
enum {
    FLEAMAN_MOVEMENT_START = 0,
    FLEAMAN_MOVEMENT_CARRIED = 1,
    FLEAMAN_MOVEMENT_FALL = 2,
    FLEAMAN_MOVEMENT_LAND = 3,
    FLEAMAN_MOVEMENT_CHOOSE_HOP = 4,
    FLEAMAN_MOVEMENT_HOP = 5,
    FLEAMAN_MOVEMENT_HOP_HIGH = 6,
};

/* entity->subState of Fleaman_UpdateDeath */
enum {
    FLEAMAN_DEATH_START = 0,
    FLEAMAN_DEATH_NOTIFY_SPAWNER = 1,
    FLEAMAN_DEATH_WAIT = 2,
};

/**
 * @brief C1F1C | Fleaman update. State 3: start the animation once, then only
 * animate. Otherwise (Enemy_UpdateHitFlash unless FLEAMAN_STATE_DEATH) skip the state
 * and only run Hit_CheckWithPlayer while Entity_IsTimeStopped says so or
 * hitFlashTimer is set (not in FLEAMAN_STATE_FALL / _DEATH); FLEAMAN_STATE_MOVEMENT
 * Fleaman_UpdateMovement, FLEAMAN_STATE_DEATH Fleaman_UpdateDeath.
 */
void EnemyFleamanUpdate(struct EwramData_EntityData *entity)
{
    struct HitResult result;

    if (entity->state == FLEAMAN_STATE_PREVIEW)
    {
        switch (entity->subState)
        {
            case 0:
                Anim_StartIndexed(entity, 0, 0, 1);
                entity->subState++;
            case 1:
                Anim_Update(entity);
                break;
        }
        return;
    }
    if (entity->state != FLEAMAN_STATE_DEATH)
        Enemy_UpdateHitFlash(entity);
    if (Entity_IsTimeStopped(entity) && entity->state != FLEAMAN_STATE_DEATH)
    {
        Hit_CheckWithPlayer(&result, entity);
        return;
    }
    if (entity->hitFlashTimer && entity->state != FLEAMAN_STATE_FALL && entity->state != FLEAMAN_STATE_DEATH)
    {
        Hit_CheckWithPlayer(&result, entity);
        return;
    }
    switch (entity->state)
    {
        case FLEAMAN_STATE_MOVEMENT:
            Fleaman_UpdateMovement(entity);
            break;
        case FLEAMAN_STATE_DEATH:
            Fleaman_UpdateDeath(entity);
            break;
    }
    Entity_AnimateWithBoxes(entity);
    if (entity->state != FLEAMAN_STATE_DEATH)
        Hit_CheckWithPlayer(&result, entity);
}

/**
 * @brief Alive state (1): handle carried release, landing and randomly selected
 * hops toward the target, updating animation steps around the apex and
 * resolving terrain collisions.
 */
void Fleaman_UpdateMovement(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *link = &gEwramData->entityData[entity->ext.altairDrop.spawnerIndex];
    u8 st;
    u16 x;
    u16 y;
    s32 xs;
    s32 ys;
    s32 d;

    switch (entity->subState)
    {
    case FLEAMAN_MOVEMENT_START:
        entity->spriteLayer = 0x14;
        Anim_StartIndexed(entity, 0, 0, 1);
        entity->ext.fleaman.anim = 0;
        entity->animFlags |= ANIM_FLAG_PAUSED;
        {
            entity->velX.whole = Q16(0.5);
            if (!entity->flipX)
                entity->velX.whole = -entity->velX.whole;
        }
        st = entity->ext.fleaman.airborne;
        if (st != 1)
            st = 4;
        entity->subState = st;
    case FLEAMAN_MOVEMENT_CARRIED:
        entity->velY.whole = Q16(0.125);
        entity->accelY.whole = Q16(0.125);
        if (link != NULL)
            break;
        entity->subState++;
        break;
    case FLEAMAN_MOVEMENT_FALL:
        if (entity->ext.fleaman.anim != 3)
        {
            Anim_StartIndexed(entity, 3, 0, 1);
            entity->ext.fleaman.anim = 3;
            entity->animTimer = 0;
            entity->animStep = 3;
            entity->animFlags |= ANIM_FLAG_PAUSED;
        }
        entity->posX.whole += entity->velX.whole;
        entity->posY.whole += entity->velY.whole;
        entity->velY.whole += entity->accelY.whole;
        if (Collision_GetTileOnScreenWide((s16)entity->posX.part16.integer, (s16)entity->posY.part16.integer))
        {
            Entity_SnapToGround(entity);
            entity->subState++;
            entity->timer = 0;
        }
        break;
    case FLEAMAN_MOVEMENT_LAND:
        entity->animTimer = 0;
        entity->animStep = 0;
        entity->animFlags |= ANIM_FLAG_PAUSED;
        if (++entity->timer > 0xF)
        {
            entity->subState++;
            Anim_StartIndexed(entity, 0, 0, 1);
            entity->ext.fleaman.anim = 0;
        }
        break;
    case FLEAMAN_MOVEMENT_CHOOSE_HOP:
        entity->posX.whole += entity->velX.whole;
        if (Entity_GetTargetDistanceX(entity) > 0)
            entity->flipX = 0;
        else
            entity->flipX = 1;
        switch (RandomNumberGenerator() % 30)
        {
        default:
            entity->velX.whole = 0;
            entity->velY.whole = -Q16(3);
            entity->accelY.whole = 0x5000;
            Anim_StartIndexed(entity, 3, 0, 1);
            entity->animTimer = 0;
            entity->animStep = 1;
            entity->animFlags |= ANIM_FLAG_PAUSED;
            st = 5;
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            entity->velX.whole = 0xD000;
            entity->velY.whole = -Q16(3);
            entity->accelY.whole = Q16(0.625);
            Anim_StartIndexed(entity, 0, 0, 1);
            st = 6;
            break;
        case 10:
            entity->velX.whole = Q16(1.625);
            entity->velY.whole = -Q16(3);
            entity->accelY.whole = 0x2800;
            Anim_StartIndexed(entity, 3, 0, 1);
            entity->ext.fleaman.anim = 3;
            entity->animFlags |= ANIM_FLAG_PAUSED;
            st = 5;
            break;
        case 11:
        case 12:
        case 13:
            entity->velX.whole = 0xD000;
            entity->velY.whole = -Q16(5);
            entity->accelY.whole = 0x3C00;
            Anim_StartIndexed(entity, 3, 0, 1);
            entity->ext.fleaman.anim = 3;
            entity->animFlags |= ANIM_FLAG_PAUSED;
            st = 5;
            break;
        }
        entity->subState = st;
        if (!entity->flipX)
            entity->velX.whole = -entity->velX.whole;
        break;
    case FLEAMAN_MOVEMENT_HOP:
    case FLEAMAN_MOVEMENT_HOP_HIGH:
        entity->posX.whole += entity->velX.whole;
        entity->posY.whole += entity->velY.whole;
        entity->velY.whole += entity->accelY.whole;
        if (entity->subState == FLEAMAN_MOVEMENT_HOP)
        {
            if (entity->velY.whole >= -entity->accelY.whole && entity->velY.whole <= entity->accelY.whole)
            {
                entity->animTimer = 0;
                entity->animStep = 2;
                entity->animFlags |= ANIM_FLAG_PAUSED;
            }
            else if (entity->animStep == 0)
            {
                entity->animTimer = 0;
                entity->animStep = 1;
                entity->animFlags |= ANIM_FLAG_PAUSED;
            }
            else if (entity->animStep == 2)
            {
                entity->animTimer = 0;
                entity->animStep = 3;
                entity->animFlags |= ANIM_FLAG_PAUSED;
            }
        }
        y = GetEntityRoomYPositionInteger(entity);
        x = GetEntityRoomXPositionInteger(entity);
        xs = (s16)x;
        ys = (s16)y;
        d = Collision_GetPushDown(xs, ys - 10);
        if (d)
            { u32 t = (u16)entity->posY.part16.integer; entity->posY.part16.integer = d + t; }
        if (entity->velX.whole > 0)
        {
            d = Collision_GetPushLeft(xs + 8, ys - 8);
            if (d)
                { u32 t = (u16)entity->posX.part16.integer; entity->posX.part16.integer = d + t; }
        }
        if (entity->velX.whole < 0)
        {
            d = Collision_GetPushRight((s16)x - 8, (s16)y - 8);
            if (d)
                { u32 t = (u16)entity->posX.part16.integer; entity->posX.part16.integer = d + t; }
        }
        if (Collision_GetTileOnScreenWide((s16)entity->posX.part16.integer, (s16)entity->posY.part16.integer))
        {
            if (entity->subState == FLEAMAN_MOVEMENT_HOP)
            {
                entity->animTimer = 0;
                entity->animStep = 0;
            }
            entity->subState = FLEAMAN_MOVEMENT_CHOOSE_HOP;
        }
        break;
    }
}

/**
 * @brief C2388 | Death: FLEAMAN_DEATH_START plays song 0x72, animation 2, set palette,
 * timer 50, FLEAMAN_STATE_DEATH, no velocity, accelY 0x2000;
 * FLEAMAN_DEATH_NOTIFY_SPAWNER decrements count of the entity spawnerIndex (counter of the
 * spawner) when count is set. Then Enemy_UpdateFragmentDeathWithSpread (fall).
 */
void Fleaman_UpdateDeath(struct EwramData_EntityData *entity)
{
    switch (entity->subState)
    {
        case FLEAMAN_DEATH_START:
            PlaySong(0x72);
            Enemy_DropRewards(entity);
            Anim_StartIndexed(entity, 2, 0, 1);
            entity->ext.fleaman.anim = 2;
            entity->palette = entity->basePalette;
            entity->timer = 0x32;
            entity->state = FLEAMAN_STATE_DEATH;
            entity->velX.whole = 0;
            entity->accelX.whole = 0;
            entity->velY.whole = 0;
            entity->accelY.whole = Q16(0.125);
            entity->subState = 1;
        case FLEAMAN_DEATH_NOTIFY_SPAWNER:
            if (entity->ext.altairDrop.count)
            {
                struct EwramData_EntityData *spawner = &gEwramData->entityData[entity->ext.altairDrop.spawnerIndex];

                spawner->ext.altairDrop.count--;
            }
            entity->subState = FLEAMAN_DEATH_WAIT;
        case FLEAMAN_DEATH_WAIT:
            break;
    }
    Enemy_UpdateFragmentDeathWithSpread(entity, 0xF, 0x80000, 0x60000);
}

/**
 * @brief C242C | Same as Enemy_DamagePlayerOnContact.
 */
void Fleaman_DamagePlayerOnContact(struct EwramData_EntityData *entity)
{
    Entity_DamagePlayerOnContact(entity, 0, 0, 0);
}

/**
 * @brief Resolve and display damage with hit flash; subtract signed damage
 * from HP and begin the death helper immediately on defeat.
 */
void Fleaman_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit)
{
    s32 damage = Hit_ResolveDamageWide(entity, (struct EwramData_EntityData *)attacker, hit, (s16)Player_CalculateAttackPower(hit[2]));

    entity->hitFlashTimer = 8;
    {
        u16 hp = entity->hp;
        damage = (s16)damage;
        entity->hp = hp - damage;
    }
    Entity_ShowDamage(entity, (s16)damage, 0);
    if ((s16)entity->hp <= 0)
    {
        entity->subState = 0;
        Fleaman_UpdateDeath(entity);
    }
}
