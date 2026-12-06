/*
 * Giant Worm and Poison Worm: body, segments and ground following.
 */
#include "core.h"
#include "sound.h"
#include "player_core.h"
#include "graphics.h"
#include "gameplay.h"
#include "structs/ewram.h"
#include "structs/entity_render_flags.h"
#include "bg_and_collision.h"
#include "syscalls.h"
#include "enemy_common.h"
#include "entity_common.h"
#include "entity_motion.h"
#include "hitbox.h"
#include "math_anim.h"
#include "oam.h"
#include "obj_gfx.h"
#include "obj_palette.h"
#include "data/data_118B48.h"
#include "damage_numbers.h"
#include "entity_hit.h"
#include "hit_shared_history.h"
#include "constants/songs.h"

void Worm_SettleOnGround(struct EwramData_EntityData *);
void WormSegment_Update(struct EwramData_EntityData *);
void Worm_Draw(struct EwramData_EntityData *);
void Worm_DamagePlayerOnContact(struct EwramData_EntityData *);
void PoisonWorm_DamagePlayerOnContact(struct EwramData_EntityData *);

/* States of Worm (entity->state). */
enum {
    WORM_STATE_UNUSED = 0,
    WORM_STATE_IDLE = 1,
    WORM_STATE_CRAWL = 2,
    WORM_STATE_DEATH = 3,
    WORM_STATE_SEGMENTS_FAILED = 4,
    WORM_STATE_DELETE = 5,
    WORM_STATE_PREVIEW = 6,
};

/* entity->subState of Worm_StepCrawl */
enum {
    WORM_CRAWL_START = 0,
    WORM_CRAWL_SLIDE = 1,
    WORM_CRAWL_PAUSE = 2,
};

/* States of WormSegment (entity->state). */
enum {
    WORM_SEGMENT_STATE_INIT = 0,
    WORM_SEGMENT_STATE_FOLLOW = 1,
    WORM_SEGMENT_STATE_DEATH = 2,
    WORM_SEGMENT_STATE_DELETE = 3,
    WORM_SEGMENT_STATE_UNUSED = 4,
};

/**
 * @brief Hit on the head or a segment: resolve the damage and apply it to the
 * worm's root entity (flash, HP, death).
 */
void Worm_OnHit(struct EwramData_EntityData *entity, struct EwramData_EntityData *attacker, u16 *hit)
{
    struct EwramData_EntityData *parent = ENTITY_OWNER(entity);
    s32 damage = Player_CalculateAttackPower(hit[2]);
    damage = Hit_ResolveDamage(entity, attacker, hit, damage);
    parent->hitFlashTimer = 8;
    {
        u16 hp = parent->hp;
        damage = (s16)damage;
        parent->hp = hp - damage;
    }
    Entity_ShowDamage(entity, (s16)damage, 0);
    if ((s16)parent->hp <= 0)
    {
        Enemy_DropRewards(parent);
        PlaySong(SE_ENEMY_DEATH_SOFT);
        parent->palette = parent->basePalette;
        parent->state = WORM_STATE_DEATH;
        parent->timer = 0x40;
        parent->velX.whole = -Q16(0.5);
        if (gEwramData->playerState.player->posX.whole > parent->posX.whole) parent->velX.whole = -parent->velX.whole;
        parent->velY.whole = -Q16(3);
    }
}

/**
 * @brief Shared create of Giant Worm (variant 0) and Poison Worm (variant 1):
 * graphics, affine head, body segments (WormSegment_Update), hit boxes
 * (Poison Worm contact with attribute 0x40) and Worm_Draw.
 */
void Worm_Init(struct EwramData_EntityData *root, s32 variant)
{
    u16 matrix;
    struct EwramData_EntityData *previous;
    struct EwramData_EntityData *part;
    s32 spacing;
    s32 tiles;
    s32 i;

    root->scrollWithBg = 1;
    matrix = ObjAffine_Alloc(1);
    if ((s16)matrix < 0)
    {
        EntityDelete(root);
        return;
    }
    root->affineIndex = matrix;
    root->affine = 1;
    Worm_SettleOnGround(root);
    previous = root;
    root->ext.worm.root = root;
    spacing = 0xA0000;
    if (root->flipX)
        spacing = -spacing;
    for (i = 0; i < 4; i++)
    {
        part = Entity_CreateObject(WormSegment_Update);
        if (part == NULL)
        {
            root->ext.worm.aggressive = 1;
            root->state = WORM_STATE_SEGMENTS_FAILED;
            return;
        }
        matrix = ObjAffine_Alloc(1);
        if ((s16)matrix < 0)
        {
            root->ext.worm.aggressive = 1;
            root->state = WORM_STATE_SEGMENTS_FAILED;
            return;
        }
        previous->ext.worm.nextIndex = ENTITY_INDEX(part);
        part->affineIndex = matrix;
        part->affine = 1;
        part->ext.worm.wavePhase = (i + 1) << 12;
        part->ext.worm.root = root;
        part->ext.worm.previous = previous;
        part->ext.worm.segmentIndex = i + 1;
        part->posX.whole = previous->posX.whole + spacing;
        part->posY.whole = previous->posY.whole;
        part->scrollWithBg = 1;
        Worm_SettleOnGround(part);
        part->enemyId = root->enemyId;
        Enemy_ResetFromTemplate(part);
        previous = part;
    }
    Enemy_ResetFromTemplate(root);
    root->drawFunc = Worm_Draw;
    tiles = ObjGfx_LoadResource(sWormGfx, 0);
    root->basePalette = ObjPalette_FindOrLoadVariant(sWormPalette, (u8)variant);
    Sprite_Attach(root, sWormSpriteSheet, tiles, root->basePalette);
    if (variant == 0)
        Anim_StartIndexed(root, 3, 0, 1);
    else
        Anim_StartIndexed(root, 0, 0, 1);
    Anim_Update(root);
    ObjAffine_Set(0, 0x10000, 0x10000, root->flipX, 0, root->affineIndex);
    root->ext.worm.variant = variant;
    root->spriteLayer = 17;
    if (gEwramData->gameState.bestiaryPreview)
    {
        root->state = WORM_STATE_PREVIEW;
        return;
    }
    if (root->ext.worm.variant == 0)
        Hit_Enable(root, 8, Worm_DamagePlayerOnContact, Worm_OnHit);
    else
        Hit_Enable(root, 8, PoisonWorm_DamagePlayerOnContact, Worm_OnHit);
    HitBox_SetBodyRaw(root, HITBOX(-8, -8, 16, 16));
    HitBox_SetAttackRaw(root, HITBOX(-8, -8, 16, 16));
}

/**
 * @brief Push the entity up out of the floor probed 10 px below its position.
 */
void Worm_FollowGround(struct EwramData_EntityData *entity)
{
    u8 *ctl = (u8 *)entity->ext.worm.root;
    u16 x = GetEntityRoomXPositionInteger(entity);
    u16 y = GetEntityRoomYPositionInteger(entity);
    s16 d = Collision_GetPushUp((s16)x, (s16)y + 10);
    u16 hit;

    if (d != 0)
        entity->posY.part16.integer += d + 2;
    else if (ctl[0x1D] == 0)
        ctl[0x1D] = 4;
    hit = 0;
    if (entity->ext.worm.segmentIndex == 0)
    {
        if (entity->ext.worm.crawlDir == 0 && !entity->flipX)
            hit = Collision_GetPushRight((s16)x - 0x18, (s16)y - 8);
        if (entity->ext.worm.crawlDir != 0 && entity->flipX)
            hit = Collision_GetPushLeft((s16)x + 0x18, (s16)y - 8);
    }
    else if (entity->ext.worm.segmentIndex == 4)
    {
        if (ctl[0x1F] != 0 && !entity->flipX)
            hit = Collision_GetPushLeft((s16)x + 0x18, (s16)y - 8);
        if (ctl[0x1F] == 0 && entity->flipX)
            hit = Collision_GetPushRight((s16)x - 0x18, (s16)y - 8);
    }
    if (hit != 0 && ctl[0x1D] == 0)
        ctl[0x1D] = 4;
}

/* Probe up to four vertical offsets and adjust entity Y on the first hit. */
void Worm_SettleOnGround(struct EwramData_EntityData *entity)
{
    s16 offset = -8;
    if (!gEwramData->gameState.bestiaryPreview)
    {
        s32 i = 0;
        u16 *posY = &entity->posY.part16.integer;
        for (; i <= 3; i++)
        {
            u16 x = GetEntityRoomXPositionInteger(entity);
            u16 y = GetEntityRoomYPositionInteger(entity);
            s16 gap = Collision_GetPushUp((s16)x, (s16)y + 10 + offset);

            if (gap != 0)
            {
                *posY += gap + (offset + 2);
                break;
            }
            offset += 16;
        }
    }
}

/* Start a half-pixel step, decelerate through zero, wait, then repeat. */
void Worm_StepCrawl(struct EwramData_EntityData *entity, s32 direction, s32 distance, s32 blocked)
{
    switch (entity->subState)
    {
    case WORM_CRAWL_START:
        if (blocked == 0 || distance > 7)
        {
            if (direction != 0)
            {
                entity->velX.whole = Q16(0.5);
                entity->accelX.whole = -0x300;
            }
            else
            {
                entity->velX.whole = -Q16(0.5);
                entity->accelX.whole = 0x300;
            }
            entity->subState = WORM_CRAWL_SLIDE;
            entity->timer = 0;
        }
        break;
    case WORM_CRAWL_SLIDE:
        entity->timer++;
        entity->velX.whole += entity->accelX.whole;
        if (entity->accelX.whole > 0)
        {
            if (entity->velX.whole >= 0)
                entity->subState = WORM_CRAWL_PAUSE;
        }
        else if (entity->velX.whole <= 0)
            entity->subState = WORM_CRAWL_PAUSE;
        break;
    case WORM_CRAWL_PAUSE:
        if (entity->timer++ > 16)
        {
            entity->subState = WORM_CRAWL_START;
            entity->timer = 0;
        }
        break;
    }
    entity->posX.whole += entity->velX.whole;
    entity->posY.whole += entity->velY.whole;
}

#define ABS(x) ((x) < 0 ? -(x) : (x))

/* Body segment of a worm: crawl after the previous segment along the ground
 * with the root's palette and hit state; when the root turns aggressive,
 * jump off in an arc (WORM_SEGMENT_STATE_DEATH). */
void WormSegment_Update(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *target = entity->ext.worm.previous;
    struct EwramData_EntityData *owner = entity->ext.worm.root;
    struct HitResult result;
    s32 angle = 0;
    s32 amp = 0;

    entity->palette = owner->palette;
    if (entity->state != WORM_SEGMENT_STATE_INIT && owner->state != WORM_STATE_DEATH)
    {
        if (owner->hitFlashTimer != 0 || Entity_IsTimeStopped(owner) != 0)
        {
            if (owner->state == WORM_STATE_DEATH)
                return;
            Player_QueueEntity(entity, 0);
            Hit_CheckWithPlayerSharedHistory(&result, entity, owner);
            return;
        }
        Player_QueueEntity(entity, 1);
    }
    switch (entity->state)
    {
    case WORM_SEGMENT_STATE_INIT:
        if (owner->ext.worm.aggressive != 0)
        {
            if (ENTITY_RENDER_FLAGS16(entity) & 0x101F)
                ObjAffine_Free(entity->affineIndex);
            EntityDelete(entity);
            return;
        }
        {
            s32 tiles = ObjGfx_LoadResource(sWormGfx, 0);
            Sprite_Attach(entity, sWormSpriteSheet, tiles, owner->basePalette);
        }
        entity->basePalette = owner->basePalette;
        entity->flipX = owner->flipX;
        if (entity->ext.worm.segmentIndex != 4)
            Anim_StartIndexed(entity, 1, 0, 1);
        else
            Anim_StartIndexed(entity, 2, 0, 1);
        Anim_Update(entity);
        entity->spriteLayer = 0x11;
        if (gEwramData->gameState.bestiaryPreview)
        {
            entity->state = WORM_SEGMENT_STATE_UNUSED;
            break;
        }
        if (owner->ext.worm.variant == 0)
            Hit_Enable(entity, 8, Worm_DamagePlayerOnContact, Worm_OnHit);
        else
            Hit_Enable(entity, 8, PoisonWorm_DamagePlayerOnContact, Worm_OnHit);
        HitBox_SetBodyRaw(entity, HITBOX(-8, -8, 16, 16));
        HitBox_SetAttackRaw(entity, HITBOX(-8, -8, 16, 16));
        entity->state++;
    case WORM_SEGMENT_STATE_FOLLOW:
        Worm_StepCrawl(entity, owner->ext.worm.crawlDir, target->timer, 1);
        Worm_FollowGround(entity);
        if (!entity->flipX)
            angle = ANGLE_180;
        if (owner->ext.worm.aggressive != 0)
        {
            entity->state = WORM_SEGMENT_STATE_DEATH;
            entity->timer = 0x38;
            entity->accelY.whole = angle;
            entity->velX.whole = (entity->ext.worm.segmentIndex << 15) - 0x6000;
            if (gEwramData->playerState.player->posX.whole > entity->posX.whole)
                entity->velX.whole = -entity->velX.whole;
            entity->velY.whole = -Q16(3);
        }
        break;
    case WORM_SEGMENT_STATE_DEATH:
        entity->posX.whole += entity->velX.whole;
        entity->posY.whole += entity->velY.whole;
        entity->velY.whole += Q16(0.125);
        if (entity->flipX)
            entity->accelY.whole -= 0x100;
        else
            entity->accelY.whole += 0x100;
        angle = entity->accelY.whole;
        if ((entity->timer & 7) == 0)
            Effect_SpawnRandom(entity->posX.whole, entity->posY.whole, 0x100000, 0x100000, entity->spriteLayer - 2);
        if (entity->timer != 0)
        {
            entity->timer--;
            break;
        }
    case WORM_SEGMENT_STATE_DELETE:
        if (ENTITY_RENDER_FLAGS16(entity) & 0x101F)
            ObjAffine_Free(entity->affineIndex);
        EntityDelete(entity);
        return;
    }
    if (entity->state == WORM_SEGMENT_STATE_UNUSED)
    {
        if (!entity->flipX)
            angle = ANGLE_180;
        if (owner->ext.worm.variant != 0)
        {
            amp = ABS(Sin((u16)entity->ext.worm.wavePhase) * 0x6000 / 0x10000);
            entity->ext.worm.wavePhase += 0x200;
        }
        ObjAffine_Set((u16)EntityAngleTo(entity, target) + angle, 0x10000, amp + 0x10000, entity->flipX, 0, entity->affineIndex);
        Anim_Update(entity);
    }
    else
    {
        if (owner->ext.worm.variant != 0)
        {
            amp = ABS(Sin((u16)entity->ext.worm.wavePhase) * 0x6000 / 0x10000);
            entity->ext.worm.wavePhase += 0x200;
        }
        ObjAffine_Set((u16)EntityAngleTo(entity, target) + angle, 0x10000, amp + 0x10000, entity->flipX, 0, entity->affineIndex);
        if (owner->state != WORM_STATE_DEATH)
            Hit_CheckWithPlayerSharedHistory(&result, entity, owner);
        Anim_Update(entity);
    }
}

/**
 * @brief Return the angle of the floor under the entity from probes 8 px to
 * each side.
 */
s32 Worm_GetSlopeAngle(struct EwramData_EntityData *e)
{
    s16 x = GetEntityRoomXPositionInteger(e);
    s16 y1 = GetEntityRoomYPositionInteger(e);
    s16 x2 = x + 8;
    s16 y2 = y1;
    s32 i;
    s16 x1 = x - 8;
    s16 h;
    for (i = 0; i < 32; i += 8)
    {
        h = Collision_GetPushUp(x1, y1 + 10 + i);
        if (h != 0)
        {
            y1 = y1 + h + i;
            break;
        }
    }
    for (i = 0; i < 32; i += 8)
    {
        h = Collision_GetPushUp(x2, y2 + i + 10);
        if (h != 0)
        {
            y2 = y2 + h + i;
            break;
        }
    }
    return (u16)ArcTan2(x1 - x2, y1 - y2) + 0x8000;
}

/* Enemy update: counted hops with random/target-based facing, knockback fall and despawn states. */

void Worm_Update(struct EwramData_EntityData *entity)
{
    struct HitResult result;
    s32 zero = 0;
    s32 angle = 0;
    struct EwramData *ew;

    if (entity->state)
    {
        Player_TrackEntity(entity);
        if (Enemy_IsStunned(entity))
        {
            if (entity->state == WORM_STATE_DEATH)
                return;
            Player_QueueEntity(entity, 0);
            Hit_CheckWithPlayer(&result, entity);
            return;
        }
        if (entity->state != WORM_STATE_DEATH)
            Player_QueueEntity(entity, 1);
    }
    switch (entity->state)
    {
    case WORM_STATE_UNUSED:
        entity->state = WORM_STATE_UNUSED;
    case WORM_STATE_IDLE:
        if (entity->ext.worm.turnTimer)
        {
            entity->state = WORM_STATE_CRAWL;
            if (entity->ext.worm.turnTimer == 4)
            {
                if (entity->ext.worm.crawlDir)
                    entity->ext.worm.crawlDir = 0;
                else
                    entity->ext.worm.crawlDir = 1;
            }
            entity->ext.worm.turnTimer--;
            break;
        }
        if (!Target_IsInRect((s16)(entity->posX.part16.integer - 0xA0), (s16)(entity->posY.part16.integer - 0x3C), 0x140, 0x78))
            entity->ext.worm.crawlDir = RandomNumberGenerator() & 1;
        else if (!(ew = gEwramData)->playerState.enemyTarget)
            entity->ext.worm.crawlDir = RandomNumberGenerator() & 1;
        else if ((ew = gEwramData)->playerState.enemyTarget->posX.whole < entity->posX.whole)
            entity->ext.worm.crawlDir = 0;
        else
            entity->ext.worm.crawlDir = 1;
        entity->state = WORM_STATE_CRAWL;
        break;
    case WORM_STATE_CRAWL:
        Worm_StepCrawl(entity, entity->ext.worm.crawlDir, 0, 0);
        Worm_FollowGround(entity);
        if (!entity->subState)
            entity->state = WORM_STATE_IDLE;
        break;
    case WORM_STATE_DEATH:
        entity->ext.worm.aggressive = 1;
        entity->posX.whole += entity->velX.whole;
        entity->posY.whole += entity->velY.whole;
        entity->velY.whole += Q16(0.125);
        if (entity->flipX)
            entity->accelY.whole -= 0x100;
        else
            entity->accelY.whole += 0x100;
        angle = entity->accelY.whole;
        if (!(entity->timer & 7))
            Effect_SpawnRandom(entity->posX.whole, entity->posY.whole, 0x100000, 0x10000, entity->spriteLayer - 2);
        if (--entity->timer == 0)
        {
            ObjAffine_Free(entity->affineIndex);
            EntityDelete(entity);
            return;
        }
        break;
    case WORM_STATE_SEGMENTS_FAILED:
        entity->timer = 2;
        entity->state = WORM_STATE_DELETE;
    case WORM_STATE_DELETE:
        if (--entity->timer == 0)
        {
            ObjAffine_Free(entity->affineIndex);
            EntityDelete(entity);
        }
        return;
    case WORM_STATE_PREVIEW:
        ObjAffine_Set(angle, 0x10000, zero + 0x10000, entity->flipX, 0, entity->affineIndex);
        Anim_Update(entity);
        return;
    }
    if (entity->state != WORM_STATE_DEATH)
    {
        Hit_CheckWithPlayer(&result, entity);
        angle = Worm_GetSlopeAngle(entity);
        entity->accelY.whole = angle;
    }
    ObjAffine_Set(angle, 0x10000, zero + 0x10000, entity->flipX, 0, entity->affineIndex);
    Anim_Update(entity);
}

/**
 * @brief AE334 | Player_ApplyContactDamage with (attack, 0, 0, 0) at the entity
 * position (same as Chaos2Part_DamagePlayerOnContact).
 */
void Worm_DamagePlayerOnContact(struct EwramData_EntityData *entity)
{
    Entity_DamagePlayerOnContact(entity, 0, 0, 0);
}

/**
 * @brief AE360 | Giant Worm create: Worm_Init variant 0.
 */
void EnemyGiantWormCreate(struct EwramData_EntityData *entity)
{
    Worm_Init(entity, 0);
}

/**
 * @brief AE36C | Giant Worm update.
 */
void EnemyGiantWormUpdate(struct EwramData_EntityData *entity)
{
    Worm_Update(entity);
}

/**
 * @brief AE378 | Poison Worm create: Worm_Init variant 1.
 */
void EnemyPoisonWormCreate(struct EwramData_EntityData *entity)
{
    Worm_Init(entity, 1);
}

/**
 * @brief AE384 | Poison Worm update: same as Giant Worm.
 */
void EnemyPoisonWormUpdate(struct EwramData_EntityData *entity)
{
    Worm_Update(entity);
}

/**
 * @brief AE390 | Draw up to 5 body segments, following the chain of slots
 * in nextIndex until an empty entity.
 */
void Worm_Draw(struct EwramData_EntityData *entity)
{
    s32 i = 0;

    do
    {
        if (entity->updateFunc == NULL)
            break;
        Sprite_Draw(entity);
        entity = &gEwramData->entityData[entity->ext.worm.nextIndex];
    } while (++i <= 4);
}

/**
 * @brief AE3CC | Player_ApplyContactDamage with (attack, 0x40, 0, 0) at the
 * entity position.
 */
void PoisonWorm_DamagePlayerOnContact(struct EwramData_EntityData *entity)
{
    struct PlayerContactDamage contactDamage;

    contactDamage.attack = entity->attack;
    contactDamage.attributes = 0x40;
    contactDamage.unused = 0;
    contactDamage.reaction = 0;
    contactDamage.sourceX = entity->posX.whole;
    contactDamage.sourceY = entity->posY.whole;
    Player_ApplyContactDamage(&contactDamage);
}
