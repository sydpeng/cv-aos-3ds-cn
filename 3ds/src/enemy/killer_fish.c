/*
 * Killer Fish: body, attack, death, spawning of the swarm fish; the swarm fish, effects and rising sprites.
 * Room coordinates of the target use the s16 view Target_GetPixelXShort/YShort (entity_common.h).
 */
#include "graphics.h"
#include "entity_util.h"
#include "player_core.h"
#include "core.h"
#include "structs/ewram.h"
#include "sound.h"
#include "syscalls.h"
#include "gameplay.h"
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

extern s32 Entity_MoveWithBoxCollision(struct EwramData_EntityData *, s32, s32, s32, s32, s32, s32);

void KillerFish_UpdateSwimming(struct EwramData_EntityData *);
void KillerFish_UpdateAttack(struct EwramData_EntityData *);
void KillerFish_UpdateDeath(struct EwramData_EntityData *);
u8 KillerFish_LoadGraphics(struct EwramData_EntityData *);
void KillerFish_DamagePlayerOnContact(struct EwramData_EntityData *);
void KillerFish_OnHit(struct EwramData_EntityData *entity, struct EwramData_EntityData *attacker, u16 *hit);
void KillerFish_SpawnSwarmFish(struct EwramData_EntityData *);
void KillerFish_SpawnOscillatingEffect(struct EwramData_EntityData *parent, s32 x, s32 y, s32 frame, s32 vx, s32 vy);
void KillerFish_SpawnRisingSprite(struct EwramData_EntityData *, s32, s32, s32);
void KillerFishSwarm_Update(struct EwramData_EntityData *);
u8 KillerFishSwarm_LoadGraphics(struct EwramData_EntityData *, struct EwramData_EntityData *);
void KillerFishSwarm_EnableHitBoxes(struct EwramData_EntityData *);
void KillerFishSwarm_DamagePlayerOnContact(struct EwramData_EntityData *entity);
void KillerFishSwarm_OnHit(struct EwramData_EntityData *entity, void *attacker, u16 *hit);
void KillerFishEffect_UpdateOscillating(struct EwramData_EntityData *);

/* States of KillerFish (entity->state), named after the update function the dispatcher calls. */
enum {
    KILLER_FISH_STATE_SWIMMING = 0,
    KILLER_FISH_STATE_ATTACK = 1,
    KILLER_FISH_STATE_DEATH = 2,
    KILLER_FISH_STATE_FRAGMENT_DEATH = 3,
    KILLER_FISH_STATE_DELETE = 4,
    KILLER_FISH_STATE_ANIM_ONLY = 5,
};

/* entity->subState of EnemyKillerFishCreate */
enum {
    KILLER_FISH_SWIMMING_STRANDED = 99,
};

/* States of KillerFishSwarm (entity->state). */
enum {
    KILLER_FISH_SWARM_STATE_INIT = 0,
    KILLER_FISH_SWARM_STATE_SWIM = 1,
    KILLER_FISH_SWARM_STATE_DEATH = 2,
    KILLER_FISH_SWARM_STATE_SCATTER = 3,
    KILLER_FISH_SWARM_STATE_SWIM_AFTER_SCATTER = 4,
};

/* States of KillerFishEffect (entity->state). */
enum {
    KILLER_FISH_EFFECT_STATE_INIT = 0,
    KILLER_FISH_EFFECT_STATE_ACTIVE = 1,
};

/* Dispatch Killer Fish states and refresh its frame-dependent collision
 * data. */
void EnemyKillerFishUpdate(struct EwramData_EntityData *entity)
{
    struct HitResult result;
    if (entity->state != KILLER_FISH_STATE_DEATH)
    {
        if (EntityIsOutsideScreen(entity, 4)) return;
        if (Entity_IsInRect(entity, -16, 0, 272, 176))
            Player_TrackEntity(entity);
    }
    if (EntityIsOutsideScreen(entity, 4)) entity->hidden = 1;
    else entity->hidden = 0;
    if (Enemy_IsStunned(entity))
    {
        if (entity->state != KILLER_FISH_STATE_DEATH && entity->state != KILLER_FISH_STATE_FRAGMENT_DEATH)
            Hit_CheckWithPlayer(&result, entity);
        return;
    }
    switch (entity->state)
    {
    case KILLER_FISH_STATE_SWIMMING: KillerFish_UpdateSwimming(entity); break;
    case KILLER_FISH_STATE_ATTACK: KillerFish_UpdateAttack(entity); break;
    case KILLER_FISH_STATE_DEATH: KillerFish_UpdateDeath(entity); break;
    case KILLER_FISH_STATE_FRAGMENT_DEATH: Enemy_UpdateFragmentDeath(entity); break;
    case KILLER_FISH_STATE_DELETE: entity->deleteRequested = 1; return;
    case KILLER_FISH_STATE_ANIM_ONLY: Anim_Update(entity); return;
    }
    {
        u8 previous = entity->animFrame;
        if (entity->state != KILLER_FISH_STATE_DEATH && entity->state != KILLER_FISH_STATE_FRAGMENT_DEATH)
            Anim_Update(entity);
        if (previous != entity->animFrame)
            Entity_UpdateBoxes(entity);
    }
    if (entity->state != KILLER_FISH_STATE_DEATH && entity->state != KILLER_FISH_STATE_FRAGMENT_DEATH)
        Hit_CheckWithPlayer(&result, entity);
}

/* Initialize Killer Fish, choosing its ground or submerged setup. */
static inline void FillParts(struct EwramData_EntityData *entity)
{
    s32 index;
    for (index = 0; index < (s16)entity->spawnParam1; index++)
        KillerFish_SpawnSwarmFish(entity);
}
void EnemyKillerFishCreate(struct EwramData_EntityData *entity)
{
    struct BgLayerState *background = &gEwramData->bgInfo[1];
    if (!KillerFish_LoadGraphics(entity))
    {
        EntityDelete(entity);
        return;
    }
    Anim_StartIndexed(entity, 1, 0, 1);
    Anim_Update(entity);
    Enemy_ResetFromTemplate(entity);
    if (gEwramData->gameState.bestiaryPreview)
        entity->state = KILLER_FISH_STATE_ANIM_ONLY;
    else
    {
        Entity_EnableBoxes(entity, KillerFish_DamagePlayerOnContact, KillerFish_OnHit);
        if (Tile_Classify((s16)(background->xPos.part16.integer + entity->posX.part16.integer),
                          (s16)(background->yPos.part16.integer + entity->posY.part16.integer)) != 3)
        {
            Entity_SnapToGround(entity);
            entity->subState = KILLER_FISH_SWIMMING_STRANDED;
            entity->flipY = 1;
            entity->posY.part16.integer -= 8;
        }
        else
        {
            FillParts(entity);
        }
        entity->state = KILLER_FISH_STATE_SWIMMING;
    }
}

static inline s32 TileAt(struct EwramData_EntityData *entity, struct BgLayerState *bg)
{
    s16 x = bg->xPos.part16.integer + Target_GetPixelXShort(entity);
    return Tile_Classify(x, (s16)(bg->yPos.part16.integer + Target_GetPixelYShort(entity)));
}

/**
 * @brief Swim with vertical oscillation and surface correction; turn after
 * stalled movement and select attack when the target checks succeed.
 */
void KillerFish_UpdateSwimming(struct EwramData_EntityData *entity)
{
    struct BgLayerState *bg = &gEwramData->bgInfo[1];
    s32 res;

    switch (entity->subState)
    {
    case 0:
        if (entity->flipX)
            entity->velX.whole = Q16(0.25);
        else
            entity->velX.whole = -Q16(0.25);
        entity->accelX.whole = 0;
        entity->velY.whole = 0;
        entity->accelY.whole = 0x400;
        entity->ext.killerFish.stallTimer = 0;
        entity->ext.killerFish.lastX = 0;
        entity->ext.killerFishEffect.timer = 0;
        entity->subState++;
        break;
    case 1:
        res = Entity_MoveAndCollide(entity, 0x80000, -0x70000, 1, 0x40000);
        if (entity->velY.whole > Q16(0.25))
            entity->accelY.whole = -0x400;
        else if (entity->velY.whole < -Q16(0.25))
            entity->accelY.whole = 0x400;
        if (res & 4)
            entity->accelY.whole = -0x400;
        if (res & 8)
        {
            entity->velY.whole = 0;
            entity->accelY.whole = 0x400;
        }
        if (entity->velX.whole > 0)
        {
            if (entity->ext.killerFish.lastX == (s16)bg->xPos.part16.integer + (s16)entity->posX.part16.integer)
            {
                if (entity->ext.killerFish.stallTimer++ > 0x3B)
                {
                    entity->flipX ^= 1;
                    if (entity->flipX)
                        entity->velX.whole = Q16(0.25);
                    else
                        entity->velX.whole = -Q16(0.25);
                    entity->ext.killerFish.stallTimer = 0;
                    entity->ext.killerFish.lastX = 0;
                    entity->velY.whole = 0;
                    entity->accelY.whole = 0x400;
                }
            }
            else
            {
                entity->ext.killerFish.lastX = bg->xPos.part16.integer + entity->posX.part16.integer;
                entity->ext.killerFish.stallTimer = 0;
            }
        }
        else
        {
            if (entity->ext.killerFish.lastX == (s16)bg->xPos.part16.integer + (s16)entity->posX.part16.integer)
            {
                if (entity->ext.killerFish.stallTimer++ > 0x3B)
                {
                    entity->flipX ^= 1;
                    if (entity->flipX)
                        entity->velX.whole = Q16(0.25);
                    else
                        entity->velX.whole = -Q16(0.25);
                    entity->ext.killerFish.stallTimer = 0;
                    entity->ext.killerFish.lastX = 0;
                    entity->velY.whole = 0;
                    entity->accelY.whole = 0x400;
                }
            }
            else
            {
                entity->ext.killerFish.lastX = bg->xPos.part16.integer + entity->posX.part16.integer;
                entity->ext.killerFish.stallTimer = 0;
            }
        }
        if (!(res & 0x80))
        {
            entity->posY.part16.integer += Collision_FindWaterSurfaceOffset((s16)entity->posX.part16.integer, (s16)entity->posY.part16.integer - 7);
            entity->accelY.whole = 0x400;
        }
        if ((s16)--entity->ext.killerFishEffect.timer <= 0)
        {
            KillerFish_SpawnOscillatingEffect(entity, entity->flipX ? entity->posX.whole + 0x100000 : entity->posX.whole - 0x100000, entity->posY.whole, 0x10, 0, -0x4000);
            entity->ext.killerFishEffect.timer = RandomNumberGenerator() % 0x78 + 0x78;
        }
        if (gEwramData->playerState.enemyTarget)
        {
            if (TileAt(entity, bg) == 3 && Target_IsWithinDistance(entity, 0x500000))
            {
                entity->state = KILLER_FISH_STATE_ATTACK;
                entity->subState = 0;
            }
        }
        break;
    }
}

/* Aim, release four effects, approach the sampled target and recover. */
static inline void CorrectSurface(struct EwramData_EntityData *entity, s32 flags)
{
    s32 classification = flags & 0x80;
    if (!classification)
    {
        entity->posY.part16.integer += Collision_FindWaterSurfaceOffset((s16)entity->posX.part16.integer, entity->posY.part16.integer - 7);
        entity->velY.whole = classification;
        entity->accelY.whole = 0x400;
    }
}
/**
 * @brief Sample a target point, wait, emit four effects, approach the sampled
 * point and recover before returning to swimming.
 */
void KillerFish_UpdateAttack(struct EwramData_EntityData *entity)
{
    struct BgLayerState *background = &gEwramData->bgInfo[1];
    switch (entity->subState)
    {
    case 0:
            entity->flipX = Entity_IsTargetRight(entity);
            entity->velX.whole = 0;
            entity->accelX.whole = 0;
            entity->velY.whole = 0;
            entity->accelY.whole = 0;
            entity->timer = 0;
            entity->ext.killerFish.attackX = background->xPos.part16.integer + Target_GetPixelXShort(entity) + (RandomNumberGenerator() % 8) - 4;
            entity->ext.killerFish.attackY = background->yPos.part16.integer + Target_GetPixelYShort(entity) - 16;
            entity->subState++;
        break;
    case 1:
        if (entity->timer++ > 39)
        {
            entity->timer = 0;
            entity->subState++;
            Anim_StartIndexed(entity, 2, 0, 0);
        }
        break;
    case 2:
        if (entity->animStep)
        {
            s32 index;
            entity->timer = 0;
            entity->subState++;
            for (index = 0; index < 4; index++)
            {
                s32 x, y, vx, vy;
                if (entity->flipX)
                {
                    x = entity->posX.whole - 0xA0000;
                    vx = -0x30000 - (RandomNumberGenerator() & 0xFFFF);
                }
                else
                {
                    x = entity->posX.whole + 0xA0000;
                    vx = (RandomNumberGenerator() & 0xFFFF) + 0x30000;
                }
                x += (RandomNumberGenerator() & 0x3FFFF) - 0x20000;
                y = entity->posY.whole - (RandomNumberGenerator() & 0x3FFFF);
                if (index == 0)
                {
                    vy = -0x6000 - (RandomNumberGenerator() & 0x1FFF);
                    KillerFish_SpawnOscillatingEffect(entity, x, y, 15, vx, vy);
                }
                else
                {
                    vy = -0x4000 - (RandomNumberGenerator() & 0x1FFF);
                    KillerFish_SpawnOscillatingEffect(entity, x, y, 16, vx, vy);
                }
            }
        }
        break;
    case 3:
        if (Entity_AimVelocityAtPointByDistance(entity, (s16)entity->ext.killerFish.attackX << 16,
                         (s16)entity->ext.killerFish.attackY << 16, 0x20000))
        {
            entity->subState++;
            entity->timer = 0;
            Anim_StartIndexed(entity, 1, 0, 1);
        }
        if (entity->timer++ > 59)
        {
            entity->subState++;
            entity->timer = 0;
            Anim_StartIndexed(entity, 1, 0, 1);
        }
        CorrectSurface(entity, Entity_MoveAndCollide(entity, 0x80000, -0x70000, 1, 0x40000));
        break;
    case 4:
        EntityDampVelocityX(entity, 8);
        EntityDampVelocityY(entity, 8);
        CorrectSurface(entity, Entity_MoveAndCollide(entity, 0x80000, -0x70000, 1, 0x40000));
        if (entity->timer++ > 29)
        {
            entity->state = KILLER_FISH_STATE_SWIMMING;
            entity->subState = 0;
            Anim_StartIndexed(entity, 1, 0, 1);
        }
        break;
    }
}

/**
 * @brief Invert the sprite, rise to the surface, oscillate and emit detached
 * sprites; apply the visibility table before deletion.
 */
void KillerFish_UpdateDeath(struct EwramData_EntityData *entity)
{
    switch (entity->subState)
    {
    case 0:
        entity->flipY = 1;
        entity->velX.whole = 1;
        entity->accelX.whole = 0;
        entity->velY.whole = 0;
        entity->accelY.whole = -0x320;
        entity->subState++;
        break;
    case 1:
        {
            s32 flags = Entity_MoveAndCollide(entity, 0, -0x70000, 1, 0x40000);
            if (entity->velY.whole < -Q16(0.25)) entity->velY.whole = -Q16(0.25);
            if ((flags & 0x88) != 0x80)
            {
                entity->posY.part16.integer += Collision_FindWaterSurfaceOffset((s16)entity->posX.part16.integer, entity->posY.part16.integer - 7);
                entity->velX.whole = 0;
                entity->accelX.whole = 0;
                entity->velY.whole = 0;
                entity->accelY.whole = 0x200;
                entity->subState++;
                entity->timer = 0;
                PlaySong(0x6C);
            }
        }
        break;
    case 2:
        {
            s32 x, y;
            EntityAccelerateAndMove(entity, 0x20000);
            if (entity->velY.whole > Q16(0.125)) entity->accelY.whole = -0x200;
            else if (entity->velY.whole < -Q16(0.125)) entity->accelY.whole = 0x200;
            x = entity->posX.whole + (RandomNumberGenerator() & 0x1FFFFF) - 0x100000;
            y = entity->posY.whole + (RandomNumberGenerator() & 0xFFFFF) - 0x80000;
            KillerFish_SpawnRisingSprite(entity, x, y, 15);
            if (entity->timer++ > 29)
                entity->hidden = Entity_GetVisibilityPattern(70 - entity->timer);
            if (entity->timer > 69) entity->deleteRequested = 1;
        }
        break;
    }
}

/* Apply a Killer Fish hit and select its death state when HP reaches zero. */
void KillerFish_OnHit(struct EwramData_EntityData *entity, struct EwramData_EntityData *attacker, u16 *hit)
{
    s32 damage = Hit_ResolveDamage(entity, attacker, hit, Player_CalculateAttackPower(hit[2]));
    entity->hitFlashTimer = 8;
    {
        s32 hp = entity->hp;
        damage = (s16)damage;
        entity->hp = hp - damage;
    }
    Entity_ShowDamage(entity, damage, 0);
    if ((s16)entity->hp <= 0)
    {
        Enemy_DropRewards(entity);
        Anim_StartIndexed(entity, 1, 0, 0);
        Anim_Update(entity);
        entity->palette = entity->basePalette;
        entity->timer = 40;
        if (entity->subState == KILLER_FISH_SWIMMING_STRANDED) entity->state = KILLER_FISH_STATE_FRAGMENT_DEATH;
        else entity->state = KILLER_FISH_STATE_DEATH;
        entity->subState = 0;
        entity->spawnIndex = 255;
    }
}

/* Spawn and attach a Killer Fish part in the reserved enemy slots. */
static inline void SetRelativePosition(struct EwramData_EntityData *parent, struct EwramData_EntityData *part, s16 x, s16 y)
{
    if (parent->flipX)
        part->posX.part16.integer = parent->posX.part16.integer - x;
    else
        part->posX.part16.integer = parent->posX.part16.integer + x;
    part->posY.part16.integer = parent->posY.part16.integer + y;
}
/**
 * @brief Spawn one swarm fish around parent (EnemyKillerFishCreate spawns
 * spawnParam1 of them) on a random layer in front of or behind it, with a
 * quarter of its attack (attack >> 2).
 */
void KillerFish_SpawnSwarmFish(struct EwramData_EntityData *parent)
{
    struct EwramData_EntityData *part = EntityCreateInRange(ENTITY_SLOT_OBJECT_FIRST, ENTITY_SLOT_OBJECT_LAST, KillerFishSwarm_Update);
    if (part)
    {
        if (!KillerFishSwarm_LoadGraphics(parent, part)) EntityDelete(part);
        part->scrollWithBg = 1;
        KillerFishSwarm_EnableHitBoxes(part);
        if (RandomNumberGenerator() % 2 == 0)
            part->spriteLayer = parent->spriteLayer + 1;
        else
            part->spriteLayer = parent->spriteLayer - 1;
        ENTITY_CREATOR(part) = parent;
        SetRelativePosition(parent, part, 0, 0);
        part->spawnIndex = parent->spawnIndex;
        part->basePalette = parent->basePalette;
        part->attack = parent->attack >> 2;
    }
}

/* Killer Fish part: follow its owner, steer toward targets and handle reactions.
 *
 * Compiler-sensitive constructs:
 * - Target_GetPixelXShort/YShort (the s16 view of Target_GetPixelX/Y): with the halfword call value as a register and the camera
 *   field first, the truncated sum is done in HImode and combine folds the
 *   camera load into a (subreg:SI (mem:HI)) operand, so reload loads it into
 *   the camera pointer's reload register (ldr rX, [sp]; ldrh rX, [rX, #6]).
 * - `distance` is reused for the collision flags of Entity_MoveWithBoxCollision; the longer
 *   live range moves it to r5 and velocityX to r4. */
#define ROOM_X(e) ((s16)(camera->xPos.part16.integer + Target_GetPixelXShort(e)))
#define ROOM_Y(e) ((s16)(camera->yPos.part16.integer + Target_GetPixelYShort(e)))

static inline s32 DeltaPixels(s32 target, s32 base)
{
    s32 delta = target - base;
    if (delta < 0) return -((base - target) >> 16);
    return delta >> 16;
}

static inline s32 CoordinateDelta(s32 target, s32 base)
{
    if (target < 0) return -((-target) >> 16) - base;
    return (target >> 16) - base;
}

/**
 * @brief Swarm fish update: swim to random points around the owner (type 7)
 * and, when the target is close and in water, dart at it; scatter when the
 * owner attacks (state 4) or dies; state 2 blinks away.
 */
void KillerFishSwarm_Update(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *owner = ENTITY_CREATOR(entity);
    struct BgLayerState *camera = &gEwramData->bgInfo[1];
    struct HitResult result;
    s32 targetX, targetY, dx, dy, velocityX, velocityY;
    s32 distance;

    if (entity->state != KILLER_FISH_SWARM_STATE_DEATH)
    {
        if (EntityIsOutsideScreen(entity, 4)) return;
        if (Entity_IsInRect(entity, -16, 0, 272, 176)) Player_TrackEntity(entity);
    }
    if (EntityIsOutsideScreen(entity, 4)) entity->hidden = 1;
    else entity->hidden = 0;
    if (owner && owner->updateFunc && owner->enemyId == ENEMY_ID_KILLER_FISH)
    {
        if (owner->state == KILLER_FISH_STATE_DELETE) entity->ext.killerFishSwarm.scatter = 1;
        if ((s16)owner->hp <= 0 || entity->spawnIndex != owner->spawnIndex)
            entity->ext.killerFishSwarm.ownerLost = 1;
    }
    if (entity->state != KILLER_FISH_SWARM_STATE_DEATH && gEwramData->gameState.timeStopTimer)
    {
        Hit_CheckWithPlayer(&result, entity);
        return;
    }
restart:
    switch (entity->state)
    {
    case KILLER_FISH_SWARM_STATE_INIT:
        entity->state = KILLER_FISH_SWARM_STATE_SWIM;
        entity->velX.whole = 0;
        entity->velY.whole = 0;
        entity->accelX.whole = 0;
        entity->accelY.whole = 0;
        entity->ext.killerFishSwarm.steerTimer = 0;
        entity->subState = 0;
        /* fall through */
    case KILLER_FISH_SWARM_STATE_SWIM:
    case KILLER_FISH_SWARM_STATE_SWIM_AFTER_SCATTER:
        if (entity->ext.killerFishSwarm.scatter == 1 || entity->ext.killerFishSwarm.ownerLost == 1)
        {
            entity->state = KILLER_FISH_SWARM_STATE_SCATTER;
            entity->subState = 0;
            goto restart;
        }
        if (--entity->ext.killerFishSwarm.steerTimer <= 0)
        {
            entity->ext.killerFishSwarm.steerTimer = RandomNumberGenerator() % 20 + 20;
            {
                s32 random = RandomNumberGenerator();
                s32 base = owner->posX.whole;
                base -= 0x80000;
                targetX = base + (random & 0xFFFFF);
            }
            {
                s32 random = RandomNumberGenerator();
                s32 base = owner->posY.whole;
                base -= 0x80000;
                targetY = base + (random & 0xFFFFF);
            }
            dx = DeltaPixels(targetX, entity->posX.whole);
            dx *= dx;
            dy = DeltaPixels(targetY, entity->posY.whole);
            dy *= dy;
            distance = Sqrt(dx + dy);
            velocityX = (DeltaPixels(targetX, entity->posX.whole) << 17) / distance;
            velocityY = (DeltaPixels(targetY, entity->posY.whole) << 17) / distance;
            if (entity->state == KILLER_FISH_SWARM_STATE_SWIM_AFTER_SCATTER && distance <= 9) entity->state = KILLER_FISH_SWARM_STATE_SWIM;
            entity->velX.whole = velocityX;
            entity->velY.whole = velocityY;
        }
        if (entity->velX.whole > 0) entity->flipX = 1;
        else entity->flipX = 0;
        EntityDampVelocityX(entity, 20);
        EntityDampVelocityY(entity, 20);
        distance = Entity_MoveWithBoxCollision(entity, 0, -4, -4, 8, 8, 0x60000) & 0x80;
        if (!distance)
        {
            s32 correction = Collision_FindWaterSurfaceOffset((s16)entity->posX.part16.integer, entity->posY.part16.integer - 3);
            entity->posY.part16.integer += correction;
            entity->velY.whole = distance;
        }
        if (entity->state != KILLER_FISH_SWARM_STATE_SWIM_AFTER_SCATTER && Target_IsInRect((s16)(entity->posX.part16.integer - 80), (s16)(entity->posY.part16.integer - 32), 160, 64) && gEwramData->playerState.enemyTarget)
        {
            s32 x = ROOM_X(entity);
            s32 y = ROOM_Y(entity);
            if (Tile_Classify(x, y) == 3)
            {
                entity->state = KILLER_FISH_SWARM_STATE_SCATTER;
                entity->subState = 0;
            }
        }
        Hit_CheckWithPlayer(&result, entity);
        break;
    case KILLER_FISH_SWARM_STATE_DEATH:
        entity->hidden = Entity_GetVisibilityPattern(entity->timer);
        if (--entity->timer == 0) entity->deleteRequested = 1;
        break;
    case KILLER_FISH_SWARM_STATE_SCATTER:
        switch (entity->subState)
        {
        case 0:
            entity->ext.killerFishSwarm.bitPlayer = 0;
            entity->subState++;
            entity->ext.killerFishSwarm.steerTimer = 0;
            entity->velX.whole = 0;
            entity->velY.whole = 0;
            entity->accelX.whole = 0;
            entity->accelY.whole = 0;
            entity->timer = 0;
            /* fall through */
        case 1:
            if (--entity->ext.killerFishSwarm.steerTimer <= 0)
            {
                entity->timer++;
                entity->ext.killerFishSwarm.steerTimer = RandomNumberGenerator() % 20 + 20;
                targetX = 0;
                if (gEwramData->playerState.enemyTarget)
                {
                    s32 x = ROOM_X(entity);
                    s32 y = ROOM_Y(entity);
                    if (Tile_Classify(x, y) == 3)
                    {
                        s32 random = RandomNumberGenerator();
                        {
                            s32 base = Target_GetX(entity);
                            random &= 0xFFFFF;
                            base -= 0x80000;
                            targetX = random + base;
                        }
                        {
                            s32 base = Target_GetY(entity);
                            base -= RandomNumberGenerator() & 0xFFFFF;
                            targetY = -0x100000 + base;
                        }
                    }
                }
                if (!targetX || entity->ext.killerFishSwarm.scatter == 1)
                {
                    s32 random = RandomNumberGenerator() & 0xFFFFF;
                    { s32 base = entity->posX.whole; base -= 0x80000; targetX = random + base; }
                    random = RandomNumberGenerator() & 0xFFFFF;
                    { s32 base = entity->posY.whole; base -= 0x80000; targetY = random + base; }
                }
                dx = CoordinateDelta(targetX, (s16)entity->posX.part16.integer);
                dx *= dx;
                dy = CoordinateDelta(targetY, entity->posY.part16.integer);
                dy *= dy;
                distance = Sqrt(dx + dy);
                velocityX = (CoordinateDelta(targetX, (s16)entity->posX.part16.integer) << 17) / distance;
                velocityY = (CoordinateDelta(targetY, entity->posY.part16.integer) << 17) / distance;
                entity->velX.whole = velocityX;
                entity->velY.whole = velocityY;
            }
            if (entity->velX.whole > 0) entity->flipX = 1;
            else if (entity->velX.whole < 0) entity->flipX = 0;
            EntityDampVelocityX(entity, 20);
            EntityDampVelocityY(entity, 20);
            if (!(Entity_MoveWithBoxCollision(entity, 0, -4, -4, 8, 8, 0x60000) & 0x80))
            {
                s32 correction = Collision_FindWaterSurfaceOffset((s16)entity->posX.part16.integer, entity->posY.part16.integer - 3);
                entity->posY.part16.integer += correction;
                entity->velY.whole = 0;
            }
            if (entity->timer > 5) entity->state = KILLER_FISH_SWARM_STATE_SWIM_AFTER_SCATTER;
            if (entity->ext.killerFishSwarm.bitPlayer) entity->state = KILLER_FISH_SWARM_STATE_SWIM_AFTER_SCATTER;
            Hit_CheckWithPlayer(&result, entity);
            break;
        }
        break;
    }
    Anim_Update(entity);
}

/**
 * @brief 70774 | Activate box slot 8 with KillerFishSwarm_DamagePlayerOnContact
 * / KillerFishSwarm_OnHit and set both boxes to the bytes of 0x0808FCFC (x -4,
 * y -4, w 8, h 8 - not a ROM address); clear HIT_NO_DAMAGE and HIT_NO_ATTACK.
 */
void KillerFishSwarm_EnableHitBoxes(struct EwramData_EntityData *entity)
{
    u32 box = HITBOX(-4, -4, 8, 8);

    Hit_Enable(entity, 8, KillerFishSwarm_DamagePlayerOnContact, KillerFishSwarm_OnHit);
    HitBox_SetBody(entity, &box);
    HitBox_SetAttack(entity, &box);
    entity->hit.flags &= ~HIT_NO_DAMAGE;
    entity->hit.flags &= ~HIT_NO_ATTACK;
}

/**
 * @brief Create a sprite effect with supplied position, velocity and frame;
 * reject it unless its initial tile classification is 3.
 */
void KillerFish_SpawnOscillatingEffect(struct EwramData_EntityData *parent, s32 x, s32 y, s32 frame, s32 vx, s32 vy)
{
    struct EwramData_EntityData *part = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, KillerFishEffect_UpdateOscillating);
    struct BgLayerState *background = &gEwramData->bgInfo[1];
    if (part)
    {
        s32 graphics;
        part->posX.whole = x;
        part->posY.whole = y;
        part->velX.whole = vx;
        part->velY.whole = vy;
        part->flipX = RandomNumberGenerator() % 2;
        if (RandomNumberGenerator() % 2 == 0) part->spriteLayer = parent->spriteLayer + 1;
        else part->spriteLayer = parent->spriteLayer - 1;
        graphics = ObjGfx_Find(sKillerFishGfx);
        Sprite_Attach(part, sKillerFishSpriteSheet, graphics, parent->basePalette);
        part->animFrame = frame;
        part->scrollWithBg = 1;
        part->drawFunc = Sprite_DrawEntity;
        if (Tile_Classify((s16)(background->xPos.part16.integer + part->posX.part16.integer),
                          (s16)(background->yPos.part16.integer + part->posY.part16.integer)) != 3)
            EntityDelete(part);
    }
}

/**
 * @brief Damp and alternate horizontal velocity; delete when movement contact
 * classification no longer matches 0x80 under mask 0x88.
 */
void KillerFishEffect_UpdateOscillating(struct EwramData_EntityData *entity)
{
    switch (entity->state)
    {
    case KILLER_FISH_EFFECT_STATE_INIT:
        entity->state = KILLER_FISH_EFFECT_STATE_ACTIVE;
        entity->timer = 0;
        /* fall through */
    case KILLER_FISH_EFFECT_STATE_ACTIVE:
        entity->timer++;
        EntityDampVelocityX(entity, 8);
        if ((entity->timer & 7) == 0)
        {
            if (entity->timer & 8) entity->velX.whole = -Q16(0.25);
            else entity->velX.whole = Q16(0.25);
        }
        if ((Entity_MoveWithClassifiedPointCollision(entity, 0, -0x20000, 1) & 0x88) != 0x80)
            EntityDelete(entity);
        break;
    }
}

/**
 * @brief Move upward with alternating horizontal velocity, decrement the frame
 * at tick 6 and delete after tick 11.
 */
void KillerFishEffect_UpdateRising(struct EwramData_EntityData *entity)
{
    switch (entity->state)
    {
    case KILLER_FISH_EFFECT_STATE_INIT:
        entity->state = KILLER_FISH_EFFECT_STATE_ACTIVE;
        entity->timer = 0;
        /* fall through */
    case KILLER_FISH_EFFECT_STATE_ACTIVE:
        entity->timer++;
        if ((entity->timer & 7) == 0)
        {
            if (entity->timer & 8) entity->velX.whole = -Q16(0.25);
            else entity->velX.whole = Q16(0.25);
        }
        entity->velY.whole = -Q16(0.25);
        EntityMove(entity);
        if (entity->timer == 6) entity->animFrame--;
        if (entity->timer > 11) EntityDelete(entity);
        break;
    }
}

/**
 * @brief Give part the Killer Fish graphics in the palette of parent, animation 0;
 * return 0 when the graphics are not loaded, else 1.
 */
u8 KillerFishSwarm_LoadGraphics(struct EwramData_EntityData *parent, struct EwramData_EntityData *part)
{
    s32 graphics = ObjGfx_LoadResource(sKillerFishGfx, 0);
    if (graphics < 0) return 0;
    Sprite_Attach(part, sKillerFishSpriteSheet, graphics, parent->basePalette);
    Anim_StartIndexed(part, 0, 0, 1);
    Anim_Update(part);
    part->drawFunc = Sprite_DrawEntity;
    return 1;
}

/**
 * @brief Contact: mark the bite (bitPlayer = 1) and
 * Player_ApplyContactDamage(attack, 0, 0, 1) at the fish position.
 */
void KillerFishSwarm_DamagePlayerOnContact(struct EwramData_EntityData *entity)
{
    struct PlayerContactDamage effect;
    effect.attack = entity->attack;
    effect.attributes = 0;
    effect.unused = 0;
    effect.reaction = 1;
    effect.sourceX = entity->posX.whole;
    effect.sourceY = entity->posY.whole;
    entity->ext.killerFishSwarm.bitPlayer = 1;
    Player_ApplyContactDamage(&effect);
}

/**
 * @brief Hit: rising sprite 15 at the fish position, then KILLER_FISH_SWARM_STATE_DEATH (40 frames).
 */
void KillerFishSwarm_OnHit(struct EwramData_EntityData *entity, void *attacker, u16 *hit)
{
    Player_CalculateAttackPower(hit[2]);
    KillerFish_SpawnRisingSprite(entity, entity->posX.whole, entity->posY.whole, 15);
    entity->state = KILLER_FISH_SWARM_STATE_DEATH;
    entity->timer = 40;
    entity->subState = 0;
}

/**
 * @brief Create a detached sprite with parent graphics and palette at the
 * supplied position and frame, one layer above the parent.
 */
void KillerFish_SpawnRisingSprite(struct EwramData_EntityData *parent, s32 x, s32 y, s32 frame)
{
    struct EwramData_EntityData *part = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, KillerFishEffect_UpdateRising);
    if (part)
    {
        s32 graphics;
        part->posX.whole = x;
        part->posY.whole = y;
        part->flipX = RandomNumberGenerator() % 2;
        part->spriteLayer = parent->spriteLayer - 1;
        graphics = ObjGfx_Find(sKillerFishGfx);
        Sprite_Attach(part, sKillerFishSpriteSheet, graphics, parent->basePalette);
        part->animFrame = frame;
        part->scrollWithBg = 1;
        part->drawFunc = Sprite_DrawEntity;
    }
}

/**
 * @brief 70AC4 | Same as LegionWalkingCorpse_LoadGraphics.
 */
u8 KillerFish_LoadGraphics(struct EwramData_EntityData *entity)
{
    s32 gfx = ObjGfx_LoadResource(sKillerFishGfx, 0);

    if (gfx < 0)
        return 0;
    entity->basePalette = ObjPalette_FindOrLoadVariant(sKillerFishPalette, 0);
    Sprite_Attach(entity, sKillerFishSpriteSheet, gfx, entity->basePalette);
    entity->drawFunc = Sprite_DrawEntity;
    return 1;
}

/**
 * @brief 70B10 | Same as Enemy_DamagePlayerOnContact.
 */
void KillerFish_DamagePlayerOnContact(struct EwramData_EntityData *entity)
{
    Entity_DamagePlayerOnContact(entity, 0, 0, 0);
}
