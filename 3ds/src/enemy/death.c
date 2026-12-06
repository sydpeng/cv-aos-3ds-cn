/*
 * Death: the weapon (boss arm segment), trails, blink / intro effects, floating weapons, blades and the fight.
 */
#include "death.h"
#include "core.h"
#include "music.h"
#include "sound.h"
#include "player_core.h"
#include "graphics.h"
#include "gameplay.h"
#include "structs/ewram.h"
#include "structs/entity_render_flags.h"
#include "structs/main.h"
#include "syscalls.h"
#include "entity_hit.h"
#include "in_game.h"
#include "boss_defeat.h"
#include "effects.h"
#include "enemy_common.h"
#include "entity_common.h"
#include "entity_motion.h"
#include "hitbox.h"
#include "killer_mantle.h"
#include "math_anim.h"
#include "oam.h"
#include "obj_gfx.h"
#include "obj_palette.h"
#include "palette.h"
#include "damage_numbers.h"
#include "player_level.h"
#include "data/data_118B48.h"
#include "data/data_4F1444.h"
#include "hit_shared_history.h"
#include "constants/songs.h"
#include "constants/hit_flags.h"

/* States of DeathWeapon (entity->state). */
enum {
    DEATH_WEAPON_STATE_INIT = 0,
    DEATH_WEAPON_STATE_APPEAR = 1,
    DEATH_WEAPON_STATE_ATTACH = 2,
    DEATH_WEAPON_STATE_FOLLOW = 3,
    DEATH_WEAPON_STATE_WALL_TRAVERSAL = 4,
    DEATH_WEAPON_STATE_THROWN = 5,
    DEATH_WEAPON_STATE_RETURN = 6,
    DEATH_WEAPON_STATE_CATCH = 7,
    DEATH_WEAPON_STATE_DISABLED = 8,
    DEATH_WEAPON_STATE_FLY_AWAY = 9,
    DEATH_WEAPON_STATE_DELETE = 10,
};

/* States of DeathTrail (entity->state). */
enum {
    DEATH_TRAIL_STATE_INIT = 0,
    DEATH_TRAIL_STATE_FADE = 1,
    DEATH_TRAIL_STATE_DELETE = 2,
};

/* States of DeathBlink (entity->state). */
enum {
    DEATH_BLINK_STATE_INIT = 0,
    DEATH_BLINK_STATE_BLINK = 1,
    DEATH_BLINK_STATE_DELETE = 2,
};

/* States of DeathIntroEffect (entity->state). */
enum {
    DEATH_INTRO_EFFECT_STATE_INIT = 0,
    DEATH_INTRO_EFFECT_STATE_WAIT = 1,
    DEATH_INTRO_EFFECT_STATE_DELAY = 2,
    DEATH_INTRO_EFFECT_STATE_LEAVE = 3,
};

/* States of DeathFloatingWeapon (entity->state). */
enum {
    DEATH_FLOATING_WEAPON_STATE_INIT = 0,
    DEATH_FLOATING_WEAPON_STATE_WAIT_SIGNAL = 1,
    DEATH_FLOATING_WEAPON_STATE_MOVE_OUT = 2,
    DEATH_FLOATING_WEAPON_STATE_MOVE_IN = 3,
    DEATH_FLOATING_WEAPON_STATE_ORBIT = 4,
    DEATH_FLOATING_WEAPON_STATE_SPIN = 5,
    DEATH_FLOATING_WEAPON_STATE_CHASE = 6,
    DEATH_FLOATING_WEAPON_STATE_DESTROYED = 7,
    DEATH_FLOATING_WEAPON_STATE_DELETE = 8,
};

/* States of DeathBlade (entity->state). */
enum {
    DEATH_BLADE_STATE_INIT = 0,
    DEATH_BLADE_STATE_APPEAR = 1,
    DEATH_BLADE_STATE_FLY = 2,
    DEATH_BLADE_STATE_BREAK = 3,
    DEATH_BLADE_STATE_DELETE = 4,
};

/* States of DeathPillar (entity->state). */
enum {
    DEATH_PILLAR_STATE_INIT = 0,
    DEATH_PILLAR_STATE_GROW = 1,
    DEATH_PILLAR_STATE_HOLD = 2,
    DEATH_PILLAR_STATE_DELETE = 3,
};

/* States of DeathReward (entity->state). */
enum {
    DEATH_REWARD_STATE_INIT = 0,
    DEATH_REWARD_STATE_GROW = 1,
    DEATH_REWARD_STATE_HOLD = 2,
    DEATH_REWARD_STATE_SHRINK = 3,
};

/* States of DeathDebris (entity->state). */
enum {
    DEATH_DEBRIS_STATE_INIT = 0,
    DEATH_DEBRIS_STATE_DELAY = 1,
    DEATH_DEBRIS_STATE_SPIRAL = 2,
    DEATH_DEBRIS_STATE_DELETE = 3,
};

/* entity->subState of Death_UpdateIntro */
enum {
    DEATH_INTRO_WAIT_EVENT = 0,
    DEATH_INTRO_WAIT_PLAYER = 1,
    DEATH_INTRO_DELAY = 2,
    DEATH_INTRO_DESCEND = 3,
};

/* entity->subState of Death_UpdateFirstPhase */
enum {
    DEATH_FIRST_PHASE_START = 0,
    DEATH_FIRST_PHASE_HOVER = 1,
    DEATH_FIRST_PHASE_BLADE_START = 2,
    DEATH_FIRST_PHASE_BLADE_SUMMON = 3,
    DEATH_FIRST_PHASE_BLADE_END = 4,
    DEATH_FIRST_PHASE_PILLARS = 5,
    DEATH_FIRST_PHASE_RECOVER = 6,
    DEATH_FIRST_PHASE_WEAPON_COMMAND = 7,
};

/* entity->subState of Death_UpdateWeaponTransition */
enum {
    DEATH_WEAPON_TRANSITION_START = 0,
    DEATH_WEAPON_TRANSITION_MOVE = 1,
    DEATH_WEAPON_TRANSITION_ANIMATE = 2,
};

/* entity->subState of Death_UpdateHover */
enum {
    DEATH_HOVER_START = 0,
    DEATH_HOVER_TRACK = 1,
    DEATH_HOVER_UNUSED = 2,
};

/* entity->subState of Death_UpdateDashAttack */
enum {
    DEATH_DASH_START = 0,
    DEATH_DASH_APPROACH = 1,
    DEATH_DASH_WIND_UP = 2,
    DEATH_DASH_DASH = 3,
};

/* entity->subState of Death_UpdateThrowAttack */
enum {
    DEATH_THROW_START = 0,
    DEATH_THROW_APPROACH = 1,
    DEATH_THROW_THROW = 2,
    DEATH_THROW_WAIT_RETURN = 3,
    DEATH_THROW_RECOVER = 4,
};

/* entity->subState of Death_UpdateWallAttack */
enum {
    DEATH_WALL_START = 0,
    DEATH_WALL_ANIMATE = 1,
    DEATH_WALL_WAIT_WEAPON = 2,
};

/* entity->subState of Death_UpdateDeath */
enum {
    DEATH_DEFEAT_START = 0,
    DEATH_DEFEAT_WAIT = 1,
    DEATH_DEFEAT_FADE = 2,
    DEATH_DEFEAT_DONE = 3,
};

static inline s32 Entity_GetPixelX(struct EwramData_EntityData *entity)
{
    return (s16)entity->posX.part16.integer;
}

static inline s32 Entity_GetPixelY(struct EwramData_EntityData *entity)
{
    return (s16)entity->posY.part16.integer;
}

static inline s32 Square(s32 value)
{
    return value * value;
}

void DeathWeapon_DamagePlayerOnContact(struct EwramData_EntityData *);


void DeathFloatingWeaponHitBox_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit);
void DeathFloatingWeapon_OnHit(struct EwramData_EntityData *, s32, u16 *);
void DeathBlade_OnHit(struct EwramData_EntityData *);
void DeathPillar_DamagePlayerOnContact(struct EwramData_EntityData *);
void Death_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit);

/**
 * @brief Create a helper object owned by the entity; return it or NULL.
 */
static inline struct EwramData_EntityData *Death_CreateHelper(struct EwramData_EntityData *owner, EntityFunc func)
{
    struct EwramData_EntityData *child = Entity_CreateObject(func);

    if (child == NULL)
        return NULL;
    child->ext.deathHelper.ownerIndex = ENTITY_INDEX(owner);
    child->scrollWithBg = 1;
    return child;
}

/* States of Death (entity->state), named after the update function the dispatcher calls. */
enum {
    DEATH_STATE_INTRO = 0,
    DEATH_STATE_FIRST_PHASE = 1,
    DEATH_STATE_WEAPON_TRANSITION = 2,
    DEATH_STATE_HOVER = 3,
    DEATH_STATE_DASH_ATTACK = 4,
    DEATH_STATE_THROW_ATTACK = 5,
    DEATH_STATE_WALL_ATTACK = 6,
    DEATH_STATE_DEATH = 7,
    DEATH_STATE_ANIM_ONLY = 8,
};

/**
 * @brief Affine weapon controller: follow owner poses, perform throw/return
 * or wall traversal from owner flags, and fly away on owner defeat.
 * A secondary instance mirrors the primary weapon and shares its lifetime.
 */
void DeathWeapon_Update(struct EwramData_EntityData *entity)
{
    struct HitResult result;
    struct EwramData_EntityData *owner = &gEwramData->entityData[(u8)entity->ext.deathHelper.ownerIndex];
    const struct ArmPose *pose = &sDeathWeaponArmPoses[(u8)owner->ext.death.dashStep];
    s32 dx, dy, angle;
    s32 zero;
    u8 t;

    if (entity->state >= DEATH_WEAPON_STATE_FOLLOW && entity->state <= DEATH_WEAPON_STATE_CATCH && (owner->enemyFlags & ENEMY_FLAG_DEFEATED))
    {
        Sound_StopTracked(0x105);
        entity->attack = 0x28;
        entity->state = DEATH_WEAPON_STATE_FLY_AWAY;
        entity->velX.whole = Q16(1.5);
        entity->accelX.whole = 0;
        entity->velY.whole = -Q16(4);
        entity->accelY.whole = Q16(0.125);
        entity->hidden = 0;
    }
    switch (entity->state)
    {
    case DEATH_WEAPON_STATE_INIT:
    {
        u16 slot;
        if (!Entity_LoadGraphics(entity, sDeathGfx, sDeathPalette, 1, sDeathSpriteSheet))
        {
            EntityDelete(entity);
            return;
        }
        slot = ObjAffine_Alloc(1);
        if ((s16)slot < 0)
        {
            EntityDelete(entity);
            return;
        }
        entity->affineIndex = slot;
        entity->affine = 1;
        entity->attack = owner->attack;
        entity->enemyId = owner->enemyId;
        entity->spriteLayer = owner->spriteLayer;
        Anim_StartIndexed(entity, 0x11, 2, 0);
        Anim_Update(entity);
        Hit_Enable(entity, 8, DeathWeapon_DamagePlayerOnContact, 0);
        entity->hit.flags |= HIT_NO_DAMAGE;
        entity->attack = 0x3C;
        entity->ext.deathWeapon.angle = ANGLE_90;
        if (entity->ext.deathWeapon.mirror)
        {
            entity->state = DEATH_WEAPON_STATE_DISABLED;
            break;
        }
        entity->state = DEATH_WEAPON_STATE_APPEAR;
        entity->timer = 8;
    }
    case DEATH_WEAPON_STATE_APPEAR:
        entity->posX.whole = owner->posX.whole;
        entity->posY.whole = owner->posY.whole - 0x280000;
        if (entity->timer)
        {
            if ((u8)--entity->timer > 3)
                break;
            if (entity->timer & 1)
                entity->palette = owner->palette;
            else
                entity->palette = entity->basePalette;
            break;
        }
        entity->timer = 4;
        entity->palette = owner->palette;
        entity->state = DEATH_WEAPON_STATE_ATTACH;
    case DEATH_WEAPON_STATE_ATTACH:
        entity->ext.deathWeapon.angle = (entity->timer << 10) + pose->angle;
        entity->posX.part16.integer = owner->posX.part16.integer + pose->dx;
        { u16 v_ = owner->posY.part16.integer + pose->dy - entity->timer; register u16 *p_ asm("r3") = &entity->posY.part16.integer; *p_ = v_; } /* FAKEMATCH: pinned register */
        if ((t = entity->timer) != 0)
            goto count;
        entity->state = DEATH_WEAPON_STATE_FOLLOW;
        break;
    case DEATH_WEAPON_STATE_FOLLOW:
    {
        u32 flags = (u16)(owner->ext.death.flags & DEATH_FLAG_WEAPON_THROWN);
        if (flags)
        {
            entity->attack = 0x41;
            entity->hidden = 0;
            entity->ext.deathWeapon.spin = 0x7A0;
            entity->velX.whole = Q16(4.5);
            entity->accelX.whole = -0x1000;
            entity->velY.whole = 0;
            entity->accelY.whole = 0;
            entity->timer = 0x10;
            if (!owner->flipX)
            {
                entity->ext.deathWeapon.spin = -entity->ext.deathWeapon.spin;
                entity->velX.whole = -entity->velX.whole;
                entity->accelX.whole = -entity->accelX.whole;
            }
            entity->state = DEATH_WEAPON_STATE_THROWN;
            break;
        }
        if (owner->ext.death.flags & DEATH_FLAG_WALL_ATTACK)
        {
            entity->attack = 0x46;
            entity->hidden = 0;
            entity->state = DEATH_WEAPON_STATE_WALL_TRAVERSAL;
            entity->stage = flags;
            break;
        }
        entity->attack = 0x3C;
        entity->hidden = pose->flag;
        if (!owner->flipX)
        {
            entity->ext.deathWeapon.angle = pose->angle;
            entity->posX.part16.integer = owner->posX.part16.integer + pose->dx;
        }
        else
        {
            s32 an = pose->angle;
            entity->ext.deathWeapon.angle = -ANGLE_180 - an;
            entity->posX.part16.integer = owner->posX.part16.integer - pose->dx;
        }
        entity->posY.part16.integer = owner->posY.part16.integer + pose->dy;
        entity->spriteLayer = owner->spriteLayer + pose->layer;
        entity->flipX = owner->flipX;
        break;
    }
    case DEATH_WEAPON_STATE_THROWN:
        entity->ext.deathWeapon.angle += entity->ext.deathWeapon.spin;
        if (!(entity->subState & 0x1F))
            PlaySong(0x135);
        if (owner->ext.death.flags & DEATH_FLAG_WEAPON_ATTACK)
            entity->state = DEATH_WEAPON_STATE_RETURN;
        break;
    case DEATH_WEAPON_STATE_RETURN:
    {
        if (!(entity->subState & 0x1F))
            PlaySong(0x135);
        entity->ext.deathWeapon.angle += entity->ext.deathWeapon.spin;
        EntityAccelerateAndMove(entity, 0x20000);
        if ((t = entity->timer) != 0)
            goto count;
        zero = owner->posX.whole - entity->posX.whole;
        if (zero < 0)
            zero = entity->posX.whole - owner->posX.whole;
        if (zero > 0x1FFFF)
            break;
        owner->ext.death.flags &= ~(DEATH_FLAG_WEAPON_ATTACK | DEATH_FLAG_WEAPON_THROWN);
        entity->timer = 0x34;
        entity->state = DEATH_WEAPON_STATE_CATCH;
        break;
    }
    case DEATH_WEAPON_STATE_CATCH:
        entity->ext.deathWeapon.angle += entity->ext.deathWeapon.spin;
        if (entity->ext.deathWeapon.spin >= 0)
            entity->ext.deathWeapon.spin = entity->ext.deathWeapon.spin * 11 / 12;
        else
            entity->ext.deathWeapon.spin = entity->ext.deathWeapon.spin * 15 / 16;
        entity->posX.part16.integer = owner->posX.part16.integer;
        { u16 v_ = owner->posY.part16.integer - 0x26; register u16 *p_ asm("r3") = &entity->posY.part16.integer; *p_ = v_; } /* FAKEMATCH: pinned register */
        if ((t = entity->timer) == 0)
        {
            entity->state = DEATH_WEAPON_STATE_FOLLOW;
            break;
        }
    count:
        entity->timer = t - 1;
        break;
    case DEATH_WEAPON_STATE_WALL_TRAVERSAL:
        if (DeathWeapon_UpdateWallTraversal(entity, owner))
        {
            owner->ext.death.flags &= ~DEATH_FLAG_WALL_ATTACK;
            entity->state = DEATH_WEAPON_STATE_FOLLOW;
        }
        break;
    case DEATH_WEAPON_STATE_FLY_AWAY:
        entity->ext.deathWeapon.angle += 0x790;
        EntityAccelerateAndMove(entity, 0x80000);
        if (EntityIsOutsideScreen(entity, 3))
        {
            entity->state = DEATH_WEAPON_STATE_DELETE;
            Player_SetSelectedTarget(NULL);
        }
        break;
    case DEATH_WEAPON_STATE_DELETE:
        ObjAffine_Free(entity->affineIndex);
        EntityDelete(entity);
        return;
    case DEATH_WEAPON_STATE_DISABLED:
    default:
        break;
    }
    if ((zero = entity->ext.deathWeapon.mirror) == 0)
    {
        ObjAffine_Set(entity->ext.deathWeapon.angle, 0x10000, 0x10000, entity->flipX, zero, entity->affineIndex);
    }
    else
    {
        owner = &gEwramData->entityData[entity->ext.deathWeapon.primaryIndex];
        if (owner->state == DEATH_WEAPON_STATE_DELETE)
        {
            ObjAffine_Free(entity->affineIndex);
            EntityDelete(entity);
            return;
        }
        entity->hidden = owner->hidden;
        entity->palette = owner->palette;
        { u8 v_ = owner->spriteLayer; u8 *p_ = &entity->spriteLayer; zero = 0; *p_ = v_; }
        entity->flipX = owner->flipX;
        entity->posX.whole = owner->posX.whole;
        entity->posY.whole = owner->posY.whole;
        entity->ext.deathWeapon.angle = -ANGLE_180 + owner->ext.deathWeapon.angle;
        ObjAffine_Set(entity->ext.deathWeapon.angle, 0x10000, 0x10000, entity->flipX, zero, entity->affineIndex);
    }
    if (entity->hidden)
        return;
    entity->subState++;
    if (entity->subState & 1)
    {
        struct EwramData_EntityData *fx;
        s32 x, y;
        s32 a;
        a = (s16)(entity->ext.deathWeapon.angle - ANGLE_90);
        x = Cos(a);
        y = 0x80000;
        do { do { x = x * 48 + RandomSigned(y); } while (0); } while (0); /* FAKEMATCH: do/while(0) only raises the register-allocation weight */
        do { do { y = Sin(a) * 48 + RandomSigned(y); } while (0); } while (0); /* FAKEMATCH: do/while(0) only raises the register-allocation weight */
        fx = Effect_SpawnShared(entity->posX.whole + x, entity->posY.whole + y, 0, 6);
        if (fx != NULL)
            fx->accelY.whole = -0x800;
    }
    {
        s32 ang = (s16)(-0x4000 + entity->ext.deathWeapon.angle);
        dx = Cos(ang) * 24;
        dy = Sin(ang) * 24;
        {
            u16 a = entity->ext.deathWeapon.angle;
            if (entity->flipX)
                a = (a << 16) + 0x80000000 >> 16;
            angle = (s16)a;
        }
        dx += Cos(angle) << 4;
        dy += Sin(angle) << 4;
    }
    HitBox_SetAttackRaw(entity, ((Q16_TO_INT(dx) - 16) & 0xFF) + (((Q16_TO_INT(dy) - 16) & 0xFF) << 8) + 0x20200000);
    Hit_CheckWithPlayer(&result, entity);
}

/**
 * @brief BCECC | Affine variant of DeathBlinkEffect_Update's effect (same graphics,
 * palette 0): allocates a matrix (affineIndex, affine) or is deleted,
 * priority 0x14, animation 0xC and a 10-frame counter; at 8 objMode = 1,
 * at 4 drawSkip = 1, at 0 (or DEATH_TRAIL_STATE_DELETE) the matrix is freed and the entity
 * deleted.  While alive the matrix rotates by ext.deathWeapon.angle (copied
 * from the weapon; scale 1.0, mirrored with flipX).
 */
void DeathWeaponTrail_Update(struct EwramData_EntityData *entity)
{
    switch (entity->state)
    {
    case DEATH_TRAIL_STATE_INIT:
    {
        u16 matrix;

        if (!Entity_LoadGraphics(entity, sDeathGfx, sDeathPalette, 0, sDeathSpriteSheet))
        {
            EntityDelete(entity);
            return;
        }
        matrix = ObjAffine_Alloc(1);
        if ((s16)matrix < 0)
        {
            EntityDelete(entity);
            return;
        }
        entity->affineIndex = matrix;
        entity->affine = 1;
        entity->spriteLayer = 0x14;
        Anim_StartIndexed(entity, 0xC, 2, 0);
        Anim_Update(entity);
        entity->timer = 10;
        entity->state = DEATH_TRAIL_STATE_FADE;
    }
        /* fall through */
    case DEATH_TRAIL_STATE_FADE:
        if (entity->timer == 8)
            entity->objMode = 1;
        if (entity->timer == 4)
            entity->drawSkip = 1;
        if (entity->timer != 0)
        {
            entity->timer--;
            break;
        }
    case DEATH_TRAIL_STATE_DELETE:
        ObjAffine_Free(entity->affineIndex);
        EntityDelete(entity);
        return;
    }
    ObjAffine_Set(entity->ext.deathWeapon.angle, 0x10000, 0x10000, entity->flipX, 0, entity->affineIndex);
}

/**
 * @brief BCFC8 | One-shot effect drawn just above its owner (entity slot
 * ownerIndex, priority + 1).  State 0 loads graphics sDeathGfx /
 * sDeathPalette / sDeathSpriteSheet (palette 2), plays animation subState and
 * starts a 12-frame counter (timer) with drawSkip = 1; at 8 it sets
 * objMode = 1 and clears drawSkip, at 4 sets drawSkip again, and at 0 (or
 * in DEATH_BLINK_STATE_DELETE) the entity is deleted.
 */
void DeathBlinkEffect_Update(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *owner = &gEwramData->entityData[(u8)entity->ext.deathHelper.ownerIndex];

    switch (entity->state)
    {
    case DEATH_BLINK_STATE_INIT:
        if (!Entity_LoadGraphics(entity, sDeathGfx, sDeathPalette, 2, sDeathSpriteSheet))
        {
            EntityDelete(entity);
            return;
        }
        entity->spriteLayer = owner->spriteLayer + 1;
        Anim_StartIndexed(entity, entity->subState, 2, 0);
        Anim_Update(entity);
        entity->drawSkip = 1;
        entity->timer = 12;
        entity->state = DEATH_BLINK_STATE_BLINK;
    case DEATH_BLINK_STATE_BLINK:
        if (entity->timer == 8)
        {
            entity->objMode = 1;
            entity->drawSkip = 0;
        }
        if (entity->timer == 4)
            entity->drawSkip = 1;
        if (entity->timer != 0)
        {
            entity->timer--;
            break;
        }
    case DEATH_BLINK_STATE_DELETE:
        EntityDelete(entity);
        break;
    }
}

/* Screen-fixed effect: wait for the owner's flag, then rise and leave a trail
 * of DeathBlinkEffect_Update sparks before deleting itself. */
void DeathIntroEffect_Update(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *owner = &gEwramData->entityData[(u8)entity->ext.deathHelper.ownerIndex];

    switch (entity->state)
    {
        case DEATH_INTRO_EFFECT_STATE_INIT:
            if (!Entity_LoadGraphics(entity, sDeathGfx, sDeathPalette, 2, sDeathSpriteSheet))
            {
                EntityDelete(entity);
                return;
            }
            entity->spriteLayer = 0x19;
            Anim_StartIndexed(entity, 0x18, 2, 1);
            entity->scrollWithBg = 0;
            entity->velX.whole = Q16(128);
            entity->velY.whole = Q16(96);
            entity->state = DEATH_INTRO_EFFECT_STATE_WAIT;
            /* Fall through. */
        case DEATH_INTRO_EFFECT_STATE_WAIT:
            {
                struct BgLayerState *bg = &gEwramData->bgInfo[1];
                entity->posX.whole = entity->velX.whole - bg->xPos.whole / 2;
                entity->posY.whole = entity->velY.whole - bg->yPos.whole / 2;
            }
            if (owner->ext.death.flags & DEATH_FLAG_INTRO_DONE)
            {
                entity->timer = 0x30;
                entity->state = DEATH_INTRO_EFFECT_STATE_DELAY;
            }
            break;
        case DEATH_INTRO_EFFECT_STATE_DELAY:
            {
                struct BgLayerState *bg = &gEwramData->bgInfo[1];
                entity->posX.whole = entity->velX.whole - bg->xPos.whole / 2;
                entity->posY.whole = entity->velY.whole - bg->yPos.whole / 2;
            }
            if (entity->timer == 0)
            {
                entity->state = DEATH_INTRO_EFFECT_STATE_LEAVE;
                entity->timer = 0x20;
                entity->velY.whole = -Q16(1);
                entity->accelY.whole = -Q16(0.125);
                break;
            }
            entity->timer--;
            break;
        case DEATH_INTRO_EFFECT_STATE_LEAVE:
            EntityAccelerateAndMoveY(entity, 0x80000);
            if (!(entity->timer & 3))
            {
                struct EwramData_EntityData *spark = Death_CreateHelper(entity, DeathBlinkEffect_Update);
                if (spark)
                {
                    spark->posX.whole = entity->posX.whole;
                    spark->posY.whole = entity->posY.whole;
                    spark->subState = 0x18;
                }
            }
            if (entity->timer == 0)
            {
                EntityDelete(entity);
                return;
            }
            entity->timer--;
            break;
    }
    Anim_Update(entity);
}

/**
 * @brief BD20C | Sprite used as OBJ window, owned by entity slot ownerIndex.
 * Keeps DISPCNT bit 15 set every frame.  State 0 sets WINOUT to 0x2F3F,
 * loads the graphics (sCommonObjectGfx / sCommonObjectSpriteSheet, palette 6), priority
 * 0x12, frame 0x3F, draw callback Sprite_DrawEntity, objMode = 2 and places
 * itself at the owner + (0x20, 0x18).  It is deleted once the owner's
 * state exceeds 2.
 */
void DeathFloatingWeaponWindow_Update(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *owner = &gEwramData->entityData[(u8)entity->ext.deathHelper.ownerIndex];
    s32 slot;

    gIwramData.dispCnt |= 0x8000; /* OBJ window on */
    switch (entity->state)
    {
    case 0:
        gDisplayRegisters.winOut_L = 0x3F;
        gDisplayRegisters.winOut_H = 0x2F;
        slot = ObjGfx_Find(sCommonObjectGfx);
        Sprite_Attach(entity, sCommonObjectSpriteSheet, slot, 6);
        entity->spriteLayer = 0x12;
        entity->animFrame = 0x3F;
        entity->drawFunc = Sprite_DrawEntity;
        entity->objMode = 2;
        entity->posX.part16.integer = owner->posX.part16.integer + 0x20;
        entity->posY.part16.integer = owner->posY.part16.integer + 0x18;
        entity->state = 1;
    case 1:
        if (owner->state > DEATH_FLOATING_WEAPON_STATE_MOVE_OUT)
            EntityDelete(entity);
        break;
    }
}

/**
 * @brief BD2D0 | Attached hitbox: the owner is entity slot ownerIndex (byte).
 * Deleted as soon as the owner's HP drops to 0.  State 0 registers
 * box slot 8 with callback DeathFloatingWeaponHitBox_OnHit (Hit_Enable) and sets bit 1 of
 * flags; state 1 follows the owner's position, copies its current box
 * (Hit_GetEntityBoxes) with HitBox_SetBodyRaw and runs the collision check
 * Hit_CheckWithPlayerSharedHistory against the owner.
 */
void DeathFloatingWeaponHitBox_Update(struct EwramData_EntityData *entity)
{
    struct HitResult result;
    struct EwramData_EntityData *owner = &gEwramData->entityData[(u8)entity->ext.deathHelper.ownerIndex];

    if ((s16)owner->hp <= 0)
    {
        EntityDelete(entity);
        return;
    }
    switch (entity->state)
    {
    case 0:
        Hit_Enable(entity, 8, NULL, DeathFloatingWeaponHitBox_OnHit);
        entity->hit.flags |= HIT_NO_ATTACK;
        entity->state++;
        break;
    case 1:
        entity->posX.whole = owner->posX.whole;
        entity->posY.whole = owner->posY.whole;
        HitBox_SetBodyRaw(entity, *(s32 *)Hit_GetEntityBoxes(owner));
        Hit_CheckWithPlayerSharedHistory(&result, entity, owner);
        break;
    }
}

#define MOVE_TO_A(x0, y0, tx, ty, shift, ANGLE)                                                         \
    {                                                                                    \
        u32 dist;                                                                        \
        u16 angle;                                                                       \
        x0 = entity->posX.whole;                                                         \
        y0 = entity->posY.whole;                                                         \
        dist = Sqrt(Square((x0 - (tx)) >> 16) + Square((y0 - (ty)) >> 16)) << 16;              \
        angle = ANGLE(tx, ty); \
        dist >>= (shift);                                                                \
        Entity_AccelerateAlongAngle(entity, angle, dist, 0, 0, 0);                                      \
        entity->velX.whole = entity->posX.whole - x0;                                    \
        entity->velY.whole = entity->posY.whole - y0;                                    \
    }

#define MOVE_TO(x0, y0, tx, ty, shift) MOVE_TO_A(x0, y0, tx, ty, shift, ANGLE)
#define BOX(x, y) (((Q16_TO_INT(x) - 8) & 0xFF) + (((Q16_TO_INT(y) - 8) & 0xFF) << 8) + 0x10100000)

#define ANGLE(tx, ty) ArcTan2(Q16_TO_INT(tx) - Entity_GetPixelX(entity), Q16_TO_INT(ty) - Entity_GetPixelY(entity))
/* Case 4 copy: posY value pinned to r2, so dx takes r3 and the ldrsh scratch is r1; otherwise r3
   joins the function-wide spill register set and the reload rotation drifts. */
#define ANGLE3(tx, ty) ArcTan2(Q16_TO_INT(tx) - (s16)entity->posX.part16.integer, Q16_TO_INT(ty) - ({ register s32 py asm("r2") = (s16)entity->posY.part16.integer; /* FAKEMATCH: posY value in r2 */ asm("" : "+r"(py)); /* FAKEMATCH */ py; }))
/**
 * @brief Create the destructible affine weapon with an OBJ window and shared-
 * history hitbox. Follow the boss, spin and approach the player from owner
 * flags; on defeat notify the boss and remove with effects.
 */
void DeathFloatingWeapon_Update(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *parent = &gEwramData->entityData[(u8)entity->ext.deathHelper.ownerIndex];
    struct HitResult res;
    s32 b;
    s32 sx, sy;

    switch (entity->state)
    {
    case DEATH_FLOATING_WEAPON_STATE_INIT:
    {
        u16 slot;
        if (!Entity_LoadGraphics(entity, sDeathGfx, sDeathPalette, 0, sDeathSpriteSheet))
        {
            EntityDelete(entity);
            return;
        }
        slot = ObjAffine_Alloc(1);
        if ((s16)slot < 0)
        {
            EntityDelete(entity);
            return;
        }
        entity->enemyId = parent->enemyId;
        Enemy_ResetFromTemplate(entity);
        entity->hp = 0x7D0;
        Hit_Enable(entity, 8, Enemy_OnContactMask1, DeathFloatingWeapon_OnHit);
        entity->affineIndex = slot;
        entity->affine = 1;
        entity->spriteLayer = 0x12;
        Anim_StartIndexed(entity, 0xC, 2, 0);
        Anim_Update(entity);
        if (parent->spawnParam0 != 0)
        {
            struct BgLayerState *bg = &gEwramData->bgInfo[1];
            entity->posX.part16.integer = 0xE8 - bg->xPos.part16.integer;
            entity->posY.part16.integer = 0x64 - bg->yPos.part16.integer;
            entity->state = DEATH_FLOATING_WEAPON_STATE_WAIT_SIGNAL;
            entity->ext.deathWeapon.angle = 0x1000;
            Death_CreateHelper(entity, DeathFloatingWeaponWindow_Update);
            entity->hit.flags |= HIT_NO_DAMAGE;
        }
        else
        {
            entity->posX.whole = parent->posX.whole;
            entity->posY.whole = parent->posY.whole;
            entity->state = DEATH_FLOATING_WEAPON_STATE_ORBIT;
        }
        Death_CreateHelper(entity, DeathFloatingWeaponHitBox_Update);
        break;
    }
    case DEATH_FLOATING_WEAPON_STATE_WAIT_SIGNAL:
        if (parent->ext.death.flags & DEATH_FLAG_INTRO_DONE)
        {
            entity->state = DEATH_FLOATING_WEAPON_STATE_MOVE_OUT;
            entity->ext.deathFloatingWeapon.timer = 0x20;
            PlaySong(0x124);
        }
        break;
    case DEATH_FLOATING_WEAPON_STATE_MOVE_OUT:
    {
        s32 x0, y0;
        s32 tx = parent->posX.whole + 0x500000;
        MOVE_TO(x0, y0, tx, 0x200000, 5);
        entity->ext.deathWeapon.angle -= 0x66;
        if (entity->ext.deathFloatingWeapon.timer != 0)
        {
            entity->ext.deathFloatingWeapon.timer--;
            break;
        }
        entity->state = DEATH_FLOATING_WEAPON_STATE_MOVE_IN;
        entity->ext.deathFloatingWeapon.timer = 0x60;
        break;
    }
    case DEATH_FLOATING_WEAPON_STATE_MOVE_IN:
    {
        s32 x0, y0;
        s32 tx = parent->posX.whole + 0x200000;
        MOVE_TO(x0, y0, tx, 0x300000, 4);
        entity->ext.deathWeapon.angle -= 0x616;
        if (entity->ext.deathFloatingWeapon.timer != 0)
        {
            entity->ext.deathFloatingWeapon.timer--;
            break;
        }
        entity->hit.flags &= ~HIT_NO_DAMAGE;
        entity->state = DEATH_FLOATING_WEAPON_STATE_ORBIT;
        break;
    }
    case DEATH_FLOATING_WEAPON_STATE_ORBIT:
    {

        s32 off, y0;
        s32 tx, ty;
        if (!(parent->ext.death.flags & DEATH_FLAG_WEAPON_DAMAGED) && (s16)entity->hp <= 0x4AF)
            parent->ext.death.flags |= DEATH_FLAG_WEAPON_DAMAGED;
        off = 0x200000;
        {
            s32 px = gEwramData->playerState.player->posX.whole;
            if (entity->posX.whole < px)
                off = -off;
        }
        tx = parent->posX.whole + off;
        ty = parent->posY.whole - 0x200000;
        MOVE_TO_A(off, y0, tx, ty, 4, ANGLE3);
        entity->ext.deathWeapon.angle += (entity->velX.whole + entity->velY.whole) / 256;
        if (parent->ext.death.flags & DEATH_FLAG_WEAPON_ATTACK)
        {
            entity->state = DEATH_FLOATING_WEAPON_STATE_SPIN;
            entity->ext.deathFloatingWeapon.timer = 0x40;
        }
        break;
    }
    case DEATH_FLOATING_WEAPON_STATE_SPIN:
        entity->ext.deathWeapon.angle += 0x789;
        if (!(entity->timer & 0x1F))
            PlaySong(0x135);
        if (entity->ext.deathFloatingWeapon.timer != 0)
        {
            entity->ext.deathFloatingWeapon.timer--;
            break;
        }
        entity->ext.deathFloatingWeapon.timer = 0x80;
        entity->state = DEATH_FLOATING_WEAPON_STATE_CHASE;
        break;
    case DEATH_FLOATING_WEAPON_STATE_CHASE:
    {
        struct EwramData_EntityData *player = gEwramData->playerState.player;
        s32 tx = player->posX.whole;
        s32 ty = player->posY.whole;
        s32 x0, y0;
        MOVE_TO(x0, y0, tx, ty, 7);
        entity->ext.deathWeapon.angle += 0x789;
        if (!(entity->timer & 0x1F))
            PlaySong(0x135);
        if (entity->ext.deathFloatingWeapon.timer != 0)
        {
            entity->ext.deathFloatingWeapon.timer--;
            break;
        }
        entity->state = DEATH_FLOATING_WEAPON_STATE_ORBIT;
        break;
    }
    case DEATH_FLOATING_WEAPON_STATE_DESTROYED:
    {
        if (entity->timer & 1)
        {
            s16 a = entity->ext.deathWeapon.angle - ANGLE_90;
            if (entity->timer & 2)
                a += 0x8000;
            sx = (entity->timer >> 1) * Cos(a);
            sy = (entity->timer >> 1) * Sin(a);
            Effect_SpawnRandom(entity->posX.whole + sx, entity->posY.whole + sy, 0x40000, 0x40000, entity->spriteLayer);
        }
        if (entity->timer <= 0x2F)
        {
            entity->timer++;
            break;
        }
    }
    case DEATH_FLOATING_WEAPON_STATE_DELETE:
        ObjAffine_Free(entity->affineIndex);
        EntityDelete(entity);
        return;
    }

    if (entity->state >= DEATH_FLOATING_WEAPON_STATE_MOVE_OUT && entity->state <= DEATH_FLOATING_WEAPON_STATE_CHASE)
    {
        if (++entity->subState == 3)
        {
            struct EwramData_EntityData *child;
            entity->subState = 0;
            child = Death_CreateHelper(entity, DeathWeaponTrail_Update);
            if (child != NULL)
            {
                child->ext.deathWeapon.angle = entity->ext.deathWeapon.angle;
                child->posX.whole = entity->posX.whole;
                child->posY.whole = entity->posY.whole;
            }
        }
    }
    ObjAffine_Set(entity->ext.deathWeapon.angle, 0x10000, 0x10000, entity->flipX, 0, entity->affineIndex);
    if (entity->state > DEATH_FLOATING_WEAPON_STATE_CHASE)
        return;
    {
        s32 a = (s16)(entity->ext.deathWeapon.angle - ANGLE_90);
        sx = ((entity->timer & 3) * 16 - 0x20) * Cos(a);
        sy = ((entity->timer & 3) * 16 - 0x20) * Sin(a);
        HitBox_SetBodyRaw(entity, BOX(sx, sy));
    }
    {
        s32 a = (s16)(entity->ext.deathWeapon.angle - ANGLE_90);
        sx = Cos(a) * 24;
        sy = Sin(a) * 24;
        b = entity->ext.deathWeapon.angle;
        sx += (entity->timer & 3) * (Cos(b) << 3);
        sy += (entity->timer & 3) * (Sin(b) << 3);
        HitBox_SetAttackRaw(entity, BOX(sx, sy));
    }
    entity->timer++;
    if (!(entity->enemyFlags & ENEMY_FLAG_DEFEATED))
    {
        Enemy_UpdateHitFlash(entity);
        Hit_CheckWithPlayer(&res, entity);
        return;
    }
    PlaySong(SE_ENEMY_DEATH);
    parent->ext.death.flags |= DEATH_FLAG_WEAPON_DESTROYED;
    entity->state = DEATH_FLOATING_WEAPON_STATE_DESTROYED;
    entity->timer = 0;
}

/* Spinning blade appearing at a random spot in the upper screen and flying at
 * the player, accelerating, until it is hit or its parent finishes. */
void DeathBlade_Update(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *parent = &gEwramData->entityData[(u8)entity->ext.deathHelper.ownerIndex];
    struct HitResult res;
    u16 slot;
    s16 angle;

    switch (entity->state)
    {
    case DEATH_BLADE_STATE_INIT:
        if (!Entity_LoadGraphics(entity, (void *)sDeathGfx, (void *)sDeathPalette, 0, (void *)sDeathSpriteSheet))
        {
            EntityDelete(entity);
            return;
        }
        slot = ObjAffine_Alloc(1);
        if ((s16)slot < 0)
        {
            EntityDelete(entity);
            return;
        }
        entity->attack = parent->attack * 7 / 10;
        entity->hp = 1;
        Hit_Enable(entity, 10, Enemy_OnContactMask1, DeathBlade_OnHit);
        HitBox_SetBodyRaw(entity, HITBOX(-8, -8, 16, 16));
        HitBox_SetAttackRaw(entity, HITBOX(-8, -8, 16, 16));
        entity->hit.flags |= HIT_NO_ATTACK;
        entity->affineIndex = slot;
        entity->affine = 1;
        entity->spriteLayer = 0x11;
        Anim_StartIndexed(entity, 0x10, 2, 0);
    {
        struct EwramData_EntityData *player;
        s32 y;
        entity->posX.part16.integer = (RandomNumberGenerator() % 0x80) + 0x40;
        y = (RandomNumberGenerator() % 0x80) + 0x10;
        entity->posY.part16.integer = y;
        player = gEwramData->playerState.player;
        {
            s16 dx = Entity_GetPixelX(player) - entity->posX.part16.integer;
            entity->ext.deathBlade.heading = ArcTan2(dx, Entity_GetPixelY(player) - y - 0x10);
        }
    }
        entity->flipX = RandomNumberGenerator() & 1;
        entity->state = DEATH_BLADE_STATE_APPEAR;
    case DEATH_BLADE_STATE_APPEAR:
        if (entity->animFlags & ANIM_FLAG_FINISHED)
        {
            entity->state = DEATH_BLADE_STATE_FLY;
            entity->hit.flags &= ~HIT_NO_ATTACK;
        }
        Hit_CheckWithPlayer(&res, entity);
        if ((s16)entity->hp != 0)
            break;
        entity->state = DEATH_BLADE_STATE_BREAK;
        break;
    case DEATH_BLADE_STATE_FLY:
        if (entity->ext.deathBlade.speed <= 0x17FFF)
            entity->ext.deathBlade.speed += 0x800;
        {
            s32 s = Cos(entity->ext.deathBlade.heading);
            s32 r = entity->ext.deathBlade.speed;
            entity->velX.whole = (s >> 8) * (r >> 8);
        }
        {
            s32 s = Sin(entity->ext.deathBlade.heading);
            s32 r = entity->ext.deathBlade.speed;
            entity->velY.whole = (s >> 8) * (r >> 8);
        }
        EntityAccelerateAndMove(entity, 0x80000);
        Hit_CheckWithPlayer(&res, entity);
        if ((s16)entity->hp == 0)
            entity->state = DEATH_BLADE_STATE_BREAK;
        if (parent->ext.death.flags & DEATH_FLAG_WEAPON_DESTROYED)
            entity->state = DEATH_BLADE_STATE_BREAK;
        break;
    case DEATH_BLADE_STATE_BREAK:
        Effect_SpawnAt(entity->posX.whole, entity->posY.whole, entity->spriteLayer);
    case DEATH_BLADE_STATE_DELETE:
        ObjAffine_Free(entity->affineIndex);
        EntityDelete(entity);
        return;
    }
    if (EntityIsOutsideScreen(entity, 3))
        entity->state = DEATH_BLADE_STATE_DELETE;
    entity->ext.deathBlade.spin += 0x7A0;
    angle = entity->ext.deathBlade.spin;
    if (entity->flipX)
        angle = -angle;
    ObjAffine_Set((s16)angle, 0x10000, 0x10000, entity->flipX, 0, entity->affineIndex);
    Anim_Update(entity);
}

/* Pillar rising under the player (x of the player, y 0x90): grows, then
 * shrinks along a sine while throwing debris; hits during frames 15..17. */
void DeathPillar_Update(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *parent = &gEwramData->entityData[(u8)entity->ext.deathHelper.ownerIndex];
    struct HitResult res;
    u16 slot;

    switch (entity->state)
    {
    case DEATH_PILLAR_STATE_INIT:
        if (!Entity_LoadGraphics(entity, (void *)sDeathGfx, (void *)sDeathPalette, 2, (void *)sDeathSpriteSheet))
        {
            EntityDelete(entity);
            return;
        }
        slot = ObjAffine_Alloc(1);
        if ((s16)slot < 0)
        {
            EntityDelete(entity);
            return;
        }
        entity->posX.whole = gEwramData->playerState.player->posX.whole;
        entity->posY.part16.integer = 0x90;
        entity->attack = parent->attack + (parent->attack >> 2);
        entity->hp = 1;
        entity->affineIndex = slot;
        entity->affine = 1;
        entity->spriteLayer = 0x11;
        Anim_StartIndexed(entity, 0xD, 2, 0);
        Anim_Update(entity);
        entity->ext.deathPillar.scaleX = 0x1000;
        Hit_Enable(entity, 8, DeathPillar_DamagePlayerOnContact, 0);
        HitBox_SetAttackRaw(entity, HITBOX(-4, -128, 8, 128));
        entity->hit.flags |= HIT_NO_DAMAGE;
        PlaySong(0x11F);
        entity->state = DEATH_PILLAR_STATE_GROW;
    case DEATH_PILLAR_STATE_GROW:
        ObjAffine_Set(0, entity->ext.deathPillar.scaleX, entity->ext.deathPillar.scaleY, entity->flipX, 0, entity->affineIndex);
        if (entity->ext.deathPillar.scaleY <= 0xFFFF)
        {
            entity->ext.deathPillar.scaleY += 0x1000;
            break;
        }
        entity->timer = 0x20;
        entity->state = DEATH_PILLAR_STATE_HOLD;
        break;
    case DEATH_PILLAR_STATE_HOLD:
        entity->ext.deathPillar.scaleX = Sin(entity->timer << 10);
        ObjAffine_Set(0, entity->ext.deathPillar.scaleX, 0x10000, entity->flipX, 0, entity->affineIndex);
        if (!(entity->timer & 7))
        {
            s32 x = entity->posX.whole + RandomSigned(0x100000);
            s32 vx = -0x800 - (RandomNumberGenerator() & 0xFFF);
            struct EwramData_EntityData *debris = Effect_CreateFromTable(x, entity->posY.whole - 0x40000, 0, vx, 4, 6);
            if (debris != NULL)
                debris->velY.whole = -0x2000 - ((RandomNumberGenerator() & 0x1FF) << 8);
        }
        if (entity->timer == 0)
            goto destroy;
        if (entity->timer >= 0xF && entity->timer <= 0x11)
            Hit_CheckWithPlayer(&res, entity);
        entity->timer--;
        break;
    case DEATH_PILLAR_STATE_DELETE:
    destroy:
        ObjAffine_Free(entity->affineIndex);
        EntityDelete(entity);
        return;
    }
    if (EntityIsOutsideScreen(entity, 3))
        entity->state = DEATH_PILLAR_STATE_DELETE;
}

static inline s32 FixedToInt(s32 v)
{
    return (v < 0) ? -(-v >> 16) : (v >> 16);
}

/**
 * @brief Grow and rotate an affine reward effect at room point (256,128). After
 * the countdown spawn the enemy-definition soul pickup and call
 * BossRecoveryPickup_Spawn, then shrink and release the affine slot; emit
 * debris.
 */
void DeathRewardEffect_Update(struct EwramData_EntityData *entity)
{
    struct EwramData *ewUnused = gEwramData; /* address loaded before the switch */
    u16 slot;

    switch (entity->state)
    {
    case DEATH_REWARD_STATE_INIT:
        SharedObjPalette_Release((void *)sDeathPalette, 2);
        if (!Entity_LoadGraphics(entity, (void *)sDeathGfx, (void *)sDeathPalette, 3, (void *)sDeathSpriteSheet))
        {
            EntityDelete(entity);
            return;
        }
        slot = ObjAffine_Alloc(1);
        if ((s16)slot < 0)
            goto delete;
    {
        struct BgLayerState *camera = &gEwramData->bgInfo[1];
        entity->posX.part16.integer = 0x100 - camera->xPos.part16.integer;
        entity->posY.part16.integer = 0x80 - camera->yPos.part16.integer;
    }
        entity->affineIndex = slot;
        entity->affine = 1;
        entity->spriteLayer = 0x14;
        Anim_StartIndexed(entity, 0xF, 2, 0);
        Anim_Update(entity);
        PlaySong(0x120);
        entity->state = DEATH_REWARD_STATE_GROW;
    case DEATH_REWARD_STATE_GROW:
        if (entity->ext.deathReward.scale <= 0xFFFF)
        {
            entity->ext.deathReward.scale += 0x400;
            break;
        }
        entity->timer = 0x60;
        entity->state = DEATH_REWARD_STATE_HOLD;
    case DEATH_REWARD_STATE_HOLD:
        if (entity->timer != 0)
        {
            entity->timer--;
            break;
        }
        SoulPickup_SpawnFromEnemyDefinition((s16)entity->posX.part16.integer, (s16)entity->posY.part16.integer, ENEMY_ID_DEATH, 1);
        BossRecoveryPickup_SpawnWide((s16)entity->posX.part16.integer, 0x20, 1, 0x60, 1);
        entity->state = DEATH_REWARD_STATE_SHRINK;
        break;
    case DEATH_REWARD_STATE_SHRINK:
        if (entity->ext.deathReward.scale > 0)
        {
            entity->ext.deathReward.scale -= 0x400;
            break;
        }
        ObjAffine_Free(entity->affineIndex);
    delete:
        EntityDelete(entity);
        return;
    }
    if (++entity->ext.deathReward.counter & 1)
    {
        u16 angle = RandomNumberGenerator();
        s32 s, dx, dy;
        struct EwramData_EntityData *debris;
        s = Cos((s16)angle);
        dx = FixedToInt(entity->ext.deathReward.scale << 5) * s;
        s = Sin((s16)angle);
        if ((entity->ext.deathReward.scale << 5) < 0)
            dy = -(-(entity->ext.deathReward.scale << 5) >> 16) * s;
        else
            dy = ((entity->ext.deathReward.scale << 5) >> 16) * s;
        debris = Effect_SpawnShared(entity->posX.whole + dx, entity->posY.whole + dy, 0x10, 6);
        if (debris != NULL)
        {
            s32 r = RandomNumberGenerator();
            s32 one = 1;
            debris->flipX = r & one;
            debris->flipY = RandomNumberGenerator() & one;
            debris->accelX.whole = -dx / 256;
            debris->accelY.whole = -dy / 256;
        }
    }
    entity->ext.deathReward.rotation += 0x1A0;
    ObjAffine_Set(entity->ext.deathReward.rotation, entity->ext.deathReward.scale, entity->ext.deathReward.scale,
                 entity->flipX, 0, entity->affineIndex);
}

/*
 * Death debris (spawned when Death is defeated): it spirals into the room
 * point (0x100, 0x80) while shrinking: sprite rotation and orbit angle (both
 * advanced by the growing spin speed), orbit radius and its change per frame,
 * affine scale and its change per frame. Token-identical expansion.
 */
#define DEBRIS_RADIUS_STEP(e) ENTITY_WORD_510(e)

/**
 * @brief Animate a delayed affine debris part spiraling inward toward room
 * point (256,128) as scale and radius decrease. Release its slot and
 * remove when the radius reaches zero. This entity has no hit callback.
 */
void DeathDebris_Update(struct EwramData_EntityData *entity)
{
    u16 slot;

    switch (entity->state)
    {
    case DEATH_DEBRIS_STATE_INIT:
        if (!Entity_LoadGraphics(entity, (void *)sDeathGfx, (void *)sDeathPalette, 0, (void *)sDeathSpriteSheet))
        {
            EntityDelete(entity);
            return;
        }
        slot = ObjAffine_Alloc(1);
        if ((s16)slot < 0)
        {
            EntityDelete(entity);
            return;
        }
        entity->affineIndex = slot;
        entity->affine = 1;
        entity->spriteLayer = 0x13;
        Anim_StartIndexed(entity, entity->subState + 0x14, 2, 0);
        Anim_Update(entity);
        entity->ext.deathDebris.orbitAngle = ArcTan2(entity->posX.part16.integer - 0x100, entity->posY.part16.integer - 0x80);
    {
        struct BgLayerState *camera = &gEwramData->bgInfo[1];
        entity->posX.whole -= camera->xPos.whole;
        entity->posY.whole -= camera->yPos.whole;
    }
        entity->ext.deathDebris.radius = Entity_GetRoomPointDistance(entity, 0x1000000, 0x800000);
        entity->ext.deathDebris.scale = 0x10000;
        entity->ext.deathDebris.scaleStep = -0x155;
        DEBRIS_RADIUS_STEP(entity) = -(entity->ext.deathDebris.radius / 0xC0);
        entity->state = DEATH_DEBRIS_STATE_DELAY;
    case DEATH_DEBRIS_STATE_DELAY:
        if (entity->timer != 0)
        {
            entity->timer--;
            break;
        }
        entity->state = DEATH_DEBRIS_STATE_SPIRAL;
    case DEATH_DEBRIS_STATE_SPIRAL:
        if (entity->ext.deathDebris.spin <= 0x5FF)
            entity->ext.deathDebris.spin += 0x10;
        entity->ext.deathDebris.rotation += entity->ext.deathDebris.spin;
        entity->ext.deathDebris.orbitAngle += entity->ext.deathDebris.spin;
        entity->ext.deathDebris.scale += entity->ext.deathDebris.scaleStep;
        if (entity->ext.deathDebris.scale < 0)
            entity->ext.deathDebris.scale = 0;
        if (entity->ext.deathDebris.radius > 0)
        {
            entity->ext.deathDebris.radius += DEBRIS_RADIUS_STEP(entity);
            break;
        }
    case DEATH_DEBRIS_STATE_DELETE:
        ObjAffine_Free(entity->affineIndex);
        EntityDelete(entity);
        return;
    }
    {
        s32 s = Cos(entity->ext.deathDebris.orbitAngle);
        s32 r = entity->ext.deathDebris.radius;
        entity->velX.whole = (s >> 8) * (r >> 8);
    }
    {
        s32 s = Sin(entity->ext.deathDebris.orbitAngle);
        s32 r = entity->ext.deathDebris.radius;
        entity->velY.whole = (s >> 8) * (r >> 8);
    }
    {
        struct BgLayerState *camera;
        u16 *velXInt = &entity->velX.part16.integer;
        camera = &gEwramData->bgInfo[1];
        entity->posX.part16.integer = *velXInt - (u16)(camera->xPos.part16.integer - 0x100);
        entity->posY.part16.integer = entity->velY.part16.integer - (s16)(camera->yPos.part16.integer - 0x80);
    }
    ObjAffine_Set(entity->ext.deathDebris.rotation, entity->ext.deathDebris.scale, entity->ext.deathDebris.scale,
                 entity->flipX, 0, entity->affineIndex);
}

/* Move towards (tx, ty) (16.16) at a speed proportional to the distance;
 * velX/velY get the step taken. Returns the speed. */
static inline s32 MoveToward(struct EwramData_EntityData *entity, s32 tx, s32 ty)
{
    s32 x = entity->posX.whole;
    s32 y = entity->posY.whole;
    u32 dist = Sqrt(((x - tx) >> 16) * ((x - tx) >> 16) + ((y - ty) >> 16) * ((y - ty) >> 16)) << 16;
    u16 angle = ArcTan2(((tx < 0) ? -(-tx >> 16) : (tx >> 16)) - (s16)entity->posX.part16.integer,
                        ((ty < 0) ? -(-ty >> 16) : (ty >> 16)) - entity->posY.part16.integer);
    dist >>= 4;
    Entity_AccelerateAlongAngle(entity, angle, dist, 0, 0, 0);
    entity->velX.whole = entity->posX.whole - x;
    entity->velY.whole = entity->posY.whole - y;
    return dist;
}

/**
 * @brief Intro state (0): gate menus and supply player input, wait for
 * the room-position threshold, signal introductory children, then move
 * above the player and enter the first phase.
 */
void Death_UpdateIntro(struct EwramData_EntityData *entity)
{
    struct EwramData *ew;
    switch (entity->subState)
    {
    case DEATH_INTRO_WAIT_EVENT:
        if (gEwramData->gameState.stateFlags & STATE_EVENT_RUNNING)
            break;
        entity->subState = DEATH_INTRO_WAIT_PLAYER;
    case DEATH_INTRO_WAIT_PLAYER:
        gEwramData->gameState.stateFlags |= STATE_EVENT_RUNNING;
        Game_SetMenusEnabled(0);
        if ((s16)(ew = gEwramData)->playerState.player->posX.part16.integer + (s16)((&ew->bgInfo[1]))->xPos.part16.integer > 0xC0)
            break;
        entity->ext.death.flags |= DEATH_FLAG_INTRO_DONE;
        entity->ext.deathFloatingWeapon.timer = 0x60;
        entity->subState = DEATH_INTRO_DELAY;
        break;
    case DEATH_INTRO_DELAY:
        if (entity->ext.deathFloatingWeapon.timer != 0)
        {
            entity->ext.deathFloatingWeapon.timer--;
            break;
        }
        entity->ext.deathFloatingWeapon.timer = 0x30;
        entity->subState = DEATH_INTRO_DESCEND;
        Afterimage_Create(entity, 0, 0x10, 0x31);
        Afterimage_Create(entity, 0, 8, 0x30);
        PlaySong(0x121);
        Music_SetCurrent(MUS_CONFRONTATION);
        gEwramData->gameState.stateFlags &= ~STATE_EVENT_RUNNING;
        Game_SetMenusEnabled(1);
        break;
    case DEATH_INTRO_DESCEND:
    {
        MoveToward(entity, entity->posX.whole, gEwramData->playerState.player->posY.whole - 0x280000);
        if (entity->ext.deathFloatingWeapon.timer != 0)
        {
            entity->ext.deathFloatingWeapon.timer--;
            break;
        }
        entity->state = DEATH_STATE_FIRST_PHASE;
        entity->stage = 0;
        entity->subState = 0;
        break;
    }
    }
    if (entity->subState == DEATH_INTRO_WAIT_PLAYER || entity->subState == DEATH_INTRO_DELAY)
    {
        s32 input = 0;
        if ((s16)(ew = gEwramData)->playerState.player->posX.part16.integer + (s16)((&ew->bgInfo[1]))->xPos.part16.integer > 0x7F)
            input = 0x20;
        SetPlayerInput(2, input);
    }
}

/* The second player read goes through the inline Player() (base kept, offset
 * constant reloaded as in the target); case 3 uses its own block variable for
 * the radius. */

static inline struct EwramData_EntityData *Player(void) { return gEwramData->playerState.player; }

/**
 * @brief First combat phase (1): hover near the player, command the
 * floating weapon, summon blades and optionally pillars. Enter the
 * weapon transition when flag 1 reports the floating weapon defeated.
 */
void Death_UpdateFirstPhase(struct EwramData_EntityData *e)
{
    s32 r, x, vx, vy;

    switch (e->subState)
    {
    case DEATH_FIRST_PHASE_START:
        e->subState = DEATH_FIRST_PHASE_HOVER;
    case DEATH_FIRST_PHASE_HOVER:
        vy = gEwramData->playerState.player->posY.whole - 0x300000;
        if (vy <= 0x3FFFFF)
            vy = 0x400000;
        e->posY.whole += Sin(e->timer << 7);
        {
            s32 px = Player()->posX.whole;
            r = 0x400;
            if (px < e->posX.whole - 0x400000)
                e->accelX.whole = -0x400;
            else if (px > e->posX.whole + 0x400000)
                e->accelX.whole = r;
            else
            {
                e->accelX.whole = 0;
                EntityDampVelocityX(e, 0x28);
            }
            if (vy < e->posY.whole - 0x100000)
                e->accelY.whole = -0x400;
            else if (vy > e->posY.whole + 0x100000)
                e->accelY.whole = r;
            else
            {
                e->accelY.whole = 0;
                EntityDampVelocityY(e, 0x28);
            }
        }
        EntityAccelerateAndMove(e, 0x10000);
        if ((++e->ext.deathFloatingWeapon.timer & 0xFF) != 0)
            break;
        if ((e->ext.death.flags & DEATH_FLAG_WEAPON_DAMAGED) && (RandomNumberGenerator() & 7))
        {
            e->subState = DEATH_FIRST_PHASE_BLADE_START;
            Anim_StartIndexed(e, 3, 2, 0);
            break;
        }
        e->subState = DEATH_FIRST_PHASE_WEAPON_COMMAND;
        e->stage = 0;
        Anim_StartIndexed(e, sDeathFirstPhaseAnims[0], 2, 0);
        e->ext.death.flags |= DEATH_FLAG_WEAPON_ATTACK;
        break;
    case DEATH_FIRST_PHASE_BLADE_START:
        e->accelX.whole = 0;
        e->accelY.whole = 0;
        EntityDampVelocityX(e, 0x28);
        EntityDampVelocityY(e, 0x28);
        EntityAccelerateAndMove(e, 0x10000);
        if (!(e->animFlags & ANIM_FLAG_FINISHED))
            break;
        e->ext.deathFloatingWeapon.timer = 0x40;
        PlaySong(0x111);
        e->subState = DEATH_FIRST_PHASE_BLADE_SUMMON;
        Anim_StartIndexed(e, 4, 2, 1);
        break;
    case DEATH_FIRST_PHASE_BLADE_SUMMON:
    {
        s16 angle = RandomNumberGenerator();
        s16 rr = (RandomNumberGenerator() & 0xF) + 0x20;
        vx = rr * Cos(angle);
        vy = rr * Sin(angle);
        x = (((s16)e->posX.part16.integer - 0xC) << 16) + vx;
        { s32 y = (((s16)e->posY.part16.integer - 0x30) << 16) + vy;
        Effect_CreateFromTable(x, y, -vx / 0xC0, -vy / 0xC0, 4, 6); }
        if (e->ext.deathFloatingWeapon.timer == 0)
        {
            e->subState = DEATH_FIRST_PHASE_BLADE_END;
            Anim_StartIndexed(e, 5, 2, 0);
            break;
        }
        e->ext.deathFloatingWeapon.timer--;
        break;
    }
    case DEATH_FIRST_PHASE_BLADE_END:
        if (!(e->animFlags & ANIM_FLAG_FINISHED))
            break;
        Anim_StartIndexed(e, 0x12, 2, 1);
        e->ext.deathFloatingWeapon.timer = 0x40;
        e->subState = DEATH_FIRST_PHASE_PILLARS;
        break;
    case DEATH_FIRST_PHASE_PILLARS:
        if (!(e->ext.deathFloatingWeapon.timer & 0xF))
            Death_CreateHelper(e, DeathPillar_Update);
        if (e->ext.deathFloatingWeapon.timer != 0)
        {
            e->ext.deathFloatingWeapon.timer--;
            break;
        }
        e->subState = DEATH_FIRST_PHASE_RECOVER;
        Anim_StartIndexed(e, 0x13, 2, 0);
        break;
    case DEATH_FIRST_PHASE_RECOVER:
        if (!(e->animFlags & ANIM_FLAG_FINISHED))
            break;
        e->subState = DEATH_FIRST_PHASE_HOVER;
        Anim_StartIndexed(e, 1, 2, 1);
        break;
    case DEATH_FIRST_PHASE_WEAPON_COMMAND:
        e->accelX.whole = 0;
        e->accelY.whole = 0;
        EntityDampVelocityX(e, 0x28);
        EntityDampVelocityY(e, 0x28);
        EntityAccelerateAndMove(e, 0x10000);
        if (!(e->animFlags & ANIM_FLAG_FINISHED))
            break;
        e->stage++;
        if (sDeathFirstPhaseAnims[e->stage] == 0xFF)
        {
            e->subState = DEATH_FIRST_PHASE_HOVER;
            Anim_StartIndexed(e, 1, 2, 1);
            break;
        }
        Anim_StartIndexed(e, sDeathFirstPhaseAnims[e->stage], 2, 0);
        e->ext.death.flags &= ~DEATH_FLAG_WEAPON_ATTACK;
        break;
    }
    {
        s32 t = e->timer + 1;
        e->timer = t;
        if (!(t & (gEwramData->gameState.difficultyMode == 0 ? 0x7F : 0x3F)))
            Death_CreateHelper(e, DeathBlade_Update);
    }
    if (e->ext.death.flags & DEATH_FLAG_WEAPON_DESTROYED)
    {
        e->state = DEATH_STATE_WEAPON_TRANSITION;
        e->stage = 0;
        e->subState = 0;
    }
}

/* Death_UpdateWeaponTransition: scythe boss phase - glide to the screen centre, then play the swing animation and spawn two scythes. */

/**
 * @brief Transition state (2): move toward the center position, animate and
 * create the primary and mirrored weapon instances at animation step 0x30.
 * Enter hover state DEATH_STATE_HOVER when the animation finishes.
 */
void Death_UpdateWeaponTransition(struct EwramData_EntityData *entity)
{
    s32 targetX;
    s32 oldX, oldY;
    u32 dist;
    u16 angle;
    s32 ax;
    s32 ay;
    struct BgLayerState *bg;
    struct EwramData_EntityData *a, *b;

    switch (entity->subState)
    {
        case DEATH_WEAPON_TRANSITION_START:
            entity->timer = 0x40;
            entity->subState = DEATH_WEAPON_TRANSITION_MOVE;
        case DEATH_WEAPON_TRANSITION_MOVE:
            bg = &gEwramData->bgInfo[1];
            targetX = (0xA0 - (s16)bg->xPos.part16.integer) << 16;
            oldX = entity->posX.whole;
            oldY = entity->posY.whole;
            dist = Sqrt(((oldX - targetX) >> 16) * ((oldX - targetX) >> 16)
                        + ((oldY - 0x600000) >> 16) * ((oldY - 0x600000) >> 16)) << 16;
            ax = (s16)(Q16_TO_INT(targetX) - (s16)entity->posX.part16.integer);
            ay = 0x60 - (s16)entity->posY.part16.integer;
            ay <<= 16;
            ay >>= 16;
            angle = ArcTan2Wide(ax, ay);
            dist >>= 6;
            Entity_AccelerateAlongAngle(entity, angle, dist, 0, 0, 0);
            entity->velX.whole = entity->posX.whole - oldX;
            entity->velY.whole = entity->posY.whole - oldY;
            if (entity->timer != 0)
            {
                entity->timer--;
                break;
            }
            entity->objMode = 0;
            Anim_StartIndexed(entity, 6, 2, 0);
            PlaySong(0x121);
            entity->subState = DEATH_WEAPON_TRANSITION_ANIMATE;
            break;
        case DEATH_WEAPON_TRANSITION_ANIMATE:
            if (entity->animStep == 37 && entity->animTimer == 0)
                PlaySong(0x124);
            if (entity->animStep == 43 && entity->animTimer == 0)
                PlaySong(0x124);
            if (entity->animStep == 48 && entity->animTimer == 0)
            {
                PlaySong(0x124);
                a = Death_CreateHelper(entity, DeathWeapon_Update);
                b = Death_CreateHelper(entity, DeathWeapon_Update);
                b->ext.deathWeapon.primaryIndex = ENTITY_INDEX(a);
                b->ext.deathWeapon.mirror = 1;
            }
            if (entity->animFlags & ANIM_FLAG_FINISHED)
            {
                Anim_StartIndexed(entity, 7, 2, 1);
                entity->state = DEATH_STATE_HOVER;
                entity->stage = 0;
                entity->subState = 0;
                entity->hit.flags &= ~HIT_NO_DAMAGE;
            }
            break;
    }
}

/* Death second-phase hover and attack selection. State numbers are
 * observed dispatcher values. */

#define PLAYER (gEwramData->playerState.player)

/* Keep these inline boundaries: they separate the address and random-mask
 * lifetimes. */
static inline s32 PlayerX(void)
{
    return PLAYER->posX.whole;
}

static inline u8 RandomChoice(void)
{
    return RandomNumberGenerator() & 0x3F;
}

/**
 * @brief Hover state (3): track player X and oscillating height, then choose
 * dash (4), throw (5) or wall attack (6).
 */
void Death_UpdateHover(struct EwramData_EntityData *entity)
{
    s32 ty, s, acc, q;
    u32 r;

    switch (entity->subState)
    {
        case DEATH_HOVER_START:
            entity->timer = 0;
            entity->subState = DEATH_HOVER_TRACK;
            /* Fall through. */
        case DEATH_HOVER_TRACK:
            ty = PLAYER->posY.whole;
            s = Sin(entity->timer << 8);
            if (ty < 0)
                ty += 7;
            q = ty >> 3;
            s = (s << 4) + 0x500000;
            ty = q + s;
            if (ty <= 0x3FFFFF)
                ty = 0x400000;
            entity->timer++;
            {
                s32 px = PlayerX();
                acc = 0x400;
                {
                    s32 x = entity->posX.whole;
                    if (px < x - 0x400000)
                        entity->accelX.whole = -0x400;
                    else if (px > x + 0x400000)
                        entity->accelX.whole = acc;
                    else
                    {
                        entity->accelX.whole = 0;
                        EntityDampVelocityX(entity, 0x28);
                    }
                }
            }
            {
                s32 y = entity->posY.whole;
                if (ty < y - 0x100000)
                    entity->accelY.whole = -0x400;
                else if (ty > y + 0x100000)
                    entity->accelY.whole = acc;
                else
                {
                    entity->accelY.whole = 0;
                    EntityDampVelocityY(entity, 0x28);
                }
            }
            EntityAccelerateAndMove(entity, 0x14000);
            /* Reuse the target temporary for the zero passed into states 4/6;
             * separate zero locals change allocation and tail sharing. */
            do { ty = entity->timer & 0x1F; } while (0); /* FAKEMATCH: do/while(0) only raises the register-allocation weight */
            if (ty == 0 && (RandomNumberGenerator() & 0x3F) <= 0x2F)
            {
                r = RandomChoice();
                entity->ext.death.unusedChoice = r;
                if (r <= 0x14)
                {
                    entity->state = DEATH_STATE_DASH_ATTACK;
                    entity->stage = ty;
                    entity->subState = ty;
                    break;
                }
                else if (r <= 0x29 && (s16)entity->posY.part16.integer > 0x60)
                {
                    entity->state = DEATH_STATE_WALL_ATTACK;
                    entity->stage = ty;
                    entity->subState = ty;
                    break;
                }
                else
                {
                    entity->state = DEATH_STATE_THROW_ATTACK;
                    entity->stage = 0;
                    entity->subState = 0;
                    break;
                }
            }
            break;
        /* Retain this empty case for the original switch decision tree. */
        case DEATH_HOVER_UNUSED:
            break;
    }
}

/* The first player read goes through the inline Player() (offset constant
 * reloaded as in the target). */

/* Move towards (tx, ty) (16.16) at a speed proportional to the distance;
 * velX/velY get the step taken. Returns the speed. */
static inline s32 MoveToward2(struct EwramData_EntityData *entity, s32 tx, s32 ty)
{
    s32 x = entity->posX.whole;
    s32 y = entity->posY.whole;
    u32 dist = Sqrt(((x - tx) >> 16) * ((x - tx) >> 16) + ((y - ty) >> 16) * ((y - ty) >> 16)) << 16;
    u16 angle = ArcTan2(((tx < 0) ? -(-tx >> 16) : (tx >> 16)) - (s16)entity->posX.part16.integer,
                        ((ty < 0) ? -(-ty >> 16) : (ty >> 16)) - entity->posY.part16.integer);
    u32 speed = dist >> 4;
    Entity_AccelerateAlongAngle(entity, angle, speed, 0, 0, 0);
    entity->velX.whole = entity->posX.whole - x;
    entity->velY.whole = entity->posY.whole - y;
    return speed;
}

/**
 * @brief Dash attack state (4): approach a stored point beside the player,
 * dash with afterimages and update the weapon pose through animation
 * steps; return to hover when the recovery animation finishes.
 */
void Death_UpdateDashAttack(struct EwramData_EntityData *entity)
{
    switch (entity->subState)
    {
    case DEATH_DASH_START:
    {
        s32 offset;
        {
            struct EwramData_EntityData *player = Player();
            s32 px = player->posX.whole;
            entity->flipX = (entity->posX.whole < px) ? 1 : 0;
        }
        entity->ext.death.dashStep = 2;
        Anim_StartIndexed(entity, 9, 2, 1);
        offset = 0x78;
        {
            struct EwramData *ewram = gEwramData;
            struct EwramData_EntityData **player = &ewram->playerState.player;
            struct BgLayerState *camera;
            {
                s32 px = (*player)->posX.whole;
                if (entity->posX.whole < px)
                    offset = -offset;
            }
            {
                s32 px = (s16)(*player)->posX.part16.integer;
                camera = &ewram->bgInfo[1];
                entity->ext.death.targetX = px + camera->xPos.part16.integer + offset;
            }
            {
                s32 py = (s16)(*player)->posY.part16.integer;
                entity->ext.death.targetY = py + camera->yPos.part16.integer;
            }
        }
        entity->subState = DEATH_DASH_APPROACH;
    }
    case DEATH_DASH_APPROACH:
    {
        struct BgLayerState *camera;
        if (MoveToward2(entity, (entity->ext.death.targetX - (s16)(camera = &gEwramData->bgInfo[1])->xPos.part16.integer) << 16,
                       (entity->ext.death.targetY - (s16)camera->yPos.part16.integer) << 16) > 0x3FFF)
            break;
        Anim_StartIndexed(entity, 0xA, 2, 1);
        entity->subState = DEATH_DASH_WIND_UP;
        {
            entity->velX.whole = -Q16(5);
            entity->accelX.whole = 0xF00;
            if (entity->flipX)
            {
                entity->velX.whole = -entity->velX.whole;
                entity->accelX.whole = -entity->accelX.whole;
            }
        }
        entity->velY.whole = 0;
        entity->accelY.whole = 0;
        entity->timer = 0x10;
        entity->ext.death.dashStep = 3;
        Afterimage_Create(entity, 0, 0x10, 0x31);
        Afterimage_Create(entity, 0, 8, 0x30);
        PlaySong(SE_DASH);
        break;
    }
    case DEATH_DASH_WIND_UP:
        EntityAccelerateAndMove(entity, 0x50000);
        if (entity->timer != 0)
        {
            entity->timer--;
            break;
        }
        Anim_StartIndexed(entity, 0xB, 2, 0);
        entity->subState = DEATH_DASH_DASH;
        break;
    case DEATH_DASH_DASH:
        EntityAccelerateAndMove(entity, 0x50000);
        switch (entity->animStep)
        {
        case 1:
        case 5:
            entity->ext.death.dashStep = 1;
            break;
        case 3:
            if (entity->animTimer == 0)
                PlaySong(0x86);
            entity->ext.death.dashStep = 4;
            break;
        case 6:
            if (entity->animTimer == 0)
                PlaySong(SE_SWING);
            entity->ext.death.dashStep = 5;
            break;
        }
        if (entity->animFlags & ANIM_FLAG_FINISHED)
        {
            entity->flipX = 0;
            entity->ext.death.dashStep = 0;
            Anim_StartIndexed(entity, 7, 2, 1);
            entity->state = DEATH_STATE_HOVER;
            entity->stage = 0;
            entity->subState = 0;
        }
        break;
    }
}

/* Death_UpdateThrowAttack. */
/* Move towards (tx, ty) (16.16) at a speed proportional to the distance;
 * velX/velY get the step taken. Returns the speed. */
static inline s32 MoveToward3(struct EwramData_EntityData *entity, s32 tx, s32 ty)
{
    s32 x = entity->posX.whole;
    s32 y = entity->posY.whole;
    u32 dist = Sqrt(((x - tx) >> 16) * ((x - tx) >> 16) + ((y - ty) >> 16) * ((y - ty) >> 16)) << 16;
    u16 angle = ArcTan2(((tx < 0) ? -(-tx >> 16) : (tx >> 16)) - (s16)entity->posX.part16.integer,
                        ((ty < 0) ? -(-ty >> 16) : (ty >> 16)) - entity->posY.part16.integer);
    u32 speed = dist >> 4;
    Entity_AccelerateAlongAngle(entity, angle, speed, 0, 0, 0);
    entity->velX.whole = entity->posX.whole - x;
    entity->velY.whole = entity->posY.whole - y;
    return speed;
}

/**
 * @brief Throw attack state (5): move beside the player, signal weapon
 * throw and return with owner flags, then restore hover state once the
 * weapon clears the return flag and the recovery animation finishes.
 */
void Death_UpdateThrowAttack(struct EwramData_EntityData *entity)
{
    s32 tx, ty;
    switch (entity->subState)
    {
    case DEATH_THROW_START:
    {
        struct EwramData *ewram = gEwramData;
        struct EwramData_EntityData **player = &ewram->playerState.player;
        struct BgLayerState *camera;
        {
            s32 px = (*player)->posX.whole;
            u8 right = 0;
            if (entity->posX.whole < px)
                right = 1;
            entity->flipX = right;
        }
        tx = -0x50;
        { s32 px = (*player)->posX.whole; if (entity->posX.whole < px) tx = 0x50; }
        {
            s32 px = (s16)(*player)->posX.part16.integer;
            camera = &ewram->bgInfo[1];
            entity->ext.death.targetX = px + camera->xPos.part16.integer - tx;
        }
        entity->ext.death.targetY = camera->yPos.part16.integer + 0x78;
        entity->subState = DEATH_THROW_APPROACH;
        break;
    }
    case DEATH_THROW_APPROACH:
    {
        struct BgLayerState *camera;
        tx = (entity->ext.death.targetX - (s16)(camera = &gEwramData->bgInfo[1])->xPos.part16.integer) << 16;
        ty = (entity->ext.death.targetY - (s16)camera->yPos.part16.integer) << 16;
        if (MoveToward3(entity, tx, ty) <= 0x3FFF)
        {
            Anim_StartIndexed(entity, 0x19, 2, 0);
            entity->ext.death.flags |= DEATH_FLAG_WEAPON_THROWN;
            entity->subState = DEATH_THROW_THROW;
        }
        break;
    }
    case DEATH_THROW_THROW:
        if (entity->animFlags & ANIM_FLAG_FINISHED)
        {
            Anim_StartIndexed(entity, 0x1A, 2, 0);
            entity->ext.death.flags |= DEATH_FLAG_WEAPON_ATTACK | DEATH_FLAG_HIDE_OVERLAY;
            entity->subState = DEATH_THROW_WAIT_RETURN;
        }
        break;
    case DEATH_THROW_WAIT_RETURN:
        if (!(entity->ext.death.flags & DEATH_FLAG_WEAPON_ATTACK))
        {
            entity->ext.death.flags &= ~DEATH_FLAG_HIDE_OVERLAY;
            entity->flipX = 0;
            Anim_StartIndexed(entity, 0x19, 2, 0);
            entity->subState = DEATH_THROW_RECOVER;
        }
        break;
    case DEATH_THROW_RECOVER:
        if (entity->animFlags & ANIM_FLAG_FINISHED)
        {
            Anim_StartIndexed(entity, 7, 2, 1);
            entity->state = DEATH_STATE_HOVER;
            entity->stage = 0;
            entity->subState = 0;
        }
        break;
    }
}

/**
 * @brief Wall attack state (6): play animation 0x19 and set weapon flag
 * 0x10. Wait for the animation and for the weapon wall-traversal helper
 * to clear that flag, then return to hover state DEATH_STATE_HOVER.
 */
void Death_UpdateWallAttack(struct EwramData_EntityData *entity)
{
    switch (entity->subState)
    {
    case DEATH_WALL_START:
        Anim_StartIndexed(entity, 0x19, 2, 0);
        entity->ext.death.flags |= DEATH_FLAG_WALL_ATTACK;
        entity->subState = DEATH_WALL_ANIMATE;
        break;
    case DEATH_WALL_ANIMATE:
        if (entity->animFlags & ANIM_FLAG_FINISHED)
            entity->subState = DEATH_WALL_WAIT_WEAPON;
        break;
    case DEATH_WALL_WAIT_WEAPON:
        if (!(entity->ext.death.flags & DEATH_FLAG_WALL_ATTACK))
        {
            Anim_StartIndexed(entity, 7, 2, 1);
            entity->state = DEATH_STATE_HOVER;
            entity->stage = 0;
            entity->subState = 0;
        }
        break;
    }
}

/* Death_UpdateDeath: boss death sequence (flash, debris parts) */
struct Flags58 { u8 lo:5; u8 bit5:1; u8 hi:2; };

/**
 * @brief Death state (7): wait, start palette effects when enabled, create
 * four inward-spiraling debris parts and the reward effect, then end
 * the fades and return nonzero for boss removal.
 */
s32 Death_UpdateDeath(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *child;
    s32 i;
    u16 *px;
    struct Flags58 *flags;

    switch (entity->subState)
    {
    case DEATH_DEFEAT_START:
        Anim_StartIndexed(entity, 0xE, 2, 1);
        entity->timer = 0x40;
        entity->subState = DEATH_DEFEAT_WAIT;
    case DEATH_DEFEAT_WAIT:
        if (entity->timer != 0)
        {
            entity->timer--;
            break;
        }
        if (!(gEwramData->gameState.stateFlags & STATE_PLAYER_DEAD))
        {
            BgPalette_StartColorFade(0x1F, 0x1F, 0x1F, 0, 0x10000, 0x10);
            ObjPalette_StartColorFade(0x1F, 0x1F, 0x1F, 0x4000, 0x10000, 0x10);
        }
        i = 3;
        flags = (struct Flags58 *)(ENTITY_RENDER_FLAGS_ADDRESS(entity));
        px = &entity->posX.part16.integer;
        for (; i >= 0; i--)
        {
            child = Death_CreateHelper(entity, DeathDebris_Update);
            if (child != NULL)
            {
                child->scrollWithBg = 0;
                child->subState = i;
                {
                    struct BgLayerState *bg = &gEwramData->bgInfo[1];
                    child->posX.part16.integer = *px + bg->xPos.part16.integer;
                    child->posY.part16.integer = entity->posY.part16.integer + bg->yPos.part16.integer + (s16)((i << 4) - 0x30);
                }
                child->timer = i << 2;
            }
        }
        entity->subState = DEATH_DEFEAT_FADE;
        Death_CreateHelper(entity, DeathRewardEffect_Update);
        flags->bit5 = 1;
        entity->timer = 0x10;
        break;
    case DEATH_DEFEAT_FADE:
        if (entity->timer != 0)
        {
            entity->timer--;
            break;
        }
        entity->subState = DEATH_DEFEAT_DONE;
        if (!(gEwramData->gameState.stateFlags & STATE_PLAYER_DEAD))
        {
            BgPalette_StopColorFade();
            ObjPalette_StopColorFade();
        }
        break;
    case DEATH_DEFEAT_DONE:
        return 1;
    }
    return 0;
}

/**
 * @brief BF2E8 | Death create: the boss version (spawnParam0) is deleted once
 * beaten (BOSS_DEFEATED_DEATH) unless in the boss rush mode; sprite layer
 * 0x13, animation 1, child DeathOverlay_Update; bestiary preview gives state DEATH_STATE_ANIM_ONLY;
 * otherwise box slot 8 (Hit_EnableContact) with box 0x3230CEE8, boxes off; the
 * boss version starts in state DEATH_STATE_INTRO at room position (128, 32) on screen with song
 * 0x1010 and child DeathIntroEffect_Update, else state DEATH_STATE_FIRST_PHASE with song 0x10; HP
 * 0x98C, child DeathFloatingWeapon_Update and the boss HP bar.
 */
void EnemyDeathCreate(struct EwramData_EntityData *entity)
{
    struct BgLayerState *bg;

    if (entity->spawnParam0 != 0 && !gEwramData->gameState.bossRushMode
        && (gEwramData->gameState.bossEventFlags & BOSS_DEFEATED_DEATH))
    {
        EntityDelete(entity);
        return;
    }
    if (!Entity_LoadGraphics(entity, sDeathGfx, sDeathPalette, 0, sDeathSpriteSheet))
    {
        EntityDelete(entity);
        return;
    }
    entity->flipX = 0;
    Enemy_ResetFromTemplate(entity);
    entity->spriteLayer = 0x13;
    Anim_StartIndexed(entity, 1, 2, 1);
    Anim_Update(entity);
    Death_CreateHelper(entity, DeathOverlay_Update);
    if (gEwramData->gameState.bestiaryPreview)
    {
        entity->state = DEATH_STATE_ANIM_ONLY;
        return;
    }
    Hit_EnableContact(entity, 8, Enemy_OnContact, Death_OnHit);
    HitBox_SetBodyRaw(entity, HITBOX(-24, -50, 48, 50));
    HitBox_SetAttackRaw(entity, HITBOX(-24, -50, 48, 50));
    entity->hit.flags |= HIT_NO_DAMAGE;
    entity->hit.flags |= HIT_NO_ATTACK;
    if (entity->spawnParam0 != 0)
    {
        entity->state = DEATH_STATE_INTRO;
        bg = &gEwramData->bgInfo[1];
        entity->posX.part16.integer = 0x80 - bg->xPos.part16.integer;
        entity->posY.part16.integer = 0x20 - bg->yPos.part16.integer;
        PlaySong(SONG_MUTE);
        Death_CreateHelper(entity, DeathIntroEffect_Update);
    }
    else
    {
        entity->state = DEATH_STATE_FIRST_PHASE;
        Music_SetCurrent(MUS_CONFRONTATION);
    }
    entity->objMode = 1;
    entity->hp = 0x98C;
    Death_CreateHelper(entity, DeathFloatingWeapon_Update);
    Player_SetSelectedTarget(entity);
    gEwramData->gameState.stateFlags |= STATE_BOSS_FIGHT;
}

/**
 * @brief Mark the boss hit flag, then apply enemy damage. On defeat drop
 * rewards, spawn the defeat effect above the boss, restore its palette
 * and enter death DEATH_STATE_DEATH with substate counters reset.
 */
void Death_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit)
{
    entity->ext.death.flags |= DEATH_FLAG_HIT;
    if (Enemy_TakeDamage(entity, attacker, hit))
    {
        Enemy_DropRewards(entity);
        BossDefeatEffect_Spawn(entity->posX.whole, entity->posY.whole - 0x200000);
        entity->palette = entity->basePalette;
        entity->state = DEATH_STATE_DEATH;
        entity->stage = 0;
        entity->subState = 0;
    }
}

/**
 * @brief Apply enemy damage to the floating weapon; on defeat mark flag 2
 * and restore the palette so its update starts the breakup sequence.
 */
void DeathFloatingWeapon_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit)
{
    if (Enemy_TakeDamage(entity, attacker, hit))
    {
        entity->enemyFlags |= ENEMY_FLAG_DEFEATED;
        entity->palette = entity->basePalette;
    }
}

/**
 * @brief Clear blade HP so its update starts the destruction sequence.
 */
void DeathBlade_OnHit(struct EwramData_EntityData *entity)
{
    entity->hp = 0;
}

/**
 * @brief BF548 | Player_ApplyContactDamage with (attack, 0, 0, 1) at the entity
 * position.
 */
void DeathPillar_DamagePlayerOnContact(struct EwramData_EntityData *entity)
{
    struct PlayerContactDamage contactDamage;

    contactDamage.attributes = 0;
    contactDamage.unused = 0;
    contactDamage.attack = entity->attack;
    contactDamage.reaction = 1;
    contactDamage.sourceX = entity->posX.whole;
    contactDamage.sourceY = entity->posY.whole;
    Player_ApplyContactDamage(&contactDamage);
}

/**
 * @brief BF578 | Player_ApplyContactDamage with (attack, 1, 0, 1) at the entity
 * position (same as Buer_DamagePlayerOnContact).
 */
void DeathWeapon_DamagePlayerOnContact(struct EwramData_EntityData *entity)
{
    struct PlayerContactDamage contactDamage;

    contactDamage.attributes = 1;
    contactDamage.unused = 0;
    contactDamage.attack = entity->attack;
    contactDamage.reaction = 1;
    contactDamage.sourceX = entity->posX.whole;
    contactDamage.sourceY = entity->posY.whole;
    Player_ApplyContactDamage(&contactDamage);
}

/**
 * @brief Forward hit damage to the floating weapon in the owner slot;
 * on defeat mark its flag 2 and restore its palette.
 */
void DeathFloatingWeaponHitBox_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit)
{
    struct EwramData_EntityData *weapon = &gEwramData->entityData[(u8)entity->ext.deathHelper.ownerIndex];

    if (Enemy_TakeDamage(weapon, attacker, hit))
    {
        weapon->enemyFlags |= ENEMY_FLAG_DEFEATED;
        weapon->palette = weapon->basePalette;
    }
}

void EnemyDeathUpdate(struct EwramData_EntityData *entity)
{
    struct HitResult result;
    switch (entity->state)
    {
    case DEATH_STATE_INTRO: Death_UpdateIntro(entity); break;
    case DEATH_STATE_FIRST_PHASE: Death_UpdateFirstPhase(entity); break;
    case DEATH_STATE_WEAPON_TRANSITION: Death_UpdateWeaponTransition(entity); break;
    case DEATH_STATE_HOVER: Death_UpdateHover(entity); break;
    case DEATH_STATE_DASH_ATTACK: Death_UpdateDashAttack(entity); break;
    case DEATH_STATE_THROW_ATTACK: Death_UpdateThrowAttack(entity); break;
    case DEATH_STATE_WALL_ATTACK: Death_UpdateWallAttack(entity); break;
    case DEATH_STATE_DEATH:
        if (Death_UpdateDeath(entity))
        {
            EntityDelete(entity);
            return;
        }
        break;
    case DEATH_STATE_ANIM_ONLY: Anim_Update(entity); return;
    }
    if (!(entity->enemyFlags & ENEMY_FLAG_DEFEATED))
    {
        Enemy_UpdateHitFlash(entity);
        Hit_CheckWithPlayer(&result, entity);
    }
    Anim_Update(entity);
}

/**
 * @brief Display frame 9 using the selected palette, enable drawSkip at
 * countdown 4 and request deletion when the countdown expires.
 */
void EvilButcherDeathParticle_Update(struct EwramData_EntityData *entity)
{
    switch (entity->state)
    {
    case 0:
        if (!Entity_LoadGraphics(entity, sEvilButcherGfx, sEvilButcherPalette,
                         entity->spawnParam1, sEvilButcherSpriteSheet))
        {
            EntityDelete(entity);
            return;
        }
        entity->animFrame = 9;
        entity->spriteLayer = 0x13;
        entity->state++;
    case 1:
        if (entity->timer != 0)
        {
            if (entity->timer == 4) entity->drawSkip = 1;
            entity->timer--;
        }
        else entity->deleteRequested = 1;
        break;
    }
}
