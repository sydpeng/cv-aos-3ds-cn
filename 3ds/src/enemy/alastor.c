/*
 * Alastor: body, attacks, afterimages and linked parts.
 */
#include "core.h"
#include "graphics.h"
#include "structs/ewram.h"
#include "player_core.h"
#include "sound.h"
#include "gameplay.h"
#include "enemy_common.h"
#include "entity_common.h"
#include "hitbox.h"
#include "math_anim.h"
#include "oam.h"
#include "obj_gfx.h"
#include "obj_palette.h"
#include "data/data_118B48.h"
#include "data/data_4F1444.h"
#include "entity_inline.h"
#include "damage_numbers.h"
#include "effects.h"
#include "entity_motion.h"
#include "entity_hit.h"
#include "bg_and_collision.h"
#include "constants/songs.h"
#include "constants/entity_states.h"
#include "sprite_slot.h"

s32 Alastor_CreateLinkedPart(struct EwramData_EntityData *);
void Alastor_OnHit(struct EwramData_EntityData *entity, s32 kind, u16 *hit);
void Alastor_UpdateHitBoxes(struct EwramData_EntityData *);
void Alastor_UpdateAppear(struct EwramData_EntityData *);
void Alastor_UpdateBestiaryPreview(struct EwramData_EntityData *);
void Alastor_UpdateDeath(struct EwramData_EntityData *);
void Alastor_UpdateApproach(struct EwramData_EntityData *);
void Alastor_UpdateAttackSelection(struct EwramData_EntityData *);
void Alastor_UpdateRushAttack(struct EwramData_EntityData *);
void Alastor_UpdatePatternAttack(struct EwramData_EntityData *);
void Alastor_UpdateAimedCharge(struct EwramData_EntityData *);
void Alastor_UpdateSpinningLeap(struct EwramData_EntityData *);
void Alastor_UpdateRecoil(struct EwramData_EntityData *);
s32 Alastor_IsTargetInUpperBox(struct EwramData_EntityData *, u16, u16);
void AlastorAfterimage_Update(struct EwramData_EntityData *);
s32 Alastor_IsTargetInLowerBox(struct EwramData_EntityData *, u16, u16);
void AlastorPart_Update(struct EwramData_EntityData *);

/* States of Alastor (entity->state), named after the update function the dispatcher calls. */
enum {
    ALASTOR_STATE_APPEAR = 0,
    ALASTOR_STATE_APPROACH = 1,
    ALASTOR_STATE_ATTACK_SELECTION = 2,
    ALASTOR_STATE_RUSH_ATTACK = 3,
    ALASTOR_STATE_PATTERN_ATTACK = 4,
    ALASTOR_STATE_AIMED_CHARGE = 5,
    ALASTOR_STATE_SPINNING_LEAP = 6,
    ALASTOR_STATE_RECOIL = 7,
    ALASTOR_STATE_PREVIEW = 8,
    ALASTOR_STATE_DEATH = 255,
};

/* States of AlastorPart (entity->state). */
enum {
    ALASTOR_PART_STATE_HIDDEN = 0,
    ALASTOR_PART_STATE_APPEAR = 1,
    ALASTOR_PART_STATE_PREPARE = 2,
    ALASTOR_PART_STATE_REACT = 3,
    ALASTOR_PART_STATE_BLINK_OUT = 4,
    ALASTOR_PART_STATE_LINKED_APPEAR = 5,
};

/* entity->subState of Alastor_UpdateApproach */
enum {
    ALASTOR_APPROACH_START = 0,
    ALASTOR_APPROACH_ROTATE = 1,
    ALASTOR_APPROACH_ROTATE_ONLY = 2,
    ALASTOR_APPROACH_MOVE = 3,
};

/* entity->subState of Alastor_UpdateRushAttack */
enum {
    ALASTOR_RUSH_START = 0,
    ALASTOR_RUSH_RUSH = 1,
    ALASTOR_RUSH_ROTATE = 2,
    ALASTOR_RUSH_STRIKE = 3,
    ALASTOR_RUSH_RECOVER = 255,
};

/* entity->subState of Alastor_UpdatePatternAttack */
enum {
    ALASTOR_PATTERN_START = 0,
    ALASTOR_PATTERN_NEXT_SEGMENT = 1,
    ALASTOR_PATTERN_RUN_SEGMENT = 2,
    ALASTOR_PATTERN_RECOVER = 5,
};

/* entity->subState of Alastor_UpdateAimedCharge */
enum {
    ALASTOR_CHARGE_START = 0,
    ALASTOR_CHARGE_WIND_UP = 1,
    ALASTOR_CHARGE_FLY = 2,
    ALASTOR_CHARGE_END = 3,
    ALASTOR_CHARGE_END_2 = 4,
};

/* Alastor graphics, affine transform and callbacks. */
void EnemyAlastorCreate(struct EwramData_EntityData *entity)
{
    void *palette = sAlastorPalette;
    void *sprite = sAlastorSpriteSheet;
    u8 *graphics = sAlastorGfx;
    u16 affine;
    if (!Entity_LoadGraphics(entity, graphics, palette, 0, sprite))
    {
        EntityDelete(entity);
        return;
    }
    Enemy_ResetFromTemplate(entity);
    entity->spriteLayer = 3;
    entity->animFrame = 0;
    if (gEwramData->gameState.bestiaryPreview)
    {
        entity->state = ALASTOR_STATE_PREVIEW;
        entity->stage = 0;
        entity->subState = 0;
        return;
    }
    affine = ObjAffine_Alloc(1);
    if ((s16)affine < 0)
    {
        EntityDelete(entity);
        return;
    }
    SetAffine(entity, affine);
    entity->affine = 1;
    ObjAffine_Set(0x10000, 0x10000, 0x10000, 0, 0, entity->affineIndex);
    if (!Alastor_CreateLinkedPart(entity))
        entity->deleteRequested = 1;
    Hit_Enable(entity, 8, Enemy_OnContactMask1, Alastor_OnHit);
    HitBox_SetBodyRaw(entity, HITBOX(-8, -8, 16, 16));
    Alastor_UpdateHitBoxes(entity);
    entity->ext.alastor.attackSet = 0;
    entity->ext.alastor.attackIndex = 9;
    entity->ext.alastor.hitsBeforeReact = 3;
    Alastor_UpdateAppear(entity);
}

/* Alastor behavior dispatch and collision/animation refresh. */
void EnemyAlastorUpdate(struct EwramData_EntityData *entity)
{
    struct HitResult result;
    s32 previous = entity->ext.alastor.angle;
    s32 facing = entity->flipX;
    if (entity->state == ALASTOR_STATE_PREVIEW)
    {
        Alastor_UpdateBestiaryPreview(entity);
        return;
    }
    if (entity->state == ALASTOR_STATE_DEATH)
    {
        Alastor_UpdateDeath(entity);
        return;
    }
    Player_TrackEntity(entity);
    if (Enemy_IsStunned(entity))
    {
        if (!Entity_IsTargetWithinRange(entity, 0x500000) && entity->state == ALASTOR_STATE_APPEAR)
            return;
        if (!(entity->ext.alastor.flags & ALASTOR_FLAG_DEAD) && entity->state != ALASTOR_STATE_APPEAR)
        {
            Hit_CheckWithPlayer(&result, entity);
            return;
        }
    }
    switch (entity->state)
    {
    case ALASTOR_STATE_APPEAR: Alastor_UpdateAppear(entity); break;
    case ALASTOR_STATE_APPROACH: Alastor_UpdateApproach(entity); break;
    case ALASTOR_STATE_ATTACK_SELECTION: Alastor_UpdateAttackSelection(entity); break;
    case ALASTOR_STATE_RUSH_ATTACK: Alastor_UpdateRushAttack(entity); break;
    case ALASTOR_STATE_PATTERN_ATTACK: Alastor_UpdatePatternAttack(entity); break;
    case ALASTOR_STATE_AIMED_CHARGE: Alastor_UpdateAimedCharge(entity); break;
    case ALASTOR_STATE_SPINNING_LEAP: Alastor_UpdateSpinningLeap(entity); break;
    case ALASTOR_STATE_RECOIL: Alastor_UpdateRecoil(entity); break;
    }
    if (entity->ext.alastor.angle != previous || entity->flipX != facing)
        Alastor_UpdateHitBoxes(entity);
    if (!(entity->ext.alastor.flags & ALASTOR_FLAG_DEAD))
        Hit_CheckWithPlayer(&result, entity);
}

/* Alastor appearance and blink sequence. */
static inline u8 Blink(u8 timer)
{
    return timer % 3 != 0;
}
/**
 * @brief Appearance state (0): hide the owner and linked part, wait for
 * proximity, blink them into view and hand off to approach state ALASTOR_STATE_APPROACH.
 */
void Alastor_UpdateAppear(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *part = &gEwramData->entityData[entity->ext.alastorPart.index];
    switch (entity->subState)
    {
    case 0:
        Entity_FaceTarget(entity);
        part->hidden = 1;
        part->state = ALASTOR_PART_STATE_LINKED_APPEAR;
        entity->hidden = 1;
        entity->timer = 0;
        entity->subState++;
    case 1:
        if (Entity_IsTargetWithinRange(entity, 0x500000))
        {
            part->posX.part16.integer = entity->posX.part16.integer;
            part->posY.part16.integer = entity->posY.part16.integer;
            part->posX.part16.integer = entity->posX.part16.integer + 10;
            part->posY.part16.integer = entity->posY.part16.integer + 16;
            ObjAffine_Set(0x10000, 0x10000, 0x10000, entity->flipX, 0, entity->affineIndex);
            entity->subState++;
        }
        break;
    case 2:
        entity->hidden = Blink(entity->timer);
        part->hidden = Blink(entity->timer);
        entity->objMode = 1;
        if (entity->timer++ > 40)
        {
            entity->hidden = 0;
            part->hidden = 0;
            entity->objMode = 0;
            entity->timer = 0;
            entity->subState++;
        }
        break;
    case 3:
        if (entity->timer++ > 20)
        {
            entity->timer = 0;
            entity->subState++;
        }
        break;
    case 4:
        part->hidden = Blink(entity->timer);
        if (entity->timer++ > 40)
        {
            part->hidden = 1;
            part->state = ALASTOR_PART_STATE_HIDDEN;
            part->stage = 0;
            part->subState = 0;
            entity->timer = 0;
            entity->subState++;
        }
        break;
    case 5:
        if (entity->timer++ > 20)
        {
            entity->timer = 0;
            entity->state = ALASTOR_STATE_APPROACH;
            entity->stage = 0;
            entity->subState = 0;
        }
        break;
    }
}

/* Alastor approaches a point near the player and rocks its blade.
 * for the matching notes (s8 reachedX, pinned r0
 * temporary, separate += in both branches, u32 phase). */
#define ABS(x) ((x) < 0 ? -(x) : (x))
/**
 * @brief Approach state (1): move beside and above the target while rocking the
 * angle; enter attack selection state ALASTOR_STATE_ATTACK_SELECTION on reaching both axes.
 */
void Alastor_UpdateApproach(struct EwramData_EntityData *entity)
{
    s8 reachedX;
    s32 reachedY;
    reachedX = 0;
    reachedY = 0;
    if (Entity_GetTargetDistanceX(entity) > 0)
        entity->ext.alastor.flags |= ALASTOR_FLAG_TARGET_RIGHT;
    else
        entity->ext.alastor.flags &= ~ALASTOR_FLAG_TARGET_RIGHT;
    Entity_FaceTarget(entity);
    switch (entity->subState)
    {
    case ALASTOR_APPROACH_START:
        entity->objMode = 0;
        entity->velX.whole = Q16(0.5);
        entity->velY.whole = Q16(0.5);
        if (Entity_GetTargetDistanceX(entity) > 0)
            entity->velX.whole = -entity->velX.whole;
        if (Entity_GetTargetDistanceY(entity) > 0)
            entity->velY.whole = -entity->velY.whole;
        entity->ext.alastor.phase = 0;
        entity->ext.alastor.turn = -100;
        entity->subState = ALASTOR_APPROACH_ROTATE_ONLY;
        break;
    case ALASTOR_APPROACH_ROTATE:
    case ALASTOR_APPROACH_ROTATE_ONLY:
        if (Entity_GetTargetDistanceX(entity) > 0)
        {
            if (Angle_TurnTowards(&entity->ext.alastor.angle, 0x180, 0x1000))
                entity->subState++;
        }
        else
        {
            if (Angle_TurnTowards(&entity->ext.alastor.angle, 0x180, 0xF000))
                entity->subState++;
        }
        ObjAffine_Set(entity->ext.alastor.angle, 0x10000, 0x10000, entity->flipX, 0, entity->affineIndex);
        break;
    case ALASTOR_APPROACH_MOVE:
        entity->velY.whole = Q16(0.5);
        entity->velX.whole = Q16(0.5);
        if (Entity_GetTargetDistanceX(entity) > 0)
            entity->velX.whole = -ABS(entity->velX.whole);
        if (Entity_GetTargetDistanceY(entity) + 32 > 0)
            entity->velY.whole = -ABS(entity->velY.whole);
        if (ABS(Entity_GetTargetDistanceX(entity)) > 72)
            entity->posX.whole += entity->velX.whole;
        else
            reachedX = 1;
        if (ABS(Entity_GetTargetDistanceY(entity) + 32) > 8)
            entity->posY.whole += entity->velY.whole;
        else
            reachedY = 1;
        {
            s32 both;
            do { both = reachedY & reachedX; } while (0); /* FAKEMATCH: do/while(0) only raises the register-allocation weight */
            if (both == 1)
            {
                entity->state = ALASTOR_STATE_ATTACK_SELECTION;
                entity->stage = 0;
                entity->subState = 0;
            }
        }
        if ((Entity_GetTargetDistanceX(entity) >= 0 && entity->velX.whole > 0) || (Entity_GetTargetDistanceX(entity) <= 0 && entity->velX.whole < 0))
        {
            entity->subState = ALASTOR_APPROACH_START;
            break;
        }
        entity->ext.alastor.angle = Sin((u16)entity->ext.alastor.phase) / 32;
        if (Entity_GetTargetDistanceX(entity) > 0)
            entity->ext.alastor.angle += 0x1000;
        else
            entity->ext.alastor.angle -= 0x1000;
        {
            u32 phase = (u16)entity->ext.alastor.phase;
            entity->ext.alastor.phase = phase + 0x200;
        }
        ObjAffine_Set(entity->ext.alastor.angle, 0x10000, 0x10000, entity->flipX, 0, entity->affineIndex);
        if ((s16)entity->ext.alastor.waitTimer != 0)
            entity->ext.alastor.waitTimer--;
        else
            entity->ext.alastor.waitTimer = RandomNumberGenerator() % 180 + 10;
        break;
    }
}

/* Alastor readies its blade and selects the next table-driven attack. */
#define ATTACK(e) (sAlastorAttackSets[e->ext.alastor.attackSet][e->ext.alastor.attackIndex])
/**
 * @brief Selection state (2): coordinate linked-part poses and rotate
 * toward preparatory angles, then choose ALASTOR_STATE_RUSH_ATTACK .. ALASTOR_STATE_SPINNING_LEAP from the
 * selected attack table and advance its index.
 */
void Alastor_UpdateAttackSelection(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *part = &gEwramData->entityData[entity->ext.alastorPart.index];
    s32 speed = 0x20000;
    s32 target = 0xC000;
    switch (entity->subState)
    {
    case 0:
        Entity_FaceTarget(entity);
        if (entity->ext.alastor.attackIndex == 9)
        {
            entity->ext.alastor.attackSet = RandomNumberGenerator() % 4;
            entity->ext.alastor.attackIndex = 0;
        }
        if (ATTACK(entity) == 2)
        {
            entity->state = ALASTOR_STATE_AIMED_CHARGE;
            entity->stage = 0;
            entity->subState = 0;
            entity->ext.alastor.attackIndex++;
            break;
        }
        if (!(entity->ext.alastor.flags & ALASTOR_FLAG_TARGET_RIGHT))
        {
            speed = -speed;
            target = 0x10000 - target;
        }
        entity->posX.whole += speed;
        if (Angle_TurnTowards(&entity->ext.alastor.angle, (u16)ABS(entity->ext.alastor.turn << 3), (u16)target))
        {
            part->state = ALASTOR_PART_STATE_PREPARE;
            part->stage = 0;
            part->subState = 0;
            entity->subState++;
        }
        ObjAffine_Set(entity->ext.alastor.angle, 0x10000, 0x10000, entity->flipX, 0, entity->affineIndex);
        break;
    case 1:
        if (part->state == ALASTOR_PART_STATE_HIDDEN)
            entity->subState++;
        break;
    case 2:
        target = 0xAC00;
        if (!(entity->ext.alastor.flags & ALASTOR_FLAG_TARGET_RIGHT))
            target = 0x5400;
        if (Angle_TurnTowards(&entity->ext.alastor.angle, (u16)ABS(entity->ext.alastor.turn << 4), (u16)target))
        {
            if (ATTACK(entity) == 0)
                entity->subState += 2;
            else
                entity->subState++;
        }
        ObjAffine_Set(entity->ext.alastor.angle, 0x10000, 0x10000, entity->flipX, 0, entity->affineIndex);
        break;
    case 3:
        target = 0x4000;
        if (!(entity->ext.alastor.flags & ALASTOR_FLAG_TARGET_RIGHT))
            target = 0xC000;
        if (Angle_TurnTowards(&entity->ext.alastor.angle, (u16)ABS(entity->ext.alastor.turn << 5), (u16)target))
            entity->subState++;
        ObjAffine_Set(entity->ext.alastor.angle, 0x10000, 0x10000, entity->flipX, 0, entity->affineIndex);
        break;
    case 4:
    {
        s32 state = part->state;
        if (state != ALASTOR_STATE_APPEAR)
            break;
        if (entity->ext.alastor.attackIndex == 9)
        {
            entity->ext.alastor.attackSet = RandomNumberGenerator() % 4;
            entity->ext.alastor.attackIndex = state;
        }
        switch (ATTACK(entity))
        {
        case 0:
            entity->state = ALASTOR_STATE_RUSH_ATTACK;
            entity->stage = state;
            entity->subState = state;
            break;
        case 1:
            entity->state = ALASTOR_STATE_PATTERN_ATTACK;
            entity->stage = state;
            entity->subState = state;
            break;
        case 2:
            entity->state = ALASTOR_STATE_AIMED_CHARGE;
            entity->stage = state;
            entity->subState = state;
            break;
        case 3:
            entity->state = ALASTOR_STATE_SPINNING_LEAP;
            entity->stage = state;
            entity->subState = state;
            break;
        }
        entity->ext.alastor.attackIndex++;
        break;
    }
    }
}

/**
 * @brief Compute the offset and orientation-dependent rectangle from
 * angle/facing and write it to both body and attack hit boxes.
 */
void Alastor_UpdateHitBoxes(struct EwramData_EntityData *entity)
{
    s32 angle = entity->ext.alastor.angle;
    s32 horizontal = (angle + ANGLE_90) & 0xFFFF;
    s32 vertical = (angle + ANGLE_270) & 0xFFFF;
    s32 side = vertical;
    s8 width = 48;
    s8 height = 8;
    s8 x;
    u8 y;
    u32 box;
    if (!entity->flipX)
        horizontal += 0x8000;
    if (vertical > 0xA000)
        side = vertical - 0x8000;
    if (side >= 0x2001 && side <= 0x5FFF)
    {
        width = 8;
        height = 48;
    }
    x = FixedMultiply(Cos(horizontal), 0x2A0000) >> 16;
    y = FixedMultiply(Sin(vertical), 0x2A0000) >> 16;
    if ((s8)x > 0)
        x -= width;
    box = ((u8)x | (y << 8)) + ((u8)width << 16) + ((u8)height << 24);
    HitBox_SetAttackRaw(entity, box);
    HitBox_SetBodyRaw(entity, box);
}

/* Alastor horizontal rush, braking turn, rising slash and recovery. */
/**
 * @brief Attack state (3): rush horizontally, brake and rotate; if the
 * target is in the upper test box, reverse into a rising attack with
 * afterimages, then recover to approach.
 */
void Alastor_UpdateRushAttack(struct EwramData_EntityData *entity)
{
    switch (entity->subState)
    {
    case ALASTOR_RUSH_START:
    {
        s16 distance;
        entity->velX.whole = Q16(4);
        entity->accelX.whole = -Q16(0.25);
        entity->velY.whole = Q16(0.625);
        if (!entity->flipX)
        {
            entity->velX.whole = -entity->velX.whole;
            entity->accelX.whole = -entity->accelX.whole;
        }
        entity->subState++;
        distance = ABS(Entity_GetTargetDistanceX(entity)) - (RandomNumberGenerator() % 64 + 16);
        if (distance < 0)
            distance = 0;
        entity->timer = ABS(distance / (s16)entity->velX.part16.integer);
        PlaySong(0x86);
        break;
    }
    case ALASTOR_RUSH_RUSH:
        entity->posX.whole += entity->velX.whole;
        entity->posY.whole += entity->velY.whole;
        ObjAffine_Set(entity->ext.alastor.angle, 0x10000, 0x10000, entity->flipX, 0, entity->affineIndex);
        if (--entity->timer == 0xFF)
            entity->subState++;
        break;
    case ALASTOR_RUSH_ROTATE:
    {
        if (entity->flipX)
            entity->ext.alastor.angle = (u16)entity->ext.alastor.angle - 0x150;
        else
            entity->ext.alastor.angle = 0x150 + (u16)entity->ext.alastor.angle;
        ObjAffine_Set(entity->ext.alastor.angle, 0x10000, 0x10000, entity->flipX, 0, entity->affineIndex);
        entity->posX.whole += entity->velX.whole;
        entity->velX.whole += entity->accelX.whole;
        if (entity->velX.whole == 0)
            entity->subState++;
        break;
    }
    case ALASTOR_RUSH_STRIKE:
        switch (entity->stage)
        {
        case 0:
        {
            s32 hit = Alastor_IsTargetInUpperBox(entity, 128, 256);
            if (hit)
            {
                entity->stage++;
                entity->flipX = 1 - entity->flipX;
                ObjAffine_Set(entity->ext.alastor.angle, 0x10000, 0x10000, entity->flipX, 0, entity->affineIndex);
                entity->velY.whole = -0x500;
                entity->accelY.whole = -0x5000;
                entity->timer = 40;
                Afterimage_Create(entity, 96, 10, 2);
                Afterimage_Create(entity, 96, 6, 2);
                Afterimage_Create(entity, 96, 3, 2);
            }
            else
            {
                entity->subState = ALASTOR_RUSH_RECOVER;
                entity->stage = hit;
            }
        }
        case 1:
            if (entity->flipX)
                entity->ext.alastor.angle = (u16)entity->ext.alastor.angle + 0x80;
            else
                entity->ext.alastor.angle = (u16)entity->ext.alastor.angle - 0x80;
            ObjAffine_Set(entity->ext.alastor.angle, 0x10000, 0x10000, entity->flipX, 0, entity->affineIndex);
            entity->posY.whole += entity->velY.whole;
            if (entity->timer == 15)
                PlaySong(0x86);
            if (entity->timer <= 14)
                entity->velY.whole += entity->accelY.whole;
            if (--entity->timer == 0xFF)
            {
                entity->accelY.whole = Q16(0.25);
                entity->stage++;
            }
            break;
        case 2:
            entity->posY.whole += entity->velY.whole;
            entity->velY.whole += entity->accelY.whole;
            if (entity->velY.whole > 0)
            {
                entity->subState = ALASTOR_RUSH_RECOVER;
                entity->stage = 0;
            }
            break;
        }
        break;
    case ALASTOR_RUSH_RECOVER:
        if (entity->stage == 0)
        {
            entity->timer = 40;
            entity->stage++;
        }
        else if (--entity->timer == 0xFF)
        {
            entity->timer = 0;
            entity->state = ALASTOR_STATE_APPROACH;
            entity->stage = 0;
            entity->subState = 0;
        }
        break;
    }
}

/**
 * @brief Attack state (4): execute table-defined position, rotation and
 * duration segments, stop at the sentinel and recover to approach.
 */
void Alastor_UpdatePatternAttack(struct EwramData_EntityData *entity)
{
    const s16(*segments)[4] = sAlastorAttackSegments;
    const s16 *segment = segments[entity->ext.alastorPattern.step];
    switch (entity->subState)
    {
    case ALASTOR_PATTERN_START:
        entity->ext.alastorPattern.step = 0;
        segment = segments[0];
        entity->subState++;
        PlaySong(0x86);
    case ALASTOR_PATTERN_NEXT_SEGMENT:
    {
        s32 timer;
        s32 x;
        s32 facing;
        timer = (entity->timer = segment[3]);
        x = segment[0];
        facing = (s16)(entity->ext.alastor.flags & ALASTOR_FLAG_TARGET_RIGHT);
        if (facing)
            x = -x;
        x <<= 16;
        entity->velX.whole = x / timer;
        entity->velY.whole = (segment[1] << 16) / timer;
        entity->ext.alastor.turn = segment[2] / timer;
        if (!facing)
            entity->ext.alastor.turn = -entity->ext.alastor.turn;
        entity->subState++;
    }
    case ALASTOR_PATTERN_RUN_SEGMENT:
    {
        s32 zero;
        entity->posX.whole += entity->velX.whole;
        entity->posY.whole += entity->velY.whole;
        entity->ext.alastor.angle += entity->ext.alastor.turn;
        ObjAffine_Set(entity->ext.alastor.angle, 0x10000, 0x10000, entity->flipX, (zero = 0), entity->affineIndex);
        if (--entity->timer == 0xFF)
        {
            entity->ext.alastorPattern.step++;
            if (segments[entity->ext.alastorPattern.step][0] == 0x7FFF)
                entity->subState = ALASTOR_PATTERN_RECOVER;
            else
                entity->subState = ALASTOR_PATTERN_NEXT_SEGMENT;
            entity->timer = 0;
        }
        break;
    }
    case ALASTOR_PATTERN_RECOVER:
        if (entity->timer++ > 40)
        {
            entity->timer = 0;
            entity->state = ALASTOR_STATE_APPROACH;
            entity->stage = 0;
            entity->subState = 0;
            entity->ext.alastorPattern.step = 0;
        }
        break;
    }
}

/**
 * @brief Attack state (5): spin during wind-up, aim velocity toward the target,
 * travel for the computed duration and return to approach.
 */
void Alastor_UpdateAimedCharge(struct EwramData_EntityData *entity)
{
    struct BgLayerState *bg = &gEwramData->bgInfo[1];
    s32 targetX = Target_GetX(entity) + bg->xPos.whole;
    s32 targetY = Target_GetY(entity) + bg->yPos.whole - 0x200000;
    (void)ABS(targetX - GetEntityRoomXPositionWholeWide(entity));
    (void)ABS(targetY - GetEntityRoomYPositionWholeWide(entity));
    switch (entity->subState)
    {
    case ALASTOR_CHARGE_START:
        entity->accelY.whole = 0;
        entity->accelX.whole = 0;
        entity->velY.whole = 0;
        entity->velX.whole = 0;
        entity->ext.alastor.turn = 0x1000;
        if (!entity->flipX)
            entity->ext.alastor.turn = -entity->ext.alastor.turn;
        entity->timer = 0;
        entity->subState++;
    case ALASTOR_CHARGE_WIND_UP:
        if (((u32)entity->timer % 16) == 0)
            PlaySong(SE_SWING);
        if (entity->timer++ > 64)
        {
            entity->ext.alastor.turn = 0;
            entity->ext.alastor.angle = Entity_GetTargetAngleAbove16(entity) + 0x4000;
            entity->velX.whole = FixedMultiply(Sin(entity->ext.alastor.angle + ANGLE_360), 0x20000);
            entity->velY.whole = FixedMultiply(Sin(entity->ext.alastor.angle + ANGLE_270), 0x20000);
            entity->timer = ABS((Target_GetX(entity) - entity->posX.whole) / entity->velX.whole);
            entity->subState++;
            PlaySong(0x86);
        }
        break;
    case ALASTOR_CHARGE_FLY:
        if (--entity->timer == 0)
        {
            entity->subState = ALASTOR_CHARGE_END;
            entity->timer = 0;
        }
        break;
    case ALASTOR_CHARGE_END:
    case ALASTOR_CHARGE_END_2:
        entity->state = ALASTOR_STATE_APPROACH;
        entity->stage = 0;
        entity->subState = 0;
        break;
    }
    entity->posX.whole += entity->velX.whole;
    entity->posY.whole += entity->velY.whole;
    entity->velX.whole += entity->accelX.whole;
    entity->velY.whole += entity->accelY.whole;
    entity->ext.alastor.angle += entity->ext.alastor.turn;
    ObjAffine_Set(entity->ext.alastor.angle, 0x10000, 0x10000, entity->flipX, 0, entity->affineIndex);
}

/**
 * @brief Create a translucent sprite copy at the current frame and pose with a
 * timer and owner link. Allocate its own affine slot and return the copy or
 * NULL.
 */
struct EwramData_EntityData *Alastor_CreateAfterimage(struct EwramData_EntityData *entity, u8 timer)
{
    s32 graphics = Sprite_GetTileSlot(entity);
    struct SpriteSheet *source = SpriteSlot_GetSheet(&entity->spriteSlot);
    struct SpriteSheet *sprite = source;
    struct EwramData_EntityData *copy = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, AlastorAfterimage_Update);
    s32 affine;
    if (!copy)
        return NULL;
    if (!source)
    {
        EntityDelete(copy);
        return NULL;
    }
    affine = ObjAffine_Alloc(1);
    if (affine < 0)
    {
        EntityDelete(copy);
        return NULL;
    }
    Sprite_Attach(copy, sprite, graphics, entity->palette);
    copy->animFrame = entity->animFrame;
    copy->spriteLayer = entity->spriteLayer + 1;
    copy->posX.whole = entity->posX.whole;
    copy->posY.whole = entity->posY.whole;
    copy->scrollWithBg = 1;
    copy->objMode = 1;
    copy->flipX = entity->flipX;
    copy->drawFunc = Sprite_DrawEntity;
    copy->affine = entity->affine;
    if (copy->affine)
    {
        copy->affineIndex = affine;
        ObjAffine_Set(entity->ext.alastor.angle, 0x10000, 0x10000, copy->flipX, 0, copy->affineIndex);
    }
    ENTITY_PARENT_INDEX(copy) = ENTITY_INDEX(entity);
    copy->timer = timer;
    return copy;
}

/* Alastor spinning leap, conditional dive, and recovery. */
static inline void Advance(struct EwramData_EntityData *e, s32 amount, u8 zero)
{
    e->subState += amount;
    e->stage = zero;
}
/**
 * @brief Attack state (6): spin through a leap while spawning copies,
 * optionally dive when the target is in the lower test box, then recover.
 */
void Alastor_UpdateSpinningLeap(struct EwramData_EntityData *entity)
{
    switch (entity->subState)
    {
    case 0:
    {
        entity->ext.alastorPattern.step = 0;
        entity->subState++;
        entity->velX.whole = -Q16(4);
        entity->velY.whole = -Q16(2);
        entity->accelY.whole = Q16(0.25);
        entity->ext.alastor.turn = 0xF880;
        entity->timer = 16;
        if (entity->flipX)
        {
            entity->velX.whole = -entity->velX.whole;
            entity->ext.alastor.turn = -entity->ext.alastor.turn;
        }
        PlaySong(0x1BB);
        PlaySong(0x86);
    }
    case 1:
    {
        Alastor_CreateAfterimage(entity, 5);
        entity->posX.whole += entity->velX.whole;
        entity->posY.whole += entity->velY.whole;
        entity->velY.whole += entity->accelY.whole;
        {
            u16 a = entity->ext.alastor.angle + entity->ext.alastor.turn;
            entity->ext.alastor.angle = a;
            ObjAffine_Set(entity->ext.alastor.angle, 0x10000, 0x10000, entity->flipX, 0, entity->affineIndex);
        }
        if (--entity->timer == 0xFF)
        {
            if (Alastor_IsTargetInLowerBox(entity, 128, 256))
                Advance(entity, 1, 0);
            else
                Advance(entity, 2, 0);
        }
        break;
    }
    case 2:
        switch (entity->stage)
        {
        case 0:
            entity->velY.whole = 0x500;
            entity->accelY.whole = Q16(0.25);
            entity->timer = 0;
            entity->stage++;
        case 1:
            entity->posY.whole += entity->velY.whole;
            if (entity->timer == 10)
                PlaySong(0x86);
            if (entity->timer++ > 10)
                entity->velY.whole += entity->accelY.whole;
            if (Entity_IsOffsetOutsideRoom(entity, 0, 0) || (s16)Collision_GetPushUpWide(ToRoomX((s16)entity->posX.part16.integer), ToRoomY((s16)entity->posY.part16.integer) + 8) != 0)
            {
                entity->subState++;
                entity->stage = 0;
            }
            break;
        }
        break;
    case 3:
        if (entity->stage == 0)
        {
            entity->timer = 40;
            entity->stage++;
        }
        else if (--entity->timer == 0xFF)
        {
            entity->timer = 0;
            entity->state = ALASTOR_STATE_APPROACH;
            entity->stage = 0;
            entity->subState = 0;
            entity->ext.alastorPattern.step = 0;
        }
        break;
    }
}

/* Alastor recoil after its linked part is hit. */
static inline s32 Wave(s32 angle, s32 amplitude)
{ return (amplitude >> 8) * (Sin(angle) >> 8); }
static inline s32 Multiply(s32 a, s32 b)
{ return a * b; }
static inline s32 Scale(s32 a, s32 b)
{ return (a >> 8) * (b >> 8); }
/**
 * @brief Reaction state (7): move away while coordinating the linked
 * part reaction; when it rests, return to ALASTOR_STATE_APPROACH or ALASTOR_STATE_DEATH
 * according to HP. Set ALASTOR_FLAG_DEAD while defeated.
 */
void Alastor_UpdateRecoil(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *part = &gEwramData->entityData[entity->ext.alastorPart.index];
    switch (entity->subState)
    {
    case 0:
        entity->timer = 0;
        entity->ext.alastor.phase = 0;
        if (gEwramData->playerState.player->posX.whole < entity->posX.whole)
            entity->ext.alastor.flags |= ALASTOR_FLAG_PLAYER_LEFT;
        else
            entity->ext.alastor.flags &= ~ALASTOR_FLAG_PLAYER_LEFT;
        entity->subState++;
    case 1:
    {
        s32 angle = 0xD000;
        s32 speed = 0x20000;
        s32 amplitude = 0x18000;
        u16 phase = entity->ext.alastor.phase;
        if (!(entity->ext.alastor.flags & ALASTOR_FLAG_PLAYER_LEFT))
            speed = -speed;
        entity->posX.whole += Wave(angle + ANGLE_90, speed);
        entity->posY.whole += Scale(amplitude, Sin(angle)) + Multiply((s16)phase, 0xF00);
        entity->ext.alastor.phase++;
        if (part->state == ALASTOR_PART_STATE_BLINK_OUT)
            entity->subState++;
        break;
    }
    case 2:
    {
        s32 state = part->state;
        if (state == ALASTOR_STATE_APPEAR)
        {
            if ((s16)entity->hp <= 0)
                entity->state = ALASTOR_STATE_DEATH;
            else
                entity->state = ALASTOR_STATE_APPROACH;
            entity->stage = state;
            entity->subState = state;
        }
        break;
    }
    }
    if ((s16)entity->hp <= 0)
        entity->ext.alastor.flags |= ALASTOR_FLAG_DEAD;
}

/**
 * @brief Death state (0xFF): emit effects along the blade and fall; free
 * the owner affine slot and request deletion of both owner and linked
 * part on the existing bounds/timer condition.
 */
void Alastor_UpdateDeath(struct EwramData_EntityData *entity)
{
    s32 state = entity->subState;
    switch (state)
    {
    case 0:
        PlaySong(SE_ENEMY_DEATH);
        entity->palette = entity->basePalette;
        entity->subState++;
        entity->stage = state;
    case 1:
        switch (entity->stage)
        {
        case 0:
            entity->timer = 10;
            entity->stage++;
        case 1:
        {
            s32 angle = (entity->ext.alastor.angle + ANGLE_270) & 0xFFFF;
            s32 radius = 0x2A0000 - entity->timer * 0x54000;
            s32 x = FixedMultiply(Cos(angle), radius);
            s32 y = FixedMultiply(Sin(angle), radius);
            s32 i;
            for (i = 0; i < 3; i++)
                Effect_SpawnRandom(entity->posX.whole + x, entity->posY.whole + y + 0x60000, 0x100000, 0x100000, entity->spriteLayer - 1);
            if (--entity->timer == 0xFF)
                entity->stage++;
            break;
        }
        case 2:
            entity->subState++;
            entity->stage = 0;
            break;
        }
        break;
    case 2:
        if (entity->stage == 0)
        {
            entity->velY.whole = Q16(0.5);
            entity->accelY.whole = 0x800;
            entity->timer = 64;
            entity->stage++;
        }
        entity->posY.whole += entity->velY.whole;
        entity->velY.whole += entity->accelY.whole;
        if ((s16)entity->posY.part16.integer > 170 || entity->timer++ > 64)
        {
            ObjAffine_Free(entity->affineIndex);
            entity->deleteRequested = 1;
            {
                s32 index = entity->ext.alastorPart.index;
                index[gEwramData->entityData].deleteRequested = 1;
            }
        }
        break;
    }
}

/* Alastor damage, stun counter and linked-part state. */
#define PART(e) (&gEwramData->entityData[e->ext.alastorPart.index])
/**
 * @brief Resolve/display damage and apply hit flash. Count surviving hits;
 * on the reaction threshold or defeat, coordinate linked-part ALASTOR_STATE_RUSH_ATTACK
 * and enter recoil state ALASTOR_STATE_RECOIL. Drop rewards on defeat and reveal the owner.
 */
void Alastor_OnHit(struct EwramData_EntityData *entity, s32 kind, u16 *hit)
{
    s32 damage = Hit_ResolveDamageWide(entity, (struct EwramData_EntityData *)kind, hit, (s16)Player_CalculateAttackPower(hit[2]));
    {
        u16 hp = entity->hp;
        damage = (s16)damage;
        entity->hp = hp - damage;
    }
    Entity_ShowDamage(entity, damage, 0);
    entity->hitFlashTimer = 8;
    if (entity->ext.alastor.hitsBeforeReact && (s16)entity->hp > 0)
        entity->ext.alastor.hitsBeforeReact--;
    else
    {
        struct EwramData_EntityData *part;
        if ((s16)entity->hp <= 0)
        {
            Enemy_DropRewards(entity);
            PlaySong(0x1BE);
        }
        PART(entity)->state = 3;
        PART(entity)->subState = PART(entity)->stage = 0;
        entity->state = ALASTOR_STATE_RECOIL;
        entity->stage = 0;
        entity->subState = 0;
        entity->ext.alastor.hitsBeforeReact = 3;
    }
    entity->hidden = 0;
}

/**
 * @brief Create a linked part using the owner graphics, store both slot
 * links and initialize its update. Return 1 on success, otherwise 0;
 * preserve the existing sprite-attachment failure cleanup behavior.
 */
s32 Alastor_CreateLinkedPart(struct EwramData_EntityData *entity)
{
    void *palette = sAlastorPalette;
    void *sprite = sAlastorSpriteSheet;
    u8 *graphics = sAlastorGfx;
    EntityFunc update = AlastorPart_Update;
    struct EwramData_EntityData *part = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, update);
    if (part)
    {
        s32 graphic = ObjGfx_Find(graphics);
        s32 slot = ObjPalette_FindOrLoad(palette);
        if (Sprite_Attach(part, sprite, graphic, slot))
        {
            s32 index = ENTITY_INDEX(entity);
            ENTITY_PARENT_INDEX(part) = index;
            entity->ext.alastorPart.index = ENTITY_INDEX(part);
            part->objMode = 1;
            part->drawFunc = Sprite_DrawEntity;
            part->scrollWithBg = 1;
            part->spriteLayer = entity->spriteLayer + 2;
            part->state = ALASTOR_PART_STATE_APPEAR;
            part->stage = 0;
            part->subState = 0;
            update(part);
            return 1;
        }
    }
    return 0;
}

/**
 * @brief Follow the owner in appearance, preparation and reaction poses,
 * then blink and hide at rest. State transitions coordinate with the
 * owner attack-selection and recoil helpers. Exact visual identity unresolved.
 */
void AlastorPart_Update(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *owner = &gEwramData->entityData[ENTITY_PARENT_INDEX(entity)];
    if (Enemy_IsStunned(entity))
        return;
    switch (entity->state)
    {
    case ALASTOR_PART_STATE_HIDDEN:
        entity->hidden = 1;
        break;
    case ALASTOR_PART_STATE_APPEAR:
        entity->hidden = 0;
        entity->animFrame = 1;
        entity->posX.whole = owner->posX.whole;
        entity->posY.whole = owner->posY.whole;
        Entity_FaceTarget(entity);
        break;
    case ALASTOR_PART_STATE_PREPARE:
        switch (entity->subState)
        {
        case 0:
            entity->posX.whole = owner->posX.whole;
            Entity_FaceTarget(entity);
            entity->hidden = 0;
            entity->animFrame = 1;
            entity->timer = 10;
            entity->subState++;
        case 1:
            entity->posX.whole = owner->posX.whole;
            entity->posY.whole = owner->posY.whole;
            if (entity->flipX)
                entity->posX.whole = owner->posX.whole + 0x60000;
            else
                entity->posX.whole = owner->posX.whole - 0x60000;
            entity->posY.whole = owner->posY.whole + 0xA0000;
            if (--entity->timer == 0xFF)
            {
                entity->state = ALASTOR_PART_STATE_BLINK_OUT;
                entity->stage = 0;
                entity->subState = 0;
            }
            break;
        }
        break;
    case ALASTOR_PART_STATE_REACT:
        switch (entity->subState)
        {
        case 0:
            entity->hidden = 0;
            entity->animFrame = 2;
            entity->timer = 0;
            entity->subState++;
            if (gEwramData->playerState.player->posX.whole < owner->posX.whole)
                entity->flipX = 0;
            else
                entity->flipX = 1;
        case 1:
            if (!entity->flipX)
                entity->posX.whole = owner->posX.whole - 0xA0000;
            else
                entity->posX.whole = owner->posX.whole + 0xA0000;
            entity->posY.whole = owner->posY.whole - 0x40000;
            if (entity->timer++ > 39)
            {
                entity->state = ALASTOR_PART_STATE_BLINK_OUT;
                entity->stage = 0;
                entity->subState = 0;
            }
            break;
        }
        break;
    case ALASTOR_PART_STATE_BLINK_OUT:
        switch (entity->subState)
        {
        case 0:
            entity->timer = 0;
            entity->subState++;
        case 1:
            entity->hidden = (entity->timer % 3) != 0;
            if (entity->timer++ > 30)
            {
                entity->state = ALASTOR_PART_STATE_HIDDEN;
                entity->stage = 0;
                entity->subState = 0;
                entity->timer = 0;
            }
            break;
        }
        break;
    case ALASTOR_PART_STATE_LINKED_APPEAR:
        entity->posY.part16.integer = owner->posY.part16.integer + 12;
        if (owner->flipX)
            entity->posX.part16.integer = owner->posX.part16.integer + 14;
        else
            entity->posX.part16.integer = owner->posX.part16.integer - 14;
        break;
    }
}

/**
 * @brief CED90 | Same as Effect_FollowParentHitBox.
 */
void Effect_FollowParentHitBoxCopy(struct EwramData_EntityData *entity)
{
    struct SpriteBox attackBox;
    struct SpriteBox bodyBox;
    struct EwramData_EntityData *parent = &gEwramData->entityData[ENTITY_PARENT_INDEX(entity)];

    HitBox_GetBoxes(&attackBox, &bodyBox, parent);
    switch (entity->state)
    {
    case OBJ_STATE_INIT:
    {
        s32 gfx = ObjGfx_Find(sCommonObjectGfx);

        Sprite_Attach(entity, sCommonObjectSpriteSheet, gfx, 7);
        Anim_StartIndexed(entity, 0, 0, 0);
        entity->drawFunc = Sprite_DrawEntity;
        entity->state++;
    }
    case OBJ_STATE_ACTIVE:
        entity->posX.part16.integer = parent->posX.part16.integer + attackBox.x;
        entity->posY.part16.integer = parent->posY.part16.integer + attackBox.y;
        break;
    }
}

/**
 * @brief Bestiary state (8): move the displayed entity up 16 pixels once.
 */
void Alastor_UpdateBestiaryPreview(struct EwramData_EntityData *entity)
{
    if (entity->subState == 0)
    {
        entity->posY.part16.integer -= 0x10;
        entity->subState++;
    }
}

/**
 * @brief Test the current target in a supplied-size rectangle centered
 * horizontally on the owner and starting 40 pixels below it.
 */
s32 Alastor_IsTargetInLowerBox(struct EwramData_EntityData *entity, u16 width, u16 height)
{
    struct EwramData_EntityData *target = gEwramData->playerState.enemyTarget;
    u16 left = entity->posX.part16.integer - (width >> 1);
    u16 top = entity->posY.part16.integer + 0x28;

    return Entity_IsInRect(target, (s16)left, (s16)top, (u16)width, (u16)height);
}

/**
 * @brief Test the current target in a supplied-size rectangle centered
 * horizontally on the owner and ending at its Y coordinate.
 */
s32 Alastor_IsTargetInUpperBox(struct EwramData_EntityData *entity, u16 width, u16 height)
{
    struct EwramData_EntityData *target = gEwramData->playerState.enemyTarget;
    u16 left = entity->posX.part16.integer - (width >> 1);
    u16 top = entity->posY.part16.integer - height;

    return Entity_IsInRect(target, (s16)left, (s16)top, (u16)width, (u16)height);
}

/**
 * @brief On timer underflow or owner removal, free the affine slot and
 * delete the copied sprite.
 */
void AlastorAfterimage_Update(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *owner = &gEwramData->entityData[ENTITY_PARENT_INDEX(entity)];

    if (--entity->timer == 0xFF || owner->updateFunc == NULL)
    {
        ObjAffine_Free(entity->affineIndex);
        EntityDelete(entity);
    }
}
