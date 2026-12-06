/*
 * Merman: update, create, movement, attack, hits, shots and graphics.
 * Built with -fno-gcse (Merman_UpdateMove needs it; the rest compiles the same either way).
 */
#include "core.h"
#include "graphics.h"
#include "player_core.h"
#include "entity_util.h"
#include "structs/entity_template.h"
#include "structs/ewram.h"
#include "sound.h"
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
#include "constants/songs.h"

void EnemyMermanCreate(struct EwramData_EntityData *);
void Merman_UpdateMove(struct EwramData_EntityData *);
void Merman_UpdateAttack(struct EwramData_EntityData *);
u8 Merman_LoadGraphics(struct EwramData_EntityData *);
void Enemy_DamagePlayerOnContact(struct EwramData_EntityData *);
void Merman_OnHit(struct EwramData_EntityData *entity, struct EwramData_EntityData *attacker, u16 *hit);
void Merman_SpawnShot(struct EwramData_EntityData *);
void MermanShot_Update(struct EwramData_EntityData *);
u8 MermanShot_LoadGraphics(struct EwramData_EntityData *, struct EwramData_EntityData *);
void MermanShot_EnableHitBoxes(struct EwramData_EntityData *);
void MermanShot_DamagePlayerOnContact(struct EwramData_EntityData *entity);
void MermanShot_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit);

/* States of Merman (entity->state), named after the update function the dispatcher calls. */
enum {
    MERMAN_STATE_MOVE = 0,
    MERMAN_STATE_ATTACK = 1,
    MERMAN_STATE_DEATH = 2,
    MERMAN_STATE_SPAWNER = 3,
    MERMAN_STATE_ANIM_ONLY = 4,
};

/* entity->subState of Merman_UpdateMove */
enum {
    MERMAN_MOVE_SUBMERGED = 0,
    MERMAN_MOVE_RISE = 1,
    MERMAN_MOVE_CHOOSE = 2,
    MERMAN_MOVE_WAIT = 3,
    MERMAN_MOVE_SWIM = 4,
    MERMAN_MOVE_LEAP = 5,
    MERMAN_MOVE_WALK = 6,
    MERMAN_MOVE_FALL_BACK = 9,
    MERMAN_MOVE_JUMP_OUT = 10,
};

/* States of MermanShot (entity->state). */
enum {
    MERMAN_SHOT_STATE_FLY = 0,
    MERMAN_SHOT_STATE_UNUSED = 1,
    MERMAN_SHOT_STATE_BURST = 2,
};

/* Dispatch Merman states, including the hidden instance's child spawning. */
void EnemyMermanUpdate(struct EwramData_EntityData *entity)
{
    struct BgLayerState *background = &gEwramData->bgInfo[1];
    struct HitResult result;
    if (entity->state != MERMAN_STATE_SPAWNER)
    {
        if (entity->state != MERMAN_STATE_DEATH && Entity_IsInRect(entity, -16, 0, 272, 176))
            Player_TrackEntity(entity);
        if (EntityIsOutsideScreen(entity, 4)) entity->hidden = 1;
        else entity->hidden = 0;
        if (Entity_IsOutsideRoomMap(entity))
        {
            entity->state = MERMAN_STATE_DEATH;
            entity->timer = 1;
        }
    }
    if (Enemy_IsStunned(entity))
    {
        if (entity->state != MERMAN_STATE_DEATH) Hit_CheckWithPlayer(&result, entity);
        return;
    }
    switch (entity->state)
    {
    case MERMAN_STATE_MOVE: Merman_UpdateMove(entity); break;
    case MERMAN_STATE_ATTACK: Merman_UpdateAttack(entity); break;
    case MERMAN_STATE_DEATH:
        {
            struct EwramData_EntityData *parent;
            Entity_MoveWithOptionalCeilingCollision(entity, 0x20000, -0x200000, 0);
            Enemy_UpdateFragmentDeath(entity);
            if (entity->deleteRequested)
            {
                parent = entity->ext.merman.spawner;
                if (parent && parent->updateFunc && parent->enemyId == ENEMY_ID_MERMAN)
                {
                    if (parent->ext.mermanSpawner.childCount) parent->ext.mermanSpawner.childCount--;
                }
            }
        }
        break;
    case MERMAN_STATE_SPAWNER:
        {
            s32 zero = RandomNumberGenerator() & 7;
            struct EwramData_EntityData *child;
            s32 mode;
            if (zero != 0) return;
            if ((s32)entity->ext.mermanSpawner.childCount > 2) return;
            child = EntityCreateInRange(ENTITY_SLOT_OBJECT_FIRST, ENTITY_SLOT_OBJECT_LAST, EntityUpdateNothing);
            if (child == NULL) return;
            mode = entity->spawnParam0;
            if (mode != 1) return;
            entity->ext.mermanSpawner.childCount++;
            child->posX.whole = (((RandomNumberGenerator() & 0xFF) + 144) << 16) - background->xPos.whole;
            child->posY.whole = ((entity->ext.merman.homeY + 32) << 16) - background->yPos.whole;
            child->scrollWithBg = 1;
            child->spawnIndex = zero;
            child->enemyId = entity->enemyId;
            child->spawnParam0 = mode;
            child->spawnParam1 = zero;
            child->drawFunc = Sprite_DrawEntity;
            child->hp = sEnemyData[entity->enemyId].hp;
            child->mp = sEnemyData[entity->enemyId].mp;
            child->updateFunc = entity->updateFunc;
            EnemyMermanCreate(child);
            entity->timer = 60;
            child->ext.merman.spawner = entity;
            child->ext.merman.homeX = entity->ext.merman.homeX;
            child->ext.merman.homeY = entity->ext.merman.homeY;
        }
        return;
    case MERMAN_STATE_ANIM_ONLY: Anim_Update(entity); return;
    }
    Entity_AnimateWithBoxes(entity);
    Enemy_CheckHitPlayer(entity);
}

/* Initialize Merman's hidden, waiting or jumping entry mode. */
void EnemyMermanCreate(struct EwramData_EntityData *entity)
{
    struct BgLayerState *background = &gEwramData->bgInfo[1];
    if (!Merman_LoadGraphics(entity))
    {
        EntityDelete(entity);
        return;
    }
    Anim_StartIndexed(entity, 4, 0, 1);
    Anim_Update(entity);
    Enemy_ResetFromTemplate(entity);
    if (gEwramData->gameState.bestiaryPreview)
    {
        entity->state = MERMAN_STATE_ANIM_ONLY;
        return;
    }
    Entity_EnableBoxes(entity, Enemy_DamagePlayerOnContact, Merman_OnHit);
    {
        s32 mode = entity->spawnParam1;
        if (mode != 0)
        {
            entity->state = MERMAN_STATE_SPAWNER;
            entity->hidden = 1;
            entity->hit.flags |= HIT_NO_DAMAGE;
            entity->hit.flags |= HIT_NO_ATTACK;
            entity->ext.merman.homeX = entity->posX.part16.integer + background->xPos.part16.integer;
            entity->ext.merman.homeY = entity->posY.part16.integer + background->yPos.part16.integer;
        }
        else
        {
            entity->state = mode;
            entity->timer = 60;
            if (entity->spawnParam0 == 0)
            {
                Entity_SnapToGround(entity);
                entity->subState = MERMAN_MOVE_JUMP_OUT;
                entity->accelX.whole = mode;
                entity->velY.whole = Q16(2);
                entity->accelY.whole = 0x1800;
                entity->ext.merman.leapSplashed = mode;
                entity->ext.merman.swimMode = mode;
                entity->ext.merman.landSplashed = mode;
                entity->ext.merman.walkCount = mode;
                Anim_StartIndexed(entity, 2, 0, 1);
                entity->flipX = Entity_IsTargetRight(entity);
                if (entity->flipX) entity->velX.whole = Q16(0.5);
                else entity->velX.whole = -Q16(0.5);
                entity->timer = 0;
                entity->ext.merman.unusedMode = 1;
            }
            else entity->ext.merman.unusedMode = mode;
        }
    }
}

/* Merman movement and transitions between swimming, jumping and landing.
 * This reconstruction requires the source-specific -fno-gcse build rule.
 * A byte match establishes generated code, not the original compiler options. */
/* Preserve the original caller's full-register argument arithmetic. The callee
 * consumes signed 16-bit coordinates; its implementation performs narrowing. */
#define ROOM_Y(e,c) ((e)->posY.part16.integer + (s16)(c)->yPos.part16.integer)

/**
 * @brief Movement state machine (MERMAN_STATE_MOVE): swim, jump out of the water, land
 * and walk; starts the shot attack (state MERMAN_STATE_ATTACK).
 */
void Merman_UpdateMove(struct EwramData_EntityData *entity)
{
    struct BgLayerState *camera = &gEwramData->bgInfo[1];
    s32 flags;

    for (;;)
    {
        switch (entity->subState)
        {
        case MERMAN_MOVE_SUBMERGED:
            if (entity->timer++ > 59)
            {
                entity->timer = 0;
                entity->subState++;
                entity->velX.whole = 0;
                entity->velY.whole = -Q16(0.5);
                entity->accelX.whole = 0;
                entity->accelY.whole = 0;
            }
            break;
        case MERMAN_MOVE_RISE:
            EntityMoveY(entity);
            if (ROOM_Y(entity, camera) < entity->ext.merman.homeY) EntityDampVelocityY(entity, 16);
            EntityAccelerateAndMove(entity, 0x80000);
            if (entity->velY.whole > -Q16(0.25)) entity->subState++;
            if (RandomNumberGenerator() & 1)
            {
                entity->ext.merman.swimMode = 0;
                Anim_StartIndexed(entity, 4, 0, 1);
            }
            else
            {
                entity->ext.merman.swimMode = 1;
                Anim_StartIndexed(entity, 5, 0, 1);
                entity->flipX = Entity_IsTargetRight(entity);
            }
            break;
        case MERMAN_MOVE_CHOOSE:
        {
            s32 random = RandomNumberGenerator() & 3;
            if (random)
            {
                if (entity->ext.merman.swimMode == 0)
                {
                    entity->accelY.whole = 0;
                    if (ROOM_Y(entity, camera) < entity->ext.merman.homeY - 24)
                        entity->velY.whole = Q16(0.5);
                    else if (ROOM_Y(entity, camera) <= entity->ext.merman.homeY + 8 && (RandomNumberGenerator() & 1))
                        entity->velY.whole = Q16(0.5);
                    else entity->velY.whole = -Q16(0.5);
                    entity->accelX.whole = 0;
                    if (RandomNumberGenerator() & 1) entity->velX.whole = Q16(0.5);
                    else entity->velX.whole = -Q16(0.5);
                }
                else
                {
                    entity->flipX = Entity_IsTargetRight(entity);
                    entity->velX.whole = 0;
                    entity->accelX.whole = 0;
                    entity->accelY.whole = 0;
                    if (ROOM_Y(entity, camera) < entity->ext.merman.homeY - 24)
                        entity->velY.whole = Q16(0.5);
                    else if (ROOM_Y(entity, camera) <= entity->ext.merman.homeY + 8 && (RandomNumberGenerator() & 1))
                        entity->velY.whole = Q16(0.5);
                    else entity->velY.whole = -Q16(0.5);
                }
                entity->subState++;
                entity->timer = 0;
                continue;
            }
            else
            {
                s32 distance = (s16)Target_GetPixelX(entity) - (s16)entity->posX.part16.integer;
                if (distance < 0) distance = -distance;
                if (distance <= 32)
                {
                    entity->velY.whole = Q16(0.5);
                    if (RandomNumberGenerator() & 1) entity->velX.whole = Q16(0.5);
                    else entity->velX.whole = -Q16(0.5);
                    entity->accelX.whole = 0;
                    entity->accelY.whole = 0;
                    entity->timer = 0;
                    entity->subState = MERMAN_MOVE_SWIM;
                }
                else
                {
                    entity->velX.whole = random;
                    entity->accelX.whole = random;
                    entity->velY.whole = -Q16(5.25);
                    entity->accelY.whole = 0x2800;
                    entity->subState = MERMAN_MOVE_LEAP;
                    Anim_StartIndexed(entity, 0, 0, 1);
                    entity->ext.merman.leapSplashed = random;
                    entity->ext.merman.swimMode = random;
                    entity->ext.merman.landSplashed = random;
                }
            }
            break;
        }
        case MERMAN_MOVE_WAIT:
            if (entity->timer++ > 31) entity->subState = MERMAN_MOVE_CHOOSE;
            /* fall through */
        case MERMAN_MOVE_SWIM:
            EntityMove(entity);
            if ((s16)entity->spawnParam0 == 1)
            {
                s32 roomX = (s16)(entity->posX.part16.integer + camera->xPos.part16.integer);
                /* Narrow the partial sum before subtraction to retain agbcc ordering. */
                if (roomX < 136) entity->posX.part16.integer = (u16)(entity->posX.part16.integer + 136) - roomX;
                else if (roomX > 408) entity->posX.part16.integer = (u16)(entity->posX.part16.integer + 408) - roomX;
            }
            break;
        case MERMAN_MOVE_LEAP:
        {
            flags = Entity_MoveWithOptionalCeilingCollision(entity, 0x20000, -0x200000, 1);
            if (entity->velY.whole < 0 && entity->ext.merman.leapSplashed == 0 && ROOM_Y(entity, camera) < entity->ext.merman.homeY && !(flags & 0x80))
            {
                s32 offset;
                entity->ext.merman.leapSplashed = 1;
                offset = Collision_FindWaterSurfaceOffset((s16)entity->posX.part16.integer, entity->posY.part16.integer - 32);
                Effect_SpawnStationaryAnimation(entity->posX.whole, entity->posY.whole - 0x200000 + (offset << 16), entity->spriteLayer - 1);
            }
            if (entity->velY.whole > 0 && entity->ext.merman.landSplashed == 0 && (flags & 0x40))
            {
                s32 offset;
                entity->ext.merman.landSplashed = 1;
                offset = Collision_FindWaterSurfaceOffset((s16)entity->posX.part16.integer, entity->posY.part16.integer - 7);
                Effect_SpawnStationaryAnimation(entity->posX.whole, entity->posY.whole - 0x70000 + (offset << 16), entity->spriteLayer - 1);
                entity->subState = MERMAN_MOVE_FALL_BACK;
            }
            if (flags & 4)
            {
                entity->subState = MERMAN_MOVE_WALK;
                entity->accelX.whole = 0;
                entity->velY.whole = Q16(2);
                entity->accelY.whole = 0x1800;
                entity->ext.merman.leapSplashed = 0;
                entity->ext.merman.swimMode = 0;
                entity->ext.merman.landSplashed = 0;
                entity->ext.merman.walkCount = 0;
                Anim_StartIndexed(entity, 2, 0, 1);
                entity->flipX = Entity_IsTargetRight(entity);
                if (entity->flipX) entity->velX.whole = Q16(0.5);
                else entity->velX.whole = -Q16(0.5);
                entity->timer = 0;
            }
            break;
        }
        case MERMAN_MOVE_WALK:
        {
            flags = Entity_MoveWithOptionalCeilingCollision(entity, 0x20000, -0x200000, 0);
            if ((flags & 0x44) == 0x40 && entity->ext.merman.landSplashed == 0)
            {
                s32 offset;
                entity->ext.merman.landSplashed = 1;
                offset = Collision_FindWaterSurfaceOffset((s16)entity->posX.part16.integer, entity->posY.part16.integer - 7);
                Effect_SpawnStationaryAnimation(entity->posX.whole, entity->posY.whole - 0x70000 + (offset << 16), entity->spriteLayer - 1);
                entity->subState = MERMAN_MOVE_FALL_BACK;
            }
            else if (!(flags & 4)) entity->subState = MERMAN_MOVE_FALL_BACK;
            else if (entity->timer++ > 59)
            {
                entity->timer = 0;
                if ((s8)++entity->ext.merman.walkCount > 8)
                {
                    entity->velX.whole = 0;
                    entity->accelX.whole = 0;
                    entity->velY.whole = -Q16(3);
                    entity->accelY.whole = 0x1800;
                    entity->subState = MERMAN_MOVE_FALL_BACK;
                    Anim_StartIndexed(entity, 0, 0, 1);
                    entity->ext.merman.leapSplashed = 0;
                    entity->ext.merman.landSplashed = 0;
                }
                else if (RandomNumberGenerator() & 3)
                {
                    entity->flipX = Entity_IsTargetRight(entity);
                    if (entity->flipX) entity->velX.whole = Q16(0.5);
                    else entity->velX.whole = -Q16(0.5);
                }
                else
                {
                    entity->state = MERMAN_STATE_ATTACK;
                    entity->subState = 0;
                }
            }
            break;
        }
        case MERMAN_MOVE_FALL_BACK:
        {
            flags = Entity_MoveAndProbePointCollision(entity, 0x2800, -0x200000, 0);
            if (entity->velY.whole > 0 && entity->ext.merman.landSplashed == 0 && (flags & 0x40))
            {
                s32 offset;
                entity->ext.merman.landSplashed = 1;
                offset = Collision_FindWaterSurfaceOffset((s16)entity->posX.part16.integer, entity->posY.part16.integer - 7);
                Effect_SpawnStationaryAnimation(entity->posX.whole, entity->posY.whole - 0x70000 + (offset << 16), entity->spriteLayer - 1);
            }
            break;
        }
        case MERMAN_MOVE_JUMP_OUT:
        {
            flags = Entity_MoveWithOptionalCeilingCollision(entity, 0x20000, -0x200000, 0);
            if ((flags & 0x44) == 0x40 && entity->ext.merman.landSplashed == 0)
            {
                s32 offset;
                entity->ext.merman.landSplashed = 1;
                offset = Collision_FindWaterSurfaceOffset((s16)entity->posX.part16.integer, entity->posY.part16.integer - 7);
                Effect_SpawnStationaryAnimation(entity->posX.whole, entity->posY.whole - 0x70000 + (offset << 16), entity->spriteLayer - 1);
            }
            if (entity->timer++ > 59)
            {
                entity->timer = 0;
                if (!(flags & 4)) break;
                if (RandomNumberGenerator() & 3)
                {
                    entity->flipX = Entity_IsTargetRight(entity);
                    if (entity->flipX) entity->velX.whole = Q16(0.5);
                    else entity->velX.whole = -Q16(0.5);
                }
                else
                {
                    entity->state = MERMAN_STATE_ATTACK;
                    entity->subState = 0;
                }
            }
            if (flags & 4) entity->ext.merman.landSplashed = 0;
            break;
        }
        }
        return;
    }
}

/* Play the Merman attack, emit its projectile and restart movement. */
static inline void RestartJump(struct EwramData_EntityData *entity)
{
    entity->state = MERMAN_STATE_MOVE;
    entity->subState = MERMAN_MOVE_JUMP_OUT;
    entity->accelX.whole = 0;
    entity->velY.whole = Q16(4);
    entity->accelY.whole = 0x1800;
    entity->ext.merman.leapSplashed = 0;
    entity->ext.merman.swimMode = 0;
    entity->ext.merman.landSplashed = 0;
    Anim_StartIndexed(entity, 2, 0, 1);
    entity->flipX = Entity_IsTargetRight(entity);
    if (entity->flipX) entity->velX.whole = Q16(0.5);
    else entity->velX.whole = -Q16(0.5);
    entity->timer = 0;
}
static inline void RestartSwim(struct EwramData_EntityData *entity)
{
    entity->state = MERMAN_STATE_MOVE;
    entity->subState = MERMAN_MOVE_WALK;
    entity->accelX.whole = 0;
    entity->velY.whole = Q16(2);
    entity->accelY.whole = 0x1800;
    entity->ext.merman.leapSplashed = 0;
    entity->ext.merman.swimMode = 0;
    entity->ext.merman.landSplashed = 0;
    Anim_StartIndexed(entity, 2, 0, 1);
    entity->flipX = Entity_IsTargetRight(entity);
    if (entity->flipX) entity->velX.whole = Q16(0.5);
    else entity->velX.whole = -Q16(0.5);
    entity->timer = 0;
}
/**
 * @brief Attack state machine (MERMAN_STATE_ATTACK): animation 3 and, from its fourth step,
 * sound 0x7A and Merman_SpawnShot; then back to MERMAN_STATE_MOVE.
 */
void Merman_UpdateAttack(struct EwramData_EntityData *entity)
{
    switch (entity->subState)
    {
    case 0:
        Anim_StartIndexed(entity, 3, 0, 0);
        entity->subState++;
        break;
    case 1:
        if (entity->animStep > 3)
        {
            PlaySong(0x7A);
            Merman_SpawnShot(entity);
            entity->subState++;
        }
        break;
    case 2:
        if (entity->animDone)
        {
            if (entity->spawnParam0 == 0)
                RestartJump(entity);
            else
                RestartSwim(entity);
        }
        break;
    }
}

/* Apply a Merman hit and begin the falling death state when HP is exhausted. */
void Merman_OnHit(struct EwramData_EntityData *entity, struct EwramData_EntityData *attacker, u16 *hit)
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
        PlaySong(SE_ENEMY_DEATH);
        Anim_StartIndexed(entity, 1, 0, 1);
        entity->palette = entity->basePalette;
        entity->timer = 40;
        entity->state = MERMAN_STATE_DEATH;
        entity->velX.whole = 0;
        entity->accelX.whole = 0;
        entity->velY.whole = 0;
        entity->accelY.whole = Q16(0.125);
    }
}

/**
 * @brief Spawn the horizontal shot 5 px in front of and 24 px above parent at
 * 2 px per frame in its facing direction.
 */
void Merman_SpawnShot(struct EwramData_EntityData *parent)
{
    struct EwramData_EntityData *projectile = EntityCreateInRange(ENTITY_SLOT_OBJECT_FIRST, ENTITY_SLOT_OBJECT_LAST, MermanShot_Update);
    if (projectile)
    {
        if (!MermanShot_LoadGraphics(parent, projectile)) EntityDelete(projectile);
        projectile->scrollWithBg = 1;
        MermanShot_EnableHitBoxes(projectile);
        projectile->spriteLayer = parent->spriteLayer + 1;
        ENTITY_CREATOR(projectile) = parent;
        projectile->flipX = parent->flipX;
        if (parent->flipX)
        {
            projectile->posX.part16.integer = parent->posX.part16.integer + 5;
            projectile->velX.whole = Q16(2);
        }
        else
        {
            projectile->posX.part16.integer = parent->posX.part16.integer - 5;
            projectile->velX.whole = -Q16(2);
        }
        projectile->posY.part16.integer = parent->posY.part16.integer - 24;
        projectile->spawnIndex = parent->spawnIndex;
        projectile->basePalette = parent->basePalette;
        projectile->attack = parent->attack;
    }
}

/**
 * @brief 7171C | Activate box slot 0xA with MermanShot_DamagePlayerOnContact /
 * MermanShot_OnHit and set both boxes to the bytes of 0x0810FCF8 (x -8, y -4, w
 * 16, h 8 - not a ROM address); clear HIT_NO_ATTACK and HIT_NO_DAMAGE.
 */
void MermanShot_EnableHitBoxes(struct EwramData_EntityData *entity)
{
    u32 box = HITBOX(-8, -4, 16, 8);

    Hit_Enable(entity, 0xA, MermanShot_DamagePlayerOnContact, MermanShot_OnHit);
    HitBox_SetBody(entity, &box);
    HitBox_SetAttack(entity, &box);
    entity->hit.flags &= ~HIT_NO_ATTACK;
    entity->hit.flags &= ~HIT_NO_DAMAGE;
}

/**
 * @brief Shot update: fly until off screen (MERMAN_SHOT_STATE_FLY); MERMAN_SHOT_STATE_BURST bursts into two
 * random effects and deletes the shot.
 */
void MermanShot_Update(struct EwramData_EntityData *entity)
{
    struct HitResult result;
    switch (entity->state)
    {
    case MERMAN_SHOT_STATE_FLY:
        EntityMoveX(entity);
        if (EntityIsOutsideScreen(entity, 1))
        {
            EntityDelete(entity);
            return;
        }
        break;
    case MERMAN_SHOT_STATE_UNUSED: break;
    case MERMAN_SHOT_STATE_BURST:
        Effect_SpawnRandom(entity->posX.whole, entity->posY.whole, 0xA0000, 0x40000, entity->spriteLayer);
        Effect_SpawnRandom(entity->posX.whole, entity->posY.whole, 0xA0000, 0x40000, entity->spriteLayer);
        EntityDelete(entity);
        return;
    }
    Hit_CheckWithPlayer(&result, entity);
    Anim_Update(entity);
}

/**
 * @brief 717E0 | Give projectile Merman's graphics (palette row of entity),
 * animation 6; 0 when no graphics slot is free.
 */
u8 MermanShot_LoadGraphics(struct EwramData_EntityData *entity, struct EwramData_EntityData *projectile)
{
    s32 gfx = ObjGfx_Find(sMermanGfx);

    if (gfx < 0)
        return 0;
    Sprite_Attach(projectile, sMermanSpriteSheet, gfx, entity->basePalette);
    Anim_StartIndexed(projectile, 6, 0, 1);
    Anim_Update(projectile);
    projectile->drawFunc = Sprite_DrawEntity;
    return 1;
}

/**
 * @brief 71830 | Contact: Player_ApplyContactDamage(attack, 2, 0, 1), then
 * MERMAN_SHOT_STATE_BURST with a 0x28 frame timer.
 */
void MermanShot_DamagePlayerOnContact(struct EwramData_EntityData *entity)
{
    struct PlayerContactDamage contactDamage;

    contactDamage.attack = entity->attack;
    contactDamage.attributes = 2;
    contactDamage.unused = 0;
    contactDamage.reaction = 1;
    contactDamage.sourceX = entity->posX.whole;
    contactDamage.sourceY = entity->posY.whole;
    Player_ApplyContactDamage(&contactDamage);
    entity->state = MERMAN_SHOT_STATE_BURST;
    entity->timer = 0x28;
    entity->subState = 0;
}

/**
 * @brief 71870 | Hit: hit effect, then MERMAN_SHOT_STATE_BURST with a 0x28 frame timer.
 */
void MermanShot_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit)
{
    Player_CalculateAttackPower(hit[2]);
    entity->state = MERMAN_SHOT_STATE_BURST;
    entity->timer = 0x28;
    entity->subState = 0;
}

/**
 * @brief 7188C | Load the graphics of Merman; 0 when no slot is free.
 */
u8 Merman_LoadGraphics(struct EwramData_EntityData *entity)
{
    s32 gfx = ObjGfx_LoadResource(sMermanGfx, 0);

    if (gfx < 0)
        return 0;
    entity->basePalette = ObjPalette_FindOrLoadVariant(sMermanPalette, 0);
    Sprite_Attach(entity, sMermanSpriteSheet, gfx, entity->basePalette);
    entity->drawFunc = Sprite_DrawEntity;
    return 1;
}

/**
 * @brief 718D8 | Player_ApplyContactDamage with (attack, 0, 0, 0) at the entity
 * position (same as Chaos2Part_DamagePlayerOnContact).
 */
void Enemy_DamagePlayerOnContact(struct EwramData_EntityData *entity)
{
    Entity_DamagePlayerOnContact(entity, 0, 0, 0);
}
