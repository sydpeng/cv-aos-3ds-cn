/*
 * Peeping Eye: body, pupil, eyeball and chain links.
 */
#include "core.h"
#include "sound.h"
#include "syscalls.h"
#include "player_core.h"
#include "graphics.h"
#include "gameplay.h"
#include "entity_util.h"
#include "structs/ewram.h"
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
#include "entity_hit.h"
#include "constants/hit_flags.h"
#include "constants/songs.h"

/* Peeping Eye: main update, creation, movement and animation, the hit reaction
 * and its parts (eyeball, pupil and the chain of six links). */

struct EwramData_EntityData *EnemyPeepingEyeCreateEyeball(struct EwramData_EntityData *);
struct EwramData_EntityData *PeepingEye_CreatePupil(struct EwramData_EntityData *);
u8 PeepingEye_LoadGraphics(struct EwramData_EntityData *);
void PeepingEye_UpdateIdle(struct EwramData_EntityData *);
void PeepingEye_DamagePlayerOnContact(struct EwramData_EntityData *);
void PeepingEye_UpdateMove(struct EwramData_EntityData *entity);
void PeepingEye_UpdatePreview(struct EwramData_EntityData *entity);
void PeepingEye_OnHit(struct EwramData_EntityData *entity, struct EwramData_EntityData *attacker, u16 *hit);
struct EwramData_EntityData *PeepingEye_CreateChainLink(struct EwramData_EntityData *owner, struct EwramData_EntityData *previous, s32 index);
void PeepingEyeChainLink_Update(struct EwramData_EntityData *entity);

/* Animations are (frame, duration) byte pairs ending with frame 0xFF:
 * the opening animation and the idle/look-up/look-down/hit set. */
#define STEP_FRAME(a, i) ((a)[(i) * 2])
#define STEP_DURATION(a, i) ((a)[(i) * 2 + 1])

/* Peeping Eye body */
/* Spawn parameter (EnemyPeepingEyeCreate also picks layer 0x1D when it is
 * non-zero). Off-screen despawning and the death collision only apply when
 * it is zero. */
#define SPAWN_PARAM(e) ((e)->spawnParam0)
/* States 2 and 3 are the death sequence. */
#define NOT_DYING(e) ((u8)((e)->state - 2) > 1)

/* Chain links */

/* States of PeepingEye (entity->state), named after the update function the dispatcher calls. */
enum {
    PEEPING_EYE_STATE_MOVE = 0,
    PEEPING_EYE_STATE_IDLE = 1,
    PEEPING_EYE_STATE_DEATH = 2,
    PEEPING_EYE_STATE_DELETE = 3,
    PEEPING_EYE_STATE_PREVIEW = 4,
};

/* entity->subState of PeepingEye_UpdateMove */
enum {
    PEEPING_EYE_MOVE_WAIT_FOR_TARGET = 0,
    PEEPING_EYE_MOVE_OPEN = 1,
    PEEPING_EYE_MOVE_CHOOSE_POINT = 2,
    PEEPING_EYE_MOVE_FLY = 3,
    PEEPING_EYE_MOVE_UNUSED = 4,
};

/* entity->subState of PeepingEyeChainLink_Update */
enum {
    PEEPING_EYE_CHAIN_WAIT = 0,
    PEEPING_EYE_CHAIN_SWING_UP = 1,
    PEEPING_EYE_CHAIN_SWING_DOWN = 2,
};

/* States of PeepingEyeChain (entity->state). */
enum {
    PEEPING_EYE_CHAIN_STATE_ACTIVE = 0,
    PEEPING_EYE_CHAIN_STATE_DELAY = 1,
    PEEPING_EYE_CHAIN_STATE_BURST = 2,
    PEEPING_EYE_CHAIN_STATE_HIDDEN = 3,
};

/* States of PeepingEyePart (entity->state). */
enum {
    PEEPING_EYE_PART_STATE_ACTIVE = 0,
    PEEPING_EYE_PART_STATE_DEATH = 1,
};

/* Peeping Eye: dispatch the states, draw the frame chosen by the movement
 * code and fall apart when killed. */
void EnemyPeepingEyeUpdate(struct EwramData_EntityData *entity)
{
    struct HitResult results[3]; /* only results[0] is written; the original reserved 48 bytes */
    struct SingleFrameAnimation animation = sPeepingEyeFrameAnim;

    entity->ext.peepingEyeBody.animFlags = (u8)entity->ext.peepingEyeBody.animFlags & 0xFE;
    if (entity->state != PEEPING_EYE_STATE_DEATH)
    {
        if (SPAWN_PARAM(entity) == 0 && EntityIsOutsideScreen(entity, 4)) return;
        if (Entity_IsInRect(entity, -16, 0, 272, 176)) Player_TrackEntity(entity);
    }
    if (EntityIsOutsideScreen(entity, 4)) entity->hidden = 1;
    else entity->hidden = 0;
    if (NOT_DYING(entity)) Enemy_UpdateHitFlash(entity);
    if (Entity_IsTimeStopped(entity) && NOT_DYING(entity))
    {
        if (SPAWN_PARAM(entity) == 0) Hit_CheckWithPlayer(results, entity);
        return;
    }
    switch (entity->state)
    {
    case PEEPING_EYE_STATE_MOVE:
        PeepingEye_UpdateMove(entity);
        break;
    case PEEPING_EYE_STATE_IDLE:
        PeepingEye_UpdateIdle(entity);
        break;
    case PEEPING_EYE_STATE_DEATH:
        entity->ext.peepingEyeBody.animFlags |= ANIM_FLAG_LOOP;
        entity->ext.peepingEyeBody.animFrame = 0;
        entity->hidden = 1;
        if (entity->stage == 0)
        {
            entity->stage++;
            Effect_SpawnAt(entity->posX.whole, entity->posY.whole, entity->spriteLayer - 1);
            entity->hidden = 1;
        }
        if ((s8)--entity->timer <= 0)
        {
            entity->state = PEEPING_EYE_STATE_DELETE;
            entity->timer = 0;
        }
        break;
    case PEEPING_EYE_STATE_DELETE:
        entity->hidden = 1;
        if (entity->timer++ > 2) entity->deleteRequested = 1;
        break;
    case PEEPING_EYE_STATE_PREVIEW:
        PeepingEye_UpdatePreview(entity);
        if (entity->ext.peepingEyeBody.animFlags & ANIM_FLAG_LOOP)
        {
            Anim_Start(entity, (struct AnimScript *)&animation, 0, 1);
            animation.frame = entity->ext.peepingEyeBody.animFrame;
        }
        Anim_Update(entity);
        return;
    }
    if (entity->ext.peepingEyeBody.animFlags & ANIM_FLAG_LOOP)
    {
        Anim_Start(entity, (struct AnimScript *)&animation, 0, 1);
        animation.frame = entity->ext.peepingEyeBody.animFrame;
        Anim_Update(entity);
    }
    else
        Anim_Update(entity);
    if (NOT_DYING(entity) && SPAWN_PARAM(entity) == 0)
        Hit_CheckWithPlayer(results, entity);
}

/* Create the Peeping Eye with its eyeball, pupil and a chain of six links
 * that swing in one of two random directions. */
void EnemyPeepingEyeCreate(struct EwramData_EntityData *entity)
{
    u32 box = HITBOX(-7, -7, 14, 14); /* bytes x -7, y -7, w 14, h 14; not an address */
    struct EwramData_EntityData *link;
    s32 reverse;
    s32 i;

    if (!PeepingEye_LoadGraphics(entity))
    {
        EntityDelete(entity);
        return;
    }
    Anim_StartIndexed(entity, 0, 0, 1);
    Anim_Update(entity);
    Enemy_ResetFromTemplate(entity);
    entity->spriteLayer = 3;
    if (SPAWN_PARAM(entity)) entity->spriteLayer = 0x1D;
    if (!EnemyPeepingEyeCreateEyeball(entity))
    {
        EntityDelete(entity);
        return;
    }
    if (!PeepingEye_CreatePupil(entity))
    {
        EntityDelete(entity);
        return;
    }
    link = entity;
    reverse = RandomNumberGenerator() % 2;
    for (i = 0; i < 6; i++)
    {
        link = PeepingEye_CreateChainLink(entity, link, i);
        if (link != NULL)
        {
            link->ext.peepingEyeLink.length = 0;
            if (!reverse) link->ext.peepingEyeLink.angle = (i + 1) * 5000;
            else link->ext.peepingEyeLink.angle = (6 - i) * 5000;
            link->ext.peepingEyeLink.timer = (i + 1) * 6;
            switch (i)
            {
            case 0:
                link->animFrame = 0xB;
                link->ext.peepingEyeLink.maxLength = 0xC0000;
                break;
            case 1:
                link->animFrame = 0xB;
                link->ext.peepingEyeLink.maxLength = 0xA0000;
                break;
            case 2:
            case 3:
                link->animFrame = 0xC;
                link->ext.peepingEyeLink.maxLength = 0x80000;
                break;
            case 4:
                link->animFrame = 0xD;
                link->ext.peepingEyeLink.maxLength = 0x70000;
                break;
            case 5:
                link->animFrame = 0xE;
                link->ext.peepingEyeLink.maxLength = 0x30000;
                break;
            }
        }
        else
        {
            EntityDelete(entity);
            return;
        }
    }
    if (gEwramData->gameState.bestiaryPreview)
    {
        entity->state = PEEPING_EYE_STATE_PREVIEW;
        entity->posY.whole -= 0x300000;
        return;
    }
    if (Anim_GetMaxBoxCount(entity) > 1)
        Hit_EnableContact(entity, 8, PeepingEye_DamagePlayerOnContact, PeepingEye_OnHit);
    else
        Hit_Enable(entity, 8, PeepingEye_DamagePlayerOnContact, PeepingEye_OnHit);
    HitBox_SetAttack(entity, &box);
    HitBox_SetBody(entity, &box);
    entity->hit.flags &= ~HIT_NO_DAMAGE;
    entity->hit.flags &= ~HIT_NO_ATTACK;
    Entity_SnapToGround(entity);
    entity->posY.whole -= 0x80000;
    entity->state = PEEPING_EYE_STATE_MOVE;
}

/* Peeping Eye movement: wait for the player, open the eye, then keep
 * flying to random points around the player (room coordinates). */
void PeepingEye_UpdateMove(struct EwramData_EntityData *entity)
{
    struct BgLayerState *camera = &gEwramData->bgInfo[1];
    u8 index;
    u8 *anim;
    s32 x, y;

    switch (entity->subState)
    {
    case PEEPING_EYE_MOVE_WAIT_FOR_TARGET:
        if (Target_IsInRect((s16)(entity->posX.part16.integer - 90), (s16)(entity->posY.part16.integer - 100), 180, 200)
            || Enemy_IsDamaged(entity))
        {
            entity->subState++;
            entity->timer = 0;
            entity->ext.peepingEyeBody.animClock = 0;
            entity->ext.peepingEyeBody.animIndex = 0;
        }
        break;
    case PEEPING_EYE_MOVE_OPEN:
        entity->ext.peepingEyeBody.animFlags |= ANIM_FLAG_LOOP;
        entity->ext.peepingEyeBody.animClock++;
        if (entity->ext.peepingEyeBody.animClock >= STEP_DURATION(sPeepingEyeMoveSteps, entity->ext.peepingEyeBody.animIndex))
        {
            entity->ext.peepingEyeBody.animClock = 0;
            index = entity->ext.peepingEyeBody.animIndex;
            entity->ext.peepingEyeBody.animIndex = index + 1;
            if (STEP_FRAME(sPeepingEyeMoveSteps, entity->ext.peepingEyeBody.animIndex) == 0xFF)
            {
                entity->subState++;
                entity->ext.peepingEyeBody.animFlags |= ANIM_FLAG_PAUSED;
                entity->ext.peepingEyeBody.animIndex = index;
                entity->ext.peepingEyeBody.animFrame = STEP_FRAME(sPeepingEyeMoveSteps, entity->ext.peepingEyeBody.animIndex);
                entity->ext.peepingEyeBody.animIndex = 0;
                entity->ext.peepingEyeBody.animSet = 0;
                entity->ext.peepingEyeBody.animClock = RandomNumberGenerator() % 64;
                entity->ext.peepingEyeBody.hitFlag = 0;
                entity->flipX = Entity_IsTargetRight(entity);
                {
                    s32 target = Target_GetX(entity);
                    s32 offset = camera->xPos.whole + (entity->flipX ? -0x400000 : 0x400000);
                    entity->ext.peepingEyeBody.targetX = target + offset;
                }
                {
                    s32 target = Target_GetY(entity);
                    s32 offset = camera->yPos.whole - 0x400000;
                    entity->ext.peepingEyeBody.targetY = target + offset;
                }
                entity->velX.whole = 0;
                entity->velY.whole = 0;
                entity->subState++;
                entity->timer = 0;
                break;
            }
        }
        entity->ext.peepingEyeBody.animFrame = STEP_FRAME(sPeepingEyeMoveSteps, entity->ext.peepingEyeBody.animIndex);
        break;
    case PEEPING_EYE_MOVE_CHOOSE_POINT:
    {
        s32 offset = RandomNumberGenerator() % 0x300000 + 0x100000;
        y = Target_GetX(entity);
        x = camera->xPos.whole;
        if (RandomNumberGenerator() % 2 == 0)
            entity->ext.peepingEyeBody.targetX = y - offset + x;
        else
            entity->ext.peepingEyeBody.targetX = y + offset + x;
        y = Target_GetY(entity);
        y -= RandomNumberGenerator() % 0x300000;
        {
            s32 base = camera->yPos.whole - 0x200000;
            y += base;
        }
        entity->ext.peepingEyeBody.targetY = y;
        entity->subState++;
        entity->timer = 0;
    }
    case PEEPING_EYE_MOVE_FLY:
        entity->ext.peepingEyeBody.animFlags |= ANIM_FLAG_LOOP;
        entity->ext.peepingEyeBody.animClock++;
        anim = sPeepingEyeAnimSets[entity->ext.peepingEyeBody.animSet];
        if (entity->ext.peepingEyeBody.animClock >= STEP_DURATION(anim, entity->ext.peepingEyeBody.animIndex))
        {
            entity->ext.peepingEyeBody.animClock = 0;
            entity->ext.peepingEyeBody.animIndex++;
            if (STEP_FRAME(anim, entity->ext.peepingEyeBody.animIndex) == 0xFF)
            {
                entity->ext.peepingEyeBody.animIndex = 0;
                entity->ext.peepingEyeBody.animClock = RandomNumberGenerator() % 64;
                if (entity->ext.peepingEyeBody.animSet == 0)
                {
                    /* Look up or down when the target is above or below. */
                    s32 pixelX, pixelY;
                    u16 direction;
                    x = entity->posX.whole + 0x10000;
                    y = entity->posY.whole;
                    x = Target_GetX(entity) - x;
                    {
                        s32 target = Target_GetY(entity);
                        y += 0x170000;
                        y = target - y;
                    }
                    if (x < 0) pixelX = (s16)(-((-x) >> 16));
                    else pixelX = x >> 16;
                    if (y < 0) pixelY = (s16)(-((-y) >> 16));
                    else pixelY = y >> 16;
                    direction = ArcTan2(pixelX, pixelY);
                    if ((u32)(direction - 0x2000) <= 0x4000)
                        entity->ext.peepingEyeBody.animSet = 2;
                    else if ((u32)(direction - 0xA000) <= 0x4000)
                        entity->ext.peepingEyeBody.animSet = 3;
                }
                else
                    entity->ext.peepingEyeBody.animSet = 0;
            }
        }
        if (entity->ext.peepingEyeBody.hitFlag)
        {
            entity->ext.peepingEyeBody.hitFlag = 0;
            if (entity->ext.peepingEyeBody.animSet != 1)
            {
                entity->flipX = Entity_IsTargetRight(entity);
                /* stored through the signed member, unlike the other writes */
                entity->ext.peepingEyeBody.animSet = 1;
                entity->ext.peepingEyeBody.animIndex = 0;
                entity->ext.peepingEyeBody.animClock = 0;
            }
        }
        anim = sPeepingEyeAnimSets[entity->ext.peepingEyeBody.animSet];
        entity->ext.peepingEyeBody.animFrame = STEP_FRAME(anim, entity->ext.peepingEyeBody.animIndex);
        x = entity->ext.peepingEyeBody.targetX - (entity->posX.whole + camera->xPos.whole);
        y = entity->ext.peepingEyeBody.targetY - (entity->posY.whole + camera->yPos.whole);
        if (x > 0x40000) entity->accelX.whole = 0x800;
        else if (x < -0x40000) entity->accelX.whole = -0x800;
        else entity->accelX.whole = 0;
        if (y > 0x40000) entity->accelY.whole = 0x800;
        else if (y < -0x40000) entity->accelY.whole = -0x800;
        else entity->accelY.whole = 0;
        EntityDampVelocityX(entity, 0x20);
        EntityDampVelocityY(entity, 0x20);
        EntityAccelerateAndMove(entity, 0x20000);
        if ((x < 0 ? -x : x) <= 0x3FFFF && (y < 0 ? -y : y) <= 0x3FFFF)
            entity->subState = PEEPING_EYE_MOVE_CHOOSE_POINT;
        if (entity->timer++ > 0x77)
            entity->subState = PEEPING_EYE_MOVE_CHOOSE_POINT;
        break;
    case PEEPING_EYE_MOVE_UNUSED:
        break;
    }
}

/* Opening and idle/look animations without movement: PEEPING_EYE_STATE_PREVIEW of
 * EnemyPeepingEyeUpdate, chosen by EnemyPeepingEyeCreate when
 * bestiaryPreview is set. */
void PeepingEye_UpdatePreview(struct EwramData_EntityData *entity)
{
    u8 *anim;
    u8 index;

    switch (entity->subState)
    {
    case 0:
        if (entity->timer++ > 29) entity->subState++;
        break;
    case 1:
        entity->ext.peepingEyeBody.animFlags |= ANIM_FLAG_LOOP;
        entity->ext.peepingEyeBody.animClock++;
        if (entity->ext.peepingEyeBody.animClock >= STEP_DURATION(sPeepingEyeMoveSteps, entity->ext.peepingEyeBody.animIndex))
        {
            entity->ext.peepingEyeBody.animClock = 0;
            index = entity->ext.peepingEyeBody.animIndex;
            entity->ext.peepingEyeBody.animIndex = index + 1;
            if (STEP_FRAME(sPeepingEyeMoveSteps, entity->ext.peepingEyeBody.animIndex) == 0xFF)
            {
                entity->subState++;
                entity->ext.peepingEyeBody.animFlags |= ANIM_FLAG_PAUSED;
                entity->ext.peepingEyeBody.animIndex = index;
                entity->ext.peepingEyeBody.animFrame = STEP_FRAME(sPeepingEyeMoveSteps, entity->ext.peepingEyeBody.animIndex);
                entity->ext.peepingEyeBody.animIndex = 0;
                entity->ext.peepingEyeBody.animSet = 0;
                entity->ext.peepingEyeBody.animClock = RandomNumberGenerator() % 64;
                entity->ext.peepingEyeBody.hitFlag = 0;
                break;
            }
        }
        entity->ext.peepingEyeBody.animFrame = STEP_FRAME(sPeepingEyeMoveSteps, entity->ext.peepingEyeBody.animIndex);
        break;
    case 2:
    case 3:
        entity->ext.peepingEyeBody.animFlags |= ANIM_FLAG_LOOP;
        entity->ext.peepingEyeBody.animClock++;
        anim = sPeepingEyeAnimSets[entity->ext.peepingEyeBody.animSet];
        if (entity->ext.peepingEyeBody.animClock >= STEP_DURATION(anim, entity->ext.peepingEyeBody.animIndex))
        {
            entity->ext.peepingEyeBody.animClock = 0;
            entity->ext.peepingEyeBody.animIndex++;
            if (STEP_FRAME(anim, entity->ext.peepingEyeBody.animIndex) == 0xFF)
            {
                entity->ext.peepingEyeBody.animIndex = 0;
                entity->ext.peepingEyeBody.animClock = RandomNumberGenerator() % 64;
                entity->ext.peepingEyeBody.animSet = 0;
            }
        }
        anim = sPeepingEyeAnimSets[entity->ext.peepingEyeBody.animSet];
        entity->ext.peepingEyeBody.animFrame = STEP_FRAME(anim, entity->ext.peepingEyeBody.animIndex);
        break;
    case 4:
        break;
    }
}

void PeepingEye_OnHit(struct EwramData_EntityData *entity, struct EwramData_EntityData *attacker, u16 *hit)
{
    s32 damage = Hit_ResolveDamage(entity, attacker, hit, Player_CalculateAttackPower(hit[2]));
    entity->hitFlashTimer = 8;
    {
        s32 hp = entity->hp;
        damage = (s16)damage;
        entity->hp = hp - damage;
    }
    Entity_ShowDamage(entity, damage, 0);
    entity->ext.peepingEyeBody.hitFlag = 1;
    Bounce(entity, attacker);
    if ((s16)entity->hp <= 0)
    {
        Enemy_DropRewards(entity);
        PlaySong(SE_ENEMY_DEATH);
        entity->palette = entity->basePalette;
        entity->timer = 45;
        entity->state = PEEPING_EYE_STATE_DEATH;
        entity->subState = 0;
        entity->stage = 0;
    }
}

/* Peeping Eye pupil: while the eye is open, turn towards the target,
 * moving the offset from the owner by at most 0x4000 per frame. */
void PeepingEyePupil_Update(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *owner = entity->ext.peepingEye.owner;
    struct HitResult result;
    if (entity->state == PEEPING_EYE_PART_STATE_ACTIVE)
    {
        if (owner && owner->updateFunc && owner->enemyId == ENEMY_ID_PEEPING_EYE)
        {
            entity->hidden = owner->hidden;
            entity->palette = owner->palette;
            entity->flipX = owner->flipX;
            if (gEwramData->gameState.bestiaryPreview)
            {
                entity->posX.whole = owner->posX.whole;
                entity->posY.whole = owner->posY.whole;
            }
            else if (owner->ext.peepingEyeBody.animFlags & ANIM_FLAG_PAUSED)
            {
                s32 x = owner->posX.whole + 0x10000;
                /* y holds the owner Y first, later the distance on each axis */
                s32 y = owner->posY.whole;
                s32 pixelX, pixelY, delta;
                s32 dy;
                u16 direction;
                x = Target_GetX(entity) - x;
                {
                    s32 target = Target_GetY(entity);
                    y += 0x170000;
                    dy = target - y;
                }
                if (x < 0) pixelX = (s16)(-((-x) >> 16));
                else pixelX = x >> 16;
                if (dy < 0) pixelY = (s16)(-((-dy) >> 16));
                else pixelY = dy >> 16;
                direction = ArcTan2(pixelX, pixelY);
                x = Cos(direction);
                dy = Sin(direction);
                x *= 3;
                dy *= 3;
                delta = entity->velX.whole - x;
                y = delta;
                if (y < 0) y = -delta;
                if (y <= 0x3FFF)
                    entity->velX.whole = x;
                else
                    entity->velX.whole += delta > 0 ? -0x4000 : 0x4000;
                delta = entity->velY.whole - dy;
                y = delta;
                if (y < 0) y = -delta;
                if (y <= 0x3FFF)
                    entity->velY.whole = dy;
                else if (delta > 0)
                    entity->velY.whole -= Q16(0.25);
                else
                    entity->velY.whole += Q16(0.25);
            }
            entity->posX.whole = owner->posX.whole + entity->velX.whole;
            entity->posY.whole = owner->posY.whole + entity->velY.whole;
            if (owner->state == PEEPING_EYE_STATE_DEATH)
            {
                entity->state = PEEPING_EYE_PART_STATE_DEATH;
                entity->deleteRequested = 1;
            }
            return;
        }
        EntityDelete(entity);
        return;
    }
    EntityDelete(entity);
}

/* Peeping Eye eyeball: follow the owner while it is in state 6. */
void PeepingEyeEyeball_Update(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *owner = entity->ext.peepingEye.owner;
    struct HitResult result;
    if (entity->state == PEEPING_EYE_PART_STATE_ACTIVE)
    {
        if (owner && owner->updateFunc && owner->enemyId == ENEMY_ID_PEEPING_EYE)
        {
            entity->hidden = owner->hidden;
            entity->palette = owner->palette;
            /* Both branches are identical; the compiler merges them but keeps
             * the bestiaryPreview test, as in the original. */
            if (!gEwramData->gameState.bestiaryPreview)
            {
                entity->posX.whole = owner->posX.whole;
                entity->posY.whole = owner->posY.whole;
            }
            else
            {
                entity->posX.whole = owner->posX.whole;
                entity->posY.whole = owner->posY.whole;
            }
            if (owner->state == PEEPING_EYE_STATE_DEATH)
            {
                entity->state = PEEPING_EYE_PART_STATE_DEATH;
                entity->deleteRequested = 1;
            }
            return;
        }
        EntityDelete(entity);
        return;
    }
    EntityDelete(entity);
}

/* Create link `index` of the Peeping Eye's chain, attached to `previous`.
 * The last link (5) gets its own affine transformation slot. */
struct EwramData_EntityData *PeepingEye_CreateChainLink(struct EwramData_EntityData *owner, struct EwramData_EntityData *previous, s32 index)
{
    struct EwramData_EntityData *link = Entity_CreateObject(PeepingEyeChainLink_Update);

    if (link != NULL)
    {
        s32 graphics;

        link->posX.whole = owner->posX.whole;
        link->posY.whole = owner->posY.whole;
        link->spriteLayer = owner->spriteLayer + 2;
        graphics = ObjGfx_Find(sPeepingEyeGfx);
        Sprite_Attach(link, sPeepingEyeSpriteSheet, graphics, owner->basePalette);
        link->animFrame = 0xB;
        if (index == 5)
        {
            u16 slot;
            slot = ObjAffine_Alloc(1);
            if ((s16)slot < 0)
            {
                EntityDelete(link);
                return 0; /* the original leaves the return value undefined here */
            }
            link->affineIndex = slot;
            link->affine = 1;
            ObjAffine_SetBiased(link->ext.peepingEyeLink.angle, 0x10000, 0x10000, link->flipX, link->flipY, link->affineIndex);
        }
        link->hidden = 1;
        link->ext.peepingEye.owner = owner;
        link->ext.peepingEyeLink.prevLink = previous;
        link->ext.peepingEyeLink.index = index;
        link->scrollWithBg = 0;
        link->drawFunc = Sprite_DrawEntity;
    }
    return link;
}

/* Update one link of the Peeping Eye's chain: swing, extend towards the
 * full length while the owner is extended, follow the previous link and
 * break apart (with a debris effect) once the owner dies. */
void PeepingEyeChainLink_Update(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *owner = entity->ext.peepingEye.owner;
    struct EwramData_EntityData *previous = entity->ext.peepingEyeLink.prevLink;
    s32 angle;
    s32 x, y;
    struct HitResult result;

    if (owner && owner->updateFunc && owner->enemyId == ENEMY_ID_PEEPING_EYE)
    {
        entity->palette = owner->palette;
        if (!Enemy_IsStunnedNoFlash(owner))
        {
            switch (entity->subState)
            {
            case PEEPING_EYE_CHAIN_WAIT:
                if (owner->ext.peepingEyeBody.animFlags & ANIM_FLAG_PAUSED) entity->subState = PEEPING_EYE_CHAIN_SWING_UP;
                break;
            case PEEPING_EYE_CHAIN_SWING_UP:
                entity->ext.peepingEyeLink.angle += 500;
                if (entity->ext.peepingEyeLink.angle > 0x7800)
                {
                    entity->ext.peepingEyeLink.angle = 0x7800;
                    entity->subState++;
                }
                break;
            case PEEPING_EYE_CHAIN_SWING_DOWN:
                entity->ext.peepingEyeLink.angle -= 500;
                if (entity->ext.peepingEyeLink.angle < 0x800)
                {
                    entity->ext.peepingEyeLink.angle = 0x800;
                    entity->subState--;
                }
                break;
            }
            if (owner->ext.peepingEyeBody.animFlags & ANIM_FLAG_PAUSED)
            {
                entity->hidden = 0;
                if (entity->ext.peepingEyeLink.length < entity->ext.peepingEyeLink.maxLength)
                {
                    entity->ext.peepingEyeLink.length += entity->ext.peepingEyeLink.maxLength / 64;
                    if (entity->ext.peepingEyeLink.length >= entity->ext.peepingEyeLink.maxLength)
                        entity->ext.peepingEyeLink.length = entity->ext.peepingEyeLink.maxLength;
                }
            }
            else
                entity->hidden = 1;
        }
        if (entity->ext.peepingEyeLink.index == 0)
            angle = entity->ext.peepingEyeLink.angle - (entity->ext.peepingEyeLink.angle - ANGLE_90) / 4;
        else if (entity->ext.peepingEyeLink.index == 1)
            angle = entity->ext.peepingEyeLink.angle;
        else
            angle = entity->ext.peepingEyeLink.angle + (entity->ext.peepingEyeLink.angle - ANGLE_90) / 4;
        x = Cos(angle);
        x = FixedMultiply(x, entity->ext.peepingEyeLink.length);
        y = Sin(angle);
        y = FixedMultiply(y, entity->ext.peepingEyeLink.length);
        entity->posX.whole = previous->posX.whole + x;
        entity->posY.whole = previous->posY.whole + y;
        if (entity->ext.peepingEyeLink.index == 5)
            ObjAffine_SetBiased(entity->ext.peepingEyeLink.angle + (entity->ext.peepingEyeLink.angle - ANGLE_90) / 2, 0x10000, 0x10000,
                         entity->flipX, entity->flipY, entity->affineIndex);
        if (entity->state == PEEPING_EYE_CHAIN_STATE_ACTIVE && owner->state == PEEPING_EYE_STATE_DEATH)
        {
            entity->state = PEEPING_EYE_CHAIN_STATE_DELAY;
            entity->scrollWithBg = 1;
            entity->hidden = 0;
        }
        if (entity->state == PEEPING_EYE_CHAIN_STATE_DELAY)
        {
            entity->hidden = 0;
            if ((s8)entity->ext.peepingEyeLink.timer-- == 0)
            {
                Effect_SpawnAt(entity->posX.whole, entity->posY.whole + 0x40000, entity->spriteLayer - 1);
                entity->state++;
                entity->ext.peepingEyeLink.timer = 4;
            }
        }
        if (entity->state == PEEPING_EYE_CHAIN_STATE_BURST)
        {
            entity->hidden = 0;
            if ((s8)entity->ext.peepingEyeLink.timer-- == 0)
            {
                Effect_SpawnAt(entity->posX.whole, entity->posY.whole + 0x40000, entity->spriteLayer - 1);
                entity->state++;
                entity->hidden = 1;
            }
        }
        if (entity->state == PEEPING_EYE_CHAIN_STATE_HIDDEN)
        {
            entity->hidden = 1;
            if (owner->state == PEEPING_EYE_STATE_DELETE)
            {
                entity->deleteRequested = 1;
                if (entity->ext.peepingEyeLink.index == 5) ObjAffine_Free(entity->affineIndex);
            }
        }
        if (!entity->hidden && EntityIsOutsideScreen(entity, 1)) entity->hidden = 1;
        return;
    }
    EntityDelete(entity);
}

/**
 * @brief 88D28 | Like EnemyPeepingEyeCreateEyeball, but frame 0x10.
 */
struct EwramData_EntityData *PeepingEye_CreatePupil(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *child = Entity_CreateObject(PeepingEyePupil_Update);

    if (child != NULL)
    {
        s32 gfx;

        child->posX.whole = entity->posX.whole;
        child->posY.whole = entity->posY.whole;
        child->spriteLayer = entity->spriteLayer + 1;
        gfx = ObjGfx_Find(sPeepingEyeGfx);
        Sprite_Attach(child, sPeepingEyeSpriteSheet, gfx, entity->basePalette);
        child->animFrame = 0x10;
        child->ext.peepingEye.owner = entity;
        child->scrollWithBg = 0;
        child->drawFunc = Sprite_DrawEntity;
    }
    return child;
}

/**
 * @brief 88D98 | Create the eyeball (PeepingEyeEyeball_Update) at the Peeping
 * Eye's position, one layer above, with its palette, frame 0xF and the parent
 * in owner; returns it (NULL when no slot is free).
 */
struct EwramData_EntityData *EnemyPeepingEyeCreateEyeball(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *child = Entity_CreateObject(PeepingEyeEyeball_Update);

    if (child != NULL)
    {
        s32 gfx;

        child->posX.whole = entity->posX.whole;
        child->posY.whole = entity->posY.whole;
        child->spriteLayer = entity->spriteLayer + 1;
        gfx = ObjGfx_Find(sPeepingEyeGfx);
        Sprite_Attach(child, sPeepingEyeSpriteSheet, gfx, entity->basePalette);
        child->animFrame = 0xF;
        child->ext.peepingEye.owner = entity;
        child->scrollWithBg = 0;
        child->drawFunc = Sprite_DrawEntity;
    }
    return child;
}

/**
 * @brief 88E08 | Same as LegionWalkingCorpse_LoadGraphics.
 */
u8 PeepingEye_LoadGraphics(struct EwramData_EntityData *entity)
{
    s32 gfx = ObjGfx_LoadResource(sPeepingEyeGfx, 0);

    if (gfx < 0)
        return 0;
    entity->basePalette = ObjPalette_FindOrLoadVariant(sPeepingEyePalette, 0);
    Sprite_Attach(entity, sPeepingEyeSpriteSheet, gfx, entity->basePalette);
    entity->drawFunc = Sprite_DrawEntity;
    return 1;
}

/**
 * @brief 88E54 | Sub-state 0: start the animation (Anim_StartIndexed with
 * 0, 0, 0) and advance the sub-state.
 */
void PeepingEye_UpdateIdle(struct EwramData_EntityData *entity)
{
    if (entity->subState == 0)
    {
        Anim_StartIndexed(entity, 0, 0, 0);
        entity->subState++;
    }
}

/**
 * @brief 88E78 | Same as Enemy_DamagePlayerOnContact.
 */
void PeepingEye_DamagePlayerOnContact(struct EwramData_EntityData *entity)
{
    Entity_DamagePlayerOnContact(entity, 0, 0, 0);
}
