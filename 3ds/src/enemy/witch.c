/*
 * Witch: states, orbit particles, attacks.
 * The attack part calls Witch_SpawnOrbitParticles with an s16 phase (alias Witch_SpawnOrbitParticlesSigned).
 */
#include "witch.h"
#include "core.h"
#include "graphics.h"
#include "macros.h"
#include "player_core.h"
#include "sound.h"
#include "gameplay.h"
#include "structs/ewram.h"
#include "enemy_common.h"
#include "entity_common.h"
#include "hitbox.h"
#include "math_anim.h"
#include "oam.h"
#include "obj_palette.h"
#include "effects.h"
#include "data/data_118B48.h"
#include "math_inline.h"
#include "damage_numbers.h"
#include "entity_hit.h"
#include "constants/hit_flags.h"
#include "constants/songs.h"
#include "constants/entity_states.h"
#include "entity_position.h"

/* Witch homing motion and orbiting particle. */
#define ABS_MOTION(v) ((v) < 0 ? -(v) : (v))

extern void Witch_SpawnGroundProjectile(struct EwramData_EntityData *, s32, s32, s32);

/* The same function declared with an s16 phase (the attack part sign-extends it). */
extern void Witch_SpawnOrbitParticlesSigned(struct EwramData_EntityData *entity, s16 phase) asm("Witch_SpawnOrbitParticles");

void WitchSpell_DamagePlayerOnContact(struct EwramData_EntityData *);
void Witch_OnHit(struct EwramData_EntityData *, s32, u16 *);

/* States of Witch (entity->state), named after the update function the dispatcher calls. */
enum {
    WITCH_STATE_WAIT = 0,
    WITCH_STATE_CAST = 1,
    WITCH_STATE_CHARGE = 2,
    WITCH_STATE_DEATH = 3,
    WITCH_STATE_ANIM_ONLY = 4,
};

/* States of WitchSpell (entity->state). */
enum {
    WITCH_SPELL_STATE_INIT = 0,
    WITCH_SPELL_STATE_GROW = 1,
    WITCH_SPELL_STATE_STEER = 2,
    WITCH_SPELL_STATE_FLY = 3,
    WITCH_SPELL_STATE_DELETE = 4,
};

/* States of WitchTrail (entity->state). */
enum {
    WITCH_TRAIL_STATE_INIT = 0,
    WITCH_TRAIL_STATE_MOVE = 1,
    WITCH_TRAIL_STATE_FADE = 2,
};

/* States of WitchCastEffect (entity->state). */
enum {
    WITCH_CAST_EFFECT_STATE_INIT = 0,
    WITCH_CAST_EFFECT_STATE_APPEAR = 1,
    WITCH_CAST_EFFECT_STATE_ACTIVE = 2,
    WITCH_CAST_EFFECT_STATE_FADE = 3,
};

/* States of StudentWitch (entity->state). */
enum {
    STUDENT_WITCH_STATE_DEATH = 4,
};

/* entity->subState of Witch_UpdateCast */
enum {
    WITCH_CAST_START = 0,
    WITCH_CAST_HOVER = 1,
    WITCH_CAST_APPROACH = 2,
    WITCH_CAST_TURN = 3,
    WITCH_CAST_RAISE = 4,
    WITCH_CAST_CAST = 5,
    WITCH_CAST_END = 6,
};

/* entity->subState of Witch_UpdateCharge */
enum {
    WITCH_CHARGE_START = 0,
    WITCH_CHARGE_SLIDE_BACK = 1,
    WITCH_CHARGE_DIVE = 2,
    WITCH_CHARGE_BRAKE = 3,
};

/* entity->subState of Witch_UpdateDeath */
enum {
    WITCH_DEATH_START = 0,
    WITCH_DEATH_PARTICLES = 1,
    WITCH_DEATH_BURST = 2,
};

/**
 * @brief Steer toward stored room coordinates with damping and bounded
 * speed. Return nonzero when both pre-move deltas are within 0x7FFFF.
 */
s32 WitchSpell_MoveTowardStoredPoint(struct EwramData_EntityData *entity)
{
    struct BgLayerState *bg = (struct BgLayerState *)((u8 *)gEwramData + OFFSET_OF(struct EwramData, bgInfo[1]));
    s32 dx = entity->ext.witchSpell.targetX - (entity->posX.whole + bg->xPos.whole);
    s32 dy = entity->ext.witchSpell.targetY - (entity->posY.whole + bg->yPos.whole);
    if (dx > 0x40000) entity->accelX.whole = 0x1000;
    else if (dx < -0x40000) entity->accelX.whole = -0x1000;
    else entity->accelX.whole = 0;
    if (dy > 0x40000) entity->accelY.whole = 0x1000;
    else if (dy < -0x40000) entity->accelY.whole = -0x1000;
    else entity->accelY.whole = 0;
    EntityDampVelocityX(entity, 0x20);
    EntityDampVelocityY(entity, 0x20);
    EntityAccelerateAndMove(entity, 0x28000);
    if (ABS_MOTION(dx) <= 0x7FFFF && ABS_MOTION(dy) <= 0x7FFFF) return 1;
    return 0;
}

/**
 * @brief Animate a particle around a scrolling center with shrinking radius
 * and changing phase; remove after its countdown. Preserve signed truncation.
 */
void WitchOrbitParticle_Update(struct EwramData_EntityData *entity)
{
    struct BgLayerState *bg;
    s16 radius;
    s32 radiusValue;
    s32 value;
    s32 product;
    switch (entity->state)
    {
    case OBJ_STATE_INIT:
        if (!Entity_LoadGraphics(entity, sWitchGfx, sWitchPalette, 0, sWitchSpriteSheet))
        {
            EntityDelete(entity);
            return;
        }
        Anim_StartIndexed(entity, 0xD, 0, 0);
        entity->spriteLayer = 3;
        entity->timer = 0x20;
        entity->ext.witchOrbit.radius = 0x500000;
        entity->state++;
        /* fall through */
    case OBJ_STATE_ACTIVE:
        bg = (struct BgLayerState *)((u8 *)gEwramData + OFFSET_OF(struct EwramData, bgInfo[1]));
        entity->accelX.whole -= bg->xVel.whole;
        entity->accelY.whole -= bg->yVel.whole;
        radiusValue = entity->ext.witchOrbit.radius;
        if (radiusValue < 0) radiusValue = -((-radiusValue) >> 16) << 16;
        radius = (u32)radiusValue >> 16;
        value = Cos((s16)entity->ext.witchOrbit.angle);
        radius = (s16)radius;
        product = radius * value;
        value = product;
        entity->posX.whole = entity->accelX.whole + value;
        value = Sin((s16)entity->ext.witchOrbit.angle);
        product = radius * value;
        value = product;
        entity->posY.whole = entity->accelY.whole + value;
        entity->velX.whole -= 0x2800;
        entity->ext.witchOrbit.radius += entity->velX.whole;
        entity->ext.witchOrbit.angle += entity->ext.witchOrbit.spin;
        Anim_Update(entity);
        if (entity->timer != 0)
        {
            if (entity->timer == 0x10) entity->drawSkip = 1;
            entity->timer--;
        }
        else EntityDelete(entity);
        break;
    }
}

/**
 * @brief Spawn up to two orbit particles at phases separated by 0x2000,
 * with the center and rotation direction mirrored by facing.
 */
void Witch_SpawnOrbitParticles(struct EwramData_EntityData *entity, u16 phase)
{
    s32 count = 2;
    struct EwramData_EntityData *child;
    for (;;)
    {
        child = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, WitchOrbitParticle_Update);
        if (child != NULL)
        {
            child->accelX.part16.integer = entity->posX.part16.integer;
            child->accelY.part16.integer = entity->posY.part16.integer - 0x10;
            child->ext.witchOrbit.spin = 0xFC00;
            child->flipX = entity->flipX;
            if (child->flipX)
            {
                child->ext.witchOrbit.spin = -child->ext.witchOrbit.spin;
                child->accelX.part16.integer += 0x20;
            }
            else child->accelX.part16.integer -= 0x20;
            child->ext.witchOrbit.angle = phase;
            phase = (((u32)phase << 16) + 0x20000000) >> 16;
            if (--count == 0) break;
        }
        else break;
    }
}

/**
 * @brief Animate and move a spell trail particle, enable drawSkip after the
 * first countdown, then remove after the second.
 */
void WitchSpellTrailParticle_Update(struct EwramData_EntityData *entity)
{
    s32 timer;
    switch (entity->state)
    {
    case WITCH_TRAIL_STATE_INIT:
        if (!Entity_LoadGraphics(entity, sWitchGfx, sWitchPalette, 0, sWitchSpriteSheet))
        {
            EntityDelete(entity);
            return;
        }
        Anim_StartIndexed(entity, 0xE, 0, 0);
        entity->spriteLayer = 3;
        entity->timer = 6;
        entity->state++;
        /* fall through */
    case WITCH_TRAIL_STATE_MOVE:
        EntityAccelerateAndMove(entity, 0x80000);
        timer = entity->timer;
        if (timer != 0)
        {
            entity->timer = timer - 1;
            break;
        }
        entity->drawSkip = 1;
        entity->timer = 4;
        entity->state++;
        /* fall through */
    case WITCH_TRAIL_STATE_FADE:
        EntityAccelerateAndMove(entity, 0x80000);
        timer = entity->timer;
        if (timer == 0)
        {
            EntityDelete(entity);
            return;
        }
        entity->timer = timer - 1;
        break;
    }
    Anim_Update(entity);
}

/**
 * @brief Allocate an affine spell sprite, grow it, steer toward a sampled
 * target point, then continue moving. Emit trail particles and release
 * the affine slot on removal; contact applies the spell damage callback.
 */
void WitchSpell_Update(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *parent = &gEwramData->entityData[entity->ext.witchSpell.ownerIndex];
    struct EwramData_EntityData *child;
    struct BgLayerState *bg;
    struct HitResult result;
    u16 affine;
    s16 offset;
    s32 timer;
    s32 random;
    switch (entity->state)
    {
    case WITCH_SPELL_STATE_INIT:
        if (!Entity_LoadGraphics(entity, sWitchGfx, sWitchPalette, 0, sWitchSpriteSheet))
        {
            EntityDelete(entity);
            return;
        }
        affine = ObjAffine_Alloc(1);
        if ((s16)affine < 0)
        {
            EntityDelete(entity);
            return;
        }
        entity->affineIndex = affine;
        entity->affine = 1;
        entity->spriteLayer = 3;
        Anim_StartIndexed(entity, 4, 0, 1);
        Hit_Enable(entity, 8, WitchSpell_DamagePlayerOnContact, 0);
        HitBox_SetBodyRaw(entity, HITBOX(-16, -16, 32, 32));
        HitBox_SetAttackRaw(entity, HITBOX(-16, -16, 32, 32));
        entity->hit.flags |= HIT_NO_DAMAGE;
        offset = 0xFFE0;
        entity->velX.whole = -Q16(1.5);
        entity->ext.witchSpell.spin = 0xFD00;
        if (entity->flipX)
        {
            entity->velX.whole = -entity->velX.whole;
            offset = 0x20;
            entity->ext.witchSpell.spin = -entity->ext.witchSpell.spin;
        }
        {
            entity->posX.part16.integer = Pos_AddOffset(&parent->posX.part16.integer, offset);
        }
        entity->posY.part16.integer = (u16)parent->posY.part16.integer - 0x10;
        PlaySong(0x12A);
        entity->state = WITCH_SPELL_STATE_GROW;
        /* fall through */
    case WITCH_SPELL_STATE_GROW:
        if (entity->ext.witchSpell.scale <= 0xFFFF) entity->ext.witchSpell.scale += 0x2000;
        else
        {
            s32 targetX = Target_GetX(entity);
            bg = (struct BgLayerState *)((u8 *)gEwramData + OFFSET_OF(struct EwramData, bgInfo[1]));
            entity->ext.witchSpell.targetX = bg->xPos.whole + targetX;
            {
                s32 targetY = Target_GetY(entity);
                bg = (struct BgLayerState *)((u8 *)gEwramData + OFFSET_OF(struct EwramData, bgInfo[1]));
                entity->ext.witchSpell.targetY = bg->yPos.whole + targetY - 0x100000;
            }
            entity->ext.witchSpell.delay = 0x20;
            entity->state = WITCH_SPELL_STATE_STEER;
        }
        break;
    case WITCH_SPELL_STATE_STEER:
        if (WitchSpell_MoveTowardStoredPoint(entity)) entity->state = WITCH_SPELL_STATE_FLY;
        if (entity->ext.witchSpell.delay != 0) entity->ext.witchSpell.delay--;
        else entity->state = WITCH_SPELL_STATE_FLY;
        break;
    case WITCH_SPELL_STATE_FLY:
        EntityMoveX(entity);
        EntityMoveY(entity);
        break;
    case WITCH_SPELL_STATE_DELETE:
        ObjAffine_Free(entity->affineIndex);
        EntityDelete(entity);
        return;
    }
    Hit_CheckWithPlayer(&result, entity);
    if (EntityIsOutsideScreen(entity, 3)) entity->state = WITCH_SPELL_STATE_DELETE;
    timer = entity->timer;
    timer++;
    entity->timer = timer;
    if (!(timer & 1))
    {
        child = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, WitchSpellTrailParticle_Update);
        if (child != NULL)
        {
            {
                s32 offsetX = RandomSigned(0x20) << 16;
                s32 x = entity->posX.whole;
                x += offsetX;
                child->posX.whole = x;
            }
            {
                s32 offsetY = RandomSigned(0x20) << 16;
                s32 y = entity->posY.whole;
                y += offsetY;
                child->posY.whole = y;
            }
            random = RandomSigned(0x8000);
            child->velX.whole = entity->velX.whole / 4 + random;
            random = RandomSigned(0x2000);
            {
                s32 speed = entity->velY.whole / 1024;
                speed -= 0x14000;
                random += speed;
                child->velY.whole = random;
            }
            child->accelX.whole = -child->velX.whole / 64;
            child->accelY.whole = -child->velY.whole / 64;
        }
    }
    ObjAffine_Set((s16)entity->ext.witchSpell.angle, entity->ext.witchSpell.scale, entity->ext.witchSpell.scale, entity->flipX, 0, entity->affineIndex);
    Anim_Update(entity);
    entity->ext.witchSpell.angle += entity->ext.witchSpell.spin;
}

/**
 * @brief Follow the owner during its casting flag, with timed drawSkip
 * transitions. Begin removal when that flag clears or the owner dies.
 */
void WitchCastEffect_Update(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *parent = &gEwramData->entityData[entity->ext.witchSpell.ownerIndex];
    s32 timer;
    switch (entity->state)
    {
    case WITCH_CAST_EFFECT_STATE_INIT:
        if (!Entity_LoadGraphics(entity, sWitchGfx, sWitchPalette, 0, sWitchSpriteSheet))
        {
            EntityDelete(entity);
            return;
        }
        entity->spriteLayer = 3;
        Anim_StartIndexed(entity, 5, 0, 1);
        entity->objMode = 1;
        entity->drawSkip = 1;
        entity->timer = 0x10;
        entity->state = WITCH_CAST_EFFECT_STATE_APPEAR;
        /* fall through */
    case WITCH_CAST_EFFECT_STATE_APPEAR:
        if (entity->timer != 0) entity->timer--;
        else
        {
            entity->drawSkip = 0;
            entity->state = WITCH_CAST_EFFECT_STATE_ACTIVE;
        }
        break;
    case WITCH_CAST_EFFECT_STATE_ACTIVE:
        if (!(parent->ext.witch.flags & WITCH_FLAG_CASTING))
        {
            entity->state = WITCH_CAST_EFFECT_STATE_FADE;
            entity->timer = 0x10;
        }
        break;
    case WITCH_CAST_EFFECT_STATE_FADE:
        entity->drawSkip = 1;
        timer = entity->timer;
        if (timer == 0)
        {
            EntityDelete(entity);
            return;
        }
        entity->timer = timer - 1;
        break;
    }
    Anim_Update(entity);
    if (entity->state <= WITCH_CAST_EFFECT_STATE_ACTIVE)
    {
        if (parent->state == WITCH_STATE_DEATH)
        {
            entity->state = WITCH_CAST_EFFECT_STATE_FADE;
            entity->timer = 0x10;
        }
        else
        {
            entity->flipX = parent->flipX;
            entity->posX.whole = parent->posX.whole;
            entity->posY.whole = parent->posY.whole;
        }
    }
}

/**
 * @brief Load and move an animation-13 particle; delete on animation
 * completion.
 */
void WitchMovementParticle_Update(struct EwramData_EntityData *entity)
{
    switch (entity->state)
    {
    case OBJ_STATE_INIT:
        if (!Entity_LoadGraphics(entity, sWitchGfx, sWitchPalette, 0, sWitchSpriteSheet))
        {
            EntityDelete(entity);
            return;
        }
        Anim_StartIndexed(entity, 0xD, 0, 0);
        entity->spriteLayer = 0x11;
        entity->timer = 8;
        entity->state++;
        /* fall through */
    case OBJ_STATE_ACTIVE:
        EntityAccelerateAndMove(entity, 0x80000);
        if (Anim_Update(entity) == 3) EntityDelete(entity);
        break;
    }
}

/**
 * @brief Spawn a movement particle at a randomized mirrored offset, with
 * velocity and acceleration derived from the owner velocity.
 */
void Witch_SpawnMovementParticle(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *child = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, WitchMovementParticle_Update);
    s16 offset;
    s32 random;
    if (child != NULL)
    {
        offset = 0x10;
        if (entity->flipX) offset = -offset;
        {
            s32 randomX = RandomSigned(4);
            child->posX.part16.integer = Pos_AddOffset(&entity->posX.part16.integer, offset) + randomX;
        }
        child->posY.part16.integer = Pos_AddRandom(&entity->posY.part16.integer, RandomSigned(4) - 4);
        child->velX.whole = -entity->velX.whole / 2;
        random = RandomSigned(8);
        child->velY.whole = -entity->velY.whole / 4 + (random << 14);
        child->accelX.whole = -entity->velX.whole / 64;
        child->accelY.whole = -entity->velY.whole / 64;
        child->scrollWithBg = 1;
    }
}

/* Witch activation and attack selection. */

#define ABS(x) ((x) < 0 ? -(x) : (x))

/**
 * @brief Wait state (0): activate near the target on an animation boundary.
 * Choose charge when facing and height tests plus randomness allow it;
 * otherwise enter the spell approach state.
 */
void Witch_UpdateWait(struct EwramData_EntityData *entity)
{
    s32 width = 160;
    s32 height = 220;

    if (entity->ext.witch.flags & WITCH_FLAG_WAIT_SET)
    {
        height += 180;
        width = 240;
    }
    if (entity->animStep == 0 && entity->animTimer == 0 && Target_IsNearEntity(entity, height, width))
    {
        s32 facing;
        s32 left;
        s32 t;
        s32 x;
        s16 *px;

        entity->ext.witch.flags |= WITCH_FLAG_WAIT_SET;
        facing = entity->flipX;
        px = &entity->posX.part16.integer;
        t = Target_GetPixelX(entity);
        x = *px;
        left = (s16)t;
        if (x >= left)
            left = 0;
        else
            left = 1;
        if (facing == left
            && (RandomNumberGenerator() & 2)
            && ABS((s16)Target_GetPixelY(entity) - 0x30 - entity->posY.part16.integer) < 0x20)
        {
            entity->state = WITCH_STATE_CHARGE;
            entity->stage = 0;
            entity->subState = 0;
        }
        else
        {
            entity->state = WITCH_STATE_CAST;
            entity->stage = 0;
            entity->subState = 0;
        }
    }
}

/* Witch_UpdateCast. */

#undef ABS
#define ABSM(x) ((x) < 0 ? -(x) : (x))
#define TIMER entity->ext.witchCast.timer
#define STEER(f, d) \
    if ((d) > 0x40000) \
        f = 0x1000; \
    else if ((d) < -0x40000) \
        f = -0x1000; \
    else \
        f = 0;

static inline s32 Home(struct EwramData_EntityData *entity, s32 dx, s32 dy)
{
    STEER(entity->accelX.whole, dx)
    STEER(entity->accelY.whole, dy)
    EntityDampVelocityX(entity, 0x20);
    EntityDampVelocityY(entity, 0x20);
    EntityAccelerateAndMove(entity, 0x28000);
    if (({ register s32 t asm("r2") = dx; if (t < 0) t = -t; t; }) <= 0x3FFFF && ABSM(dy) <= 0x3FFFF) /* FAKEMATCH: pinned register */
        return 1;
    return 0;
}

static inline u8 PlayerIsRight(struct EwramData_EntityData *e)
{
    if ((s16)e->posX.part16.integer >= (s16)Target_GetPixelX(e))
        return 0;
    return 1;
}

#define SPAWN(func) \
    child = Entity_CreateObject(func); \
    if (child != NULL) \
    { \
        child->ext.witchSpell.ownerIndex = ENTITY_INDEX(entity); \
        child->scrollWithBg = 1; \
        child->flipX = entity->flipX; \
        child->attack = entity->attack; \
    }

/**
 * @brief Cast state (1): approach above the target, turn, pause, then create
 * the attached effect, orbit particles and spell before returning to wait.
 */
void Witch_UpdateCast(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *child;
    s32 dx, dy;

    switch (entity->subState)
    {
    case WITCH_CAST_START:
        TIMER = 0;
        entity->velX.whole = 0;
        entity->velY.whole = 0;
        entity->subState = WITCH_CAST_HOVER;
    case WITCH_CAST_HOVER:
        TIMER++;
        dx = (-(Entity_IsTargetRight(entity) << 6) + 0x20) << 16;
        dy = (Sin(TIMER << 9) << 3) - 0x300000;
        entity->ext.witch.moveX = Target_GetX(entity) + dx;
        entity->ext.witch.moveY = Target_GetY(entity) + dy;
        dx = entity->ext.witch.moveX - entity->posX.whole;
        dy = entity->ext.witch.moveY - entity->posY.whole;
        if (Home(entity, dx, dy) || Target_IsNearEntity(entity, 0x50, 0x36))
        {
            entity->timer = 0x20;
            entity->subState = WITCH_CAST_TURN;
            entity->stage = 0;
            break;
        }
        if (entity->flipX != Entity_IsTargetRight(entity) && ABSM((s16)Target_GetPixelX(entity) - (s16)entity->posX.part16.integer) > 8)
        {
            entity->flipX ^= 1;
            Anim_StartIndexed(entity, 1, 0, 0);
            entity->subState = WITCH_CAST_APPROACH;
            break;
        }
        if (TIMER & 1)
            Witch_SpawnMovementParticle(entity);
        break;
    case WITCH_CAST_APPROACH:
        dx = (-(Entity_IsTargetRight(entity) << 6) + 0x20) << 16;
        entity->ext.witch.moveX = Target_GetX(entity) + dx;
        entity->ext.witch.moveY = Target_GetY(entity) - 0x380000;
        dx = entity->ext.witch.moveX - entity->posX.whole;
        Home(entity, dx, entity->ext.witch.moveY - entity->posY.whole);
        if (entity->animFlags & ANIM_FLAG_FINISHED)
        {
            Anim_StartIndexed(entity, 0, 0, 1);
            entity->subState = WITCH_CAST_HOVER;
        }
        break;
    case WITCH_CAST_TURN:
        EntityDampVelocityX(entity, 0x40);
        EntityDampVelocityY(entity, 0x40);
        EntityMoveX(entity);
        EntityMoveY(entity);
        if (entity->stage == 0 && entity->timer > 8)
        {
            if (entity->flipX != PlayerIsRight(entity))
            {
                entity->flipX ^= 1;
                Anim_StartIndexed(entity, 1, 0, 0);
                entity->stage = 1;
            }
        }
        if (entity->timer != 0)
        {
            entity->timer--;
            break;
        }
        Anim_StartIndexed(entity, 2, 0, 0);
        entity->subState = WITCH_CAST_RAISE;
        break;
    case WITCH_CAST_RAISE:
        if (entity->animFlags & ANIM_FLAG_FINISHED)
        {
            entity->timer = 0x40;
            entity->subState = WITCH_CAST_CAST;
            Anim_StartIndexed(entity, 3, 0, 1);
            entity->ext.witch.flags |= WITCH_FLAG_CASTING;
            SPAWN(WitchCastEffect_Update);
            PlaySong(0x81);
        }
        break;
    case WITCH_CAST_CAST:
        if (entity->timer != 0)
        {
        if (entity->timer > 0x30)
            Witch_SpawnOrbitParticlesSigned(entity, ((entity->timer << 10) + (RandomNumberGenerator() & 0xF)) << 4);
        if (entity->timer == 0x20)
        {
            SPAWN(WitchSpell_Update);
        }
        entity->timer--;
        break;
        }
        entity->ext.witch.flags &= ~WITCH_FLAG_CASTING;
        Anim_StartIndexed(entity, 2, 0, 0);
        entity->subState = WITCH_CAST_END;
        break;
    case WITCH_CAST_END:
        if (entity->animFlags & ANIM_FLAG_FINISHED)
        {
            Anim_StartIndexed(entity, 0, 0, 1);
            entity->state = WITCH_STATE_WAIT;
            entity->stage = 0;
            entity->subState = 0;
        }
        break;
    }
}

/**
 * @brief Charge state (2): set guard/cast flags, spawn the attached effect,
 * slide and move diagonally with afterimages, then clear flags and recover.
 */
void Witch_UpdateCharge(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *child;

    switch (entity->subState)
    {
        case WITCH_CHARGE_START:
            entity->timer = 0x40;
            entity->velX.whole = Q16(1.5);
            entity->accelX.whole = -0x600;
            if (entity->flipX)
            {
                entity->velX.whole = -entity->velX.whole;
                entity->accelX.whole = -entity->accelX.whole;
            }
            entity->ext.witch.flags |= WITCH_FLAG_INVULNERABLE | WITCH_FLAG_CASTING;
            child = Entity_CreateObject(WitchCastEffect_Update);
            if (child != NULL)
            {
                child->ext.witchSpell.ownerIndex = ENTITY_INDEX(entity);
                child->scrollWithBg = 1;
                child->flipX = entity->flipX;
                child->attack = entity->attack;
            }
            entity->subState = WITCH_CHARGE_SLIDE_BACK;
        case WITCH_CHARGE_SLIDE_BACK:
            EntityAccelerateAndMoveX(entity, 0x20000);
            if (entity->timer != 0)
            {
                entity->timer--;
                break;
            }
            entity->velX.whole = -Q16(3.5);
            entity->accelX.whole = 0x600;
            entity->velY.whole = Q16(1.75);
            entity->accelY.whole = -0xA00;
            if (entity->flipX)
            {
                entity->velX.whole = -entity->velX.whole;
                entity->accelX.whole = -entity->accelX.whole;
            }
            entity->timer = 0x40;
            entity->subState = WITCH_CHARGE_DIVE;
            Anim_StartIndexed(entity, 0xC, 0, 1);
            Afterimage_Create(entity, 0x50, 0xC, 1);
            Afterimage_Create(entity, 0x50, 6, 0);
            break;
        case WITCH_CHARGE_DIVE:
            EntityAccelerateAndMove(entity, 0x20000);
            if (entity->timer != 0)
            {
                if (entity->timer & 1)
                    Witch_SpawnMovementParticle(entity);
                entity->timer--;
                break;
            }
            entity->ext.witch.flags &= ~(WITCH_FLAG_INVULNERABLE | WITCH_FLAG_CASTING);
            entity->timer = 0x20;
            entity->subState = WITCH_CHARGE_BRAKE;
            break;
        case WITCH_CHARGE_BRAKE:
            if (entity->stage == 0)
            {
                if (entity->flipX != PlayerIsRight(entity))
                {
                    entity->flipX ^= 1;
                    Anim_StartIndexed(entity, 1, 0, 0);
                    entity->stage = 1;
                }
            }
            EntityDampVelocityX(entity, 0x20);
            EntityDampVelocityY(entity, 0x20);
            EntityMoveX(entity);
            EntityMoveY(entity);
            if (entity->timer != 0)
            {
                entity->timer--;
                break;
            }
            Anim_StartIndexed(entity, 0, 0, 1);
            entity->state = WITCH_STATE_WAIT;
            entity->stage = 0;
            entity->subState = 0;
            break;
    }
}

/**
 * @brief Death state (3): emit rising particles, spawn the ground projectile
 * in mode 1 and return nonzero for removal.
 */
s32 Witch_UpdateDeath(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *particle;
    s32 y;
    switch (entity->subState)
    {
    case WITCH_DEATH_START:
        entity->subState = WITCH_DEATH_PARTICLES;
        entity->drawSkip = 1;
        entity->timer = 0x20;
        /* fall through */
    case WITCH_DEATH_PARTICLES:
        if (!(entity->timer & 1))
        {
            u32 timer = entity->timer;
            y = (-(timer >> 1) + 4) << 16;
            particle = Effect_SpawnShared(entity->posX.whole + (Sin(timer << 13) << 3), entity->posY.whole + y, 5, 6);
            if (particle != NULL)
            {
                particle->velY.whole = -Q16(1.5);
                particle->accelY.whole = 0x800;
                particle->spriteLayer = 3;
            }
        }
        if (entity->timer != 0) entity->timer--;
        else entity->subState = WITCH_DEATH_BURST;
        break;
    case WITCH_DEATH_BURST:
        Witch_SpawnGroundProjectile(entity, 0, -0x10, 1);
        return 1;
    }
    return 0;
}

/* Witch and Student Witch initialisation and state dispatchers. */

void EnemyWitchCreate(struct EwramData_EntityData *entity)
{
    if (!Entity_LoadGraphics(entity, sWitchGfx, sWitchPalette, 0, sWitchSpriteSheet))
    {
        EntityDelete(entity);
        return;
    }
    Enemy_ResetFromTemplate(entity);
    entity->spriteLayer = 4;
    Anim_StartIndexed(entity, 0, 0, 1);
    Anim_Update(entity);
    if (gEwramData->gameState.bestiaryPreview) entity->state = WITCH_STATE_ANIM_ONLY;
    else
    {
        Entity_EnableBoxes(entity, Enemy_OnContact, Witch_OnHit);
        Entity_UpdateBoxes(entity);
        entity->scrollWithBg = 1;
        entity->state = WITCH_STATE_WAIT;
    }
}

void EnemyWitchUpdate(struct EwramData_EntityData *entity)
{
    struct HitResult result;
    u32 outside = EntityIsOutsideScreen(entity, 4);
    outside = (entity->hidden = outside);
    if (!outside) Player_TrackEntity(entity);
    if (Enemy_IsStunned(entity))
    {
        if (entity->state != WITCH_STATE_DEATH) Hit_CheckWithPlayer(&result, entity);
        return;
    }
    switch (entity->state)
    {
    case WITCH_STATE_WAIT: Witch_UpdateWait(entity); break;
    case WITCH_STATE_CAST: Witch_UpdateCast(entity); break;
    case WITCH_STATE_CHARGE: Witch_UpdateCharge(entity); break;
    case WITCH_STATE_DEATH:
        if (Witch_UpdateDeath(entity)) { EntityDelete(entity); return; }
        break;
    case WITCH_STATE_ANIM_ONLY:
        Anim_Update(entity);
        return;
    }
    if (entity->state != WITCH_STATE_DEATH) Hit_CheckWithPlayer(&result, entity);
    Entity_AnimateWithBoxes(entity);
}

/**
 * @brief Apply enemy damage; on defeat drop rewards, restore the palette
 * and enter death STUDENT_WITCH_STATE_DEATH with substate counters reset.
 */
void StudentWitch_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit)
{
    if (Enemy_TakeDamage(entity, attacker, hit))
    {
        Enemy_DropRewards(entity);
        entity->palette = entity->basePalette;
        entity->state = STUDENT_WITCH_STATE_DEATH;
        entity->stage = 0;
        entity->subState = 0;
    }
}

/**
 * @brief While guard flag 1 is set, play the clank and show zero damage.
 * Otherwise apply enemy damage and enter death WITCH_STATE_DEATH on defeat.
 */
void Witch_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit)
{
    s32 invulnerable = entity->ext.witch.flags & WITCH_FLAG_INVULNERABLE;

    if (invulnerable)
    {
        PlaySong(SE_METAL_HIT);
        Entity_ShowDamage(entity, 0, 0);
    }
    else if (Enemy_TakeDamage(entity, attacker, hit))
    {
        Enemy_DropRewards(entity);
        entity->palette = entity->basePalette;
        entity->state = WITCH_STATE_DEATH;
        entity->stage = invulnerable;
        entity->subState = invulnerable;
    }
}

/**
 * @brief Clear projectile HP so its update enters the burst state.
 */
void WitchGroundProjectile_OnHit(struct EwramData_EntityData *entity)
{
    entity->hp = 0;
}

/**
 * @brief Apply contact damage equal to the stored damage plus one quarter,
 * with effect type 2 and zero effect flags at the spell position.
 */
void WitchSpell_DamagePlayerOnContact(struct EwramData_EntityData *entity)
{
    struct PlayerContactDamage contactDamage;

    contactDamage.attributes = 2;
    contactDamage.unused = 0;
    contactDamage.attack = entity->attack + (entity->attack >> 2);
    contactDamage.reaction = 0;
    contactDamage.sourceX = entity->posX.whole;
    contactDamage.sourceY = entity->posY.whole;
    Player_ApplyContactDamage(&contactDamage);
}
