/*
 * Succubus.
 */
#include "core.h"
#include "player_core.h"
#include "graphics.h"
#include "entity_util.h"
#include "structs/ewram.h"
#include "sound.h"
#include "structs/entity_render_flags.h"
#include "enemy_common.h"
#include "entity_common.h"
#include "math_anim.h"
#include "obj_gfx.h"
#include "obj_palette.h"
#include "data/data_118B48.h"
#include "hitbox.h"
#include "damage_numbers.h"
#include "entity_motion.h"
#include "effects.h"
#include "player_soma.h"
#include "entity_hit.h"

void Succubus_UpdateWalk(struct EwramData_EntityData *entity);
void Succubus_UpdateAttack(struct EwramData_EntityData *entity);
u8 Succubus_LoadGraphics(struct EwramData_EntityData *);
void Succubus_DamagePlayerOnContact(struct EwramData_EntityData *entity);
void Succubus_OnHit(struct EwramData_EntityData *entity, struct EwramData_EntityData *attacker, u16 *hit);

/* States of Succubus (entity->state), named after the update function the dispatcher calls. */
enum {
    SUCCUBUS_STATE_WALK = 0,
    SUCCUBUS_STATE_ATTACK = 1,
    SUCCUBUS_STATE_FRAGMENT_DEATH = 2,
    SUCCUBUS_STATE_ANIM_ONLY = 3,
};

/* entity->subState of Succubus_UpdateWalk */
enum {
    SUCCUBUS_WALK_DISGUISED = 0,
    SUCCUBUS_WALK_APPEAR = 1,
    SUCCUBUS_WALK_WALK = 2,
    SUCCUBUS_WALK_BACK_OFF = 3,
    SUCCUBUS_WALK_PAUSE = 4,
};

/* entity->subState of Succubus_UpdateAttack */
enum {
    SUCCUBUS_ATTACK_WIND_UP = 0,
    SUCCUBUS_ATTACK_AIM = 1,
    SUCCUBUS_ATTACK_DASH = 2,
    SUCCUBUS_ATTACK_GRAB = 10,
    SUCCUBUS_ATTACK_RECOVER = 11,
};

/**
 * @brief 93C34 | Succubus update (as EnemyDevilUpdate): skipped while off
 * screen unless dying, hidden off screen (hidden), SUCCUBUS_STATE_WALK / _ATTACK
 * (Succubus_UpdateWalk / Succubus_UpdateAttack), _FRAGMENT_DEATH, _ANIM_ONLY;
 * contact test unless dying or holding is set. The "previous frame" compared
 * before Entity_UpdateBoxes is uninitialised in the original.
 */
void EnemySuccubusUpdate(struct EwramData_EntityData *entity)
{
    struct HitResult result;
    u8 previous;

    if (entity->state != SUCCUBUS_STATE_FRAGMENT_DEATH)
    {
        if (EntityIsOutsideScreen(entity, 4))
            return;
        if (Entity_IsInRect(entity, -16, 0, 272, 176))
            Player_TrackEntity(entity);
    }
    if (EntityIsOutsideScreen(entity, 4))
        entity->hidden = 1;
    else
        entity->hidden = 0;
    if (Enemy_IsStunned(entity))
    {
        if (entity->state != SUCCUBUS_STATE_FRAGMENT_DEATH && (s8)entity->ext.succubus.holding == 0)
            Hit_CheckWithPlayer(&result, entity);
        return;
    }
    switch (entity->state)
    {
    case SUCCUBUS_STATE_WALK:
        Succubus_UpdateWalk(entity);
        break;
    case SUCCUBUS_STATE_ATTACK:
        Succubus_UpdateAttack(entity);
        break;
    case SUCCUBUS_STATE_FRAGMENT_DEATH:
        Enemy_UpdateFragmentDeath(entity);
        break;
    case SUCCUBUS_STATE_ANIM_ONLY:
        Anim_Update(entity);
        return;
    }
    Anim_Update(entity);
    if (previous != entity->animFrame)
        Entity_UpdateBoxes(entity);
    if (entity->state != SUCCUBUS_STATE_FRAGMENT_DEATH && (s8)entity->ext.succubus.holding == 0)
        Hit_CheckWithPlayer(&result, entity);
}

void EnemySuccubusCreate(struct EwramData_EntityData *entity)
{
    if (!Succubus_LoadGraphics(entity))
    {
        EntityDelete(entity);
        return;
    }
    Anim_StartIndexed(entity, 10, 0, 1);
    Anim_Update(entity);
    Enemy_ResetFromTemplate(entity);
    if (gEwramData->gameState.bestiaryPreview)
    {
        entity->state = SUCCUBUS_STATE_ANIM_ONLY;
        Anim_StartIndexed(entity, 1, 0, 1);
        Anim_Update(entity);
        return;
    }
    if (Anim_GetMaxBoxCount(entity) > 1)
        Hit_EnableContact(entity, 8, Succubus_DamagePlayerOnContact, Succubus_OnHit);
    else
        Hit_Enable(entity, 8, Succubus_DamagePlayerOnContact, Succubus_OnHit);
    Entity_UpdateBoxes(entity);
    Entity_SnapToGround(entity);
    entity->spriteLayer = 9;
    if (entity->spawnParam0 == 0)
    {
        entity->state = SUCCUBUS_STATE_WALK;
        entity->ext.succubus.intro = 1;
        entity->subState = 0;
    }
    else
    {
        Anim_StartIndexed(entity, 1, 0, 1);
        entity->subState = SUCCUBUS_WALK_WALK;
        entity->ext.succubus.intro = 0;
        entity->ext.succubus.holding = 0;
    }
    entity->velY.whole = Q16(1);
    entity->accelY.whole = 0x1800;
}

/**
 * @brief 93E04 | Enemy AI (subState): growls (song 0x1C7) once the player is
 * near and wakes when provoked is set or the player is in front; walks
 * towards (SUCCUBUS_STATE_FRAGMENT_DEATH) / away from (SUCCUBUS_STATE_ANIM_ONLY) the player at 0.375 px, turning
 * every 30 frames. Facing the player (Target_GetFlipXOrOpposite) within 0x32 px, after a
 * landing (PLAYER_ACTION_ANY_WEAPON) it may lunge (velX 2.5 px, two dust puffs
 * via Afterimage_Create, SUCCUBUS_WALK_PAUSE for 40 frames) once per landing (dodgeChecked);
 * attacks (SUCCUBUS_STATE_ATTACK) at random when the player is in the 0x50 box.
 */
void Succubus_UpdateWalk(struct EwramData_EntityData *entity)
{
    s32 found2;
    s32 land;

    switch (entity->subState)
    {
    case SUCCUBUS_WALK_DISGUISED:
        entity->flipX = Entity_IsTargetRight(entity);
        if (!entity->ext.succubus.seen
            && Target_IsInRect((s16)(entity->posX.part16.integer - 0x5A), (s16)(entity->posY.part16.integer - 0x40), 0xB4, 0x46))
        {
            entity->ext.succubus.seen = 1;
            PlaySong(0x1C7);
        }
        if (entity->ext.succubus.provoked == 1
            || Target_IsInRect((s16)(entity->posX.part16.integer - 0x1E), (s16)(entity->posY.part16.integer - 0x40), 0x3C, 0x46))
        {
            entity->subState++;
            Anim_StartIndexed(entity, 0, 0, 0);
        }
        break;
    case SUCCUBUS_WALK_APPEAR:
        if (entity->animStep == 5 && entity->animTimer == 0)
            PlaySong(0x1C8);
        if (entity->animDone)
        {
            Anim_StartIndexed(entity, 1, 0, 1);
            entity->subState++;
            entity->timer = 0;
            entity->ext.succubus.intro = 0;
            entity->ext.succubus.holding = 0;
        }
        break;
    case SUCCUBUS_WALK_WALK:
        if (entity->timer++ > 0x1D)
        {
            entity->timer = 0;
            entity->flipX = Entity_IsTargetRight(entity);
            if (entity->flipX)
                entity->velX.whole = Q16(0.375);
            else
                entity->velX.whole = -Q16(0.375);
        }
        if (entity->flipX == (s8)Target_GetFlipXOrOpposite(entity)
            && Target_IsInRect((s16)(entity->posX.part16.integer - 0x32), (s16)(entity->posY.part16.integer - 0x50), 0x64, 0xA0))
        {
            land = Player_GetFocusedActionFlags() & PLAYER_ACTION_ANY_WEAPON;
            if (!land)
            {
                entity->ext.succubus.dodgeChecked = land;
            }
            else if (!entity->ext.succubus.dodgeChecked)
            {
                if (!(RandomNumberGenerator() & 1))
                {
                    if (entity->flipX)
                        entity->velX.whole = -Q16(2.5);
                    else
                        entity->velX.whole = Q16(2.5);
                    entity->subState = SUCCUBUS_WALK_PAUSE;
                    entity->timer = 0;
                    Afterimage_Create(entity, 0x38, 0xC, 0x10);
                    Afterimage_Create(entity, 0x38, 6, 0x10);
                    if ((RandomNumberGenerator() & 0x7F) <= 0x2F)
                        PlaySong(0x1C8);
                    break;
                }
                entity->ext.succubus.dodgeChecked = 1;
            }
        }
        Entity_MoveWithCollision(entity, 0x10000, -0x200000, 0x40000, 8);
        if (Target_IsInRect((s16)(entity->posX.part16.integer - 0x28), (s16)(entity->posY.part16.integer - 0x50), 0x50, 0xA0))
        {
            if (!(RandomNumberGenerator() & 1))
            {
                entity->state = SUCCUBUS_STATE_ATTACK;
                entity->subState = 0;
                entity->timer = 0;
                break;
            }
            entity->subState = SUCCUBUS_WALK_BACK_OFF;
            entity->timer = 0;
            entity->velY.whole = Q16(1);
            entity->accelY.whole = 0x1800;
            break;
        }
        if (Entity_ClampXToRoom(entity, 4))
        {
            entity->subState = SUCCUBUS_WALK_BACK_OFF;
            entity->timer = 0;
            entity->velY.whole = Q16(1);
            entity->accelY.whole = 0x1800;
        }
        break;
    case SUCCUBUS_WALK_BACK_OFF:
        if (entity->timer++ > 0x1D)
        {
            entity->timer = 0;
            entity->flipX = Entity_IsTargetRight(entity);
            if (entity->flipX)
                entity->velX.whole = -Q16(0.375);
            else
                entity->velX.whole = Q16(0.375);
        }
        if (entity->flipX == (s8)Target_GetFlipXOrOpposite(entity)
            && Target_IsInRect((s16)(entity->posX.part16.integer - 0x32), (s16)(entity->posY.part16.integer - 0x50), 0x64, 0xA0))
        {
            if (!(Player_GetFocusedActionFlags() & PLAYER_ACTION_ANY_WEAPON))
            {
                entity->ext.succubus.dodgeChecked = 0;
            }
            else if (!entity->ext.succubus.dodgeChecked)
            {
                if (!(RandomNumberGenerator() & 1))
                {
                    if (entity->flipX)
                        entity->velX.whole = -Q16(2.5);
                    else
                        entity->velX.whole = Q16(2.5);
                    entity->subState = SUCCUBUS_WALK_PAUSE;
                    entity->timer = 0;
                    Afterimage_Create(entity, 0x38, 0xC, 0x10);
                    Afterimage_Create(entity, 0x38, 6, 0x10);
                    break;
                }
                entity->ext.succubus.dodgeChecked = 1;
            }
        }
        Entity_MoveWithCollision(entity, 0x10000, -0x200000, 0x40000, 8);
        found2 = Target_IsInRect((s16)(entity->posX.part16.integer - 0x46), (s16)(entity->posY.part16.integer - 0x50), 0x8C, 0xA0);
        if (!found2)
        {
            entity->subState = SUCCUBUS_WALK_WALK;
            entity->timer = found2;
            entity->velY.whole = Q16(1);
            entity->accelY.whole = 0x1800;
            break;
        }
        if (Entity_ClampXToRoom(entity, 4))
        {
            entity->subState = SUCCUBUS_WALK_WALK;
            entity->timer = 0;
            entity->velY.whole = Q16(1);
            entity->accelY.whole = 0x1800;
            break;
        }
        if (Target_IsInRect((s16)(entity->posX.part16.integer - 0x28), (s16)(entity->posY.part16.integer - 0x50), 0x50, 0xA0) && !(RandomNumberGenerator() & 1))
        {
            entity->state = SUCCUBUS_STATE_ATTACK;
            entity->subState = 0;
            entity->timer = 0;
        }
        break;
    case SUCCUBUS_WALK_PAUSE:
        EntityDampVelocityX(entity, 0x18);
        Entity_MoveWithCollision(entity, 0x10000, -0x200000, 0x40000, 8);
        Entity_ClampXToRoom(entity, 4);
        if (entity->timer++ > 0x27)
        {
            entity->subState = SUCCUBUS_WALK_WALK;
            entity->timer = 0;
            entity->velY.whole = Q16(1);
            entity->accelY.whole = 0x1800;
            entity->ext.succubus.dodgeChecked = 0;
        }
        break;
    }
}

/**
 * @brief Attack state machine (SUCCUBUS_STATE_ATTACK): dash at 3 px per frame (sound 0x1C6)
 * in grab mode (lunging = 1); when Succubus_DamagePlayerOnContact latched on
 * (grabbed) hold the player (SUCCUBUS_ATTACK_GRAB.., sound 0x7B), then let go (grabbed
 * = holding = 0) and return to state SUCCUBUS_STATE_WALK.
 */
void Succubus_UpdateAttack(struct EwramData_EntityData *entity)
{
    s32 dx;
    s32 v;

    switch (entity->subState)
    {
    case SUCCUBUS_ATTACK_WIND_UP:
        EntityDampVelocityX(entity, 0x10);
        Entity_MoveWithCollision(entity, 0x10000, -0x200000, 0x40000, 8);
        Entity_ClampXToRoom(entity, 4);
        if (entity->timer++ > 0x27)
        {
            Anim_StartIndexed(entity, 2, 0, 0);
            entity->subState++;
            entity->velX.whole = 0;
            entity->timer = 0;
            PlaySong(0x1C6);
        }
        break;
    case SUCCUBUS_ATTACK_AIM:
        entity->flipX = Entity_IsTargetRight(entity);
        EntityDampVelocityX(entity, 0x18);
        Entity_MoveWithCollision(entity, 0x10000, -0x200000, 0x40000, 8);
        Entity_ClampXToRoom(entity, 4);
        if (entity->animStep > 2)
        {
            if (entity->flipX)
                entity->velX.whole = Q16(3);
            else
                entity->velX.whole = -Q16(3);
            entity->subState++;
            entity->timer = 0;
            entity->ext.succubus.lunging = 1;
            entity->ext.succubus.grabbed = 0;
            Afterimage_Create(entity, 0x38, 0xC, 0x10);
            Afterimage_Create(entity, 0x38, 6, 0x10);
        }
        break;
    case SUCCUBUS_ATTACK_DASH:
        EntityDampVelocityX(entity, 0x18);
        Entity_MoveWithCollision(entity, 0x10000, -0x200000, 0x40000, 8);
        Entity_ClampXToRoom(entity, 4);
        if (entity->ext.succubus.grabbed)
        {
            entity->subState = SUCCUBUS_ATTACK_GRAB;
            entity->timer = 0x10;
            entity->ext.succubus.drainCount = 0;
            entity->ext.succubus.drainTimer = 0x14;
            entity->ext.succubus.escapePresses = 0;
            break;
        }
        if (entity->timer++ > 0x1D)
        {
            Anim_StartIndexed(entity, 1, 0, 1);
            entity->state = 0;
            entity->subState = SUCCUBUS_WALK_WALK;
            entity->timer = 0;
            entity->velY.whole = Q16(1);
            entity->accelY.whole = 0x1800;
            entity->ext.succubus.lunging = 0;
            entity->ext.succubus.drainCount = 0;
            entity->ext.succubus.drainTimer = 0;
        }
        break;
    case SUCCUBUS_ATTACK_GRAB:
        entity->flipX = Entity_IsTargetRight(entity);
        gEwramData->playerState.enemyTarget->flipX = entity->flipX;
        if (entity->timer)
        {
            struct EwramData_EntityData *player;
            s32 y;
            if (entity->flipX)
                dx = -0xC0000;
            else
                dx = 0xC0000;
            player = gEwramData->playerState.player;
            dx = player->posX.whole + dx - entity->posX.whole;
            y = player->posY.whole - entity->posY.whole;
            dx /= entity->timer;
            y /= entity->timer;
            entity->posX.whole += dx;
            entity->posY.whole += y;
            entity->timer--;
        }
        v = ++entity->ext.succubus.drainTimer;
        if (v > 0x2C)
        {
            entity->ext.succubus.drainTimer = 0;
            if (++entity->ext.succubus.drainCount <= 4)
            {
                {
                    struct PlayerContactDamage effect;
                    effect.attack = entity->attack;
                    effect.attributes = 1;
                    effect.unused = 0;
                    effect.reaction = 0;
                    effect.sourceX = entity->posX.whole;
                    effect.sourceY = entity->posY.whole;
                    Player_ApplyContactDamage(&effect);
                }
                PlaySong(0x7B);
                if (entity->flipX)
                    dx = 0x10000;
                else
                    dx = -0x10000;
                entity->posX.whole += dx;
            }
        }
        else if (v == 10)
        {
            if (entity->flipX)
                dx = -0x10000;
            else
                dx = 0x10000;
            entity->posX.whole += dx;
        }
        if ((gEwramData->inputData.playerNewInput & KEY_MASK) && entity->ext.succubus.escapePresses <= 0x63)
            entity->ext.succubus.escapePresses++;
        if (Player_StartScriptedAnimation(0xE, 0, 0, 0) || entity->ext.succubus.drainCount > 4 || entity->ext.succubus.escapePresses > 0x1D)
        {
            Anim_StartIndexed(entity, 3, 0, 0);
            if (entity->flipX)
                entity->velX.whole = -Q16(2.5);
            else
                entity->velX.whole = Q16(2.5);
            entity->accelX.whole = 0;
            entity->velY.whole = Q16(1);
            entity->accelY.whole = 0x1800;
            entity->subState++;
            entity->timer = 0;
            entity->ext.succubus.dodgeChecked = 1;
            entity->ext.succubus.lunging = 0;
            entity->ext.succubus.grabbed = 0;
            entity->ext.succubus.holding = 0;
            entity->ext.succubus.escapePresses = 0;
        }
        break;
    case SUCCUBUS_ATTACK_RECOVER:
        EntityDampVelocityX(entity, 0x18);
        Entity_MoveWithCollision(entity, 0x10000, -0x200000, 0x40000, 8);
        Entity_ClampXToRoom(entity, 4);
        if (entity->timer++ > 0x27)
        {
            Anim_StartIndexed(entity, 1, 0, 1);
            entity->state = SUCCUBUS_STATE_WALK;
            entity->subState = SUCCUBUS_WALK_WALK;
            entity->timer = 0;
            entity->velY.whole = Q16(1);
            entity->accelY.whole = 0x1800;
            entity->ext.succubus.dodgeChecked = 0;
        }
        break;
    }
}

/**
 * @brief Hit: resolve the damage, flash, wake it (provoked = 1), subtract and
 * show the damage; at HP <= 0 drop the rewards and die (state SUCCUBUS_STATE_FRAGMENT_DEATH).
 */
void Succubus_OnHit(struct EwramData_EntityData *entity, struct EwramData_EntityData *attacker, u16 *hit)
{
    s32 damage = Player_CalculateAttackPower(hit[2]);
    damage = Hit_ResolveDamage(entity, attacker, hit, damage);
    entity->hitFlashTimer = 8;
    entity->ext.succubus.provoked = 1;
    {
        u16 hp = entity->hp;
        damage = (s16)damage;
        entity->hp = hp - damage;
    }
    Entity_ShowDamage(entity, (s16)damage, 0);
    if ((s8)entity->ext.succubus.intro != 0)
    {
        entity->ext.succubus.holding = 1;
        if ((s16)entity->hp > 0) return;
        entity->hp = 1;
    }
    if ((s16)entity->hp <= 0)
    {
        Enemy_DropRewards(entity);
        PlaySong(0x1CC);
        Anim_StartIndexed(entity, 9, 0, 0);
        entity->palette = entity->basePalette;
        entity->timer = 0x28;
        entity->state = SUCCUBUS_STATE_FRAGMENT_DEATH;
        entity->subState = 0;
    }
}

/**
 * @brief 946C4 | Same as LegionWalkingCorpse_LoadGraphics.
 */
u8 Succubus_LoadGraphics(struct EwramData_EntityData *entity)
{
    s32 gfx = ObjGfx_LoadResource(sLilithSuccubusGfx, 0);

    if (gfx < 0)
        return 0;
    entity->basePalette = ObjPalette_FindOrLoadVariant(sLilithSuccubusPalette, 0);
    Sprite_Attach(entity, sLilithSuccubusSpriteSheet, gfx, entity->basePalette);
    entity->drawFunc = Sprite_DrawEntity;
    return 1;
}

/**
 * @brief 94710 | When not lunging, Player_ApplyContactDamage with (attack, 0,
 * 0, 0) at the entity position; otherwise grab the player (grabbed = holding =
 * 1, escape presses = 0).
 */
void Succubus_DamagePlayerOnContact(struct EwramData_EntityData *entity)
{
    struct PlayerContactDamage contactDamage;

    if ((s8)entity->ext.succubus.lunging == 0)
    {
        contactDamage.attack = entity->attack;
        contactDamage.attributes = 0;
        contactDamage.unused = 0;
        contactDamage.reaction = 0;
        contactDamage.sourceX = entity->posX.whole;
        contactDamage.sourceY = entity->posY.whole;
        Player_ApplyContactDamage(&contactDamage);
    }
    else
    {
        entity->ext.succubus.grabbed = 1;
        entity->ext.succubus.holding = 1;
        entity->ext.succubus.escapePresses = 0;
    }
}
