/*
 * Triton: body, spear, homing shots, wave particles and effects (entry points at the end of gargoyle.c).
 */
#include "triton.h"
#include "core.h"
#include "graphics.h"
#include "sound.h"
#include "structs/ewram.h"
#include "gameplay.h"
#include <string.h>
#include "syscalls.h"
#include "player_core.h"
#include "entity_common.h"
#include "entity_motion.h"
#include "hitbox.h"
#include "math_anim.h"
#include "oam.h"
#include "obj_gfx.h"
#include "obj_palette.h"
#include "data/data_118B48.h"
#include "damage_numbers.h"
#include "entity_hit.h"
#include "enemy_common.h"
#include "constants/hit_flags.h"
#include "constants/songs.h"

/* Triton movement (Triton_UpdateMove) and attack: fire the homing shot, or raise the spear and emit wave
 * particles until the spear comes back. */

void Triton_SpawnHomingShot(struct EwramData_EntityData *, s32, s32);
void Triton_SpawnWaveParticle(struct EwramData_EntityData *, s32, s32);

void TritonSpear_Update(struct EwramData_EntityData *);
void TritonSpear_DamagePlayerOnContact(struct EwramData_EntityData *);
void TritonSpear_SpawnEffect(struct EwramData_EntityData *, s32, s32);
void TritonHomingShot_DamagePlayerOnContact(struct EwramData_EntityData *);
void TritonHomingShot_OnHit(struct EwramData_EntityData *);
void TritonHomingShot_Update(struct EwramData_EntityData *entity);
void TritonWaveParticle_Update(struct EwramData_EntityData *entity);
void TritonEffect_Update(struct EwramData_EntityData *);

/* States of Triton (entity->state). */
enum {
    TRITON_STATE_MOVE = 0,
    TRITON_STATE_ATTACK = 1,
    TRITON_STATE_DEATH = 2,
    TRITON_STATE_DELETE = 3,
};

/* entity->subState of Triton_UpdateMove */
enum {
    TRITON_MOVE_WAIT_FOR_TARGET = 0,
    TRITON_MOVE_SURFACE_SWIM = 1,
    TRITON_MOVE_DIVE_WAIT = 10,
    TRITON_MOVE_DIVE_SWIM = 11,
    TRITON_MOVE_DIVE_START_TURN = 12,
    TRITON_MOVE_DIVE_TURN = 13,
};

/* entity->subState of Triton_UpdateAttack */
enum {
    TRITON_ATTACK_CHOOSE = 0,
    TRITON_ATTACK_SHOOT = 1,
    TRITON_ATTACK_END = 2,
    TRITON_ATTACK_RAISE_SPEAR = 10,
    TRITON_ATTACK_OPEN_MOUTH = 11,
    TRITON_ATTACK_WAVES_WIND_UP = 12,
    TRITON_ATTACK_WAVES = 13,
    TRITON_ATTACK_WAVES_END = 14,
};

/* States of TritonSpear (entity->state). */
enum {
    TRITON_SPEAR_STATE_INIT = 0,
    TRITON_SPEAR_STATE_ACTIVE = 1,
    TRITON_SPEAR_STATE_DEATH = 2,
};

/* entity->subState of TritonSpear_Update */
enum {
    TRITON_SPEAR_HELD = 0,
    TRITON_SPEAR_THROW_UP = 1,
    TRITON_SPEAR_TURN_DOWN = 2,
    TRITON_SPEAR_AIM = 3,
    TRITON_SPEAR_LAUNCH = 4,
    TRITON_SPEAR_FLY = 5,
    TRITON_SPEAR_RETURN = 6,
};

/* Triton movement: wait for the target in range, walk/swim towards it,
 * turn around, and switch to the attack (TRITON_STATE_ATTACK) when close enough. */
void Triton_UpdateMove(struct EwramData_EntityData *entity)
{
    struct BgLayerState *camera = &gEwramData->bgInfo[1];
    s32 flags;
    switch (entity->subState)
    {
    case TRITON_MOVE_WAIT_FOR_TARGET:
        entity->flipX = Entity_IsTargetRight(entity);
        entity->ext.triton.nextState = 0;
        flags = Entity_MoveAndCollide(entity, 0x1C0000, -0x1B0000, 0, 0x40000);
        if (!(flags & 0x80))
            entity->posY.part16.integer += Collision_FindWaterSurfaceOffset((s16)entity->posX.part16.integer, (s16)entity->posY.part16.integer - 27);
        if (Target_IsWithinDistance(entity, 0x5A0000) || Enemy_IsDamaged(entity)) entity->subState++;
        break;
    case TRITON_MOVE_SURFACE_SWIM:
        entity->flipX = Entity_IsTargetRight(entity);
        if (entity->flipX) entity->accelX.whole = 0x400;
        else entity->accelX.whole = -0x400;
        flags = Entity_MoveAndCollide(entity, 0x1C0000, -0x1B0000, 0, 0x10000);
        if (!(flags & 0x80))
            entity->posY.part16.integer += Collision_FindWaterSurfaceOffset((s16)entity->posX.part16.integer, (s16)entity->posY.part16.integer - 27);
        break;
    case TRITON_MOVE_DIVE_WAIT:
        entity->ext.triton.nextState = 10;
        if (entity->flipX != Entity_IsTargetRight(entity))
        {
            entity->subState = TRITON_MOVE_DIVE_START_TURN;
            break;
        }
        if (Target_IsWithinDistance(entity, 0x640000) || Enemy_IsDamaged(entity)) entity->subState++;
        break;
    case TRITON_MOVE_DIVE_SWIM:
        if (entity->flipX != Entity_IsTargetRight(entity))
        {
            entity->subState = TRITON_MOVE_DIVE_START_TURN;
            break;
        }
        if (entity->flipX) entity->accelX.whole = 0x400;
        else entity->accelX.whole = -0x400;
        flags = Entity_MoveWithCollision(entity, 0x10000, 0, 0x8000, 32);
        if (entity->timer++ > 59)
        {
            entity->timer = 0;
            if (Target_IsWithinDistance(entity, 0x640000) && RandomNumberGenerator() % 128 < 96 && (flags & 4))
            {
                entity->state = TRITON_STATE_ATTACK;
                entity->subState = 0;
                break;
            }
        }
        /* sink slowly in water (tile type 3), faster elsewhere */
        if (Tile_Classify((s16)(camera->xPos.part16.integer + entity->posX.part16.integer),
                         (s16)(camera->yPos.part16.integer + entity->posY.part16.integer)) == 3)
            entity->accelY.whole = 0x800;
        else
            entity->accelY.whole = Q16(0.125);
        break;
    case TRITON_MOVE_DIVE_START_TURN:
        Anim_StartIndexed(entity, 5, 0, 0);
        entity->subState++;
        entity->accelX.whole = 0;
        entity->accelY.whole = 0;
        EntityDampVelocityX(entity, 0x10);
        EntityDampVelocityY(entity, 0x10);
        Entity_MoveWithCollision(entity, 0x10000, 0, 0x8000, 32);
        /* sink slowly in water (tile type 3), faster elsewhere */
        if (Tile_Classify((s16)(camera->xPos.part16.integer + entity->posX.part16.integer),
                         (s16)(camera->yPos.part16.integer + entity->posY.part16.integer)) == 3)
            entity->accelY.whole = 0x800;
        else
            entity->accelY.whole = Q16(0.125);
        break;
    case TRITON_MOVE_DIVE_TURN:
        EntityDampVelocityX(entity, 0x10);
        EntityDampVelocityY(entity, 0x10);
        Entity_MoveWithCollision(entity, 0x10000, 0, 0x8000, 32);
        if (entity->animDone)
        {
            Anim_StartIndexed(entity, 1, 0, 1);
            entity->flipX = ~entity->flipX;
            entity->subState = TRITON_MOVE_DIVE_SWIM;
        }
        /* sink slowly in water (tile type 3), faster elsewhere */
        if (Tile_Classify((s16)(camera->xPos.part16.integer + entity->posX.part16.integer),
                         (s16)(camera->yPos.part16.integer + entity->posY.part16.integer)) == 3)
            entity->accelY.whole = 0x800;
        else
            entity->accelY.whole = Q16(0.125);
        break;
    }
}

/**
 * @brief Attack state machine (TRITON_STATE_ATTACK): randomly thrust the spear, fire a
 * homing shot (Triton_SpawnHomingShot) or send wave particles
 * (Triton_SpawnWaveParticle); then back to TRITON_STATE_MOVE.
 */
void Triton_UpdateAttack(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *spear = entity->ext.triton.spear;
    switch (entity->subState)
    {
    case TRITON_ATTACK_CHOOSE:
        Entity_MoveWithCollision(entity, 0x10000, 0, 0x8000, 32);
        if (RandomNumberGenerator() % 128 < 32)
        {
            entity->subState = TRITON_ATTACK_RAISE_SPEAR;
            entity->accelX.whole = 0;
            entity->accelY.whole = 0;
        }
        else
            entity->subState++;
        break;
    case TRITON_ATTACK_SHOOT:
        Entity_MoveWithCollision(entity, 0x10000, 0, 0x8000, 32);
        if (entity->animStep == 1 && entity->animTimer == 0)
        {
            if (entity->flipX) Triton_SpawnHomingShot(entity, -0xC0000, -0xA0000);
            else Triton_SpawnHomingShot(entity, 0xE0000, -0xA0000);
            entity->subState = TRITON_ATTACK_END;
        }
        break;
    case TRITON_ATTACK_END:
        Entity_MoveWithCollision(entity, 0x10000, 0, 0x8000, 32);
        entity->state = TRITON_STATE_MOVE;
        entity->subState = entity->ext.triton.nextState;
        entity->timer = 0;
        break;
    case TRITON_ATTACK_RAISE_SPEAR:
        EntityDampVelocityX(entity, 0x20);
        EntityDampVelocityY(entity, 0x20);
        Entity_MoveWithCollision(entity, 0x10000, 0, 0x8000, 32);
        if (entity->animStep == 0 && entity->animTimer == 0)
        {
            Anim_StartIndexed(entity, 3, 0, 0);
            entity->timer = 0;
            entity->subState++;
        }
        break;
    case TRITON_ATTACK_OPEN_MOUTH:
        EntityDampVelocityX(entity, 0x20);
        EntityDampVelocityY(entity, 0x20);
        Entity_MoveWithCollision(entity, 0x10000, 0, 0x8000, 32);
        if (entity->animDone)
        {
            Anim_StartIndexed(entity, 2, 0, 1);
            entity->timer = 0;
            entity->subState++;
            PlaySong(0x8A);
        }
        break;
    case TRITON_ATTACK_WAVES_WIND_UP:
        EntityDampVelocityX(entity, 0x20);
        EntityDampVelocityY(entity, 0x20);
        Entity_MoveWithCollision(entity, 0x10000, 0, 0x8000, 32);
        if (entity->timer++ > 29)
        {
            entity->ext.triton.thrust = 1;
            spear->ext.triton.thrust = 0;
            entity->subState++;
        }
        break;
    case TRITON_ATTACK_WAVES:
        EntityDampVelocityX(entity, 0x20);
        EntityDampVelocityY(entity, 0x20);
        Entity_MoveWithCollision(entity, 0x10000, 0, 0x8000, 32);
        entity->timer++;
        if ((entity->timer & 0x1F) == 0)
        {
            PlaySong(0x8A);
            if (entity->flipX) Triton_SpawnWaveParticle(entity, 0xE0000, -0x3A0000);
            else Triton_SpawnWaveParticle(entity, -0xC0000, -0x3A0000);
        }
        if (spear->ext.triton.thrust)
        {
            entity->ext.triton.thrust = 0;
            Anim_StartIndexed(entity, 4, 0, 0);
            entity->subState++;
        }
        break;
    case TRITON_ATTACK_WAVES_END:
        EntityDampVelocityX(entity, 0x20);
        EntityDampVelocityY(entity, 0x20);
        Entity_MoveWithCollision(entity, 0x10000, 0, 0x8000, 32);
        if (entity->animDone)
        {
            Anim_StartIndexed(entity, 1, 0, 1);
            entity->state = TRITON_STATE_MOVE;
            entity->subState = entity->ext.triton.nextState;
            entity->timer = 0;
        }
        break;
    }
}

/**
 * @brief 87138 | Hit: flash (hitFlashTimer = 8), subtract the damage from the
 * HP and show it; at HP <= 0 die (Enemy_DropRewards, song 0x6d, animation 0,
 * set palette, timer 0x28, TRITON_STATE_DEATH). Same template as
 * WingedSkeleton_OnHit.
 */
void Triton_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit)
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
        PlaySong(0x6D);
        Anim_StartIndexed(entity, 0, 0, 0);
        entity->palette = entity->basePalette;
        entity->timer = 0x28;
        entity->state = TRITON_STATE_DEATH;
        entity->subState = 0;
    }
}

/* Create the Triton's spear (TritonSpear_Update) with its own affine slot,
 * hit box -3, -15, 6x6 and contact callback
 * TritonSpear_DamagePlayerOnContact. */
struct EwramData_EntityData *Triton_CreateSpear(struct EwramData_EntityData *owner)
{
    struct SpriteBox box;
    struct EwramData_EntityData *part = Entity_CreateObject(TritonSpear_Update);
    if (part != NULL)
    {
        s32 graphics;
        u16 slot;
        part->posX.whole = owner->posX.whole;
        part->posY.whole = owner->posY.whole;
        part->spriteLayer = owner->spriteLayer - 1;
        graphics = ObjGfx_Find(sTritonGfx);
        Sprite_Attach(part, sTritonSpriteSheet, graphics, owner->basePalette);
        Anim_StartIndexed(part, 10, 0, 0);
        Anim_Update(part);
        slot = ObjAffine_Alloc(1);
        if ((s16)slot < 0)
        {
            EntityDelete(part);
            return 0; /* the original leaves the return value undefined here */
        }
        part->affineIndex = slot;
        part->affine = 1;
        part->ext.tritonSpear.angle = 0x1C000;
        ObjAffine_SetBiased(part->ext.tritonSpear.angle, 0x10000, 0x10000, part->flipX, part->flipY, part->affineIndex);
        part->attack = owner->attack;
        if (!gEwramData->gameState.bestiaryPreview)
        {
            box.x = -3;
            box.y = -15;
            box.width = 6;
            box.height = 6;
            HitBox_SetAttack(part, &box);
            Hit_SetAttackOnly(part, 0);
            Hit_Enable(part, 8, TritonSpear_DamagePlayerOnContact, 0);
        }
        part->ext.tritonSpear.owner = owner;
        part->scrollWithBg = 0;
        part->drawFunc = Sprite_DrawEntity;
    }
    return part;
}

#define PART_TARGET_ANGLE(e) ((e)->accelX.whole)
#define PIXEL(v) ((v) < 0 ? -((-(v)) >> 16) : (v) >> 16)
/* Triton spear update. Angle targets are derived from a point 24 pixels
 * below the spear. */
void TritonSpear_Update(struct EwramData_EntityData *spear)
{
    struct EwramData_EntityData *owner = spear->ext.tritonSpear.owner;
    struct HitResult result;
    s8 offsets[32];
    struct SpriteBox box;
    s32 x, y;
    s32 angle;

    memcpy(offsets, sTritonSpearOffsets, sizeof(offsets));
    if (!owner) return;
    if (owner->updateFunc && owner->enemyId == ENEMY_ID_TRITON)
    {
        if (spear->state == TRITON_SPEAR_STATE_INIT && owner->state == TRITON_STATE_DEATH)
        {
            spear->state = TRITON_SPEAR_STATE_ACTIVE;
            spear->scrollWithBg = 1;
            spear->timer = 41;
        }
    restart:
        if (spear->state == TRITON_SPEAR_STATE_INIT)
        {
            switch (spear->subState)
            {
            case TRITON_SPEAR_HELD:
            {
                s32 ownerX = owner->posX.whole;
                spear->posX.whole = ownerX;
                spear->posY.whole = owner->posY.whole + (offsets[owner->animFrame] << 16);
                if (owner->flipX)
                {
                    if (owner->animFrame == 13) spear->posX.whole = ownerX + 0xC0000;
                    else spear->posX.whole = ownerX + 0x140000;
                }
                else
                {
                    if (owner->animFrame == 13) spear->posX.whole = ownerX - 0xB0000;
                    else spear->posX.whole = ownerX - 0x130000;
                }
                if (owner->ext.triton.thrust)
                {
                    spear->subState = TRITON_SPEAR_THROW_UP;
                    spear->timer = 0;
                    spear->scrollWithBg = 1;
                }
                break;
            }
            case TRITON_SPEAR_THROW_UP:
                if (!Entity_IsTimeStopped(owner))
                {
                    spear->posY.whole -= 0x18000;
                    if (spear->posY.whole <= 0x200000)
                    {
                        spear->subState++;
                        spear->timer = 0;
                        PlaySong(0x86);
                    }
                }
                break;
            case TRITON_SPEAR_TURN_DOWN:
                if (!Entity_IsTimeStopped(owner))
                {
                    if (owner->flipX)
                    {
                        spear->ext.tritonSpear.angle -= 0x1000;
                        if (spear->ext.tritonSpear.angle <= 0xC000)
                        {
                            PlaySong(0x86);
                            spear->ext.tritonSpear.angle += 0x10000;
                            if (++spear->timer > 2)
                            {
                                spear->subState++;
                                spear->timer = 0;
                                x = Target_GetX(spear) - spear->posX.whole;
                                {
                                    s32 target = Target_GetY(spear);
                                    s32 base = spear->posY.whole + 0x180000;
                                    y = target - base;
                                }
                                angle = (u16)ArcTan2(x < 0 ? (s16)(-((-x) >> 16)) : x >> 16,
                                                     y < 0 ? (s16)(-((-y) >> 16)) : y >> 16);
                                PART_TARGET_ANGLE(spear) = angle + 0x10000;
                            }
                        }
                    }
                    else
                    {
                        spear->ext.tritonSpear.angle += 0x1000;
                        if (spear->ext.tritonSpear.angle > 0x2BFFF)
                        {
                            PlaySong(0x86);
                            spear->ext.tritonSpear.angle -= 0x10000;
                            if (++spear->timer > 2)
                            {
                                spear->subState++;
                                spear->timer = 0;
                                x = Target_GetX(spear) - spear->posX.whole;
                                {
                                    s32 target = Target_GetY(spear);
                                    s32 base = spear->posY.whole + 0x180000;
                                    y = target - base;
                                }
                                angle = (u16)ArcTan2(x < 0 ? (s16)(-((-x) >> 16)) : x >> 16,
                                                     y < 0 ? (s16)(-((-y) >> 16)) : y >> 16);
                                PART_TARGET_ANGLE(spear) = angle + 0x20000;
                            }
                        }
                    }
                }
                break;
            case TRITON_SPEAR_AIM:
                if (!Entity_IsTimeStopped(owner))
                {
                    if (owner->flipX)
                    {
                        spear->ext.tritonSpear.angle -= 0x1000;
                        if (spear->ext.tritonSpear.angle <= PART_TARGET_ANGLE(spear)) { spear->ext.tritonSpear.angle = PART_TARGET_ANGLE(spear); spear->subState++; }
                    }
                    else
                    {
                        spear->ext.tritonSpear.angle += 0x1000;
                        if (spear->ext.tritonSpear.angle >= PART_TARGET_ANGLE(spear))
                        {

                            spear->ext.tritonSpear.angle = PART_TARGET_ANGLE(spear);
                            spear->subState++;
                        }
                    }
                }
                break;
            case TRITON_SPEAR_LAUNCH:
                if (!Entity_IsTimeStopped(owner))
                {
                    if (++spear->timer == 11)
                    {
                        angle = spear->ext.tritonSpear.angle;
                        x = Cos(angle);
                        y = Sin(angle);
                        angle = 0xB0000;
                        x = FixedMultiply(x, angle);
                        y = FixedMultiply(y, angle);
                        TritonSpear_SpawnEffect(spear, x, y);
                    }
                    if (spear->timer > 59)
                    {
                        spear->subState++;
                        angle = spear->ext.tritonSpear.angle;
                        x = Cos(angle);
                        y = Sin(angle);
                        angle = 0x40000;
                        spear->velX.whole = FixedMultiply(x, angle);
                        spear->velY.whole = FixedMultiply(y, angle);
                        PlaySong(SE_SWING);
                    }
                }
                break;
            case TRITON_SPEAR_FLY:
                if (!Entity_IsTimeStopped(owner))
                {
                    EntityMove(spear);
                    if (EntityIsOutsideScreen(spear, 2))
                    {
                        s32 ownerX;
                        spear->subState++;
                        ownerX = owner->posX.whole;
                        spear->posX.whole = ownerX;
                        if (owner->flipX) spear->posX.whole = ownerX + 0x140000;
                        else spear->posX.whole = ownerX - 0x130000;
                        spear->posY.whole = 0xF00000;
                        spear->ext.tritonSpear.angle = 0x1C000;
                    }
                }
                break;
            case TRITON_SPEAR_RETURN:
                if (!Entity_IsTimeStopped(owner))
                {
                    s32 ownerX = owner->posX.whole;
                    spear->posX.whole = ownerX;
                    spear->posX.whole = ownerX + (owner->flipX ? 0x140000 : -0x130000);
                    spear->posY.whole -= 0x18000;
                    if (owner->posY.whole - 0x300000 >= spear->posY.whole)
                    {
                        /* Keep the shared zero to reproduce the original stores. */
                        spear->ext.triton.thrust = 1;
                        owner->ext.triton.thrust = 0;
                        spear->subState = TRITON_SPEAR_HELD;
                        spear->scrollWithBg = 0;
                        goto restart;
                    }
                }
                break;
            }
        }
        angle = spear->ext.tritonSpear.angle;
        x = Cos(angle);
        y = Sin(angle);
        angle = 0xC0000;
        x = FixedMultiply(x, angle);
        y = FixedMultiply(y, angle);
        if (!gEwramData->gameState.bestiaryPreview)
        {
            box.x = PIXEL(x) - 3;
            box.y = PIXEL(y) - 3;
            box.width = 6;
            box.height = 6;
            HitBox_SetAttack(spear, &box);
        }
        /* Reuse angle here: a separate expression changes agbcc register allocation. */
        angle = spear->ext.tritonSpear.angle - 0xC000;
        ObjAffine_SetBiased(angle, 0x10000, 0x10000, spear->flipX, spear->flipY, spear->affineIndex);
        if (spear->state == TRITON_SPEAR_STATE_ACTIVE)
        {
            spear->hidden = Entity_GetVisibilityPattern(spear->timer--);
            if (owner->state == TRITON_STATE_DELETE)
            {
                spear->state = TRITON_SPEAR_STATE_DEATH;
                spear->timer = 4;
            }
        }
        if (spear->state == TRITON_SPEAR_STATE_DEATH)
        {
            if ((s8)spear->timer-- == 0)
            {
                Effect_SpawnAt(spear->posX.whole, spear->posY.whole, spear->spriteLayer - 1);
                spear->deleteRequested = 1;
                ObjAffine_Free(spear->affineIndex);
            }
        }
        if (spear->state == TRITON_SPEAR_STATE_INIT && !gEwramData->gameState.bestiaryPreview)
            Hit_CheckWithPlayer(&result, spear);
        return;
    }
    EntityDelete(spear);
}

/* Triton attacks: homing shot and wave particles. */
#define SHOT_ACCEL(e) ((e)->accelX.whole)
#define SHOT_MAX_SPEED(e) ((e)->accelY.whole)

/* Create the homing shot (TritonHomingShot_Update) at the owner + (x, y),
 * starting towards the side the target is on. */
void Triton_SpawnHomingShot(struct EwramData_EntityData *owner, s32 x, s32 y)
{
    struct EwramData_EntityData *shot = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, TritonHomingShot_Update);
    struct SpriteBox box = {-2, -2, 4, 4};
    if (shot != NULL)
    {
        s32 graphics;
        shot->posX.whole = owner->posX.whole + x;
        shot->posY.whole = owner->posY.whole + y;
        shot->flipX = Entity_IsTargetRight(shot);
        shot->velX.whole = shot->flipX ? Q16(0.5) : -Q16(0.5);
        shot->velY.whole = 0;
        SHOT_ACCEL(shot) = 0x800;
        SHOT_MAX_SPEED(shot) = 0xC000;
        shot->spriteLayer = owner->spriteLayer - 1;
        graphics = ObjGfx_Find(sTritonGfx);
        shot->basePalette = 7;
        Sprite_Attach(shot, sTritonSpriteSheet, graphics, 7);
        Anim_StartIndexed(shot, 7, 0, 0);
        Anim_Update(shot);
        Hit_Enable(shot, 8, TritonHomingShot_DamagePlayerOnContact, TritonHomingShot_OnHit);
        HitBox_SetAttack(shot, &box);
        HitBox_SetBody(shot, &box);
        shot->hit.flags &= ~HIT_NO_DAMAGE;
        shot->hit.flags &= ~HIT_NO_ATTACK;
        shot->attack = owner->attack * 3 / 4;
        shot->ext.tritonShot.owner = owner;
        shot->scrollWithBg = 1;
        shot->drawFunc = Sprite_DrawEntity;
    }
}
/* Homing shot: after 50 frames accelerate towards the target (at most
 * SHOT_MAX_SPEED horizontally and half of it vertically); despawn after 180
 * frames. */
void TritonHomingShot_Update(struct EwramData_EntityData *entity)
{
    struct HitResult result;
    if (entity->animScriptIndex == 7 && entity->animDone)
        Anim_StartIndexed(entity, 8, 0, 1);
    if (entity->timer > 49)
    {
        s32 x = Target_GetX(entity) - entity->posX.whole;
        s32 y;
        {
            s32 target = Target_GetY(entity);
            s32 base = entity->posY.whole + 0x100000;
            y = target - base;
        }
        if (x < -0x10000)
        {
            entity->velX.whole -= SHOT_ACCEL(entity);
            if (entity->velX.whole <= -SHOT_MAX_SPEED(entity))
                entity->velX.whole = -SHOT_MAX_SPEED(entity);
        }
        else if (x > 0x10000)
        {
            entity->velX.whole += SHOT_ACCEL(entity);
            if (entity->velX.whole >= SHOT_MAX_SPEED(entity))
                entity->velX.whole = SHOT_MAX_SPEED(entity);
        }
        if (y < -0x10000)
        {
            entity->velY.whole -= SHOT_ACCEL(entity);
            if (entity->velY.whole <= -(SHOT_MAX_SPEED(entity) / 2))
                entity->velY.whole = -(SHOT_MAX_SPEED(entity) / 2);
        }
        else if (y > 0x10000)
        {
            entity->velY.whole += SHOT_ACCEL(entity);
            if (entity->velY.whole >= SHOT_MAX_SPEED(entity) / 2)
                entity->velY.whole = SHOT_MAX_SPEED(entity) / 2;
        }
    }
    EntityMove(entity);
    Anim_Update(entity);
    if (entity->timer++ > 179)
        EntityDelete(entity);
    else if (entity->timer & 1)
        Hit_CheckWithPlayer(&result, entity);
}

/* Create the wave particle (TritonWaveParticle_Update) at the owner + (x,
 * y), its starting angle depending on the owner's facing. */
void Triton_SpawnWaveParticle(struct EwramData_EntityData *owner, s32 x, s32 y)
{
    struct EwramData_EntityData *effect = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, TritonWaveParticle_Update);
    if (effect != NULL)
    {
        s32 graphics;
        effect->posX.whole = owner->posX.whole + x;
        effect->posY.whole = owner->posY.whole + y;
        effect->spriteLayer = owner->spriteLayer - 1;
        graphics = ObjGfx_Find(sTritonGfx);
        Sprite_Attach(effect, sTritonSpriteSheet, graphics, 6);
        Anim_StartIndexed(effect, 6, 0, 1);
        Anim_Update(effect);
        effect->flipX = 0;
        effect->scrollWithBg = 1;
        effect->drawFunc = Sprite_DrawEntity;
        if (owner->flipX)
        {
            effect->ext.tritonWave.angle = 0x1F000;
            effect->timer = 24;
        }
        else
        {
            effect->ext.tritonWave.angle = 0x19000;
            effect->timer = 8;
        }
    }
}
/* Wave particle: swing the angle back and forth while moving, blink out
 * and despawn after 60 frames or off screen. */
void TritonWaveParticle_Update(struct EwramData_EntityData *entity)
{
    struct HitResult result;
    if (entity->state == 0)
    {
        u32 time = (u8)++entity->timer;
        if (time <= 15)
            entity->ext.tritonWave.angle += 0x400;
        else if (time <= 30)
        {
            entity->ext.tritonWave.angle -= 0x400;
            if (time > 29) entity->timer = 0;
        }
        EntitySetVelocityFromAngle(entity, entity->ext.tritonWave.angle, 0x10000);
        EntityMove(entity);
        entity->hidden = Entity_GetVisibilityPattern(60 - entity->ext.tritonWave.age);
        if (entity->ext.tritonWave.age++ > 59)
            EntityDelete(entity);
        else if (EntityIsOutsideScreen(entity, 1))
            EntityDelete(entity);
    }
}

/**
 * @brief 87C24 | Same as DevilPart_DamagePlayerOnContact.
 */
void TritonSpear_DamagePlayerOnContact(struct EwramData_EntityData *entity)
{
    struct PlayerContactDamage contactDamage;

    contactDamage.attack = entity->attack;
    contactDamage.attributes = 1;
    contactDamage.unused = 0;
    contactDamage.reaction = 1;
    contactDamage.sourceX = entity->posX.whole;
    contactDamage.sourceY = entity->posY.whole;
    Player_ApplyContactDamage(&contactDamage);
}

/* Homing shot contact: Player_ApplyContactDamage at the position and set
 * timer to 0xFA. */
void TritonHomingShot_DamagePlayerOnContact(struct EwramData_EntityData *entity)
{
    struct PlayerContactDamage effect;
    effect.attack = entity->attack;
    effect.attributes = 0;
    effect.unused = 0;
    effect.reaction = 0;
    effect.sourceX = entity->posX.whole;
    effect.sourceY = entity->posY.whole;
    entity->timer = 0xFA;
    Player_ApplyContactDamage(&effect);
}
/* Only set timer to 0xFA (callbacks registered with
 * TritonHomingShot_DamagePlayerOnContact). */
void TritonHomingShot_OnHit(struct EwramData_EntityData *entity)
{
    entity->timer = 0xFA;
}
/* Create the effect entity TritonEffect_Update at the owner + (x, y), one layer
 * below, facing the same way. */
void TritonSpear_SpawnEffect(struct EwramData_EntityData *owner, s32 x, s32 y)
{
    struct EwramData_EntityData *effect = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, TritonEffect_Update);
    if (effect != NULL)
    {
        s32 graphics;
        effect->posX.whole = owner->posX.whole + x;
        effect->posY.whole = owner->posY.whole + y;
        effect->spriteLayer = owner->spriteLayer - 1;
        graphics = ObjGfx_Find(sTritonGfx);
        Sprite_Attach(effect, sTritonSpriteSheet, graphics, 6);
        Anim_StartIndexed(effect, 9, 0, 0);
        Anim_Update(effect);
        effect->flipX = owner->flipX;
        effect->scrollWithBg = 1;
        effect->drawFunc = Sprite_DrawEntity;
    }
}

/**
 * @brief 87D24 | Same as LegionWalkingCorpse_LoadGraphics.
 */
u8 Triton_LoadGraphics(struct EwramData_EntityData *entity)
{
    s32 gfx = ObjGfx_LoadResource(sTritonGfx, 0);

    if (gfx < 0)
        return 0;
    entity->basePalette = ObjPalette_FindOrLoadVariant(sTritonPalette, 0);
    Sprite_Attach(entity, sTritonSpriteSheet, gfx, entity->basePalette);
    entity->drawFunc = Sprite_DrawEntity;
    return 1;
}

/**
 * @brief 87D70 | Same as Enemy_DamagePlayerOnContact.
 */
void Triton_DamagePlayerOnContact(struct EwramData_EntityData *entity)
{
    Entity_DamagePlayerOnContact(entity, 0, 0, 0);
}

/**
 * @brief 87D9C | Same as GolemIdleEffect_Update.
 */
void TritonEffect_Update(struct EwramData_EntityData *entity)
{
    Anim_Update(entity);
    if (entity->animDone)
        EntityDelete(entity);
}
