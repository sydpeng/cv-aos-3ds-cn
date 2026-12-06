/*
 * Killer Mantle (hover, jump attack, death, create, hits, update), the Cockatrice family (parts, patrol, attack, death, create, hits, Cockatrice / Basilisk) and the Death overlay / weapon wall traversal.
 * Built without -f2003-patch (KillerMantle_UpdateHover and CockatriceFamily_UpdateAttack need it off; the rest compiles the same either way).
 */
#include "killer_mantle.h"
#include "core.h"
#include "graphics.h"
#include "structs/ewram.h"
#include "cockatrice_entity.h"
#include "player_core.h"
#include "bg_and_collision.h"
#include "music.h"
#include "sound.h"
#include "gameplay.h"
#include "syscalls.h"
#include "effects.h"
#include "enemy_common.h"
#include "entity_common.h"
#include "entity_motion.h"
#include "hitbox.h"
#include "man_eater.h"
#include "math_anim.h"
#include "oam.h"
#include "obj_gfx.h"
#include "obj_palette.h"
#include "data/data_118B48.h"
#include "data/data_4F1444.h"
#include "entity_hit.h"
#include "constants/hit_flags.h"
#include "constants/songs.h"
#include "constants/entity_states.h"

/* KillerMantle_UpdateHover (KILLER_MANTLE_STATE_HOVER of the enemy created at 0x080BB70C); only matches without -f2003-patch
 * (NO_2003_PATCH_SRCS in ../Makefile). (Target_IsNearEntity test through an inline with two
 * returns, state 1 constant in a block variable). */

#define ABS(x) ((x) < 0 ? -(x) : (x))


// The offsets are passed sign-extended here (u16 in the definition).
void CockatriceFamilyAttack_Draw(struct EwramData_EntityData *entity);
void CockatriceFamilyAttack_DamagePlayerOnContact(struct EwramData_EntityData *entity);

void KillerMantle_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit);
void CockatriceFamily_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit);

/* entity->subState of KillerMantle_UpdateHover */
enum {
    KILLER_MANTLE_HOVER_START = 0,
    KILLER_MANTLE_HOVER_RISE = 1,
    KILLER_MANTLE_HOVER_SWAY = 2,
};

/* entity->subState of KillerMantle_UpdateJumpAttack */
enum {
    KILLER_MANTLE_JUMP_START = 0,
    KILLER_MANTLE_JUMP_CROUCH = 1,
    KILLER_MANTLE_JUMP_JUMP = 2,
    KILLER_MANTLE_JUMP_LAND = 3,
};

/* entity->subState of KillerMantle_UpdateDeath */
enum {
    KILLER_MANTLE_DEATH_START = 0,
    KILLER_MANTLE_DEATH_BURST = 1,
};

/* States of CockatriceFamily (entity->state). */
enum {
    COCKATRICE_FAMILY_STATE_PATROL = 0,
    COCKATRICE_FAMILY_STATE_ATTACK = 1,
    COCKATRICE_FAMILY_STATE_DEATH = 2,
    COCKATRICE_FAMILY_STATE_PREVIEW = 3,
};

/* States of CockatriceFamilyPart (entity->state). */
enum {
    COCKATRICE_FAMILY_PART_STATE_INIT = 0,
    COCKATRICE_FAMILY_PART_STATE_FOLLOW = 1,
    COCKATRICE_FAMILY_PART_STATE_DEATH = 2,
    COCKATRICE_FAMILY_PART_STATE_DELETE = 3,
};

/* States of CockatriceFamilyAttackEffect (entity->state). */
enum {
    COCKATRICE_FAMILY_ATTACK_EFFECT_STATE_INIT = 0,
    COCKATRICE_FAMILY_ATTACK_EFFECT_STATE_GROW = 1,
    COCKATRICE_FAMILY_ATTACK_EFFECT_STATE_DELETE = 2,
};

/* entity->subState of CockatriceFamily_UpdatePatrol */
enum {
    COCKATRICE_FAMILY_PATROL_START = 0,
    COCKATRICE_FAMILY_PATROL_WALK = 1,
};

/* entity->subState of CockatriceFamily_UpdateAttack */
enum {
    COCKATRICE_FAMILY_ATTACK_START = 0,
    COCKATRICE_FAMILY_ATTACK_WALK = 1,
    COCKATRICE_FAMILY_ATTACK_SPAWN = 2,
    COCKATRICE_FAMILY_ATTACK_WAIT = 3,
};

/* entity->subState of CockatriceFamily_UpdateDeath */
enum {
    COCKATRICE_FAMILY_DEATH_START = 0,
    COCKATRICE_FAMILY_DEATH_BURN = 1,
    COCKATRICE_FAMILY_DEATH_DONE = 2,
};

/* States of Death (entity->state). */
enum {
    DEATH_STATE_DASH_ATTACK = 4,
    DEATH_STATE_DEATH = 7,
};

/**
 * @brief BB2D4 | Hover (KILLER_MANTLE_STATE_HOVER): sprite 1, then sprite 2 with a random
 * speed factor speed (0x100..0x1FF). Sways back and forth (sine of the
 * timer swayFrame, direction stage); when an input of Player_GetFocusedActionFlags (mask
 * 0x360) comes while the target is within 80 pixels in front, it dodges
 * (timer 0x30, timer). After 48 frames it attacks (KILLER_MANTLE_STATE_JUMP_ATTACK) when the
 * target is within 0xA0 x 0x46, otherwise turns and picks a new speed
 * (faster towards the target and after a dodge).
 */
static inline u32 InRange(struct EwramData_EntityData *e) { if (Target_IsNearEntity(e, 0xA0, 0x46)) return 1; return 0; }

/* States of KillerMantle (entity->state), named after the update function the dispatcher calls. */
enum {
    KILLER_MANTLE_STATE_WAIT_FOR_TARGET = 0,
    KILLER_MANTLE_STATE_HOVER = 1,
    KILLER_MANTLE_STATE_JUMP_ATTACK = 2,
    KILLER_MANTLE_STATE_DEATH = 3,
    KILLER_MANTLE_STATE_ANIM_ONLY = 4,
};

void KillerMantle_UpdateHover(struct EwramData_EntityData *entity)
{
    s32 speed;
    u8 back;

    switch (entity->subState)
    {
        case KILLER_MANTLE_HOVER_START:
            Anim_StartIndexed(entity, 1, 0, 0);
            {
                entity->subState = KILLER_MANTLE_HOVER_RISE;
                entity->velY.whole = 0;
                entity->accelY.whole = 0;
                entity->stage = 0;
                entity->ext.killerMantle.swayFrame = 0;
                entity->subState = KILLER_MANTLE_HOVER_RISE;
            }
        case KILLER_MANTLE_HOVER_RISE:
            if (!(entity->animFlags & ANIM_FLAG_FINISHED))
                break;
            Anim_StartIndexed(entity, 2, 0, 0);
            entity->subState = KILLER_MANTLE_HOVER_SWAY;
            entity->ext.killerMantle.speed = RandomNumberGenerator() % 256 + 0x100;
            break;
        case KILLER_MANTLE_HOVER_SWAY:
            entity->ext.killerMantle.swayFrame++;
            entity->accelY.whole = Sin(entity->ext.killerMantle.swayFrame << 11) / 48;
            speed = entity->ext.killerMantle.speed * (Sin(entity->ext.killerMantle.swayFrame * 3 << 8) / 256);
            if (entity->stage)
                speed = -speed;
            entity->timer = 0;
            if ((Player_GetFocusedActionFlags() & (PLAYER_ACTION_ANY_ATTACK | PLAYER_ACTION_BLUE_SOUL))
                && ABS((s16)Target_GetPixelX(entity) - (s16)entity->posX.part16.integer) <= 79)
            {
                back = entity->stage;
                if (entity->flipX)
                    back ^= 1;
                if (((!back && (s8)Entity_GetTargetDirection(entity) == -1) || (back && (s8)Entity_GetTargetDirection(entity) == 1))
                    && ((!Target_GetFlipX(entity) && (s8)Entity_GetTargetDirection(entity) == -1)
                        || (Target_GetFlipX(entity) && (s8)Entity_GetTargetDirection(entity) == 1)))
                {
                    entity->ext.killerMantle.swayFrame = 0x30;
                    entity->timer = 1;
                }
            }
            Entity_Walk(entity, speed, sKillerMantleWalkProfile, 0);
            if (entity->ext.killerMantle.swayFrame <= 47)
                break;
            if (InRange(entity) && entity->timer == 0)
            {
                entity->state = KILLER_MANTLE_STATE_JUMP_ATTACK;
                entity->stage = 0;
                entity->subState = 0;
                break;
            }
            entity->stage ^= 1;
            if (entity->stage == 0)
                Anim_StartIndexed(entity, 2, 0, 0);
            else
                Anim_StartIndexed(entity, 7, 0, 0);
            back = entity->stage;
            if (entity->flipX)
                back ^= 1;
            entity->ext.killerMantle.speed = RandomNumberGenerator() % 256 + 0x100;
            if ((!back && (s8)Entity_GetTargetDirection(entity) == -1) || (back && (s8)Entity_GetTargetDirection(entity) == 1))
                entity->ext.killerMantle.speed += 0x100 + RandomNumberGenerator() % 64;
            if (entity->timer)
                entity->ext.killerMantle.speed += 0x100;
            entity->ext.killerMantle.swayFrame = 0;
            break;
    }
}

/**
 * @brief BB518 | Jump attack (KILLER_MANTLE_STATE_JUMP_ATTACK): crouch (sprite 3, KILLER_MANTLE_FLAG_JUMP_ATTACK) until
 * the animation ends, then jump (sprite 4, velY about -0x1A000, gravity 0x1000,
 * forward speed 0x48000..0x49F00, box slot bit 1 off, song 0x89)
 * slowing by 0x2000 per frame; on landing spawn
 * KillerMantleLandingEffect_Update, box slot bit 1 on, sprite 5 and slow down
 * by 0x1000 per frame until the animation ends, then state KILLER_MANTLE_STATE_HOVER.
 */
void KillerMantle_UpdateJumpAttack(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *child;

    switch (entity->subState)
    {
        case KILLER_MANTLE_JUMP_START:
            Entity_FaceTarget(entity);
            Anim_StartIndexed(entity, 3, 0, 0);
            entity->ext.killerMantle.flags |= KILLER_MANTLE_FLAG_JUMP_ATTACK;
            entity->subState = KILLER_MANTLE_JUMP_CROUCH;
        case KILLER_MANTLE_JUMP_CROUCH:
            if (!(entity->animFlags & ANIM_FLAG_FINISHED))
                break;
            entity->subState = KILLER_MANTLE_JUMP_JUMP;
            Anim_StartIndexed(entity, 4, 0, 0);
            entity->velY.whole = RandomSigned(0x2000) - 0x1A000;
            entity->accelY.whole = 0x1000;
            entity->ext.killerMantle.speed = (RandomNumberGenerator() % 32 << 8) + 0x48000;
            entity->hit.flags &= ~HIT_NO_ATTACK;
            PlaySong(SE_THROW);
            break;
        case KILLER_MANTLE_JUMP_JUMP:
            if (entity->ext.killerMantle.speed > 0)
                entity->ext.killerMantle.speed -= 0x2000;
            Entity_Walk(entity, entity->ext.killerMantle.speed, sKillerMantleWalkProfile, 0);
            if (!(entity->animFlags & ANIM_FLAG_FINISHED))
                break;
            child = Entity_CreateObject(KillerMantleLandingEffect_Update);
            if (child != NULL)
            {
                child->scrollWithBg = 1;
                ENTITY_OWNER(child) = entity;
            }
            entity->hit.flags |= HIT_NO_ATTACK;
            entity->ext.killerMantle.flags &= ~KILLER_MANTLE_FLAG_JUMP_ATTACK;
            entity->subState = KILLER_MANTLE_JUMP_LAND;
            Anim_StartIndexed(entity, 5, 0, 0);
            break;
        case KILLER_MANTLE_JUMP_LAND:
            if (entity->ext.killerMantle.speed > 0)
                entity->ext.killerMantle.speed -= 0x1000;
            Entity_Walk(entity, entity->ext.killerMantle.speed, sKillerMantleWalkProfile, 0);
            if (entity->animFlags & ANIM_FLAG_FINISHED)
            {
                entity->state = KILLER_MANTLE_STATE_HOVER;
                entity->stage = 0;
                entity->subState = 0;
            }
            break;
    }
}

/**
 * @brief BB664 | Death burst: sprite 6 and song 0x6D, then every fourth
 * frame a fragment (Effect_SpawnShared, layer 0x14, mirrored vertically) flying
 * in a random direction and slowing down by 1/24 of its speed. Returns 1
 * once the animation ended.
 */
s32 KillerMantle_UpdateDeath(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *effect;
    s16 angle;
    s32 timer;

    switch (entity->subState)
    {
        case KILLER_MANTLE_DEATH_START:
            Anim_StartIndexed(entity, 6, 0, 0);
            entity->subState = KILLER_MANTLE_DEATH_BURST;
            PlaySong(0x6D);
        case KILLER_MANTLE_DEATH_BURST:
            timer = entity->timer + 1;
            entity->timer = timer;
            if (!(timer & 3))
            {
                effect = Effect_SpawnShared(entity->posX.whole, entity->posY.whole, 22, 8);
                if (effect != NULL)
                {
                    angle = RandomNumberGenerator();
                    effect->flipY = 1;
                    effect->velX.whole = Cos(angle);
                    effect->velY.whole = Sin(angle);
                    effect->accelX.whole = effect->velX.whole / 24;
                    effect->accelY.whole = effect->velY.whole / 24;
                    effect->spriteLayer = 0x14;
                }
            }
            if (entity->animFlags & ANIM_FLAG_FINISHED)
                return 1;
            break;
    }
    return 0;
}

/**
 * @brief BB70C | Create: load the graphics (delete the enemy when that fails),
 * hit boxes, layer 0x13, sprite 0; state KILLER_MANTLE_STATE_ANIM_ONLY when bestiaryPreview is set,
 * otherwise box callbacks (Enemy_OnContactMask1 / KillerMantle_OnHit), boxes,
 * its part KillerMantlePart_Update and KILLER_MANTLE_STATE_WAIT_FOR_TARGET.
 */
void EnemyKillerMantleCreate(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *child;

    if (!Entity_LoadGraphics(entity, sKillerMantleGfx, sKillerMantlePalette, 0, sKillerMantleSpriteSheet))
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
        entity->state = KILLER_MANTLE_STATE_ANIM_ONLY;
        return;
    }
    Hit_EnableContact(entity, 8, Enemy_OnContactMask1, KillerMantle_OnHit);
    HitBox_SetBodyRaw(entity, HITBOX(-8, -8, 16, 16));
    HitBox_SetAttackRaw(entity, HITBOX(-20, -10, 20, 20));
    entity->hit.flags |= HIT_NO_ATTACK;
    child = Entity_CreateObject(KillerMantlePart_Update);
    if (child != NULL)
    {
        child->scrollWithBg = 1;
        ENTITY_OWNER(child) = entity;
    }
    entity->scrollWithBg = 1;
    entity->state = KILLER_MANTLE_STATE_WAIT_FOR_TARGET;
}

/**
 * @brief Apply enemy damage; on defeat drop rewards, restore the palette and
 * enter death KILLER_MANTLE_STATE_DEATH with the substate counters reset. Same as
 * SkullMillioneFamily_OnHit.
 */
void KillerMantle_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit)
{
    if (Enemy_TakeDamage(entity, attacker, hit))
    {
        Enemy_DropRewards(entity);
        entity->palette = entity->basePalette;
        entity->state = KILLER_MANTLE_STATE_DEATH;
        entity->stage = 0;
        entity->subState = 0;
    }
}

/**
 * @brief BB824 | Cockatrice/Basilisk update: unless Enemy_PreUpdate handles the
 * frame, KILLER_MANTLE_STATE_WAIT_FOR_TARGET waits for the target within 0xDC x 0xA0 (then state KILLER_MANTLE_STATE_HOVER), states
 * 1/2 run KillerMantle_UpdateHover / KillerMantle_UpdateJumpAttack, KILLER_MANTLE_STATE_DEATH
 * deletes the enemy when KillerMantle_UpdateDeath says so, state KILLER_MANTLE_STATE_ANIM_ONLY only
 * animates; then Enemy_CheckHitPlayer and animate.
 */
void EnemyKillerMantleUpdate(struct EwramData_EntityData *entity)
{
    if (Enemy_PreUpdate(entity))
        return;
    switch (entity->state)
    {
        case KILLER_MANTLE_STATE_WAIT_FOR_TARGET:
            if (Target_IsNearEntity(entity, 0xDC, 0xA0))
            {
                entity->state = KILLER_MANTLE_STATE_HOVER;
                entity->stage = 0;
                entity->subState = 0;
            }
            break;
        case KILLER_MANTLE_STATE_HOVER:
            KillerMantle_UpdateHover(entity);
            break;
        case KILLER_MANTLE_STATE_JUMP_ATTACK:
            KillerMantle_UpdateJumpAttack(entity);
            break;
        case KILLER_MANTLE_STATE_DEATH:
            if (KillerMantle_UpdateDeath(entity))
            {
                EntityDelete(entity);
                return;
            }
            break;
        case KILLER_MANTLE_STATE_ANIM_ONLY:
            Anim_Update(entity);
            return;
    }
    Enemy_CheckHitPlayer(entity);
    Anim_Update(entity);
}

/**
 * @brief Place the shared Cockatrice/Basilisk part at owner sprite point 4
 * plus a facing-dependent horizontal offset.
 */
void CockatriceFamilyPart_FollowOwner(struct EwramData_EntityData *entity, struct EwramData_EntityData *owner)
{
    struct { s16 x; s16 y; } point;
    s16 offset = sCockatricePartOffsets[0];

    entity->flipX = owner->flipX;
    if (entity->flipX)
        offset = -offset;
    Sprite_GetPartCornerOffset(owner, 4, &point.x);
    entity->posX.part16.integer = offset + (owner->posX.part16.integer + point.x);
    entity->posY.part16.integer = point.y + owner->posY.part16.integer;
}

/**
 * @brief Load an affine part and follow the owner with angle and scale
 * wobble; increase amplitude while it attacks. Free the affine slot
 * after the owner termination flag. Exact visual identity is unresolved.
 */
void CockatriceFamilyPart_Update(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *parent = ENTITY_OWNER(entity);
    u16 slot;

    switch (entity->state)
    {
        case COCKATRICE_FAMILY_PART_STATE_INIT:
            if (!Entity_LoadGraphics(entity, sCockatriceFamilyGfx, sCockatriceFamilyPalette, parent->ext.cockatrice.paletteSlot, sCockatriceFamilySpriteSheet))
            {
                EntityDelete(entity);
                return;
            }
            slot = ObjAffine_Alloc(1);
            if ((s16)slot < 0)
            {
                EntityDelete(entity);
                return;
            }
            entity->affineIndex = slot;
            entity->affine = 1;
            entity->animFrame = 2;
            entity->spriteLayer = parent->spriteLayer;
            entity->ext.cockatricePart.scaleX = 0x10000;
            entity->ext.cockatricePart.amplitude = 8;
            entity->state = COCKATRICE_FAMILY_PART_STATE_FOLLOW;
        case COCKATRICE_FAMILY_PART_STATE_FOLLOW:
            CockatriceFamilyPart_FollowOwner(entity, parent);
            if (parent->state == COCKATRICE_FAMILY_STATE_DEATH)
                entity->state = COCKATRICE_FAMILY_PART_STATE_DEATH;
            if (gEwramData->gameState.timeStopTimer == 0)
                entity->ext.cockatricePart.phase -= 0x2B0;
            break;
        case COCKATRICE_FAMILY_PART_STATE_DEATH:
            CockatriceFamilyPart_FollowOwner(entity, parent);
            entity->ext.cockatricePart.phase -= 0x17B0;
            entity->ext.cockatricePart.amplitude = 16;
            break;
        case COCKATRICE_FAMILY_PART_STATE_DELETE:
            ObjAffine_Free(entity->affineIndex);
            EntityDelete(entity);
            return;
    }
    if (!entity->flipX)
        entity->ext.cockatricePart.angle = Sin(entity->ext.cockatricePart.phase)
                                              * entity->ext.cockatricePart.amplitude / 256;
    else
        entity->ext.cockatricePart.angle = Sin(entity->ext.cockatricePart.phase)
                                              * -entity->ext.cockatricePart.amplitude / 256;
    entity->ext.cockatricePart.scaleX = (Sin(entity->ext.cockatricePart.phase + ANGLE_45) << 13 >> 16) + 0xE000;
    entity->palette = parent->palette;
    if (parent->ext.cockatrice.deathFlags & 1)
        entity->state = COCKATRICE_FAMILY_PART_STATE_DELETE;
    ObjAffine_Set(entity->ext.cockatricePart.angle, entity->ext.cockatricePart.scaleX, 0x10000, entity->flipX, 0,
                 entity->affineIndex);
}

/**
 * @brief Create the shared affine attack effect, play its tracked sound,
 * rotate and scale it for 32 updates and check player contact at update 16.
 * Stop the sound and free the affine slot on removal.
 */
void CockatriceFamilyAttack_Update(struct EwramData_EntityData *entity)
{
    struct HitResult result;
    struct EwramData_EntityData *parent = ENTITY_OWNER(entity);
    u16 slot;
    s32 scale;
    s32 growth;

    switch (entity->state)
    {
        case COCKATRICE_FAMILY_ATTACK_EFFECT_STATE_INIT:
            if (!Entity_LoadGraphics(entity, sCockatriceFamilyGfx, sCockatriceFamilyPalette, parent->ext.cockatrice.paletteSlot, sCockatriceFamilySpriteSheet))
            {
                EntityDelete(entity);
                return;
            }
            entity->animFrame = 1;
            entity->spriteLayer = parent->spriteLayer + 1;
            entity->drawFunc = CockatriceFamilyAttack_Draw;
            slot = ObjAffine_Alloc(1);
            if ((s16)slot < 0)
            {
                EntityDelete(entity);
                return;
            }
            entity->affineIndex = slot;
            entity->affine = 1;
            entity->ext.cockatriceBeam.length = 0x1000000;
            Entity_PlaceRelativeToCopy(entity, parent, -24, -33);
            entity->ext.cockatriceBeam.angle = 0x6C00;
            if (entity->flipX)
                entity->ext.cockatriceBeam.angle = ANGLE_180 - entity->ext.cockatriceBeam.angle;
            Hit_Enable(entity, 8, CockatriceFamilyAttack_DamagePlayerOnContact, 0);
            HitBox_SetAttackRaw(entity, HITBOX(-68, 12, 68, 16));
            entity->hit.flags |= HIT_NO_DAMAGE;
            entity->objMode = 1;
            entity->state = COCKATRICE_FAMILY_ATTACK_EFFECT_STATE_GROW;
            Sound_PlayTracked(0x65);
        case COCKATRICE_FAMILY_ATTACK_EFFECT_STATE_GROW:
            entity->ext.cockatriceBeam.frame++;
            entity->ext.cockatriceBeam.scaleY = Sin(entity->ext.cockatriceBeam.frame << 10);
            if (entity->ext.cockatriceBeam.frame <= 15)
                entity->posY.whole -= 0x2000;
            if (!entity->flipX)
                entity->ext.cockatriceBeam.angle += 8;
            else
                entity->ext.cockatriceBeam.angle -= 8;
            if (entity->ext.cockatriceBeam.frame == 16)
                Hit_CheckWithPlayer(&result, entity);
            if (entity->ext.cockatriceBeam.frame <= 31)
                break;
        case COCKATRICE_FAMILY_ATTACK_EFFECT_STATE_DELETE:
            Sound_StopTracked(0x65);
            ObjAffine_Free(entity->affineIndex);
            EntityDelete(entity);
            return;
    }
    growth = entity->ext.cockatriceBeam.length;
    if (growth > 0x1000000)
        growth = 0x1000000;
    growth /= 16;
    scale = growth / 16;
    entity->ext.cockatriceBeam.stepX = Cos(entity->ext.cockatriceBeam.angle) << 4;
    COCKATRICE_BEAM_STEP_Y(entity) = Sin(entity->ext.cockatriceBeam.angle) << 4;
    entity->ext.cockatriceBeam.stepX = entity->ext.cockatriceBeam.stepX / 0x10000 * scale;
    COCKATRICE_BEAM_STEP_Y(entity) = COCKATRICE_BEAM_STEP_Y(entity) / 0x10000 * scale;
    ObjAffine_Set(entity->ext.cockatriceBeam.angle, 0x10000, entity->ext.cockatriceBeam.scaleY, 0, 0, entity->affineIndex);
}

static inline s32 FrameOffset(s32 frame)
{
    return (frame << 14) + 0x1000;
}

/**
 * @brief Patrol state (0): walk at animation-dependent speed, turn at walls
 * or after animation cycles, and activate attack COCKATRICE_FAMILY_STATE_ATTACK near the target
 * or after damage.
 */
void CockatriceFamily_UpdatePatrol(struct EwramData_EntityData *entity)
{
    switch (entity->subState)
    {
    case COCKATRICE_FAMILY_PATROL_START:
        entity->subState = COCKATRICE_FAMILY_PATROL_WALK;
    case COCKATRICE_FAMILY_PATROL_WALK:
    {
        u8 frame = (entity->animStep + 1) % 8;
        s32 offset = FrameOffset(frame);
        if (frame > 4) offset = 0;
        if ((Entity_Walk(entity, offset, sCockatriceFamilyWalkProfile, 20) & 0x1B) != 8)
        {
            if (entity->velX.part16.integer != 0)
                entity->flipX ^= 1;
        }
        else if (entity->animStep == 0 && entity->animTimer == 0)
        {
            if (entity->stage++ > 2)
            {
                entity->flipX ^= 1;
                entity->stage = 0;
            }
        }
        if (Target_IsNearEntity(entity, 240, 100) || Enemy_IsDamaged(entity))
        {
            entity->state = COCKATRICE_FAMILY_STATE_ATTACK;
            entity->stage = 0;
            entity->subState = 0;
        }
        break;
    }
    }
}

/* Walk speed for the animation step (0-7). */
static inline s32 CockatriceFamily_GetWalkSpeed(u8 frame)
{
    return frame * 0x4000 + 0x1000;
}

/**
 * @brief Attack state (1): walk and face the target, start animation 1 when the
 * direction, distance and player flag tests allow it, then spawn the attack
 * effect at animation step 10. Recover for 32 updates.
 *
 * This unit omits -f2003-patch to preserve the signed -1 test.
 */
void CockatriceFamily_UpdateAttack(struct EwramData_EntityData *entity)
{
    u8 frame;
    s32 speed;
    s32 attack;
    struct EwramData_EntityData *child;

    switch (entity->subState)
    {
        case COCKATRICE_FAMILY_ATTACK_START:
            entity->subState = COCKATRICE_FAMILY_ATTACK_WALK;
        case COCKATRICE_FAMILY_ATTACK_WALK:
            frame = (entity->animStep + 1) % 8;
            speed = CockatriceFamily_GetWalkSpeed(frame);
            if (frame > 4)
                speed = 0;
            Entity_Walk(entity, speed, sCockatriceFamilyWalkProfile, 20);
            // animStep and animTimer read together
            if (entity->animStep == 0 && entity->animTimer == 0)
            {
                attack = Entity_IsTargetInFrontWithin(entity, 119);
                if (attack && !(gEwramData->playerStatus.statusEffects & STATUS_EFFECT_PETRIFY))
                {
                    entity->subState = COCKATRICE_FAMILY_ATTACK_SPAWN;
                    Anim_StartIndexed(entity, 1, 0, 0);
                }
                Entity_FaceTarget(entity);
            }
            break;
        case COCKATRICE_FAMILY_ATTACK_SPAWN:
            if (entity->animStep == 10 && entity->animTimer == 0 && (child = Entity_CreateObject(CockatriceFamilyAttack_Update)) != NULL)
            {
                ENTITY_OWNER(child) = entity;
                child->scrollWithBg = 1;
                child->attack = entity->attack - (entity->attack >> 3);
            }
            if (entity->animFlags & ANIM_FLAG_FINISHED)
            {
                entity->timer = 0x20;
                entity->subState = COCKATRICE_FAMILY_ATTACK_WAIT;
            }
            break;
        case COCKATRICE_FAMILY_ATTACK_WAIT:
        {
            u8 raw = entity->timer;
            s8 timer = raw;
            if (timer != 0)
            {
                entity->timer = raw - 1;
                break;
            }
            entity->state = timer;
            entity->stage = timer;
            entity->subState = timer;
            Anim_StartIndexed(entity, 0, 0, 1);
            break;
        }
    }
}

/**
 * @brief Death state (2): stop tracked sound 0x65, animate with sparks and
 * palette flashes, then set the attached part termination flag. Return nonzero
 * on the following substate.
 */
s32 CockatriceFamily_UpdateDeath(struct EwramData_EntityData *entity)
{
    s32 wave;
    s32 jitter;
    struct EwramData_EntityData *spark;

    switch (entity->subState)
    {
        case COCKATRICE_FAMILY_DEATH_START:
            Sound_StopTracked(0x65);
            Anim_StartIndexed(entity, 2, 0, 1);
            entity->timer = 0x40;
            entity->subState = COCKATRICE_FAMILY_DEATH_BURN;
        case COCKATRICE_FAMILY_DEATH_BURN:
            entity->velY.whole -= Q16(0.375);
            entity->velX.whole += 0x3A00;
            if (!(entity->timer & 7))
                PlaySong(SE_ENEMY_DEATH);
            if (!(entity->timer & 1))
            {
                wave = Cos(entity->velX.whole);
                jitter = RandomSigned(0x40000);
                spark = Effect_SpawnShared(entity->posX.whole + wave * 24 + jitter, entity->posY.whole + entity->velY.whole, 1, 7);
                if (spark != NULL)
                {
                    spark->velY.whole = Q16(0.5);
                    spark->accelY.whole = -0x1000;
                }
            }
            if (Entity_GetVisibilityPattern(entity->timer))
                entity->palette = 5;
            else
                entity->palette = entity->basePalette;
            if (entity->timer != 0)
            {
                entity->timer--;
                break;
            }
            entity->subState = COCKATRICE_FAMILY_DEATH_DONE;
            entity->ext.cockatrice.deathFlags |= 1;
            break;
        case COCKATRICE_FAMILY_DEATH_DONE:
            return 1;
    }
    return 0;
}

/**
 * @brief Create Cockatrice (palette 0) or Basilisk (palette 1), including
 * the shared affine part. Bestiary preview uses COCKATRICE_FAMILY_STATE_PREVIEW; gameplay sets
 * hit callbacks and snaps to the ground. Delete on graphics failure.
 */
void CockatriceFamily_Create(struct EwramData_EntityData *entity, s32 paletteSlot)
{
    struct EwramData_EntityData *part;

    if (!Entity_LoadGraphics(entity, sCockatriceFamilyGfx, sCockatriceFamilyPalette, paletteSlot, sCockatriceFamilySpriteSheet))
    {
        EntityDelete(entity);
        return;
    }
    entity->ext.cockatrice.paletteSlot = paletteSlot;
    Enemy_ResetFromTemplate(entity);
    entity->spriteLayer = 0x11;
    Anim_StartIndexed(entity, 0, 0, 1);
    Anim_Update(entity);
    part = Entity_CreateObject(CockatriceFamilyPart_Update);
    if (part != NULL)
    {
        ENTITY_OWNER(part) = entity;
        part->scrollWithBg = 1;
    }
    if (gEwramData->gameState.bestiaryPreview)
    {
        entity->state = COCKATRICE_FAMILY_STATE_PREVIEW;
        return;
    }
    Hit_Enable(entity, 8, Enemy_OnContact, CockatriceFamily_OnHit);
    Entity_UpdateBoxes(entity);
    Entity_SnapToGround(entity);
    entity->posY.part16.integer++;
    entity->state = COCKATRICE_FAMILY_STATE_PATROL;
}

/**
 * @brief Apply enemy damage; on defeat drop rewards, restore the palette and
 * enter death COCKATRICE_FAMILY_STATE_DEATH with substate counters reset. Same as
 * HeadStackSegment_OnHit.
 */
void CockatriceFamily_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit)
{
    if (Enemy_TakeDamage(entity, attacker, hit))
    {
        Enemy_DropRewards(entity);
        entity->palette = entity->basePalette;
        entity->state = COCKATRICE_FAMILY_STATE_DEATH;
        entity->stage = 0;
        entity->subState = 0;
    }
}

/**
 * @brief Apply the shared attack damage at the effect position with
 * effect type 0x100 and zero effect flags.
 */
void CockatriceFamilyAttack_DamagePlayerOnContact(struct EwramData_EntityData *entity)
{
    struct PlayerContactDamage contactDamage;

    contactDamage.attributes = 0x100;
    contactDamage.unused = 0;
    contactDamage.attack = entity->attack;
    contactDamage.reaction = 0;
    contactDamage.sourceX = entity->posX.whole;
    contactDamage.sourceY = entity->posY.whole;
    Player_ApplyContactDamage(&contactDamage);
}

/**
 * @brief Draw 16 sprite copies stepped by the stored direction vector,
 * then restore both full position values.
 */
void CockatriceFamilyAttack_Draw(struct EwramData_EntityData *entity)
{
    s32 x = entity->posX.whole;
    s32 y = entity->posY.whole;
    s32 i;

    for (i = 16; i != 0; i--)
    {
        Sprite_Draw(entity);
        entity->posX.whole += entity->ext.cockatriceBeam.stepX;
        entity->posY.whole += COCKATRICE_BEAM_STEP_Y(entity);
    }
    entity->posX.whole = x;
    entity->posY.whole = y;
}

/**
 * @brief BC158 | Cockatrice create: Cockatrice/Basilisk with palette row 0.
 */
void EnemyCockatriceCreate(struct EwramData_EntityData *entity)
{
    CockatriceFamily_Create(entity, 0);
}

/**
 * @brief BC164 | Cockatrice update. Outside COCKATRICE_FAMILY_STATE_DEATH: stop when outside the
 * screen and only run Hit_CheckWithPlayer while Enemy_IsStunned says so.
 * States: 0 CockatriceFamily_UpdatePatrol, 1 CockatriceFamily_UpdateAttack, 2
 * CockatriceFamily_UpdateDeath (delete when nonzero), 3 only animate; then
 * Hit_CheckWithPlayer (not in COCKATRICE_FAMILY_STATE_DEATH) and animate.
 */
void EnemyCockatriceUpdate(struct EwramData_EntityData *entity)
{
    struct HitResult result;

    Entity_HideAboveY(entity, -0x20);
    if (entity->state != COCKATRICE_FAMILY_STATE_DEATH)
    {
        if (EntityIsOutsideScreen(entity, 6))
            return;
        if (Enemy_IsStunned(entity))
        {
            Hit_CheckWithPlayer(&result, entity);
            return;
        }
    }
    switch (entity->state)
    {
        case COCKATRICE_FAMILY_STATE_PATROL:
            CockatriceFamily_UpdatePatrol(entity);
            break;
        case COCKATRICE_FAMILY_STATE_ATTACK:
            CockatriceFamily_UpdateAttack(entity);
            break;
        case COCKATRICE_FAMILY_STATE_DEATH:
            if (CockatriceFamily_UpdateDeath(entity))
            {
                EntityDelete(entity);
                return;
            }
            break;
        case COCKATRICE_FAMILY_STATE_PREVIEW:
            Anim_Update(entity);
            return;
    }
    if (entity->state != COCKATRICE_FAMILY_STATE_DEATH)
        Hit_CheckWithPlayer(&result, entity);
    Anim_Update(entity);
}

/**
 * @brief BC1F8 | Basilisk create: CockatriceFamily_Create(entity, 1).
 */
void EnemyBasiliskCreate(struct EwramData_EntityData *entity)
{
    CockatriceFamily_Create(entity, 1);
}

/**
 * @brief BC204 | Same as EnemyCockatriceUpdate.
 */
void EnemyBasiliskUpdate(struct EwramData_EntityData *entity)
{
    struct HitResult result;

    Entity_HideAboveY(entity, -0x20);
    if (entity->state != COCKATRICE_FAMILY_STATE_DEATH)
    {
        if (EntityIsOutsideScreen(entity, 6))
            return;
        if (Enemy_IsStunned(entity))
        {
            Hit_CheckWithPlayer(&result, entity);
            return;
        }
    }
    switch (entity->state)
    {
        case COCKATRICE_FAMILY_STATE_PATROL:
            CockatriceFamily_UpdatePatrol(entity);
            break;
        case COCKATRICE_FAMILY_STATE_ATTACK:
            CockatriceFamily_UpdateAttack(entity);
            break;
        case COCKATRICE_FAMILY_STATE_DEATH:
            if (CockatriceFamily_UpdateDeath(entity))
            {
                EntityDelete(entity);
                return;
            }
            break;
        case COCKATRICE_FAMILY_STATE_PREVIEW:
            Anim_Update(entity);
            return;
    }
    if (entity->state != COCKATRICE_FAMILY_STATE_DEATH)
        Hit_CheckWithPlayer(&result, entity);
    Anim_Update(entity);
}

/* Death boss overlay part (DeathOverlay_Update): follows its owner, hidden
 * while the owner is in DEATH_STATE_DASH_ATTACK or has DEATH_FLAG_HIDE_OVERLAY; deleted when the owner reaches
 * DEATH_STATE_DEATH. */

void DeathOverlay_Update(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *owner = &gEwramData->entityData[(u8)entity->ext.deathHelper.ownerIndex];

    if (owner->state == DEATH_STATE_DEATH)
    {
        EntityDelete(entity);
        return;
    }
    switch (entity->state)
    {
    case OBJ_STATE_INIT:
        if (!Entity_LoadGraphics(entity, sDeathGfx, sDeathPalette, 0, sDeathSpriteSheet))
        {
            EntityDelete(entity);
            return;
        }
        entity->spriteLayer = owner->spriteLayer + 1;
        Anim_StartIndexed(entity, 0, 2, 1);
        entity->scrollWithBg = 1;
        entity->state = OBJ_STATE_ACTIVE;
    case OBJ_STATE_ACTIVE:
        if (owner->state == DEATH_STATE_DASH_ATTACK || (owner->ext.death.flags & DEATH_FLAG_HIDE_OVERLAY))
            entity->hidden = 1;
        else
            entity->hidden = 0;
        entity->posX.whole = owner->posX.whole;
        entity->posY.whole = owner->posY.whole;
        break;
    }
    entity->objMode = owner->objMode;
    { u8 flags = owner->palette; entity->palette = flags; }
    Anim_Update(entity);
}

/* Wall-crawling wheel: rolls around a block shedding debris, then homes in on its target while spinning. */

#define SPIN entity->ext.deathWeapon.angle
#define SPIN_SPEED entity->ext.deathWeapon.spin
#define SPEED entity->ext.deathWeapon.speed

static inline void Debris(struct EwramData_EntityData *entity, s16 dx, s16 dy, s32 vy, s32 vx)
{
    struct EwramData_EntityData *p;

    if (!(entity->timer & 1))
    {
        p = Effect_CreateSharedFrame(entity->posX.whole + (dx << 16), entity->posY.whole + (dy << 16), (RandomNumberGenerator() & 1) + 0x40, 6);
        if (p != NULL)
        {
            p->velY.whole = RandomSigned(0x8000) + vy;
            p->accelY.whole = Q16(0.125);
            p->velX.whole = RandomSigned(0x20000) + vx;
        }
    }
}

/**
 * @brief Move the weapon around the room collision surfaces with debris,
 * then home toward the supplied owner and decelerate its rotation.
 * Return nonzero when the existing rotation-angle completion test passes.
 */
s32 DeathWeapon_UpdateWallTraversal(struct EwramData_EntityData *entity, struct EwramData_EntityData *target)
{
    u16 x = ScreenToRoomX(&entity->posX.part16.integer);
    u16 y = ScreenToRoomY(&entity->posY.part16.integer);

    switch (entity->stage)
    {
    case 0:
        SPEED = 0;
        SPIN_SPEED = 0;
        entity->stage = 1;
        entity->velY.whole = -Q16(1.5);
        entity->velX.whole = 0;
        entity->accelX.whole = 0;
        break;
    case 1:
        {
        s16 c = Collision_GetPushDown((s16)x, (s16)y - 0x18);
        if (c != 0)
        {
            Sound_PlayTracked(0x105);
            entity->posY.part16.integer = c + entity->posY.part16.integer;
            entity->velY.whole = 0;
            entity->stage = 2;
        }
        }
        break;
    case 2:
        Debris(entity, 0, -0x18, -0x8000, 0);
        entity->velX.whole = SPEED;
        {
        s32 c = Collision_GetPushLeft((s16)x + 0x18, (s16)y);
        if (c != 0)
        {
            {
                u32 t = (u16)entity->posX.part16.integer;
                entity->posX.part16.integer = c + t;
            }
            entity->velX.whole = 0;
            entity->stage = 3;
        }
        }
        break;
    case 3:
        Debris(entity, 0x18, 0, -0x8000, -0x20000);
        entity->velY.whole = SPEED;
        {
            s16 sx = x;
            s16 sy = y;
            s32 c2, c = Collision_GetPushLeft(sx + 8, sy + 0x28);
            if (c != 0)
                {
                    u32 t = (u16)entity->posX.part16.integer;
                    entity->posX.part16.integer = c + t;
                }
            c2 = Collision_GetPushUp(sx, sy + 0x18);
            if (c2 != 0)
            {
                {
                    u32 t = (u16)entity->posY.part16.integer;
                    entity->posY.part16.integer = c2 + t;
                }
                entity->velY.whole = 0;
                entity->stage = 4;
            }
        }
        break;
    case 4:
        Debris(entity, 0, 0x18, -0x28000, 0);
        entity->velX.whole = -SPEED;
        {
        s32 c = Collision_GetPushRight((s16)x - 0x20, (s16)y);
        if (c != 0)
        {
            {
                u32 t = (u16)entity->posX.part16.integer;
                entity->posX.part16.integer = c + t;
            }
            entity->velX.whole = 0;
            entity->stage = 5;
        }
        }
        break;
    case 5:
        Debris(entity, -0x18, 0, -0x8000, 0x20000);
        entity->velY.whole = -SPEED;
        {
        s16 c = Collision_GetPushUp((s16)x, (s16)y - 0x20);
        if (c != 0)
        {
            Sound_StopTracked(0x105);
            entity->posY.part16.integer = c + entity->posY.part16.integer;
            entity->stage = 6;
            SPIN_SPEED = 0xF877;
        }
        }
        break;
    case 6:
    {
        s32 tx, ty, ex, ey;
        u32 dist;
        s32 speed;

        SPIN += SPIN_SPEED;
        if (!(entity->timer & 0xF))
            PlaySong(0x135);
        tx = target->posX.whole;
        ty = target->posY.whole - 0x260000;
        ex = entity->posX.whole;
        ey = entity->posY.whole;
        dist = Sqrt(((ex - tx) >> 16) * ((ex - tx) >> 16) + ((ey - ty) >> 16) * ((ey - ty) >> 16)) << 16;
        Entity_AccelerateAlongAngle(entity,
                     ArcTan2(Q16_TO_INT(tx) - (s16)entity->posX.part16.integer,
                             Q16_TO_INT(ty) - (s16)entity->posY.part16.integer),
                     speed = dist >> 4, 0, 0, 0);
        entity->velX.whole = entity->posX.whole - ex;
        entity->velY.whole = entity->posY.whole - ey;
        if (speed <= 0x7FFF)
            entity->stage = 7;
        break;
    }
    case 7:
        SPIN += SPIN_SPEED;
        if (!(entity->timer & 0x1F))
            PlaySong(0x135);
        if (SPIN_SPEED < -0x200)
        {
            SPIN_SPEED += 0x20;
            break;
        }
        if ((u16)((SPIN & 0x7FFF) - 0x3001) <= 0x7FE)
            return 1;
        break;
    }
    if (entity->stage <= 5)
    {
        EntityAccelerateAndMove(entity, 0x70000);
        SPIN += SPIN_SPEED;
    }
    if (entity->stage > 1)
    {
        entity->timer++;
        if (entity->stage <= 5 && SPEED <= 0x6FFFF)
        {
            SPEED += 0x4000;
            SPIN_SPEED = -0x100 - SPEED / 0x60;
        }
    }
    return 0;
}
