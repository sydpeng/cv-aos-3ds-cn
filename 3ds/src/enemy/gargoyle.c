/*
 * Gargoyle. The last part of the range also holds the entry points of Triton.
 */
#include "gargoyle.h"
#include "core.h"
#include "graphics.h"
#include "gameplay.h"
#include "structs/ewram.h"
#include "sound.h"
#include "player_core.h"
#include "enemy_common.h"
#include "entity_common.h"
#include "math_anim.h"
#include "obj_gfx.h"
#include "obj_palette.h"
#include "triton.h"
#include "data/data_118B48.h"
#include "hitbox.h"
#include "damage_numbers.h"
#include "entity_hit.h"
#include "constants/songs.h"

u8 Gargoyle_LoadGraphics(struct EwramData_EntityData *entity);
void Gargoyle_DamagePlayerOnContact(struct EwramData_EntityData *entity);
void Gargoyle_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit);

/* States of Triton (entity->state), named after the update function the dispatcher calls. */
enum {
    TRITON_STATE_MOVE = 0,
    TRITON_STATE_ATTACK = 1,
    TRITON_STATE_DEATH = 2,
    TRITON_STATE_DELETE = 3,
    TRITON_STATE_ANIM_ONLY = 4,
};

/* States of Gargoyle (entity->state). */
enum {
    GARGOYLE_STATE_FLY = 0,
    GARGOYLE_STATE_DEATH = 1,
    GARGOYLE_STATE_PREVIEW = 2,
};

/* entity->subState of Gargoyle_UpdateFly */
enum {
    GARGOYLE_FLY_START = 0,
    GARGOYLE_FLY_APPROACH = 1,
    GARGOYLE_FLY_BRAKE = 2,
    GARGOYLE_FLY_RISE = 3,
    GARGOYLE_FLY_LEVEL_OFF = 4,
    GARGOYLE_FLY_RETURN = 5,
};

/* entity->subState of EnemyTritonCreate */
enum {
    TRITON_MOVE_DIVE_WAIT = 10,
};

/**
 * @brief 864A0 | Gargoyle create: like EnemyValkyrieCreate, but GARGOYLE_STATE_PREVIEW when
 * bestiaryPreview is set.
 */
void EnemyGargoyleCreate(struct EwramData_EntityData *entity)
{
    if (!Gargoyle_LoadGraphics(entity))
    {
        EntityDelete(entity);
        return;
    }
    Anim_StartIndexed(entity, 0, 0, 1);
    Anim_Update(entity);
    Enemy_ResetFromTemplate(entity);
    if (gEwramData->gameState.bestiaryPreview)
    {
        entity->state = GARGOYLE_STATE_PREVIEW;
        return;
    }
    entity->spriteLayer = 3;
    if (Anim_GetMaxBoxCount(entity) > 1)
        Hit_EnableContact(entity, 8, Gargoyle_DamagePlayerOnContact, Gargoyle_OnHit);
    else
        Hit_Enable(entity, 8, Gargoyle_DamagePlayerOnContact, Gargoyle_OnHit);
    Entity_UpdateBoxes(entity);
    entity->state = GARGOYLE_STATE_FLY;
}

/* Gargoyle: AI, hit reaction and graphics. */
#define ACCEL(e) ((e)->accelX.whole)
#define MAX_SPEED(e) ((e)->accelY.whole)
/* Gargoyle AI: fly towards a point 64 px above the target, swoop down,
 * glide along and climb back. */
void Gargoyle_UpdateFly(struct EwramData_EntityData *entity)
{
    s32 x, y;
    switch (entity->subState)
    {
    case GARGOYLE_FLY_START:
        entity->flipX = Entity_IsTargetRight(entity);
        entity->velX.whole = entity->flipX ? Q16(0.5) : -Q16(0.5);
        entity->velY.whole = 0;
        ACCEL(entity) = 0x1000;
        MAX_SPEED(entity) = 0x10000;
        entity->timer = 0;
        entity->subState++;
    case GARGOYLE_FLY_APPROACH:
        x = Target_GetX(entity) - entity->posX.whole;
        {
            s32 target = Target_GetY(entity);
            s32 base = entity->posY.whole + 0x400000;
            y = target - base;
        }
        if (x < -0x80000)
        {
            entity->velX.whole -= ACCEL(entity);
            if (entity->velX.whole <= -MAX_SPEED(entity))
                entity->velX.whole = -MAX_SPEED(entity);
        }
        else if (x > 0x80000)
        {
            entity->velX.whole += ACCEL(entity);
            if (entity->velX.whole >= MAX_SPEED(entity))
                entity->velX.whole = MAX_SPEED(entity);
        }
        if (y < -0x80000)
        {
            entity->velY.whole -= ACCEL(entity);
            if (entity->velY.whole <= -MAX_SPEED(entity))
                entity->velY.whole = -MAX_SPEED(entity);
        }
        else if (y > 0x80000)
        {
            entity->velY.whole += ACCEL(entity);
            if (entity->velY.whole >= MAX_SPEED(entity))
                entity->velY.whole = MAX_SPEED(entity);
        }
        if (entity->velX.whole >= 0) entity->flipX = 1;
        else entity->flipX = 0;
        EntityMove(entity);
        if ((s8)--entity->timer <= 0)
        {
            entity->timer = 0;
            if (y > -0x80000 && y < 0x80000 && (x < 0 ? -x : x) < 0x600000)
            {
                entity->subState++;
                Anim_StartIndexed(entity, 3, 0, 0);
            }
        }
        break;
    case GARGOYLE_FLY_BRAKE:
        entity->flipX = Entity_IsTargetRight(entity);
        EntityDampVelocityX(entity, 10);
        EntityDampVelocityY(entity, 10);
        EntityMove(entity);
        if (entity->timer++ > 19)
        {
            entity->subState++;
            entity->timer = 0;
            Anim_StartIndexed(entity, 1, 0, 0);
            ACCEL(entity) = entity->flipX ? 0xC00 : -0xC00;
            MAX_SPEED(entity) = 0x1800;
            PlaySong(SE_DASH);
        }
        break;
    case GARGOYLE_FLY_RISE:
        if (RandomNumberGenerator() % 256 == 0) Anim_StartIndexed(entity, 2, 0, 0);
        EntityAccelerateAndMove(entity, 0x20000);
        if (entity->timer++ > 23)
        {
            entity->subState++;
            entity->timer = 0;
            ACCEL(entity) *= 2;
        }
        break;
    case GARGOYLE_FLY_LEVEL_OFF:
        if (RandomNumberGenerator() % 256 == 0) Anim_StartIndexed(entity, 2, 0, 0);
        EntityAccelerateAndMoveX(entity, 0x20000);
        EntityDampVelocityY(entity, 0x10);
        EntityMoveY(entity);
        if (entity->timer++ > 59)
        {
            entity->subState++;
            entity->timer = 0;
            ACCEL(entity) = 0x1000;
            MAX_SPEED(entity) = 0x18000;
            Anim_StartIndexed(entity, 0, 0, 1);
        }
        break;
    case GARGOYLE_FLY_RETURN:
        x = Target_GetX(entity) - entity->posX.whole;
        {
            s32 target = Target_GetY(entity);
            s32 base = entity->posY.whole + 0x400000;
            y = target - base;
        }
        if (x < -0x80000)
        {
            entity->velX.whole -= ACCEL(entity);
            if (entity->velX.whole <= -MAX_SPEED(entity))
                entity->velX.whole = -MAX_SPEED(entity);
        }
        else if (x > 0x80000)
        {
            entity->velX.whole += ACCEL(entity);
            if (entity->velX.whole >= MAX_SPEED(entity))
                entity->velX.whole = MAX_SPEED(entity);
        }
        if (y < 0)
        {
            entity->velY.whole -= ACCEL(entity);
            if (entity->velY.whole <= -MAX_SPEED(entity))
                entity->velY.whole = -MAX_SPEED(entity);
        }
        else
        {
            entity->subState = GARGOYLE_FLY_APPROACH;
            entity->timer = 20;
            ACCEL(entity) = 0x1000;
            MAX_SPEED(entity) = 0x10000;
        }
        if (entity->velX.whole >= 0) entity->flipX = 1;
        else entity->flipX = 0;
        EntityMove(entity);
        break;
    }
}

/* Gargoyle hit: flash, subtract HP; at 0 HP start falling (GARGOYLE_STATE_DEATH). */
void Gargoyle_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit)
{
    s32 damage = Hit_ResolveDamage(entity, (struct EwramData_EntityData *)attacker, hit, Player_CalculateAttackPower(hit[2]));

    entity->hitFlashTimer = 8;
    {
        u16 hp = entity->hp;
        damage = (s16)damage;
        entity->hp = hp - damage;
    }
    Entity_ShowDamage(entity, (s16)damage, 0);
    if ((s16)entity->hp <= 0)
    {
        Enemy_DropRewards(entity);
        PlaySong(SE_ENEMY_DEATH);
        entity->palette = entity->basePalette;
        entity->timer = 0x28;
        entity->state = GARGOYLE_STATE_DEATH;
        entity->subState = 0;
        entity->accelX.whole = 0;
        entity->accelY.whole = 0x1000;
    }
}
/* Load the Gargoyle graphics; palette 0 for entity type 0x57, else 1. */
u8 Gargoyle_LoadGraphics(struct EwramData_EntityData *entity)
{
    s32 graphics = ObjGfx_LoadResource(sGargoyleGfx, 0);

    if (graphics < 0)
        return 0;
    if (entity->enemyId == ENEMY_ID_GARGOYLE)
        entity->basePalette = ObjPalette_FindOrLoadVariant(sGargoylePalette, 0);
    else
        entity->basePalette = ObjPalette_FindOrLoadVariant(sGargoylePalette, 1);
    Sprite_Attach(entity, sGargoyleSpriteSheet, graphics, entity->basePalette);
    entity->drawFunc = Sprite_DrawEntity;
    return 1;
}

/**
 * @brief 86964 | Same as Enemy_DamagePlayerOnContact.
 */
void Gargoyle_DamagePlayerOnContact(struct EwramData_EntityData *entity)
{
    Entity_DamagePlayerOnContact(entity, 0, 0, 0);
}

/* Gargoyle: dispatch the AI state, a knocked-back state and the display
 * state. */
void EnemyGargoyleUpdate(struct EwramData_EntityData *entity)
{
    struct HitResult result;
    if (Enemy_PreUpdate(entity)) return;
    switch (entity->state)
    {
    case GARGOYLE_STATE_FLY: Gargoyle_UpdateFly(entity); break;
    case GARGOYLE_STATE_DEATH:
        EntityDampVelocityX(entity, 10);
        EntityAccelerateAndMove(entity, 0x30000);
        Enemy_UpdateFragmentDeath(entity);
        break;
    case GARGOYLE_STATE_PREVIEW:
        Anim_Update(entity);
        return;
    }
    Entity_AnimateWithBoxes(entity);
    Enemy_CheckHitPlayer(entity);
}

/* Triton: dispatch movement, attack, death fade and display states. */
void EnemyTritonUpdate(struct EwramData_EntityData *entity)
{
    struct HitResult result;
    if (entity->state != TRITON_STATE_DEATH) Enemy_UpdateHitFlash(entity);
    if (Entity_IsTimeStopped(entity) && entity->state != TRITON_STATE_DEATH)
    {
        Hit_CheckWithPlayer(&result, entity);
        return;
    }
    switch (entity->state)
    {
    case TRITON_STATE_MOVE: Triton_UpdateMove(entity); break;
    case TRITON_STATE_ATTACK: Triton_UpdateAttack(entity); break;
    case TRITON_STATE_DEATH:
        entity->hidden = Entity_GetVisibilityPattern(entity->timer);
        if ((s8)--entity->timer <= 0)
        {
            entity->state = TRITON_STATE_DELETE;
            entity->timer = 10;
            entity->hidden = 1;
        }
        break;
    case TRITON_STATE_DELETE:
        entity->hidden = 1;
        if ((s8)--entity->timer <= 0) entity->deleteRequested = 1;
        break;
    case TRITON_STATE_ANIM_ONLY:
        Anim_Update(entity);
        return;
    }
    Entity_AnimateWithBoxes(entity);
    Enemy_CheckHitPlayer(entity);
}

/* Create the Triton with its spear (Triton_CreateSpear) and contact
 * callbacks. */
void EnemyTritonCreate(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *spear;
    if (!Triton_LoadGraphics(entity))
    {
        EntityDelete(entity);
        return;
    }
    Anim_StartIndexed(entity, 1, 0, 1);
    Anim_Update(entity);
    Enemy_ResetFromTemplate(entity);
    spear = Triton_CreateSpear(entity);
    if (!spear)
    {
        EntityDelete(entity);
        return;
    }
    entity->ext.triton.spear = spear;
    if (gEwramData->gameState.bestiaryPreview)
    {
        entity->state = TRITON_STATE_ANIM_ONLY;
        return;
    }
    if (Anim_GetMaxBoxCount(entity) > 1)
        Hit_EnableContact(entity, 8, Triton_DamagePlayerOnContact, Triton_OnHit);
    else
        Hit_Enable(entity, 8, Triton_DamagePlayerOnContact, Triton_OnHit);
    Entity_UpdateBoxes(entity);
    entity->state = TRITON_STATE_MOVE;
    Entity_SnapToGround(entity);
    entity->subState = TRITON_MOVE_DIVE_WAIT;
}
