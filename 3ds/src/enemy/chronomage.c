/*
 * Chronomage: body and cast effect.
 */
#include "core.h"
#include "graphics.h"
#include "gameplay.h"
#include "in_game.h"
#include "map_screen.h"
#include "map_flags.h"
#include "sound.h"
#include "player_core.h"
#include "structs/ewram.h"
#include "enemy_common.h"
#include "entity_common.h"
#include "hitbox.h"
#include "math_anim.h"
#include "oam.h"
#include "obj_palette.h"
#include "palette.h"
#include "data/data_118B48.h"
#include "data/data_4F1444.h"
#include "entity_hit.h"
#include "constants/hit_flags.h"

void Chronomage_UpdateWait(struct EwramData_EntityData *);
void Chronomage_UpdateCast(struct EwramData_EntityData *);
void Chronomage_UpdateEscape(struct EwramData_EntityData *);
void Chronomage_UpdateBestiaryPreview(struct EwramData_EntityData *);
void Chronomage_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit);

/* Chronomage affine casting effect. */

/* States of Chronomage (entity->state), named after the update function the dispatcher calls. */
enum {
    CHRONOMAGE_STATE_WAIT = 0,
    CHRONOMAGE_STATE_CAST = 1,
    CHRONOMAGE_STATE_ESCAPE = 2,
    CHRONOMAGE_STATE_DEATH = 3,
    CHRONOMAGE_STATE_BESTIARY_PREVIEW = 4,
};

/* States of ChronomageCastEffect (entity->state). */
enum {
    CHRONOMAGE_CAST_EFFECT_STATE_INIT = 0,
    CHRONOMAGE_CAST_EFFECT_STATE_GROW = 1,
    CHRONOMAGE_CAST_EFFECT_STATE_HOLD = 2,
    CHRONOMAGE_CAST_EFFECT_STATE_SHRINK = 3,
    CHRONOMAGE_CAST_EFFECT_STATE_DELETE = 4,
};

/* entity->subState of Chronomage_UpdateCast */
enum {
    CHRONOMAGE_CAST_START = 0,
    CHRONOMAGE_CAST_RAISE = 1,
    CHRONOMAGE_CAST_START_STOP = 2,
    CHRONOMAGE_CAST_CHARGE = 3,
    CHRONOMAGE_CAST_STOP_TIME = 4,
    CHRONOMAGE_CAST_JUMP_ROOM = 5,
    CHRONOMAGE_CAST_RESTORE = 6,
    CHRONOMAGE_CAST_WAIT = 7,
};

/* entity->subState of Chronomage_UpdateEscape */
enum {
    CHRONOMAGE_ESCAPE_START = 0,
    CHRONOMAGE_ESCAPE_TURN = 1,
    CHRONOMAGE_ESCAPE_START_RUN = 2,
    CHRONOMAGE_ESCAPE_RUN = 3,
};

/* entity->subState of Chronomage_UpdateBestiaryPreview */
enum {
    CHRONOMAGE_PREVIEW_START = 0,
    CHRONOMAGE_PREVIEW_WAIT = 1,
    CHRONOMAGE_PREVIEW_RAISE = 2,
    CHRONOMAGE_PREVIEW_HOLD = 3,
};

/**
 * @brief Allocate an affine sprite, grow its scale, hold for 32 updates, then
 * shrink and release it. Allocation failure removes the effect.
 */
void ChronomageCastEffect_Update(struct EwramData_EntityData *entity)
{
    u16 affine;
    switch (entity->state)
    {
    case CHRONOMAGE_CAST_EFFECT_STATE_INIT:
        if (!Entity_LoadGraphics(entity, sChronomageGfx, sChronomagePalette, 0, sChronomageSpriteSheet))
        {
            EntityDelete(entity);
            return;
        }
        affine = ObjAffine_Alloc(1);
        if ((s16)affine < 0)
        {
            EntityDelete(entity);
            return;
        }
        entity->affineIndex = affine;
        entity->affine = 1;
        entity->spriteLayer = 0x12;
        Anim_StartIndexed(entity, 6, 0, 0);
        Anim_Update(entity);
        entity->state = CHRONOMAGE_CAST_EFFECT_STATE_GROW;
        /* fall through */
    case CHRONOMAGE_CAST_EFFECT_STATE_GROW:
        if ((s32)entity->ext.chronomageCast.scale <= 0xFFFF) entity->ext.chronomageCast.scale += 0x1000;
        else
        {
            entity->state = CHRONOMAGE_CAST_EFFECT_STATE_HOLD;
            entity->timer = 0x20;
        }
        break;
    case CHRONOMAGE_CAST_EFFECT_STATE_HOLD:
        if (entity->timer != 0) entity->timer--;
        else entity->state = CHRONOMAGE_CAST_EFFECT_STATE_SHRINK;
        break;
    case CHRONOMAGE_CAST_EFFECT_STATE_SHRINK:
        if ((s32)entity->ext.chronomageCast.scale > 0)
        {
            entity->ext.chronomageCast.scale -= 0x2000;
            break;
        }
        /* fall through */
    case CHRONOMAGE_CAST_EFFECT_STATE_DELETE:
        if (entity->affine) ObjAffine_Free(entity->affineIndex);
        EntityDelete(entity);
        return;
    }
    ObjAffine_Set(0, entity->ext.chronomageCast.scale, entity->ext.chronomageCast.scale, 0, 0, entity->affineIndex);
}

/* Chronomage waiting-state transitions. */
#define ABS_CHRONOMAGE(v) ((v) < 0 ? -(v) : (v))

/**
 * @brief Wait state (0): enter escape while the global stop timer is active;
 * otherwise begin casting on player proximity or a player attack or soul.
 */
void Chronomage_UpdateWait(struct EwramData_EntityData *entity)
{
    s32 playerX = (s16)gEwramData->playerState.player->posX.part16.integer;
    s16 distance;
    if (playerX - (s16)entity->posX.part16.integer < 0) distance = (u16)entity->posX.part16.integer - playerX;
    else distance = playerX - entity->posX.part16.integer;
    if (gEwramData->gameState.timeStopTimer != 0)
    {
        entity->state = CHRONOMAGE_STATE_ESCAPE;
        entity->stage = 0;
        entity->subState = 0;
    }
    else if (distance <= 0x6F || (gEwramData->playerState.player->ext.player.actionFlags & (PLAYER_ACTION_ANY_ATTACK
        | PLAYER_ACTION_BLUE_SOUL)))
    {
        entity->state = CHRONOMAGE_STATE_CAST;
        entity->stage = 0;
        entity->subState = 0;
    }
}

/**
 * @brief Cast state (1): sequence animations, sound and palette changes. Branch
 * on the global stop timer and Player_HasAbilityOneBased(6); either start the
 * transition through RoomJump_SetDestination or spawn the affine effect and
 * escape. The meaning of the player flags and transition data remains
 * unresolved.
 */
void Chronomage_UpdateCast(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *effect;
    switch (entity->subState)
    {
    case CHRONOMAGE_CAST_START:
        if (gEwramData->playerState.player->ext.player.actionFlags & (PLAYER_ACTION_ANY_ATTACK | PLAYER_ACTION_BLUE_SOUL))
        {
            entity->subState = CHRONOMAGE_CAST_START_STOP;
            break;
        }
        Anim_StartIndexed(entity, 1, 0, 0);
        entity->subState = CHRONOMAGE_CAST_RAISE;
        /* fall through */
    case CHRONOMAGE_CAST_RAISE:
        if (entity->animFlags & ANIM_FLAG_FINISHED) entity->subState = CHRONOMAGE_CAST_START_STOP;
        break;
    case CHRONOMAGE_CAST_START_STOP:
        Anim_StartIndexed(entity, 3, 0, 0);
        entity->subState = CHRONOMAGE_CAST_CHARGE;
        entity->timer = 0x18;
        break;
    case CHRONOMAGE_CAST_CHARGE:
        if (entity->timer != 0)
        {
            if (--entity->timer == 8) PlaySong(0xEC);
        }
        else
        {
            entity->timer = 0;
            entity->subState = CHRONOMAGE_CAST_STOP_TIME;
        }
        break;
    case CHRONOMAGE_CAST_STOP_TIME:
    {
        s32 stopped = gEwramData->gameState.timeStopTimer;

        if (stopped == 0)
        {
            gEwramData->paletteInvert = entity->timer << 12;
            if (entity->timer <= 0xF)
            {
                entity->timer++;
                break;
            }
        }
        if (stopped != 0 || Player_HasAbilityOneBased(6))
        {
            BgPalette_StartColorFade(0x1F, 0x1F, 0x1F, 0x8000, 0x10000, 0x10);
            entity->subState = CHRONOMAGE_CAST_RESTORE;
        }
        else
        {
            entity->subState = CHRONOMAGE_CAST_JUMP_ROOM;
            Game_SetMenusEnabled(0);
        }
        break;
    }
    case CHRONOMAGE_CAST_JUMP_ROOM:
        RoomJump_SetDestination(&sChronomageDestinationRoom, 0, 0x100, 0x20, 0x70);
        RoomJump_Begin(&gEwramData->gameState);
        break;
    case CHRONOMAGE_CAST_RESTORE:
        gEwramData->paletteInvert = 1;
        if (!(entity->animFlags & ANIM_FLAG_FINISHED)) break;
        effect = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, ChronomageCastEffect_Update);
        if (effect != NULL)
        {
            effect->posX.part16.integer = entity->posX.part16.integer;
            effect->posY.part16.integer = (u16)entity->posY.part16.integer - 0x20;
            effect->scrollWithBg = 1;
        }
        entity->subState = CHRONOMAGE_CAST_WAIT;
        entity->timer = 0x30;
        /* fall through */
    case CHRONOMAGE_CAST_WAIT:
        if (entity->timer != 0) entity->timer--;
        else
        {
            entity->state = CHRONOMAGE_STATE_ESCAPE;
            entity->stage = 0;
            entity->subState = 0;
        }
        break;
    }
}

/**
 * @brief Escape state (2): disable hit flag 4, animate and accelerate away
 * from the target, jumping at terrain obstacles. Request deletion offscreen.
 */
void Chronomage_UpdateEscape(struct EwramData_EntityData *entity)
{
    s32 speed;
    s32 flags;
    switch (entity->subState)
    {
    case CHRONOMAGE_ESCAPE_START:
        entity->hit.flags &= ~HIT_NO_DAMAGE;
        Anim_StartIndexed(entity, 1, 0, 0);
        entity->subState = CHRONOMAGE_ESCAPE_TURN;
        /* fall through */
    case CHRONOMAGE_ESCAPE_TURN:
        if (entity->animFlags & ANIM_FLAG_FINISHED) entity->subState = CHRONOMAGE_ESCAPE_START_RUN;
        break;
    case CHRONOMAGE_ESCAPE_START_RUN:
        entity->flipX = 0;
        entity->accelY.whole = Q16(0.125);
        if (Target_GetX(entity) > entity->posX.whole) Anim_StartIndexed(entity, 4, 0, 1);
        else Anim_StartIndexed(entity, 5, 0, 1);
        entity->subState = CHRONOMAGE_ESCAPE_RUN;
        /* fall through */
    case CHRONOMAGE_ESCAPE_RUN:
        if ((s32)entity->ext.chronomage.escapeSpeed <= 0x2FFFF) entity->ext.chronomage.escapeSpeed += 0x2000;
        if (entity->animScriptIndex == 4) { speed = entity->ext.chronomage.escapeSpeed; speed = -speed; }
        else speed = entity->ext.chronomage.escapeSpeed;
        flags = Entity_Walk(entity, speed, sChronomageWalkProfile, 2);
        if ((flags & 8) && (flags & 3)) entity->velY.whole -= Q16(3);
        break;
    }
    if (EntityIsOutsideScreen(entity, 3)) entity->deleteRequested = 1;
}

/**
 * @brief Bestiary state (4): wait 128 updates, then sequence animations 1
 * and 2. Updates the animation internally.
 */
void Chronomage_UpdateBestiaryPreview(struct EwramData_EntityData *entity)
{
    switch (entity->subState)
    {
    case CHRONOMAGE_PREVIEW_START:
        Anim_StartIndexed(entity, 0, 0, 1);
        entity->subState = CHRONOMAGE_PREVIEW_WAIT;
        entity->timer = 0x80;
        break;
    case CHRONOMAGE_PREVIEW_WAIT:
        if (entity->timer != 0) entity->timer--;
        else
        {
            Anim_StartIndexed(entity, 1, 0, 0);
            entity->subState = CHRONOMAGE_PREVIEW_RAISE;
        }
        break;
    case CHRONOMAGE_PREVIEW_RAISE:
        if (entity->animFlags & ANIM_FLAG_FINISHED)
        {
            Anim_StartIndexed(entity, 2, 0, 0);
            entity->subState = CHRONOMAGE_PREVIEW_HOLD;
        }
        break;
    }
    Anim_Update(entity);
}

void EnemyChronomageCreate(struct EwramData_EntityData *entity)
{
    if (!Entity_LoadGraphics(entity, sChronomageGfx, sChronomagePalette, 0, sChronomageSpriteSheet))
    {
        EntityDelete(entity);
        return;
    }
    Enemy_ResetFromTemplate(entity);
    entity->spriteLayer = 0x13;
    Anim_StartIndexed(entity, 0, 0, 1);
    Anim_Update(entity);
    if (gEwramData->gameState.bestiaryPreview) entity->state = CHRONOMAGE_STATE_BESTIARY_PREVIEW;
    else
    {
        Hit_Enable(entity, 8, Enemy_OnContact, Chronomage_OnHit);
        HitBox_SetBodyRaw(entity, HITBOX(-4, -32, 8, 32));
        HitBox_SetAttackRaw(entity, HITBOX(-4, -32, 8, 32));
        entity->hit.flags |= HIT_NO_DAMAGE;
        Entity_SnapToGround(entity);
        entity->posY.part16.integer++;
        entity->scrollWithBg = 1;
        entity->state = CHRONOMAGE_STATE_WAIT;
    }
}

/* Death: start the fragment animation, then report 1 once it has finished. */
static inline s32 Chronomage_UpdateDeath(struct EwramData_EntityData *entity)
{
    switch (entity->subState)
    {
    case 0:
        Anim_StartIndexed(entity, 1, 0, 0);
        entity->subState = 1;
        entity->timer = 0x28;
        break;
    case 1:
        Enemy_UpdateFragmentDeath(entity);
        if (entity->animFlags & ANIM_FLAG_FINISHED)
            return 1;
        break;
    }
    return 0;
}

void EnemyChronomageUpdate(struct EwramData_EntityData *entity)
{
    struct HitResult result;
    if (entity->state != CHRONOMAGE_STATE_DEATH) Enemy_UpdateHitFlash(entity);
    switch (entity->state)
    {
    case CHRONOMAGE_STATE_WAIT: Chronomage_UpdateWait(entity); break;
    case CHRONOMAGE_STATE_CAST: Chronomage_UpdateCast(entity); break;
    case CHRONOMAGE_STATE_ESCAPE: Chronomage_UpdateEscape(entity); break;
    case CHRONOMAGE_STATE_DEATH:
        if (Chronomage_UpdateDeath(entity))
        {
            EntityDelete(entity);
            return;
        }
        break;
    case CHRONOMAGE_STATE_BESTIARY_PREVIEW:
        Chronomage_UpdateBestiaryPreview(entity);
        return;
    }
    if (entity->state != CHRONOMAGE_STATE_DEATH) Hit_CheckWithPlayer(&result, entity);
    Anim_Update(entity);
}

/**
 * @brief Apply enemy damage; on defeat drop rewards, restore the palette and
 * enter death CHRONOMAGE_STATE_DEATH with the substate counters reset. Same as
 * SkullMillioneFamily_OnHit.
 */
void Chronomage_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit)
{
    if (Enemy_TakeDamage(entity, attacker, hit))
    {
        Enemy_DropRewards(entity);
        entity->palette = entity->basePalette;
        entity->state = CHRONOMAGE_STATE_DEATH;
        entity->stage = 0;
        entity->subState = 0;
    }
}
