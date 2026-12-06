/*
 * Zombie Soldier: body, grenades and pieces.
 */
#include "core.h"
#include "player_core.h"
#include "graphics.h"
#include "structs/ewram.h"
#include "gameplay.h"
#include "sound.h"
#include "enemy_common.h"
#include "entity_common.h"
#include "entity_motion.h"
#include "hitbox.h"
#include "math_anim.h"
#include "obj_gfx.h"
#include "obj_palette.h"
#include "data/data_118B48.h"
#include "damage_numbers.h"
#include "entity_hit.h"
#include "constants/hit_flags.h"
#include "constants/songs.h"

void ZombieSoldier_UpdateWalk(struct EwramData_EntityData *entity);
void ZombieSoldier_UpdateAttack(struct EwramData_EntityData *entity);
void ZombieSoldier_SpawnPiece(struct EwramData_EntityData *entity, s32 x, s32 y, s32 vx, s32 vy, s32 frame);
u8 ZombieSoldier_LoadGraphics(struct EwramData_EntityData *entity);
void ZombieSoldier_DamagePlayerOnContact(struct EwramData_EntityData *entity);
void ZombieSoldier_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit);
void ZombieSoldier_ThrowGrenade(struct EwramData_EntityData *owner, s32 x, s32 y, s32 velX, s32 velY);
void ZombieSoldierGrenade_Update(struct EwramData_EntityData *);
void ZombieSoldierGrenade_DamagePlayerOnContact(struct EwramData_EntityData *);
void ZombieSoldierGrenade_OnHit(struct EwramData_EntityData *, s32, u16 *);
void ZombieSoldierPiece_Update(struct EwramData_EntityData *entity);

/* States of ZombieSoldier (entity->state), named after the update function the dispatcher calls. */
enum {
    ZOMBIE_SOLDIER_STATE_WALK = 0,
    ZOMBIE_SOLDIER_STATE_ATTACK = 1,
    ZOMBIE_SOLDIER_STATE_DEATH = 2,
    ZOMBIE_SOLDIER_STATE_ANIM_ONLY = 3,
};

/* entity->subState of ZombieSoldier_UpdateAttack */
enum {
    ZOMBIE_SOLDIER_ATTACK_SWING_START = 0,
    ZOMBIE_SOLDIER_ATTACK_SWING = 1,
    ZOMBIE_SOLDIER_ATTACK_GRENADE_THROW = 10,
    ZOMBIE_SOLDIER_ATTACK_GRENADE_END = 11,
};

/* States of ZombieSoldierGrenade (entity->state). */
enum {
    ZOMBIE_SOLDIER_GRENADE_STATE_BOUNCE = 0,
    ZOMBIE_SOLDIER_GRENADE_STATE_EXPLODE = 1,
    ZOMBIE_SOLDIER_GRENADE_STATE_BURST = 2,
};

/**
 * @brief 926F8 | Zombie Soldier update: skipped by Enemy_PreUpdate; ZOMBIE_SOLDIER_STATE_WALK /
 * _ATTACK (ZombieSoldier_UpdateWalk / ZombieSoldier_UpdateAttack), _DEATH: on frame
 * 0x28 two random body parts ZombieSoldier_SpawnPiece (frames 0x13 / 0x14, velX
 * away from the facing), 3 animation only. The 0x30-byte stack buffer is unused
 * in the original.
 */
void EnemyZombieSoldierUpdate(struct EwramData_EntityData *entity)
{
    struct HitResult results[3];
    s32 x, y, vx;

    if (Enemy_PreUpdate(entity))
        return;
    switch (entity->state)
    {
    case ZOMBIE_SOLDIER_STATE_WALK:
        ZombieSoldier_UpdateWalk(entity);
        break;
    case ZOMBIE_SOLDIER_STATE_ATTACK:
        ZombieSoldier_UpdateAttack(entity);
        break;
    case ZOMBIE_SOLDIER_STATE_DEATH:
        if (entity->timer == 0x28)
        {
            x = (RandomNumberGenerator() & 0xFFFFF) - 0x80000;
            y = -0x10000 - (RandomNumberGenerator() & 0xFFFFF);
            if (entity->flipX)
                vx = -0x8000 - (RandomNumberGenerator() & 0x7FFF);
            else
                vx = (RandomNumberGenerator() & 0x7FFF) + 0x8000;
            ZombieSoldier_SpawnPiece(entity, x, y, vx, -(RandomNumberGenerator() % 0x18000) - 0x18000, 0x13);
            x = (RandomNumberGenerator() & 0xFFFFF) - 0x80000;
            y = -(RandomNumberGenerator() % 0x180000);
            if (entity->flipX)
                vx = -0x8000 - (RandomNumberGenerator() & 0x7FFF);
            else
                vx = (RandomNumberGenerator() & 0x7FFF) + 0x8000;
            ZombieSoldier_SpawnPiece(entity, x, y, vx, -(RandomNumberGenerator() % 0x18000) - 0x18000, 0x14);
        }
        Enemy_UpdateFragmentDeath(entity);
        break;
    case ZOMBIE_SOLDIER_STATE_ANIM_ONLY:
        Anim_Update(entity);
        return;
    }
    Entity_AnimateWithBoxes(entity);
    Enemy_CheckHitPlayer(entity);
}

/**
 * @brief 92868 | Same as EnemySkeletonKnightCreate.
 */
void EnemyZombieSoldierCreate(struct EwramData_EntityData *entity)
{
    if (!ZombieSoldier_LoadGraphics(entity))
    {
        EntityDelete(entity);
        return;
    }
    Anim_StartIndexed(entity, 0, 0, 1);
    Anim_Update(entity);
    Enemy_ResetFromTemplate(entity);
    if (gEwramData->gameState.bestiaryPreview)
    {
        entity->state = ZOMBIE_SOLDIER_STATE_ANIM_ONLY;
        return;
    }
    if (Anim_GetMaxBoxCount(entity) > 1)
        Hit_EnableContact(entity, 8, ZombieSoldier_DamagePlayerOnContact, ZombieSoldier_OnHit);
    else
        Hit_Enable(entity, 8, ZombieSoldier_DamagePlayerOnContact, ZombieSoldier_OnHit);
    Entity_UpdateBoxes(entity);
    Entity_SnapToGround(entity);
    entity->state = ZOMBIE_SOLDIER_STATE_WALK;
}

/**
 * @brief 928FC | Zombie Soldier ZOMBIE_SOLDIER_STATE_WALK (walk): while on the ground
 * (animStep 1 / 5, animTimer clear) it faces the player and, with the player
 * in an 80x70 area in front, attacks with 1/2 chance (state ZOMBIE_SOLDIER_STATE_ATTACK, animation
 * 1), or with 1/4 chance when within 220x70 (state ZOMBIE_SOLDIER_STATE_ATTACK with ZOMBIE_SOLDIER_ATTACK_GRENADE_THROW,
 * animation 2); otherwise walks at 0x4000 / frame. Stopped in the air
 * (animStep 0 / 4); moves via Entity_MoveWithCollision.
 */
void ZombieSoldier_UpdateWalk(struct EwramData_EntityData *entity)
{
    if (entity->subState != 0)
        return;
    if ((entity->animStep == 1 || entity->animStep == 5) && entity->animTimer == 0)
    {
        entity->flipX = Entity_IsTargetRight(entity);
        if (Target_IsInRect((s16)(entity->posX.part16.integer - 0x28), (s16)(entity->posY.part16.integer - 0x40), 0x50, 0x46)
            && (RandomNumberGenerator() & 0x7F) <= 0x3F)
        {
            entity->state = ZOMBIE_SOLDIER_STATE_ATTACK;
            entity->subState = 0;
            Anim_StartIndexed(entity, 1, 0, 0);
            return;
        }
        if ((RandomNumberGenerator() & 0x7F) <= 0x1F
            && Target_IsInRect((s16)(entity->posX.part16.integer - 0x6E), (s16)(entity->posY.part16.integer - 0x40), 0xDC, 0x46))
        {
            entity->state = ZOMBIE_SOLDIER_STATE_ATTACK;
            entity->subState = ZOMBIE_SOLDIER_ATTACK_GRENADE_THROW;
            Anim_StartIndexed(entity, 2, 0, 0);
            return;
        }
        if (entity->flipX)
            entity->velX.whole = Q16(0.25);
        else
            entity->velX.whole = -Q16(0.25);
        entity->velY.whole = Q16(1);
        entity->accelY.whole = 0x2800;
    }
    if ((entity->animStep == 0 || entity->animStep == 4) && entity->animTimer == 0)
        entity->velX.whole = 0;
    Entity_MoveWithCollision(entity, 0x10000, -0x200000, 0x80000, 8);
}

/**
 * @brief Attack state machine (ZOMBIE_SOLDIER_STATE_ATTACK): melee swing (sound 0x85) or, from
 * ZOMBIE_SOLDIER_ATTACK_GRENADE_THROW, throw a grenade (ZombieSoldier_ThrowGrenade); then back to the walk
 * state.
 */
void ZombieSoldier_UpdateAttack(struct EwramData_EntityData *entity)
{
    s32 ky = -0x250000;

    switch (entity->subState)
    {
        case ZOMBIE_SOLDIER_ATTACK_SWING_START:
            entity->subState = ZOMBIE_SOLDIER_ATTACK_SWING;
            break;
        case ZOMBIE_SOLDIER_ATTACK_SWING:
            if (entity->animStep == 2 && entity->animTimer == 0)
                PlaySong(SE_SWING);
            if (entity->animDone)
            {
                Anim_StartIndexed(entity, 0, 0, 1);
                entity->state = ZOMBIE_SOLDIER_STATE_WALK;
                entity->subState = 0;
                entity->velX.whole = 0;
                entity->velY.whole = Q16(1);
                entity->accelY.whole = 0x2800;
            }
            break;
        case ZOMBIE_SOLDIER_ATTACK_GRENADE_THROW:
            entity->flipX = Entity_IsTargetRight(entity);
            if (entity->animStep == 10 && entity->animTimer == 0)
            {
                s32 offset;
                s32 vx;

                offset = entity->flipX ? 0x100000 : -0x100000;
                vx = (Target_GetX(entity) - (entity->posX.whole + offset)) / 44;
                if (entity->flipX)
                {
                    if (vx > 0x13FFF)
                        vx = 0x14000;
                }
                else if (vx <= -0x14000)
                {
                    vx = -0x14000;
                }
                ZombieSoldier_ThrowGrenade(entity, offset, ky, vx, -0x20000);
                entity->subState++;
            }
            break;
        case ZOMBIE_SOLDIER_ATTACK_GRENADE_END:
            if (entity->animDone)
            {
                Anim_StartIndexed(entity, 0, 0, 1);
                entity->state = ZOMBIE_SOLDIER_STATE_WALK;
                entity->subState = 0;
                entity->velX.whole = 0;
                entity->velY.whole = Q16(1);
                entity->accelY.whole = 0x2800;
            }
            break;
    }
}

/**
 * @brief 92B38 | Hit: flash (hitFlashTimer = 8), subtract the damage from the
 * HP and show it; at HP <= 0 die (Enemy_DropRewards, song 0x70, animation 3,
 * set palette, timer 0x28, ZOMBIE_SOLDIER_STATE_DEATH). Same template as
 * WingedSkeleton_OnHit.
 */
void ZombieSoldier_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit)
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
        Anim_StartIndexed(entity, 3, 0, 0);
        entity->palette = entity->basePalette;
        entity->timer = 0x28;
        entity->state = ZOMBIE_SOLDIER_STATE_DEATH;
        entity->subState = 0;
    }
}

/**
 * @brief Throw a grenade from owner + (x, y) with (velX, velY) under gravity;
 * contact ZombieSoldierGrenade_DamagePlayerOnContact, hit
 * ZombieSoldierGrenade_OnHit.
 */
void ZombieSoldier_ThrowGrenade(struct EwramData_EntityData *owner, s32 x, s32 y, s32 velX, s32 velY)
{
    struct EwramData_EntityData *shot = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, ZombieSoldierGrenade_Update);
    struct SpriteBox box = {-2, -2, 4, 4};
    if (shot != NULL)
    {
        s32 graphics;
        shot->posX.whole = owner->posX.whole + x;
        shot->posY.whole = owner->posY.whole + y;
        shot->velX.whole = velX;
        shot->velY.whole = velY;
        shot->accelY.whole = 0x1800;
        shot->flipX = owner->flipX;
        shot->spriteLayer = owner->spriteLayer - 1;
        graphics = ObjGfx_Find(sZombieSoldierGfx);
        shot->basePalette = owner->basePalette;
        Sprite_Attach(shot, sZombieSoldierSpriteSheet, graphics, shot->basePalette);
        shot->animFrame = 0x12;
        Hit_Enable(shot, 8, ZombieSoldierGrenade_DamagePlayerOnContact, ZombieSoldierGrenade_OnHit);
        HitBox_SetAttack(shot, &box);
        HitBox_SetBody(shot, &box);
        shot->hit.flags &= ~HIT_NO_DAMAGE;
        shot->hit.flags &= ~HIT_NO_ATTACK;
        shot->enemyId = owner->enemyId;
        shot->attack = owner->attack;
        shot->scrollWithBg = 1;
        shot->drawFunc = Sprite_DrawEntity;
        shot->timer = 0;
    }
}


/**
 * @brief 92CCC | Falling spark bomb: ZOMBIE_SOLDIER_GRENADE_STATE_BOUNCE bounces with
 * Entity_MoveWithPointCollision (velY / 3, ceiling -0x40000), reversing velY on
 * bit 2 (song 0x11B on the first bounce) and exploding (ZOMBIE_SOLDIER_GRENADE_STATE_BURST, song 0x76) on
 * the second bounce or on landing; deleted off screen. States 1/2 emit random
 * sparks (Effect_SpawnFadingParticle, every odd frame
 * Effect_SpawnParticleAnim0, a burst Effect_SpawnConfiguredParticle on frame
 * 3); ZOMBIE_SOLDIER_GRENADE_STATE_BURST also grows a centred hit box (corner -2 - frame / 2) for 15
 * frames and dies after 0x17 frames.
 */
void ZombieSoldierGrenade_Update(struct EwramData_EntityData *entity)
{
    struct HitResult result;
    struct HitBoxBits rect = { -12, -12, 24, 24 };
    s32 res;
    s32 r, a, b;
    
    if (entity->state == ZOMBIE_SOLDIER_GRENADE_STATE_BOUNCE)
    {
        res = Entity_MoveWithPointCollision(entity, entity->velY.whole / 3, -0x40000);
        if (res & 4)
        {
            entity->velY.whole = -entity->velY.whole;
            if (++entity->timer > 1)
            {
                entity->state = ZOMBIE_SOLDIER_GRENADE_STATE_BURST;
                PlaySong(SE_PROJECTILE_IMPACT);
                return;
            }
            PlaySong(0x11B);
        }
        if (res & 8)
        {
            entity->state = ZOMBIE_SOLDIER_GRENADE_STATE_BURST;
            PlaySong(SE_PROJECTILE_IMPACT);
            return;
        }
        if (EntityIsOutsideScreen(entity, 2))
            { EntityDelete(entity); return; }
        Hit_CheckWithPlayer(&result, entity);
        return;
    }
    else if (entity->state == ZOMBIE_SOLDIER_GRENADE_STATE_EXPLODE)
    {
        entity->hidden = 1;
        entity->timer++;
        r = RandomNumberGenerator() & 0xFFFF;
        a = Cos(r);
        b = Sin(r);
        a = FixedMultiply(a, 0x10000);
        b = FixedMultiply(b, 0x10000);
        Effect_SpawnFadingParticle(entity->posX.whole, entity->posY.whole, a, b, entity->spriteLayer, 1);
        if (entity->timer == 3)
            Effect_SpawnConfiguredParticle(entity->posX.whole, entity->posY.whole, 0, 0, entity->spriteLayer, 1, 7, 5);
        if (entity->timer & 1)
        {
            r = RandomNumberGenerator() & 0xFFFF;
            a = Cos(r);
            b = Sin(r);
            a = FixedMultiply(a, 0x10000);
            b = FixedMultiply(b, 0x10000);
            Effect_SpawnParticleAnim0(entity->posX.whole, entity->posY.whole, a, b, entity->spriteLayer);
        }
        if (entity->timer <= 6)
            return;
        EntityDelete(entity);
        return;
    }
    else if (entity->state == ZOMBIE_SOLDIER_GRENADE_STATE_BURST)
    {
        entity->hidden = 1;
        entity->timer++;
        if (entity->timer <= 8)
        {
            r = RandomNumberGenerator() & 0xFFFF;
            a = Cos(r);
            b = Sin(r);
            a = FixedMultiply(a, 0x10000);
            b = FixedMultiply(b, 0x10000);
            Effect_SpawnFadingParticle(entity->posX.whole, entity->posY.whole, a, b, entity->spriteLayer, 1);
            if (entity->timer == 3)
                Effect_SpawnConfiguredParticle(entity->posX.whole, entity->posY.whole, 0, 0, entity->spriteLayer, 1, 7, 5);
            if (entity->timer & 1)
            {
                r = RandomNumberGenerator() & 0xFFFF;
                a = Cos(r);
                b = Sin(r);
                a = FixedMultiply(a, 0x10000);
                b = FixedMultiply(b, 0x10000);
                Effect_SpawnParticleAnim0(entity->posX.whole, entity->posY.whole, a, b, entity->spriteLayer);
            }
        }
        if (entity->timer <= 14)
        {
            rect.x = 0xFE - entity->timer / 2;
            rect.y = 0xFE - entity->timer / 2;
            rect.w = (rect.x < 0 ? -rect.x : rect.x) * 2;
            rect.h = (rect.y < 0 ? -rect.y : rect.y) * 2;
            HitBox_SetAttack(entity, &rect);
            entity->hit.flags |= HIT_NO_DAMAGE;
        }
        if (entity->timer > 0x17)
        {
            EntityDelete(entity);
            return;
        }
        if (entity->timer <= 0x12)
        {
            Hit_CheckWithPlayer(&result, entity);
        }
        else
            entity->hit.flags |= HIT_NO_ATTACK;
    }
}

/**
 * @brief 92FCC | Same as ZombieOfficer_SpawnPiece.
 */
void ZombieSoldier_SpawnPiece(struct EwramData_EntityData *entity, s32 x, s32 y, s32 vx, s32 vy, s32 frame)
{
    struct EwramData_EntityData *child = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, ZombieSoldierPiece_Update);

    if (child != NULL)
    {
        s32 gfx;

        child->posX.whole = entity->posX.whole + x;
        child->posY.whole = entity->posY.whole + y;
        child->ext.zombiePiece.floorY = entity->posY.whole;
        child->flipX = entity->flipX;
        child->spriteLayer = entity->spriteLayer - 1;
        gfx = ObjGfx_Find(sZombieSoldierGfx);
        Sprite_Attach(child, sZombieSoldierSpriteSheet, gfx, entity->basePalette);
        child->animFrame = frame;
        child->accelY.whole = 0x1800;
        child->velX.whole = vx;
        child->velY.whole = vy;
        child->scrollWithBg = 1;
        child->drawFunc = Sprite_DrawEntity;
    }
}

/**
 * @brief 93078 | Fall (max 0x80000); delete below y floorY.
 */
void ZombieSoldierPiece_Update(struct EwramData_EntityData *entity)
{
    EntityAccelerateAndMove(entity, 0x80000);
    if (entity->posY.whole > entity->ext.zombiePiece.floorY)
        EntityDelete(entity);
}

/**
 * @brief 93098 | Contact: Player_ApplyContactDamage(attack, 2, 0, 1); from
 * ZOMBIE_SOLDIER_GRENADE_STATE_BOUNCE go to ZOMBIE_SOLDIER_GRENADE_STATE_EXPLODE with sound 0x76.
 */
void ZombieSoldierGrenade_DamagePlayerOnContact(struct EwramData_EntityData *entity)
{
    struct PlayerContactDamage contactDamage;

    contactDamage.attack = entity->attack;
    contactDamage.attributes = 2;
    contactDamage.unused = 0;
    contactDamage.reaction = 1;
    contactDamage.sourceX = entity->posX.whole;
    contactDamage.sourceY = entity->posY.whole;
    Player_ApplyContactDamage(&contactDamage);
    if (entity->state == ZOMBIE_SOLDIER_GRENADE_STATE_BOUNCE)
    {
        entity->state = ZOMBIE_SOLDIER_GRENADE_STATE_EXPLODE;
        entity->timer = 0;
        PlaySong(SE_PROJECTILE_IMPACT);
    }
}

/**
 * @brief 930E0 | Hit: hit effect, sound 0x76, ZOMBIE_SOLDIER_GRENADE_STATE_EXPLODE.
 */
void ZombieSoldierGrenade_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit)
{
    Player_CalculateAttackPower(hit[2]);
    PlaySong(SE_PROJECTILE_IMPACT);
    entity->state = ZOMBIE_SOLDIER_GRENADE_STATE_EXPLODE;
    entity->subState = 0;
    entity->timer = 0;
}

/**
 * @brief 93100 | Load the graphics of Zombie Soldier; 0 when no slot is free.
 */
u8 ZombieSoldier_LoadGraphics(struct EwramData_EntityData *entity)
{
    s32 gfx = ObjGfx_LoadResource(sZombieSoldierGfx, 0);

    if (gfx < 0)
        return 0;
    entity->basePalette = ObjPalette_FindOrLoadVariant(sZombieSoldierPalette, 0);
    Sprite_Attach(entity, sZombieSoldierSpriteSheet, gfx, entity->basePalette);
    entity->drawFunc = Sprite_DrawEntity;
    return 1;
}

/**
 * @brief 9314C | Player_ApplyContactDamage with (attack, 0, 0, 0) at the entity
 * position (same as Chaos2Part_DamagePlayerOnContact).
 */
void ZombieSoldier_DamagePlayerOnContact(struct EwramData_EntityData *entity)
{
    Entity_DamagePlayerOnContact(entity, 0, 0, 0);
}
