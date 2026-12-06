/*
 * Medusa Head.
 */
#include "core.h"
#include "player_core.h"
#include "graphics.h"
#include "entity_util.h"
#include "structs/ewram.h"
#include "structs/entity_template.h"
#include "gameplay.h"
#include "sound.h"
#include "enemy_common.h"
#include "entity_common.h"
#include "hitbox.h"
#include "math_anim.h"
#include "obj_gfx.h"
#include "obj_palette.h"
#include "data/data_118B48.h"
#include "damage_numbers.h"
#include "entity_hit.h"
#include "constants/hit_flags.h"

void MedusaHead_UpdateFly(struct EwramData_EntityData *entity);
void MedusaHead_UpdateIdle(struct EwramData_EntityData *entity);
void EnemyMedusaHeadCreate(struct EwramData_EntityData *entity);
s32 MedusaHead_LoadGraphics(struct EwramData_EntityData *entity);
void MedusaHead_DamagePlayerOnContact(struct EwramData_EntityData *entity);
void MedusaHead_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit);

/* States of MedusaHead (entity->state), named after the update function the dispatcher calls. */
enum {
    MEDUSA_HEAD_STATE_FLY = 0,
    MEDUSA_HEAD_STATE_IDLE = 1,
    MEDUSA_HEAD_STATE_FRAGMENT_DEATH = 2,
    MEDUSA_HEAD_STATE_SPAWNER = 3,
    MEDUSA_HEAD_STATE_ANIM_ONLY = 4,
};

/**
 * @brief 93714 | Medusa Head update: a head (MEDUSA_HEAD_STATE_FLY / _IDLE, MedusaHead_UpdateFly
 * / MedusaHead_UpdateIdle) dies off screen (state MEDUSA_HEAD_STATE_FRAGMENT_DEATH) and then decrements the
 * head count of its spawner (spawner, ENEMY_ID_MEDUSA_HEAD); the spawner (MEDUSA_HEAD_STATE_SPAWNER)
 * stays at x 120 and with 1/32 chance creates a head below the limit
 * spawnParam0: x off the left or right room edge depending on Target_GetPixelX
 * / Target_GetFlipXOrOpposite, y 64..127, template hp / mp from
 * sEnemyData.
 */
void EnemyMedusaHeadUpdate(struct EwramData_EntityData *entity)
{
    struct HitResult result;
    struct EwramData_EntityData *parent;
    struct EwramData_EntityData *head;
    s32 x;

    if (entity->state != MEDUSA_HEAD_STATE_SPAWNER)
    {
        if (entity->state != MEDUSA_HEAD_STATE_FRAGMENT_DEATH && Entity_IsInRect(entity, -16, 0, 272, 176))
            Player_TrackEntity(entity);
        if (EntityIsOutsideScreen(entity, 4))
        {
            entity->state = MEDUSA_HEAD_STATE_FRAGMENT_DEATH;
            entity->timer = 1;
        }
    }
    if (Enemy_IsStunned(entity))
    {
        if (entity->state != MEDUSA_HEAD_STATE_FRAGMENT_DEATH)
            Hit_CheckWithPlayer(&result, entity);
        return;
    }
    switch (entity->state)
    {
    case MEDUSA_HEAD_STATE_FLY:
        MedusaHead_UpdateFly(entity);
        break;
    case MEDUSA_HEAD_STATE_IDLE:
        MedusaHead_UpdateIdle(entity);
        break;
    case MEDUSA_HEAD_STATE_FRAGMENT_DEATH:
        Enemy_UpdateFragmentDeath(entity);
        if (entity->deleteRequested)
        {
            parent = entity->ext.medusaHead.spawner;
            if (parent != NULL && parent->updateFunc != NULL && parent->enemyId == ENEMY_ID_MEDUSA_HEAD
                && parent->ext.medusaHead.childCount != 0)
                parent->ext.medusaHead.childCount--;
        }
        break;
    case MEDUSA_HEAD_STATE_SPAWNER:
        entity->posX.whole = 0x780000;
        if ((RandomNumberGenerator() & 0x1F) == 0 && (s32)entity->ext.medusaHead.childCount < entity->spawnParam0)
        {
            head = EntityCreateInRange(ENTITY_SLOT_OBJECT_FIRST, ENTITY_SLOT_OBJECT_LAST, EntityUpdateNothing);
            if (head != NULL)
            {
                entity->ext.medusaHead.childCount++;
                if ((s16)Target_GetPixelX(entity) <= 0x67)
                    head->posX.whole = 0x1000000;
                else if ((s16)Target_GetPixelX(entity) <= 0x88 && (u8)Target_GetFlipXOrOpposite(entity) == 0)
                    head->posX.whole = 0x1000000;
                else
                    head->posX.whole = -0x100000;
                x = (RandomNumberGenerator() & 0x3F) + 0x40;
                head->posY.part16.integer = x;
                head->scrollWithBg = 1;
                head->spawnIndex = 0;
                head->enemyId = entity->enemyId;
                head->spawnParam1 = entity->spawnParam1 & 1;
                head->drawFunc = Sprite_DrawEntity;
                head->hp = sEnemyData[entity->enemyId].hp;
                head->mp = sEnemyData[entity->enemyId].mp;
                head->updateFunc = entity->updateFunc;
                EnemyMedusaHeadCreate(head);
                head->ext.medusaHead.spawner = entity;
            }
        }
        return;
    case MEDUSA_HEAD_STATE_ANIM_ONLY:
        Anim_Update(entity);
        return;
    }
    Anim_Update(entity);
    Enemy_CheckHitPlayer(entity);
}

/**
 * @brief 938E8 | Medusa Head create: deleted when MedusaHead_LoadGraphics fails;
 * frozen time gives state MEDUSA_HEAD_STATE_ANIM_ONLY; otherwise palette 3, box slot 8 (MedusaHead_DamagePlayerOnContact
 * / MedusaHead_OnHit) with box 0x0A0AFBFB; with spawnParam1 bit 1 it is the hidden
 * spawner (MEDUSA_HEAD_STATE_SPAWNER, boxes off), else state MEDUSA_HEAD_STATE_FLY facing Entity_IsTargetRight with velX
 * 0xC000..0xFFFF towards it, accelY 0xC00 and a random wave phase
 * (waveUp, waveFrame, waveLength).
 */
void EnemyMedusaHeadCreate(struct EwramData_EntityData *entity)
{
    u32 box = HITBOX(-5, -5, 10, 10);
    u32 r;

    if ((u8)MedusaHead_LoadGraphics(entity) == 0)
    {
        EntityDelete(entity);
        return;
    }
    Anim_StartIndexed(entity, 0, 0, 1);
    Anim_Update(entity);
    Enemy_ResetFromTemplate(entity);
    if (gEwramData->gameState.bestiaryPreview)
    {
        entity->state = MEDUSA_HEAD_STATE_ANIM_ONLY;
        return;
    }
    entity->spriteLayer = 3;
    Hit_Enable(entity, 8, MedusaHead_DamagePlayerOnContact, MedusaHead_OnHit);
    HitBox_SetAttack(entity, &box);
    HitBox_SetBody(entity, &box);
    entity->hit.flags &= ~HIT_NO_DAMAGE;
    entity->hit.flags &= ~HIT_NO_ATTACK;
    if ((s16)(entity->spawnParam1 & 2))
    {
        entity->state = MEDUSA_HEAD_STATE_SPAWNER;
        entity->hidden = 1;
        entity->hit.flags |= HIT_NO_DAMAGE;
        entity->hit.flags |= HIT_NO_ATTACK;
        return;
    }
    entity->state = MEDUSA_HEAD_STATE_FLY;
    entity->flipX = Entity_IsTargetRight(entity);
    if (entity->flipX)
        entity->velX.whole = (RandomNumberGenerator() & 0x3FFF) + 0xC000;
    else
        entity->velX.whole = -0xC000 - (RandomNumberGenerator() & 0x3FFF);
    entity->accelY.whole = 0xC00;
    r = RandomNumberGenerator() & 1;
    entity->ext.medusaHead.waveUp = r;
    entity->ext.medusaHead.waveFrame = 0;
    r = (RandomNumberGenerator() & 0xF) + 0x2D;
    entity->ext.medusaHead.waveLength = r;
    entity->ext.medusaHead.waveFrame = entity->ext.medusaHead.waveLength / 2;
}

/**
 * @brief Flight state (MEDUSA_HEAD_STATE_FLY): weave up and down (velY +- accelY, direction
 * flipped every waveLength frames) while moving horizontally.
 */
void MedusaHead_UpdateFly(struct EwramData_EntityData *entity)
{
    if (entity->subState != 0) return;
    if ((s8)entity->ext.medusaHead.waveUp != 0) entity->velY.whole -= entity->accelY.whole;
    else entity->velY.whole += entity->accelY.whole;
    if ((s8)++entity->ext.medusaHead.waveFrame >= entity->ext.medusaHead.waveLength)
    {
        entity->ext.medusaHead.waveFrame = 0;
        entity->ext.medusaHead.waveUp ^= 1;
    }
    EntityMove(entity);
    if (entity->velY.whole >= 0)
    {
        if (entity->animScriptIndex == 2)
        {
            if (!(RandomNumberGenerator() & 1)) Anim_StartIndexed(entity, 1, 0, 1);
            else Anim_StartIndexed(entity, 0, 0, 1);
        }
    }
    else if (entity->animScriptIndex != 2) Anim_StartIndexed(entity, 2, 0, 1);
}

/**
 * @brief 93AE0 | Hit: flash (hitFlashTimer = 8), subtract the damage from the
 * HP and show it; at HP <= 0 die (Enemy_DropRewards, song 0x72, animation 3,
 * set palette, timer 0x28, state MEDUSA_HEAD_STATE_FRAGMENT_DEATH). Same template as
 * WingedSkeleton_OnHit.
 */
void MedusaHead_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit)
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
        PlaySong(0x72);
        Anim_StartIndexed(entity, 3, 0, 0);
        entity->palette = entity->basePalette;
        entity->timer = 0x28;
        entity->state = MEDUSA_HEAD_STATE_FRAGMENT_DEATH;
        entity->subState = 0;
    }
}

/**
 * @brief 93B68 | Load the graphics (sMedusaHeadGfx), palette 0 / 1 of
 * sMedusaHeadPalette by bit 0 of spawnParam1 and animation set sMedusaHeadSpriteSheet;
 * returns 0 when ObjGfx_LoadResource fails.
 */
s32 MedusaHead_LoadGraphics(struct EwramData_EntityData *entity)
{
    s32 gfx = ObjGfx_LoadResource(sMedusaHeadGfx, 0);

    if (gfx < 0)
        return 0;

    if (entity->spawnParam1 & 1)
        entity->basePalette = ObjPalette_FindOrLoadVariant(sMedusaHeadPalette, 1);
    else
        entity->basePalette = ObjPalette_FindOrLoadVariant(sMedusaHeadPalette, 0);
    Sprite_Attach(entity, sMedusaHeadSpriteSheet, gfx, entity->basePalette);
    entity->drawFunc = Sprite_DrawEntity;
    return 1;
}

/**
 * @brief 93BCC | Sub-state 0: start the animation (Anim_StartIndexed with
 * 0, 0, 0) and advance the sub-state.
 */
void MedusaHead_UpdateIdle(struct EwramData_EntityData *entity)
{
    if (entity->subState == 0)
    {
        Anim_StartIndexed(entity, 0, 0, 0);
        entity->subState++;
    }
}

/**
 * @brief 93BF0 | Player_ApplyContactDamage with (attack, 0x100 when bit 0 of
 * spawnParam1 is set else 0, 0, 1) at the entity position.
 */
void MedusaHead_DamagePlayerOnContact(struct EwramData_EntityData *entity)
{
    struct PlayerContactDamage contactDamage;

    contactDamage.attack = entity->attack;
    if (entity->spawnParam1 & 1)
        contactDamage.attributes = 0x100;
    else
        contactDamage.attributes = 0;
    contactDamage.unused = 0;
    contactDamage.reaction = 1;
    contactDamage.sourceX = entity->posX.whole;
    contactDamage.sourceY = entity->posY.whole;
    Player_ApplyContactDamage(&contactDamage);
}
