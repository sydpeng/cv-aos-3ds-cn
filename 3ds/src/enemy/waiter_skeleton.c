/*
 * Waiter Skeleton: tray, throw, walk, hits; thrown tray and Skull Archer arrow contact / hit callbacks.
 * Built without -f2003-patch (the hit callbacks need it off; the rest compiles the same either way).
 */
#include "waiter_skeleton.h"
#include "core.h"
#include "graphics.h"
#include "structs/ewram.h"
#include "sound.h"
#include "gameplay.h"
#include "structs/entity_render_flags.h"
#include "player_core.h"
#include "enemy_common.h"
#include "entity_common.h"
#include "hitbox.h"
#include "math_anim.h"
#include "oam.h"
#include "obj_gfx.h"
#include "obj_palette.h"
#include "skull_archer.h"
#include "data/data_118B48.h"
#include "data/data_4F1444.h"
#include "entity_hit.h"
#include "constants/hit_flags.h"
#include "constants/songs.h"


void WaiterSkeletonThrownTray_DamagePlayerOnContact(struct EwramData_EntityData *);
void WaiterSkeletonThrownTray_OnHit(struct EwramData_EntityData *);
void WaiterSkeleton_OnHit(struct EwramData_EntityData *, s32, u16 *);

/* States of WaiterSkeleton (entity->state), named after the update function the dispatcher calls. */
enum {
    WAITER_SKELETON_STATE_WAIT_FOR_TARGET = 0,
    WAITER_SKELETON_STATE_THROW = 1,
    WAITER_SKELETON_STATE_WALK = 2,
    WAITER_SKELETON_STATE_DEATH = 3,
    WAITER_SKELETON_STATE_ANIM_ONLY = 4,
};

/* States of WaiterSkeletonThrownTray (entity->state). */
enum {
    WAITER_SKELETON_THROWN_TRAY_STATE_INIT = 0,
    WAITER_SKELETON_THROWN_TRAY_STATE_HELD = 1,
    WAITER_SKELETON_THROWN_TRAY_STATE_CARRIED = 2,
    WAITER_SKELETON_THROWN_TRAY_STATE_DROP = 3,
    WAITER_SKELETON_THROWN_TRAY_STATE_FLY = 4,
    WAITER_SKELETON_THROWN_TRAY_STATE_BURST = 5,
};

/* entity->subState of WaiterSkeleton_UpdateThrow */
enum {
    WAITER_SKELETON_THROW_CHOOSE = 0,
    WAITER_SKELETON_THROW_THROW_TRAY = 1,
    WAITER_SKELETON_THROW_TRAY_END = 2,
    WAITER_SKELETON_THROW_THROW_PLATE = 3,
    WAITER_SKELETON_THROW_PLATE_END = 4,
};

/* entity->subState of WaiterSkeleton_UpdateWalk */
enum {
    WAITER_SKELETON_WALK_WALK = 0,
    WAITER_SKELETON_WALK_APPROACH = 1,
    WAITER_SKELETON_WALK_STRIKE = 2,
    WAITER_SKELETON_WALK_ADVANCE = 3,
    WAITER_SKELETON_WALK_BACK_OFF = 4,
    WAITER_SKELETON_WALK_RETREAT = 5,
};

/* States of SkullArcherArrow (entity->state). */
enum {
    SKULL_ARCHER_ARROW_STATE_FLY = 0,
    SKULL_ARCHER_ARROW_STATE_STUCK = 1,
    SKULL_ARCHER_ARROW_STATE_BREAK = 2,
};

/* States of SkullArcher (entity->state). */
enum {
    SKULL_ARCHER_STATE_IDLE = 0,
    SKULL_ARCHER_STATE_SHOOT = 1,
    SKULL_ARCHER_STATE_PATROL = 2,
};

/* entity->subState of SkullArcher_UpdateShoot */
enum {
    SKULL_ARCHER_SHOOT_DRAW = 0,
    SKULL_ARCHER_SHOOT_COOLDOWN = 1,
};

/* entity->subState of SkullArcher_UpdatePatrol */
enum {
    SKULL_ARCHER_PATROL_WALK = 0,
    SKULL_ARCHER_PATROL_RETREAT = 1,
};

/* Attached animated effect: follows a sprite part while its owner's flag 2
 * is set. */
void WaiterSkeletonTray_Update(struct EwramData_EntityData *entity)
{
    u16 offset[2];
    struct EwramData_EntityData *parent = entity->ext.waiterTray.owner;
    if (parent->state == WAITER_SKELETON_STATE_DEATH || !(parent->ext.waiterSkeleton.flags & WAITER_SKELETON_FLAG_TRAY_ITEM))
    {
        entity->deleteRequested = 1;
        return;
    }
    switch (entity->state)
    {
    case 0:
        if (!Entity_LoadGraphics(entity, sWaiterSkeletonGfx, sSkeletonWaiterSkeletonPalette, 0, sWaiterSkeletonSpriteSheet))
        {
            EntityDelete(entity);
            return;
        }
        entity->scrollWithBg = 1;
        entity->spriteLayer = parent->spriteLayer;
        Anim_StartIndexed(entity, 17, 0, 1);
        entity->state++;
        break;
    case 1:
        {
            u16 *partOffset = offset;
            Sprite_GetPartCornerOffset(parent, 0, partOffset);
            entity->flipX = parent->flipX;
            entity->posX.part16.integer = parent->posX.part16.integer + offset[0];
            entity->posY.part16.integer = parent->posY.part16.integer + partOffset[1];
            if ((parent->ext.waiterSkeleton.flags & WAITER_SKELETON_FLAG_TRAY_HIT) && entity->animScriptIndex != 8)
                Anim_StartIndexed(entity, 8, 0, 1);
            break;
        }
    case 2:
        break;
    }
    entity->palette = parent->palette;
    Anim_Update(entity);
}

/* Parent-linked affine entity part: attachment, release, motion and deletion. */
/* This halfword bitfield view preserves the original slot update access width. */

static inline void BoxA(struct EwramData_EntityData *e, s32 box) { HitBox_SetAttackRaw(e, box); }
static inline void BoxB(struct EwramData_EntityData *e, s32 box) { HitBox_SetBodyRaw(e, box); }

void WaiterSkeletonThrownTray_Update(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *parent = entity->ext.waiterTray.owner;
    struct HitResult result;
    s16 offset[2];
    if (entity->state != WAITER_SKELETON_THROWN_TRAY_STATE_BURST && (s16)entity->hp <= 0)
        entity->state = WAITER_SKELETON_THROWN_TRAY_STATE_BURST;
    if (entity->state <= WAITER_SKELETON_THROWN_TRAY_STATE_CARRIED && ((u8)ENTITY_INDEX(entity) != (u8)ENTITY_INDEX(parent) || parent->state == WAITER_SKELETON_THROWN_TRAY_STATE_BURST)) {
        entity->hidden = 0;
        entity->spriteLayer = 19;
        entity->state = WAITER_SKELETON_THROWN_TRAY_STATE_DROP;
        Hit_Enable(entity, 10, WaiterSkeletonThrownTray_DamagePlayerOnContact, WaiterSkeletonThrownTray_OnHit);
        BoxA(entity, 0x0808FCFC);
        BoxB(entity, 0x0808FCFC);
        entity->hit.flags &= (u8)~HIT_NO_DAMAGE;
        entity->hit.flags |= HIT_NO_ATTACK;
    }
    if (gEwramData->gameState.timeStopTimer && entity->state != WAITER_SKELETON_THROWN_TRAY_STATE_BURST) {
        Hit_CheckWithPlayer(&result, entity);
        return;
    }
    switch (entity->state) {
    case WAITER_SKELETON_THROWN_TRAY_STATE_INIT: {
        s16 slot;
        if (!Entity_LoadGraphics(entity, sWaiterSkeletonGfx, sSkeletonWaiterSkeletonPalette, 0, sWaiterSkeletonSpriteSheet))
            { EntityDelete(entity); return; }
        slot = ObjAffine_Alloc(1);
        if (slot < 0)
            { EntityDelete(entity); return; }
        entity->affineIndex = slot;
        entity->affine = 1;
        entity->scrollWithBg = 1;
        entity->spriteLayer = parent->spriteLayer;
        Anim_StartIndexed(entity, entity->ext.waiterTray.anim, 0, 1);
        entity->flipX = parent->flipX;
        entity->accelX.part16.integer = 10;
        if (entity->flipX)
            entity->accelX.part16.integer = -entity->accelX.part16.integer;
        { u16 *origin = &parent->posX.part16.integer;
          u16 x = entity->accelX.part16.integer;
          u16 parentX = *origin;
          x += parentX;
          entity->posX.part16.integer = x; }
        entity->posY.part16.integer = parent->posY.part16.integer - 16;
        if (parent->ext.waiterSkeleton.flags & WAITER_SKELETON_FLAG_TRAY_THROWN) {
            entity->hidden = 1;
            entity->state = WAITER_SKELETON_THROWN_TRAY_STATE_CARRIED;
            break;
        }
        entity->state = WAITER_SKELETON_THROWN_TRAY_STATE_HELD;
    }
    case WAITER_SKELETON_THROWN_TRAY_STATE_HELD:
        if ((u8)ENTITY_INDEX(entity) != (u8)ENTITY_INDEX(parent)) {
            entity->state = WAITER_SKELETON_THROWN_TRAY_STATE_BURST;
            break;
        }
        if (parent->animScriptIndex >= 2 && parent->animScriptIndex <= 6) {
            const struct PartOffset *point = &sWaiterSkeletonTrayOffsets[parent->animScriptIndex];
            Sprite_GetPartCornerOffset(parent, point->index, offset);
            entity->flipX = parent->flipX;
            { u16 *origin = &parent->posX.part16.integer;
          u16 x = offset[0];
          u16 parentX = *origin;
          x += parentX;
          entity->posX.part16.integer = x; }
            entity->posY.part16.integer = offset[1] + parent->posY.part16.integer;
            if (entity->flipX)
                entity->posX.part16.integer -= point->x;
            else
                entity->posX.part16.integer += point->x;
            entity->posY.part16.integer += point->y;
            if (parent->ext.waiterSkeleton.flags & WAITER_SKELETON_FLAG_WALK_STEP) {
                s32 vx;
                entity->state = WAITER_SKELETON_THROWN_TRAY_STATE_FLY;
                PlaySong(SE_THROW);
                Hit_Enable(entity, 10, WaiterSkeletonThrownTray_DamagePlayerOnContact, WaiterSkeletonThrownTray_OnHit);
                BoxA(entity, 0x0808FCFC);
                BoxB(entity, 0x0808FCFC);
                entity->hit.flags &= (u8)~HIT_NO_DAMAGE;
                if (Target_GetX(entity) - entity->posX.whole < 0)
                    vx = -0x14000 - ((entity->posX.whole - Target_GetX(entity)) >> 6);
                else
                    vx = -0x14000 - ((Target_GetX(entity) - entity->posX.whole) >> 6);
                entity->velX.whole = vx;
                entity->accelY.whole = Q16(0.125);
                if (entity->flipX)
                    entity->velX.whole = -vx;
                entity->velY.whole = -Q16(2);
            }
        }
        break;
    case WAITER_SKELETON_THROWN_TRAY_STATE_CARRIED:
        if ((u8)ENTITY_INDEX(entity) != (u8)ENTITY_INDEX(parent)) {
            entity->state = WAITER_SKELETON_THROWN_TRAY_STATE_BURST;
            break;
        }
        if (parent->state == WAITER_SKELETON_STATE_DEATH) {
            entity->state = WAITER_SKELETON_THROWN_TRAY_STATE_DROP;
            break;
        }
        switch (parent->animStep) {
        case 1:
            entity->hidden = 0;
            entity->spriteLayer = parent->spriteLayer + 1;
            break;
        case 3:
            entity->spriteLayer = parent->spriteLayer;
            entity->flipX = parent->flipX;
            entity->accelX.part16.integer = -10;
            if (entity->flipX)
                entity->accelX.part16.integer = 10;
            { u16 *origin = &parent->posX.part16.integer;
          u16 x = entity->accelX.part16.integer;
          u16 parentX = *origin;
          x += parentX;
          { u16 *destination = &entity->posX.part16.integer;
            *destination = x;
            { u16 y = parent->posY.part16.integer - 16;
              /* Recompute the field address: pointer arithmetic folds into a different store. */
              destination = &entity->posY.part16.integer; *destination = y; } } }
            entity->state = WAITER_SKELETON_THROWN_TRAY_STATE_HELD;
            break;
        }
        break;
    case WAITER_SKELETON_THROWN_TRAY_STATE_DROP:
        entity->velX.whole = Q16(0.5);
        if (entity->flipX)
            entity->velX.whole = -entity->velX.whole;
        entity->velY.whole = -Q16(2.5);
        entity->accelY.whole = Q16(0.125);
        PlaySong(SE_THROW);
        entity->state = WAITER_SKELETON_THROWN_TRAY_STATE_FLY;
    case WAITER_SKELETON_THROWN_TRAY_STATE_FLY:
        entity->ext.waiterTray.angle += entity->velX.whole / 64;
        EntityDampVelocityX(entity, 60);
        EntityAccelerateY(entity, 0x80000);
        EntityMoveX(entity);
        EntityMoveY(entity);
        if (!EntityIsOutsideScreen(entity, 4))
            break;
        ObjAffine_Free(entity->affineIndex);
        EntityDelete(entity);
        return;
    case WAITER_SKELETON_THROWN_TRAY_STATE_BURST:
        Effect_SpawnRandom(entity->posX.whole, entity->posY.whole, 0xC0000, 0xC0000, entity->spriteLayer - 1);
        ObjAffine_Free(entity->affineIndex);
        EntityDelete(entity);
        return;
    }
    ObjAffine_Set(entity->ext.waiterTray.angle, 0x10000, 0x10000, entity->flipX, 0, entity->affineIndex);
    if (entity->state != WAITER_SKELETON_THROWN_TRAY_STATE_BURST)
        Hit_CheckWithPlayer(&result, entity);
    Anim_Update(entity);
}

/* Waiter Skeleton: choose and create a thrown object, then resume its walk. */
void WaiterSkeleton_UpdateThrow(struct EwramData_EntityData *entity)
{
    switch (entity->subState)
    {
    case WAITER_SKELETON_THROW_CHOOSE:
        if ((entity->ext.waiterSkeleton.flags & WAITER_SKELETON_FLAG_TRAY_ITEM) && RandomNumberGenerator() % 4 == 0)
            entity->subState = WAITER_SKELETON_THROW_THROW_TRAY;
        else
            entity->subState = WAITER_SKELETON_THROW_THROW_PLATE;
        break;
    case WAITER_SKELETON_THROW_THROW_TRAY:
        {
            struct EwramData_EntityData *child = Entity_CreateObject(WaiterSkeletonThrownTray_Update);
            if (child != NULL)
            {
                child->ext.waiterTray.owner = entity;
                ENTITY_INDEX(child) = ENTITY_INDEX(entity);
                child->attack = entity->attack;
                child->hp = entity->hp;
                child->ext.waiterTray.anim = 17;
            }
            Anim_StartIndexed(entity, 6, 0, 0);
            entity->subState = WAITER_SKELETON_THROW_TRAY_END;
        }
        break;
    case WAITER_SKELETON_THROW_TRAY_END:
        entity->ext.waiterSkeleton.flags &= ~WAITER_SKELETON_FLAG_TRAY_ITEM;
        if (entity->animFlags & ANIM_FLAG_FINISHED)
        {
            Anim_StartIndexed(entity, 3, 0, 1);
            entity->state = WAITER_SKELETON_STATE_WALK;
            entity->stage = 0;
            entity->subState = 0;
        }
        break;
    case WAITER_SKELETON_THROW_THROW_PLATE:
        {
            struct EwramData_EntityData *child = Entity_CreateObject(WaiterSkeletonThrownTray_Update);
            if (child != NULL)
            {
                child->ext.waiterTray.owner = entity;
                ENTITY_INDEX(child) = ENTITY_INDEX(entity);
                child->attack = entity->attack;
                child->hp = entity->hp;
                entity->ext.waiterSkeleton.flags |= WAITER_SKELETON_FLAG_TRAY_THROWN;
                child->ext.waiterTray.anim = 9;
            }
            Anim_StartIndexed(entity, 7, 0, 0);
            entity->subState = WAITER_SKELETON_THROW_PLATE_END;
        }
        break;
    case WAITER_SKELETON_THROW_PLATE_END:
        if (entity->animFlags & ANIM_FLAG_FINISHED)
        {
            Anim_StartIndexed(entity, 3, 0, 1);
            entity->state = WAITER_SKELETON_STATE_WALK;
            entity->stage = 0;
            entity->subState = 0;
        }
        break;
    }
}

/* Waiter Skeleton walking/approach states and breakup animation. */
void WaiterSkeleton_UpdateWalk(struct EwramData_EntityData *entity)
{
    s32 speed = 0x8000;
    switch (entity->subState)
    {
    case WAITER_SKELETON_WALK_WALK:
        Entity_Walk(entity, speed, sWaiterSkeletonWalkProfile, 12);
        if (Target_IsInRect((s16)(entity->posX.part16.integer - 100), (s16)(entity->posY.part16.integer - 40), 200, 80))
        {
            Anim_StartIndexed(entity, 4, 0, 1);
            if ((RandomNumberGenerator() & 3) != 0)
                entity->subState = WAITER_SKELETON_WALK_APPROACH;
            else
            {
                entity->subState = WAITER_SKELETON_WALK_ADVANCE;
                entity->timer = 20;
                Anim_StartIndexed(entity, 4, 0, 1);
            }
        }
        break;
    case WAITER_SKELETON_WALK_APPROACH:
        speed = 0x10000;
        Entity_Walk(entity, speed, sWaiterSkeletonWalkProfile, 12);
        if (Target_IsInRect((s16)(entity->posX.part16.integer - 80), (s16)(entity->posY.part16.integer - 40), 160, 80))
        {
            Anim_StartIndexed(entity, 5, 0, 0);
            entity->subState = WAITER_SKELETON_WALK_STRIKE;
        }
        break;
    case WAITER_SKELETON_WALK_STRIKE:
        if (entity->animStep == 2)
            entity->ext.waiterSkeleton.flags |= WAITER_SKELETON_FLAG_WALK_STEP;
        if (entity->animFlags & ANIM_FLAG_FINISHED)
        {
            entity->ext.waiterSkeleton.flags &= ~(WAITER_SKELETON_FLAG_TRAY_THROWN | WAITER_SKELETON_FLAG_WALK_STEP);
            entity->subState = WAITER_SKELETON_WALK_RETREAT;
            Anim_StartIndexed(entity, 1, 0, 1);
            entity->timer = (RandomNumberGenerator() & 15) + 60;
        }
        break;
    case WAITER_SKELETON_WALK_ADVANCE:
        speed = 0x10000;
        Entity_Walk(entity, speed, sWaiterSkeletonWalkProfile, 12);
        if (entity->timer != 0)
            entity->timer--;
        else
        {
            entity->subState = WAITER_SKELETON_WALK_BACK_OFF;
            entity->timer = 50;
            Anim_StartIndexed(entity, 3, 0, 1);
        }
        break;
    case WAITER_SKELETON_WALK_BACK_OFF:
        Entity_Walk(entity, -speed, sWaiterSkeletonWalkProfile, 12);
        if (entity->timer != 0)
            entity->timer--;
        else
            entity->subState = WAITER_SKELETON_WALK_WALK;
        break;
    case WAITER_SKELETON_WALK_RETREAT:
        Entity_Walk(entity, -speed, sWaiterSkeletonWalkProfile, 12);
        if (entity->timer != 0)
            entity->timer--;
        else
        {
            entity->state = WAITER_SKELETON_STATE_WAIT_FOR_TARGET;
            entity->stage = 0;
            entity->subState = 0;
            Anim_StartIndexed(entity, 0, 0, 1);
        }
        break;
    }
}

/* Spawn fragments using frames 10..16 (or 11..16 without flag 2). */
s32 WaiterSkeleton_SpawnDeathPieces(struct EwramData_EntityData *entity)
{
    switch (entity->subState)
    {
    case 0:
        {
            s32 frame;
            PlaySong(0x6B);
            frame = 10;
            if (!(entity->ext.waiterSkeleton.flags & WAITER_SKELETON_FLAG_TRAY_ITEM))
                frame = 11;
            for (; frame <= 16; frame++)
            {
                struct EwramData_EntityData *part = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, Effect_UpdateSpriteDebris);
                if (part != NULL)
                {
                    s32 tiles;
                    part->posX.whole = entity->posX.whole;
                    part->posY.whole = entity->posY.whole;
                    part->velX.whole = ((RandomNumberGenerator() & 15) - 8) << 14;
                    part->velY.whole = (((RandomNumberGenerator() & 15) - 8) << 12) - 0x28000;
                    part->accelY.whole = Q16(0.125);
                    part->spriteLayer = entity->spriteLayer;
                    tiles = ObjGfx_Find(sWaiterSkeletonGfx);
                    Sprite_Attach(part, sWaiterSkeletonSpriteSheet, tiles, entity->basePalette);
                    part->flipX = entity->flipX;
                    part->drawFunc = Sprite_DrawEntity;
                    part->scrollWithBg = 1;
                    part->timer = (RandomNumberGenerator() & 15) + 40;
                    part->subState = 1;
                    Anim_StartIndexed(part, (u16)frame, 0, 1);
                    Anim_Update(part);
                }
            }
            entity->hidden = 1;
            entity->subState = 1;
        }
        break;
    case 1:
        return 1;
    }
    return 0;
}

/* Waiter Skeleton creation and attached sprite setup. */
void EnemyWaiterSkeletonCreate(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *effect;

    if (!Entity_LoadGraphics(entity, sWaiterSkeletonGfx, sSkeletonWaiterSkeletonPalette, 0, sWaiterSkeletonSpriteSheet))
        { EntityDelete(entity); return; }
    entity->ext.waiterSkeleton.flags |= WAITER_SKELETON_FLAG_TRAY_ITEM;
    effect = Entity_CreateObject(WaiterSkeletonTray_Update);
    if (effect == NULL)
    {
        EntityDelete(entity);
        return;
    }
    effect->ext.waiterTray.owner = entity;
    ENTITY_INDEX(effect) = ENTITY_INDEX(entity);
    effect->attack = entity->attack;
    *(u16 *)&effect->hp = *(u16 *)&entity->hp;
    Anim_StartIndexed(entity, 0, 0, 1);
    Anim_Update(entity);
    if (gEwramData->gameState.bestiaryPreview)
    {
        entity->state = WAITER_SKELETON_STATE_ANIM_ONLY;
        return;
    }
    Enemy_ResetFromTemplate(entity);
    entity->spriteLayer = 19;
    Entity_EnableBoxes(entity, Enemy_OnContact, WaiterSkeleton_OnHit);
    Entity_UpdateBoxes(entity);
    Entity_SnapToGround(entity);
    entity->posY.part16.integer++;
    entity->scrollWithBg = 1;
    entity->state = WAITER_SKELETON_STATE_WAIT_FOR_TARGET;
}

void EnemyWaiterSkeletonUpdate(struct EwramData_EntityData *entity)
{
    if (Enemy_PreUpdate(entity)) return;
    switch (entity->state)
    {
    case WAITER_SKELETON_STATE_WAIT_FOR_TARGET:
        Entity_FaceTarget(entity);
        if (entity->subState == 0
            && Target_IsInRect((s16)(entity->posX.part16.integer - 0xA0),
                            (s16)(entity->posY.part16.integer - 0x28), 0x140, 0x50))
        {
            entity->state = WAITER_SKELETON_STATE_THROW;
            entity->stage = 0;
            entity->subState = 0;
        }
        break;
    case WAITER_SKELETON_STATE_THROW: WaiterSkeleton_UpdateThrow(entity); break;
    case WAITER_SKELETON_STATE_WALK: WaiterSkeleton_UpdateWalk(entity); break;
    case WAITER_SKELETON_STATE_DEATH:
        if (WaiterSkeleton_SpawnDeathPieces(entity)) EntityDelete(entity);
        return;
    case WAITER_SKELETON_STATE_ANIM_ONLY:
        Anim_Update(entity);
        return;
    }
    Enemy_CheckHitPlayer(entity);
    Entity_AnimateWithBoxes(entity);
}

/* Enemy helpers decompiled from assembly. */

void WaiterSkeleton_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit)
{
    if (Enemy_TakeDamage(entity, attacker, hit))
    {
        Enemy_DropRewards(entity);
        entity->palette = entity->basePalette;
        entity->timer = 0x28;
        entity->state = WAITER_SKELETON_STATE_DEATH;
        entity->stage = 0;
        entity->subState = 0;
    }
}

/* Notify the parent when its ENTITY_INDEX still matches the child's. */
void WaiterSkeletonThrownTray_DamagePlayerOnContact(struct EwramData_EntityData *entity)
{
    struct PlayerContactDamage effect;
    struct EwramData_EntityData *parent = entity->ext.waiterTray.owner;
    effect.attributes = 0;
    effect.unused = 0;
    effect.attack = entity->attack;
    effect.reaction = 0;
    effect.sourceX = entity->posX.whole;
    effect.sourceY = entity->posY.whole;
    Player_ApplyContactDamage(&effect);
    if (ENTITY_INDEX(parent) == ENTITY_INDEX(entity))
        parent->ext.waiterSkeleton.flags |= WAITER_SKELETON_FLAG_TRAY_HIT;
}

void WaiterSkeletonThrownTray_OnHit(struct EwramData_EntityData *entity)
{
    entity->hp = 0;
}

/* Record the parent and initial relative position for the child effect. */
void SkullArcherArrow_DamagePlayerOnContact(struct EwramData_EntityData *entity, struct EwramData_EntityData *parent)
{
    struct PlayerContactDamage effect;
    effect.attributes = 0;
    effect.unused = 0;
    effect.attack = entity->attack;
    effect.reaction = 1;
    effect.sourceX = entity->posX.whole;
    effect.sourceY = entity->posY.whole;
    Player_ApplyContactDamage(&effect);
    entity->hit.flags |= HIT_NO_ATTACK;
    entity->hit.flags |= HIT_NO_DAMAGE;
    entity->ext.skullArcherArrow.owner = parent;
    entity->accelX.whole = entity->posX.whole - parent->posX.whole;
    entity->accelY.whole = entity->posY.whole - parent->posY.whole;
    entity->state = SKULL_ARCHER_ARROW_STATE_STUCK;
    entity->timer = 0x1E;
}

/* Projectile: move or follow its parent, then expire or break on impact. */
void SkullArcherArrow_Update(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *parent = entity->ext.skullArcherArrow.owner;
    struct HitResult result;
    if (entity->state != SKULL_ARCHER_ARROW_STATE_BREAK && (s16)entity->hp <= 0)
        entity->state = SKULL_ARCHER_ARROW_STATE_BREAK;
    if (gEwramData->gameState.timeStopTimer != 0 && entity->state != SKULL_ARCHER_ARROW_STATE_BREAK)
        {
        Hit_CheckWithPlayer(&result, entity);
        return;
    }
    if (EntityIsOutsideScreen(entity, 4))
    {
        EntityDelete(entity);
        return;
    }
    switch (entity->state)
    {
        case SKULL_ARCHER_ARROW_STATE_FLY:
            Entity_SetVelocityXFromFacing(entity, 0x30000);
            EntityMoveX(entity);
            Hit_CheckWithPlayer(&result, entity);
            break;
        case SKULL_ARCHER_ARROW_STATE_STUCK:
            entity->posX.whole = parent->posX.whole + entity->accelX.whole;
            entity->posY.whole = parent->posY.whole + entity->accelY.whole;
            if (entity->timer != 0)
            {
                if (--entity->timer == 10)
                    entity->drawSkip = 1;
            }
            else
                entity->deleteRequested = 1;
            break;
        case SKULL_ARCHER_ARROW_STATE_BREAK:
            Effect_SpawnRandom(entity->posX.whole + (entity->velX.whole << 3),
                         entity->posY.whole - 0x160000, 0x40000, 0x40000,
                         entity->spriteLayer - 1);
            EntityDelete(entity);
            break;
    }
}

void SkullArcher_UpdateIdle(struct EwramData_EntityData *entity)
{
    Entity_FaceTarget(entity);
    if (entity->subState == 0 && Target_IsNearEntity(entity, 240, 35))
    {
        s32 index = entity->ext.skullArcher.patternStep / 2;
        if (++entity->ext.skullArcher.patternStep > 4)
            entity->ext.skullArcher.patternStep = 0;
        entity->state = SKULL_ARCHER_STATE_SHOOT;
        entity->stage = 0;
        entity->subState = 0;
        entity->ext.skullArcher.pattern = sSkullArcherPatterns[index];
        Anim_StartIndexed(entity, index + 2, 0, 0);
    }
}

/* Emit an arrow when the next four-byte pattern entry matches the
 * animation frame; after the animation, wait before the next state. */
void SkullArcher_UpdateShoot(struct EwramData_EntityData *entity)
{
    s8 *pattern = (s8 *)entity->ext.skullArcher.pattern;
    switch (entity->subState)
    {
        case SKULL_ARCHER_SHOOT_DRAW:
            if (pattern[0] == entity->animStep && entity->animTimer == 0)
            {
                struct EwramData_EntityData *arrow = Entity_CreateObject(SkullArcherArrow_Update);
                if (arrow != NULL)
                {
                    s32 graphics;
                    PlaySong(SE_SWING);
                    graphics = ObjGfx_Find(sSkullArcherGfx);
                    Sprite_Attach(arrow, sSkullArcherSpriteSheet, graphics, entity->basePalette);
                    arrow->animFrame = 0x19;
                    arrow->flipX = entity->flipX;
                    arrow->drawFunc = Sprite_DrawEntity;
                    arrow->spriteLayer = entity->spriteLayer;
                    arrow->posX.part16.integer = entity->posX.part16.integer;
                    arrow->posY.part16.integer = pattern[1] + entity->posY.part16.integer;
                    arrow->scrollWithBg = 1;
                    arrow->attack = entity->attack;
                    arrow->hp = 1;
                    Hit_Enable(arrow, 10, SkullArcherArrow_DamagePlayerOnContact, SkullArcherArrow_OnHit);
                    HitBox_SetAttackRaw(arrow, HITBOX(-18, -24, 2, 2));
                    HitBox_SetBodyRaw(arrow, HITBOX(-18, -24, 2, 2));
                    arrow->hit.flags &= ~HIT_NO_DAMAGE;
                }
                pattern += 4;
                entity->ext.skullArcher.pattern = (s32)pattern;
            }
            if (entity->animFlags & ANIM_FLAG_FINISHED)
            {
                entity->subState = SKULL_ARCHER_SHOOT_COOLDOWN;
                entity->timer = 0x20;
            }
            break;
        case SKULL_ARCHER_SHOOT_COOLDOWN:
            if (entity->timer != 0)
                entity->timer--;
            else if (entity->spawnParam0 == 0)
            {
                entity->state = SKULL_ARCHER_STATE_IDLE;
                entity->stage = 0;
                entity->subState = 0;
                Anim_StartIndexed(entity, 0, 0, 1);
            }
            else
            {
                entity->state = SKULL_ARCHER_STATE_PATROL;
                entity->stage = 0;
                entity->subState = 0;
                Anim_StartIndexed(entity, 1, 0, 1);
            }
            break;
    }
}

/**
 * @brief AFA9C | Skull Archer patrol: substate 0 walks (Entity_Walk,
 * turning every 128 frames) until the target is in front (Entity_GetTargetDirection
 * 1 when facing right, -1 when facing left) and closer than 80 pixels;
 * substate 1 backs off until 100 pixels away and then shoots (SKULL_ARCHER_STATE_SHOOT,
 * one of the patterns in sSkullArcherPatterns, sprite 2 + pattern).
 * Only matches without -f2003-patch. */
void SkullArcher_UpdatePatrol(struct EwramData_EntityData *entity)
{
    switch (entity->subState)
    {
        case SKULL_ARCHER_PATROL_WALK:
            if (entity->timer++ > 128)
            {
                entity->timer = 0;
                entity->flipX ^= 1;
            }
            Entity_Walk(entity, 0x4000, sSkullArcherWalkProfile, 12);
            if (!entity->flipX || (s8)Entity_GetTargetDirection(entity) != 1) {
                if (entity->flipX || (s8)Entity_GetTargetDirection(entity) != -1)
                    break;
            }
            if (Entity_GetTargetDistance(entity) <= 79)
                entity->subState = SKULL_ARCHER_PATROL_RETREAT;
            break;
        case SKULL_ARCHER_PATROL_RETREAT:
            Entity_Walk(entity, -0xC000, sSkullArcherWalkProfile, 13);
            if (Entity_GetTargetDistance(entity) > 99)
            {
                s32 index = entity->ext.skullArcher.patternStep / 2;
                if (++entity->ext.skullArcher.patternStep > 4)
                    entity->ext.skullArcher.patternStep = 0;
                entity->state = SKULL_ARCHER_STATE_SHOOT;
                entity->stage = 0;
                entity->subState = 0;
                entity->ext.skullArcher.pattern = sSkullArcherPatterns[index];
                Anim_StartIndexed(entity, index + 2, 0, 0);
            }
            break;
    }
}
