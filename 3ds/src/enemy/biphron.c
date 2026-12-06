/*
 * Biphron: create, walk, death, attack, shots and flames, debris and graphics.
 */
#include "core.h"
#include "graphics.h"
#include "gameplay.h"
#include "structs/ewram.h"
#include "sound.h"
#include "player_core.h"
#include "enemy_common.h"
#include "entity_common.h"
#include "entity_motion.h"
#include "hitbox.h"
#include "math_anim.h"
#include "obj_gfx.h"
#include "obj_palette.h"
#include "data/data_118B48.h"
#include "data/data_4F1444.h"
#include "damage_numbers.h"
#include "entity_hit.h"
#include "constants/hit_flags.h"
#include "constants/songs.h"

u8 Biphron_LoadGraphics(struct EwramData_EntityData *entity);
void Biphron_DamagePlayerOnContact(struct EwramData_EntityData *entity);
void Biphron_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit);
void Biphron_SpawnDebris(struct EwramData_EntityData *entity, s32 x, s32 y, s32 layer, s32 mode);
void Biphron_ThrowShot(struct EwramData_EntityData *entity, s32 offsetX, s32 offsetY);
void BiphronFlame_Update(struct EwramData_EntityData *entity);
void BiphronShot_Update(struct EwramData_EntityData *entity);
void BiphronShot_DamagePlayerOnContact(struct EwramData_EntityData *entity);

/* States of Biphron (entity->state), named after the update function the dispatcher calls. */
enum {
    BIPHRON_STATE_WALK = 0,
    BIPHRON_STATE_ATTACK = 1,
    BIPHRON_STATE_DEATH = 2,
    BIPHRON_STATE_ANIM_ONLY = 3,
};

/* entity->subState of Biphron_UpdateDeath */
enum {
    BIPHRON_DEATH_FALL = 0,
    BIPHRON_DEATH_COLLAPSE = 1,
    BIPHRON_DEATH_BURN = 2,
};

/**
 * @brief 99C5C | Same as EnemySkeletonKnightCreate.
 */
void EnemyBiphronCreate(struct EwramData_EntityData *entity)
{
    if (!Biphron_LoadGraphics(entity))
    {
        EntityDelete(entity);
        return;
    }
    Anim_StartIndexed(entity, 0, 0, 1);
    Anim_Update(entity);
    Enemy_ResetFromTemplate(entity);
    if (gEwramData->gameState.bestiaryPreview)
    {
        entity->state = BIPHRON_STATE_ANIM_ONLY;
        return;
    }
    if (Anim_GetMaxBoxCount(entity) > 1)
        Hit_EnableContact(entity, 8, Biphron_DamagePlayerOnContact, Biphron_OnHit);
    else
        Hit_Enable(entity, 8, Biphron_DamagePlayerOnContact, Biphron_OnHit);
    Entity_UpdateBoxes(entity);
    Entity_SnapToGround(entity);
    entity->state = BIPHRON_STATE_WALK;
}

/* Walking motion with a delayed chance to begin the nearby-player action. */
void Biphron_UpdateWalk(struct EwramData_EntityData *entity)
{
    switch (entity->subState)
    {
    case 0:
        entity->flipX = Entity_IsTargetRight(entity);
        if (entity->flipX) entity->velX.whole = Q16(0.25);
        else entity->velX.whole = -Q16(0.25);
        entity->velY.whole = Q16(1);
        entity->accelY.whole = 0x2800;
        entity->subState++;
        /* fall through */
    case 1:
        if (Entity_MoveWithCollision(entity, 0x10000, -0x200000, 0x80000, 8) & 4)
        {
            if (entity->timer++ > 59)
            {
                entity->timer = 0;
                entity->subState = 0;
                if (Target_IsInRect((s16)(entity->posX.part16.integer - 90), (s16)(entity->posY.part16.integer - 100), 180, 200))
                {
                    if ((RandomNumberGenerator() & 127) <= 47)
                    {
                        entity->state = BIPHRON_STATE_ATTACK;
                        entity->subState = 0;
                    }
                }
            }
        }
        break;
    }
}

/**
 * @brief 99DB8 | Enemy attack animation: on frame 1 spawn two dust puffs
 * (Effect_SpawnParticleAnim0), on frame 6 start an 0x50-frame phase that every
 * 16th frame (while timer > 0x2F) throws a debris piece (Biphron_SpawnDebris,
 * sound 0x6E) and blinks before deleting itself.
 */
void Biphron_UpdateDeath(struct EwramData_EntityData *entity)
{
    s32 x, y;

    switch (entity->subState)
    {
    case BIPHRON_DEATH_FALL:
        if (entity->animStep == 1 && entity->animTimer == 0)
        {
            Effect_SpawnParticleAnim0(entity->posX.whole, entity->posY.whole, 0, -0x6000, entity->spriteLayer - 1);
            x = entity->posX.whole + (RandomNumberGenerator() & 0x7FFFF) - 0x40000;
            y = entity->posY.whole;
            Effect_SpawnParticleAnim0(x, y, 0, -0x4000, entity->spriteLayer - 1);
            entity->subState++;
        }
        break;
    case BIPHRON_DEATH_COLLAPSE:
        if (entity->animStep == 6 && entity->animTimer == 0)
        {
            entity->subState = BIPHRON_DEATH_BURN;
            entity->timer = 0x50;
        }
        break;
    case BIPHRON_DEATH_BURN:
        if (entity->timer > 0x2F && (entity->timer & 0xF) == 0)
        {
            x = entity->flipX ? 0x80000 : -0x80000;
            x = x + entity->posX.whole + (RandomNumberGenerator() & 0xFFFFF) - 0x80000;
            y = entity->posY.whole - 0x80000;
            Biphron_SpawnDebris(entity, x, y, entity->spriteLayer - 1, 4);
            PlaySong(SE_ENEMY_DEATH);
        }
        entity->hidden = Entity_GetVisibilityPattern(entity->timer);
        if ((s8)--entity->timer <= 0)
            entity->deleteRequested = 1;
        break;
    }
}

/* animStep and animTimer read as one halfword (as in enemy/harpy.c). */

/**
 * @brief 99ED8 | Attack: animation 1; at frame 4 spawn the projectile
 * (Biphron_ThrowShot) 0x1A px in front and play sound 0x78; when the
 * animation ends go back to state BIPHRON_STATE_WALK with animation 0.
 */
void Biphron_UpdateAttack(struct EwramData_EntityData *entity)
{
    switch (entity->subState)
    {
        case 0:
            Anim_StartIndexed(entity, 1, 0, 0);
            entity->subState++;
            break;
        case 1:
            if (entity->animStep == 4 && entity->animTimer == 0)
            {
                Biphron_ThrowShot(entity, entity->flipX ? 0x1A0000 : -0x1A0000, 0);
                PlaySong(0x78);
            }
            if (entity->animDone)
            {
                Anim_StartIndexed(entity, 0, 0, 1);
                entity->state = BIPHRON_STATE_WALK;
                entity->subState = 0;
            }
            break;
    }
}

/**
 * @brief 99F50 | Hit: flash (hitFlashTimer = 8), subtract the damage from the
 * HP and show it; at HP <= 0 die (Enemy_DropRewards, animation 3, set palette,
 * state BIPHRON_STATE_DEATH).
 */
void Biphron_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit)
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
        Anim_StartIndexed(entity, 3, 0, 0);
        entity->palette = entity->basePalette;
        entity->timer = 0;
        entity->state = BIPHRON_STATE_DEATH;
        entity->subState = 0;
    }
}

/**
 * @brief 99FD0 | Spawn the projectile (update BiphronShot_Update, hit callback
 * BiphronShot_DamagePlayerOnContact) at the entity position plus (offsetX,
 * offsetY), thrown forwards (velX +-0x20000, velY 0x40000, accelY 0x2800).
 */
void Biphron_ThrowShot(struct EwramData_EntityData *entity, s32 offsetX, s32 offsetY)
{
    struct EwramData_EntityData *child = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, BiphronShot_Update);
    struct SpriteBox box = { -5, -14, 0x14, 0x0E };
    s32 gfx;

    if (child != NULL)
    {
        child->posX.whole = entity->posX.whole + offsetX;
        child->posY.whole = entity->posY.whole + offsetY;
        child->spriteLayer = entity->spriteLayer;
        gfx = ObjGfx_Find(sBiphronGfx);
        child->basePalette = entity->basePalette;
        Sprite_Attach(child, sBiphronSpriteSheet, gfx, child->basePalette);
        child->hidden = 1;
        Hit_Enable(child, 8, BiphronShot_DamagePlayerOnContact, 0);
        HitBox_SetAttack(child, &box);
        child->hit.flags |= HIT_NO_DAMAGE;
        child->hit.flags &= ~HIT_NO_ATTACK;
        Entity_SnapToGround(child);
        child->enemyId = entity->enemyId;
        child->attack = entity->attack;
        child->scrollWithBg = 1;
        child->drawFunc = Sprite_DrawEntity;
        child->flipX = entity->flipX;
        if (child->flipX)
            child->velX.whole = Q16(2);
        else
            child->velX.whole = -Q16(2);
        child->velY.whole = Q16(4);
        child->accelY.whole = 0x2800;
    }
}

/**
 * @brief 9A0DC | Spawn the projectile's effect (update BiphronFlame_Update) at
 * the entity position plus (offsetX, offsetY), facing like the entity.
 */
void BiphronShot_SpawnFlame(struct EwramData_EntityData *entity, s32 offsetX, s32 offsetY)
{
    struct EwramData_EntityData *child = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, BiphronFlame_Update);
    s32 gfx;

    if (child != NULL)
    {
        child->posX.whole = entity->posX.whole + offsetX;
        child->posY.whole = entity->posY.whole + offsetY;
        child->spriteLayer = entity->spriteLayer;
        gfx = ObjGfx_Find(sBiphronGfx);
        child->basePalette = entity->basePalette;
        Sprite_Attach(child, sBiphronSpriteSheet, gfx, child->basePalette);
        Anim_Start(child, (struct AnimScript *)sBiphronShotAnimScript, 0, 0);
        Anim_Update(child);
        child->hit.flags |= HIT_NO_DAMAGE;
        child->hit.flags |= HIT_NO_ATTACK;
        child->enemyId = entity->enemyId;
        child->scrollWithBg = 1;
        child->drawFunc = Sprite_DrawEntity;
        child->flipX = entity->flipX;
    }
}

/* x and y are function-level variables (globally allocated, as in the original). */
#define EMIT()                                                                                    \
    {                                                                                             \
        x = entity->posX.whole + (RandomNumberGenerator() & 0x7FFFF) - 0x40000;                   \
        y = entity->posY.whole - 0x100000 + (RandomNumberGenerator() & 0x7FFFF);                \
        Effect_SpawnTimedFrameParticle(x, y, 0, -0x2000, entity->spriteLayer - 1, 0, 0, 7, 0x18);                       \
    }

/**
 * @brief 9A198 | Randomly flip, emit a particle on animation frames 1 and
 * 0x101, then delete when the animation ends or advance it.
 */
void BiphronFlame_Update(struct EwramData_EntityData *entity)
{
    struct HitResult result;
    s32 x, y;

    {
        u32 r = RandomNumberGenerator();
        r &= 1;
        entity->flipX = r;
    }
    if (entity->animStep == 1 && entity->animTimer == 0)
        EMIT();
    if (entity->animStep == 1 && entity->animTimer == 1)
        EMIT();
    if (entity->animDone)
        EntityDelete(entity);
    else
        Anim_Update(entity);
}

/**
 * @brief 9A29C | Projectile update: move (Entity_MoveWithCollisionDefault);
 * delete when it stops, lands (bit 2 clear) or leaves the screen; otherwise
 * hitbox and every 4 frames an effect (BiphronShot_SpawnFlame) with sound 0x77.
 */
void BiphronShot_Update(struct EwramData_EntityData *entity)
{
    struct HitResult result;
    s32 x = (s16)entity->posX.part16.integer;

    if (!(Entity_MoveWithCollisionDefault(entity, 0x40000, -0x200000) & 4)
        || x == (s16)entity->posX.part16.integer
        || EntityIsOutsideScreen(entity, 1))
    {
        EntityDelete(entity);
    }
    else
    {
        Hit_CheckWithPlayer(&result, entity);
        if (!(entity->timer++ & 3))
        {
            BiphronShot_SpawnFlame(entity, 0, 0);
            PlaySong(0x77);
        }
    }
}

/**
 * @brief 9A310 | Same as GreatArmorShockwave_DamagePlayerOnContact.
 */
void BiphronShot_DamagePlayerOnContact(struct EwramData_EntityData *entity)
{
    struct PlayerContactDamage contactDamage;

    contactDamage.attack = entity->attack;
    contactDamage.attributes = 2;
    contactDamage.unused = 0;
    contactDamage.reaction = 0;
    contactDamage.sourceX = entity->posX.whole;
    contactDamage.sourceY = entity->posY.whole;
    Player_ApplyContactDamage(&contactDamage);
}

void Biphron_SpawnDebris(struct EwramData_EntityData *parent, s32 x, s32 y, s32 layer, s32 mode)
{
    struct EwramData_EntityData *effect = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, Effect_UpdateParticle);
    if (effect != NULL)
    {
        s32 slot;
        effect->posX.whole = x;
        effect->posY.whole = y;
        effect->velX.whole = 0;
        effect->velY.whole = -Q16(1);
        effect->accelX.whole = 0;
        effect->accelY.whole = 0;
        effect->spriteLayer = layer;
        effect->timer = 0;
        effect->ext.particle.flags = mode;
        slot = ObjGfx_Find(sBiphronGfx);
        effect->basePalette = parent->basePalette;
        Sprite_Attach(effect, sBiphronSpriteSheet, slot, effect->basePalette);
        Anim_StartIndexed(effect, 4, 0, 0);
        Anim_Update(effect);
        effect->scrollWithBg = 1;
        effect->drawFunc = Sprite_DrawEntity;
    }
}

/**
 * @brief 9A3D8 | Same as LegionWalkingCorpse_LoadGraphics.
 */
u8 Biphron_LoadGraphics(struct EwramData_EntityData *entity)
{
    s32 gfx = ObjGfx_LoadResource(sBiphronGfx, 0);

    if (gfx < 0)
        return 0;
    entity->basePalette = ObjPalette_FindOrLoadVariant(sBiphronPalette, 0);
    Sprite_Attach(entity, sBiphronSpriteSheet, gfx, entity->basePalette);
    entity->drawFunc = Sprite_DrawEntity;
    return 1;
}

/**
 * @brief 9A424 | Same as Enemy_DamagePlayerOnContact.
 */
void Biphron_DamagePlayerOnContact(struct EwramData_EntityData *entity)
{
    Entity_DamagePlayerOnContact(entity, 0, 0, 0);
}

/**
 * @brief 9A450 | Biphron update: states 1..2 run Biphron_UpdateWalk /
 * Biphron_UpdateAttack / Biphron_UpdateDeath then movement
 * (Entity_AnimateWithBoxes, Enemy_CheckHitPlayer); state BIPHRON_STATE_ANIM_ONLY only Anim_Update.
 * Nothing while Enemy_PreUpdate reports the entity inactive.
 */
void EnemyBiphronUpdate(struct EwramData_EntityData *entity)
{
    struct HitResult results[3];

    if (Enemy_PreUpdate(entity))
        return;
    switch (entity->state)
    {
        case BIPHRON_STATE_WALK:
            Biphron_UpdateWalk(entity);
            break;
        case BIPHRON_STATE_ATTACK:
            Biphron_UpdateAttack(entity);
            break;
        case BIPHRON_STATE_DEATH:
            Biphron_UpdateDeath(entity);
            break;
        case BIPHRON_STATE_ANIM_ONLY:
            Anim_Update(entity);
            return;
    }
    Entity_AnimateWithBoxes(entity);
    Enemy_CheckHitPlayer(entity);
}
