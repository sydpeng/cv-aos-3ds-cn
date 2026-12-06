/*
 * Harpy: body, feathers and death feathers. The last part of the range also holds the entry points of Siren.
 */
#include "core.h"
#include "graphics.h"
#include "structs/ewram.h"
#include "sound.h"
#include "player_core.h"
#include "structs/entity_render_flags.h"
#include "gameplay.h"
#include "enemy_common.h"
#include "entity_common.h"
#include "entity_motion.h"
#include "hitbox.h"
#include "math_anim.h"
#include "obj_gfx.h"
#include "obj_palette.h"
#include "data/data_118B48.h"
#include "math_inline.h"
#include "damage_numbers.h"
#include "entity_hit.h"
#include "constants/hit_flags.h"
#include "constants/songs.h"

u8 Harpy_LoadGraphics(struct EwramData_EntityData *);
void Harpy_DamagePlayerOnContact(struct EwramData_EntityData *entity);
void Harpy_OnHit(struct EwramData_EntityData *entity, struct EwramData_EntityData *attacker, u16 *info);
void Harpy_ThrowFeather(struct EwramData_EntityData *, s32);
void Harpy_ThrowWavyFeather(struct EwramData_EntityData *, s32);
void Harpy_SpawnDeathFeather(struct EwramData_EntityData *, s32, s32);
void HarpyDeathFeather_Update(struct EwramData_EntityData *);
void HarpyFeather_Update(struct EwramData_EntityData *);
u8 HarpyFeather_LoadGraphics(struct EwramData_EntityData *, struct EwramData_EntityData *);
void HarpyFeather_EnableHitBoxes(struct EwramData_EntityData *);
void HarpyWavyFeather_Update(struct EwramData_EntityData *);
void HarpyFeather_DamagePlayerOnContact(struct EwramData_EntityData *entity);
void HarpyFeather_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit);

/* States of Harpy (entity->state), named after the update function the dispatcher calls. */
enum {
    HARPY_STATE_APPROACH = 0,
    HARPY_STATE_ATTACK = 1,
    HARPY_STATE_DEATH = 2,
    HARPY_STATE_RECOIL = 3,
    HARPY_STATE_ANIM_ONLY = 4,
};

/* entity->subState of Harpy_UpdateApproach */
enum {
    HARPY_APPROACH_WAIT_FOR_TARGET = 0,
    HARPY_APPROACH_BRAKE = 1,
    HARPY_APPROACH_FLAP = 10,
};

/* entity->subState of Harpy_UpdateAttack */
enum {
    HARPY_ATTACK_CHOOSE = 0,
    HARPY_ATTACK_DIVE = 1,
    HARPY_ATTACK_CLIMB = 2,
    HARPY_ATTACK_BRAKE = 3,
    HARPY_ATTACK_THROW_1 = 10,
    HARPY_ATTACK_THROW_2 = 11,
    HARPY_ATTACK_THROW_END = 12,
};

/* entity->subState of Harpy_UpdateRecoil */
enum {
    HARPY_RECOIL_START = 0,
    HARPY_RECOIL_RISE = 1,
    HARPY_RECOIL_BRAKE = 2,
};

/* States of HarpyFeather (entity->state). */
enum {
    HARPY_FEATHER_STATE_FLY = 0,
    HARPY_FEATHER_STATE_HIT = 1,
    HARPY_FEATHER_STATE_CONTACT = 2,
};

/* Harpy setup randomizes its animation phase before enabling movement. */
void EnemyHarpyCreate(struct EwramData_EntityData *entity)
{
    if (!Harpy_LoadGraphics(entity))
    {
        EntityDelete(entity);
        return;
    }
    Anim_StartIndexed(entity, 0, 0, 1);
    entity->animTimer = RandomNumberGenerator() % 16;
    entity->animStep = RandomNumberGenerator() % 5;
    Anim_Update(entity);
    Enemy_ResetFromTemplate(entity);
    if (gEwramData->gameState.bestiaryPreview)
        entity->state = HARPY_STATE_ANIM_ONLY;
    else
    {
        entity->spriteLayer = 3;
        Hit_EnableContact(entity, 8, Harpy_DamagePlayerOnContact, Harpy_OnHit);
        Entity_UpdateBoxes(entity);
        entity->state = 0;
        entity->subState = HARPY_APPROACH_FLAP;
        entity->stage = 0;
    }
}

/* Ground waiting, animation-timed wingbeats and the transition into flight. */
static inline s32 TargetDistanceX(struct EwramData_EntityData *entity)
{
    s32 distance = Entity_GetTargetDistanceX(entity);
    if (distance < 0) distance = -distance;
    return distance;
}
/**
 * @brief Approach state machine (HARPY_STATE_APPROACH): face the target and wait until it is
 * within 89 px horizontally or the Harpy is damaged, then fly around it and
 * start the attack (state HARPY_STATE_ATTACK).
 */
void Harpy_UpdateApproach(struct EwramData_EntityData *entity)
{
    s32 state = entity->subState;
    switch (state)
    {
    case HARPY_APPROACH_WAIT_FOR_TARGET:
        if (entity->animStep == 0 && entity->animTimer == 0)
            entity->flipX = Entity_IsTargetRight(entity);
        if (TargetDistanceX(entity) <= 89 || Enemy_IsDamaged(entity))
        {
            entity->subState = HARPY_APPROACH_FLAP;
            entity->stage = state;
            entity->timer = state;
            entity->velX.whole = state;
            entity->velY.whole = state;
            entity->accelX.whole = state;
            entity->accelY.whole = state;
        }
        break;
    case HARPY_APPROACH_BRAKE:
        entity->flipX = Entity_IsTargetRight(entity);
        EntityDampVelocityX(entity, 12);
        EntityAccelerateAndMove(entity, 0x80000);
        if (entity->animStep == 1 && entity->animTimer == 0)
        {
            u32 beat = entity->stage;
            if ((u8)beat == 0)
            {
                entity->velY.whole = -Q16(2);
                entity->timer++;
                entity->stage = beat + 1;
                PlaySong(0x8B);
            }
            else if ((u8)beat == 1)
            {
                entity->velY.whole -= Q16(2);
                entity->timer++;
                entity->stage = beat + 1;
                PlaySong(0x8B);
            }
        }
        if (entity->timer > 1 && entity->velY.whole > 0)
        {
            entity->flipX = Entity_IsTargetRight(entity);
            entity->state = HARPY_STATE_ATTACK;
            entity->subState = 0;
        }
        break;
    case HARPY_APPROACH_FLAP:
        if (entity->animStep == 0 && entity->animTimer == 0)
            entity->flipX = Entity_IsTargetRight(entity);
        if (entity->animStep == 1 && entity->animTimer == 0)
        {
            s32 targetY;
            s32 limit;
            if (entity->flipX)
                entity->velX.whole = Q16(1.25);
            else
                entity->velX.whole = -Q16(1.25);
            targetY = (s16)Target_GetPixelY(entity);
            limit = entity->posY.part16.integer;
            limit += 32;
            targetY -= limit;
            if (targetY < 0)
                entity->velY.whole = -Q16(1.625);
            else
                entity->velY.whole = -Q16(0.75);
            entity->accelY.whole = 0x1000;
            entity->stage = 1;
            if (TargetDistanceX(entity) <= 80 &&
                (s16)Target_GetPixelY(entity) - entity->posY.part16.integer > 31 &&
                (s16)Target_GetPixelY(entity) - entity->posY.part16.integer <= 64)
            {
                Anim_StartIndexed(entity, 1, 0, 1);
                entity->subState = HARPY_APPROACH_BRAKE;
                entity->stage = 0;
                entity->timer = 0;
                entity->velY.whole = -Q16(2);
                entity->accelY.whole = 0x1800;
                return;
            }
            PlaySong(0x8B);
        }
        if (entity->stage)
        {
            if (entity->animStep == 1)
                entity->accelY.whole = 0;
            else
                entity->accelY.whole = 0x1000;
        }
        EntityDampVelocityX(entity, 32);
        EntityAccelerateAndMove(entity, 0x80000);
        break;
    }
}

/**
 * @brief Attack state machine (HARPY_STATE_ATTACK): wind up (animation 2, sound 0x87),
 * then throw a fan of feathers - three straight ones (Harpy_ThrowFeather kinds
 * 0 / 2 / 4, sound 0x89), three wavy ones (Harpy_ThrowWavyFeather) or two
 * straight ones (kinds 1 / 3); then back to state HARPY_STATE_APPROACH.
 */
void Harpy_UpdateAttack(struct EwramData_EntityData *entity)
{
    switch (entity->subState)
    {
    case HARPY_ATTACK_CHOOSE:
    {
        u32 random = RandomNumberGenerator() & 1;
        if (random)
        {
            struct BgLayerState *camera;
            Anim_StartIndexed(entity, 2, 0, 0);
            PlaySong(SE_DASH);
            entity->subState++;
            camera = &gEwramData->bgInfo[1];
            entity->ext.harpy.diveX = Target_GetX(entity) + camera->xPos.whole;
            entity->ext.harpy.diveY = Target_GetY(entity) + camera->yPos.whole - 0x180000;
            entity->ext.harpy.startY = entity->posY.whole;
        }
        else
        {
            Anim_StartIndexed(entity, 1, 0, 1);
            entity->subState = HARPY_ATTACK_THROW_1;
            entity->stage = random;
            entity->timer = random;
        }
        break;
    }
    case HARPY_ATTACK_DIVE:
        if (Entity_AimVelocityAtPoint(entity, entity->ext.harpy.diveX, entity->ext.harpy.diveY, 0x30000))
        {
            entity->subState++;
            Anim_StartIndexed(entity, 1, 0, 1);
            if (entity->velY.whole > 0)
                entity->accelY.whole = -0x1000;
            else
                entity->accelY.whole = 0x100;
            EntityDampVelocityY(entity, 8);
            entity->timer = 0;
        }
        EntityMove(entity);
        break;
    case HARPY_ATTACK_CLIMB:
    {
        EntityAccelerateAndMove(entity, 0x30000);
        EntityDampVelocityX(entity, 64);
        if (!Target_IsWithinDistance(entity, 0x780000))
        {
            entity->subState++;
            entity->accelY.whole = 0;
        }
        else if (++entity->timer > 59)
        {
            entity->subState++;
            entity->accelY.whole = 0;
        }
        break;
    }
    case HARPY_ATTACK_BRAKE:
        entity->flipX = Entity_IsTargetRight(entity);
        EntityDampVelocityX(entity, 8);
        EntityDampVelocityY(entity, 8);
        EntityMove(entity);
        if (Abs(entity->velX.whole) <= 0x7FFF && Abs(entity->velY.whole) <= 0x7FFF)
        {
            entity->state = HARPY_STATE_APPROACH;
            entity->subState = HARPY_APPROACH_FLAP;
            entity->stage = 0;
            Anim_StartIndexed(entity, 0, 0, 1);
        }
        break;
    case HARPY_ATTACK_THROW_1:
        if (entity->animStep == 1 && entity->animTimer == 0 && ++entity->timer > 3)
        {
            if (entity->enemyId == ENEMY_ID_HARPY)
            {
                Harpy_ThrowFeather(entity, 0);
                Harpy_ThrowFeather(entity, 2);
                Harpy_ThrowFeather(entity, 4);
                PlaySong(SE_THROW);
            }
            else
            {
                Harpy_ThrowWavyFeather(entity, 0);
                Harpy_ThrowWavyFeather(entity, 1);
                Harpy_ThrowWavyFeather(entity, 2);
                PlaySong(0x137);
            }
            entity->subState++;
            entity->timer = 0;
        }
        break;
    case HARPY_ATTACK_THROW_2:
        if (entity->animStep == 1 && entity->animTimer == 0)
        {
            if (entity->enemyId == ENEMY_ID_HARPY)
            {
                Harpy_ThrowFeather(entity, 1);
                Harpy_ThrowFeather(entity, 3);
                PlaySong(0x89);
            }
            entity->subState++;
            entity->timer = 0;
        }
        break;
    case HARPY_ATTACK_THROW_END:
        if (entity->animStep == 1 && entity->animTimer == 0)
        {
            u8 timer = ++entity->timer;
            if (timer > 2)
            {
                Anim_StartIndexed(entity, 0, 0, 1);
                entity->state = HARPY_STATE_APPROACH;
                entity->subState = HARPY_APPROACH_FLAP;
                entity->stage = 0;
            }
        }
        break;
    }
}

/**
 * @brief Recoil state machine (HARPY_STATE_RECOIL): fly up and away from the target,
 * slowing down, then resume.
 */
void Harpy_UpdateRecoil(struct EwramData_EntityData *entity)
{
    switch (entity->subState)
    {
    case HARPY_RECOIL_START:
        entity->flipX = Entity_IsTargetRight(entity) ^ 1;
        if (entity->flipX)
            entity->velX.whole = Q16(3);
        else
            entity->velX.whole = -Q16(3);
        entity->velY.whole = -Q16(3);
        entity->subState++;
        break;
    case HARPY_RECOIL_RISE:
        if (entity->velY.whole > -Q16(1.25))
        {
            entity->flipX = Entity_IsTargetRight(entity);
            Anim_StartIndexed(entity, 1, 0, 1);
            entity->subState++;
        }
    case HARPY_RECOIL_BRAKE:
        EntityDampVelocityX(entity, 12);
        EntityDampVelocityY(entity, 12);
        EntityMove(entity);
        if (entity->velY.whole > -Q16(0.125))
        {
            entity->state = HARPY_STATE_APPROACH;
            entity->subState = HARPY_APPROACH_FLAP;
            entity->stage = 0;
            Anim_StartIndexed(entity, 0, 0, 1);
        }
        break;
    }
}

/* Lethal hits shed four effects; selected attack kinds force a recovery
 * state. */
void Harpy_OnHit(struct EwramData_EntityData *entity, struct EwramData_EntityData *attacker, u16 *info)
{
    struct EntityHit *attack = &attacker->hit;
    s32 damage = Hit_ResolveDamage(entity, attacker, info, Player_CalculateAttackPower(info[2]));
    entity->hitFlashTimer = 8;
    {
        u16 hp = entity->hp;
        damage = (u32)damage << 16;
        damage >>= 16;
        hp -= damage;
        entity->hp = hp;
    }
    Entity_ShowDamage(entity, damage, 0);
    if ((s16)entity->hp <= 0)
    {
        Enemy_DropRewards(entity);
        PlaySong(0x1C3);
        Anim_StartIndexed(entity, 3, 0, 1);
        entity->palette = entity->basePalette;
        entity->timer = 40;
        entity->state = HARPY_STATE_DEATH;
        entity->subState = 0;
        Harpy_SpawnDeathFeather(entity, entity->posX.whole, entity->posY.whole);
        Harpy_SpawnDeathFeather(entity, entity->posX.whole, entity->posY.whole);
        Harpy_SpawnDeathFeather(entity, entity->posX.whole, entity->posY.whole);
        Harpy_SpawnDeathFeather(entity, entity->posX.whole, entity->posY.whole);
    }
    else if (attack->type == 3 || attack->type == 4)
    {
        Anim_StartIndexed(entity, 3, 0, 1);
        Anim_Update(entity);
        Entity_UpdateBoxes(entity);
        entity->state = HARPY_STATE_RECOIL;
        entity->subState = 0;
    }
}

/**
 * @brief Spawn a loose feather at (x, y) with a random velocity (four on
 * death).
 */
void Harpy_SpawnDeathFeather(struct EwramData_EntityData *owner, s32 x, s32 y)
{
    struct EwramData_EntityData *fragment = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, HarpyDeathFeather_Update);
    if (fragment)
    {
        s32 graphics;
        fragment->posX.whole = x;
        fragment->posY.whole = y;
        fragment->velX.whole = (RandomNumberGenerator() & 0x3FFFF) - 0x20000;
        fragment->velY.whole = (RandomNumberGenerator() & 0x3FFFF) - 0x20000;
        fragment->accelX.whole = 0;
        fragment->accelY.whole = 0;
        fragment->spriteLayer = owner->spriteLayer - 1;
        graphics = ObjGfx_Find(sHarpyGfx);
        Sprite_Attach(fragment, sHarpySpriteSheet, graphics, owner->basePalette);
        fragment->animFrame = 8;
        fragment->flipX = RandomNumberGenerator() % 2;
        fragment->scrollWithBg = 1;
        fragment->drawFunc = Sprite_DrawEntity;
        fragment->timer = 0;
    }
}

/**
 * @brief Loose feather: slow down, then drift down for 40 frames while blinking
 * out.
 */
void HarpyDeathFeather_Update(struct EwramData_EntityData *entity)
{
    s32 state = entity->state;
    switch (state)
    {
    case 0:
        EntityDampVelocityX(entity, 12);
        EntityDampVelocityY(entity, 12);
        EntityMove(entity);
        if (Abs(entity->velX.whole) <= 0xFFF && Abs(entity->velY.whole) <= 0xFFF)
        {
            entity->state++;
            entity->animFrame = 8;
            entity->velX.whole = state;
            entity->velY.whole = Q16(0.25);
        }
        break;
    case 1:
        EntityMove(entity);
        if (++entity->timer > 39)
            EntityDelete(entity);
        entity->hidden = Entity_GetVisibilityPattern(40 - entity->timer);
        break;
    }
}

/* The caller selects one of five valid directions (0..4) for a spread shot. */
void Harpy_ThrowFeather(struct EwramData_EntityData *owner, s32 kind)
{
    struct EwramData_EntityData *projectile = EntityCreateInRange(ENTITY_SLOT_OBJECT_FIRST, ENTITY_SLOT_OBJECT_LAST, HarpyFeather_Update);
    if (projectile)
    {
        u32 angle;
        if (!HarpyFeather_LoadGraphics(owner, projectile))
            EntityDelete(projectile);
        projectile->scrollWithBg = 1;
        HarpyFeather_EnableHitBoxes(projectile);
        projectile->spriteLayer = owner->spriteLayer + 1;
        ENTITY_CREATOR(projectile) = owner;
        projectile->flipX = owner->flipX;
        if (owner->flipX)
            projectile->posX.part16.integer = owner->posX.part16.integer + 1;
        else
            projectile->posX.part16.integer = owner->posX.part16.integer - 1;
        projectile->posY.part16.integer = owner->posY.part16.integer + 2;
        switch (kind)
        {
        case 0:
            angle = ANGLE_90;
            projectile->animFrame = 12;
            break;
        case 1:
            if (projectile->flipX)
                angle = 0x3000;
            else
                angle = 0x5000;
            projectile->animFrame = 11;
            break;
        case 2:
            if (projectile->flipX)
                angle = ANGLE_45;
            else
                angle = ANGLE_135;
            projectile->animFrame = 10;
            break;
        case 3:
            if (projectile->flipX)
                angle = 0x1000;
            else
                angle = 0x7000;
            projectile->animFrame = 9;
            break;
        case 4:
            if (projectile->flipX)
                angle = 0;
            else
                angle = ANGLE_180;
            projectile->animFrame = 8;
            break;
        }
        projectile->ext.harpyFeather.angle = angle;
        EntitySetVelocityFromAngle(projectile, angle, 0x30000);
        projectile->spawnIndex = owner->spawnIndex;
        projectile->basePalette = owner->basePalette;
        projectile->attack = owner->attack;
    }
}

/* The caller selects one of three valid directions (0..2) for a spread shot. */
void Harpy_ThrowWavyFeather(struct EwramData_EntityData *owner, s32 kind)
{
    struct EwramData_EntityData *projectile = EntityCreateInRange(ENTITY_SLOT_OBJECT_FIRST, ENTITY_SLOT_OBJECT_LAST, HarpyWavyFeather_Update);
    if (projectile)
    {
        u32 angle;
        if (!HarpyFeather_LoadGraphics(owner, projectile))
            EntityDelete(projectile);
        projectile->scrollWithBg = 1;
        HarpyFeather_EnableHitBoxes(projectile);
        projectile->spriteLayer = owner->spriteLayer + 1;
        ENTITY_CREATOR(projectile) = owner;
        projectile->flipX = owner->flipX;
        if (owner->flipX)
            projectile->posX.part16.integer = owner->posX.part16.integer + 1;
        else
            projectile->posX.part16.integer = owner->posX.part16.integer - 1;
        projectile->posY.part16.integer = owner->posY.part16.integer + 2;
        switch (kind)
        {
        case 0:
            if (projectile->flipX)
                angle = 0x3C72;
            else
                angle = 0x438E;
            projectile->animFrame = 14;
            break;
        case 1:
            if (projectile->flipX)
                angle = ANGLE_45;
            else
                angle = ANGLE_135;
            projectile->animFrame = 13;
            break;
        case 2:
            if (projectile->flipX)
                angle = 0x38E;
            else
                angle = 0x7C72;
            projectile->animFrame = 14;
            break;
        }
        projectile->ext.harpyFeather.angle = angle;
        if (projectile->flipX)
            projectile->timer = 24;
        else
            projectile->timer = 8;
        projectile->flipX = 0;
        projectile->spawnIndex = owner->spawnIndex;
        projectile->basePalette = owner->basePalette;
        projectile->attack = owner->attack + (owner->attack >> 4);
    }
}

/* The projectile's travel angle oscillates over a 32-frame cycle. */
void HarpyWavyFeather_Update(struct EwramData_EntityData *entity)
{
    struct HitResult result;
    s32 state = entity->state;
    switch (state)
    {
    case HARPY_FEATHER_STATE_FLY:
    {
        u8 timer = ++entity->timer;
        if (timer <= 15)
            entity->ext.harpyFeather.angle += 0x400;
        else if (timer <= 31)
        {
            entity->ext.harpyFeather.angle -= 0x400;
            if (timer > 30) entity->timer = state;
        }
        EntitySetVelocityFromAngle(entity, entity->ext.harpyFeather.angle, 0x20000);
        EntityMove(entity);
        Hit_CheckWithPlayer(&result, entity);
        if (!EntityIsOutsideScreen(entity, 1)) break;
    }
    case HARPY_FEATHER_STATE_HIT:
        EntityDelete(entity);
        break;
    case HARPY_FEATHER_STATE_CONTACT:
        EntityDelete(entity);
        break;
    }
}

/**
 * @brief 76244 | Activate box slot 8 with HarpyFeather_DamagePlayerOnContact /
 * HarpyFeather_OnHit and set both boxes to the bytes of 0x0606FDFD (x -3, y -3,
 * w 6, h 6 - not a ROM address); clear HIT_NO_DAMAGE and HIT_NO_ATTACK.
 */
void HarpyFeather_EnableHitBoxes(struct EwramData_EntityData *entity)
{
    u32 box = HITBOX(-3, -3, 6, 6);

    Hit_Enable(entity, 8, HarpyFeather_DamagePlayerOnContact, HarpyFeather_OnHit);
    HitBox_SetBody(entity, &box);
    HitBox_SetAttack(entity, &box);
    entity->hit.flags &= ~HIT_NO_DAMAGE;
    entity->hit.flags &= ~HIT_NO_ATTACK;
}

/* Harpy and Siren share graphics but select different palette variants. */
u8 Harpy_LoadGraphics(struct EwramData_EntityData *entity)
{
    s32 graphics = ObjGfx_LoadResource(sHarpyGfx, 0);
    if (graphics < 0) return 0;
    if (entity->enemyId == ENEMY_ID_HARPY)
        entity->basePalette = ObjPalette_FindOrLoadVariant(sHarpyPalette, 0);
    else
        entity->basePalette = ObjPalette_FindOrLoadVariant(sHarpyPalette, 1);
    Sprite_Attach(entity, sHarpySpriteSheet, graphics, entity->basePalette);
    entity->drawFunc = Sprite_DrawEntity;
    return 1;
}

/**
 * @brief 762F0 | Same as PopUpTrapSmall_OnPlayerContact.
 */
void Harpy_DamagePlayerOnContact(struct EwramData_EntityData *entity)
{
    struct PlayerContactDamage contactDamage;

    contactDamage.attack = entity->attack;
    contactDamage.attributes = 0;
    contactDamage.unused = 0;
    contactDamage.reaction = 1;
    contactDamage.sourceX = entity->posX.whole;
    contactDamage.sourceY = entity->posY.whole;
    Player_ApplyContactDamage(&contactDamage);
}

/**
 * @brief Death state (HARPY_STATE_DEATH): fall away from the target under gravity.
 */
void Harpy_UpdateDeath(struct EwramData_EntityData *entity)
{
    switch (entity->subState)
    {
    case 0:
        entity->flipX = Entity_IsTargetRight(entity);
        if (entity->flipX)
            entity->velX.whole = -Q16(1);
        else
            entity->velX.whole = Q16(1);
        entity->velY.whole = -Q16(2);
        {
            entity->accelX.whole = 0;
        }
        entity->accelY.whole = Q16(0.125);
        entity->subState++;
    case 1:
        EntityAccelerateAndMove(entity, 0x80000);
        Enemy_UpdateFragmentDeath(entity);
        break;
    }
}
void HarpyFeather_Update(struct EwramData_EntityData *entity)
{
    struct HitResult result;
    switch (entity->state)
    {
    case HARPY_FEATHER_STATE_FLY:
        EntityMove(entity);
        Hit_CheckWithPlayer(&result, entity);
        if (!EntityIsOutsideScreen(entity, 1)) break;
    case HARPY_FEATHER_STATE_HIT:
        EntityDelete(entity);
        break;
    case HARPY_FEATHER_STATE_CONTACT:
        EntityDelete(entity);
        break;
    }
}

/**
 * @brief 763DC | Same as MudmanShot_LoadGraphics.
 */
u8 HarpyFeather_LoadGraphics(struct EwramData_EntityData *entity, struct EwramData_EntityData *projectile)
{
    s32 gfx = ObjGfx_Find(sHarpyGfx);

    if (gfx < 0)
        return 0;
    Sprite_Attach(projectile, sHarpySpriteSheet, gfx, entity->basePalette);
    Anim_StartIndexed(projectile, 5, 0, 1);
    Anim_Update(projectile);
    projectile->drawFunc = Sprite_DrawEntity;
    return 1;
}

/* Report a projectile hit at its current position and enter cleanup. */
void HarpyFeather_DamagePlayerOnContact(struct EwramData_EntityData *entity)
{
    struct PlayerContactDamage hit;
    hit.attack = entity->attack;
    hit.attributes = 0;
    hit.unused = 0;
    hit.reaction = 0;
    hit.sourceX = entity->posX.whole;
    hit.sourceY = entity->posY.whole;
    Player_ApplyContactDamage(&hit);
    entity->state = HARPY_FEATHER_STATE_CONTACT;
    entity->subState = 0;
}

/**
 * @brief 76464 | Hit: call Player_CalculateAttackPower on the damage value
 * (result unused) and go to HARPY_FEATHER_STATE_HIT.
 */
void HarpyFeather_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit)
{
    Player_CalculateAttackPower(hit[2]);
    entity->state = HARPY_FEATHER_STATE_HIT;
    entity->subState = 0;
}

/* Harpy/Siren dispatch share movement states and collision processing. */
void EnemyHarpyUpdate(struct EwramData_EntityData *entity)
{
    struct HitResult result;
    if (Enemy_PreUpdate(entity)) return;
    switch (entity->state)
    {
    case HARPY_STATE_APPROACH: Harpy_UpdateApproach(entity); break;
    case HARPY_STATE_ATTACK: Harpy_UpdateAttack(entity); break;
    case HARPY_STATE_DEATH: Harpy_UpdateDeath(entity); break;
    case HARPY_STATE_RECOIL: Harpy_UpdateRecoil(entity); break;
    case HARPY_STATE_ANIM_ONLY: Anim_Update(entity); return;
    }
    Entity_AnimateWithBoxes(entity);
    Enemy_CheckHitPlayer(entity);
}
void EnemySirenUpdate(struct EwramData_EntityData *entity)
{
    EnemyHarpyUpdate(entity);
}
void EnemySirenCreate(struct EwramData_EntityData *entity)
{
    EnemyHarpyCreate(entity);
}
