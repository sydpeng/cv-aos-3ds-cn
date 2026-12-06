/*
 * Dead Warrior. The last part of the range also holds the contact damage of the Skull Millione family.
 */
#include "dead_warrior.h"
#include "core.h"
#include "sound.h"
#include "player_core.h"
#include "graphics.h"
#include "entity_util.h"
#include "structs/ewram.h"
#include "structs/enemy_variant_b7e80.h"
#include "enemy_common.h"
#include "entity_common.h"
#include "math_anim.h"
#include "obj_palette.h"
#include "effects.h"
#include "data/data_118B48.h"
#include "data/data_4F1444.h"
#include "constants/songs.h"

void DeadWarrior_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit);

/* States of DeadWarrior (entity->state). */
enum {
    DEAD_WARRIOR_STATE_CHARGE = 0,
    DEAD_WARRIOR_STATE_DEATH = 1,
    DEAD_WARRIOR_STATE_PREVIEW = 2,
};

/* entity->subState of DeadWarrior_UpdateCharge */
enum {
    DEAD_WARRIOR_CHARGE_START = 0,
    DEAD_WARRIOR_CHARGE_WAIT_FOR_TARGET = 1,
    DEAD_WARRIOR_CHARGE_RUN = 2,
    DEAD_WARRIOR_CHARGE_BRAKE = 3,
};

/* entity->subState of DeadWarrior_UpdateDeath */
enum {
    DEAD_WARRIOR_DEATH_START = 0,
    DEAD_WARRIOR_DEATH_FLY = 1,
};

/* States of SkullMillioneFamily (entity->state). */
enum {
    SKULL_MILLIONE_FAMILY_STATE_ATTACK = 2,
};

/**
 * @brief Alive state (0): walk using the stored speed, accelerate, then brake
 * with particles and reverse direction when animation 2 finishes.
 */
void DeadWarrior_UpdateCharge(struct EwramData_EntityData *entity)
{
    s32 timer;
    s32 x;
    s32 y;
    struct EwramData_EntityData *particle;
    Entity_Walk(entity, entity->ext.deadWarrior.speed, sDeadWarriorWalkProfile, 4);
    switch (entity->subState)
    {
    case DEAD_WARRIOR_CHARGE_START:
        entity->ext.deadWarrior.speed = 0;
        entity->stage = 0;
        entity->subState = DEAD_WARRIOR_CHARGE_WAIT_FOR_TARGET;
        /* fall through */
    case DEAD_WARRIOR_CHARGE_WAIT_FOR_TARGET:
        if (Target_IsNearEntity(entity, 0x64, 0x3C) && entity->animStep == 0 && entity->animTimer == 1)
        {
            Anim_StartIndexed(entity, 1, 0, 1);
            entity->subState = DEAD_WARRIOR_CHARGE_RUN;
        }
        /* fall through */
    case DEAD_WARRIOR_CHARGE_RUN:
        if ((u8)((u32)entity->timer % 25) == 0
            && Entity_IsInRect(entity, -0x40, -0x40, 0x170, 0x120)) PlaySong(0x7D);
        entity->timer++;
        if ((s32)entity->ext.deadWarrior.speed <= 0x1FFFF)
            entity->ext.deadWarrior.speed += 0x4000;
        entity->ext.deadWarrior.chargeFrame++;
        if (entity->animStep == 1 && entity->animTimer == 1) entity->stage++;
        if (entity->ext.deadWarrior.chargeFrame > 0x64)
        {
            PlaySong(0x127);
            Anim_StartIndexed(entity, 2, 0, 0);
            entity->subState = DEAD_WARRIOR_CHARGE_BRAKE;
            entity->timer = 0;
        }
        break;
    case DEAD_WARRIOR_CHARGE_BRAKE:
        if ((s32)entity->ext.deadWarrior.speed > 0) entity->ext.deadWarrior.speed -= 0x1000;
        timer = entity->timer + 1;
        entity->timer = timer;
        if (!(timer & 3))
        {
            x = entity->posX.whole;
            y = entity->posY.whole;
            particle = Effect_SpawnShared(x, y, (RandomNumberGenerator() & 1) + 4, 6);
            if (particle != NULL)
            {
                particle->drawSkip = 1;
                particle->velX.whole = Q16(0.5);
                if (entity->flipX) particle->velX.whole = -particle->velX.whole;
            }
        }
        if (entity->animFlags & ANIM_FLAG_FINISHED)
        {
            entity->ext.deadWarrior.chargeFrame = 0;
            Anim_StartIndexed(entity, 0, 0, 1);
            entity->subState = DEAD_WARRIOR_CHARGE_START;
            entity->flipX ^= 1;
        }
        break;
    }
}

/**
 * @brief Death state (1): launch backward and upward, flash and emit
 * particles. Return nonzero when the existing bounds or animation/timer
 * condition allows removal; preserve the timer comparison as written.
 */
s32 DeadWarrior_UpdateDeath(struct EwramData_EntityData *entity)
{
    s32 x;
    s32 timer;
    switch (entity->subState)
    {
    case DEAD_WARRIOR_DEATH_START:
        Anim_StartIndexed(entity, 3, 0, 0);
        entity->subState = DEAD_WARRIOR_DEATH_FLY;
        entity->velX.whole = -Q16(2.5);
        if (entity->flipX) entity->velX.whole = -entity->velX.whole;
        entity->velY.whole = -Q16(2.5);
        entity->accelY.whole = Q16(0.125);
        entity->timer = 0;
        /* fall through */
    case DEAD_WARRIOR_DEATH_FLY:
        if (entity->timer <= 0x27)
        {
            if (Entity_GetVisibilityPattern(0x28 - entity->timer)) entity->palette = 5;
            else entity->palette = entity->basePalette;
        }
        timer = entity->timer + 1;
        entity->timer = timer;
        if (!(timer & 7)) PlaySong(SE_ENEMY_DEATH);
        if (!(entity->timer & 3))
        {
            x = entity->posX.whole + (RandomSigned(0x10) << 16);
            Effect_SpawnShared(x, entity->posY.whole + ((RandomSigned(0x10) - 0x20) << 16), 1, 7);
        }
        EntityAccelerateAndMove(entity, 0x80000);
        if (!Entity_IsInRect(entity, -0x80, -0x40, 0x1F0, 0x120)
            || ((entity->animFlags & ANIM_FLAG_FINISHED) && entity->timer <= 0x80)) return 1;
        break;
    }
    return 0;
}

void EnemyDeadWarriorCreate(struct EwramData_EntityData *entity)
{
    if (!Entity_LoadGraphics(entity, sDeadWarriorGfx, sDeadWarriorPalette, 0, sDeadWarriorSpriteSheet))
    {
        EntityDelete(entity);
        return;
    }
    Enemy_ResetFromTemplate(entity);
    entity->spriteLayer = 0x13;
    Anim_StartIndexed(entity, 0, 0, 1);
    Anim_Update(entity);
    if (gEwramData->gameState.bestiaryPreview)
        entity->state = DEAD_WARRIOR_STATE_PREVIEW;
    else
    {
        Entity_EnableBoxes(entity, Enemy_OnContact, DeadWarrior_OnHit);
        Entity_UpdateBoxes(entity);
        Entity_SnapToGround(entity);
        entity->posY.part16.integer++;
        entity->scrollWithBg = 1;
        entity->state = DEAD_WARRIOR_STATE_CHARGE;
        entity->ext.deadWarrior.chargeFrame = 0x32;
    }
}

/**
 * @brief Apply enemy damage; on defeat drop rewards, restore the palette
 * and enter death DEAD_WARRIOR_STATE_DEATH with the substate counters reset.
 */
void DeadWarrior_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit)
{
    if (Enemy_TakeDamage(entity, attacker, hit))
    {
        Enemy_DropRewards(entity);
        entity->palette = entity->basePalette;
        entity->state = DEAD_WARRIOR_STATE_DEATH;
        entity->stage = 0;
        entity->subState = 0;
    }
}

/* Dead Warrior dispatcher and Skull Millione family effect records. */

void EnemyDeadWarriorUpdate(struct EwramData_EntityData *entity)
{
    if (Enemy_PreUpdate(entity)) return;
    Entity_HideAboveY(entity, -0x10);
    switch (entity->state)
    {
    case DEAD_WARRIOR_STATE_CHARGE: DeadWarrior_UpdateCharge(entity); break;
    case DEAD_WARRIOR_STATE_DEATH:
        if (DeadWarrior_UpdateDeath(entity))
        {
            EntityDelete(entity);
            return;
        }
        break;
    case DEAD_WARRIOR_STATE_PREVIEW:
        Anim_Update(entity);
        return;
    }
    Enemy_CheckHitPlayer(entity);
    Entity_AnimateWithBoxes(entity);
}

/**
 * @brief Apply contact damage using the selected variant record; enable its
 * effect type only in attack SKULL_MILLIONE_FAMILY_STATE_ATTACK. Variant 2 adds the existing
 * player-stat-derived amount to the entity damage value.
 */
void SkullMillioneFamily_DamagePlayerOnContact(struct EwramData_EntityData *entity)
{
    const struct SkullMillioneFamilyVariant *attack = &sSkullMillioneFamilyVariants[(u8)entity->ext.skullMillione.variant];
    struct PlayerContactDamage effect;
    u32 value;
    s32 sum;
    if (entity->state == SKULL_MILLIONE_FAMILY_STATE_ATTACK) effect.attributes = attack->effectType;
    else effect.attributes = 0;
    effect.unused = 0;
    if ((u8)entity->ext.skullMillione.variant != 2)
        effect.attack = entity->attack;
    else
    {
        value = (u16)gEwramData->playerState.equipmentDefenseBonus;
        value <<= 16;
        sum = ((s32)value >> 17) + ((s32)value >> 18);
        sum += gEwramData->playerStatus.maxHP >> 4;
        sum <<= 16; sum = (u32)sum >> 16;
        effect.attack = entity->attack + (u32)sum / 3;
    }
    effect.reaction = attack->effectFlags;
    effect.sourceX = entity->posX.whole;
    effect.sourceY = entity->posY.whole;
    Player_ApplyContactDamage(&effect);
}
