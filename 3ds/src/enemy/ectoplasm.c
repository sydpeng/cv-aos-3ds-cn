/*
 * Ectoplasm: update, create, floating, hits, graphics and particles.
 */
#include "core.h"
#include "graphics.h"
#include "entity_util.h"
#include "player_core.h"
#include "structs/ewram.h"
#include "syscalls.h"
#include "sound.h"
#include "enemy_common.h"
#include "entity_common.h"
#include "math_anim.h"
#include "obj_gfx.h"
#include "obj_palette.h"
#include "data/data_118B48.h"
#include "hitbox.h"
#include "damage_numbers.h"
#include "entity_hit.h"

void Ectoplasm_UpdateFloat(struct EwramData_EntityData *);
void Ectoplasm_UpdatePreview(struct EwramData_EntityData *);
u8 Ectoplasm_LoadGraphics(struct EwramData_EntityData *);
void Ectoplasm_DamagePlayerOnContact(struct EwramData_EntityData *entity);
void Ectoplasm_OnHit(struct EwramData_EntityData *entity, struct EwramData_EntityData *attacker, u16 *hit);
void Ectoplasm_Draw(struct EwramData_EntityData *entity);
void Ectoplasm_SpawnParticle(struct EwramData_EntityData *entity, s32 offsetX, s32 offsetY, s32 frame);
void EctoplasmParticle_Update(struct EwramData_EntityData *entity);

/* States of Ectoplasm (entity->state), named after the update function the dispatcher calls. */
enum {
    ECTOPLASM_STATE_FLOAT = 0,
    ECTOPLASM_STATE_DEATH = 1,
    ECTOPLASM_STATE_PREVIEW = 2,
};

/* entity->subState of Ectoplasm_UpdateFloat */
enum {
    ECTOPLASM_FLOAT_BOB = 0,
    ECTOPLASM_FLOAT_CHOOSE_TARGET = 1,
    ECTOPLASM_FLOAT_FLY = 2,
};

void EnemyEctoplasmUpdate(struct EwramData_EntityData *entity)
{
    struct HitResult result;
    if (entity->state != ECTOPLASM_STATE_DEATH)
    {
        if (EntityIsOutsideScreen(entity, 4)) return;
        if (Entity_IsInRect(entity, -16, 0, 0x110, 0xB0)) Player_TrackEntity(entity);
    }
    if (EntityIsOutsideScreen(entity, 4)) entity->hidden = 1;
    else entity->hidden = 0;
    if (entity->state != ECTOPLASM_STATE_DEATH) Enemy_UpdateHitFlash(entity);
    if (Entity_IsTimeStopped(entity) && entity->state != ECTOPLASM_STATE_DEATH)
    {
        Hit_CheckWithPlayer(&result, entity);
        return;
    }
    switch (entity->state)
    {
    case ECTOPLASM_STATE_FLOAT: Ectoplasm_UpdateFloat(entity); break;
    case ECTOPLASM_STATE_DEATH: EntityAccelerateAndMove(entity, 0x40000); Enemy_UpdateFragmentDeath(entity); break;
    case ECTOPLASM_STATE_PREVIEW: Ectoplasm_UpdatePreview(entity); Anim_Update(entity); return;
    }
    Entity_AnimateWithBoxes(entity);
    Enemy_CheckHitPlayer(entity);
}

void EnemyEctoplasmCreate(struct EwramData_EntityData *entity)
{
    struct BgLayerState *background = &gEwramData->bgInfo[1];
    if (!Ectoplasm_LoadGraphics(entity))
    {
        EntityDelete(entity);
        return;
    }
    Anim_StartIndexed(entity, 0, 0, 1);
    Anim_Update(entity);
    Enemy_ResetFromTemplate(entity);
    if (gEwramData->gameState.bestiaryPreview)
    {
        entity->ext.ectoplasm.pointX = entity->posX.whole + background->xPos.whole;
        entity->ext.ectoplasm.pointY = entity->posY.whole + background->yPos.whole;
        entity->state = ECTOPLASM_STATE_PREVIEW;
        return;
    }
    entity->spriteLayer = 3;
    if (Anim_GetMaxBoxCount(entity) > 1)
        Hit_EnableContact(entity, 8, Ectoplasm_DamagePlayerOnContact, Ectoplasm_OnHit);
    else Hit_Enable(entity, 8, Ectoplasm_DamagePlayerOnContact, Ectoplasm_OnHit);
    Entity_UpdateBoxes(entity);
    entity->state = ECTOPLASM_STATE_FLOAT;
    entity->ext.ectoplasm.pointX = entity->posX.whole + background->xPos.whole;
    entity->ext.ectoplasm.pointY = entity->posY.whole + background->yPos.whole;
    entity->scrollWithBg = 1;
    entity->accelY.whole = -0x100;
    entity->timer = 0x1E;
}

/* Flying enemy: approaches a random target near Target_GetX/Target_GetY and re-targets. */

static inline void SetTarget(struct EwramData_EntityData *entity, struct BgLayerState *bg, s32 r, s32 dy)
{
    s32 x = Target_GetX(entity);
    s32 bx = bg->xPos.whole;
    if (!(RandomNumberGenerator() & 1))
        entity->ext.ectoplasm.pointX = x - r + bx;
    else
        entity->ext.ectoplasm.pointX = x + r + bx;
    x = Target_GetY(entity) - RandomNumberGenerator() % 0x300000;
    x += bg->yPos.whole + dy;
    entity->ext.ectoplasm.pointY = x;
}

void Ectoplasm_UpdateFloat(struct EwramData_EntityData *entity)
{
    struct BgLayerState *bg = &gEwramData->bgInfo[1];
    s32 state = entity->subState;
    s32 d;
    s32 dy;

    switch (state)
    {
    case ECTOPLASM_FLOAT_BOB:
        { s32 bx_ = bg->xPos.whole; entity->posX.whole = entity->ext.ectoplasm.pointX - bx_; }
        dy = entity->ext.ectoplasm.pointY - (entity->posY.whole + bg->yPos.whole);
        entity->posY.whole += dy + Cos(entity->ext.ectoplasm.bobPhase) * 3;
        entity->ext.ectoplasm.bobPhase += 0x200;
        entity->timer++;
        if (Target_IsInRect((s16)(entity->posX.part16.integer - 0x5A), (s16)(entity->posY.part16.integer - 0x64), 0xB4, 0xC8))
        {
            entity->subState++;
            entity->timer = 0;
        }
        break;
    case ECTOPLASM_FLOAT_CHOOSE_TARGET:
        if (!entity->ext.ectoplasm.retarget)
        {
            entity->ext.ectoplasm.retarget = 1;
            { s32 r = RandomNumberGenerator() % 0x300000 + 0x100000;
            SetTarget(entity, bg, r, -0x100000); }
        }
        else
        {
            entity->ext.ectoplasm.retarget = 0;
            { s32 r = RandomNumberGenerator() % 0x300000 + 0x300000;
            SetTarget(entity, bg, r, -0x200000); }
        }
        entity->subState++;
        entity->timer = 0;
    case ECTOPLASM_FLOAT_FLY:
        d = entity->ext.ectoplasm.pointX - (entity->posX.whole + bg->xPos.whole);
        dy = entity->ext.ectoplasm.pointY - (entity->posY.whole + bg->yPos.whole);
        if (d > 0x40000)
            entity->accelX.whole = 0x400;
        else if (d < -0x40000)
            entity->accelX.whole = -0x400;
        else
            entity->accelX.whole = 0;
        if (dy > 0x40000)
            entity->accelY.whole = 0x400;
        else if (dy < -0x40000)
            entity->accelY.whole = -0x400;
        else
            entity->accelY.whole = 0;
        EntityDampVelocityX(entity, 0x20);
        EntityDampVelocityY(entity, 0x20);
        EntityAccelerateAndMove(entity, 0x10000);
        if (Player_GetFocusedActionFlags() & (PLAYER_ACTION_ANY_ATTACK | PLAYER_ACTION_BLUE_SOUL))
        {
            EntityDampVelocityX(entity, 0x20);
            EntityDampVelocityY(entity, 0x20);
            EntityAccelerateAndMove(entity, 0x10000);
        }
        if ((d < 0 ? -d : d) <= 0x3FFFF && (dy < 0 ? -dy : dy) <= 0x3FFFF)
            entity->subState = ECTOPLASM_FLOAT_CHOOSE_TARGET;
        if (entity->timer++ > 0x77)
            entity->subState = ECTOPLASM_FLOAT_CHOOSE_TARGET;
        break;
    }
}

void Ectoplasm_OnHit(struct EwramData_EntityData *entity, struct EwramData_EntityData *attacker, u16 *hit)
{
    s32 damage = Player_CalculateAttackPower(hit[2]);
    damage = Hit_ResolveDamage(entity, attacker, hit, damage);
    entity->hitFlashTimer = 8;
    {
        u16 hp = entity->hp;
        damage = (s16)damage;
        entity->hp = hp - damage;
    }
    Entity_ShowDamage(entity, (s16)damage, 0);
    {
        s32 dx = entity->posX.whole - attacker->posX.whole;
        s32 dy = entity->posY.whole - attacker->posY.whole;
        u16 angle = ArcTan2(dx < 0 ? -((-dx) >> 16) : dx >> 16, dy < 0 ? -((-dy) >> 16) : dy >> 16);
        dx = Cos(angle);
        dy = Sin(angle);
        entity->velX.whole = FixedMultiply(dx, 0x10000);
        entity->velY.whole = FixedMultiply(dy, 0x10000);
    }
    if ((s16)entity->hp <= 0)
    {
        Enemy_DropRewards(entity);
        PlaySong(0x6D);
        Anim_StartIndexed(entity, 1, 0, 1);
        entity->palette = entity->basePalette;
        entity->timer = 0x28;
        entity->state = ECTOPLASM_STATE_DEATH;
        entity->subState = 0;
        entity->scrollWithBg = 1;
        entity->velX.whole = 0;
        entity->velY.whole = 0;
        entity->accelX.whole = 0;
        entity->accelY.whole = 0x1000;
    }
}

/**
 * @brief 999F0 | Same as LegionWalkingCorpse_LoadGraphics.
 */
u8 Ectoplasm_LoadGraphics(struct EwramData_EntityData *entity)
{
    s32 gfx = ObjGfx_LoadResource(sEctoplasmGfx, 0);

    if (gfx < 0)
        return 0;
    entity->basePalette = ObjPalette_FindOrLoadVariant(sEctoplasmPalette, 0);
    Sprite_Attach(entity, sEctoplasmSpriteSheet, gfx, entity->basePalette);
    entity->drawFunc = Ectoplasm_Draw;
    return 1;
}

/**
 * @brief 99A3C | Substate 0: follow the room position (pointX, pointY)
 * relative to background 1, bobbing vertically by 3 * cos(bobPhase).
 */
void Ectoplasm_UpdatePreview(struct EwramData_EntityData *entity)
{
    struct BgLayerState *bg = &gEwramData->bgInfo[1];
    s32 baseY;

    if (entity->subState == 0)
    {
        entity->posX.whole = entity->ext.ectoplasm.pointX - bg->xPos.whole;
        baseY = entity->ext.ectoplasm.pointY - bg->yPos.whole;
        entity->posY.whole = baseY + Cos(entity->ext.ectoplasm.bobPhase) * 3;
        entity->ext.ectoplasm.bobPhase += 0x200;
        entity->timer++;
    }
}

/**
 * @brief 99A90 | Draw; while visible (and unless paused) spawn a particle
 * of type 3 or 9 at a random offset every 8 frames.
 */
void Ectoplasm_Draw(struct EwramData_EntityData *entity)
{
    s32 offsetX;
    s32 offsetY;

    Sprite_Draw(entity);
    if (gEwramData->paused && !gEwramData->gameState.bestiaryPreview)
        return;
    if (EntityIsOutsideScreen(entity, 6))
        return;

    offsetX = (RandomNumberGenerator() & 0xFFFFF) - 0x80000;
    offsetY = -(RandomNumberGenerator() & 0x7FFFF);
    if ((gEwramData->frameCounter & 7) == 0)
        Ectoplasm_SpawnParticle(entity, offsetX, offsetY, 3);
    if ((gEwramData->frameCounter & 7) == 4)
        Ectoplasm_SpawnParticle(entity, offsetX, offsetY, 9);
}

/**
 * @brief 99B30 | Player_ApplyContactDamage with (attack, 0x80, 0, 0) at the
 * entity position.
 */
void Ectoplasm_DamagePlayerOnContact(struct EwramData_EntityData *entity)
{
    struct PlayerContactDamage contactDamage;

    contactDamage.attack = entity->attack;
    contactDamage.attributes = 0x80;
    contactDamage.unused = 0;
    contactDamage.reaction = 0;
    contactDamage.sourceX = entity->posX.whole;
    contactDamage.sourceY = entity->posY.whole;
    Player_ApplyContactDamage(&contactDamage);
}

/**
 * @brief 99B60 | Spawn a rising particle (update EctoplasmParticle_Update) at
 * the entity position plus (offsetX, offsetY) with the given frame.
 */
void Ectoplasm_SpawnParticle(struct EwramData_EntityData *entity, s32 offsetX, s32 offsetY, s32 frame)
{
    struct EwramData_EntityData *child = Entity_CreateObject(EctoplasmParticle_Update);
    s32 gfx;

    if (child != NULL)
    {
        child->posX.whole = entity->posX.whole + offsetX;
        child->posY.whole = entity->posY.whole + offsetY;
        child->spriteLayer = entity->spriteLayer + 1;
        gfx = ObjGfx_Find(sEctoplasmGfx);
        Sprite_Attach(child, sEctoplasmSpriteSheet, gfx, entity->basePalette);
        child->animFrame = frame;
        child->flipX = RandomNumberGenerator() % 2;
        child->velY.whole = -Q16(1);
        child->accelY.whole = -0x400;
        child->scrollWithBg = 1;
        child->drawFunc = Sprite_DrawEntity;
    }
}

/**
 * @brief 99C08 | Particle update: rise, advance the frame every 3 frames
 * and delete at frame 9 or 13 or when off screen.
 */
void EctoplasmParticle_Update(struct EwramData_EntityData *entity)
{
    EntityAccelerateAndMove(entity, 0x20000);
    if (entity->timer++ > 2)
    {
        entity->timer = 0;
        entity->animFrame++;
        if (entity->animFrame == 9 || entity->animFrame == 0xD)
        {
            EntityDelete(entity);
            return;
        }
    }
    if (EntityIsOutsideScreen(entity, 6))
        EntityDelete(entity);
}
