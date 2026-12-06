/*
 * Ukoback.
 * Built without -f2003-patch (the Ukoback animation / contact file needs it off; the rest compiles the same either way).
 */
#include "ukoback.h"
#include "bg_and_collision.h"
#include "core.h"
#include "player_core.h"
#include "graphics.h"
#include "structs/ewram.h"
#include "enemy_common.h"
#include "entity_common.h"
#include "hitbox.h"
#include "math_anim.h"
#include "nemesis.h"
#include "oam.h"
#include "obj_gfx.h"
#include "obj_palette.h"
#include "data/data_118B48.h"
#include "math_inline.h"
#include "damage_numbers.h"
#include "sound.h"
#include "entity_hit.h"
#include "entity_motion.h"

s32 Ukoback_SpawnFireball(struct EwramData_EntityData *entity);
s32 Ukoback_SpawnDeathPiece(struct EwramData_EntityData *entity);
void UkobackFireball_OnContact(struct EwramData_EntityData *entity);
void UkobackFireball_OnHit(struct EwramData_EntityData *entity);
void UkobackSparkle_Update(struct EwramData_EntityData *entity);
void Ukoback_UpdateBestiaryPreview(struct EwramData_EntityData *entity);
void Nemesis_UpdateAppearance(struct EwramData_EntityData *entity);
s32 Nemesis_LoadGraphics(struct EwramData_EntityData *entity);

/* Ukoback flight: room-edge and tile collision, facing and timer updates. */

/* States of Ukoback (entity->state), named after the update function the dispatcher calls. */
enum {
    UKOBACK_STATE_FLIGHT = 0,
    UKOBACK_STATE_PREVIEW = 1,
    UKOBACK_STATE_DEATH = 255,
};

/* States of Nemesis (entity->state), named after the update function the dispatcher calls. */
enum {
    NEMESIS_STATE_APPEARANCE = 0,
    NEMESIS_STATE_POSITIONING = 1,
    NEMESIS_STATE_ATTACK_SELECTION = 2,
    NEMESIS_STATE_TURNING_ATTACK = 3,
    NEMESIS_STATE_SCRIPTED_ATTACK = 4,
    NEMESIS_STATE_SPIN_LUNGE = 5,
    NEMESIS_STATE_PARTNER_FLIGHT = 6,
    NEMESIS_STATE_PREVIEW = 7,
    NEMESIS_STATE_DEATH = 255,
};

/* States of UkobackFireball (entity->state). */
enum {
    UKOBACK_FIREBALL_STATE_DISSOLVE = 255,
};

/* States of UkobackPiece (entity->state). */
enum {
    UKOBACK_PIECE_STATE_INIT = 0,
    UKOBACK_PIECE_STATE_FALL = 1,
    UKOBACK_PIECE_STATE_DELETE = 2,
};

/* States of NemesisPartner (entity->state). */
enum {
    NEMESIS_PARTNER_STATE_HIDDEN = 0,
    NEMESIS_PARTNER_STATE_WAIT_APPEAR = 5,
};

/* 1 when the tile coordinate lies outside a room of the given size in
 * screens (one screen: single tiles, otherwise 32 tiles per screen). */
static inline s32 IsTileOutsideRoom(s32 tile, u8 screens, s32 single)
{
    s32 limit = single;

    if (screens != 1)
        limit = screens << 5;
    if (tile < 0)
        return 1;
    return tile >= limit;
}

/**
 * @brief Fly diagonally, bounce at room boundaries and collision probes, and
 * periodically spawn a fireball while fewer than eight are counted.
 */
void Ukoback_UpdateFlight(struct EwramData_EntityData *entity)
{
    u16 probe;
    u8 cells;
    /* Keep collision displacement in r2; the local sums below use r0. */
    register s32 push asm("r2"); /* FAKEMATCH: pinned register */
    s16 roomY;

    if (entity->ext.ukoback.attackTimer != 0)
        entity->ext.ukoback.attackTimer--;
    else
        entity->ext.ukoback.attackTimer = RandomNumberGenerator() % 360 + 80;
    switch (entity->subState)
    {
        case 0:
            entity->velX.whole = entity->velY.whole = Q16(0.75);
            if (Entity_GetTargetDistanceX(entity) > 0)
                entity->velX.whole = -entity->velX.whole;
            if (Entity_GetTargetDistanceY(entity) < 0)
                entity->velY.whole = -entity->velY.whole;
            entity->subState++;
        case 1:
            if (entity->velX.whole < 0)
                entity->flipX = 0;
            else
                entity->flipX = 1;

            probe = GetEntityRoomYPositionInteger(entity) + entity->velY.part16.integer;
            cells = gEwramData->bgInfo[1].pBgMetadata->widthCells;
            if (IsTileOutsideRoom(GetEntityRoomXPositionInteger(entity) / 8, cells, 30))
            {
                entity->velX.whole = -entity->velX.whole;
                entity->posX.whole += entity->velX.whole * 2;
            }
            else
            {
                push = Collision_GetPushRightFiltered(GetEntityRoomXPositionInteger(entity) - 8, (s16)probe, 1);
                if (push == 0)
                    push = Collision_GetPushLeftFiltered(GetEntityRoomXPositionInteger(entity) + 8, (s16)probe, 1);
                if (push != 0)
                {
                    { register s32 position asm("r0") = push + (u16)entity->posX.part16.integer; entity->posX.part16.integer = position; } /* FAKEMATCH: pinned register */
                    entity->velX.whole = -entity->velX.whole;
                }
            }

            probe = GetEntityRoomXPositionInteger(entity) + entity->velX.part16.integer;
            cells = gEwramData->bgInfo[1].pBgMetadata->heightCells;
            if (IsTileOutsideRoom(GetEntityRoomYPositionInteger(entity) / 8, cells, 26))
            {
                entity->velY.whole = -entity->velY.whole;
                entity->posY.whole += entity->velY.whole * 2;
            }
            else
            {
                roomY = GetEntityRoomYPositionInteger(entity);
                push = Collision_GetPushDownFiltered((s16)probe, roomY - 5, 1);
                if (push == 0)
                {
                    roomY = GetEntityRoomYPositionInteger(entity);
                    push = Collision_GetPushUpFiltered((s16)probe, roomY + 1, 1);
                }
                if (push != 0)
                {
                    { register s32 position asm("r0") = push + (u16)entity->posY.part16.integer; entity->posY.part16.integer = position; } /* FAKEMATCH: pinned register */
                    entity->velY.whole = -entity->velY.whole;
                }
            }
            break;
    }
    if (entity->ext.ukoback.attackTimer == 0 && entity->ext.ukoback.fireballCount <= 7
        && Ukoback_SpawnFireball(entity))
        entity->ext.ukoback.fireballCount++;
    entity->posX.whole += entity->velX.whole;
    entity->posY.whole += entity->velY.whole;
    entity->velX.whole += entity->accelX.whole;
    entity->velY.whole += entity->accelY.whole;
}

/**
 * @brief Drop rewards, spawn a falling piece and fall while running the
 * fragment-death effect; request deletion below Y 170.
 */
void Ukoback_UpdateDeath(struct EwramData_EntityData *entity)
{
    switch (entity->subState)
    {
        case 0:
            PlaySong(0x72);
            Enemy_DropRewards(entity);
            entity->palette = entity->basePalette;
            entity->timer = 50;
            entity->state = UKOBACK_STATE_DEATH;
            entity->subState++;
            entity->animFrame = 9;
            entity->velY.whole = Q16(0.5);
            Ukoback_SpawnDeathPiece(entity);
        case 1:
            entity->posY.whole += entity->velY.whole;
            if (entity->posY.part16.integer > 170)
                entity->deleteRequested = 1;
            break;
    }
    Enemy_UpdateFragmentDeathWithSpread(entity, 7, 0x100000, 0xC0000);
}

/**
 * @brief Initialize owner fields, graphics, collision callbacks and affine
 * scaling; return 0 if affine allocation fails, otherwise 1.
 */
s32 UkobackFireball_Initialize(struct EwramData_EntityData *entity, struct EwramData_EntityData *ukoback)
{
    void *palette = sUkobackPalette;
    void *sprite = sUkobackSpriteSheet;
    u8 *graphics = sUkobackGfx;
    s32 result = 1;
    s32 gfx;
    s32 slot;

    entity->scrollWithBg = 1;
    entity->spriteLayer = ukoback->spriteLayer + 2;
    entity->timer = 0;
    entity->attack = ukoback->attack;
    entity->hp = ukoback->hp;
    entity->ext.ukobackFireball.scaleX = 0x10000;
    entity->ext.ukobackFireball.scaleY = 0x10000;
    entity->ext.ukobackFireball.frame = 0;
    entity->basePalette = ObjPalette_FindOrLoad(palette);
    entity->ext.ukobackFireball.ownerIndex = ENTITY_INDEX_PAIR(ukoback);
    entity->posX.whole = ukoback->posX.whole;
    entity->posY.whole = ukoback->posY.whole;
    entity->velX.whole = 0;
    entity->accelX.whole = -0x100;
    entity->velY.whole = 0;
    entity->accelY.whole = -0x100;
    gfx = ObjGfx_Find(graphics);
    Sprite_Attach(entity, sprite, gfx, (s8)ObjPalette_FindOrLoad(palette));
    entity->drawFunc = Sprite_DrawEntity;
    Anim_StartIndexed(entity, 1, 0, 1);
    Anim_Update(entity);
    Hit_Enable(entity, 8, UkobackFireball_OnContact, UkobackFireball_OnHit);
    HitBox_SetAttackRaw(entity, HITBOX(-4, -10, 8, 12));
    HitBox_SetBodyRaw(entity, HITBOX(-4, -10, 8, 12));
    slot = ObjAffine_Alloc(1);
    if (slot < 0)
    {
        result = 0;
    }
    else
    {
        entity->affineIndex = slot;
        ObjAffine_Set(0, entity->ext.ukobackFireball.scaleX, entity->ext.ukobackFireball.scaleY, 0, 0, entity->affineIndex);
        entity->affine = 1;
    }
    if (Entity_IsInRect(entity, (s16)(-128), (s16)(-64), 496, 288))
        PlaySong(0x78);
    return result;
}

/**
 * @brief Check collisions and lifetime; dissolve by changing affine scales,
 * then free the slot, decrement the owner fireball count and request deletion.
 */
void UkobackFireball_Update(struct EwramData_EntityData *entity)
{
    struct HitResult result;
    struct EwramData_EntityData *other = &gEwramData->entityData[entity->ext.ukobackFireball.ownerIndex];

    Player_TrackEntity(entity);
    if (Enemy_IsStunned(entity) && entity->state != UKOBACK_FIREBALL_STATE_DISSOLVE)
    {
        Hit_CheckWithPlayer(&result, entity);
        return;
    }
    if (entity->state == UKOBACK_FIREBALL_STATE_DISSOLVE)
    {
        ObjAffine_Set(0, entity->ext.ukobackFireball.scaleX, entity->ext.ukobackFireball.scaleY, 0, 0, entity->affineIndex);
        if (entity->ext.ukobackFireball.scaleX > 0)
        {
            entity->ext.ukobackFireball.scaleX += entity->velX.whole;
            entity->velX.whole += entity->accelX.whole;
        }
        else
        {
            entity->ext.ukobackFireball.scaleX = 0;
        }
        entity->ext.ukobackFireball.scaleY += entity->velY.whole;
        entity->velY.whole += entity->accelY.whole;
        if (entity->ext.ukobackFireball.scaleX == 0)
        {
            ObjAffine_Free(entity->affineIndex);
            entity->deleteRequested = 1;
            other->ext.ukoback.fireballCount--;
            return;
        }
    }
    else if ((s16)entity->ext.ukobackFireball.frame++ > 0x3FF)
    {
        entity->state |= 0xFF;
    }
    if (entity->state != UKOBACK_FIREBALL_STATE_DISSOLVE)
    {
        Anim_Update(entity);
        Hit_CheckWithPlayer(&result, entity);
    }
}

/**
 * @brief Start four pixels below the owner with 1.5 times its vertical
 * velocity, fall and apply the visibility pattern until deletion.
 */
void UkobackDeathPiece_Update(struct EwramData_EntityData *entity)
{
    void *palette = sUkobackPalette;
    void *sprite = sUkobackSpriteSheet;
    u8 *graphics = sUkobackGfx;
    struct EwramData_EntityData *other = &gEwramData->entityData[entity->ext.ukobackPiece.ownerIndex];
    s32 gfx;

    switch (entity->state)
    {
        case UKOBACK_PIECE_STATE_INIT:
            entity->scrollWithBg = 1;
            gfx = ObjGfx_Find(graphics);
            Sprite_Attach(entity, sprite, gfx, (s8)ObjPalette_FindOrLoad(palette));
            entity->drawFunc = Sprite_DrawEntity;
            entity->animFrame = 10;
            entity->spriteLayer = other->spriteLayer + 1;
            entity->posX.whole = other->posX.whole;
            entity->posY.whole = other->posY.whole + 0x40000;
            entity->velY.whole = other->velY.whole * 3 / 2;
            entity->timer = 0;
            entity->state++;
            break;
        case UKOBACK_PIECE_STATE_FALL:
            entity->posY.whole += entity->velY.whole;
            if (entity->timer++ > 50 || entity->posY.part16.integer > 170)
                entity->state = UKOBACK_PIECE_STATE_DELETE;
            break;
        case UKOBACK_PIECE_STATE_DELETE:
            entity->deleteRequested = 1;
            break;
    }
    entity->hidden = Entity_GetVisibilityPattern(entity->timer);
}

/**
 * @brief Create a player-following sparkle with random offsets; initial Y
 * deliberately uses player X minus 16 pixels, as in the original.
 */
void Ukoback_SpawnContactSparkle(void)
{
    struct EwramData_EntityData *child = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, UkobackSparkle_Update);

    if (child != NULL)
    {
        s32 x = gEwramData->playerState.player->posX.whole;
        s32 y = x - 0x100000;
        s32 range = 0x100000;

        child->ext.ukobackSparkle.offsetX = RandomOffset(range);
        child->ext.ukobackSparkle.offsetY = RandomOffset(range);
        child->posX.whole = x + child->ext.ukobackSparkle.offsetX;
        child->posY.whole = y + child->ext.ukobackSparkle.offsetY;
        child->flipX = RandomNumberGenerator() % 2;
        child->spriteLayer = 9;
    }
}

/**
 * @brief Attach cached sparkle graphics, wait a random hidden interval, then
 * show and follow the player offset until the animation finishes.
 */
void UkobackSparkle_Update(struct EwramData_EntityData *entity)
{
    s32 gfx;

    switch (entity->state)
    {
        case 0:
            gfx = ObjGfx_Find(sCommonObjectGfx);
            Sprite_Attach(entity, sCommonObjectSpriteSheet, gfx, 7);
            Anim_StartIndexed(entity, 0, 0, 0);
            entity->scrollWithBg = 1;
            entity->drawFunc = Sprite_DrawEntity;
            entity->state++;
            entity->animFlags |= ANIM_FLAG_PAUSED;
            entity->hidden = 1;
            entity->timer = RandomNumberGenerator() % 64;
            break;
        case 1:
            if ((s8)entity->timer-- == 0)
            {
                entity->animFlags &= ~ANIM_FLAG_PAUSED;
                entity->hidden = 0;
                entity->state++;
            }
            break;
        case 2:
            break;
    }
    entity->posX.whole = gEwramData->playerState.player->posX.whole + entity->ext.ukobackSparkle.offsetX;
    entity->posY.whole = gEwramData->playerState.player->posY.whole - 0x100000 + entity->ext.ukobackSparkle.offsetY;
    if (Anim_Update(entity) == 3)
        EntityDelete(entity);
}

/**
 * @brief C6480 | Ukoback update: UKOBACK_STATE_PREVIEW only runs
 * Ukoback_UpdateBestiaryPreview. Otherwise Player_TrackEntity, collision and
 * done when Enemy_IsStunned holds outside UKOBACK_STATE_DEATH; run the state (0
 * Ukoback_UpdateFlight, 0xFF Ukoback_UpdateDeath), Entity_AnimateWithBoxes
 * unless dying, and Enemy_CheckHitPlayer.
 */
void EnemyUkobackUpdate(struct EwramData_EntityData *entity)
{
    struct HitResult result;

    if (entity->state == UKOBACK_STATE_PREVIEW)
    {
        Ukoback_UpdateBestiaryPreview(entity);
        return;
    }
    Player_TrackEntity(entity);
    if (Enemy_IsStunned(entity) && entity->state != UKOBACK_STATE_DEATH)
    {
        Hit_CheckWithPlayer(&result, entity);
        return;
    }
    switch (entity->state)
    {
        case UKOBACK_STATE_FLIGHT:
            Ukoback_UpdateFlight(entity);
            break;
        case UKOBACK_STATE_DEATH:
            Ukoback_UpdateDeath(entity);
            break;
    }
    if (entity->state != UKOBACK_STATE_DEATH)
        Entity_AnimateWithBoxes(entity);
    Enemy_CheckHitPlayer(entity);
}

/**
 * @brief Start animation 0 once and then advance it. Bestiary preview
 * (UKOBACK_STATE_PREVIEW).
 */
void Ukoback_UpdateBestiaryPreview(struct EwramData_EntityData *entity)
{
    if (entity->subState == 0)
    {
        Anim_StartIndexed(entity, 0, 0, 1);
        entity->subState++;
    }
    Anim_Update(entity);
}

/**
 * @brief Submit the entity attack contact record with mode fields 0, 0, 0.
 */
void Ukoback_OnContact(struct EwramData_EntityData *entity)
{
    Entity_DamagePlayerOnContact(entity, 0, 0, 0);
}

/**
 * @brief Resolve damage, subtract health, show damage and flash; start the
 * death sequence on lethal damage.
 */
void Ukoback_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit)
{
    s32 damage = Hit_ResolveDamage(entity, (struct EwramData_EntityData *)attacker, hit, Player_CalculateAttackPower(hit[2]));

    {
        u16 hp = entity->hp;
        damage = (s16)damage;
        entity->hp = hp - damage;
    }
    Entity_ShowDamage(entity, (s16)damage, 0);
    entity->hitFlashTimer = 8;
    if ((s16)entity->hp <= 0)
    {
        entity->subState = 0;
        Ukoback_UpdateDeath(entity);
    }
}

/**
 * @brief Allocate and initialize a fireball; delete it if initialization fails
 * and return 1 only on success.
 */
s32 Ukoback_SpawnFireball(struct EwramData_EntityData *entity)
{
    s32 created = 0;
    struct EwramData_EntityData *child = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, UkobackFireball_Update);

    if (child != NULL)
    {
        if (!UkobackFireball_Initialize(child, entity))
            EntityDelete(child);
        else
            created = 1;
    }
    return created;
}

/**
 * @brief Submit the attack contact record, create ten player-following sparkles
 * and enter dissolving UKOBACK_FIREBALL_STATE_DISSOLVE with hit flash.
 */
void UkobackFireball_OnContact(struct EwramData_EntityData *entity)
{
    struct PlayerContactDamage contactDamage;
    s32 i;

    contactDamage.attack = entity->attack;
    contactDamage.attributes = 0;
    contactDamage.unused = 0;
    contactDamage.reaction = 1;
    contactDamage.sourceX = entity->posX.whole;
    contactDamage.sourceY = entity->posY.whole;
    Player_ApplyContactDamage(&contactDamage);
    for (i = 0; i < 10; i++)
        Ukoback_SpawnContactSparkle();
    entity->hitFlashTimer = 8;
    entity->state = UKOBACK_FIREBALL_STATE_DISSOLVE;
}

/**
 * @brief Set an eight-tick hit flash and enter dissolving UKOBACK_FIREBALL_STATE_DISSOLVE.
 */
void UkobackFireball_OnHit(struct EwramData_EntityData *entity)
{
    entity->hitFlashTimer = 8;
    entity->state = UKOBACK_FIREBALL_STATE_DISSOLVE;
}

/**
 * @brief Create a falling death piece with the owner slot stored in its parent
 * field; return 1 on success, otherwise 0.
 */
s32 Ukoback_SpawnDeathPiece(struct EwramData_EntityData *entity)
{
    s32 created = 0;
    struct EwramData_EntityData *child = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, UkobackDeathPiece_Update);

    if (child != NULL)
    {
        child->ext.ukobackPiece.ownerIndex = ENTITY_INDEX_PAIR(entity);
        created = 1;
    }
    return created;
}

/**
 * @brief C664C | Nemesis create: load the graphics (delete the enemy when that
 * fails), hit boxes, layer 3; NEMESIS_STATE_PREVIEW when bestiaryPreview is set. Otherwise
 * ends (deleteRequested) when Nemesis_CreatePartner fails, sets the hit box
 * callbacks and boxes, attackSet 0, attackIndex 9, hitsBeforeReact 3, faces left and runs
 * Nemesis_UpdateAppearance, Nemesis_CreateAfterimages and
 * Nemesis_SetAfterimagesHidden(1).
 */
void EnemyNemesisCreate(struct EwramData_EntityData *entity)
{
    if (!Nemesis_LoadGraphics(entity))
    {
        EntityDelete(entity);
        return;
    }
    Enemy_ResetFromTemplate(entity);
    entity->spriteLayer = 3;
    if (gEwramData->gameState.bestiaryPreview)
    {
        if (entity->state != NEMESIS_STATE_PREVIEW)
        {
            entity->state = NEMESIS_STATE_PREVIEW;
            entity->stage = 0;
            entity->subState = 0;
        }
        return;
    }
    if (!Nemesis_CreatePartner(entity))
        entity->deleteRequested = 1;
    Hit_Enable(entity, 8, Nemesis_OnContact, Nemesis_OnHit);
    HitBox_SetAttackRaw(entity, HITBOX(-4, 4, 8, 8));
    HitBox_SetBodyRaw(entity, HITBOX(-8, -8, 16, 16));
    entity->animFrame = 0;
    entity->ext.nemesis.attackSet = 0;
    entity->ext.nemesis.attackIndex = 9;
    entity->ext.nemesis.hitsBeforeReact = 3;
    entity->flipX = 0;
    Nemesis_UpdateAppearance(entity);
    Nemesis_CreateAfterimages(entity);
    Nemesis_SetAfterimagesHidden(entity, 1);
}

/**
 * @brief Find or load graphics and palette, attach the sprite and allocate an
 * affine slot; return 0 on failure, 1 on success.
 */
s32 Nemesis_LoadGraphics(struct EwramData_EntityData *entity)
{
    u8 *graphics = sNemesisGfx;
    s32 gfx = ObjGfx_Find(graphics);
    s8 paletteIndex;
    s32 slot;

    if (gfx < 0)
    {
        gfx = ObjGfx_LoadResource(graphics, 0);
        if (gfx < 0)
            return 0;
    }
    paletteIndex = ObjPalette_FindOrLoadVariant(sNemesisPalette, 0);
    if (paletteIndex == -1)
        return 0;
    entity->basePalette = paletteIndex;
    if (!Sprite_Attach(entity, sNemesisSpriteSheet, gfx, entity->basePalette))
        return 0;
    slot = ObjAffine_Alloc(1);
    if (slot < 0)
        return 0;
    entity->affineIndex = slot;
    entity->affine = 1;
    ObjAffine_Set(0, 0x10000, 0x10000, 0, 0, entity->affineIndex);
    entity->drawFunc = Sprite_DrawEntity;
    return 1;
}

/**
 * @brief C67CC | Nemesis update: NEMESIS_STATE_PREVIEW Nemesis_UpdateBestiaryPreview, 0xFF
 * Nemesis_UpdateDeath. Otherwise Player_TrackEntity; when Enemy_IsStunned
 * holds, it waits in state NEMESIS_STATE_APPEARANCE unless Entity_IsTargetWithinRange(0x50 pixels) and
 * else only collides (unless NEMESIS_FLAG_DEAD). Runs the state (0..6), then
 * collision unless NEMESIS_FLAG_DEAD.
 */
void EnemyNemesisUpdate(struct EwramData_EntityData *entity)
{
    struct HitResult result;

    if (entity->state == NEMESIS_STATE_PREVIEW)
    {
        Nemesis_UpdateBestiaryPreview(entity);
        return;
    }
    if (entity->state == NEMESIS_STATE_DEATH)
    {
        Nemesis_UpdateDeath(entity);
        return;
    }
    Player_TrackEntity(entity);
    if (Enemy_IsStunned(entity))
    {
        if (!Entity_IsTargetWithinRange(entity, 0x500000) && entity->state == NEMESIS_STATE_APPEARANCE)
            return;
        if (!(entity->ext.nemesis.flags & NEMESIS_FLAG_DEAD) && entity->state != NEMESIS_STATE_APPEARANCE)
        {
            Hit_CheckWithPlayer(&result, entity);
            return;
        }
    }
    switch (entity->state)
    {
        case NEMESIS_STATE_APPEARANCE:
            Nemesis_UpdateAppearance(entity);
            break;
        case NEMESIS_STATE_POSITIONING:
            Nemesis_UpdatePositioning(entity);
            break;
        case NEMESIS_STATE_ATTACK_SELECTION:
            Nemesis_UpdateAttackSelection(entity);
            break;
        case NEMESIS_STATE_TURNING_ATTACK:
            Nemesis_UpdateTurningAttack(entity);
            break;
        case NEMESIS_STATE_SCRIPTED_ATTACK:
            Nemesis_UpdateScriptedAttack(entity);
            break;
        case NEMESIS_STATE_SPIN_LUNGE:
            Nemesis_UpdateSpinLunge(entity);
            break;
        case NEMESIS_STATE_PARTNER_FLIGHT:
            Nemesis_UpdatePartnerFlight(entity);
            break;
    }
    if (!(entity->ext.nemesis.flags & NEMESIS_FLAG_DEAD))
        Hit_CheckWithPlayer(&result, entity);
}

/* Hidden on two of three frames. */
static inline u8 Blink(u8 timer)
{
    return timer % 3 != 0;
}

/**
 * @brief Hide the entity and partner until the proximity check succeeds, then
 * run the timed blinking appearance sequence and enter state NEMESIS_STATE_POSITIONING.
 */
void Nemesis_UpdateAppearance(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *other = &gEwramData->entityData[entity->ext.nemesis.partnerIndex];
    s32 x;

    switch (entity->subState)
    {
        case 0:
            entity->ext.nemesis.angle = 0x1000;
            entity->hidden = 1;
            other->hidden = 1;
            Nemesis_SetAfterimagesHidden(entity, 1);
            other->state = NEMESIS_PARTNER_STATE_WAIT_APPEAR;
            entity->timer = 0;
            entity->subState++;
        case 1:
            if (!Entity_IsTargetWithinRange(entity, 0x500000))
                break;
            x = entity->posX.whole;
            other->posX.whole = x + 0xA0000;
            if (!other->flipX)
                other->posX.whole = x + 0xD0000;
            other->posY.whole = entity->posY.whole + 0x100000;
            ObjAffine_Set(entity->ext.nemesis.angle, 0x10000, 0x10000, 0, 0, entity->affineIndex);
            entity->subState++;
            break;
        case 2:
            entity->hidden = Blink(entity->timer);
            other->hidden = Blink(entity->timer);
            entity->objMode = 1;
            if (entity->timer++ > 40)
            {
                entity->hidden = 0;
                other->hidden = 0;
                Nemesis_SetAfterimagesHidden(entity, 0);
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
            other->hidden = Blink(entity->timer);
            if (entity->timer++ > 40)
            {
                other->hidden = 1;
                if (other->state != NEMESIS_PARTNER_STATE_HIDDEN)
                {
                    other->state = NEMESIS_PARTNER_STATE_HIDDEN;
                    other->stage = 0;
                    other->subState = 0;
                }
                entity->timer = 0;
                entity->subState++;
            }
            break;
        case 5:
            if (entity->timer++ > 20)
            {
                entity->timer = 0;
                if (entity->state != NEMESIS_STATE_POSITIONING)
                {
                    entity->state = NEMESIS_STATE_POSITIONING;
                    entity->stage = 0;
                    entity->subState = 0;
                }
            }
            break;
    }
}
