/*
 * Lilith: body and shots.
 */
#include "core.h"
#include "graphics.h"
#include "entity_util.h"
#include "player_core.h"
#include "sound.h"
#include "structs/ewram.h"
#include "gameplay.h"
#include "effects.h"
#include "enemy_common.h"
#include "entity_common.h"
#include "hitbox.h"
#include "math_anim.h"
#include "obj_gfx.h"
#include "obj_palette.h"
#include "data/data_118B48.h"
#include "damage_numbers.h"
#include "entity_motion.h"
#include "entity_hit.h"
#include "constants/hit_flags.h"
#include "constants/songs.h"

void Lilith_UpdateWalk(struct EwramData_EntityData *);
void Lilith_UpdateAttack(struct EwramData_EntityData *);
u8 Lilith_LoadGraphics(struct EwramData_EntityData *);
void Lilith_DamagePlayerOnContact(struct EwramData_EntityData *entity);
void Lilith_OnHit(struct EwramData_EntityData *entity, struct EwramData_EntityData *attacker, u16 *hit);
void Lilith_SpawnShot(struct EwramData_EntityData *, s32, s32);
void LilithShot_Update(struct EwramData_EntityData *);
void LilithShot_DamagePlayerOnContact(struct EwramData_EntityData *);
void LilithShot_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit);

/* States of Lilith (entity->state), named after the update function the dispatcher calls. */
enum {
    LILITH_STATE_WALK = 0,
    LILITH_STATE_ATTACK = 1,
    LILITH_STATE_FRAGMENT_DEATH = 2,
    LILITH_STATE_ANIM_ONLY = 3,
};

/* entity->subState of Lilith_UpdateWalk */
enum {
    LILITH_WALK_DISGUISED = 0,
    LILITH_WALK_APPEAR = 1,
    LILITH_WALK_WALK = 2,
    LILITH_WALK_APPROACH = 3,
    LILITH_WALK_PAUSE = 4,
};

/* entity->subState of Lilith_UpdateWalk */
enum {
    LILITH_ATTACK_LUNGE = 0,
    LILITH_ATTACK_LUNGE_MOVE = 1,
    LILITH_ATTACK_LUNGE_HIT = 2,
    LILITH_ATTACK_LUNGE_RECOVER = 3,
    LILITH_ATTACK_SHOOT = 10,
    LILITH_ATTACK_SHOOT_FIRE = 11,
    LILITH_ATTACK_SHOOT_END = 12,
};

/* States of LilithShot (entity->state). */
enum {
    LILITH_SHOT_STATE_FLY = 0,
    LILITH_SHOT_STATE_HIT = 1,
    LILITH_SHOT_STATE_CONTACT = 2,
};

void EnemyLilithUpdate(struct EwramData_EntityData *entity)
{
    /* Original reserves 0x30 bytes for this scratch area. */
    struct HitResult results[3]; /* only results[0] is written; the original reserved 48 bytes */
    u8 frame;
    if (entity->state != LILITH_STATE_FRAGMENT_DEATH)
    {
        if (EntityIsOutsideScreen(entity, 4)) return;
        if (Entity_IsInRect(entity, -16, 0, 0x110, 0xB0)) Player_TrackEntity(entity);
    }
    if (Enemy_IsStunned(entity))
    {
        if (entity->state != LILITH_STATE_FRAGMENT_DEATH && (s8)entity->ext.lilith.hidden == 0)
            Hit_CheckWithPlayer(results, entity);
        return;
    }
    switch (entity->state)
    {
    case LILITH_STATE_WALK: Lilith_UpdateWalk(entity); break;
    case LILITH_STATE_ATTACK: Lilith_UpdateAttack(entity); break;
    case LILITH_STATE_FRAGMENT_DEATH: Enemy_UpdateFragmentDeath(entity); break;
    case LILITH_STATE_ANIM_ONLY: Anim_Update(entity); return;
    }
    frame = entity->animFrame;
    Anim_Update(entity);
    if (frame != entity->animFrame) Entity_UpdateBoxes(entity);
    if (entity->state != LILITH_STATE_FRAGMENT_DEATH && (s8)entity->ext.lilith.hidden == 0)
        Hit_CheckWithPlayer(results, entity);
}

void EnemyLilithCreate(struct EwramData_EntityData *entity)
{
    if (!Lilith_LoadGraphics(entity))
    {
        EntityDelete(entity);
        return;
    }
    Anim_StartIndexed(entity, 4, 0, 1);
    Anim_Update(entity);
    Enemy_ResetFromTemplate(entity);
    if (gEwramData->gameState.bestiaryPreview)
    {
        entity->state = LILITH_STATE_ANIM_ONLY;
        Anim_StartIndexed(entity, 5, 0, 1);
        Anim_Update(entity);
        return;
    }
    if (Anim_GetMaxBoxCount(entity) > 1)
        Hit_EnableContact(entity, 8, Lilith_DamagePlayerOnContact, Lilith_OnHit);
    else
        Hit_Enable(entity, 8, Lilith_DamagePlayerOnContact, Lilith_OnHit);
    Entity_UpdateBoxes(entity);
    Entity_SnapToGround(entity);
    entity->state = LILITH_STATE_WALK;
    entity->hidden = 1;
    entity->ext.lilith.hidden = 1;
    entity->velY.whole = Q16(1);
    entity->accelY.whole = 0x1800;
}

/**
 * @brief 948DC | Enemy AI like Succubus_UpdateWalk driven by acceleration:
 * wakes (animation 4, visible, song 0x1C8) on the player box 0x64 x 0x50, then
 * walks towards (LILITH_STATE_FRAGMENT_DEATH) / away from (LILITH_STATE_ANIM_ONLY) the player with accelX +-0x800,
 * lunging after a landing like Succubus_UpdateWalk; every 60 frames of walking
 * (walkFrame) a distant player (0xC8 px) triggers attack 10 (state = 1), a close
 * one attack 0.
 */
void Lilith_UpdateWalk(struct EwramData_EntityData *entity)
{
    s32 found2;
    s32 land;

    switch (entity->subState)
    {
    case LILITH_WALK_DISGUISED:
        entity->flipX = Entity_IsTargetRight(entity);
        if (Target_IsInRect((s16)(entity->posX.part16.integer - 0x32), (s16)(entity->posY.part16.integer - 0x28), 0x64, 0x50))
        {
            entity->subState++;
            Anim_StartIndexed(entity, 4, 0, 0);
            entity->hidden = 0;
            PlaySong(0x1C8);
        }
        break;
    case LILITH_WALK_APPEAR:
        if (entity->animDone)
        {
            Anim_StartIndexed(entity, 5, 0, 1);
            entity->subState++;
            entity->timer = 0;
            entity->ext.lilith.hidden = 0;
        }
        break;
    case LILITH_WALK_WALK:
        if (entity->timer++ > 0x3B)
        {
            entity->flipX = Entity_IsTargetRight(entity);
            entity->timer = 0;
        }
        if (entity->flipX == (s8)Target_GetFlipXOrOpposite(entity)
            && Target_IsInRect((s16)(entity->posX.part16.integer - 0x32), (s16)(entity->posY.part16.integer - 0x28), 0x64, 0x50))
        {
            land = Player_GetFocusedActionFlags() & PLAYER_ACTION_ANY_WEAPON;
            if (!land)
            {
                entity->ext.lilith.dodgeChecked = land;
            }
            else if (!entity->ext.lilith.dodgeChecked)
            {
                if (!(RandomNumberGenerator() & 1))
                {
                    if (entity->flipX)
                        entity->velX.whole = -Q16(2.5);
                    else
                        entity->velX.whole = Q16(2.5);
                    entity->subState = LILITH_WALK_PAUSE;
                    entity->timer = 0;
                    entity->accelX.whole = 0;
                    Afterimage_Create(entity, 0x38, 0xC, 0x10);
                    Afterimage_Create(entity, 0x38, 6, 0x10);
                    if ((RandomNumberGenerator() & 0x7F) <= 0x2F)
                        PlaySong(0x1C8);
                    break;
                }
                entity->ext.lilith.dodgeChecked = 1;
            }
        }
        if (entity->flipX)
            entity->accelX.whole = 0x800;
        else
            entity->accelX.whole = -0x800;
        Entity_MoveWithCollision(entity, 0x10000, -0x200000, 0x6000, 8);
        if (Target_IsInRect((s16)(entity->posX.part16.integer - 0x28), (s16)(entity->posY.part16.integer - 0x28), 0x50, 0x50))
        {
            if (!(RandomNumberGenerator() & 1))
            {
                entity->state = LILITH_STATE_ATTACK;
                entity->subState = 0;
                entity->timer = 0;
                break;
            }
            entity->subState = LILITH_WALK_APPROACH;
            entity->timer = 0;
            entity->velY.whole = Q16(1);
            entity->accelY.whole = 0x1800;
            break;
        }
        if (Entity_ClampXToRoom(entity, 4))
        {
            entity->subState = LILITH_WALK_APPROACH;
            entity->timer = 0;
            entity->velY.whole = Q16(1);
            entity->accelY.whole = 0x1800;
            break;
        }
        if (entity->ext.lilith.walkFrame++ > 0x3B)
        {
            entity->ext.lilith.walkFrame = 0;
            if (Target_IsInRect((s16)(entity->posX.part16.integer - 0xC8), (s16)(entity->posY.part16.integer - 0x28), 0x190, 0x50))
            {
                s32 r = RandomNumberGenerator() & 1;
                if (!r)
                {
                    entity->state = LILITH_STATE_ATTACK;
                    entity->subState = LILITH_ATTACK_SHOOT;
                    entity->timer = r;
                }
            }
        }
        break;
    case LILITH_WALK_APPROACH:
        entity->flipX = Entity_IsTargetRight(entity);
        if (entity->flipX == (s8)Target_GetFlipXOrOpposite(entity)
            && Target_IsInRect((s16)(entity->posX.part16.integer - 0x32), (s16)(entity->posY.part16.integer - 0x28), 0x64, 0x50))
        {
            if (!(Player_GetFocusedActionFlags() & PLAYER_ACTION_ANY_WEAPON))
            {
                entity->ext.lilith.dodgeChecked = 0;
            }
            else if (!entity->ext.lilith.dodgeChecked)
            {
                if (!(RandomNumberGenerator() & 1))
                {
                    if (entity->flipX)
                        entity->velX.whole = -Q16(2.5);
                    else
                        entity->velX.whole = Q16(2.5);
                    entity->subState = LILITH_WALK_PAUSE;
                    entity->timer = 0;
                    entity->accelX.whole = 0;
                    Afterimage_Create(entity, 0x38, 0xC, 0x10);
                    Afterimage_Create(entity, 0x38, 6, 0x10);
                    break;
                }
                entity->ext.lilith.dodgeChecked = 1;
            }
        }
        if (entity->flipX)
            entity->accelX.whole = -0x800;
        else
            entity->accelX.whole = 0x800;
        Entity_MoveWithCollision(entity, 0x10000, -0x200000, 0x6000, 8);
        found2 = Target_IsInRect((s16)(entity->posX.part16.integer - 0x46), (s16)(entity->posY.part16.integer - 0x28), 0x8C, 0x50);
        if (!found2)
        {
            if (!(RandomNumberGenerator() & 1))
            {
                entity->subState = LILITH_WALK_WALK;
                entity->timer = found2;
                entity->velY.whole = Q16(1);
                entity->accelY.whole = 0x1800;
                break;
            }
            entity->state = LILITH_STATE_ATTACK;
            entity->subState = LILITH_ATTACK_SHOOT;
            entity->timer = found2;
            break;
        }
        if (Entity_ClampXToRoom(entity, 4))
        {
            entity->subState = LILITH_WALK_WALK;
            entity->timer = 0;
            entity->velY.whole = Q16(1);
            entity->accelY.whole = 0x1800;
            break;
        }
        if (Target_IsInRect((s16)(entity->posX.part16.integer - 0x28), (s16)(entity->posY.part16.integer - 0x28), 0x50, 0x50) && !(RandomNumberGenerator() & 1))
        {
            entity->state = LILITH_STATE_ATTACK;
            entity->subState = 0;
            entity->timer = 0;
            break;
        }
        if (entity->ext.lilith.walkFrame++ > 0x3B)
        {
            entity->ext.lilith.walkFrame = 0;
            if (Target_IsInRect((s16)(entity->posX.part16.integer - 0xC8), (s16)(entity->posY.part16.integer - 0x28), 0x190, 0x50))
            {
                s32 r = RandomNumberGenerator() & 1;
                if (!r)
                {
                    entity->state = LILITH_STATE_ATTACK;
                    entity->subState = LILITH_ATTACK_SHOOT;
                    entity->timer = r;
                }
            }
        }
        break;
    case LILITH_WALK_PAUSE:
        EntityDampVelocityX(entity, 0x18);
        Entity_MoveWithCollision(entity, 0x10000, -0x200000, 0x40000, 8);
        Entity_ClampXToRoom(entity, 4);
        if (entity->timer++ > 0x27)
        {
            entity->subState = LILITH_WALK_WALK;
            entity->timer = 0;
            entity->velX.whole = 0;
            entity->accelX.whole = 0;
            entity->velY.whole = Q16(1);
            entity->accelY.whole = 0x1800;
            entity->ext.lilith.dodgeChecked = 0;
        }
        break;
    }
}

/**
 * @brief 94D28 | Enemy attack AI (state != 0 branch), all states damp velX and
 * apply gravity (Entity_MoveWithCollision): LILITH_ATTACK_LUNGE .. _LUNGE_HIT lunge in animation 7
 * (dust via Afterimage_Create, sound 0x85; ext.lilithLunge.hit chains a second
 * lunge), LILITH_ATTACK_LUNGE_RECOVER recovers for 30 frames; LILITH_ATTACK_SHOOT .. _SHOOT_END fire a projectile
 * (Lilith_SpawnShot, sound 0x7B) in animation 6. Both paths return to the walk
 * animation 5.
 */
void Lilith_UpdateAttack(struct EwramData_EntityData *entity)
{
    switch (entity->subState)
    {
    case LILITH_ATTACK_LUNGE:
        Anim_StartIndexed(entity, 7, 0, 0);
        entity->subState++;
        entity->accelX.whole = 0;
        entity->timer = 0;
    case LILITH_ATTACK_LUNGE_MOVE:
        EntityDampVelocityX(entity, 0x18);
        Entity_MoveWithCollision(entity, 0x10000, -0x200000, 0x40000, 8);
        Entity_ClampXToRoom(entity, 4);
        if (entity->animStep <= 3)
            break;
        if (entity->flipX)
            entity->velX.whole = Q16(3);
        else
            entity->velX.whole = -Q16(3);
        entity->subState++;
        entity->timer = 0;
        Afterimage_Create(entity, 0x38, 8, 0x10);
        Afterimage_Create(entity, 0x38, 4, 0x10);
        entity->ext.lilithLunge.hit = 0;
        PlaySong(SE_SWING);
        break;
    case LILITH_ATTACK_LUNGE_HIT:
        EntityDampVelocityX(entity, 0x18);
        Entity_MoveWithCollision(entity, 0x10000, -0x200000, 0x40000, 8);
        Entity_ClampXToRoom(entity, 4);
        if (*(s8 *)&entity->ext.lilithLunge.hit)
            entity->animTimer = 0x64;
        if (entity->animStep <= 0xC)
            break;
        entity->flipX = Entity_IsTargetRight(entity);
        if (*(s8 *)&entity->ext.lilithLunge.hit)
        {
            if (entity->flipX)
                entity->velX.whole = -Q16(2);
            else
                entity->velX.whole = Q16(2);
            entity->subState++;
            entity->timer = 0;
            entity->accelX.whole = 0;
            entity->animTimer = 0;
            break;
        }
        entity->state = LILITH_STATE_WALK;
        entity->subState = LILITH_WALK_APPROACH;
        entity->timer = 0;
        entity->velX.whole = 0;
        entity->accelX.whole = 0;
        entity->velY.whole = Q16(1);
        entity->accelY.whole = 0x1800;
        Anim_StartIndexed(entity, 5, 0, 1);
        break;
    case LILITH_ATTACK_LUNGE_RECOVER:
        EntityDampVelocityX(entity, 0x18);
        Entity_MoveWithCollision(entity, 0x10000, -0x200000, 0x40000, 8);
        Entity_ClampXToRoom(entity, 4);
        if (entity->timer++ > 0x1D)
        {
            entity->state = LILITH_STATE_WALK;
            entity->subState = LILITH_WALK_WALK;
            entity->timer = 0;
            entity->velX.whole = 0;
            entity->accelX.whole = 0;
            entity->velY.whole = Q16(1);
            entity->accelY.whole = 0x1800;
            entity->ext.lilith.dodgeChecked = 0;
            Anim_StartIndexed(entity, 5, 0, 1);
        }
        break;
    case LILITH_ATTACK_SHOOT:
        Anim_StartIndexed(entity, 6, 0, 0);
        entity->subState++;
        entity->accelX.whole = 0;
        entity->timer = 0;
    case LILITH_ATTACK_SHOOT_FIRE:
        EntityDampVelocityX(entity, 0x18);
        Entity_MoveWithCollision(entity, 0x10000, -0x200000, 0x40000, 8);
        Entity_ClampXToRoom(entity, 4);
        if (entity->animStep > 4)
        {
            Lilith_SpawnShot(entity, 0, -0x1C0000);
            entity->subState++;
            PlaySong(0x7B);
        }
        break;
    case LILITH_ATTACK_SHOOT_END:
        EntityDampVelocityX(entity, 0x18);
        Entity_MoveWithCollision(entity, 0x10000, -0x200000, 0x40000, 8);
        Entity_ClampXToRoom(entity, 4);
        if (entity->animDone)
        {
            entity->flipX = Entity_IsTargetRight(entity);
            entity->state = LILITH_STATE_WALK;
            entity->subState = LILITH_WALK_WALK;
            entity->timer = 0;
            entity->velX.whole = 0;
            entity->accelX.whole = 0;
            entity->velY.whole = Q16(1);
            entity->accelY.whole = 0x1800;
            Anim_StartIndexed(entity, 5, 0, 1);
        }
        break;
    }
}

void Lilith_OnHit(struct EwramData_EntityData *entity, struct EwramData_EntityData *attacker, u16 *hit)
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
    if ((s16)entity->hp <= 0)
    {
        Enemy_DropRewards(entity);
        PlaySong(0x1CC);
        Anim_StartIndexed(entity, 9, 0, 0);
        entity->palette = entity->basePalette;
        entity->timer = 0x28;
        entity->state = LILITH_STATE_FRAGMENT_DEATH;
        entity->subState = 0;
    }
}

/**
 * @brief Spawn the wavy shot at owner + (dx, dy), two layers below
 * (LilithShot_Update).
 */
void Lilith_SpawnShot(struct EwramData_EntityData *owner, s32 dx, s32 dy)
{
    struct EwramData_EntityData *entity = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, LilithShot_Update);
    u32 box = HITBOX(-5, -5, 10, 10);
    if (entity != NULL)
    {
        s32 graphics;
        entity->posX.whole = owner->posX.whole + dx;
        entity->posY.whole = owner->posY.whole + dy;
        entity->spriteLayer = owner->spriteLayer - 2;
        graphics = ObjGfx_Find(sLilithSuccubusGfx);
        entity->basePalette = owner->basePalette;
        Sprite_Attach(entity, sLilithSuccubusSpriteSheet, graphics, entity->basePalette);
        entity->animFrame = 0x36;
        Hit_Enable(entity, 8, LilithShot_DamagePlayerOnContact, LilithShot_OnHit);
        HitBox_SetAttack(entity, &box);
        HitBox_SetBody(entity, &box);
        entity->hit.flags &= ~HIT_NO_DAMAGE;
        entity->hit.flags &= ~HIT_NO_ATTACK;
        entity->enemyId = owner->enemyId;
        entity->attack = owner->attack;
        entity->scrollWithBg = 1;
        entity->drawFunc = Sprite_DrawEntity;
        if (owner->flipX)
        {
            entity->ext.lilithShot.angle = 0;
            entity->timer = 21;
        }
        else
        {
            entity->ext.lilithShot.angle = ANGLE_180;
            entity->timer = 7;
        }
        entity->ext.lilithShot.trail0 = Afterimage_Create(entity, 0, 10, 0);
        entity->ext.lilithShot.trail1 = Afterimage_Create(entity, 0, 5, 0);
    }
}

void LilithShot_Update(struct EwramData_EntityData *entity)
{
    struct HitResult result;
    switch (entity->state)
    {
    case LILITH_SHOT_STATE_FLY:
        entity->timer++;
        if (entity->timer <= 14) entity->ext.lilithShot.angle += 0x400;
        else if (entity->timer <= 28)
        {
            entity->ext.lilithShot.angle -= 0x400;
            if (entity->timer > 27) entity->timer = 0;
        }
        EntitySetVelocityFromAngle(entity, entity->ext.lilithShot.angle, 0x10000);
        EntityMove(entity);
        Hit_CheckWithPlayer(&result, entity);
        if (EntityIsOutsideScreen(entity, 1)) entity->deleteRequested = 1;
        break;
    case LILITH_SHOT_STATE_HIT: entity->deleteRequested = 1; break;
    case LILITH_SHOT_STATE_CONTACT: entity->deleteRequested = 1; break;
    }
    if (entity->deleteRequested)
    {
        if (entity->ext.lilithShot.trail0 != NULL) Entity_EndIfActive(entity->ext.lilithShot.trail0);
        if (entity->ext.lilithShot.trail1 != NULL) Entity_EndIfActive(entity->ext.lilithShot.trail1);
    }
}

/**
 * @brief 95250 | Player_ApplyContactDamage with (attack, 0x80, 0, 0) and state
 * 2.
 */
void LilithShot_DamagePlayerOnContact(struct EwramData_EntityData *entity)
{
    struct PlayerContactDamage contactDamage;

    contactDamage.attack = entity->attack;
    contactDamage.attributes = 0x80;
    contactDamage.unused = 0;
    contactDamage.reaction = 0;
    contactDamage.sourceX = entity->posX.whole;
    contactDamage.sourceY = entity->posY.whole;
    Player_ApplyContactDamage(&contactDamage);
    entity->state = LILITH_SHOT_STATE_CONTACT;
    entity->subState = 0;
}

/**
 * @brief 95288 | Hit: call Player_CalculateAttackPower on the damage value
 * (result unused) and go to LILITH_SHOT_STATE_HIT.
 */
void LilithShot_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit)
{
    Player_CalculateAttackPower(hit[2]);
    entity->state = LILITH_SHOT_STATE_HIT;
    entity->subState = 0;
}

/**
 * @brief 952A0 | Same as CrumblingPlatform_LoadGraphics.
 */
u8 Lilith_LoadGraphics(struct EwramData_EntityData *entity)
{
    s32 gfx = ObjGfx_LoadResource(sLilithSuccubusGfx, 0);

    if (gfx < 0)
        return 0;
    entity->basePalette = ObjPalette_FindOrLoadVariant(sLilithSuccubusPalette, 1);
    Sprite_Attach(entity, sLilithSuccubusSpriteSheet, gfx, entity->basePalette);
    entity->drawFunc = Sprite_DrawEntity;
    return 1;
}

/**
 * @brief 952EC | Set ext.lilithLunge.hit and Player_ApplyContactDamage with
 * (attack, 0, 0, 1) at the entity position.
 */
void Lilith_DamagePlayerOnContact(struct EwramData_EntityData *entity)
{
    struct PlayerContactDamage contactDamage;

    contactDamage.attack = entity->attack;
    contactDamage.attributes = 0;
    contactDamage.unused = 0;
    contactDamage.reaction = 1;
    contactDamage.sourceX = entity->posX.whole;
    contactDamage.sourceY = entity->posY.whole;
    entity->ext.lilithLunge.hit = 1;
    Player_ApplyContactDamage(&contactDamage);
}
