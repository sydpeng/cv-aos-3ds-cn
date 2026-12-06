/*
 * Kicker Skeleton.
 */
#include "core.h"
#include "sound.h"
#include "player_core.h"
#include "graphics.h"
#include "structs/ewram.h"
#include "enemy_common.h"
#include "entity_common.h"
#include "evil_butcher.h"
#include "math_anim.h"
#include "obj_gfx.h"
#include "obj_palette.h"
#include "effects.h"
#include "data/data_118B48.h"
#include "data/data_4F1444.h"
#include "constants/songs.h"

extern s32 __divsi3(s32, s32);

void KickerSkeleton_OnHit(struct EwramData_EntityData *entity, struct EwramData_EntityData *attacker, u16 *hit);

/* States of KickerSkeleton (entity->state). */
enum {
    KICKER_SKELETON_STATE_IDLE = 0,
    KICKER_SKELETON_STATE_KICK = 1,
    KICKER_SKELETON_STATE_DEATH = 2,
    KICKER_SKELETON_STATE_PREVIEW = 3,
};

/* entity->subState of KickerSkeleton_UpdateKick */
enum {
    KICKER_SKELETON_KICK_START = 0,
    KICKER_SKELETON_KICK_CROUCH = 1,
    KICKER_SKELETON_KICK_LEAP = 2,
    KICKER_SKELETON_KICK_RISE = 3,
    KICKER_SKELETON_KICK_WIND_UP = 4,
    KICKER_SKELETON_KICK_DIVE = 5,
    KICKER_SKELETON_KICK_BRAKE = 6,
    KICKER_SKELETON_KICK_LAND = 7,
};

/**
 * @brief Attack state (1): prepare, leap and dive-kick with afterimages, then
 * land and brake before returning to idle. Kick flag 1 controls the enhanced
 * contact damage.
 */
void KickerSkeleton_UpdateKick(struct EwramData_EntityData *entity)
{
    s32 flags;
    s32 x;
    s32 y;
    s32 timer;
    struct EwramData_EntityData *particle;
    switch (entity->subState)
    {
    case KICKER_SKELETON_KICK_START:
        Entity_FaceTarget(entity);
        entity->subState = KICKER_SKELETON_KICK_CROUCH;
        /* fall through */
    case KICKER_SKELETON_KICK_CROUCH:
        Anim_StartIndexed(entity, 3, 0, 0);
        entity->subState = KICKER_SKELETON_KICK_LEAP;
        break;
    case KICKER_SKELETON_KICK_LEAP:
        if (!(entity->animFlags & ANIM_FLAG_FINISHED)) break;
        Anim_StartIndexed(entity, 4, 0, 0);
        entity->ext.kickerSkeleton.speed = 0x8000;
        entity->velY.whole = -Q16(3);
        entity->accelY.whole = 0x1000;
        entity->subState = KICKER_SKELETON_KICK_RISE;
        break;
    case KICKER_SKELETON_KICK_RISE:
        flags = Entity_Walk(entity, entity->ext.kickerSkeleton.speed, sKickerSkeletonWalkProfile, 0);
        if (flags & 4) entity->subState = KICKER_SKELETON_KICK_LAND;
        else if (entity->velY.whole >= -Q16(1.5))
        {
            Entity_FaceTarget(entity);
            Anim_StartIndexed(entity, 6, 0, 0);
            entity->subState = KICKER_SKELETON_KICK_WIND_UP;
        }
        break;
    case KICKER_SKELETON_KICK_WIND_UP:
        Entity_Walk(entity, entity->ext.kickerSkeleton.speed, sKickerSkeletonWalkProfile, 0);
        /* The ROM tests the frame and its adjacent byte as one halfword. */
        if (entity->animStep != 5 || entity->animTimer != 0) break;
        Anim_StartIndexed(entity, 5, 0, 0);
        Afterimage_Create(entity, 0x30, 0xC, 0x11);
        Afterimage_Create(entity, 0x30, 6, 0x10);
        entity->ext.kickerSkeleton.speed = 0x28000;
        entity->velY.whole = Q16(3);
        entity->ext.kickerSkeleton.flags |= KICKER_SKELETON_FLAG_KICKING;
        PlaySong(SE_DASH);
        entity->subState = KICKER_SKELETON_KICK_DIVE;
        break;
    case KICKER_SKELETON_KICK_DIVE:
        flags = Entity_Walk(entity, entity->ext.kickerSkeleton.speed, sKickerSkeletonWalkProfile, 0);
        if (flags & 8)
        {
            Anim_StartIndexed(entity, 3, 0, 0);
            entity->ext.kickerSkeleton.flags &= ~KICKER_SKELETON_FLAG_KICKING;
            PlaySong(0x127);
            entity->subState = KICKER_SKELETON_KICK_BRAKE;
        }
        break;
    case KICKER_SKELETON_KICK_BRAKE:
        flags = Entity_Walk(entity, entity->ext.kickerSkeleton.speed, sKickerSkeletonWalkProfile, 0);
        {
            s32 speed = entity->ext.kickerSkeleton.speed;
            s32 value = 31;
            value *= speed;
            entity->ext.kickerSkeleton.speed = __divsi3(value, 32);
        }
        if ((s32)entity->ext.kickerSkeleton.speed <= 0x7FFF)
        {
            Anim_StartIndexed(entity, 0, 0, 1);
            entity->state = KICKER_SKELETON_STATE_IDLE;
            entity->stage = 0;
            entity->subState = 0;
            break;
        }
        if (!(flags & 8)) break;
        if (flags & 3) entity->ext.kickerSkeleton.speed = 0;
        if ((s32)entity->ext.kickerSkeleton.speed <= 0xBFFF) break;
        timer = entity->timer + 1;
        entity->timer = timer;
        if (timer & 3) break;
        x = entity->posX.whole + (RandomSigned(0x10) << 16);
        y = entity->posY.whole + (RandomSigned(4) << 16) + 0xC0000;
        particle = Effect_SpawnShared(x, y, (RandomNumberGenerator() & 1) + 4, 6);
        if (particle == NULL) break;
        particle->drawSkip = 1;
        particle->velX.whole = Q16(0.5);
        if (entity->flipX) particle->velX.whole = -particle->velX.whole;
        particle->accelY.whole = -(RandomNumberGenerator() & 0x3FF);
        break;
    case KICKER_SKELETON_KICK_LAND:
        flags = Entity_Walk(entity, entity->ext.kickerSkeleton.speed, sKickerSkeletonWalkProfile, 0);
        if (flags & 8)
        {
            Anim_StartIndexed(entity, 0, 0, 1);
            entity->state = KICKER_SKELETON_STATE_IDLE;
            entity->stage = 0;
            entity->subState = 0;
        }
        break;
    }
}

/**
 * @brief Spawn seven sprite fragments (frames 26 through 32) with random
 * velocities and stored attacker-relative horizontal direction. Return
 * nonzero immediately so the dispatcher removes the enemy.
 */
s32 KickerSkeleton_UpdateDeath(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *fragment;
    s32 frame;
    s32 graphics;
    PlaySong(0x6B);
    for (frame = 0x1A; frame <= 0x20; frame++)
    {
        fragment = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, Effect_UpdateSpriteDebris);
        if (fragment == NULL) continue;
        fragment->posX.whole = entity->posX.whole;
        fragment->posY.whole = entity->posY.whole;
        fragment->velX.whole = entity->ext.kickerSkeleton.hitSide * (((RandomNumberGenerator() & 7) << 14) + 0x8000);
        fragment->velY.whole = (((RandomNumberGenerator() & 0xF) - 8) << 12) - 0x28000;
        fragment->accelY.whole = Q16(0.125);
        fragment->spriteLayer = entity->spriteLayer;
        graphics = ObjGfx_Find(sKickerSkeletonGfx);
        Sprite_Attach(fragment, sKickerSkeletonSpriteSheet, graphics, entity->basePalette);
        fragment->flipX = entity->flipX;
        fragment->drawFunc = Sprite_DrawEntity;
        fragment->scrollWithBg = 1;
        fragment->timer = (RandomNumberGenerator() & 0xF) + 0x28;
        fragment->animFrame = frame;
    }
    return 1;
}

void EnemyKickerSkeletonCreate(struct EwramData_EntityData *entity)
{
    if (!Entity_LoadGraphics(entity, sKickerSkeletonGfx, sKickerSkeletonPalette, 0, sKickerSkeletonSpriteSheet))
    {
        EntityDelete(entity);
        return;
    }
    Enemy_ResetFromTemplate(entity);
    entity->spriteLayer = 0x13;
    Anim_StartIndexed(entity, 0, 0, 1);
    Anim_Update(entity);
    if (gEwramData->gameState.bestiaryPreview)
        entity->state = KICKER_SKELETON_STATE_PREVIEW;
    else
    {
        Entity_EnableBoxes(entity, KickerSkeleton_DamagePlayerOnContact, KickerSkeleton_OnHit);
        Entity_UpdateBoxes(entity);
        Entity_SnapToGround(entity);
        entity->posY.part16.integer -= 0x10;
        entity->scrollWithBg = 1;
        entity->state = KICKER_SKELETON_STATE_IDLE;
    }
}

void EnemyKickerSkeletonUpdate(struct EwramData_EntityData *entity)
{
    if (Enemy_PreUpdate(entity)) return;
    switch (entity->state)
    {
    case KICKER_SKELETON_STATE_IDLE:
        if (entity->subState == 0)
        {
            if (!(RandomNumberGenerator() & 0x3F))
                Anim_StartIndexed(entity, RandomNumberGenerator() & 1, 0, 1);
            if (Target_IsNearEntity(entity, 0xC8, 0x50) || Enemy_IsDamaged(entity))
            {
                entity->state = KICKER_SKELETON_STATE_KICK;
                entity->stage = 0;
                entity->subState = 0;
            }
        }
        break;
    case KICKER_SKELETON_STATE_KICK: KickerSkeleton_UpdateKick(entity); break;
    case KICKER_SKELETON_STATE_DEATH:
        if (KickerSkeleton_UpdateDeath(entity))
        {
            EntityDelete(entity);
            return;
        }
        break;
    case KICKER_SKELETON_STATE_PREVIEW:
        Anim_Update(entity);
        return;
    }
    Enemy_CheckHitPlayer(entity);
    if (entity->state != KICKER_SKELETON_STATE_DEATH) Entity_AnimateWithBoxes(entity);
}

/**
 * @brief Apply enemy damage; on defeat drop rewards, store the attacker-
 * relative fragment direction, restore the palette and enter death KICKER_SKELETON_STATE_DEATH.
 */
void KickerSkeleton_OnHit(struct EwramData_EntityData *entity, struct EwramData_EntityData *attacker, u16 *hit)
{
    if (Enemy_TakeDamage(entity, (s32)attacker, hit))
    {
        Enemy_DropRewards(entity);
        {

            entity->ext.kickerSkeleton.hitSide = 1;
            if (entity->posX.whole < attacker->posX.whole)
                entity->ext.kickerSkeleton.hitSide = -entity->ext.kickerSkeleton.hitSide;
        }
        entity->palette = entity->basePalette;
        entity->state = KICKER_SKELETON_STATE_DEATH;
        entity->stage = 0;
        entity->subState = 0;
    }
}
