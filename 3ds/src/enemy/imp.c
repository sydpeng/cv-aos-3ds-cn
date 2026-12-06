/*
 * Imp and Tiny Devil.
 * Built without -f2003-patch (the Tiny Devil animation / hit file needs it off; the rest compiles the same either way).
 */
#include "imp.h"
#include "core.h"
#include "player_core.h"
#include "graphics.h"
#include "structs/ewram.h"
#include "syscalls.h"
#include "enemy_common.h"
#include "entity_common.h"
#include "entity_motion.h"
#include "math_anim.h"
#include "oam.h"
#include "obj_gfx.h"
#include "obj_palette.h"
#include "ukoback.h"
#include "data/data_118B48.h"
#include "entity_inline.h"
#include "hitbox.h"
#include "damage_numbers.h"
#include "sound.h"
#include "entity_hit.h"
#include "constants/songs.h"


void Imp_UpdateBestiaryPreview(struct EwramData_EntityData *entity);
void Imp_UpdateFlight(struct EwramData_EntityData *entity);
void Imp_UpdateAttack(struct EwramData_EntityData *entity);
void Imp_UpdateGrab(struct EwramData_EntityData *entity);
void Imp_UpdateDeath(struct EwramData_EntityData *entity);
s32 Imp_SpawnDeathPiece(struct EwramData_EntityData *entity);
void TinyDevil_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit);
void TinyDevil_UpdateBestiaryPreview(struct EwramData_EntityData *entity);
void TinyDevil_UpdateDeath(struct EwramData_EntityData *entity);
void TinyDevil_UpdateFlight(struct EwramData_EntityData *entity);
void TinyDevil_UpdateAttack(struct EwramData_EntityData *entity);
s32 Entity_IsNearScreenEdge(struct EwramData_EntityData *entity, s32 margin);
struct EwramData_EntityData *TinyDevil_SpawnProjectile(struct EwramData_EntityData *entity);
void TinyDevilProjectile_Update(struct EwramData_EntityData *entity);
void TinyDevilProjectile_OnContact(struct EwramData_EntityData *entity);
s32 Ukoback_LoadGraphics(struct EwramData_EntityData *entity);

/* Tiny Devil update and states from 0x080C47F8. */

/* States of Imp (entity->state), named after the update function the dispatcher calls. */
enum {
    IMP_STATE_START = 0,
    IMP_STATE_FLIGHT = 1,
    IMP_STATE_ATTACK = 2,
    IMP_STATE_GRAB = 3,
    IMP_STATE_PREVIEW = 4,
    IMP_STATE_DEATH = 255,
};

/* States of TinyDevil (entity->state), named after the update function the dispatcher calls. */
enum {
    TINY_DEVIL_STATE_FLIGHT = 1,
    TINY_DEVIL_STATE_ATTACK = 2,
    TINY_DEVIL_STATE_PREVIEW = 3,
    TINY_DEVIL_STATE_DEATH = 255,
};

/* entity->subState of Imp_UpdateFlight */
enum {
    IMP_FLIGHT_START = 0,
    IMP_FLIGHT_APPROACH = 1,
    IMP_FLIGHT_HOVER = 2,
};

/* entity->subState of Imp_UpdateAttack */
enum {
    IMP_ATTACK_START = 0,
    IMP_ATTACK_SPRING = 1,
    IMP_ATTACK_APPROACH = 2,
    IMP_ATTACK_BRAKE = 3,
    IMP_ATTACK_WAIT = 4,
};

/* entity->subState of Imp_UpdateGrab */
enum {
    IMP_GRAB_START = 0,
    IMP_GRAB_HOLD = 1,
    IMP_GRAB_LEAVE = 2,
    IMP_GRAB_END = 3,
};

/* States of ImpGrabIndicator (entity->state). */
enum {
    IMP_GRAB_INDICATOR_STATE_INIT = 0,
    IMP_GRAB_INDICATOR_STATE_HIDDEN = 1,
    IMP_GRAB_INDICATOR_STATE_SHOW = 2,
    IMP_GRAB_INDICATOR_STATE_FOLLOW = 3,
    IMP_GRAB_INDICATOR_STATE_HIDE = 4,
};

/* States of ImpPiece (entity->state). */
enum {
    IMP_PIECE_STATE_INIT = 0,
    IMP_PIECE_STATE_FALL = 1,
    IMP_PIECE_STATE_DELETE = 2,
};

/* entity->subState of TinyDevil_UpdateAttack */
enum {
    TINY_DEVIL_ATTACK_START = 0,
    TINY_DEVIL_ATTACK_SPRING = 1,
    TINY_DEVIL_ATTACK_THROW = 2,
};

/* States of TinyDevilProjectile (entity->state). */
enum {
    TINY_DEVIL_PROJECTILE_STATE_INIT = 0,
    TINY_DEVIL_PROJECTILE_STATE_WAIT = 1,
    TINY_DEVIL_PROJECTILE_STATE_FLY = 2,
};

/* States of Ukoback (entity->state). */
enum {
    UKOBACK_STATE_WALK = 0,
    UKOBACK_STATE_PREVIEW = 1,
};

/**
 * @brief C47F8 | Tiny Devil update: IMP_STATE_PREVIEW only runs
 * Imp_UpdateBestiaryPreview. Otherwise Player_TrackEntity, then collision
 * (Hit_CheckWithPlayer) and done when Enemy_IsStunned holds outside IMP_STATE_GRAB
 * and IMP_STATE_DEATH. IMP_STATE_ATTACK at the target position becomes state IMP_STATE_FLIGHT; run the state (0/1
 * Imp_UpdateFlight, 2 Imp_UpdateAttack, 3 Imp_UpdateGrab, 0xFF
 * Imp_UpdateDeath), then Entity_AnimateWithBoxes and collision unless the state
 * became 0xFF or 3.
 */
void EnemyImpUpdate(struct EwramData_EntityData *entity)
{
    struct HitResult result;

    if (entity->state == IMP_STATE_PREVIEW)
    {
        Imp_UpdateBestiaryPreview(entity);
        return;
    }
    Player_TrackEntity(entity);
    if (Enemy_IsStunned(entity) && entity->state != IMP_STATE_DEATH && entity->state != IMP_STATE_GRAB)
    {
        Hit_CheckWithPlayer(&result, entity);
        return;
    }
    if (Target_GetX(entity) == entity->posX.whole
        && Target_GetY(entity) == entity->posY.whole
        && entity->state == IMP_STATE_ATTACK)
    {
        entity->state = IMP_STATE_FLIGHT;
        entity->stage = 0;
        entity->subState = 0;
    }
    switch (entity->state)
    {
        case IMP_STATE_START:
        case IMP_STATE_FLIGHT:
            Imp_UpdateFlight(entity);
            break;
        case IMP_STATE_ATTACK:
            Imp_UpdateAttack(entity);
            break;
        case IMP_STATE_GRAB:
            Imp_UpdateGrab(entity);
            break;
        case IMP_STATE_DEATH:
            Imp_UpdateDeath(entity);
            break;
    }
    if (entity->state == IMP_STATE_DEATH)
        return;
    Entity_AnimateWithBoxes(entity);
    if (entity->state == IMP_STATE_DEATH || entity->state == IMP_STATE_GRAB)
        return;
    Hit_CheckWithPlayer(&result, entity);
}

#define ABS(x) ((x) < 0 ? -(x) : (x))

/**
 * @brief Approach and brake near the target, bob vertically and enter attack
 * state IMP_STATE_ATTACK when the flight countdown expires on screen.
 */
void Imp_UpdateFlight(struct EwramData_EntityData *entity)
{
    s32 dx = Entity_GetTargetDistanceX(entity);
    s32 dy = Entity_GetTargetDistanceY(entity);

    if (Target_GetX(entity) == entity->posX.whole && Target_GetY(entity) == entity->posY.whole)
    {
        switch (entity->stage)
        {
            case 0:
                entity->velX.whole = 0;
                entity->accelX.whole = 0;
                entity->velY.whole = 0;
                entity->accelY.whole = 0;
                entity->stage++;
            case 1:
                entity->velY.whole = Cos((u16)entity->ext.imp.bobPhase) / 4;
                entity->ext.imp.bobPhase += 0x200;
                entity->posY.whole += entity->velY.whole;
                entity->velY.whole += entity->accelY.whole;
                return;
        }
    }
    else
    {
        entity->stage = 0;
    }
    if (entity->ext.imp.attackTimer != 0)
        entity->ext.imp.attackTimer--;
    Entity_FaceTarget(entity);
    switch (entity->subState)
    {
        case IMP_FLIGHT_START:
            entity->ext.imp.attackTimer = RandomNumberGenerator() % 360 + 100;
            entity->ext.imp.braking = 0;
            entity->subState++;
            entity->ext.imp.inPositionX = 0;
            entity->ext.imp.inPositionY = 0;
            entity->velX.whole = 0;
            entity->accelY.whole = 0;
            entity->velY.whole = 0;
            entity->accelX.whole = 0x1000;
            if (dx > 70)
                entity->accelX.whole = -entity->accelX.whole;
            entity->accelY.whole = 0x1000;
            if (dy > -45)
                entity->accelY.whole = -entity->accelY.whole;
        case IMP_FLIGHT_APPROACH:
            if (entity->ext.imp.braking & 1)
            {
                s32 hi = ABS(entity->accelX.whole);
                s32 lo = -ABS(entity->accelX.whole);

                if ((entity->velX.whole >= lo && entity->velX.whole <= hi) || entity->velX.whole == 0)
                {
                    entity->ext.imp.braking &= ~1;
                    entity->velX.whole = 0;
                    entity->accelX.whole = 0;
                    entity->ext.imp.inPositionX = 1;
                }
                else
                {
                    entity->ext.imp.inPositionX = 0;
                }
            }
            else if (dx > 70 || dx < -70)
            {
                if (entity->velX.whole > Q16(2))
                    entity->velX.whole = Q16(2);
                if (entity->velX.whole < -Q16(2))
                    entity->velX.whole = -Q16(2);
                entity->accelX.whole = 0x1000;
                if (dx > 70)
                    entity->accelX.whole = -entity->accelX.whole;
            }
            else if (entity->velX.whole != 0 && entity->accelX.whole != 0)
            {
                entity->ext.imp.braking |= 1;
                entity->accelX.whole = -entity->accelX.whole;
            }
            else
            {
                entity->velX.whole = 0;
                entity->accelX.whole = 0;
                entity->ext.imp.inPositionX = 1;
            }

            if (entity->ext.imp.braking & 2)
            {
                s32 hi = ABS(entity->accelY.whole);
                s32 lo = -ABS(entity->accelY.whole);

                if ((entity->velY.whole >= lo && entity->velY.whole <= hi) || entity->velY.whole == 0)
                {
                    entity->ext.imp.braking &= ~2;
                    entity->velY.whole = 0;
                    entity->accelY.whole = 0;
                    entity->ext.imp.inPositionY = 1;
                }
                else
                {
                    entity->ext.imp.inPositionY = 0;
                }
            }
            else if (dy > -60 || dy < -80)
            {
                if (entity->velY.whole > Q16(1.25))
                    entity->velY.whole = Q16(1.25);
                if (entity->velY.whole < -Q16(1.25))
                    entity->velY.whole = -Q16(1.25);
                entity->accelY.whole = 0x1000;
                if (dy > -60)
                    entity->accelY.whole = -entity->accelY.whole;
            }
            else if (entity->velY.whole != 0 && entity->accelY.whole != 0)
            {
                entity->ext.imp.braking |= 2;
                entity->accelY.whole = -entity->accelY.whole;
            }
            else
            {
                entity->velY.whole = 0;
                entity->accelY.whole = 0;
                entity->ext.imp.inPositionY = 1;
            }

            if (entity->ext.imp.inPositionX && entity->ext.imp.inPositionY)
            {
                entity->velX.whole = 0;
                entity->accelX.whole = 0;
                entity->velY.whole = 0;
                entity->accelY.whole = 0;
                entity->subState = IMP_FLIGHT_HOVER;
            }
            break;
        case IMP_FLIGHT_HOVER:
            entity->velY.whole = Cos((u16)entity->ext.imp.bobPhase) / 4;
            entity->ext.imp.bobPhase += 0x200;
            if (dx > 70 || dx < -70 || dy < -80 || dy > 0)
            {
                entity->subState = IMP_FLIGHT_APPROACH;
                entity->ext.imp.inPositionX = 0;
                entity->ext.imp.inPositionY = 0;
            }
            if (entity->ext.imp.attackTimer == 0 && !EntityIsOutsideScreen(entity, 4))
            {
                entity->velX.whole = 0;
                entity->accelX.whole = 0;
                entity->velY.whole = 0;
                entity->accelY.whole = 0;
                entity->state = IMP_STATE_ATTACK;
                entity->stage = 0;
                entity->subState = 0;
            }
            break;
    }
    entity->posX.whole += entity->velX.whole;
    entity->posY.whole += entity->velY.whole;
    entity->velX.whole += entity->accelX.whole;
    entity->velY.whole += entity->accelY.whole;
}

/**
 * @brief Spring sideways, accelerate toward the target offset, then brake both
 * axes and advance to grab IMP_STATE_GRAB.
 */
void Imp_UpdateAttack(struct EwramData_EntityData *entity)
{
    struct BgLayerState *bg = &gEwramData->bgInfo[1];
    s32 targetX = Target_GetX(entity) + bg->xPos.whole;
    s32 targetY = Target_GetY(entity) + bg->yPos.whole - 0x200000;
    s32 dx = Entity_GetTargetDistanceX(entity);

    Entity_GetTargetDistanceY(entity);
    switch (entity->subState)
    {
        case IMP_ATTACK_START:
            entity->velY.whole = 0;
            entity->accelY.whole = 0;
            entity->velX.whole = Q16(1);
            entity->accelX.whole = 0x800;
            if (dx > 0)
                entity->accelX.whole = -entity->accelX.whole;
            else
                entity->velX.whole = -entity->velX.whole;
            entity->velY.whole = Q16(1);
            entity->accelY.whole = -0x800;
            entity->timer = 0;
            entity->subState = IMP_ATTACK_SPRING;
        case IMP_ATTACK_SPRING:
            if (entity->timer++ > 30)
            {
                entity->velX.whole = 0;
                entity->accelX.whole = 0;
                entity->velY.whole = 0;
                entity->accelY.whole = 0;
                entity->timer = 0;
                entity->subState = IMP_ATTACK_APPROACH;
                Entity_AimAccelerationAtPoint(entity, targetX, targetY, 0x800);
            }
            break;
        case IMP_ATTACK_APPROACH:
            if (entity->timer++ > 80)
            {
                if (entity->accelX.whole > 0)
                    entity->accelX.whole = -0x800;
                else
                    entity->accelX.whole = 0x800;
                if (entity->accelY.whole > 0)
                    entity->accelY.whole = -0x800;
                else
                    entity->accelY.whole = 0x800;
                entity->timer = 0;
                entity->subState++;
            }
            break;
        case IMP_ATTACK_BRAKE:
            if (entity->accelX.whole < 0 && entity->velX.whole <= 0)
            {
                entity->velX.whole = 0;
                entity->accelX.whole = 0;
            }
            if (entity->accelX.whole > 0 && entity->velX.whole >= 0)
            {
                entity->velX.whole = 0;
                entity->accelX.whole = 0;
            }
            if (entity->accelY.whole < 0 && entity->velY.whole <= 0)
            {
                entity->velY.whole = 0;
                entity->accelY.whole = 0;
            }
            if (entity->accelY.whole > 0 && entity->velY.whole >= 0)
            {
                entity->velY.whole = 0;
                entity->accelY.whole = 0;
            }
            if (entity->velX.whole == 0 && entity->velY.whole == 0)
                entity->state++;
            break;
        case IMP_ATTACK_WAIT:
            if (entity->timer++ > 30)
            {
                entity->timer = 0;
                entity->state = IMP_STATE_FLIGHT;
                entity->stage = 0;
                entity->subState = 0;
            }
            break;
    }
    entity->posX.whole += entity->velX.whole;
    entity->posY.whole += entity->velY.whole;
    entity->velX.whole += entity->accelX.whole;
    entity->velY.whole += entity->accelY.whole;
}

/**
 * @brief Follow an offset from the target, alternate forced player input, and
 * detach after enough qualifying new-input events; then return to flight.
 */
void Imp_UpdateGrab(struct EwramData_EntityData *entity)
{
    struct BgLayerState *bg = &gEwramData->bgInfo[1];
    s32 targetX = Target_GetX(entity) + bg->xPos.whole;
    s32 targetY = Target_GetY(entity) + bg->yPos.whole - 0x200000;
    struct InputData *input = &gEwramData->inputData;
    struct EwramData_EntityData *other = &gEwramData->entityData[entity->ext.imp.linkIndex];

    Entity_FaceTarget(entity);
    switch (entity->subState)
    {
        case IMP_GRAB_START:
            other->state++;
            other->stage = 0;
            other->subState = 0;
            entity->velX.whole = 0;
            entity->accelX.whole = 0;
            entity->velY.whole = 0;
            entity->accelY.whole = 0;
            entity->timer = 0;
            entity->ext.imp.grabTimer = 0;
            entity->subState = 1;
        case IMP_GRAB_HOLD:
            if (IsNotFlippedX(gEwramData->playerState.player))
                targetX -= 0x100000;
            else
                targetX += 0x100000;
            if (!Entity_AimVelocityAtPointByDistance(entity, targetX, targetY, 0x10000))
            {
                entity->posX.whole += entity->velX.whole;
                entity->posY.whole += entity->velY.whole;
                entity->velX.whole += entity->accelX.whole;
                entity->velY.whole += entity->accelY.whole;
            }
            if (entity->timer++ & 1)
                SetPlayerInput(1, 2);
            else
                SetPlayerInput(1, 0);
            if (input->newInput != 0 && input->newInput != 4 && input->newInput != 8
                && (u8)entity->ext.imp.grabTimer++ > 19)
            {
                if (entity->velX.whole > 0)
                    entity->velX.whole = -Q16(1);
                else
                    entity->velX.whole = Q16(1);
                entity->velY.whole = -Q16(1);
                other->state++;
                other->stage = 0;
                other->subState = 0;
                entity->timer = 0;
                entity->subState = 2;
            }
            break;
        case IMP_GRAB_LEAVE:
            entity->posX.whole += entity->velX.whole;
            entity->posY.whole += entity->velY.whole;
            if (entity->timer++ > 39)
                entity->subState = IMP_GRAB_END;
            break;
        case IMP_GRAB_END:
            entity->timer = 0;
            entity->velX.whole = 0;
            entity->accelX.whole = 0;
            entity->velY.whole = 0;
            entity->accelY.whole = 0;
            entity->state = IMP_STATE_FLIGHT;
            entity->stage = 0;
            entity->subState = 0;
            break;
    }
}

/**
 * @brief Drop rewards, delete the grab indicator, spawn a falling piece and
 * fall while running the fragment-death effect.
 */
void Imp_UpdateDeath(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *other = &gEwramData->entityData[entity->ext.imp.linkIndex];

    switch (entity->subState)
    {
        case 0:
            PlaySong(0x72);
            Enemy_DropRewards(entity);
            entity->palette = entity->basePalette;
            entity->timer = 50;
            entity->state = IMP_STATE_DEATH;
            entity->subState++;
            entity->animFrame = 20;
            other->deleteRequested = 1;
            entity->velY.whole = Q16(0.5);
            Imp_SpawnDeathPiece(entity);
        case 1:
            entity->posY.whole += entity->velY.whole;
            if (entity->posY.part16.integer > 170)
                entity->deleteRequested = 1;
            break;
    }
    Enemy_UpdateFragmentDeathWithSpread(entity, 7, 0x100000, 0xC0000);
}

/**
 * @brief During attack, enter grab state when the target/player coordinate test
 * and time-stop test allow it; otherwise submit the contact record outside grab
 * state.
 */
void Imp_OnContact(struct EwramData_EntityData *entity)
{
    struct PlayerContactDamage contactDamage;
    s32 decoy = 0;
    struct EwramData_EntityData *target;
    struct EwramData_EntityData *player;

    contactDamage.attack = entity->attack;
    contactDamage.attributes = decoy;
    contactDamage.unused = decoy;
    contactDamage.reaction = decoy;
    contactDamage.sourceX = entity->posX.whole;
    contactDamage.sourceY = entity->posY.whole;
    target = gEwramData->playerState.enemyTarget;
    player = gEwramData->playerState.player;
    if (target->posX.whole != player->posX.whole)
        decoy = target->posY.whole != player->posY.whole;
    if (entity->state == IMP_STATE_GRAB)
        return;
    if (entity->state == IMP_STATE_ATTACK && !Entity_IsTimeStopped(entity) && !decoy)
    {
        entity->state = IMP_STATE_GRAB;
        entity->stage = 0;
        entity->subState = 0;
        return;
    }
    Player_ApplyContactDamage(&contactDamage);
}

/**
 * @brief Initialize hidden, show animation 3 when activated and follow 40
 * pixels above the target; hide again when released.
 */
void ImpGrabIndicator_Update(struct EwramData_EntityData *entity)
{
    void *palette = sImpTinyDevilPalette;
    void *sprite = sImpTinyDevilSpriteSheet;
    u8 *graphics = sImpTinyDevilGfx;
    s32 gfx;

    switch (entity->state)
    {
        case IMP_GRAB_INDICATOR_STATE_INIT:
            entity->scrollWithBg = 1;
            gfx = ObjGfx_Find(graphics);
            Sprite_Attach(entity, sprite, gfx, (s8)ObjPalette_FindOrLoad(palette));
            entity->drawFunc = Sprite_DrawEntity;
            entity->hidden = 1;
            entity->state++;
            break;
        case IMP_GRAB_INDICATOR_STATE_HIDDEN:
            break;
        case IMP_GRAB_INDICATOR_STATE_SHOW:
            entity->hidden = 0;
            Anim_StartIndexed(entity, 3, 0, 1);
            entity->state++;
        case IMP_GRAB_INDICATOR_STATE_FOLLOW:
            entity->posX.whole = Target_GetX(entity);
            entity->posY.whole = Target_GetY(entity) - 0x280000;
            Anim_Update(entity);
            break;
        case IMP_GRAB_INDICATOR_STATE_HIDE:
            entity->hidden = 1;
            entity->state = IMP_GRAB_INDICATOR_STATE_HIDDEN;
            break;
    }
}

/**
 * @brief Start below the owner with 1.5 times its vertical velocity, fall,
 * apply the visibility table and delete after the timer or screen-Y limit.
 */
void ImpDeathPiece_Update(struct EwramData_EntityData *entity)
{
    void *palette = sImpTinyDevilPalette;
    void *sprite = sImpTinyDevilSpriteSheet;
    u8 *graphics = sImpTinyDevilGfx;
    struct EwramData_EntityData *other = &gEwramData->entityData[entity->ext.imp.linkIndex];
    s32 gfx;

    switch (entity->state)
    {
        case IMP_PIECE_STATE_INIT:
            entity->scrollWithBg = 1;
            gfx = ObjGfx_Find(graphics);
            Sprite_Attach(entity, sprite, gfx, (s8)ObjPalette_FindOrLoad(palette));
            entity->drawFunc = Sprite_DrawEntity;
            entity->animFrame = 0x15;
            entity->spriteLayer = 3;
            entity->posX.whole = other->posX.whole;
            entity->posY.whole = other->posY.whole + 0x40000;
            entity->velY.whole = other->velY.whole * 3 / 2;
            entity->timer = 0;
            entity->state++;
            break;
        case IMP_PIECE_STATE_FALL:
            entity->posY.whole += entity->velY.whole;
            if (entity->timer++ > 50 || entity->posY.part16.integer > 170)
                entity->state = IMP_PIECE_STATE_DELETE;
            break;
        case IMP_PIECE_STATE_DELETE:
            entity->deleteRequested = 1;
            break;
    }
    entity->hidden = Entity_GetVisibilityPattern(entity->timer);
}

/**
 * @brief Clear velocity and acceleration, face the target and reset state IMP_STATE_FLIGHT
 * with zero stage and substate.
 */
void Imp_ResetFlight(struct EwramData_EntityData *entity)
{
    entity->velX.whole = 0;
    entity->velY.whole = 0;
    entity->accelX.whole = 0;
    entity->accelY.whole = 0;
    Entity_FaceTarget(entity);
    entity->state = IMP_STATE_FLIGHT;
    entity->stage = 0;
    entity->subState = 0;
}

/**
 * @brief Start animation 0 once and then advance it. Bestiary preview
 * (IMP_STATE_PREVIEW).
 */
void Imp_UpdateBestiaryPreview(struct EwramData_EntityData *entity)
{
    switch (entity->subState)
    {
        case 0:
            Anim_StartIndexed(entity, 0, 0, 1);
            entity->subState++;
        case 1:
            Anim_Update(entity);
            break;
    }
}

/**
 * @brief Resolve damage, subtract health, show damage and flash; start the
 * death sequence on lethal damage.
 */
void Imp_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit)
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
        Imp_UpdateDeath(entity);
    }
}

/**
 * @brief Create the indicator callback in effect slots and store its slot in
 * the parent; return 1 on success, otherwise 0.
 */
s32 Imp_CreateGrabIndicator(struct EwramData_EntityData *entity)
{
    s32 created = 0;
    struct EwramData_EntityData *child = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, ImpGrabIndicator_Update);

    if (child != NULL)
    {
        entity->ext.imp.linkIndex = ENTITY_INDEX(child);
        created = 1;
    }
    return created;
}

/**
 * @brief Create a falling death piece with the parent slot in its owner field;
 * return 1 on success, otherwise 0.
 */
s32 Imp_SpawnDeathPiece(struct EwramData_EntityData *entity)
{
    s32 created = 0;
    struct EwramData_EntityData *child = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, ImpDeathPiece_Update);

    if (child != NULL)
    {
        child->ext.imp.linkIndex = ENTITY_INDEX_PAIR(entity);
        created = 1;
    }
    return created;
}

/**
 * @brief C52F4 | Tiny Devil create: load the graphics (delete the enemy
 * when that fails), sprite 1, hit boxes, layer 4, state TINY_DEVIL_STATE_FLIGHT; TINY_DEVIL_STATE_PREVIEW
 * instead when bestiaryPreview is set.
 */
void EnemyTinyDevilCreate(struct EwramData_EntityData *entity)
{
    void *palette = sImpTinyDevilPalette;
    void *sprite = sImpTinyDevilSpriteSheet;
    u8 *graphics = sImpTinyDevilGfx;

    if (!Entity_LoadGraphics(entity, graphics, palette, 1, sprite))
    {
        EntityDelete(entity);
        return;
    }
    Anim_StartIndexed(entity, 1, 0, 1);
    Anim_Update(entity);
    Enemy_ResetFromTemplate(entity);
    entity->spriteLayer = 4;
    entity->state = TINY_DEVIL_STATE_FLIGHT;
    entity->stage = 0;
    entity->subState = 0;
    if (gEwramData->gameState.bestiaryPreview)
    {
        entity->state = TINY_DEVIL_STATE_PREVIEW;
        return;
    }
    Entity_EnableBoxes(entity, Enemy_OnContact, TinyDevil_OnHit);
}

/**
 * @brief C5384 | Tiny Devil update: TINY_DEVIL_STATE_PREVIEW TinyDevil_UpdateBestiaryPreview, 0xFF
 * TinyDevil_UpdateDeath. Otherwise Player_TrackEntity on the screen, collision and done
 * when Enemy_IsStunned holds; state TINY_DEVIL_STATE_ATTACK at the target position becomes state TINY_DEVIL_STATE_FLIGHT;
 * run the state (1 TinyDevil_UpdateFlight, 2 TinyDevil_UpdateAttack), Entity_AnimateWithBoxes and
 * Enemy_CheckHitPlayer.
 */
void EnemyTinyDevilUpdate(struct EwramData_EntityData *entity)
{
    struct HitResult result;

    if (entity->state == TINY_DEVIL_STATE_PREVIEW)
    {
        TinyDevil_UpdateBestiaryPreview(entity);
        return;
    }
    if (entity->state == TINY_DEVIL_STATE_DEATH)
    {
        TinyDevil_UpdateDeath(entity);
        return;
    }
    if (Entity_IsInRect(entity, (s16)(-16), 0, 272, 176))
        Player_TrackEntity(entity);
    if (Enemy_IsStunned(entity))
    {
        Hit_CheckWithPlayer(&result, entity);
        return;
    }
    if (Target_GetX(entity) == entity->posX.whole && Target_GetY(entity) == entity->posY.whole
        && entity->state == TINY_DEVIL_STATE_ATTACK)
    {
        entity->state = TINY_DEVIL_STATE_FLIGHT;
        entity->stage = 0;
        entity->subState = 0;
    }
    switch (entity->state)
    {
        case TINY_DEVIL_STATE_FLIGHT:
            TinyDevil_UpdateFlight(entity);
            break;
        case TINY_DEVIL_STATE_ATTACK:
            TinyDevil_UpdateAttack(entity);
            break;
    }
    Entity_AnimateWithBoxes(entity);
    Enemy_CheckHitPlayer(entity);
}

/**
 * @brief Oscillate around the target using randomized axis turning points;
 * enter attack state TINY_DEVIL_STATE_ATTACK when the flight countdown expires on screen.
 */
void TinyDevil_UpdateFlight(struct EwramData_EntityData *entity)
{
    s32 dx = Entity_GetTargetDistanceX(entity);
    s32 dy = Entity_GetTargetDistanceY(entity);

    if (Target_GetX(entity) == entity->posX.whole && Target_GetY(entity) == entity->posY.whole)
    {
        switch (entity->stage)
        {
            case 0:
                entity->velX.whole = 0;
                entity->accelX.whole = 0;
                entity->velY.whole = 0;
                entity->accelY.whole = 0;
                entity->stage++;
            case 1:
                entity->velY.whole = Cos((u16)entity->ext.tinyDevil.bobPhase) / 4;
                entity->ext.tinyDevil.bobPhase += 0x200;
                entity->posY.whole += entity->velY.whole;
                entity->velY.whole += entity->accelY.whole;
                return;
        }
    }
    else
    {
        entity->stage = 0;
    }
    if ((s16)entity->ext.tinyDevil.attackTimer != 0)
        entity->ext.tinyDevil.attackTimer--;
    Entity_FaceTarget(entity);
    switch (entity->subState)
    {
        case 0:
            if ((s16)entity->ext.tinyDevil.attackTimer == 0)
                entity->ext.tinyDevil.attackTimer = RandomNumberGenerator() % 500 + 100;
            entity->ext.tinyDevil.flags = 0;
            if (entity->animScriptIndex != 1)
                Anim_StartIndexed(entity, 1, 0, 1);
            entity->accelX.whole = 0x200;
            entity->accelY.whole = 0x400;
            if (dx > 0)
            {
                entity->ext.tinyDevil.offsetX = RandomNumberGenerator() % 25 - 25;
                entity->accelX.whole = -entity->accelX.whole;
                entity->ext.tinyDevil.flags &= ~TINY_DEVIL_FLAG_X_POSITIVE;
            }
            else
            {
                entity->ext.tinyDevil.offsetX = 25 - RandomNumberGenerator() % 25;
                entity->ext.tinyDevil.flags |= TINY_DEVIL_FLAG_X_POSITIVE;
            }
            if (dy > 25)
            {
                entity->ext.tinyDevil.offsetY = RandomNumberGenerator() % 25 - 20;
                entity->accelY.whole = -entity->accelY.whole;
                entity->ext.tinyDevil.flags &= ~TINY_DEVIL_FLAG_Y_UPPER;
            }
            else
            {
                entity->ext.tinyDevil.offsetY = -70 - RandomNumberGenerator() % 25;
                entity->ext.tinyDevil.flags |= TINY_DEVIL_FLAG_Y_UPPER;
            }
            entity->subState++;
            break;
        case 1:
            if (entity->ext.tinyDevil.flags & TINY_DEVIL_FLAG_X_POSITIVE)
            {
                if (entity->ext.tinyDevil.flags & TINY_DEVIL_FLAG_X_REACHED)
                {
                    if (entity->velX.whole <= 0)
                    {
                        entity->ext.tinyDevil.flags &= ~TINY_DEVIL_FLAG_X_REACHED;
                        entity->subState = 0;
                    }
                }
                else
                {
                    if (entity->velX.whole > Q16(1.5))
                        entity->velX.whole = Q16(1.5);
                    if (dx >= entity->ext.tinyDevil.offsetX)
                    {
                        entity->ext.tinyDevil.flags |= TINY_DEVIL_FLAG_X_REACHED;
                        if (entity->velX.whole > Q16(1))
                            entity->accelX.whole = -(entity->accelX.whole * 3);
                        else
                            entity->accelX.whole = -entity->accelX.whole;
                    }
                }
            }
            else
            {
                if (entity->ext.tinyDevil.flags & TINY_DEVIL_FLAG_X_REACHED)
                {
                    if (entity->velX.whole >= 0)
                    {
                        entity->ext.tinyDevil.flags &= ~TINY_DEVIL_FLAG_X_REACHED;
                        entity->subState = 0;
                    }
                }
                else
                {
                    if (entity->velX.whole < -Q16(1.5))
                        entity->velX.whole = -Q16(1.5);
                    if (dx <= entity->ext.tinyDevil.offsetX)
                    {
                        entity->ext.tinyDevil.flags |= TINY_DEVIL_FLAG_X_REACHED;
                        if (entity->velX.whole < -Q16(1))
                            entity->accelX.whole = -(entity->accelX.whole * 3);
                        else
                            entity->accelX.whole = -entity->accelX.whole;
                    }
                }
            }

            if (entity->ext.tinyDevil.flags & TINY_DEVIL_FLAG_Y_UPPER)
            {
                if (entity->ext.tinyDevil.flags & TINY_DEVIL_FLAG_Y_REACHED)
                {
                    if (entity->velY.whole <= 0)
                    {
                        entity->ext.tinyDevil.flags &= ~TINY_DEVIL_FLAG_Y_REACHED;
                        entity->subState = 0;
                    }
                }
                else
                {
                    if (entity->velY.whole > Q16(0.5))
                        entity->velY.whole = Q16(0.5);
                    if (dy >= entity->ext.tinyDevil.offsetY)
                    {
                        entity->ext.tinyDevil.flags |= TINY_DEVIL_FLAG_Y_REACHED;
                        if (entity->velY.whole > Q16(1))
                            entity->accelY.whole = -(entity->accelY.whole * 3);
                        else
                            entity->accelY.whole = -entity->accelY.whole;
                    }
                }
            }
            else
            {
                if (entity->ext.tinyDevil.flags & TINY_DEVIL_FLAG_Y_REACHED)
                {
                    if (entity->velY.whole >= 0)
                    {
                        entity->ext.tinyDevil.flags &= ~TINY_DEVIL_FLAG_Y_REACHED;
                        entity->subState = 0;
                    }
                }
                else
                {
                    if (entity->velY.whole < -Q16(0.5))
                        entity->velY.whole = -Q16(0.5);
                    if (dy <= entity->ext.tinyDevil.offsetY)
                    {
                        entity->ext.tinyDevil.flags |= TINY_DEVIL_FLAG_Y_REACHED;
                        if (entity->velY.whole < -Q16(1))
                            entity->accelY.whole = -(entity->accelY.whole * 3);
                        else
                            entity->accelY.whole = -entity->accelY.whole;
                    }
                }
            }
            break;
    }
    if ((s16)entity->ext.tinyDevil.attackTimer == 0 && !EntityIsOutsideScreen(entity, 4))
    {
        entity->velX.whole = 0;
        entity->accelX.whole = 0;
        entity->velY.whole = 0;
        entity->accelY.whole = 0;
        entity->state = TINY_DEVIL_STATE_ATTACK;
        entity->stage = 0;
        entity->subState = 0;
    }
    entity->posX.whole += entity->velX.whole;
    entity->posY.whole += entity->velY.whole;
    entity->velX.whole += entity->accelX.whole;
    entity->velY.whole += entity->accelY.whole;
}

/**
 * @brief Spring sideways and upward, abort near a screen edge or create a
 * projectile after the delay, then return to flight.
 */
void TinyDevil_UpdateAttack(struct EwramData_EntityData *entity)
{
    s32 dx;

    Target_GetX(entity);
    Target_GetY(entity);
    dx = Entity_GetTargetDistanceX(entity);
    Entity_GetTargetDistanceY(entity);
    switch (entity->subState)
    {
        case TINY_DEVIL_ATTACK_START:
            entity->velY.whole = 0;
            entity->accelY.whole = 0;
            entity->velX.whole = Q16(1);
            entity->accelX.whole = 0x800;
            if (dx > 0)
                entity->accelX.whole = -entity->accelX.whole;
            else
                entity->velX.whole = -entity->velX.whole;
            entity->velY.whole = -Q16(1);
            entity->accelY.whole = 0x800;
            entity->timer = 0;
            entity->subState = TINY_DEVIL_ATTACK_SPRING;
        case TINY_DEVIL_ATTACK_SPRING:
            Entity_FaceTarget(entity);
            if (Entity_IsNearScreenEdge(entity, 8))
            {
                entity->state = TINY_DEVIL_STATE_FLIGHT;
                entity->stage = 0;
                entity->subState = 0;
                break;
            }
            if (entity->timer++ > 30)
            {
                if (entity->animScriptIndex != 2)
                    Anim_StartIndexed(entity, 2, 0, 1);
                TinyDevil_SpawnProjectile(entity);
                entity->velX.whole = 0;
                entity->accelX.whole = 0;
                entity->velY.whole = 0;
                entity->accelY.whole = 0;
                entity->timer = 0;
                entity->subState = TINY_DEVIL_ATTACK_THROW;
            }
            break;
        case TINY_DEVIL_ATTACK_THROW:
            if (entity->timer++ > 80)
            {
                entity->timer = 0;
                entity->state = TINY_DEVIL_STATE_FLIGHT;
                entity->stage = 0;
                entity->subState = 0;
            }
            if (entity->timer == 40 && entity->animScriptIndex != 1)
                Anim_StartIndexed(entity, 1, 0, 1);
            break;
    }
    entity->posX.whole += entity->velX.whole;
    entity->posY.whole += entity->velY.whole;
    entity->velX.whole += entity->accelX.whole;
    entity->velY.whole += entity->accelY.whole;
}

/**
 * @brief Drop rewards, restore the palette and fall while running the fragment-
 * death effect; request deletion below Y 170.
 */
void TinyDevil_UpdateDeath(struct EwramData_EntityData *entity)
{
    switch (entity->subState)
    {
        case 0:
            PlaySong(0x72);
            Enemy_DropRewards(entity);
            entity->palette = entity->basePalette;
            entity->timer = 50;
            entity->state = TINY_DEVIL_STATE_DEATH;
            entity->subState++;
            entity->animFrame = 20;
            entity->velY.whole = Q16(0.5);
        case 1:
            entity->posY.whole += entity->velY.whole;
            if (entity->posY.part16.integer > 170)
                entity->deleteRequested = 1;
            break;
    }
    Enemy_UpdateFragmentDeathWithSpread(entity, 7, 0x100000, 0xC0000);
}

/* Integer part of a - b (16.16), rounded towards zero. */
#define PIXEL_DIFF(a, b) ((a) - (b) < 0 ? -(((b) - (a)) >> 16) : ((a) - (b)) >> 16)

/**
 * @brief Create the projectile, aim toward the target offset, enable its attack
 * box and allocate an affine slot; return NULL after cleanup on failure.
 */
struct EwramData_EntityData *TinyDevil_SpawnProjectile(struct EwramData_EntityData *entity)
{
    void *palette = sImpTinyDevilPalette;
    void *sprite = sImpTinyDevilSpriteSheet;
    u8 *graphics = sImpTinyDevilGfx;
    struct EwramData_EntityData *child = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, TinyDevilProjectile_Update);
    s32 targetX;
    s32 targetY;
    s32 slot;
    u16 dx;
    u16 dy;
    struct BgLayerState *bg;

    if (child == NULL)
        return NULL;
    if (!Entity_LoadGraphics(child, graphics, palette, 1, sprite))
    {
        EntityDelete(child);
        return NULL;
    }
    child->scrollWithBg = 1;
    child->spriteLayer = entity->spriteLayer - 1;
    child->attack = entity->attack;
    child->posX.whole = entity->posX.whole;
    child->posY.whole = entity->posY.whole + 0x80000;
    if (Entity_GetTargetDistanceX(child) < 0)
        child->posX.whole += 0x100000;
    else
        child->posX.whole -= 0x100000;
    targetX = Target_GetX(child) + (&gEwramData->bgInfo[1])->xPos.whole;
    targetY = Target_GetY(child) + (&gEwramData->bgInfo[1])->yPos.whole - 0x200000;
    Entity_AimVelocityAtPointByDistance(child, targetX, targetY, 0x30000);
    Anim_StartIndexed(child, 4, 0, 0);
    Anim_Update(child);
    Hit_Enable(child, 10, TinyDevilProjectile_OnContact, 0);
    HitBox_SetAttackRaw(child, HITBOX(-5, -5, 10, 10));
    slot = ObjAffine_Alloc(1);
    if (slot < 0)
    {
        EntityDelete(child);
        return NULL;
    }
    bg = &gEwramData->bgInfo[1];
    targetX -= bg->xPos.whole;
    targetY -= bg->yPos.whole;
    dx = PIXEL_DIFF(targetX, child->posX.whole);
    dy = PIXEL_DIFF(targetY, child->posY.whole);
    child->affineIndex = slot;
    ObjAffine_Set(ArcTan2(dx, dy) + 0x9800, 0x10000, 0x10000, 0, 0, child->affineIndex);
    return child;
}

/**
 * @brief Wait through randomized animation repetitions, then move with affine
 * rotation enabled; free the affine slot and request deletion after the flight
 * timer.
 */
void TinyDevilProjectile_Update(struct EwramData_EntityData *entity)
{
    if (Enemy_PreUpdate(entity))
        return;
    switch (entity->state)
    {
        case TINY_DEVIL_PROJECTILE_STATE_INIT:
            entity->state = TINY_DEVIL_PROJECTILE_STATE_WAIT;
        case TINY_DEVIL_PROJECTILE_STATE_WAIT:
            if (entity->animDone)
            {
                if ((s16)++entity->ext.tinyDevil.attackTimer > RandomNumberGenerator() % 5 + 1)
                {
                    Anim_StartIndexed(entity, 6, 0, 0);
                    entity->affine = 1;
                    entity->state++;
                    PlaySong(SE_THROW);
                }
                else
                {
                    Anim_StartIndexed(entity, 5, 0, 0);
                }
            }
            break;
        case TINY_DEVIL_PROJECTILE_STATE_FLY:
            entity->posX.whole += entity->velX.whole;
            entity->posY.whole += entity->velY.whole;
            entity->velX.whole += entity->accelX.whole;
            entity->velY.whole += entity->accelY.whole;
            if (entity->timer++ > 60)
            {
                ObjAffine_Free(entity->affineIndex);
                entity->deleteRequested = 1;
            }
            break;
    }
    Anim_Update(entity);
    Enemy_CheckHitPlayer(entity);
}

/**
 * @brief Start animation 1 once, then advance it. Bestiary preview
 * (TINY_DEVIL_STATE_PREVIEW).
 */
void TinyDevil_UpdateBestiaryPreview(struct EwramData_EntityData *entity)
{
    if (entity->subState == 0)
    {
        Anim_StartIndexed(entity, 1, 0, 1);
        entity->subState++;
    }
    Anim_Update(entity);
}

/**
 * @brief Apply damage and reset to death TINY_DEVIL_STATE_DEATH on lethal damage.
 */
void TinyDevil_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit)
{
    if (Enemy_TakeDamage(entity, attacker, hit))
    {
        entity->state = TINY_DEVIL_STATE_DEATH;
        entity->stage = 0;
        entity->subState = 0;
    }
}

/**
 * @brief Submit the attack contact record, free the affine slot and request
 * projectile deletion.
 */
void TinyDevilProjectile_OnContact(struct EwramData_EntityData *entity)
{
    struct PlayerContactDamage contactDamage;

    contactDamage.attack = entity->attack;
    contactDamage.attributes = 0;
    contactDamage.unused = 0;
    contactDamage.reaction = 0;
    contactDamage.sourceX = entity->posX.whole;
    contactDamage.sourceY = entity->posY.whole;
    Player_ApplyContactDamage(&contactDamage);
    ObjAffine_Free(entity->affineIndex);
    entity->deleteRequested = 1;
}

/**
 * @brief Return 1 outside the inclusive inset rectangle of the 240x160 screen,
 * otherwise 0; the inset is supplied in pixels.
 */
s32 Entity_IsNearScreenEdge(struct EwramData_EntityData *entity, s32 margin)
{
    if ((s16)entity->posX.part16.integer >= margin && (s16)entity->posX.part16.integer <= 240 - margin
        && (s16)entity->posY.part16.integer >= margin && (s16)entity->posY.part16.integer <= 160 - margin)
        return 0;
    return 1;
}

/**
 * @brief C5BDC | Ukoback create: load the graphics (delete the enemy when
 * that fails), hit boxes, layer 4; UKOBACK_STATE_PREVIEW when bestiaryPreview is set,
 * otherwise collision callbacks, stopped, Entity_FaceTarget and UKOBACK_STATE_WALK.
 */
void EnemyUkobackCreate(struct EwramData_EntityData *entity)
{
    if (!Ukoback_LoadGraphics(entity))
    {
        EntityDelete(entity);
        return;
    }
    Enemy_ResetFromTemplate(entity);
    entity->spriteLayer = 4;
    if (gEwramData->gameState.bestiaryPreview)
    {
        entity->state = UKOBACK_STATE_PREVIEW;
        entity->stage = 0;
        entity->subState = 0;
        return;
    }
    Entity_EnableBoxes(entity, Ukoback_OnContact, Ukoback_OnHit);
    entity->accelX.whole = 0;
    entity->velX.whole = 0;
    entity->accelY.whole = 0;
    entity->velY.whole = 0;
    entity->ext.ukoback.fireballCount = 0;
    Entity_FaceTarget(entity);
    entity->state = UKOBACK_STATE_WALK;
    entity->stage = 0;
    entity->subState = 0;
}

/**
 * @brief Find or load graphics and palette, attach the sprite and start
 * animation 0; return 0 on failure, 1 on success.
 */
s32 Ukoback_LoadGraphics(struct EwramData_EntityData *entity)
{
    void *palette = sUkobackPalette;
    void *sprite = sUkobackSpriteSheet;
    u8 *graphics = sUkobackGfx;
    s32 gfx = ObjGfx_Find(graphics);
    s8 paletteIndex;

    if (gfx < 0)
    {
        gfx = ObjGfx_LoadResource(graphics, 0);
        if (gfx < 0)
            return 0;
    }
    paletteIndex = ObjPalette_FindOrLoadVariant(palette, 0);
    if (paletteIndex == -1)
        return 0;
    entity->basePalette = paletteIndex;
    if (!Sprite_Attach(entity, sprite, gfx, entity->basePalette))
        return 0;
    if (!Anim_StartIndexed(entity, 0, 0, 1))
        return 0;
    Anim_Update(entity);
    entity->drawFunc = Sprite_DrawEntity;
    return 1;
}
