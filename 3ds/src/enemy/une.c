/*
 * Une: body, growth and debris.
 */
#include "core.h"
#include "player_core.h"
#include "graphics.h"
#include "entity_util.h"
#include "structs/ewram.h"
#include "structs/entity_template.h"
#include "enemy_common.h"
#include "entity_common.h"
#include "entity_motion.h"
#include "math_anim.h"
#include "obj_gfx.h"
#include "obj_palette.h"
#include "data/data_118B48.h"
#include "hitbox.h"
#include "damage_numbers.h"
#include "entity_hit.h"
#include "constants/hit_flags.h"

void Une_UpdateGrow(struct EwramData_EntityData *entity);
void Une_UpdateIdle(struct EwramData_EntityData *entity);
u8 Une_LoadGraphics(struct EwramData_EntityData *entity);
void Une_DamagePlayerOnContact(struct EwramData_EntityData *entity);
void Une_OnHit(struct EwramData_EntityData *entity, struct EwramData_EntityData *attacker, u16 *hit);
void Une_SpawnDebris(s32, s32, s32, s32, s32);
void UneDebris_Update(struct EwramData_EntityData *);

/* States of Une (entity->state), named after the update function the dispatcher calls. */
enum {
    UNE_STATE_GROW = 0,
    UNE_STATE_IDLE = 1,
    UNE_STATE_DEATH = 2,
    UNE_STATE_SPAWNER = 3,
    UNE_STATE_ANIM_ONLY = 4,
};

/* entity->subState of Une_UpdateGrow */
enum {
    UNE_GROW_FALL = 0,
    UNE_GROW_SPROUT = 1,
    UNE_GROW_GROW = 2,
    UNE_GROW_WAIT_TO_SPREAD = 3,
    UNE_GROW_SPREAD = 4,
    UNE_GROW_WITHER = 5,
    UNE_GROW_FALL_CHILD = 10,
};

/**
 * @brief 74130 | Une update: unless UNE_STATE_SPAWNER (waiting for its parent), the on-
 * screen test (except while dying), hidden off screen (hidden) and
 * Entity_IsOutsideRoomMap starting the dying UNE_STATE_DEATH; UNE_STATE_GROW / _IDLE
 * (Une_UpdateGrow / Une_UpdateIdle), UNE_STATE_DEATH blinks one frame then sets
 * deleteRequested and decrements the count of the parent (ENEMY_ID_UNE, counter
 * count), 3 finishes once its own count is zero, 4 animation only.
 */
void EnemyUneUpdate(struct EwramData_EntityData *entity)
{
    struct HitResult result;
    struct EwramData_EntityData *parent;

    if (entity->state != UNE_STATE_SPAWNER)
    {
        if (entity->state != UNE_STATE_DEATH && Entity_IsInRect(entity, -16, 0, 272, 176))
            Player_TrackEntity(entity);
        if (EntityIsOutsideScreen(entity, 4))
            entity->hidden = 1;
        else
            entity->hidden = 0;
        if (Entity_IsOutsideRoomMap(entity))
        {
            entity->state = UNE_STATE_DEATH;
            entity->timer = 1;
        }
    }
    if (Enemy_IsStunned(entity))
    {
        if (entity->state != UNE_STATE_DEATH)
            Hit_CheckWithPlayer(&result, entity);
        return;
    }
    switch (entity->state)
    {
    case UNE_STATE_GROW:
        Une_UpdateGrow(entity);
        break;
    case UNE_STATE_IDLE:
        Une_UpdateIdle(entity);
        break;
    case UNE_STATE_DEATH:
        entity->hidden = Entity_GetVisibilityPattern(entity->timer);
        if ((s8)--entity->timer <= 0)
            entity->deleteRequested = 1;
        if (entity->deleteRequested)
        {
            parent = entity->ext.une.spawner;
            if (parent != NULL && parent->updateFunc != NULL && parent->enemyId == ENEMY_ID_UNE
                && parent->ext.uneSpawner.count != 0)
                parent->ext.uneSpawner.count--;
        }
        break;
    case UNE_STATE_SPAWNER:
        if (entity->ext.uneSpawner.count == 0)
            entity->deleteRequested = 1;
        break;
    case UNE_STATE_ANIM_ONLY:
        Anim_Update(entity);
        return;
    }
    Entity_AnimateWithBoxes(entity);
    Enemy_CheckHitPlayer(entity);
}

/**
 * @brief 7427C | Une create: deleted when Une_LoadGraphics fails; frozen time
 * (bestiaryPreview) gives state UNE_STATE_ANIM_ONLY with animation 3; otherwise
 * Entity_EnableBoxes callbacks, and when spawnParam1 is set (also after
 * Entity_SnapToGround) it becomes the waiting UNE_STATE_SPAWNER hidden and without boxes,
 * creating a child Une of the same template that it counts in count (child
 * original = 1); else state UNE_STATE_GROW with timer 60. accelY = 0x2800.
 */
void EnemyUneCreate(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *child;

    if ((u8)Une_LoadGraphics(entity) == 0)
    {
        EntityDelete(entity);
        return;
    }
    Anim_StartIndexed(entity, 0, 0, 1);
    Anim_Update(entity);
    Enemy_ResetFromTemplate(entity);
    if (gEwramData->gameState.bestiaryPreview)
    {
        entity->state = UNE_STATE_ANIM_ONLY;
        Anim_StartIndexed(entity, 3, 0, 1);
        Anim_Update(entity);
        return;
    }
    Entity_EnableBoxes(entity, Une_DamagePlayerOnContact, Une_OnHit);
    if (entity->spawnParam1 != 0)
    {
        Entity_SnapToGround(entity);
        if (entity->spawnParam1 != 0)
        {
            entity->state = UNE_STATE_SPAWNER;
            entity->hidden = 1;
            entity->hit.flags |= HIT_NO_DAMAGE;
            entity->hit.flags |= HIT_NO_ATTACK;
            child = EntityCreateInRange(ENTITY_SLOT_OBJECT_FIRST, ENTITY_SLOT_OBJECT_LAST, EntityUpdateNothing);
            if (child != NULL)
            {
                child->posX.whole = entity->posX.whole;
                child->posY.whole = entity->posY.whole;
                child->scrollWithBg = 1;
                child->spawnIndex = 0;
                child->enemyId = entity->enemyId;
                child->spawnParam0 = 0;
                child->spawnParam1 = 0;
                child->drawFunc = Sprite_DrawEntity;
                child->hp = sEnemyData[entity->enemyId].hp;
                child->mp = sEnemyData[entity->enemyId].mp;
                child->updateFunc = entity->updateFunc;
                EnemyUneCreate(child);
                child->accelY.whole = 0x2800;
                child->ext.une.spawner = entity;
                entity->ext.uneSpawner.count = 1;
                child->ext.une.original = 1;
            }
            entity->accelY.whole = 0x2800;
            return;
        }
    }
    entity->state = UNE_STATE_GROW;
    entity->timer = 0x3C;
    entity->accelY.whole = 0x2800;
}

/**
 * @brief 743B4 | Une spawner AI: falls/bounces until it lands
 * (Entity_MoveWithPointCollision), wakes on the player box 0xC8 x 0x140 (state
 * 10 = spawned child, straight to UNE_STATE_IDLE), opens (animations 1-3) and waits;
 * when the timer spreadTimer runs out it checks the parent enemy 0x3D's child count
 * (count vs spawnParam0) and either keeps spawning (UNE_STATE_ANIM_ONLY: a child Une
 * every 30 frames via EnemyUneCreate, with debris Une_SpawnDebris) or closes
 * (animation 5, then state = 2).
 */
void Une_UpdateGrow(struct EwramData_EntityData *entity)
{
    s32 res;
    struct EwramData_EntityData *parent;
    struct EwramData_EntityData *child;
    u8 t;
    s32 vx;
    s32 vy;

    switch (entity->subState)
    {
    case UNE_GROW_FALL:
    case UNE_GROW_FALL_CHILD:
        if (entity->accelY.whole)
        {
            res = Entity_MoveWithPointCollision(entity, 0x10000, -0x80000);
            if (res & 3)
                entity->velX.whole = -entity->velX.whole;
            if (res & 8)
                entity->velY.whole += Q16(1);
        }
        else
        {
            res = 0xF;
        }
        if (!(res & 4))
            break;
        entity->velX.whole = 0;
        entity->velY.whole = Q16(1);
        entity->accelY.whole = 0;
        if (entity->subState == UNE_GROW_FALL_CHILD)
        {
            entity->subState = UNE_GROW_SPROUT;
            Anim_StartIndexed(entity, 1, 0, 0);
            entity->animDone = 0;
        }
        else if (Target_IsInRect((s16)(entity->posX.part16.integer - 0x64), (s16)(entity->posY.part16.integer - 0xA0), 0xC8, 0x140))
        {
            Anim_StartIndexed(entity, 1, 0, 0);
            entity->subState++;
            entity->animDone = 0;
        }
        entity->ext.une.spreadTimer = RandomNumberGenerator() % 200 + 0x118;
        break;
    case UNE_GROW_SPROUT:
        if (entity->animDone)
        {
            Anim_StartIndexed(entity, 2, 0, 0);
            entity->subState++;
            entity->animDone = 0;
        }
        break;
    case UNE_GROW_GROW:
        if (entity->animDone)
        {
            Anim_StartIndexed(entity, 3, 0, 1);
            entity->subState++;
            entity->animDone = 0;
            entity->timer = RandomNumberGenerator() % 40 + 100;
            if (entity->ext.une.original)
                entity->timer = 10;
        }
        break;
    case UNE_GROW_WAIT_TO_SPREAD:
        t = entity->timer--;
        if (t == 0)
        {
            parent = entity->ext.une.spawner;
            if (parent != NULL && parent->updateFunc != NULL && parent->enemyId == ENEMY_ID_UNE
                && (s32)parent->ext.uneSpawner.count < parent->spawnParam0)
            {
                entity->timer = t;
                entity->subState++;
                break;
            }
            entity->timer = RandomNumberGenerator() % 40 + 100;
        }
        if (--entity->ext.une.spreadTimer > 0)
            break;
        parent = entity->ext.une.spawner;
        if (parent == NULL || parent->updateFunc == NULL || parent->enemyId != ENEMY_ID_UNE)
            break;
        if ((s32)parent->ext.uneSpawner.count >= parent->spawnParam0)
        {
            entity->subState = UNE_GROW_WITHER;
            Anim_StartIndexed(entity, 5, 0, 0);
            entity->animDone = 0;
        }
        else
        {
            entity->ext.une.spreadTimer = 0x8C;
        }
        break;
    case UNE_GROW_SPREAD:
        if (entity->timer++ > 0x1D)
        {
            entity->timer = RandomNumberGenerator() % 40 + 100;
            entity->subState = UNE_GROW_WAIT_TO_SPREAD;
        }
        if (entity->timer == 0xF)
        {
            parent = entity->ext.une.spawner;
            child = EntityCreateInRange(ENTITY_SLOT_OBJECT_FIRST, ENTITY_SLOT_OBJECT_LAST, EntityUpdateNothing);
            if (child != NULL)
            {
                child->posX.whole = entity->posX.whole;
                child->posY.whole = entity->posY.whole - 0x10000;
                child->scrollWithBg = 1;
                child->spawnIndex = 0;
                child->enemyId = entity->enemyId;
                child->spawnParam0 = 0;
                child->spawnParam1 = 0;
                child->drawFunc = Sprite_DrawEntity;
                child->hp = sEnemyData[entity->enemyId].hp;
                child->mp = sEnemyData[entity->enemyId].mp;
                child->updateFunc = entity->updateFunc;
                EnemyUneCreate(child);
                child->velX.whole = (RandomNumberGenerator() & 0x3FFFF) - 0x20000;
                child->velY.whole = -0x30000 - (RandomNumberGenerator() & 0x1FFFF);
                child->accelX.whole = 0;
                child->accelY.whole = 0x2800;
                child->subState = UNE_GROW_FALL_CHILD;
                child->ext.une.spawner = parent;
                parent->ext.uneSpawner.count++;
                child->ext.une.original = 0;
            }
            else
            {
                parent = entity->ext.une.spawner;
                if (parent != NULL && parent->updateFunc != NULL && parent->enemyId == ENEMY_ID_UNE)
                    parent->ext.uneSpawner.count--;
            }
        }
        if (!(entity->timer & 3))
        {
            vx = (RandomNumberGenerator() & 0x3FFFF) - 0x20000;
            vy = -0x20000 - (RandomNumberGenerator() & 0x1FFFF);
            Une_SpawnDebris(entity->posX.whole, entity->posY.whole, vx, vy, entity->spriteLayer - 1);
        }
        break;
    case UNE_GROW_WITHER:
        if (entity->animDone)
        {
            entity->state = UNE_STATE_DEATH;
            entity->timer = 1;
        }
        break;
    }
}

void Une_OnHit(struct EwramData_EntityData *entity, struct EwramData_EntityData *attacker, u16 *hit)
{
    s32 damage = Player_CalculateAttackPower(hit[2]);
    damage = Hit_ResolveDamage(entity, attacker, hit, damage);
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
        entity->palette = entity->basePalette;
        entity->timer = 0x28;
        entity->state = UNE_STATE_DEATH;
        entity->subState = 0;
    }
}

/**
 * @brief Spawn a debris particle (animation 4) at (x, y) moving with
 * (velocityX, velocityY) on layer.
 */
void Une_SpawnDebris(s32 x, s32 y, s32 velocityX, s32 velocityY, s32 layer)
{
    struct EwramData_EntityData *effect = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, UneDebris_Update);
    if (effect != NULL)
    {
        s32 slot;
        effect->posX.whole = x;
        effect->posY.whole = y;
        effect->velX.whole = velocityX;
        effect->velY.whole = velocityY;
        effect->timer = 0;
        effect->spriteLayer = layer;
        slot = ObjGfx_Find(sUneGfx);
        Sprite_Attach(effect, sUneSpriteSheet, slot, 6);
        Anim_StartIndexed(effect, 4, 0, 1);
        Anim_Update(effect);
        effect->scrollWithBg = 1;
        effect->drawFunc = Sprite_DrawEntity;
    }
}

/**
 * @brief Debris update: slow down, fall and delete after 20 frames.
 */
void UneDebris_Update(struct EwramData_EntityData *entity)
{
    EntityDampVelocityX(entity, 8);
    EntityDampVelocityY(entity, 8);
    EntityAccelerateAndMove(entity, 0x80000);
    Anim_Update(entity);
    if (entity->timer++ > 0x13)
        EntityDelete(entity);
}

/**
 * @brief 74874 | Same as LegionWalkingCorpse_LoadGraphics.
 */
u8 Une_LoadGraphics(struct EwramData_EntityData *entity)
{
    s32 gfx = ObjGfx_LoadResource(sUneGfx, 0);

    if (gfx < 0)
        return 0;
    entity->basePalette = ObjPalette_FindOrLoadVariant(sUnePalette, 0);
    Sprite_Attach(entity, sUneSpriteSheet, gfx, entity->basePalette);
    entity->drawFunc = Sprite_DrawEntity;
    return 1;
}

/**
 * @brief 748C0 | Sub-state 0: start the animation (Anim_StartIndexed with
 * 0, 0, 0) and advance the sub-state.
 */
void Une_UpdateIdle(struct EwramData_EntityData *entity)
{
    if (entity->subState == 0)
    {
        Anim_StartIndexed(entity, 0, 0, 0);
        entity->subState++;
    }
}

/**
 * @brief 748E4 | Same as Enemy_DamagePlayerOnContact.
 */
void Une_DamagePlayerOnContact(struct EwramData_EntityData *entity)
{
    Entity_DamagePlayerOnContact(entity, 0, 0, 0);
}
