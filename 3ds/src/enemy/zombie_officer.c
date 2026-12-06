/*
 * Zombie Officer: body and pieces.
 */
#include "core.h"
#include "player_core.h"
#include "graphics.h"
#include "structs/ewram.h"
#include "gameplay.h"
#include "sound.h"
#include "enemy_common.h"
#include "entity_common.h"
#include "math_anim.h"
#include "obj_gfx.h"
#include "obj_palette.h"
#include "data/data_118B48.h"
#include "damage_numbers.h"
#include "entity_motion.h"
#include "hitbox.h"
#include "constants/songs.h"
#include "entity_hit.h"

void ZombieOfficer_UpdateWalk(struct EwramData_EntityData *entity);
void ZombieOfficer_UpdateAttack(struct EwramData_EntityData *entity);
void ZombieOfficer_SpawnPiece(struct EwramData_EntityData *entity, s32 x, s32 y, s32 vx, s32 vy, s32 frame);
u8 ZombieOfficer_LoadGraphics(struct EwramData_EntityData *entity);
void ZombieOfficer_DamagePlayerOnContact(struct EwramData_EntityData *entity);
void ZombieOfficer_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit);
void ZombieOfficerPiece_Update(struct EwramData_EntityData *entity);

/* States of ZombieOfficer (entity->state), named after the update function the dispatcher calls. */
enum {
    ZOMBIE_OFFICER_STATE_WALK = 0,
    ZOMBIE_OFFICER_STATE_ATTACK = 1,
    ZOMBIE_OFFICER_STATE_DEATH = 2,
    ZOMBIE_OFFICER_STATE_ANIM_ONLY = 3,
};

/**
 * @brief 92174 | Zombie Officer update (as EnemyZombieSoldierUpdate): ZOMBIE_OFFICER_STATE_WALK
 * / _ATTACK (ZombieOfficer_UpdateWalk / ZombieOfficer_UpdateAttack), _DEATH: on
 * frame 0x28 three body parts ZombieOfficer_SpawnPiece (frames 0x10, 0x11
 * random, 0xF the head 6 px in front and 13 px up), 3 animation only.
 */
void EnemyZombieOfficerUpdate(struct EwramData_EntityData *entity)
{
    struct HitResult result;
    s32 x, y, vx;

    if (Enemy_PreUpdate(entity))
        return;
    switch (entity->state)
    {
    case ZOMBIE_OFFICER_STATE_WALK:
        ZombieOfficer_UpdateWalk(entity);
        break;
    case ZOMBIE_OFFICER_STATE_ATTACK:
        ZombieOfficer_UpdateAttack(entity);
        break;
    case ZOMBIE_OFFICER_STATE_DEATH:
        if (entity->timer == 0x28)
        {
            x = (RandomNumberGenerator() & 0xFFFFF) - 0x80000;
            y = -0x10000 - (RandomNumberGenerator() & 0xFFFFF);
            if (entity->flipX)
                vx = -0x8000 - (RandomNumberGenerator() & 0x7FFF);
            else
                vx = (RandomNumberGenerator() & 0x7FFF) + 0x8000;
            ZombieOfficer_SpawnPiece(entity, x, y, vx, -(RandomNumberGenerator() % 0x18000) - 0x18000, 0x10);
            x = (RandomNumberGenerator() & 0xFFFFF) - 0x80000;
            y = -(RandomNumberGenerator() % 0x180000);
            if (entity->flipX)
                vx = -0x8000 - (RandomNumberGenerator() & 0x7FFF);
            else
                vx = (RandomNumberGenerator() & 0x7FFF) + 0x8000;
            ZombieOfficer_SpawnPiece(entity, x, y, vx, -(RandomNumberGenerator() % 0x18000) - 0x18000, 0x11);
            x = entity->flipX ? 0x60000 : -0x60000;
            y = -0xD0000;
            if (entity->flipX)
                vx = -0x8000 - (RandomNumberGenerator() & 0x7FFF);
            else
                vx = (RandomNumberGenerator() & 0x7FFF) + 0x8000;
            ZombieOfficer_SpawnPiece(entity, x, y, vx, -0x10000 - (RandomNumberGenerator() & 0xFFFF), 0xF);
        }
        Enemy_UpdateFragmentDeath(entity);
        break;
    case ZOMBIE_OFFICER_STATE_ANIM_ONLY:
        Anim_Update(entity);
        return;
    }
    Entity_AnimateWithBoxes(entity);
    Enemy_CheckHitPlayer(entity);
}

/**
 * @brief 92350 | Same as EnemySkeletonKnightCreate.
 */
void EnemyZombieOfficerCreate(struct EwramData_EntityData *entity)
{
    if (!ZombieOfficer_LoadGraphics(entity))
    {
        EntityDelete(entity);
        return;
    }
    Anim_StartIndexed(entity, 0, 0, 1);
    Anim_Update(entity);
    Enemy_ResetFromTemplate(entity);
    if (gEwramData->gameState.bestiaryPreview)
    {
        entity->state = ZOMBIE_OFFICER_STATE_ANIM_ONLY;
        return;
    }
    if (Anim_GetMaxBoxCount(entity) > 1)
        Hit_EnableContact(entity, 8, ZombieOfficer_DamagePlayerOnContact, ZombieOfficer_OnHit);
    else
        Hit_Enable(entity, 8, ZombieOfficer_DamagePlayerOnContact, ZombieOfficer_OnHit);
    Entity_UpdateBoxes(entity);
    Entity_SnapToGround(entity);
    entity->state = ZOMBIE_OFFICER_STATE_WALK;
}

/**
 * @brief Walk state (ZOMBIE_OFFICER_STATE_WALK): on the step frames 3 / 7 face the target and
 * attack (state ZOMBIE_OFFICER_STATE_ATTACK) when it is in the 100 x 70 box; otherwise keep walking.
 */
void ZombieOfficer_UpdateWalk(struct EwramData_EntityData *entity)
{
    if (entity->subState != 0) return;
    if ((entity->animStep == 3 || entity->animStep == 7) && entity->animTimer == 0)
    {
        entity->flipX = Entity_IsTargetRight(entity);
        if (Target_IsInRect((s16)(entity->posX.part16.integer - 50), (s16)(entity->posY.part16.integer - 64), 100, 70))
        {
            entity->state = ZOMBIE_OFFICER_STATE_ATTACK;
            entity->subState = 0;
            return;
        }
        if (entity->flipX) entity->velX.whole = Q16(0.625);
        else entity->velX.whole = -Q16(0.625);
        entity->velY.whole = Q16(1);
        entity->accelY.whole = 0x2800;
    }
    if ((entity->animStep == 2 || entity->animStep == 6) && entity->animTimer == 0) entity->velX.whole = 0;
    Entity_MoveWithCollision(entity, 0x10000, -0x200000, 0x80000, 10);
}

/* ZombieOfficer_UpdateAttack. */
/* animStep and animTimer read as one halfword (as in enemy/harpy.c). */

/**
 * @brief 924AC | Attack: animation 1, sound 0x85 at frame 4; when it ends
 * go back to state ZOMBIE_OFFICER_STATE_WALK with animation 0 and a hop (velX +-0xA000 by facing,
 * velY 0x10000, accelY 0x2800).
 */
void ZombieOfficer_UpdateAttack(struct EwramData_EntityData *entity)
{
    switch (entity->subState)
    {
        case 0:
            Anim_StartIndexed(entity, 1, 0, 0);
            entity->subState++;
            break;
        case 1:
            if (entity->animStep == 4 && entity->animTimer == 0)
                PlaySong(SE_SWING);
            if (entity->animDone)
            {
                Anim_StartIndexed(entity, 0, 0, 1);
                entity->state = ZOMBIE_OFFICER_STATE_WALK;
                entity->subState = 0;
                if (entity->flipX)
                    entity->velX.whole = Q16(0.625);
                else
                    entity->velX.whole = -Q16(0.625);
                entity->velY.whole = Q16(1);
                entity->accelY.whole = 0x2800;
            }
            break;
    }
}

/**
 * @brief 9252C | Hit: flash (hitFlashTimer = 8), subtract the damage from the
 * HP and show it; at HP <= 0 die (Enemy_DropRewards, song 0x70, animation 2,
 * set palette, timer 0x28, ZOMBIE_OFFICER_STATE_DEATH). Same template as
 * WingedSkeleton_OnHit.
 */
void ZombieOfficer_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit)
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
        PlaySong(SE_ENEMY_DEATH_SOFT);
        Anim_StartIndexed(entity, 2, 0, 0);
        entity->palette = entity->basePalette;
        entity->timer = 0x28;
        entity->state = ZOMBIE_OFFICER_STATE_DEATH;
        entity->subState = 0;
    }
}

/**
 * @brief 925B4 | Spawn a ZombieOfficerPiece_Update projectile at entity's
 * position + (x, y) with velocity (vx, vy), animFrame frame, gravity 0x1800,
 * entity's facing and palette, one layer below; floorY keeps entity's y.
 */
void ZombieOfficer_SpawnPiece(struct EwramData_EntityData *entity, s32 x, s32 y, s32 vx, s32 vy, s32 frame)
{
    struct EwramData_EntityData *child = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, ZombieOfficerPiece_Update);

    if (child != NULL)
    {
        s32 gfx;

        child->posX.whole = entity->posX.whole + x;
        child->posY.whole = entity->posY.whole + y;
        child->ext.zombiePiece.floorY = entity->posY.whole;
        child->flipX = entity->flipX;
        child->spriteLayer = entity->spriteLayer - 1;
        gfx = ObjGfx_Find(sZombieOfficerGfx);
        Sprite_Attach(child, sZombieOfficerSpriteSheet, gfx, entity->basePalette);
        child->animFrame = frame;
        child->accelY.whole = 0x1800;
        child->velX.whole = vx;
        child->velY.whole = vy;
        child->scrollWithBg = 1;
        child->drawFunc = Sprite_DrawEntity;
    }
}

/**
 * @brief 92660 | Same as ZombieSoldierPiece_Update.
 */
void ZombieOfficerPiece_Update(struct EwramData_EntityData *entity)
{
    EntityAccelerateAndMove(entity, 0x80000);
    if (entity->posY.whole > entity->ext.zombiePiece.floorY)
        EntityDelete(entity);
}

/**
 * @brief 92680 | Same as LegionWalkingCorpse_LoadGraphics.
 */
u8 ZombieOfficer_LoadGraphics(struct EwramData_EntityData *entity)
{
    s32 gfx = ObjGfx_LoadResource(sZombieOfficerGfx, 0);

    if (gfx < 0)
        return 0;
    entity->basePalette = ObjPalette_FindOrLoadVariant(sZombieOfficerPalette, 0);
    Sprite_Attach(entity, sZombieOfficerSpriteSheet, gfx, entity->basePalette);
    entity->drawFunc = Sprite_DrawEntity;
    return 1;
}

/**
 * @brief 926CC | Same as Enemy_DamagePlayerOnContact.
 */
void ZombieOfficer_DamagePlayerOnContact(struct EwramData_EntityData *entity)
{
    Entity_DamagePlayerOnContact(entity, 0, 0, 0);
}
