/*
 * Dead Crusader.
 */
#include "core.h"
#include "player_core.h"
#include "graphics.h"
#include "entity_util.h"
#include "structs/ewram.h"
#include "gameplay.h"
#include "sound.h"
#include "enemy_common.h"
#include "entity_common.h"
#include "math_anim.h"
#include "obj_gfx.h"
#include "obj_palette.h"
#include "data/data_118B48.h"
#include "hitbox.h"
#include "damage_numbers.h"
#include "entity_motion.h"
#include "entity_hit.h"
#include "constants/songs.h"

void DeadCrusader_UpdateWalk(struct EwramData_EntityData *entity);
void DeadCrusader_UpdateAttack(struct EwramData_EntityData *entity);
u8 DeadCrusader_LoadGraphics(struct EwramData_EntityData *entity);
void DeadCrusader_DamagePlayerOnContact(struct EwramData_EntityData *entity);
void DeadCrusader_OnHit(struct EwramData_EntityData *entity, struct EwramData_EntityData *attacker, u16 *hit);

/* States of DeadCrusader (entity->state), named after the update function the dispatcher calls. */
enum {
    DEAD_CRUSADER_STATE_WALK = 0,
    DEAD_CRUSADER_STATE_ATTACK = 1,
    DEAD_CRUSADER_STATE_FRAGMENT_DEATH = 2,
    DEAD_CRUSADER_STATE_ANIM_ONLY = 3,
};

/* entity->subState of DeadCrusader_UpdateWalk */
enum {
    DEAD_CRUSADER_WALK_WAIT_FOR_TARGET = 0,
    DEAD_CRUSADER_WALK_ADVANCE = 1,
    DEAD_CRUSADER_WALK_RETREAT = 2,
    DEAD_CRUSADER_WALK_GUARD = 5,
};

/* entity->subState of DeadCrusader_UpdateAttack */
enum {
    DEAD_CRUSADER_ATTACK_START = 0,
    DEAD_CRUSADER_ATTACK_WIND_UP = 1,
    DEAD_CRUSADER_ATTACK_SWING = 2,
    DEAD_CRUSADER_ATTACK_SWING_END = 3,
    DEAD_CRUSADER_ATTACK_UNUSED = 4,
    DEAD_CRUSADER_ATTACK_COMBO_START = 5,
    DEAD_CRUSADER_ATTACK_COMBO = 6,
};

/**
 * @brief 8F1F4 | Dead Crusader update: clears ext.deadCrusader.guarding, wakes when on screen
 * (Player_TrackEntity; skipped entirely while off screen unless dying), hidden
 * off screen (hidden), Enemy_UpdateHitFlash unless dying, DEAD_CRUSADER_STATE_WALK / _ATTACK
 * (DeadCrusader_UpdateWalk / DeadCrusader_UpdateAttack), 2 dying (Enemy_UpdateFragmentDeath), 3 animation only;
 * then Entity_AnimateWithBoxes and Enemy_CheckHitPlayer.
 */
void EnemyDeadCrusaderUpdate(struct EwramData_EntityData *entity)
{
    struct HitResult result;

    entity->ext.deadCrusader.guarding = 0;
    if (entity->state != DEAD_CRUSADER_STATE_FRAGMENT_DEATH)
    {
        if (EntityIsOutsideScreen(entity, 4))
            return;
        if (Entity_IsInRect(entity, -16, 0, 272, 176))
            Player_TrackEntity(entity);
    }
    if (EntityIsOutsideScreen(entity, 4))
        entity->hidden = 1;
    else
        entity->hidden = 0;
    if (entity->state != DEAD_CRUSADER_STATE_FRAGMENT_DEATH)
        Enemy_UpdateHitFlash(entity);
    if (Entity_IsTimeStopped(entity) && entity->state != DEAD_CRUSADER_STATE_FRAGMENT_DEATH)
    {
        Hit_CheckWithPlayer(&result, entity);
        return;
    }
    switch (entity->state)
    {
    case DEAD_CRUSADER_STATE_WALK:
        DeadCrusader_UpdateWalk(entity);
        break;
    case DEAD_CRUSADER_STATE_ATTACK:
        DeadCrusader_UpdateAttack(entity);
        break;
    case DEAD_CRUSADER_STATE_FRAGMENT_DEATH:
        Enemy_UpdateFragmentDeath(entity);
        break;
    case DEAD_CRUSADER_STATE_ANIM_ONLY:
        Anim_Update(entity);
        return;
    }
    Entity_AnimateWithBoxes(entity);
    Enemy_CheckHitPlayer(entity);
}

/**
 * @brief 8F2D0 | Same as EnemySkeletonKnightCreate.
 */
void EnemyDeadCrusaderCreate(struct EwramData_EntityData *entity)
{
    if (!DeadCrusader_LoadGraphics(entity))
    {
        EntityDelete(entity);
        return;
    }
    Anim_StartIndexed(entity, 0, 0, 1);
    Anim_Update(entity);
    Enemy_ResetFromTemplate(entity);
    if (gEwramData->gameState.bestiaryPreview)
    {
        entity->state = DEAD_CRUSADER_STATE_ANIM_ONLY;
        return;
    }
    if (Anim_GetMaxBoxCount(entity) > 1)
        Hit_EnableContact(entity, 8, DeadCrusader_DamagePlayerOnContact, DeadCrusader_OnHit);
    else
        Hit_Enable(entity, 8, DeadCrusader_DamagePlayerOnContact, DeadCrusader_OnHit);
    Entity_UpdateBoxes(entity);
    Entity_SnapToGround(entity);
    entity->state = DEAD_CRUSADER_STATE_WALK;
}

/**
 * @brief 8F364 | Enemy walk AI like Persephone_UpdateWalk (subState): wakes on
 * the player box 0xB4 x 0x60 (or Enemy_IsDamaged), walks towards (state DEAD_CRUSADER_STATE_ATTACK) /
 * away from (DEAD_CRUSADER_STATE_FRAGMENT_DEATH) the player at 0.75 px, turning every 60 frames; landing
 * with a player attack or soul makes it stop and crouch (animation
 * 7, DEAD_CRUSADER_WALK_GUARD, guarding = 1) for 60 frames. Attacks (DEAD_CRUSADER_STATE_ATTACK) at random when
 * the player is in the 0x50 box.
 */
void DeadCrusader_UpdateWalk(struct EwramData_EntityData *entity)
{
    s32 res;
    s32 m;

    switch (entity->subState)
    {
    case DEAD_CRUSADER_WALK_WAIT_FOR_TARGET:
        if (Target_IsInRect((s16)(entity->posX.part16.integer - 0x5A), (s16)(entity->posY.part16.integer - 0x30), 0xB4, 0x60) || Enemy_IsDamaged(entity))
        {
            entity->subState++;
            Anim_StartIndexed(entity, 1, 0, 1);
            entity->velY.whole = Q16(1);
            entity->accelY.whole = 0x2800;
        }
        break;
    case DEAD_CRUSADER_WALK_ADVANCE:
        if (entity->timer++ > 0x3B)
        {
            entity->timer = 0;
            entity->flipX = Entity_IsTargetRight(entity);
        }
        if (entity->flipX)
            entity->velX.whole = Q16(0.75);
        else
            entity->velX.whole = -Q16(0.75);
        res = Entity_MoveWithCollision(entity, 0x10000, -0x200000, 0x80000, 8);
        if (!(res & 4))
            break;
        res = Player_GetFocusedActionFlags() & (PLAYER_ACTION_ANY_ATTACK | PLAYER_ACTION_BLUE_SOUL);
        if (res)
        {
            Anim_StartIndexed(entity, 7, 0, 0);
            entity->subState = DEAD_CRUSADER_WALK_GUARD;
            entity->timer = 0;
            entity->ext.deadCrusader.guarding = 1;
            entity->velX.whole = 0;
            entity->accelX.whole = 0;
            entity->velY.whole = Q16(1);
            entity->accelY.whole = 0x2800;
            break;
        }
        if (Target_IsInRect((s16)(entity->posX.part16.integer - 0x28), (s16)(entity->posY.part16.integer - 0x28), 0x50, 0x50))
        {
            if ((RandomNumberGenerator() & 0x7F) <= 0x40)
            {
                entity->state = DEAD_CRUSADER_STATE_ATTACK;
                entity->subState = res;
                entity->timer = res;
                break;
            }
            entity->subState = DEAD_CRUSADER_WALK_RETREAT;
            entity->timer = res;
            entity->velY.whole = Q16(1);
            entity->accelY.whole = 0x2800;
            break;
        }
        res = Entity_ClampXToRoom(entity, 1);
        if (res)
        {
            entity->subState = DEAD_CRUSADER_WALK_RETREAT;
            entity->timer = 0;
            entity->velY.whole = Q16(1);
            entity->accelY.whole = 0x2800;
            break;
        }
        if (EntityIsOutsideScreen(entity, 4))
        {
            Anim_StartIndexed(entity, 0, 0, 1);
            entity->subState = res;
        }
        break;
    case DEAD_CRUSADER_WALK_RETREAT:
        if (entity->timer++ > 0x3B)
        {
            entity->timer = 0;
            entity->flipX = Entity_IsTargetRight(entity);
        }
        if (entity->flipX)
            entity->velX.whole = -Q16(0.75);
        else
            entity->velX.whole = Q16(0.75);
        res = Entity_MoveWithCollision(entity, 0x10000, -0x200000, 0x80000, 8);
        if (!(res & 4))
            break;
        if (Player_GetFocusedActionFlags() & (PLAYER_ACTION_ANY_ATTACK | PLAYER_ACTION_BLUE_SOUL))
        {
            Anim_StartIndexed(entity, 7, 0, 0);
            entity->subState = DEAD_CRUSADER_WALK_GUARD;
            entity->timer = 0;
            entity->ext.deadCrusader.guarding = 1;
            entity->velX.whole = 0;
            entity->accelX.whole = 0;
            entity->velY.whole = Q16(1);
            entity->accelY.whole = 0x2800;
            break;
        }
        if (!Target_IsInRect((s16)(entity->posX.part16.integer - 0x3C), (s16)(entity->posY.part16.integer - 0x28), 0x78, 0x50) || entity->timer > 0x3B)
        {
            entity->flipX = Entity_IsTargetRight(entity);
            entity->subState = DEAD_CRUSADER_WALK_ADVANCE;
            entity->timer = 0;
            entity->velY.whole = Q16(1);
            entity->accelY.whole = 0x2800;
            break;
        }
        if (Entity_ClampXToRoom(entity, 1) || (m = res & 3) != 0)
        {
            entity->flipX = Entity_IsTargetRight(entity);
            entity->subState = DEAD_CRUSADER_WALK_ADVANCE;
            entity->timer = 0;
            entity->velY.whole = Q16(1);
            entity->accelY.whole = 0x2800;
            break;
        }
        if (Target_IsInRect((s16)(entity->posX.part16.integer - 0x28), (s16)(entity->posY.part16.integer - 0x28), 0x50, 0x50) && entity->timer > 0x3B
            && (RandomNumberGenerator() & 0x7F) <= 0x40)
        {
            entity->state = DEAD_CRUSADER_STATE_ATTACK;
            entity->subState = m;
            entity->timer = m;
        }
        break;
    case DEAD_CRUSADER_WALK_GUARD:
        entity->flipX = Entity_IsTargetRight(entity);
        entity->ext.deadCrusader.guarding = 1;
        res = Entity_MoveWithCollision(entity, 0x10000, -0x200000, 0x80000, 8);
        if (!(res & 4))
            break;
        if (entity->timer++ > 0x3B)
        {
            Anim_StartIndexed(entity, 1, 0, 1);
            entity->subState = DEAD_CRUSADER_WALK_ADVANCE;
            entity->timer = 0;
            entity->velY.whole = Q16(1);
            entity->accelY.whole = 0x2800;
        }
        break;
    }
}

/**
 * @brief 8F6E8 | Enemy attack sub-state (as SkeletonKnight_UpdateAttack, file
 * 0x0808F364): animation 2 facing the player, after 38 frames animation 3
 * and with 1/2 chance animation 4 (song 0x85 on frame 11, 30 frames) then
 * 20 frames of animation 3, or else animation 6 repeated four times (song
 * 0x85 on frame 11, 12 frames each); then back to state DEAD_CRUSADER_STATE_WALK.
 */
void DeadCrusader_UpdateAttack(struct EwramData_EntityData *entity)
{
    switch (entity->subState)
    {
    case DEAD_CRUSADER_ATTACK_START:
        entity->flipX = Entity_IsTargetRight(entity);
        Anim_StartIndexed(entity, 2, 0, 0);
        entity->subState++;
        entity->timer = 0;
        break;
    case DEAD_CRUSADER_ATTACK_WIND_UP:
        if (entity->timer++ > 0x25)
        {
            Anim_StartIndexed(entity, 3, 0, 0);
            entity->timer = 0;
            if ((RandomNumberGenerator() & 0x7F) <= 0x3F)
                entity->subState++;
            else
                entity->subState = DEAD_CRUSADER_ATTACK_COMBO_START;
        }
        break;
    case DEAD_CRUSADER_ATTACK_SWING:
        if (entity->timer == 0xB)
            PlaySong(SE_SWING);
        if (entity->timer++ > 0x1D)
        {
            Anim_StartIndexed(entity, 4, 0, 0);
            entity->subState++;
            entity->timer = 0;
        }
        break;
    case DEAD_CRUSADER_ATTACK_SWING_END:
        if (entity->timer++ > 0x13)
        {
            Anim_StartIndexed(entity, 1, 0, 1);
            entity->state = DEAD_CRUSADER_STATE_WALK;
            entity->subState = DEAD_CRUSADER_WALK_ADVANCE;
            entity->timer = 0;
            entity->velY.whole = Q16(1);
            entity->accelY.whole = 0x2800;
        }
        break;
    case DEAD_CRUSADER_ATTACK_UNUSED:
        break;
    case DEAD_CRUSADER_ATTACK_COMBO_START:
        if (entity->timer == 0xB)
            PlaySong(SE_SWING);
        if (entity->timer++ > 0xB)
        {
            Anim_StartIndexed(entity, 6, 0, 0);
            entity->subState++;
            entity->stage = 0;
            entity->timer = 0;
        }
        break;
    case DEAD_CRUSADER_ATTACK_COMBO:
        if (entity->timer++ > 0xB)
        {
            if (entity->stage++ > 2)
            {
                Anim_StartIndexed(entity, 1, 0, 1);
                entity->state = DEAD_CRUSADER_STATE_WALK;
                entity->subState = DEAD_CRUSADER_WALK_ADVANCE;
                entity->timer = 0;
                entity->velY.whole = Q16(1);
                entity->accelY.whole = 0x2800;
            }
            else
            {
                Anim_StartIndexed(entity, 6, 0, 0);
                entity->timer = 0;
            }
        }
        break;
    }
}

/**
 * @brief Hit: while crouching behind the shield (ext.deadCrusader.guarding)
 * take no damage (sound 0x69), else resolve the damage; flash, subtract and
 * show it; at HP <= 0 drop the rewards and die (song 0x72, 0x28 frames, state
 * 2).
 */
void DeadCrusader_OnHit(struct EwramData_EntityData *entity, struct EwramData_EntityData *attacker, u16 *hit)
{
    s32 signedDamage;
    u16 damage = Player_CalculateAttackPower(hit[2]);
    if ((s8)entity->ext.deadCrusader.guarding != 0)
    {
        Hit_ResolveDamage(entity, attacker, hit, 0);
        damage = 0;
        PlaySong(SE_METAL_HIT);
    }
    else damage = Hit_ResolveDamage(entity, attacker, hit, damage);
    entity->hitFlashTimer = 8;
    {
        u16 hp = entity->hp;
        signedDamage = damage;
        signedDamage = (s16)signedDamage;

        entity->hp = hp - signedDamage;
    }
    Entity_ShowDamage(entity, (s16)signedDamage, 0);
    if ((s16)entity->hp <= 0)
    {
        Enemy_DropRewards(entity);
        PlaySong(0x72);
        entity->palette = entity->basePalette;
        entity->timer = 0x28;
        entity->state = DEAD_CRUSADER_STATE_FRAGMENT_DEATH;
        entity->subState = 0;
    }
}

/**
 * @brief 8F8EC | Same as CrumblingPlatform_LoadGraphics.
 */
u8 DeadCrusader_LoadGraphics(struct EwramData_EntityData *entity)
{
    s32 gfx = ObjGfx_LoadResource(sDeadCrusaderSkeletonKnightGfx, 0);

    if (gfx < 0)
        return 0;
    entity->basePalette = ObjPalette_FindOrLoadVariant(sDeadCrusaderSkeletonKnightPalette, 1);
    Sprite_Attach(entity, sDeadCrusaderSkeletonKnightSpriteSheet, gfx, entity->basePalette);
    entity->drawFunc = Sprite_DrawEntity;
    return 1;
}

/**
 * @brief 8F938 | Same as Enemy_DamagePlayerOnContact.
 */
void DeadCrusader_DamagePlayerOnContact(struct EwramData_EntityData *entity)
{
    Entity_DamagePlayerOnContact(entity, 0, 0, 0);
}
