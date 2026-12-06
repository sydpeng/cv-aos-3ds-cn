/*
 * Ripper: body and projectiles.
 */
#include "core.h"
#include "graphics.h"
#include "structs/ewram.h"
#include "sound.h"
#include "gameplay.h"
#include "player_core.h"
#include "enemy_common.h"
#include "entity_common.h"
#include "hitbox.h"
#include "math_anim.h"
#include "obj_palette.h"
#include "data/data_118B48.h"
#include "damage_numbers.h"
#include "entity_hit.h"
#include "entity_motion.h"
#include "bg_and_collision.h"
#include "constants/hit_flags.h"
#include "constants/songs.h"

void Ripper_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit);
void Ripper_UpdateMovement(struct EwramData_EntityData *entity);
void Ripper_UpdateDeath(struct EwramData_EntityData *entity);
struct EwramData_EntityData *Ripper_CreateProjectile(struct EwramData_EntityData *owner);
void RipperProjectile_Update(struct EwramData_EntityData *);
void RipperProjectile_DamagePlayerOnContact(struct EwramData_EntityData *entity);
void RipperProjectile_OnHit(struct EwramData_EntityData *entity);

/* States of Ripper (entity->state), named after the update function the dispatcher calls. */
enum {
    RIPPER_STATE_MOVEMENT = 1,
    RIPPER_STATE_FALL = 2,
    RIPPER_STATE_PREVIEW = 3,
    RIPPER_STATE_DEATH = 255,
};

/* entity->subState of Ripper_UpdateMovement */
enum {
    RIPPER_MOVEMENT_START = 0,
    RIPPER_MOVEMENT_CARRIED = 1,
    RIPPER_MOVEMENT_FALL = 2,
    RIPPER_MOVEMENT_LAND = 3,
    RIPPER_MOVEMENT_CHOOSE_HOP = 4,
    RIPPER_MOVEMENT_HOP = 5,
    RIPPER_MOVEMENT_HOP_HIGH = 6,
};

/* entity->subState of Ripper_UpdateDeath */
enum {
    RIPPER_DEATH_START = 0,
    RIPPER_DEATH_NOTIFY_SPAWNER = 1,
    RIPPER_DEATH_WAIT = 2,
};

/* States of RipperProjectile (entity->state). */
enum {
    RIPPER_PROJECTILE_STATE_INIT = 0,
    RIPPER_PROJECTILE_STATE_SET_SPEED = 1,
    RIPPER_PROJECTILE_STATE_PLACE = 2,
    RIPPER_PROJECTILE_STATE_THROW = 3,
    RIPPER_PROJECTILE_STATE_FLY = 4,
    RIPPER_PROJECTILE_STATE_FALL = 5,
    RIPPER_PROJECTILE_STATE_VANISH = 6,
};

void EnemyRipperCreate(struct EwramData_EntityData *entity)
{
    void *palette = sFleamanRipperPalette;
    void *sprites = sFleamanRipperSpriteSheet;
    void *graphics = sFleamanRipperGfx;
    if (!Entity_LoadGraphics(entity, graphics, palette, 1, sprites))
    {
        EntityDelete(entity);
        return;
    }
    Anim_StartIndexed(entity, 0, 0, 1);
    Anim_Update(entity);
    Enemy_ResetFromTemplate(entity);
    if (gEwramData->gameState.bestiaryPreview)
    {
        entity->state = RIPPER_STATE_PREVIEW;
        entity->stage = 0;
        entity->subState = 0;
        return;
    }
    entity->state = RIPPER_STATE_MOVEMENT;
    entity->stage = 0;
    entity->subState = 0;
    if ((entity->spawnParam0 & entity->spawnParam1) == 0xFF)
        entity->ext.ripper.airborne = 1;
    else entity->ext.ripper.airborne = 0;
    Entity_EnableBoxes(entity, Enemy_OnContact, Ripper_OnHit);
    if ((u8)entity->ext.ripper.airborne != 1) Entity_SnapToGround(entity);
}

/**
 * @brief C2558 | Same as EnemyFleamanUpdate.
 */
void EnemyRipperUpdate(struct EwramData_EntityData *entity)
{
    struct HitResult result;

    if (entity->state == RIPPER_STATE_PREVIEW)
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
    if (entity->state != RIPPER_STATE_DEATH)
        Enemy_UpdateHitFlash(entity);
    if (Entity_IsTimeStopped(entity) && entity->state != RIPPER_STATE_DEATH)
    {
        Hit_CheckWithPlayer(&result, entity);
        return;
    }
    if (entity->hitFlashTimer && entity->state != RIPPER_STATE_FALL && entity->state != RIPPER_STATE_DEATH)
    {
        Hit_CheckWithPlayer(&result, entity);
        return;
    }
    switch (entity->state)
    {
        case RIPPER_STATE_MOVEMENT:
            Ripper_UpdateMovement(entity);
            break;
        case RIPPER_STATE_DEATH:
            Ripper_UpdateDeath(entity);
            break;
    }
    Entity_AnimateWithBoxes(entity);
    if (entity->state != RIPPER_STATE_DEATH)
        Hit_CheckWithPlayer(&result, entity);
}

/**
 * @brief Alive state (1): handle carried release and random target-relative
 * hops. Near the jump apex, select a throwing animation and create a projectile
 * at its event.
 */
void Ripper_UpdateMovement(struct EwramData_EntityData *entity)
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
    case RIPPER_MOVEMENT_START:
        entity->spriteLayer = 0x14;
        Anim_StartIndexed(entity, 0, 0, 1);
        entity->ext.ripper.anim = 0;
        {
            entity->velX.whole = Q16(0.5);
            if (!entity->flipX)
                entity->velX.whole = -entity->velX.whole;
        }
        st = entity->ext.ripper.airborne;
        if (st != 1)
            st = 4;
        entity->subState = st;
    case RIPPER_MOVEMENT_CARRIED:
        entity->velY.whole = Q16(0.125);
        entity->accelY.whole = Q16(0.125);
        if (link != NULL)
            break;
        entity->subState++;
        break;
    case RIPPER_MOVEMENT_FALL:
        if (entity->ext.ripper.anim != 3)
        {
            Anim_StartIndexed(entity, 3, 0, 1);
            entity->ext.ripper.anim = 3;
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
    case RIPPER_MOVEMENT_LAND:
        entity->animTimer = 0;
        entity->animStep = 0;
        entity->animFlags |= ANIM_FLAG_PAUSED;
        if (++entity->timer > 0xF)
        {
            entity->subState++;
            Anim_StartIndexed(entity, 0, 0, 1);
            entity->ext.ripper.anim = 0;
        }
        break;
    case RIPPER_MOVEMENT_CHOOSE_HOP:
        entity->posX.whole += entity->velX.whole;
        if (Entity_GetTargetDistanceX(entity) > 0)
            entity->flipX = 0;
        else
            entity->flipX = 1;
        switch (RandomNumberGenerator() % 6)
        {
        case 0: case 1: case 2: default:
            entity->velX.whole = 0xD000;
            entity->velY.whole = -Q16(3);
            entity->accelY.whole = Q16(0.625);
            Anim_StartIndexed(entity, 0, 0, 1);
            st = 6;
            break;
        case 3:
            entity->velX.whole = Q16(1.625);
            entity->velY.whole = -Q16(3);
            entity->accelY.whole = 0x2800;
            Anim_StartIndexed(entity, 3, 0, 1);
            entity->ext.ripper.anim = 3;
            entity->animFlags |= ANIM_FLAG_PAUSED;
            st = 5;
            break;
        case 4:
            entity->velX.whole = 0xD000;
            entity->velY.whole = -Q16(3);
            entity->accelY.whole = 0x1400;
            Anim_StartIndexed(entity, 3, 0, 1);
            entity->ext.ripper.anim = 3;
            entity->animFlags |= ANIM_FLAG_PAUSED;
            st = 5;
            break;
        }
        entity->subState = st;
        if (!entity->flipX)
            entity->velX.whole = -entity->velX.whole;
        {
            s32 dist = Entity_GetTargetDistanceX(entity);
            if (dist < 0)
                dist = -dist;
            if (dist <= 0x3F)
            {
                s16 p = entity->posX.part16.integer;
                if ((u32)(p - entity->velX.part16.integer - 1) <= 0xEE)
                    entity->velX.whole = -entity->velX.whole;
            }
        }
        break;
    case RIPPER_MOVEMENT_HOP:
    case RIPPER_MOVEMENT_HOP_HIGH:
        entity->posX.whole += entity->velX.whole;
        entity->posY.whole += entity->velY.whole;
        entity->velY.whole += entity->accelY.whole;
        if (entity->subState == RIPPER_MOVEMENT_HOP)
        {
            if (entity->ext.ripper.anim == 3)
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
            if (entity->ext.ripper.anim == 1)
            {
                if (entity->animStep == 3 && entity->animTimer == 0)
                {
                    Anim_StartIndexed(entity, 3, 0, 1);
                    entity->ext.ripper.anim = 3;
                }
                if (entity->animStep == 2 && entity->animTimer == 0 && entity->ext.ripper.thrown != 0)
                {
                    Ripper_CreateProjectile(entity);
                    entity->ext.ripper.thrown = 0;
                }
            }
            if (entity->ext.ripper.anim == 3 && RandomNumberGenerator() % 3 == 0
                && (u32)(entity->velY.whole + 0x1FFF) <= 0x3FFE
                && entity->ext.ripper.thrown == 0)
            {
                entity->ext.ripper.thrown = 1;
                Anim_StartIndexed(entity, 1, 0, 0);
                entity->ext.ripper.anim = 1;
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
            if (entity->subState == RIPPER_MOVEMENT_HOP)
            {
                entity->animTimer = 0;
                entity->animStep = 0;
            }
            entity->subState = RIPPER_MOVEMENT_CHOOSE_HOP;
        }
        break;
    }
}

/**
 * @brief Death state (0xFF): drop rewards, restore the palette and update the
 * linked spawner count once, then run fragment death. Same as
 * Fleaman_UpdateDeath.
 */
void Ripper_UpdateDeath(struct EwramData_EntityData *entity)
{
    switch (entity->subState)
    {
        case RIPPER_DEATH_START:
            PlaySong(0x72);
            Enemy_DropRewards(entity);
            Anim_StartIndexed(entity, 2, 0, 1);
            entity->ext.ripper.anim = 2;
            entity->palette = entity->basePalette;
            entity->timer = 0x32;
            entity->state = RIPPER_STATE_DEATH;
            entity->velX.whole = 0;
            entity->accelX.whole = 0;
            entity->velY.whole = 0;
            entity->accelY.whole = Q16(0.125);
            entity->subState = 1;
        case RIPPER_DEATH_NOTIFY_SPAWNER:
            if (entity->ext.altairDrop.count)
            {
                struct EwramData_EntityData *spawner = &gEwramData->entityData[entity->ext.altairDrop.spawnerIndex];

                spawner->ext.altairDrop.count--;
            }
            entity->subState = RIPPER_DEATH_WAIT;
        case RIPPER_DEATH_WAIT:
            break;
    }
    Enemy_UpdateFragmentDeathWithSpread(entity, 0xF, 0x80000, 0x60000);
}

/**
 * @brief Create and initialize the thrown projectile with owner pointer,
 * seven-eighths owner damage and hit callbacks. Return the child or NULL.
 * Preserve initialization after a failed graphics load and EntityDelete.
 */
struct EwramData_EntityData *Ripper_CreateProjectile(struct EwramData_EntityData *owner)
{
    /* the original loads the graphics pointers before the create call */
    u8 *gfx2 = sFleamanRipperPalette;
    u8 *gfx3 = sFleamanRipperSpriteSheet;
    u8 *gfx1 = sFleamanRipperGfx;
    struct EwramData_EntityData *e = EntityCreateInRange(ENTITY_SLOT_OBJECT_FIRST, ENTITY_SLOT_OBJECT_LAST, RipperProjectile_Update);

    if (e != NULL)
    {
        if (!Entity_LoadGraphics(e, gfx1, gfx2, 1, gfx3))
            EntityDelete(e);
        e->ext.ripperProjectile.owner = owner;
        e->attack = owner->attack - (owner->attack >> 3);
        e->scrollWithBg = 1;
        e->animFrame = 0xB;
        Hit_Enable(e, 10, RipperProjectile_DamagePlayerOnContact, RipperProjectile_OnHit);
        HitBox_SetAttackRaw(e, HITBOX(-4, -4, 8, 8));
        HitBox_SetBodyRaw(e, HITBOX(-4, -4, 8, 8));
        e->hit.flags &= ~HIT_NO_DAMAGE;
        e->hit.flags &= ~HIT_NO_ATTACK;
    }
    return e;
}

/**
 * @brief Place the projectile relative to its owner and accelerate it
 * horizontally. Hit RIPPER_PROJECTILE_STATE_FALL falls; contact RIPPER_PROJECTILE_STATE_VANISH counts down to removal.
 * Keep collision checks during stun/time stop and the timer-underflow test.
 */
void RipperProjectile_Update(struct EwramData_EntityData *entity)
{
    struct HitResult result;
    struct EwramData_EntityData *owner = entity->ext.ripperProjectile.owner;

    Enemy_UpdateHitFlash(entity);
    if (Entity_IsTimeStopped(entity) != 0 && entity->state != RIPPER_PROJECTILE_STATE_FALL && entity->state != RIPPER_PROJECTILE_STATE_VANISH)
    {
        Hit_CheckWithPlayer(&result, entity);
        return;
    }
    if (entity->hitFlashTimer != 0 && entity->state != RIPPER_PROJECTILE_STATE_PLACE && entity->state != RIPPER_PROJECTILE_STATE_FALL
        && entity->state != RIPPER_PROJECTILE_STATE_VANISH)
    {
        Hit_CheckWithPlayer(&result, entity);
        return;
    }
    switch (entity->state)
    {
    case RIPPER_PROJECTILE_STATE_INIT:
        entity->state++;
    case RIPPER_PROJECTILE_STATE_SET_SPEED:
        entity->velX.whole = Q16(3);
        entity->velY.whole = 0;
        entity->accelX.whole = 0x50;
        entity->accelY.whole = 0;
        entity->state++;
    case RIPPER_PROJECTILE_STATE_PLACE:
        entity->flipX = owner->flipX;
        if (entity->flipX)
            entity->posX.whole += 0xC0000 + owner->posX.whole;
        else
            entity->posX.whole += -0xC0000 + owner->posX.whole;
        entity->posY.whole += -0xC0000 + owner->posY.whole;
        entity->state++;
    case RIPPER_PROJECTILE_STATE_THROW:
        if (!entity->flipX)
        {
            entity->velX.whole = -entity->velX.whole;
            entity->accelX.whole = -entity->accelX.whole;
        }
        PlaySong(SE_THROW);
        entity->state++;
    case RIPPER_PROJECTILE_STATE_FLY:
        entity->velX.whole += entity->accelX.whole;
        entity->posX.whole += entity->velX.whole;
        break;
    case RIPPER_PROJECTILE_STATE_FALL:
        if (entity->subState == 0)
        {
            entity->accelX.whole = 0;
            entity->velX.whole = 0;
            entity->velY.whole = Q16(0.5);
            entity->accelY.whole = 0x1000;
            entity->subState++;
            entity->stage = 0;
        }
        entity->velY.whole += entity->accelY.whole;
        entity->posY.whole += entity->velY.whole;
        break;
    case RIPPER_PROJECTILE_STATE_VANISH:
        if (entity->subState == 0)
        {
            entity->accelY.whole = 0;
            entity->accelX.whole = 0;
            entity->velY.whole = 0;
            entity->timer = 5;
            entity->subState++;
            entity->stage = 0;
        }
        if (--entity->timer == 0xFF)
            entity->deleteRequested = 1;
        break;
    }
    Hit_CheckWithPlayer(&result, entity);
    if (!Entity_IsInRect(entity, (s16)(-0x80), (s16)(-0x40), 0x1F0, 0x120))
        entity->deleteRequested = 1;
}

/**
 * @brief Apply stored contact damage with zero effect type/flags, set hit
 * flash and hit flags 2/4, then enter timed removal RIPPER_PROJECTILE_STATE_VANISH.
 */
void RipperProjectile_DamagePlayerOnContact(struct EwramData_EntityData *entity)
{
    struct PlayerContactDamage contactDamage;

    contactDamage.attack = entity->attack;
    contactDamage.attributes = 0;
    contactDamage.unused = 0;
    contactDamage.reaction = 0;
    contactDamage.sourceX = entity->posX.whole;
    contactDamage.sourceY = entity->posY.whole;
    Player_ApplyContactDamage(&contactDamage);
    entity->hitFlashTimer = 8;
    entity->hit.flags |= HIT_NO_DAMAGE;
    entity->hit.flags |= HIT_NO_ATTACK;
    entity->state = RIPPER_PROJECTILE_STATE_VANISH;
    entity->stage = 0;
    entity->subState = 0;
}

/**
 * @brief Resolve and display damage with hit flash; subtract signed damage from
 * HP and begin the death helper immediately on defeat. Same as Fleaman_OnHit.
 */
void Ripper_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit)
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
        Ripper_UpdateDeath(entity);
    }
}

/**
 * @brief Play the hit sound, set hit flash and flags 2/4, and enter falling
 * RIPPER_PROJECTILE_STATE_FALL with substate counters reset. This callback belongs to the
 * Ripper projectile, not Ghost Dancer.
 */
void RipperProjectile_OnHit(struct EwramData_EntityData *entity)
{
    entity->hitFlashTimer=8;
    PlaySong(0x13A);
    entity->hit.flags|=HIT_NO_DAMAGE;
    entity->hit.flags|=HIT_NO_ATTACK;
    entity->state=RIPPER_PROJECTILE_STATE_FALL;
    entity->stage=0;
    entity->subState=0;
}
