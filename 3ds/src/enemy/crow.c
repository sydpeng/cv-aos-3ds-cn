/*
 * Blue Crow and Red Crow.
 */
#include "core.h"
#include "graphics.h"
#include "structs/ewram.h"
#include "sound.h"
#include "player_core.h"
#include "enemy_common.h"
#include "entity_common.h"
#include "entity_motion.h"
#include "math_anim.h"
#include "obj_gfx.h"
#include "obj_palette.h"
#include "data/data_118B48.h"
#include "entity_util.h"
#include "hitbox.h"
#include "entity_hit.h"


void BlueCrow_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit);
void BlueCrow_SpawnDeathParts(struct EwramData_EntityData *entity);
void BlueCrowDeathPart_Update(struct EwramData_EntityData *entity);
void BlueCrow_UpdateBestiaryPreview(struct EwramData_EntityData *entity);
void RedCrow_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit);
void RedCrow_SpawnDeathParts(struct EwramData_EntityData *entity);
void RedCrowDeathPart_Update(struct EwramData_EntityData *entity);
void RedCrow_UpdateBestiaryPreview(struct EwramData_EntityData *entity);
void RedCrow_UpdateDeath(struct EwramData_EntityData *entity);

/* States of BlueCrow (entity->state). */
enum {
    BLUE_CROW_STATE_FLIGHT = 1,
    BLUE_CROW_STATE_DEATH = 2,
    BLUE_CROW_STATE_PREVIEW = 3,
};

/* entity->subState of BlueCrow_UpdateMovement */
enum {
    BLUE_CROW_FLIGHT_START = 0,
    BLUE_CROW_FLIGHT_PERCH = 1,
    BLUE_CROW_FLIGHT_DIVE = 2,
    BLUE_CROW_FLIGHT_HOVER = 3,
};

/* entity->subState of BlueCrow_UpdateDeath */
enum {
    BLUE_CROW_DEATH_START = 0,
    BLUE_CROW_DEATH_FALL = 1,
};

/* States of RedCrow (entity->state). */
enum {
    RED_CROW_STATE_FLIGHT = 1,
    RED_CROW_STATE_DEATH = 2,
    RED_CROW_STATE_PREVIEW = 3,
};

/* entity->subState of RedCrow_UpdateMovement */
enum {
    RED_CROW_FLIGHT_START = 0,
    RED_CROW_FLIGHT_PERCH = 1,
    RED_CROW_FLIGHT_DIVE = 2,
    RED_CROW_FLIGHT_HOVER = 3,
    RED_CROW_FLIGHT_RETURN = 4,
};

/* entity->subState of RedCrow_UpdateDeath */
enum {
    RED_CROW_DEATH_START = 0,
    RED_CROW_DEATH_FALL = 1,
};

/**
 * @brief C9A6C | Blue Crow create: load the graphics (delete the enemy when
 * that fails), start the animation, layer 3, BLUE_CROW_STATE_FLIGHT, hit boxes; BLUE_CROW_STATE_PREVIEW
 * instead when bestiaryPreview is set.
 */
void EnemyBlueCrowCreate(struct EwramData_EntityData *entity)
{
    u8 *palette = sBlueCrowRedCrowPalette;
    u8 *sheet = sBlueCrowRedCrowSpriteSheet;

    if (!Entity_LoadGraphics(entity, sBlueCrowRedCrowGfx, palette, 0, sheet))
    {
        EntityDelete(entity);
        return;
    }
    Anim_StartIndexed(entity, 0, 0, 1);
    Enemy_ResetFromTemplate(entity);
    entity->spriteLayer = 3;
    entity->state = BLUE_CROW_STATE_FLIGHT;
    entity->stage = 0;
    entity->subState = 0;
    if (gEwramData->gameState.bestiaryPreview)
    {
        entity->state = BLUE_CROW_STATE_PREVIEW;
        entity->stage = 0;
        entity->subState = 0;
        return;
    }
    Entity_EnableBoxes(entity, Enemy_OnContact, BlueCrow_OnHit);
}

/* Blue Crow flight and attack states. */

#define ABS(x) ((x) < 0 ? -(x) : (x))
#define ANIM(e,n,loop) do { if ((e)->animScriptIndex != (n)) Anim_StartIndexed((e),(n),0,(loop)); } while (0)

/**
 * @brief Alive movement: activate near the target, manage flight substates and
 * aim at a point above and beside the player.
 */
void BlueCrow_UpdateMovement(struct EwramData_EntityData *entity)
{
    struct BgLayerState *bg = &gEwramData->bgInfo[1];
    s32 targetX = Target_GetX(entity) + bg->xPos.whole;
    s32 targetY = Target_GetY(entity) + bg->yPos.whole - 0x2A0000;
    s32 zero = 0;

    switch (entity->subState)
    {
        case BLUE_CROW_FLIGHT_START:
            entity->ext.blueCrow.unusedDiveCount = zero;
            Entity_FaceTarget(entity);
            ANIM(entity, 0, 1);
            entity->subState = BLUE_CROW_FLIGHT_PERCH;
            entity->stage = zero;
            entity->timer = zero;
        case BLUE_CROW_FLIGHT_PERCH:
            if (Entity_IsTargetWithinRange(entity, 0x3C0000))
            {
                entity->subState = BLUE_CROW_FLIGHT_HOVER;
                entity->stage = 0;
                PlaySong(0x8B);
            }
            break;
        case BLUE_CROW_FLIGHT_DIVE:
            switch (entity->stage)
            {
                case 0:
                    ANIM(entity, 1, 1);
                    if (!entity->flipX)
                    {
                        entity->velX.whole = -ABS(entity->velX.whole);
                        entity->accelX.whole = -ABS(entity->accelX.whole);
                    }
                    {
                        s32 duration = entity->velY.whole / entity->accelY.whole;
                        entity->timer = ABS(duration) * 2;
                    }
                    entity->stage++;
                case 1:
                    Entity_FaceTarget(entity);
                    if (Entity_AimVelocityAtPoint(entity, targetX, targetY, 0x18000))
                    {
                        entity->subState = BLUE_CROW_FLIGHT_HOVER;
                        entity->stage = 0;
                    }
                    break;
            }
            break;
        case BLUE_CROW_FLIGHT_HOVER:
            Entity_FaceTarget(entity);
            switch (entity->stage)
            {
                case 0:
                    entity->ext.blueCrow.unusedDiveCount++;
                    ANIM(entity, 2, 1);
                    entity->accelX.whole = zero;
                    entity->velX.whole = zero;
                    entity->accelY.whole = zero;
                    entity->velY.whole = zero;
                    entity->timer = 0x20;
                    entity->stage++;
                case 1:
                    if (--entity->timer == 0xFF)
                        entity->stage++;
                    break;
                case 2:
                    if (ABS(Entity_GetTargetOffsetX(entity)) > 0x480000 && ABS(Entity_GetTargetOffsetY(entity)) > 0x100000)
                        entity->stage++;
                    break;
                case 3:
                    if (entity->animScriptIndex != 1)
                        Anim_StartIndexed(entity, 1, 0, 1);
                    zero = -0x200000;
                    if (gEwramData->playerState.player->flipX)
                        zero = -zero;
                    if (Entity_AimVelocityAtPoint(entity, targetX + zero, targetY, 0x1A000))
                    {
                        if (entity->animScriptIndex != 2)
                            Anim_StartIndexed(entity, 2, 0, 1);
                        entity->accelX.whole = 0;
                        entity->velX.whole = 0;
                        entity->accelY.whole = 0;
                        entity->velY.whole = 0;
                        entity->stage--;
                    }
                    break;
            }
            break;
    }
    entity->posX.whole += entity->velX.whole;
    entity->posY.whole += entity->velY.whole;
    entity->velX.whole += entity->accelX.whole;
    entity->velY.whole += entity->accelY.whole;
}

/**
 * @brief Death state (2): spawn two parts, drop rewards and fall with
 * hit/fragment effects. Restore the palette and update animation internally.
 */
void BlueCrow_UpdateDeath(struct EwramData_EntityData *entity)
{
    switch (entity->subState)
    {
        case BLUE_CROW_DEATH_START:
            PlaySong(0x72);
            BlueCrow_SpawnDeathParts(entity);
            if (entity->animScriptIndex != 3)
                Anim_StartIndexed(entity, 3, 0, 0);
            entity->accelX.whole = 0;
            entity->velX.whole = 0;
            entity->accelY.whole = 0;
            entity->velY.whole = Q16(0.5);
            entity->palette = entity->basePalette;
            entity->timer = 0x40;
            entity->subState = BLUE_CROW_DEATH_FALL;
            entity->stage = 0;
            Enemy_DropRewards(entity);
            HitEffect_Spawn((s16)entity->posX.part16.integer, entity->posY.part16.integer, 1);
        case BLUE_CROW_DEATH_FALL:
            entity->posY.whole += entity->velY.whole;
            if ((entity->timer % 16) == 0)
                HitEffect_Spawn((s16)entity->posX.part16.integer, entity->posY.part16.integer + 4, 1);
            Enemy_UpdateFragmentDeathWithSpread(entity, 6, 0x80000, 0x80000);
            Anim_Update(entity);
            break;
    }
}

/**
 * @brief Spawn two frame-8 death parts at opposite offsets, copying the
 * owner palette and selecting mirrored movement by index.
 */
void BlueCrow_SpawnDeathParts(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *child;
    s32 i;

    for (i = 0; i <= 1; i++)
    {
        child = EntityCreateInRange(ENTITY_SLOT_OBJECT_FIRST, ENTITY_SLOT_OBJECT_LAST, BlueCrowDeathPart_Update);
        if (child == NULL)
            continue;
        if (i == 0)
        {
            child->posX.part16.integer = entity->posX.part16.integer + 8;
            child->posY.part16.integer = entity->posY.part16.integer + 4;
        }
        else
        {
            child->posX.part16.integer = entity->posX.part16.integer - 8;
            child->posY.part16.integer = entity->posY.part16.integer - 4;
        }
        child->spriteLayer = entity->spriteLayer - 1;
        child->scrollWithBg = 1;
        Sprite_Attach(child, sBlueCrowRedCrowSpriteSheet, ObjGfx_Find(sBlueCrowRedCrowGfx), entity->basePalette);
        child->animFrame = 8;
        child->drawFunc = Sprite_DrawEntity;
        child->spawnParam0 = i;
    }
}

/**
 * @brief Move a mirrored death part with horizontal acceleration, blink from
 * the timer bit, then request deletion after two countdowns. Exact visual
 * unresolved.
 */
void BlueCrowDeathPart_Update(struct EwramData_EntityData *entity)
{
    switch (entity->state)
    {
        case 0:
            entity->velX.whole = Q16(0.25);
            entity->velY.whole = Q16(0.125);
            entity->accelX.whole = -0x300;
            if (entity->spawnParam0 != 0)
            {
                entity->velX.whole = -entity->velX.whole;
                entity->accelX.whole = -entity->accelX.whole;
                entity->flipX = 1;
            }
            entity->timer = 0x30;
            entity->state++;
        case 1:
            if ((u8)--entity->timer == 0xFF)
            {
                entity->objMode = 1;
                entity->timer = 0x18;
                entity->state++;
            }
            break;
        case 2:
            if ((u8)--entity->timer == 0xFF)
                entity->deleteRequested = 1;
            break;
    }
    entity->posX.whole += entity->velX.whole;
    entity->posY.whole += entity->velY.whole;
    entity->velX.whole += entity->accelX.whole;
    entity->velY.whole += entity->accelY.whole;
    entity->hidden = entity->timer % 2;
}

/**
 * @brief C9FA4 | Blue Crow update: BLUE_CROW_STATE_PREVIEW -> BlueCrow_UpdateBestiaryPreview,
 * BLUE_CROW_STATE_DEATH -> BlueCrow_UpdateDeath, otherwise the normal behaviour
 * (BlueCrow_UpdateMovement) unless Enemy_IsStunned says otherwise.
 */
void EnemyBlueCrowUpdate(struct EwramData_EntityData *entity)
{
    struct HitResult result;

    if (entity->state == BLUE_CROW_STATE_PREVIEW)
    {
        BlueCrow_UpdateBestiaryPreview(entity);
    }
    else if (entity->state == BLUE_CROW_STATE_DEATH)
    {
        BlueCrow_UpdateDeath(entity);
    }
    else
    {
        Player_TrackEntity(entity);
        if (Enemy_IsStunned(entity))
        {
            Hit_CheckWithPlayer(&result, entity);
        }
        else
        {
            BlueCrow_UpdateMovement(entity);
            Entity_AnimateWithBoxes(entity);
            Hit_CheckWithPlayer(&result, entity);
        }
    }
}

/**
 * @brief Bestiary state (3): select animation 0 once and update it.
 */
void BlueCrow_UpdateBestiaryPreview(struct EwramData_EntityData *entity)
{
    if (entity->subState == 0)
    {
        if (entity->animScriptIndex != 0)
            Anim_StartIndexed(entity, 0, 0, 1);
        entity->subState++;
    }
    Anim_Update(entity);
}

/**
 * @brief Apply enemy damage; on defeat enter death BLUE_CROW_STATE_DEATH with the
 * substate counters reset. The death helper owns reward drops.
 */
void BlueCrow_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit)
{
    if (Enemy_TakeDamage(entity, attacker, hit))
    {
        entity->state = BLUE_CROW_STATE_DEATH;
        entity->stage = 0;
        entity->subState = 0;
    }
}

/**
 * @brief CA04C | Red Crow create: like EnemyBlueCrowCreate, but palette
 * argument 1 for Entity_LoadGraphics.
 */
void EnemyRedCrowCreate(struct EwramData_EntityData *entity)
{
    u8 *palette = sBlueCrowRedCrowPalette;
    u8 *sheet = sBlueCrowRedCrowSpriteSheet;

    if (!Entity_LoadGraphics(entity, sBlueCrowRedCrowGfx, palette, 1, sheet))
    {
        EntityDelete(entity);
        return;
    }
    Anim_StartIndexed(entity, 0, 0, 1);
    Enemy_ResetFromTemplate(entity);
    entity->spriteLayer = 3;
    entity->state = RED_CROW_STATE_FLIGHT;
    entity->stage = 0;
    entity->subState = 0;
    if (gEwramData->gameState.bestiaryPreview)
    {
        entity->state = RED_CROW_STATE_PREVIEW;
        entity->stage = 0;
        entity->subState = 0;
        return;
    }
    Entity_EnableBoxes(entity, Enemy_OnContact, RedCrow_OnHit);
}

/**
 * @brief Alive movement: activate near the target, alternate timed waits
 * and accelerating flight, optionally play a reset animation when out
 * of range. Preserve facing changes and timer-underflow completion.
 */
void RedCrow_UpdateMovement(struct EwramData_EntityData *entity)
{
    switch (entity->subState)
    {
        case RED_CROW_FLIGHT_START:
            entity->ext.redCrow.phase = 0;
            Entity_FaceTarget(entity);
            ANIM(entity, 0, 1);
            entity->subState = RED_CROW_FLIGHT_PERCH;
            entity->stage = 0;
            entity->timer = 0;
        case RED_CROW_FLIGHT_PERCH:
            if (Entity_IsTargetWithinRange(entity, 0x3C0000))
            {
                entity->subState = RED_CROW_FLIGHT_HOVER;
                entity->stage = 0;
            }
            break;
        case RED_CROW_FLIGHT_DIVE:
            switch (entity->stage)
            {
                case 0:
                    ANIM(entity, 1, 1);
                    entity->velX.whole = Q16(0.5);
                    entity->velY.whole = Q16(2);
                    entity->accelX.whole = 0x1000;
                    entity->accelY.whole = -0x1000;
                    if (!entity->flipX)
                    {
                        entity->velX.whole = -entity->velX.whole;
                        entity->accelX.whole = -entity->accelX.whole;
                    }
                    {
                        s32 duration = entity->velY.whole / entity->accelY.whole;
                        entity->timer = ABS(duration) * 2;
                    }
                    entity->stage++;
                    PlaySong(0x8B);
                case 1:
                    if (--entity->timer == 0xFF)
                    {
                        entity->subState = RED_CROW_FLIGHT_HOVER;
                        entity->stage = 0;
                    }
                    break;
            }
            break;
        case RED_CROW_FLIGHT_HOVER:
            switch (entity->stage)
            {
                case 0:
                    entity->ext.redCrow.phase++;
                    ANIM(entity, 2, 1);
                    entity->accelX.whole = 0;
                    entity->velX.whole = 0;
                    entity->accelY.whole = 0;
                    entity->velY.whole = 0;
                    entity->timer = 0x80;
                    entity->stage++;
                case 1:
                    if (entity->timer == 0x40)
                    {
                        if (entity->ext.redCrow.phase & 1)
                            Entity_FaceTarget(entity);
                        else
                            entity->flipX = 1 - entity->flipX;
                    }
                    if (--entity->timer == 0xFF)
                    {
                        entity->subState = RED_CROW_FLIGHT_DIVE;
                        entity->stage = 0;
                        if ((entity->ext.redCrow.phase & 1) && entity->ext.redCrow.phase != 1)
                        {
                            s32 inRange = (s8)Entity_IsTargetWithinRange(entity, 0x780000);
                            if (inRange == 0)
                            {
                                entity->subState = RED_CROW_FLIGHT_RETURN;
                                entity->stage = inRange;
                                entity->animDone = 0;
                            }
                        }
                    }
                    break;
            }
            break;
        case RED_CROW_FLIGHT_RETURN:
            switch (entity->stage)
            {
                case 0:
                    if (entity->animDone)
                        entity->stage = 1;
                    break;
                case 1:
                    ANIM(entity, 4, 0);
                    entity->stage++;
                case 2:
                    if (entity->animDone)
                    {
                        entity->subState = RED_CROW_FLIGHT_START;
                        entity->stage = 0;
                    }
                    break;
            }
            break;
    }
    entity->posX.whole += entity->velX.whole;
    entity->posY.whole += entity->velY.whole;
    entity->velX.whole += entity->accelX.whole;
    entity->velY.whole += entity->accelY.whole;
}

/**
 * @brief Death state (2): spawn two parts, drop rewards and fall with
 * hit/fragment effects. Restore the palette and update animation internally.
 */
void RedCrow_UpdateDeath(struct EwramData_EntityData *entity)
{
    switch (entity->subState)
    {
        case RED_CROW_DEATH_START:
            PlaySong(0x72);
            RedCrow_SpawnDeathParts(entity);
            if (entity->animScriptIndex != 3)
                Anim_StartIndexed(entity, 3, 0, 0);
            entity->accelX.whole = 0;
            entity->velX.whole = 0;
            entity->accelY.whole = 0;
            entity->velY.whole = Q16(0.5);
            entity->palette = entity->basePalette;
            entity->timer = 0x40;
            entity->subState = RED_CROW_DEATH_FALL;
            entity->stage = 0;
            Enemy_DropRewards(entity);
            HitEffect_Spawn((s16)entity->posX.part16.integer, entity->posY.part16.integer, 1);
        case RED_CROW_DEATH_FALL:
            entity->posY.whole += entity->velY.whole;
            if ((entity->timer % 16) == 0)
                HitEffect_Spawn((s16)entity->posX.part16.integer, entity->posY.part16.integer + 4, 1);
            Enemy_UpdateFragmentDeathWithSpread(entity, 6, 0x80000, 0x80000);
            Anim_Update(entity);
            break;
    }
}

/**
 * @brief Spawn two frame-8 death parts at opposite offsets, copying the
 * owner palette and selecting mirrored movement by index.
 */
void RedCrow_SpawnDeathParts(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *child;
    s32 i;

    for (i = 0; i <= 1; i++)
    {
        child = EntityCreateInRange(ENTITY_SLOT_OBJECT_FIRST, ENTITY_SLOT_OBJECT_LAST, RedCrowDeathPart_Update);
        if (child == NULL)
            continue;
        if (i == 0)
        {
            child->posX.part16.integer = entity->posX.part16.integer + 8;
            child->posY.part16.integer = entity->posY.part16.integer + 4;
        }
        else
        {
            child->posX.part16.integer = entity->posX.part16.integer - 8;
            child->posY.part16.integer = entity->posY.part16.integer - 4;
        }
        child->spriteLayer = entity->spriteLayer - 1;
        child->scrollWithBg = 1;
        Sprite_Attach(child, sBlueCrowRedCrowSpriteSheet, ObjGfx_Find(sBlueCrowRedCrowGfx), entity->basePalette);
        child->animFrame = 8;
        child->drawFunc = Sprite_DrawEntity;
        child->spawnParam0 = i;
    }
}

/**
 * @brief Move a mirrored death part with horizontal acceleration, blink from
 * the timer bit, then request deletion after two countdowns. Exact visual
 * unresolved.
 */
void RedCrowDeathPart_Update(struct EwramData_EntityData *entity)
{
    switch (entity->state)
    {
        case 0:
            entity->velX.whole = Q16(0.25);
            entity->velY.whole = Q16(0.125);
            entity->accelX.whole = -0x300;
            if (entity->spawnParam0 != 0)
            {
                entity->velX.whole = -entity->velX.whole;
                entity->accelX.whole = -entity->accelX.whole;
                entity->flipX = 1;
            }
            entity->timer = 0x30;
            entity->state++;
        case 1:
            if ((u8)--entity->timer == 0xFF)
            {
                entity->objMode = 1;
                entity->timer = 0x18;
                entity->state++;
            }
            break;
        case 2:
            if ((u8)--entity->timer == 0xFF)
                entity->deleteRequested = 1;
            break;
    }
    entity->posX.whole += entity->velX.whole;
    entity->posY.whole += entity->velY.whole;
    entity->velX.whole += entity->accelX.whole;
    entity->velY.whole += entity->accelY.whole;
    entity->hidden = entity->timer % 2;
}

/**
 * @brief CA544 | Same as EnemyBlueCrowUpdate.
 */
void EnemyRedCrowUpdate(struct EwramData_EntityData *entity)
{
    struct HitResult result;

    if (entity->state == RED_CROW_STATE_PREVIEW)
    {
        RedCrow_UpdateBestiaryPreview(entity);
    }
    else if (entity->state == RED_CROW_STATE_DEATH)
    {
        RedCrow_UpdateDeath(entity);
    }
    else
    {
        Player_TrackEntity(entity);
        if (Enemy_IsStunned(entity))
        {
            Hit_CheckWithPlayer(&result, entity);
        }
        else
        {
            RedCrow_UpdateMovement(entity);
            Entity_AnimateWithBoxes(entity);
            Hit_CheckWithPlayer(&result, entity);
        }
    }
}

/**
 * @brief Bestiary state (3): select animation 0 once and update it.
 */
void RedCrow_UpdateBestiaryPreview(struct EwramData_EntityData *entity)
{
    if (entity->subState == 0)
    {
        if (entity->animScriptIndex != 0)
            Anim_StartIndexed(entity, 0, 0, 1);
        entity->subState++;
    }
    Anim_Update(entity);
}

/**
 * @brief Apply enemy damage; on defeat enter death RED_CROW_STATE_DEATH with the
 * substate counters reset. The death helper owns reward drops.
 */
void RedCrow_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit)
{
    if (Enemy_TakeDamage(entity, attacker, hit))
    {
        entity->state = RED_CROW_STATE_DEATH;
        entity->stage = 0;
        entity->subState = 0;
    }
}
