/*
 * Werejaguar: body and death effect. The last part of the range holds the entry points of Weretiger.
 */
#include "core.h"
#include "player_core.h"
#include "graphics.h"
#include "entity_util.h"
#include "structs/ewram.h"
#include "sound.h"
#include "agb_print.h"
#include "damage_numbers.h"
#include "enemy_common.h"
#include "entity_common.h"
#include "hitbox.h"
#include "math_anim.h"
#include "obj_gfx.h"
#include "obj_palette.h"
#include "werejaguar.h"
#include "data/data_118B48.h"
#include "entity_motion.h"
#include "effects.h"
#include "entity_hit.h"
#include "constants/songs.h"
#include "constants/entity_states.h"

void Werejaguar_UpdateWalk(struct EwramData_EntityData *);
void Werejaguar_UpdateAttack(struct EwramData_EntityData *);
void Werejaguar_UpdateRecoil(struct EwramData_EntityData *);
void Werejaguar_SpawnDeathEffect(s32,s32,s32,s32);
void WerejaguarDeathEffect_Update(struct EwramData_EntityData *);

/* States of Werejaguar (entity->state), named after the update function the dispatcher calls. */
enum {
    WEREJAGUAR_STATE_WALK = 0,
    WEREJAGUAR_STATE_ATTACK = 1,
    WEREJAGUAR_STATE_DEATH = 2,
    WEREJAGUAR_STATE_RECOIL = 3,
    WEREJAGUAR_STATE_ANIM_ONLY = 4,
};

/* entity->subState of Werejaguar_UpdateWalk */
enum {
    WEREJAGUAR_WALK_WAIT_FOR_TARGET = 0,
    WEREJAGUAR_WALK_WALK = 1,
    WEREJAGUAR_WALK_JUMP = 2,
    WEREJAGUAR_WALK_TURN = 3,
};

/* entity->subState of Werejaguar_UpdateAttack */
enum {
    WEREJAGUAR_ATTACK_START = 0,
    WEREJAGUAR_ATTACK_STEP = 1,
    WEREJAGUAR_ATTACK_CHECK_RANGE = 2,
    WEREJAGUAR_ATTACK_CLOSE_IN = 3,
    WEREJAGUAR_ATTACK_COMBO = 4,
    WEREJAGUAR_ATTACK_STRIKE = 5,
    WEREJAGUAR_ATTACK_BACK_STEP = 6,
    WEREJAGUAR_ATTACK_DASH_START = 10,
    WEREJAGUAR_ATTACK_DASH = 11,
    WEREJAGUAR_ATTACK_DASH_END = 12,
    WEREJAGUAR_ATTACK_LAND = 13,
};

/* Werejaguar dispatch, collision handling and animation change notification. */
void EnemyWerejaguarUpdate(struct EwramData_EntityData *entity)
{
    struct HitResult results[3]; /* only results[0] is written; the original reserved 48 bytes */
    if(entity->state != WEREJAGUAR_STATE_DEATH)
    {
        if(EntityIsOutsideScreen(entity,4)) return;
        if(Entity_IsInRect(entity,-16,0,272,176)) Player_TrackEntity(entity);
    }
    if(EntityIsOutsideScreen(entity,4)) entity->hidden=1;
    else entity->hidden=0;
    entity->ext.werejaguar.contactKind=0;
    entity->ext.werejaguar.manualAnim=0;
    entity->animFlags &= ~ANIM_FLAG_PAUSED;
    if(entity->state != WEREJAGUAR_STATE_DEATH) Enemy_UpdateHitFlash(entity);
    if(Entity_IsTimeStopped(entity) && entity->state != WEREJAGUAR_STATE_DEATH)
    {
        Hit_CheckWithPlayer(results,entity);
        return;
    }
    if(entity->hitFlashTimer && entity->state!=WEREJAGUAR_STATE_RECOIL && entity->state != WEREJAGUAR_STATE_DEATH)
    {
        Hit_CheckWithPlayer(results,entity);
        return;
    }
    switch(entity->state)
    {
        case WEREJAGUAR_STATE_WALK: Werejaguar_UpdateWalk(entity); break;
        case WEREJAGUAR_STATE_ATTACK: Werejaguar_UpdateAttack(entity); break;
        case WEREJAGUAR_STATE_DEATH: Werejaguar_UpdateDeath(entity); break;
        case WEREJAGUAR_STATE_RECOIL: Werejaguar_UpdateRecoil(entity); break;
        case WEREJAGUAR_STATE_ANIM_ONLY: Anim_Update(entity); return;
    }
    if((s8)entity->ext.werejaguar.manualAnim==0)
    {
        u8 frame=entity->animFrame;
        Anim_Update(entity);
        if(frame!=entity->animFrame) Entity_UpdateBoxes(entity);
    }
    Enemy_CheckHitPlayer(entity);
}

static inline s32 Dist(struct EwramData_EntityData *entity)
{
    s32 d = (s16)Target_GetPixelX(entity) - (s16)entity->posX.part16.integer;
    if (d < 0)
        d = -d;
    return d;
}

/**
 * @brief 78880 | Hopping enemy AI: waits on the ground until the player is in
 * the 0xA0 box (or Enemy_IsDamaged), then (WEREJAGUAR_STATE_ATTACK) jumps at the player in
 * animation frame 3 – straight when Player_GetFocusedActionFlags reports a
 * matching input, otherwise a short hop (1/4) or a back jump, faster when far –
 * and attacks (WEREJAGUAR_STATE_ATTACK) when the player is close; WEREJAGUAR_WALK_JUMP waits for the
 * landing, WEREJAGUAR_WALK_TURN plays sound 0x85 during the attack animation.
 */
void Werejaguar_UpdateWalk(struct EwramData_EntityData *entity)
{
    s32 state = entity->subState;
    s32 h;
    s32 d;

    switch (state)
    {
    case WEREJAGUAR_WALK_WAIT_FOR_TARGET:
        entity->flipX = Entity_IsTargetRight(entity);
        entity->velX.whole = state;
        entity->accelX.whole = state;
        entity->velY.whole = Q16(2);
        entity->accelY.whole = 0x2800;
        d = Entity_MoveWithCollision(entity, 0x20000, -0x200000, 0x80000, 8);
        if (!(d & 4))
            break;
        if (Target_IsInRect((s16)(entity->posX.part16.integer - 0x50), (s16)(entity->posY.part16.integer - 0x50), 0xA0, 0xA0) || Enemy_IsDamaged(entity))
        {
            entity->subState = WEREJAGUAR_WALK_WALK;
            Anim_StartIndexed(entity, 6, 0, 1);
        }
        break;
    case WEREJAGUAR_WALK_WALK:
        if (EntityIsOutsideScreen(entity, 4))
        {
            Anim_StartIndexed(entity, 0, 0, 1);
            entity->subState = WEREJAGUAR_WALK_WAIT_FOR_TARGET;
            break;
        }
        entity->flipX = Entity_IsTargetRight(entity);
        entity->velX.whole = 0;
        entity->accelX.whole = 0;
        entity->velY.whole = Q16(2);
        entity->accelY.whole = 0x2800;
        d = Entity_MoveWithCollision(entity, 0x20000, -0x200000, 0x80000, 8);
        if (!(d & 4))
            break;
        if (entity->animStep != 3)
            break;
        h = entity->enemyId == ENEMY_ID_WEREJAGUAR ? 0x28 : 0x78;
        if (Target_IsInRect((s16)(entity->posX.part16.integer - 0x3C), (s16)(entity->posY.part16.integer - h), 0x78, (s16)(h * 2)))
        {
            Anim_StartIndexed(entity, 0, 0, 1);
            entity->state = state;
            entity->subState = 0;
            entity->timer = 0;
            entity->velX.whole = 0;
            entity->accelX.whole = 0;
            entity->velY.whole = Q16(2);
            entity->accelY.whole = 0x2800;
            break;
        }
        if ((Player_GetFocusedActionFlags() & (PLAYER_ACTION_ANY_ATTACK | PLAYER_ACTION_BLUE_SOUL)) && Dist(entity) <= 0x4F)
        {
            if (entity->flipX)
                entity->velX.whole = -Q16(1);
            else
                entity->velX.whole = Q16(1);
            entity->accelX.whole = 0;
            entity->velY.whole = -Q16(1.5);
            entity->accelY.whole = 0x3000;
            entity->subState++;
            entity->animFlags |= ANIM_FLAG_PAUSED;
            break;
        }
        else
        {
            if (!(RandomNumberGenerator() & 3) && Dist(entity) <= 0x4F)
            {
                if (RandomNumberGenerator() % 3 != 0)
                {
                    if (entity->flipX)
                        entity->velX.whole = -Q16(0.5);
                    else
                        entity->velX.whole = Q16(0.5);
                }
                else
                {
                    Anim_StartIndexed(entity, 3, 0, 0);
                    entity->subState = WEREJAGUAR_WALK_TURN;
                    break;
                }
            }
            else
            {
                if (entity->flipX)
                    entity->velX.whole = Q16(1);
                else
                    entity->velX.whole = -Q16(1);
            }
            if (Dist(entity) > 0x63)
                entity->velX.whole += entity->velX.whole / 2;
        }
        entity->accelX.whole = 0;
        entity->velY.whole = -Q16(1.5);
        entity->accelY.whole = 0x3000;
        entity->subState++;
        entity->animFlags |= ANIM_FLAG_PAUSED;
        break;
    case WEREJAGUAR_WALK_JUMP:
        entity->animFlags |= ANIM_FLAG_PAUSED;
        d = Entity_MoveWithCollision(entity, 0x20000, -0x200000, 0x80000, 8);
        if (d & 4)
        {
            entity->animFlags &= ~ANIM_FLAG_PAUSED;
            entity->animTimer = 0xFA;
            entity->velX.whole = 0;
            entity->accelX.whole = 0;
            entity->velY.whole = Q16(2);
            entity->accelY.whole = 0x2800;
            entity->subState = WEREJAGUAR_WALK_WALK;
            Anim_StartIndexed(entity, 6, 0, 1);
        }
        break;
    case WEREJAGUAR_WALK_TURN:
        if (!entity->animTimer && (entity->animStep == 1 || entity->animStep == 3))
            PlaySong(SE_SWING);
        if (entity->animDone)
        {
            Anim_StartIndexed(entity, 6, 0, 1);
            entity->subState = WEREJAGUAR_WALK_WALK;
        }
        break;
    }
}

#define HOP_FLAG (entity->ext.werejaguar.contactHit)
#define ROLL (entity->ext.werejaguar.extraAttackChosen)

/* Hopping enemy AI (ids 0x4B / 0x54), sibling of Werejaguar_UpdateWalk. */
void Werejaguar_UpdateAttack(struct EwramData_EntityData *entity)
{
    s32 r;
    s32 d;

    switch (entity->subState)
    {
    case WEREJAGUAR_ATTACK_START:
        entity->flipX = Entity_IsTargetRight(entity);
        d = Entity_MoveWithCollision(entity, 0x20000, -0x200000, 0x80000, 8);
        if (!(d & 4))
            break;
        if (entity->timer++ > 0x1D || (Player_GetFocusedActionFlags() & (PLAYER_ACTION_ANY_ATTACK | PLAYER_ACTION_BLUE_SOUL)))
        {
            entity->timer = 0;
            entity->subState++;
            entity->ext.werejaguar.contactHit = 0;
            entity->ext.werejaguar.manualAnim = 1;
            entity->ext.werejaguar.extraAttackChosen = 0;
            entity->animFrame = 0x10;
            Entity_UpdateBoxes(entity);
            entity->accelX.whole = 0;
            entity->velY.whole = Q16(4);
            entity->accelY.whole = 0x2800;
            if (entity->flipX)
                entity->velX.whole = Q16(2);
            else
                entity->velX.whole = -Q16(2);
            break;
        }
        if (entity->enemyId != ENEMY_ID_WERETIGER)
            break;
        if (Target_IsInRect((s16)(entity->posX.part16.integer - 0x3C), (s16)(entity->posY.part16.integer - 0x78), 0x78, 0x6E))
        {
            Anim_StartIndexed(entity, 4, 0, 0);
            entity->subState = WEREJAGUAR_ATTACK_DASH_START;
        }
        break;
    case WEREJAGUAR_ATTACK_STEP:
        entity->ext.werejaguar.manualAnim = 1;
        r = Entity_MoveWithCollision(entity, 0x40000, -0x200000, 0x80000, 8) & 4;
        if (!r)
        {
            entity->state = r;
            entity->subState = r;
            Anim_StartIndexed(entity, 0, 0, 1);
            entity->ext.werejaguar.manualAnim = r;
            break;
        }
        if (entity->timer++ <= 0x13)
        {
            if (entity->timer <= 3)
                break;
            if (Dist(entity) > 0x14)
                break;
        }
        entity->subState = WEREJAGUAR_ATTACK_CHECK_RANGE;
        entity->velX.whole = 0;
        entity->animFrame = 0;
        entity->timer = 0;
        Entity_UpdateBoxes(entity);
        break;
    case WEREJAGUAR_ATTACK_CHECK_RANGE:
        if (entity->timer++ <= 5)
            break;
        r = Target_IsInRect((s16)(entity->posX.part16.integer - 0x14), (s16)(entity->posY.part16.integer - 0x28), 0x28, 0x50);
        if (r != 0)
        {
            if (Dist(entity) <= 0xC)
            {
                entity->timer = 0;
                entity->subState = WEREJAGUAR_ATTACK_BACK_STEP;
                entity->ext.werejaguar.manualAnim = 1;
                entity->animFrame = 0x10;
                Entity_UpdateBoxes(entity);
                entity->accelX.whole = 0;
                entity->velY.whole = Q16(4);
                entity->accelY.whole = 0x2800;
                if (entity->flipX)
                    entity->velX.whole = -Q16(2);
                else
                    entity->velX.whole = Q16(2);
                break;
            }
            entity->subState = WEREJAGUAR_ATTACK_CLOSE_IN;
            if (entity->enemyId == ENEMY_ID_WEREJAGUAR)
            {
                if (RandomNumberGenerator() % 3)
                    Anim_StartIndexed(entity, 3, 0, 0);
                else if (!(RandomNumberGenerator() & 1))
                    Anim_StartIndexed(entity, 1, 0, 0);
                else
                    Anim_StartIndexed(entity, 2, 0, 0);
            }
            else
                Anim_StartIndexed(entity, 3, 0, 0);
            entity->ext.werejaguar.manualAnim = 0;
            break;
        }
        entity->ext.werejaguar.manualAnim = r;
        Anim_StartIndexed(entity, 6, 0, 1);
        entity->state = r;
        entity->subState = WEREJAGUAR_WALK_WALK;
        break;
    case WEREJAGUAR_ATTACK_CLOSE_IN:
        if (Dist(entity) <= 0xC)
        {
            entity->timer = 0;
            entity->subState = WEREJAGUAR_ATTACK_BACK_STEP;
            entity->ext.werejaguar.manualAnim = 1;
            entity->animFrame = 0x10;
            Entity_UpdateBoxes(entity);
            entity->accelX.whole = 0;
            entity->velY.whole = Q16(4);
            entity->accelY.whole = 0x2800;
            if (entity->flipX)
                entity->velX.whole = -Q16(2);
            else
                entity->velX.whole = Q16(2);
            break;
        }
        if (entity->animDone)
        {
            s32 hop = HOP_FLAG;
            if (hop != 0)
            {
                if (entity->enemyId == ENEMY_ID_WEREJAGUAR)
                {
                    entity->subState = WEREJAGUAR_ATTACK_STRIKE;
                    entity->timer = 0;
                    Anim_StartIndexed(entity, 0, 0, 0);
                    break;
                }
                entity->timer = 0;
                entity->subState = WEREJAGUAR_ATTACK_LAND;
                entity->ext.werejaguar.manualAnim = 1;
                entity->animFrame = 0x10;
                Entity_UpdateBoxes(entity);
                entity->accelX.whole = 0;
                {
                    entity->velY.whole = Q16(2);
                    entity->accelY.whole = 0x2800;
                    if (entity->flipX)
                        entity->velX.whole = -Q16(2);
                    else
                        entity->velX.whole = Q16(2);
                }
                break;
            }
            Anim_StartIndexed(entity, 6, 0, 1);
            entity->state = hop;
            entity->subState = WEREJAGUAR_WALK_WALK;
            entity->ext.werejaguar.manualAnim = hop;
            break;
        }
        entity->ext.werejaguar.contactKind = 1;
        if (entity->animTimer == 0 && (entity->animStep == 1 || entity->animStep == 3 || entity->animStep == 5))
            PlaySong(SE_SWING);
        break;
    case WEREJAGUAR_ATTACK_COMBO:
        if (entity->animDone)
        {
            Anim_StartIndexed(entity, 6, 0, 1);
            entity->state = WEREJAGUAR_STATE_WALK;
            entity->subState = WEREJAGUAR_WALK_WALK;
            break;
        }
        if (entity->animStep == 5)
            entity->ext.werejaguar.contactKind = 2;
        else
            entity->ext.werejaguar.contactKind = 1;
        if (entity->animTimer == 0 && (entity->animStep == 1 || entity->animStep == 3 || entity->animStep == 5))
            PlaySong(SE_SWING);
        break;
    case WEREJAGUAR_ATTACK_STRIKE:
        if (entity->timer++ > 7)
        {
            if (entity->enemyId == ENEMY_ID_WEREJAGUAR)
            {
                if (ROLL == 0 && !(RandomNumberGenerator() & 3))
                {
                    ROLL = 1;
                    if (RandomNumberGenerator() % 3)
                        Anim_StartIndexed(entity, 3, 0, 0);
                    else if (!(RandomNumberGenerator() & 1))
                        Anim_StartIndexed(entity, 1, 0, 0);
                    else
                        Anim_StartIndexed(entity, 2, 0, 0);
                    entity->subState = WEREJAGUAR_ATTACK_CLOSE_IN;
                    break;
                }
                if (RandomNumberGenerator() & 1)
                    Anim_StartIndexed(entity, 1, 0, 1);
                else
                    Anim_StartIndexed(entity, 2, 0, 1);
                entity->subState = WEREJAGUAR_ATTACK_COMBO;
                break;
            }
            Anim_StartIndexed(entity, 4, 0, 0);
            entity->subState = WEREJAGUAR_ATTACK_DASH_START;
            break;
        }
        entity->ext.werejaguar.contactKind = 1;
        break;
    case WEREJAGUAR_ATTACK_BACK_STEP:
        entity->ext.werejaguar.manualAnim = 1;
        r = Entity_MoveWithCollision(entity, 0x40000, -0x200000, 0x80000, 8) & 4;
        if (!r)
        {
            entity->state = r;
            entity->subState = r;
            Anim_StartIndexed(entity, 0, 0, 1);
            entity->ext.werejaguar.manualAnim = r;
            break;
        }
        if (entity->timer++ <= 0xB)
            break;
        entity->subState = WEREJAGUAR_ATTACK_CHECK_RANGE;
        entity->velX.whole = 0;
        entity->animFrame = 0;
        entity->timer = 0;
        Entity_UpdateBoxes(entity);
        break;
    case WEREJAGUAR_ATTACK_DASH_START:
        if (entity->animStep != 1)
            break;
        entity->subState++;
        entity->accelX.whole = 0;
        entity->velY.whole = 0;
        entity->accelY.whole = 0;
        if (entity->flipX)
            entity->velX.whole = Q16(16);
        else
            entity->velX.whole = -Q16(16);
        EntityAccelerateAndMove(entity, 0x100000);
        entity->ext.werejaguar.contactKind = 3;
        if (entity->flipX)
            entity->velX.whole = Q16(1);
        else
            entity->velX.whole = -Q16(1);
        entity->velY.whole = -Q16(4);
        entity->accelY.whole = 0x3000;
        PlaySong(0x86);
        Afterimage_Create(entity, 0x38, 0xC, 1);
        Afterimage_Create(entity, 0x38, 6, 0);
        break;
    case WEREJAGUAR_ATTACK_DASH:
        {
            entity->ext.werejaguar.contactKind = 3;
            if (entity->animStep == 3)
            {
                entity->animFlags |= ANIM_FLAG_PAUSED;
                entity->ext.werejaguar.contactKind = 0;
            }
            d = Entity_MoveWithCollision(entity, 0x20000, -0x200000, 0x80000, 8);
            if (!(d & 4))
                break;
            entity->animFlags &= ~ANIM_FLAG_PAUSED;
            entity->animTimer = 0xFA;
            entity->velX.whole = 0;
            entity->accelX.whole = 0;
            entity->velY.whole = Q16(2);
            entity->accelY.whole = 0x2800;
            entity->subState++;
            entity->timer = 0;
            break;
        }
    case WEREJAGUAR_ATTACK_DASH_END:
        if (entity->timer++ <= 0x1D)
            break;
        Anim_StartIndexed(entity, 6, 0, 1);
        entity->state = WEREJAGUAR_STATE_WALK;
        entity->subState = WEREJAGUAR_WALK_WALK;
        break;
    case WEREJAGUAR_ATTACK_LAND:
        entity->ext.werejaguar.manualAnim = 1;
        r = Entity_MoveWithCollision(entity, 0x40000, -0x200000, 0x80000, 8) & 4;
        if (r)
        {
            if (entity->timer++ <= 3)
                break;
            entity->subState = WEREJAGUAR_ATTACK_STRIKE;
            entity->timer = 0;
            Anim_StartIndexed(entity, 0, 0, 0);
            entity->ext.werejaguar.manualAnim = 0;
            break;
        }
        entity->state = r;
        entity->subState = r;
        Anim_StartIndexed(entity, 0, 0, 1);
        entity->ext.werejaguar.manualAnim = r;
        break;
    }
}

/**
 * @brief Recoil state (WEREJAGUAR_STATE_RECOIL): hop back from the target and resume on
 * landing.
 */
void Werejaguar_UpdateRecoil(struct EwramData_EntityData *entity)
{
    switch(entity->subState)
    {
        case 0:
            entity->flipX=Entity_IsTargetRight(entity);
            if(entity->flipX) entity->velX.whole=-Q16(1.5);
            else entity->velX.whole=Q16(1.5);
            entity->accelX.whole=0;
            entity->velY.whole=-Q16(2.25);
            entity->accelY.whole=0x3000;
            entity->subState++;
        case 1:
            if(Entity_MoveWithCollision(entity,0x40000,-0x200000,0x80000,8)&4)
            {
                entity->state=WEREJAGUAR_STATE_WALK;
                entity->subState=WEREJAGUAR_WALK_WALK;
                Anim_StartIndexed(entity,6,0,1);
                entity->velX.whole=0;
                entity->accelX.whole=0;
                entity->velY.whole=Q16(2);
                entity->accelY.whole=0x2800;
            }
            break;
    }
}

/**
 * @brief Death state (WEREJAGUAR_STATE_DEATH, also used by the Werewolf): spiral effects every
 * 4 frames (Werejaguar_SpawnDeathEffect), flash and request deletion when the
 * timer ends.
 */
void Werejaguar_UpdateDeath(struct EwramData_EntityData *entity)
{
    if(!(entity->timer&3)) Werejaguar_SpawnDeathEffect(entity->posX.whole,entity->posY.whole-0x40000,entity->spriteLayer,entity->timer*0x666);
    if(Entity_GetVisibilityPattern(entity->timer)) entity->palette=5;
    else entity->palette=entity->basePalette;
    if((s8)--entity->timer<=0) entity->deleteRequested=1;
}

/* Select attack damage and knockback, then use the current frame's hitbox. */
static inline struct SpriteSheet *GetSprite(s16 slot)
{
    if(!(slot>=0 && slot<240)) AGBAssert(sAssertFileLtInline,94,sAssertExprOpdId,1);
    return gEwramData->spriteSlots[slot].sheet;
}
void Werejaguar_DamagePlayerOnContact(struct EwramData_EntityData *entity)
{
    struct EntityHit *attack=&entity->hit;
    struct PlayerContactDamage hit;
    s32 kind;
    hit.attack=entity->attack;
    hit.attributes=0; hit.unused=0; hit.reaction=0;
    hit.sourceX=entity->posX.whole; hit.sourceY=entity->posY.whole;
    attack->type=8;
    kind=(s8)entity->ext.werejaguar.contactKind;
    switch(kind)
    {
        case 0: hit.reaction=kind; Player_ApplyContactDamage(&hit); break;
        case 1:
            attack->type=9;
            hit.reaction=0; hit.attack=entity->attack*3/4;
            Player_ApplyContactDamage(&hit);
            break;
        case 2:
        {
            s32 push;
            hit.reaction=3; hit.attack=entity->attack;
            Player_ApplyContactDamage(&hit);
            push=-0x30000;
            if(gEwramData->playerState.player->posX.whole>entity->posX.whole) push=-push;
            Player_SetKnockbackVelocity(push,-0x30000);
            break;
        }
        case 3:
        {
            s32 push;
            hit.attack=entity->attack+entity->attack/4; hit.reaction=kind;
            Player_ApplyContactDamage(&hit);
            push=-0x30000;
            if(gEwramData->playerState.player->posX.whole>entity->posX.whole) push=-push;
            Player_SetKnockbackVelocity(push,-0x60000);
            break;
        }
    }
    entity->ext.werejaguar.contactHit=1;
    HitBox_SetAttack(entity,GetSprite(entity->spriteSlot)->frames[entity->animFrame].boxes);
}

/* Apply damage and choose full destruction or a short reaction to selected
 * attacks. */
void Werejaguar_OnHit(struct EwramData_EntityData *entity,struct EwramData_EntityData *attacker,u16 *info)
{
    s32 power=Player_CalculateAttackPower(info[2]);
    struct EntityHit *attack=&attacker->hit;
    s32 damage=Hit_ResolveDamage(entity,attacker,info,power);
    entity->hitFlashTimer=8;
    {
        u16 hp=entity->hp;
        damage=(u32)damage<<16;
        damage>>=16;
        hp-=damage;
        entity->hp=hp;
    }
    Entity_ShowDamage(entity,damage,0);
    entity->ext.werejaguar.manualAnim=0;
    if((s16)entity->hp<=0)
    {
        Enemy_DropRewards(entity);
        PlaySong(SE_ENEMY_DEATH);
        Anim_StartIndexed(entity,5,0,0);
        entity->palette=entity->basePalette;
        entity->timer=40;
        entity->state = WEREJAGUAR_STATE_DEATH;
        entity->subState=0;
    }
    else if(entity->state==WEREJAGUAR_STATE_ATTACK && entity->subState!=0 && (attack->type == 3 || attack->type == 4))
    {
        Anim_StartIndexed(entity,5,0,1);
        entity->state = WEREJAGUAR_STATE_RECOIL;
        entity->subState=0;
    }
}

/* Allocate a rising death particle and save its screen and camera origin. */
/**
 * @brief Spawn a death effect at (x, y) on layer that circles from angle
 * (WerejaguarDeathEffect_Update).
 */
void Werejaguar_SpawnDeathEffect(s32 x,s32 y,s32 layer,s32 angle)
{
    struct EwramData_EntityData *effect=EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST,WerejaguarDeathEffect_Update);
    struct BgLayerState *camera=&gEwramData->bgInfo[1];
    if(effect)
    {
        effect->posX.whole=x; effect->posY.whole=y;
        effect->flipX=RandomNumberGenerator()%2;
        effect->spriteLayer=layer;
        effect->ext.werejaguarEffect.angle=angle;
        effect->ext.werejaguarEffect.layer=layer;
        effect->ext.werejaguarEffect.x=Q16_TO_INT(x);
        effect->ext.werejaguarEffect.cameraX=camera->xPos.part16.integer;
        effect->ext.werejaguarEffect.y=Q16_TO_INT(y);
        effect->ext.werejaguarEffect.cameraY=camera->yPos.part16.integer;
    }
}

/* A spiralling particle rises from a saved origin, independently of the
 * camera. */
void WerejaguarDeathEffect_Update(struct EwramData_EntityData *entity)
{
    struct BgLayerState *camera=&gEwramData->bgInfo[1];
    switch(entity->state)
    {
        case OBJ_STATE_INIT:
        {
            s32 graphics=ObjGfx_Find(sCommonObjectGfx);
            Sprite_Attach(entity,sCommonObjectSpriteSheet,graphics,7);
            Anim_StartIndexed(entity,0,0,0);
            entity->scrollWithBg=0;
            entity->drawFunc=Sprite_DrawEntity;
            entity->state++;
            break;
        }
        case OBJ_STATE_ACTIVE:
        {
            s32 x,y;
            entity->ext.werejaguarEffect.angle+=0x1000;
            x=Cos(entity->ext.werejaguarEffect.angle)*16;
            y=Sin(entity->ext.werejaguarEffect.angle)*2;
            entity->ext.werejaguarEffect.y-=2;
            entity->posX.whole=(entity->ext.werejaguarEffect.x<<16)+x-(((s16)camera->xPos.part16.integer-entity->ext.werejaguarEffect.cameraX)<<16);
            entity->posY.whole=(entity->ext.werejaguarEffect.y<<16)+y-(((s16)camera->yPos.part16.integer-entity->ext.werejaguarEffect.cameraY)<<16);
            if(y>0) entity->spriteLayer=entity->ext.werejaguarEffect.layer+1;
            else entity->spriteLayer=entity->ext.werejaguarEffect.layer-1;
            break;
        }
    }
    if(Anim_Update(entity)==3) EntityDelete(entity);
}

/* Werejaguar and Weretiger share graphics and select different palette rows. */
u8 Werejaguar_LoadGraphics(struct EwramData_EntityData *entity)
{
    s32 graphics=ObjGfx_LoadResource(sWerejaguarGfx,0);
    if(graphics<0) return 0;
    if(entity->enemyId==ENEMY_ID_WEREJAGUAR)
        entity->basePalette=ObjPalette_FindOrLoadVariant(sWerejaguarPalette,0);
    else
        entity->basePalette=ObjPalette_FindOrLoadVariant(sWerejaguarPalette,1);
    Sprite_Attach(entity,sWerejaguarSpriteSheet,graphics,entity->basePalette);
    entity->drawFunc=Sprite_DrawEntity;
    return 1;
}

/**
 * @brief 796F0 | Werejaguar create: load the graphics (delete the enemy
 * when that fails), start the animation and set up the hit boxes; state WEREJAGUAR_STATE_ANIM_ONLY
 * instead when bestiaryPreview is set.
 */
void EnemyWerejaguarCreate(struct EwramData_EntityData *entity)
{
    if (!Werejaguar_LoadGraphics(entity))
    {
        EntityDelete(entity);
        return;
    }
    Anim_StartIndexed(entity, 0, 0, 1);
    Anim_Update(entity);
    Enemy_ResetFromTemplate(entity);
    if (gEwramData->gameState.bestiaryPreview)
    {
        entity->state = WEREJAGUAR_STATE_ANIM_ONLY;
        return;
    }
    Hit_EnableContact(entity, 8, Werejaguar_DamagePlayerOnContact, Werejaguar_OnHit);
    Entity_UpdateBoxes(entity);
    Hit_SetTimerOverride(3, 6);
    Entity_SnapToGround(entity);
    entity->state = WEREJAGUAR_STATE_WALK;
}

/* Werejaguar dispatch, collision handling and animation change notification. */
void EnemyWeretigerUpdate(struct EwramData_EntityData *entity)
{
    struct HitResult results[3]; /* only results[0] is written; the original reserved 48 bytes */
    Player_TrackEntity(entity);
    if(EntityIsOutsideScreen(entity,4)) entity->hidden=1;
    else entity->hidden=0;
    entity->ext.werejaguar.contactKind=0;
    entity->ext.werejaguar.manualAnim=0;
    entity->animFlags &= ~ANIM_FLAG_PAUSED;
    if(entity->state!=WEREJAGUAR_STATE_DEATH) Enemy_UpdateHitFlash(entity);
    if(Entity_IsTimeStopped(entity) && entity->state!=WEREJAGUAR_STATE_DEATH)
    {
        Hit_CheckWithPlayer(results,entity);
        return;
    }
    if(entity->hitFlashTimer && entity->state!=WEREJAGUAR_STATE_RECOIL && entity->state!=WEREJAGUAR_STATE_DEATH)
    {
        Hit_CheckWithPlayer(results,entity);
        return;
    }
    switch(entity->state)
    {
        case WEREJAGUAR_STATE_WALK: Werejaguar_UpdateWalk(entity); break;
        case WEREJAGUAR_STATE_ATTACK: Werejaguar_UpdateAttack(entity); break;
        case WEREJAGUAR_STATE_DEATH: Werejaguar_UpdateDeath(entity); break;
        case WEREJAGUAR_STATE_RECOIL: Werejaguar_UpdateRecoil(entity); break;
        case WEREJAGUAR_STATE_ANIM_ONLY: Anim_Update(entity); return;
    }
    if((s8)entity->ext.werejaguar.manualAnim==0)
    {
        u8 frame=entity->animFrame;
        Anim_Update(entity);
        if(frame!=entity->animFrame) Entity_UpdateBoxes(entity);
    }
    if(entity->state!=WEREJAGUAR_STATE_DEATH) Hit_CheckWithPlayer(results,entity);
}

/**
 * @brief 79874 | Same as EnemyWerejaguarCreate.
 */
void EnemyWeretigerCreate(struct EwramData_EntityData *entity)
{
    if (!Werejaguar_LoadGraphics(entity))
    {
        EntityDelete(entity);
        return;
    }
    Anim_StartIndexed(entity, 0, 0, 1);
    Anim_Update(entity);
    Enemy_ResetFromTemplate(entity);
    if (gEwramData->gameState.bestiaryPreview)
    {
        entity->state = WEREJAGUAR_STATE_ANIM_ONLY;
        return;
    }
    Hit_EnableContact(entity, 8, Werejaguar_DamagePlayerOnContact, Werejaguar_OnHit);
    Entity_UpdateBoxes(entity);
    Hit_SetTimerOverride(3, 6);
    Entity_SnapToGround(entity);
    entity->state = WEREJAGUAR_STATE_WALK;
}
