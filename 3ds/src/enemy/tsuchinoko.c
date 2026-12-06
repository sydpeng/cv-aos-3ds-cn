/*
 * Erinys (stubs forwarding to Valkyrie) and the Tsuchinoko: create, jump, attack,
 * death, hits, spit shots, droplets and graphics.
 */
#include "structs/ewram.h"
#include "core.h"
#include "graphics.h"
#include "sound.h"
#include "enemy_common.h"
#include "entity_common.h"
#include "math_anim.h"
#include "valkyrie.h"
#include "entity_motion.h"
#include "hitbox.h"
#include "player_core.h"
#include "gameplay.h"
#include "obj_gfx.h"
#include "obj_palette.h"
#include "data/data_118B48.h"
#include "data/data_4F1444.h"
#include "damage_numbers.h"
#include "entity_hit.h"
#include "constants/hit_flags.h"
#include "constants/songs.h"

void Tsuchinoko_UpdateJump(struct EwramData_EntityData *entity);
void Tsuchinoko_SpawnDroplet(struct EwramData_EntityData *parent);
u8 Tsuchinoko_LoadGraphics(struct EwramData_EntityData *entity);
void Tsuchinoko_DamagePlayerOnContact(struct EwramData_EntityData *entity);
void Tsuchinoko_OnHit(struct EwramData_EntityData *entity, struct EwramData_EntityData *attacker, u16 *hit);

/* States of Tsuchinoko (entity->state), named after the update function the dispatcher calls. */
enum {
    TSUCHINOKO_STATE_JUMP = 0,
    TSUCHINOKO_STATE_ATTACK = 1,
    TSUCHINOKO_STATE_DEATH = 2,
    TSUCHINOKO_STATE_ANIM_ONLY = 3,
};

/* entity->subState of Tsuchinoko_UpdateJump */
enum {
    TSUCHINOKO_JUMP_WAIT_FOR_TARGET = 0,
    TSUCHINOKO_JUMP_CROUCH = 1,
    TSUCHINOKO_JUMP_AIR = 2,
    TSUCHINOKO_JUMP_DIG_START = 10,
    TSUCHINOKO_JUMP_DIG = 11,
    TSUCHINOKO_JUMP_DIG_AWAY = 12,
};

/* entity->subState of Tsuchinoko_UpdateAttack */
enum {
    TSUCHINOKO_ATTACK_START = 0,
    TSUCHINOKO_ATTACK_SPIT = 1,
};

/* Forward this enemy variant to its shared implementation. */
void EnemyErinysUpdate(struct EwramData_EntityData *entity)
{
    EnemyValkyrieUpdate(entity);
}

/* Forward this enemy variant to its shared implementation. */
void EnemyErinysCreate(struct EwramData_EntityData *entity)
{
    EnemyValkyrieCreate(entity);
}

void EnemyTsuchinokoCreate(struct EwramData_EntityData *entity)
{
    if (!Tsuchinoko_LoadGraphics(entity))
    {
        EntityDelete(entity);
        return;
    }
    Anim_StartIndexed(entity, 0, 0, 1);
    Anim_Update(entity);
    Enemy_ResetFromTemplate(entity);
    if (gEwramData->gameState.bestiaryPreview)
    {
        entity->state = TSUCHINOKO_STATE_ANIM_ONLY;
        return;
    }
    if (Anim_GetMaxBoxCount(entity) > 1)
        Hit_EnableContact(entity, 8, Tsuchinoko_DamagePlayerOnContact, Tsuchinoko_OnHit);
    else
        Hit_Enable(entity, 8, Tsuchinoko_DamagePlayerOnContact, Tsuchinoko_OnHit);
    Entity_UpdateBoxes(entity);
    Entity_SnapToGround(entity);
    entity->state = TSUCHINOKO_STATE_JUMP;
    entity->ext.tsuchinoko.maxHp = entity->hp;
    {
        u32 random = RandomNumberGenerator();
        u32 mask = 0x7F;
        mask &= random;
        if (mask > 0x18)
        {
            entity->subState = TSUCHINOKO_JUMP_DIG_AWAY;
            Anim_StartIndexed(entity, 3, 0, 0);
            entity->animTimer = 0;
            entity->animStep = 8;
            Anim_Update(entity);
        }
    }
}

/**
 * @brief Jump state machine (TSUCHINOKO_STATE_JUMP): hop toward the target, drop debris
 * (Tsuchinoko_SpawnDroplet) and start the spit attack (TSUCHINOKO_STATE_ATTACK) at random.
 */
void Tsuchinoko_UpdateJump(struct EwramData_EntityData *entity)
{
    switch (entity->subState)
    {
    case TSUCHINOKO_JUMP_WAIT_FOR_TARGET:
        entity->flipX = Entity_IsTargetRight(entity);
        if (Target_IsInRect((s16)(entity->posX.part16.integer - 90), (s16)(entity->posY.part16.integer - 100), 180, 200) || Enemy_IsDamaged(entity))
        {
            entity->subState++;
            Anim_StartIndexed(entity, 1, 0, 0);
        }
        break;
    case TSUCHINOKO_JUMP_CROUCH:
        if (entity->animStep == 2 && entity->animTimer == 0)
        {
            if (Target_IsInRect((s16)(entity->posX.part16.integer - 60), (s16)(entity->posY.part16.integer - 100), 120, 200))
                entity->flipX = !Entity_IsTargetRight(entity);
            else if (!Target_IsInRect((s16)(entity->posX.part16.integer - 100), (s16)(entity->posY.part16.integer - 100), 200, 200))
                entity->flipX = Entity_IsTargetRight(entity);
            entity->subState++;
            entity->velY.whole = -Q16(1.5);
            entity->accelY.whole = 0x2800;
            if (entity->flipX)
                entity->velX.whole = Q16(1);
            else
                entity->velX.whole = -Q16(1);
        }
        break;
    case TSUCHINOKO_JUMP_AIR:
        {
            s32 flags = Entity_MoveWithCollision(entity, 0x10000, 0, 0x80000, 8);
            Entity_ClampXToRoom(entity, 1);
            if (flags & 4)
            {
                if ((RandomNumberGenerator() & 0x7F) < 16)
                {
                    entity->state = TSUCHINOKO_STATE_ATTACK;
                    entity->subState = 0;
                }
                else
                {
                    if ((RandomNumberGenerator() & 0x7F) < 16)
                        entity->subState = TSUCHINOKO_JUMP_DIG_START;
                    else if ((s16)entity->ext.tsuchinoko.maxHp / 2 >= (s16)entity->hp && (RandomNumberGenerator() & 0x7F) < 32)
                        entity->subState = TSUCHINOKO_JUMP_DIG_START;
                    else if ((s16)entity->ext.tsuchinoko.maxHp / 4 >= (s16)entity->hp && (RandomNumberGenerator() & 0x7F) < 64)
                        entity->subState = TSUCHINOKO_JUMP_DIG_START;
                    else
                    {
                        Anim_StartIndexed(entity, 1, 0, 0);
                        entity->subState = TSUCHINOKO_JUMP_CROUCH;
                    }
                }
            }
        }
        break;
    case TSUCHINOKO_JUMP_DIG_START:
        Anim_StartIndexed(entity, 2, 0, 0);
        entity->flipX = Entity_IsTargetRight(entity);
        entity->subState++;
        break;
    case TSUCHINOKO_JUMP_DIG:
        if (entity->animStep == 3 && entity->animTimer == 20)
        {
            Anim_StartIndexed(entity, 3, 0, 0);
            entity->subState++;
        }
        break;
    case TSUCHINOKO_JUMP_DIG_AWAY:
        if (entity->animStep > 1)
        {
            if ((entity->timer++ & 15) == 0)
            {
                Tsuchinoko_SpawnDroplet(entity);
                PlaySong(0x152);
            }
        }
        if (entity->animDone)
            entity->deleteRequested = 1;
        break;
    }
}

void Tsuchinoko_SpitShot(struct EwramData_EntityData *);
void TsuchinokoShot_Update(struct EwramData_EntityData *);
s32 TsuchinokoShot_LoadGraphics(struct EwramData_EntityData *, struct EwramData_EntityData *);
void TsuchinokoShot_EnableHitBoxes(struct EwramData_EntityData *);
void TsuchinokoShot_DamagePlayerOnContact(struct EwramData_EntityData *entity);
void TsuchinokoShot_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit);
void TsuchinokoDroplet_Update(struct EwramData_EntityData *);

/* Attack on animation event 3, then resume jumping when it finishes. */
void Tsuchinoko_UpdateAttack(struct EwramData_EntityData *entity)
{
    switch (entity->subState)
    {
    case TSUCHINOKO_ATTACK_START:
        Anim_StartIndexed(entity, 2, 0, 0);
        entity->flipX = Entity_IsTargetRight(entity);
        entity->subState++;
        break;
    case TSUCHINOKO_ATTACK_SPIT:
        if (entity->animStep == 3 && entity->animTimer == 0)
        {
            Tsuchinoko_SpitShot(entity);
            PlaySong(SE_SWING);
        }
        if (entity->animDone)
        {
            entity->state = TSUCHINOKO_STATE_JUMP;
            entity->subState = TSUCHINOKO_JUMP_CROUCH;
            Anim_StartIndexed(entity, 1, 0, 0);
        }
        break;
    }
}
/* Fall and blink for 60 frames; emit effects at frames 0 and 8. */
void Tsuchinoko_UpdateDeath(struct EwramData_EntityData *entity)
{
    s32 x, y;
    switch (entity->subState)
    {
    case 0:
        entity->velX.whole = 0;
        entity->velY.whole = 0;
        entity->accelY.whole = 0x1000;
        {
            x = entity->posX.whole + (RandomNumberGenerator() & 0x7FFFF) - 0x40000;
            y = entity->posY.whole + (RandomNumberGenerator() & 0x7FFFF) - 0x40000;
            {
                s32 vx = RandomNumberGenerator();
                s32 vy;
                vx &= 0x1FFFF;
                vx -= 0x10000;
                vy = RandomNumberGenerator();
                vy &= 0x1FFFF;
                vy -= 0x10000;
                Effect_SpawnParticleAnim13(x, y, vx, vy, entity->spriteLayer - 1, 2);
            }
        }
        entity->timer = 60;
        entity->subState++;
        /* fall through */
    case 1:
        if (entity->timer == 52)
        {
            x = entity->posX.whole + (RandomNumberGenerator() & 0x7FFFF) - 0x40000;
            y = entity->posY.whole + (RandomNumberGenerator() & 0x7FFFF) - 0x40000;
            {
                s32 vx = RandomNumberGenerator();
                s32 vy;
                vx &= 0x1FFFF;
                vx -= 0x10000;
                vy = RandomNumberGenerator();
                vy &= 0x1FFFF;
                vy -= 0x10000;
                Effect_SpawnParticleAnim13(x, y, vx, vy, entity->spriteLayer - 1, 2);
            }
        }
        EntityAccelerateAndMove(entity, 0x8000);
        entity->hidden = Entity_GetVisibilityPattern(entity->timer);
        if ((s8)--entity->timer <= 0)
            entity->deleteRequested = 1;
        break;
    }
}

void Tsuchinoko_OnHit(struct EwramData_EntityData *entity, struct EwramData_EntityData *attacker, u16 *hit)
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
        PlaySong(SE_ENEMY_DEATH_SOFT);
        Anim_Start(entity, &sTsuchinokoHitAnimScript, 0, 0);
        entity->palette = entity->basePalette;
        entity->timer = 0x3C;
        entity->state = TSUCHINOKO_STATE_DEATH;
        entity->subState = 0;
    }
}

/**
 * @brief Spit a falling shot from parent (TsuchinokoShot_Update, attribute 0x40
 * on contact).
 */
void Tsuchinoko_SpitShot(struct EwramData_EntityData *parent)
{
    struct EwramData_EntityData *child = EntityCreateInRange(ENTITY_SLOT_OBJECT_FIRST, ENTITY_SLOT_OBJECT_LAST, TsuchinokoShot_Update);
    if (child != NULL)
    {
        if ((u8)TsuchinokoShot_LoadGraphics(parent, child) == 0)
            EntityDelete(child);
        child->scrollWithBg = 1;
        Anim_StartIndexed(child, 4, 0, 1);
        Anim_Update(child);
        TsuchinokoShot_EnableHitBoxes(child);
        child->spriteLayer = parent->spriteLayer + 1;
        ENTITY_CREATOR(child) = parent;
        child->flipX = parent->flipX;
        if (parent->flipX)
            child->posX.part16.integer = parent->posX.part16.integer;
        else
            child->posX.part16.integer = parent->posX.part16.integer;
        child->posY.part16.integer = parent->posY.part16.integer - 26;
        if (parent->flipX)
            child->velX.whole = Q16(3);
        else
            child->velX.whole = -Q16(3);
        child->velY.whole = -Q16(1);
        child->accelX.whole = 0;
        child->accelY.whole = 0x1800;
        child->spawnIndex = parent->spawnIndex;
        child->basePalette = parent->basePalette;
        child->attack = parent->attack;
    }
}

/**
 * @brief A785C | Activate box slot 0xA with
 * TsuchinokoShot_DamagePlayerOnContact / TsuchinokoShot_OnHit and set both
 * boxes to the bytes of 0x0808FCFC (x -4, y -4, w 8, h 8 - not a ROM address);
 * clear HIT_NO_ATTACK and HIT_NO_DAMAGE.
 */
void TsuchinokoShot_EnableHitBoxes(struct EwramData_EntityData *entity)
{
    u32 box = HITBOX(-4, -4, 8, 8);

    Hit_Enable(entity, 0xA, TsuchinokoShot_DamagePlayerOnContact, TsuchinokoShot_OnHit);
    HitBox_SetBody(entity, &box);
    HitBox_SetAttack(entity, &box);
    entity->hit.flags &= ~HIT_NO_ATTACK;
    entity->hit.flags &= ~HIT_NO_DAMAGE;
}

static inline u8 LoadTsuchinokoGraphics(struct EwramData_EntityData *parent, struct EwramData_EntityData *child)
{
    s32 tiles = ObjGfx_Find(sTsuchinokoGfx);
    if (tiles < 0)
        return 0;
    Sprite_Attach(child, sTsuchinokoSpriteSheet, tiles, parent->basePalette);
    child->drawFunc = Sprite_DrawEntity;
    return 1;
}

/* Create a randomly flipped falling effect with no contact callback. */
void Tsuchinoko_SpawnDroplet(struct EwramData_EntityData *parent)
{
    struct EwramData_EntityData *child = EntityCreateInRange(ENTITY_SLOT_OBJECT_FIRST, ENTITY_SLOT_OBJECT_LAST, TsuchinokoDroplet_Update);
    if (child != NULL)
    {
        if (!LoadTsuchinokoGraphics(parent, child))
            EntityDelete(child);
        child->scrollWithBg = 1;
        child->animFrame = 18;
        {
            u8 flags = child->hit.flags;
            flags |= 2;
            flags |= 4;
            child->hit.flags = flags;
        }
        child->spriteLayer = parent->spriteLayer - 1;
        ENTITY_CREATOR(child) = parent;
        child->flipX = RandomNumberGenerator() % 2;
        child->flipY = RandomNumberGenerator() % 2;
        child->posX.part16.integer = parent->posX.part16.integer;
        child->posY.part16.integer = parent->posY.part16.integer;
        child->velX.whole = (RandomNumberGenerator() % 0x20000) - 0x10000;
        child->velY.whole = -0x10000 - (RandomNumberGenerator() % 0x10000);
        child->accelX.whole = 0;
        child->accelY.whole = 0x1800;
        child->spawnIndex = parent->spawnIndex;
        child->basePalette = parent->basePalette;
        child->attack = parent->attack;
    }
}

/**
 * @brief A79D8 | Falling projectile with a hit box (Hit_CheckWithPlayer);
 * deleted outside the screen.
 */
void TsuchinokoShot_Update(struct EwramData_EntityData *entity)
{
    struct HitResult result;

    if (entity->state == 0)
    {
        EntityAccelerateAndMove(entity, 0x40000);
        if (EntityIsOutsideScreen(entity, 1))
        {
            EntityDelete(entity);
            return;
        }
    }
    Hit_CheckWithPlayer(&result, entity);
    Anim_Update(entity);
}

/**
 * @brief A7A18 | Give child Tsuchinoko's graphics (palette row of
 * entity); 0 when no graphics slot is free.
 */
s32 TsuchinokoShot_LoadGraphics(struct EwramData_EntityData *entity, struct EwramData_EntityData *child)
{
    s32 gfx = ObjGfx_Find(sTsuchinokoGfx);

    if (gfx < 0)
        return 0;
    Sprite_Attach(child, sTsuchinokoSpriteSheet, gfx, entity->basePalette);
    child->drawFunc = Sprite_DrawEntity;
    return 1;
}

/**
 * @brief A7A54 | Contact: Player_ApplyContactDamage(attack, 0x40, 0, 0), then
 * end (deleteRequested).
 */
void TsuchinokoShot_DamagePlayerOnContact(struct EwramData_EntityData *entity)
{
    struct PlayerContactDamage contactDamage;

    contactDamage.attack = entity->attack;
    contactDamage.attributes = 0x40;
    contactDamage.unused = 0;
    contactDamage.reaction = 0;
    contactDamage.sourceX = entity->posX.whole;
    contactDamage.sourceY = entity->posY.whole;
    Player_ApplyContactDamage(&contactDamage);
    entity->deleteRequested = 1;
}

/**
 * @brief A7A90 | Hit: hit effect and end (deleteRequested).
 */
void TsuchinokoShot_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit)
{
    Player_CalculateAttackPower(hit[2]);
    entity->deleteRequested = 1;
}

/**
 * @brief A7AAC | Falling projectile without hit box; deleted outside the
 * screen.
 */
void TsuchinokoDroplet_Update(struct EwramData_EntityData *entity)
{
    struct HitResult result;

    if (entity->state == 0)
    {
        EntityAccelerateAndMove(entity, 0x40000);
        if (EntityIsOutsideScreen(entity, 1))
            EntityDelete(entity);
    }
}

/**
 * @brief A7ADC | Load the graphics of Tsuchinoko; 0 when no slot is free.
 */
u8 Tsuchinoko_LoadGraphics(struct EwramData_EntityData *entity)
{
    s32 gfx = ObjGfx_LoadResource(sTsuchinokoGfx, 0);

    if (gfx < 0)
        return 0;
    entity->basePalette = ObjPalette_FindOrLoadVariant(sTsuchinokoPalette, 0);
    Sprite_Attach(entity, sTsuchinokoSpriteSheet, gfx, entity->basePalette);
    entity->drawFunc = Sprite_DrawEntity;
    return 1;
}

/**
 * @brief A7B28 | Player_ApplyContactDamage with (attack, 0, 0, 0) at the entity
 * position (same as Chaos2Part_DamagePlayerOnContact).
 */
void Tsuchinoko_DamagePlayerOnContact(struct EwramData_EntityData *entity)
{
    Entity_DamagePlayerOnContact(entity, 0, 0, 0);
}

void EnemyTsuchinokoUpdate(struct EwramData_EntityData *entity)
{
    struct HitResult result;
    if (entity->state != TSUCHINOKO_STATE_DEATH) Enemy_UpdateHitFlash(entity);
    if (Entity_IsTimeStopped(entity) && entity->state != TSUCHINOKO_STATE_DEATH)
    {
        Hit_CheckWithPlayer(&result, entity);
        return;
    }
    switch (entity->state)
    {
    case TSUCHINOKO_STATE_JUMP: Tsuchinoko_UpdateJump(entity); break;
    case TSUCHINOKO_STATE_ATTACK: Tsuchinoko_UpdateAttack(entity); break;
    case TSUCHINOKO_STATE_DEATH: Tsuchinoko_UpdateDeath(entity); break;
    case TSUCHINOKO_STATE_ANIM_ONLY: Anim_Update(entity); return;
    }
    Entity_AnimateWithBoxes(entity);
    Enemy_CheckHitPlayer(entity);
}
