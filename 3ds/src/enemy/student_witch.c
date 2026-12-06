/*
 * Witch ground projectile and Student Witch.
 * Student Witch calls Witch_SpawnGroundProjectile without a prototype (alias Witch_SpawnGroundProjectileWide).
 */
#include "core.h"
#include "sound.h"
#include "graphics.h"
#include "gameplay.h"
#include "structs/ewram.h"
#include "player_core.h"
#include "enemy_common.h"
#include "entity_common.h"
#include "hitbox.h"
#include "math_anim.h"
#include "witch.h"
#include "effects.h"
#include "data/data_118B48.h"
#include "data/data_4F1444.h"
#include "math_inline.h"
#include "entity_hit.h"
#include "constants/hit_flags.h"


/* Witch projectile setup, movement and spawn helper. */

/* States of StudentWitch (entity->state), named after the update function the dispatcher calls. */
enum {
    STUDENT_WITCH_STATE_WALK = 0,
    STUDENT_WITCH_STATE_AIR_ATTACK = 2,
    STUDENT_WITCH_STATE_GROUND_ATTACK = 3,
    STUDENT_WITCH_STATE_DEATH = 4,
    STUDENT_WITCH_STATE_ANIM_ONLY = 5,
};

/* States of WitchGroundProjectile (entity->state). */
enum {
    WITCH_GROUND_PROJECTILE_STATE_INIT = 0,
    WITCH_GROUND_PROJECTILE_STATE_MOVE = 1,
    WITCH_GROUND_PROJECTILE_STATE_BURST = 2,
};

/* entity->subState of StudentWitch_UpdateWalk */
enum {
    STUDENT_WITCH_WALK_START = 0,
    STUDENT_WITCH_WALK_WALK = 1,
};

/* entity->subState of StudentWitch_UpdateGroundAttack */
enum {
    STUDENT_WITCH_GROUND_ATTACK_START = 0,
    STUDENT_WITCH_GROUND_ATTACK_APPROACH = 1,
    STUDENT_WITCH_GROUND_ATTACK_SWING = 2,
    STUDENT_WITCH_GROUND_ATTACK_END = 3,
};

/* entity->subState of StudentWitch_UpdateAirAttack */
enum {
    STUDENT_WITCH_AIR_ATTACK_START = 0,
    STUDENT_WITCH_AIR_ATTACK_JUMP = 1,
    STUDENT_WITCH_AIR_ATTACK_CAST = 2,
    STUDENT_WITCH_AIR_ATTACK_LAND = 3,
};

/* entity->subState of StudentWitch_UpdateDeath */
enum {
    STUDENT_WITCH_DEATH_START = 0,
    STUDENT_WITCH_DEATH_PARTICLES = 1,
    STUDENT_WITCH_DEATH_BURST = 2,
};

/**
 * @brief Shared ground projectile: accelerate along terrain, burst on an
 * obstacle or cleared HP, and remove offscreen. Substate bits select
 * animation and hit behavior.
 */
void WitchGroundProjectile_Update(struct EwramData_EntityData *entity)
{
    struct HitResult result;
    s32 flags;
    s32 hp;
    switch (entity->state)
    {
    case WITCH_GROUND_PROJECTILE_STATE_INIT:
        if (!Entity_LoadGraphics(entity, sWitchGfx, sWitchPalette, 0, sWitchSpriteSheet))
        {
            EntityDelete(entity);
            return;
        }
        if (!(entity->subState & 1)) Anim_StartIndexed(entity, 0xB, 0, 1);
        else Anim_StartIndexed(entity, 6, 0, 1);
        entity->spriteLayer = 0x13;
        Hit_Enable(entity, 8, Enemy_OnContact, WitchGroundProjectile_OnHit);
        HitBox_SetBodyRaw(entity, HITBOX(-12, -16, 24, 16));
        HitBox_SetAttackRaw(entity, HITBOX(-12, -16, 24, 16));
        entity->accelY.whole = Q16(0.125);
        entity->velY.whole = 0;
        if (entity->subState & 2) entity->hit.flags |= HIT_NO_ATTACK;
        entity->hp = 1;
        entity->state = WITCH_GROUND_PROJECTILE_STATE_MOVE;
        /* fall through */
    case WITCH_GROUND_PROJECTILE_STATE_MOVE:
        if (entity->ext.witchGround.speed <= 0x1FFFF) entity->ext.witchGround.speed += 0x2000;
        flags = Entity_Walk(entity, entity->ext.witchGround.speed, sWitchGroundProjectileWalkProfile, 8);
        if (flags & 8)
        {
            if (entity->stage == 0)
            {
                entity->stage = 1;
                PlaySong(0x68);
            }
            if (flags & 3) entity->state = WITCH_GROUND_PROJECTILE_STATE_BURST;
        }
        hp = (s16)entity->hp;
        if (hp == 0) entity->state = WITCH_GROUND_PROJECTILE_STATE_BURST;
        break;
    case WITCH_GROUND_PROJECTILE_STATE_BURST:
        Effect_SpawnShared(entity->posX.whole, entity->posY.whole, 0, 7);
        EntityDelete(entity);
        return;
    }
    if (EntityIsOutsideScreen(entity, 3))
    {
        EntityDelete(entity);
        return;
    }
    if (entity->state != WITCH_GROUND_PROJECTILE_STATE_BURST) Hit_CheckWithPlayer(&result, entity);
    Anim_Update(entity);
}

static inline void FollowParent(struct EwramData_EntityData *child, struct EwramData_EntityData *owner, u16 x_, u16 y_)
{
    u16 x = x_;
    s16 y = y_;
    child->flipX = owner->flipX;
    if (child->flipX) x = (-((u32)x << 16)) >> 16;
    child->posX.part16.integer = Add16(x, owner->posX.part16.integer);
    child->posY.part16.integer = (s32)y + owner->posY.part16.integer;
}

/* The same function for callers that were compiled without a prototype
 * (implicit int): the arguments are not narrowed. */
extern void Witch_SpawnGroundProjectileWide(struct EwramData_EntityData *owner, s32 x, s32 y, s32 state) asm("Witch_SpawnGroundProjectile");

/**
 * @brief Spawn the shared ground projectile at a mirrored offset with half
 * the owner damage value; copy the supplied mode into its substate.
 */
void Witch_SpawnGroundProjectile(struct EwramData_EntityData *owner, u16 x, u16 y, s32 state)
{
    struct EwramData_EntityData *child = Entity_CreateObject(WitchGroundProjectile_Update);
    if (child != NULL)
    {
        child->attack = owner->attack >> 1;
        FollowParent(child, owner, x, y);
        child->subState = state;
        child->scrollWithBg = 1;
    }
}

/**
 * @brief Walking state (0): vary speed by animation step, turn at obstacles and
 * select the ground or airborne attack based on proximity and randomness.
 */
void StudentWitch_UpdateWalk(struct EwramData_EntityData *entity)
{
    s32 flags;
    u8 *frame;
    s32 currentFrame;
    s32 result;
    switch (entity->subState)
    {
    case STUDENT_WITCH_WALK_START:
        entity->subState = STUDENT_WITCH_WALK_WALK;
        /* fall through */
    case STUDENT_WITCH_WALK_WALK:
        currentFrame = entity->animStep;
        frame = &entity->animStep;
        switch (currentFrame)
        {
        case 0: entity->ext.studentWitch.speed = 0xC000; break;
        case 1:
        case 2:
            entity->ext.studentWitch.speed -= 0x1200;
            if (entity->ext.studentWitch.speed < 0) entity->ext.studentWitch.speed = 0;
            break;
        case 3:
            if (entity->ext.studentWitch.speed <= 0xBFFF) entity->ext.studentWitch.speed += 0x4000;
            break;
        }
        flags = Entity_Walk(entity, entity->ext.studentWitch.speed, sStudentWitchWalkProfile, 8);
        if (flags & 3) entity->flipX ^= 1;
        result = flags & 8;
        if (!result)
        {
            entity->state = STUDENT_WITCH_STATE_AIR_ATTACK;
            entity->stage = result;
            entity->subState = result;
        }
        else
        {
            if (*(u16 *)frame != 0) break;
            result = Target_IsNearEntity(entity, 0xA0, 0x3C);
            if (result)
            {
                if (RandomNumberGenerator() & 4)
                {
                    entity->state = STUDENT_WITCH_STATE_GROUND_ATTACK;
                    entity->stage = 0;
                    entity->subState = 0;
                }
                else
                {
                    entity->state = STUDENT_WITCH_STATE_AIR_ATTACK;
                    entity->stage = 0;
                    entity->subState = 0;
                }
            }
            else
            {
                if (++entity->stage > 4)
                {
                    entity->stage = 0;
                    entity->flipX ^= 1;
                }
            }
        }
        break;
    }
}

/**
 * @brief Ground attack state (3): approach for up to 120 updates, play the
 * attack animation and return to walking when it finishes.
 */
void StudentWitch_UpdateGroundAttack(struct EwramData_EntityData *entity)
{
    switch (entity->subState)
    {
    case STUDENT_WITCH_GROUND_ATTACK_START:
        Entity_FaceTarget(entity);
        entity->subState = STUDENT_WITCH_GROUND_ATTACK_APPROACH;
        entity->ext.studentWitch.timer = 0x78;
        /* fall through */
    case STUDENT_WITCH_GROUND_ATTACK_APPROACH:
        switch (entity->animStep)
        {
        case 0: entity->ext.studentWitch.speed = 0xC000; break;
        case 1:
        case 2:
            entity->ext.studentWitch.speed -= 0x1200;
            if (entity->ext.studentWitch.speed < 0) entity->ext.studentWitch.speed = 0;
            break;
        case 3:
            if (entity->ext.studentWitch.speed <= 0xBFFF) entity->ext.studentWitch.speed += 0x4000;
            break;
        }
        Entity_Walk(entity, entity->ext.studentWitch.speed, sStudentWitchWalkProfile, 0xD);
        if (--entity->ext.studentWitch.timer <= 0)
        {
            entity->state = STUDENT_WITCH_STATE_WALK;
            entity->stage = 0;
            entity->subState = 0;
        }
        else if (Target_IsNearEntity(entity, 0x64, 0x3C))
        {
            Anim_StartIndexed(entity, 0xA, 0, 0);
            entity->subState = STUDENT_WITCH_GROUND_ATTACK_SWING;
            entity->ext.studentWitch.speed = 0;
        }
        break;
    case STUDENT_WITCH_GROUND_ATTACK_SWING:
        Entity_Walk(entity, entity->ext.studentWitch.speed, sStudentWitchWalkProfile, 0xC);
        if (entity->animStep > 8)
        {
            if (entity->animStep == 9)
            {
                if (entity->animTimer == 0) PlaySong(0x1CA);
                entity->ext.studentWitch.speed = 0x20000;
            }
            else
            {
                entity->ext.studentWitch.speed -= 0x2000;
                if (entity->ext.studentWitch.speed < 0) entity->ext.studentWitch.speed = 0;
            }
        }
        if (!(entity->animFlags & ANIM_FLAG_FINISHED)) break;
        entity->subState = 3;
        /* fall through */
    case STUDENT_WITCH_GROUND_ATTACK_END:
        Anim_StartIndexed(entity, 7, 0, 1);
        entity->state = STUDENT_WITCH_STATE_WALK;
        entity->stage = 0;
        entity->subState = 0;
        break;
    }
}

/**
 * @brief Air attack state (2): jump, optionally create afterimages or cast a
 * ground projectile, and return to walking on landing; cap downward speed.
 */
void StudentWitch_UpdateAirAttack(struct EwramData_EntityData *entity)
{
    s32 flags;
    s32 timer;
    switch (entity->subState)
    {
    case STUDENT_WITCH_AIR_ATTACK_START:
        Entity_FaceTarget(entity);
        Anim_StartIndexed(entity, 8, 0, 1);
        entity->ext.studentWitch.speed = 0x8000;
        entity->velY.whole = -0xC000 - ((RandomNumberGenerator() & 7) << 11);
        entity->accelY.whole = 0x400;
        entity->ext.studentWitch.timer = 0;
        entity->subState = STUDENT_WITCH_AIR_ATTACK_JUMP;
        /* fall through */
    case STUDENT_WITCH_AIR_ATTACK_JUMP:
        timer = (u16)entity->ext.studentWitch.timer + 1;
        entity->ext.studentWitch.timer = timer;
        if (entity->stage == 0)
        {
            s32 signedTimer = (s16)timer;
            if (signedTimer > 0x14)
            {
                if (signedTimer <= 0x1D)
                {
                    if (!(RandomNumberGenerator() & 0x3F))
                    {
                        Afterimage_Create(entity, 0, 0x17, 0x11);
                        Afterimage_Create(entity, 0, 0x10, 0x10);
                        entity->velY.whole -= Q16(0.75);
                        entity->stage = 1;
                    }
                }
            }
            if (entity->stage == 0 && entity->ext.studentWitch.timer == 0x1E)
            {
                Anim_StartIndexed(entity, 9, 0, 0);
                entity->subState = STUDENT_WITCH_AIR_ATTACK_CAST;
            }
        }
        flags = Entity_Walk(entity, entity->ext.studentWitch.speed, sStudentWitchWalkProfile, 0);
        if (flags & 8) entity->subState = STUDENT_WITCH_AIR_ATTACK_LAND;
        break;
    case STUDENT_WITCH_AIR_ATTACK_CAST:
        entity->ext.studentWitch.timer++;
        if (entity->stage == 0 && entity->animStep == 6)
        {
            PlaySong(0x1CB);
            PlaySong(0x81);
            Witch_SpawnGroundProjectileWide(entity, -0xC, -0x14, 0);
            entity->stage = 1;
        }
        if (entity->animFlags & ANIM_FLAG_FINISHED)
        {
            Anim_StartIndexed(entity, 8, 0, 1);
            entity->subState = STUDENT_WITCH_AIR_ATTACK_JUMP;
        }
        flags = Entity_Walk(entity, entity->ext.studentWitch.speed, sStudentWitchWalkProfile, 0);
        if (flags & 8) entity->subState = STUDENT_WITCH_AIR_ATTACK_LAND;
        break;
    case STUDENT_WITCH_AIR_ATTACK_LAND:
        Anim_StartIndexed(entity, 7, 0, 1);
        entity->state = STUDENT_WITCH_STATE_WALK;
        entity->stage = 0;
        entity->subState = 0;
        break;
    }
    if (entity->velY.whole > Q16(1)) entity->velY.whole = Q16(1);
}

/**
 * @brief Death state (4): emit rising particles for the countdown, spawn
 * a ground projectile in mode 2 and return nonzero for removal.
 */
s32 StudentWitch_UpdateDeath(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *particle;
    s32 y;
    switch (entity->subState)
    {
    case STUDENT_WITCH_DEATH_START:
        entity->subState = STUDENT_WITCH_DEATH_PARTICLES;
        entity->drawSkip = 1;
        entity->timer = 0x20;
        /* fall through */
    case STUDENT_WITCH_DEATH_PARTICLES:
        if (!(entity->timer & 1))
        {
            u32 timer = entity->timer;
            y = (-(timer >> 1) + 4) << 16;
            particle = Effect_SpawnShared(entity->posX.whole + (Sin(timer << 13) << 3), entity->posY.whole + y, 5, 6);
            if (particle != NULL)
            {
                particle->velY.whole = -Q16(1.5);
                particle->accelY.whole = 0x800;
            }
        }
        if (entity->timer != 0) entity->timer--;
        else entity->subState = STUDENT_WITCH_DEATH_BURST;
        break;
    case STUDENT_WITCH_DEATH_BURST:
        Witch_SpawnGroundProjectileWide(entity, 0, -0x10, 2);
        return 1;
    }
    return 0;
}

/* Witch and Student Witch initialisation and state dispatchers. */

void EnemyStudentWitchCreate(struct EwramData_EntityData *entity)
{
    if (!Entity_LoadGraphics(entity, sWitchGfx, sWitchPalette, 0, sWitchSpriteSheet))
    {
        EntityDelete(entity);
        return;
    }
    Enemy_ResetFromTemplate(entity);
    entity->spriteLayer = 0x13;
    Anim_StartIndexed(entity, 7, 0, 1);
    Anim_Update(entity);
    if (gEwramData->gameState.bestiaryPreview) entity->state = STUDENT_WITCH_STATE_ANIM_ONLY;
    else
    {
        Hit_EnableContact(entity, 8, Enemy_OnContact, StudentWitch_OnHit);
        Entity_UpdateBoxes(entity);
        Entity_SnapToGround(entity);
        entity->posY.part16.integer++;
        entity->scrollWithBg = 1;
        entity->state = STUDENT_WITCH_STATE_WALK;
    }
}

void EnemyStudentWitchUpdate(struct EwramData_EntityData *entity)
{
    struct HitResult result;
    u32 outside = EntityIsOutsideScreen(entity, 4);
    outside = (entity->hidden = outside);
    if (!outside) Player_TrackEntity(entity);
    if (Enemy_IsStunned(entity))
    {
        if (entity->state != STUDENT_WITCH_STATE_DEATH) Hit_CheckWithPlayer(&result, entity);
        return;
    }
    switch (entity->state)
    {
    case STUDENT_WITCH_STATE_WALK: StudentWitch_UpdateWalk(entity); break;
    case STUDENT_WITCH_STATE_GROUND_ATTACK: StudentWitch_UpdateGroundAttack(entity); break;
    case STUDENT_WITCH_STATE_AIR_ATTACK: StudentWitch_UpdateAirAttack(entity); break;
    case STUDENT_WITCH_STATE_DEATH:
        if (StudentWitch_UpdateDeath(entity)) { EntityDelete(entity); return; }
        break;
    case STUDENT_WITCH_STATE_ANIM_ONLY:
        Anim_Update(entity);
        return;
    }
    if (entity->state != STUDENT_WITCH_STATE_DEATH) Hit_CheckWithPlayer(&result, entity);
    Entity_AnimateWithBoxes(entity);
}
