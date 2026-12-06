/*
 * Axe Armor (the axe update is in the previous, separately compiled file).
 */
#include "axe_armor.h"
#include "core.h"
#include "graphics.h"
#include "structs/ewram.h"
#include "enemy_common.h"
#include "entity_common.h"
#include "math_anim.h"
#include "minotaur.h"
#include "obj_palette.h"
#include "data/data_118B48.h"
#include "data/data_4F1444.h"
#include "player_core.h"
#include "sound.h"
#include "effects.h"
#include "constants/songs.h"


void AxeArmor_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hitData);

/* Axe Armor attack substates (throws the axe AxeArmorAxe_Update) */

/* States of AxeArmor (entity->state), named after the update function the dispatcher calls. */
enum {
    AXE_ARMOR_STATE_WALKING = 0,
    AXE_ARMOR_STATE_ATTACK = 1,
    AXE_ARMOR_STATE_DEATH = 2,
    AXE_ARMOR_STATE_ANIM_ONLY = 3,
};

/* entity->subState of AxeArmor_UpdateAttack */
enum {
    AXE_ARMOR_ATTACK_START = 0,
    AXE_ARMOR_ATTACK_THROW = 1,
    AXE_ARMOR_ATTACK_RETREAT = 2,
    AXE_ARMOR_ATTACK_END = 3,
};

/**
 * @brief Choose a throw animation, create an axe on its event, then retreat or
 * resume walking.
 */
void AxeArmor_UpdateAttack(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *axe;
    u16 dx;
    s32 m1;
    u8 frame;
    s32 speed;
    s32 attack;

    m1 = -1;
    switch (entity->subState)
    {
    case AXE_ARMOR_ATTACK_START:
        if (RandomNumberGenerator() & 1)
        {
            Anim_StartIndexed(entity, 1, 0, 0);
            entity->stage = 0;
        }
        else
        {
            Anim_StartIndexed(entity, 2, 0, 0);
            entity->stage = 1;
        }
        entity->subState = AXE_ARMOR_ATTACK_THROW;
        break;
    case AXE_ARMOR_ATTACK_THROW:
        if (*(u16 *)&entity->animStep == 0x20C)
        {
            axe = Entity_CreateObject(AxeArmorAxe_Update);
            if (axe != NULL)
            {
                dx = -0x18;
                axe->posX.part16.integer = entity->posX.part16.integer;
                axe->posY.part16.integer = entity->posY.part16.integer - 0x10;
                axe->flipX = entity->flipX;
                if (axe->flipX)
                    dx = 0x18;
                {
                    s32 t = (s16)dx;
                    axe->posX.part16.integer += t;
                }
                axe->attack = entity->attack;
                axe->stage = entity->stage;
            }
        }
        if (!(entity->animFlags & ANIM_FLAG_FINISHED))
            break;
        if (((entity->flipX && (s8)Entity_GetTargetDirection(entity) == 1)
             || (!entity->flipX && (s8)Entity_GetTargetDirection(entity) == m1))
            && Entity_GetTargetDistance(entity) <= 99)
            attack = 1;
        else
            attack = 0;
        if (attack)
        {
            Anim_StartIndexed(entity, 0, 0, 0);
            entity->subState = AXE_ARMOR_ATTACK_RETREAT;
        }
        else
            entity->subState = AXE_ARMOR_ATTACK_END;
        break;
    case AXE_ARMOR_ATTACK_RETREAT:
        frame = entity->animStep % 9;
        speed = frame * 0x2800 + 0x1000;
        if (frame > 6)
            speed = 0;
        Entity_Walk(entity, -speed, sAxeArmorWalkProfile, 0x14);
        if (entity->animFlags & ANIM_FLAG_FINISHED)
            entity->subState = 0;
        break;
    case AXE_ARMOR_ATTACK_END:
        entity->state = AXE_ARMOR_STATE_WALKING;
        entity->stage = 0;
        entity->subState = 0;
        Anim_StartIndexed(entity, 0, 0, 1);
        break;
    }
}

/**
 * @brief State 0 starts animation 4 and an upward velocity; state 1 runs for at
 * most 32 frames, emitting rising debris on even frames and a sound plus a
 * second effect every eighth frame. Returns 1 once the animation reports flag
 * 4.
 */
s32 AxeArmor_UpdateDeath(struct EwramData_EntityData *entity)
{
    u8 state = entity->subState;
    switch (state)
    {
    case 0:
        Anim_StartIndexed(entity, 4, 0, 0);
        entity->subState = 1;
        entity->velY.whole = -Q16(40);
        entity->velX.whole = state;
        PlaySong(0x6F);
        break;
    case 1:
    {
        u32 timer;
        s32 y, phase, x;
        timer = entity->timer + 1;
        entity->timer = timer;
        y = entity->posY.whole + entity->velY.whole;
        entity->velY.whole += Q16(1.125);
        phase = entity->velX.whole;
        entity->velX.whole = phase + 0x5000;
        if (entity->animFlags & ANIM_FLAG_FINISHED)
            return 1;
        if ((u8)timer > 0x20)
            break;
        if ((timer & state) == 0)
        {
            struct EwramData_EntityData *debris;
            s32 offset = Sin(phase + 0x9000);
            x = entity->posX.whole + (offset << 4) + RandomSigned(0x40000);
            debris = Effect_SpawnShared(x, y, 1, 8);
            if (debris != NULL)
            {
                debris->velY.whole = Q16(0.5);
                debris->accelY.whole = -0x1000;
            }
        }
        if ((entity->timer & 7) == 0)
        {
            PlaySong(SE_ENEMY_DEATH);
            x = entity->posX.whole + (RandomSigned(16) << 16);
            y += RandomSigned(4) << 16;
            Effect_SpawnShared(x, y, 16, 6);
        }
        break;
    }
    }
    return 0;
}

/**
 * @brief B12C4 | Axe Armor create: load the graphics (delete the enemy when
 * that fails), hit boxes, layer 0x13, sprite 0; state AXE_ARMOR_STATE_ANIM_ONLY when bestiaryPreview is
 * set, otherwise collision callbacks, boxes, one pixel lower, scrollWithBg and
 * state AXE_ARMOR_STATE_WALKING.
 */
void EnemyAxeArmorCreate(struct EwramData_EntityData *entity)
{
    if (!Entity_LoadGraphics(entity, sAxeArmorGfx, sAxeArmorPalette, 0, sAxeArmorSpriteSheet))
    {
        EntityDelete(entity);
        return;
    }
    Enemy_ResetFromTemplate(entity);
    entity->spriteLayer = 0x13;
    Anim_StartIndexed(entity, 0, 0, 1);
    Anim_Update(entity);
    if (gEwramData->gameState.bestiaryPreview)
    {
        entity->state = AXE_ARMOR_STATE_ANIM_ONLY;
        return;
    }
    Entity_EnableBoxes(entity, Enemy_OnContact, AxeArmor_OnHit);
    Entity_UpdateBoxes(entity);
    Entity_SnapToGround(entity);
    entity->posY.part16.integer++;
    entity->scrollWithBg = 1;
    entity->state = AXE_ARMOR_STATE_WALKING;
}

/**
 * @brief Face the target and apply damage; on death drop rewards, restore the
 * palette and enter AXE_ARMOR_STATE_DEATH.
 */
void AxeArmor_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hitData)
{
    Entity_FaceTarget(entity);
    if (Enemy_TakeDamage(entity, attacker, hitData))
    {
        Enemy_DropRewards(entity);
        entity->palette = entity->basePalette;
        entity->state = AXE_ARMOR_STATE_DEATH;
        entity->stage = 0;
        entity->subState = 0;
    }
}

/**
 * @brief Clear axe health so its next update starts destruction.
 */
void AxeArmorAxe_ClearHealth(struct EwramData_EntityData *entity)
{
    entity->hp = 0;
}

/**
 * @brief B13C4 | Axe Armor update: unless Enemy_PreUpdate handles the frame,
 * run the state (0 AxeArmor_UpdateWalking, 1 AxeArmor_UpdateAttack, 2
 * AxeArmor_UpdateDeath - delete when it returns nonzero, 3 only animate) and
 * then Enemy_CheckHitPlayer / Entity_AnimateWithBoxes.
 */
void EnemyAxeArmorUpdate(struct EwramData_EntityData *entity)
{
    if (Enemy_PreUpdate(entity))
        return;
    switch (entity->state)
    {
        case AXE_ARMOR_STATE_WALKING:
            AxeArmor_UpdateWalking(entity);
            break;
        case AXE_ARMOR_STATE_ATTACK:
            AxeArmor_UpdateAttack(entity);
            break;
        case AXE_ARMOR_STATE_DEATH:
            if (AxeArmor_UpdateDeath(entity))
            {
                EntityDelete(entity);
                return;
            }
            break;
        case AXE_ARMOR_STATE_ANIM_ONLY:
            Anim_Update(entity);
            return;
    }
    Enemy_CheckHitPlayer(entity);
    Entity_AnimateWithBoxes(entity);
}
