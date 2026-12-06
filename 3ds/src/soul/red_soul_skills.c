/*
 * Red (bullet) soul skills, part 1: Student Witch, Bone soul effects and the soul attacks from Skeleton up to Ukoback.
 */
#include "core.h"
#include "sound.h"
#include "graphics.h"
#include "gameplay.h"
#include "player_core.h"
#include "macros.h"
#include "structs/ewram.h"
#include "soul_skill_entity.h"
#include "structs/entity_render_flags.h"
#include "music.h"
#include "bg_and_collision.h"
#include "syscalls.h"
#include "damage_numbers.h"
#include "entity_common.h"
#include "entity_motion.h"
#include "hitbox.h"
#include "math_anim.h"
#include "oam.h"
#include "obj_gfx.h"
#include "palette.h"
#include "red_soul_skills_shared.h"
#include "effects.h"
#include "data/data_118B48.h"
#include "data/data_4F0B18.h"
#include "data/data_0E0B68.h"
#include "math_inline.h"
#include "soul_skill_inline.h"
#include "constants/hit_flags.h"
#include "constants/entity_states.h"

/* States of StudentWitchSkill (entity->state). */
enum {
    STUDENT_WITCH_SKILL_STATE_INIT = 0,
    STUDENT_WITCH_SKILL_STATE_RUN = 1,
    STUDENT_WITCH_SKILL_STATE_DELAY = 2,
    STUDENT_WITCH_SKILL_STATE_END = 3,
};

/* States of GrenadeSkill (entity->state). */
enum {
    GRENADE_SKILL_STATE_INIT = 0,
    GRENADE_SKILL_STATE_FLY = 1,
    GRENADE_SKILL_STATE_FLASH = 2,
    GRENADE_SKILL_STATE_END = 3,
    GRENADE_SKILL_STATE_DELAY = 4,
};

/* States of WingedSkeletonSkill (entity->state). */
enum {
    WINGED_SKELETON_SKILL_STATE_INIT = 0,
    WINGED_SKELETON_SKILL_STATE_FLY = 1,
    WINGED_SKELETON_SKILL_STATE_FADE = 2,
    WINGED_SKELETON_SKILL_STATE_END = 3,
};

/* States of UneSkill (entity->state). */
enum {
    UNE_SKILL_STATE_INIT = 0,
    UNE_SKILL_STATE_THROW = 1,
    UNE_SKILL_STATE_GROUND = 2,
    UNE_SKILL_STATE_BLOOM = 3,
    UNE_SKILL_STATE_END = 4,
};

/* States of MinotaurAxeHitBox (entity->state). */
enum {
    MINOTAUR_AXE_HIT_BOX_STATE_INIT = 0,
    MINOTAUR_AXE_HIT_BOX_STATE_WAIT = 1,
    MINOTAUR_AXE_HIT_BOX_STATE_ACTIVE = 2,
};

/* States of MinotaurSkill (entity->state). */
enum {
    MINOTAUR_SKILL_STATE_INIT = 0,
    MINOTAUR_SKILL_STATE_GROW = 1,
    MINOTAUR_SKILL_STATE_SWING = 2,
    MINOTAUR_SKILL_STATE_SHRINK = 3,
    MINOTAUR_SKILL_STATE_END = 4,
};

/* States of MermanProjectile (entity->state). */
enum {
    MERMAN_PROJECTILE_STATE_INIT = 0,
    MERMAN_PROJECTILE_STATE_FLY = 1,
    MERMAN_PROJECTILE_STATE_FALL = 2,
    MERMAN_PROJECTILE_STATE_END = 3,
};

/* States of AltairSkill (entity->state). */
enum {
    ALTAIR_SKILL_STATE_INIT = 0,
    ALTAIR_SKILL_STATE_APPEAR = 1,
    ALTAIR_SKILL_STATE_FLASH = 2,
    ALTAIR_SKILL_STATE_FLY = 3,
};

/* States of KillerFishSkill (entity->state). */
enum {
    KILLER_FISH_SKILL_STATE_INIT = 0,
    KILLER_FISH_SKILL_STATE_APPEAR = 1,
    KILLER_FISH_SKILL_STATE_FLY = 2,
    KILLER_FISH_SKILL_STATE_SWIM = 3,
    KILLER_FISH_SKILL_STATE_END = 4,
};

/* States of NeedlesSkill (entity->state). */
enum {
    NEEDLES_SKILL_STATE_INIT = 0,
    NEEDLES_SKILL_STATE_HOLD = 1,
    NEEDLES_SKILL_STATE_BURST = 2,
    NEEDLES_SKILL_STATE_END = 3,
};

/* States of DryadSkill (entity->state). */
enum {
    DRYAD_SKILL_STATE_INIT = 0,
    DRYAD_SKILL_STATE_THROW = 1,
    DRYAD_SKILL_STATE_DRAIN = 2,
    DRYAD_SKILL_STATE_FADE = 3,
    DRYAD_SKILL_STATE_END = 4,
};

/* States of SkullArrow (entity->state). */
enum {
    SKULL_ARROW_STATE_INIT = 0,
    SKULL_ARROW_STATE_FLY = 1,
    SKULL_ARROW_STATE_STUCK = 2,
};

/* States of ArachneSkill (entity->state). */
enum {
    ARACHNE_SKILL_STATE_INIT = 0,
    ARACHNE_SKILL_STATE_FLY = 1,
    ARACHNE_SKILL_STATE_STUCK = 2,
    ARACHNE_SKILL_STATE_ANIMATE = 3,
};

/* States of FleamanSkill (entity->state). */
enum {
    FLEAMAN_SKILL_STATE_INIT = 0,
    FLEAMAN_SKILL_STATE_HOP = 1,
    FLEAMAN_SKILL_STATE_VANISH = 2,
};

/* States of TinyDevilProjectile (entity->state). */
enum {
    TINY_DEVIL_PROJECTILE_STATE_INIT = 0,
    TINY_DEVIL_PROJECTILE_STATE_APPEAR = 1,
    TINY_DEVIL_PROJECTILE_STATE_HOME = 2,
    TINY_DEVIL_PROJECTILE_STATE_FLY = 3,
    TINY_DEVIL_PROJECTILE_STATE_END = 4,
};

/* States of UkobackSkill (entity->state). */
enum {
    UKOBACK_SKILL_STATE_INIT = 0,
    UKOBACK_SKILL_STATE_GROW = 1,
    UKOBACK_SKILL_STATE_SHRINK = 2,
};

/* Random offset in [-range / 2, range / 2); range is a power of two. */
static inline s32 RandomSpread(s32 range)
{
    return (RandomNumberGenerator() & (range - 1)) - range / 2;
}

#define CONTEXT ((struct PlayerState *)((u8 *)gEwramData + OFFSET_OF(struct EwramData, playerState)))

static inline u8 Enable(u8 value) { return value | 4; }
/* Student Witch soul projectile: fall, slide, wait after collision, then
 * release its active-soul slot. */
void SkillStudentWitchUse(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *parent = entity->ext.redSoul.owner;
    s32 collision;
    switch (entity->state)
    {
    case STUDENT_WITCH_SKILL_STATE_INIT:
        {
            const struct SoulGraphicsResources *sets = sSkillGraphicsSets;
            const struct SoulGraphicsResources *set = sets + 4;
            void *graphics = sets[4].graphics;
            void *palette = set->palette;
            void *sprites = set->spriteSheet;
            s32 animation;
            CONTEXT->redSoulGfx = ObjGfx_LoadResource(graphics, 0x10000);
            ObjPalette_LoadRange(palette, 0, 1, 2);
            Sprite_Attach(entity, sprites, CONTEXT->redSoulGfx, 2);
            animation = 0;
            if ((RandomNumberGenerator() & 7) == 0) animation = 1;
            animation = (u32)animation << 16;
            Anim_StartIndexed(entity, animation >> 16, 0, 1);
            entity->spriteLayer = 13;
            entity->drawFunc = Sprite_DrawEntity;
            Entity_PlaceRelativeToWide(entity, parent, 8, -26);
            entity->accelY.whole = Q16(0.125);
            entity->velY.whole = 0;
            entity->scrollWithBg = 1;
            Hit_Enable(entity, 5, NULL, 0);
            HitBox_SetAttackRaw(entity, HITBOX(-12, -16, 24, 16));
            entity->hit.flags = Enable(entity->hit.flags);
            Hit_SetTimerOverride(1, 10);
            CONTEXT->nbrActiveRedSoulEntities++;
            entity->state++;
        }
        /* fall through */
    case STUDENT_WITCH_SKILL_STATE_RUN:
        collision = Entity_Walk(entity, -0x20000, sSkillStudentWitchWalkProfile, 8);
        if (collision & 8)
        {
            if (!entity->subState)
            {
                entity->subState = 1;
                PlaySong(0xD0);
            }
            if (collision & 3)
            {
                entity->state = STUDENT_WITCH_SKILL_STATE_DELAY;
                entity->timer = 16;
                entity->drawSkip = 1;
            }
        }
        break;
    case STUDENT_WITCH_SKILL_STATE_DELAY:
        if (entity->timer) entity->timer--;
        else entity->state = STUDENT_WITCH_SKILL_STATE_END;
        break;
    case STUDENT_WITCH_SKILL_STATE_END:
        CONTEXT->activeRedSoulEntities[entity->ext.redSoul.slot] = NULL;
        CONTEXT->nbrActiveRedSoulEntities--;
        EntityDelete(entity);
        return;
    }
    if (EntityIsOutsideScreen(entity, 4) || !entity->roomActive)
    {
        entity->roomActive = 1;
        entity->state = STUDENT_WITCH_SKILL_STATE_END;
        entity->hidden = 1;
    }
    entity->roomActive = 1;
    Anim_Update(entity);
}

/**
 * @brief Burst of four sparks (frames 0x40/0x41, palette 6) within +-4 px of
 * the owner, random horizontal speed and an upward kick, gravity 0x2000;
 * updated by Effect_UpdateBallisticDebris. Stops at the first failed spawn.
 */
void BoneSoul_SpawnShatterDebris(struct EwramData_EntityData *owner)
{
    s32 i;
    for (i = 0; i <= 3; i++)
    {
        struct EwramData_EntityData *entity = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, Effect_UpdateBallisticDebris);
        s32 graphics, offset;
        if (entity == NULL)
            return;
        graphics = ObjGfx_Find(sCommonObjectGfx);
        Sprite_Attach(entity, sCommonObjectSpriteSheet, graphics, 6);
        entity->drawFunc = Sprite_DrawEntity;
        entity->spriteLayer = 0xD;
        entity->animFrame = (RandomNumberGenerator() & 1) + 0x40;
        offset = (RandomNumberGenerator() & 7) - 4;
        entity->posX.part16.integer = offset + owner->posX.part16.integer;
        offset = (RandomNumberGenerator() & 7) - 4;
        entity->posY.part16.integer = offset + owner->posY.part16.integer;
        entity->velX.whole = (RandomNumberGenerator() & 0xFF) << 8;
        if (RandomNumberGenerator() & 1)
            entity->velX.whole = -entity->velX.whole;
        entity->velY.whole = -0x10000 - ((RandomNumberGenerator() & 0xFF) << 8);
        entity->accelY.whole = Q16(0.125);
        entity->scrollWithBg = 1;
    }
}

/**
 * @brief Move with acceleration and delete the effect when it leaves the
 * screen.
 */
void BoneSoulEffect_Update(struct EwramData_EntityData *entity)
{
    EntityAccelerateAndMoveX(entity, 0x80000);
    EntityAccelerateAndMoveY(entity, 0x80000);
    if (EntityIsOutsideScreen(entity, 4)) entity->state = 1;
    if (--entity->timer == 0) entity->state = 1;
    if (!entity->roomActive) entity->state = 1;
    if (entity->state != 0)
    {
        gEwramData->playerState.activeRedSoulEntities[entity->ext.redSoul.slot] = NULL;
        gEwramData->playerState.nbrActiveRedSoulEntities--;
        EntityDelete(entity);
    }
    else Anim_Update(entity);
}

struct EffectPoint { s16 x, y; };
/**
 * @brief Create a red-soul effect (animation 5, update BoneSoulEffect_Update)
 * at the bone projectile.
 */
void BoneSoul_SpawnFlyingEffect(struct EwramData_EntityData *owner)
{
    const struct RedSoulShotInfo *info = &sRedSoulShotInfo[(u16)owner->ext.redSoul.param];
    struct EwramData_EntityData *entity = RedSoul_CreateEntity(owner, BoneSoulEffect_Update);
    struct EffectPoint point;
    if (entity != NULL)
    {
        Sprite_GetPartCornerOffset(owner, 1, &point.x);
        Sprite_Attach(entity, sSkillGraphicsSets[info->graphicsIndex].spriteSheet, gEwramData->playerState.redSoulGfx, 2);
        entity->drawFunc = Sprite_DrawEntity;
        entity->spriteLayer = 13;
        entity->flipX = owner->flipX;
        entity->posX.part16.integer = owner->posX.part16.integer + point.x / 2;
        entity->posY.part16.integer = owner->posY.part16.integer + point.y - 4;
        Anim_StartIndexed(entity, 5, 0, 1);
        Anim_Update(entity);
        entity->timer = 10;
    }
}

/* Skeleton-family red soul (bone throw and variants), driven by sRedSoulShotInfo. */

static inline struct EwramData_EntityData *SpawnBone(s32 x, s32 y, u8 frame)
{
    struct EwramData_EntityData *bone = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, SoulBoneFragment_Update);

    if (bone == NULL)
        return NULL;
        Skill_LoadGraphicsSet(bone, 0, 17);
    bone->animFrame = frame;
    bone->drawFunc = Sprite_DrawEntity;
    bone->spriteLayer = 0xD;
    bone->posX.whole = x;
    bone->posY.whole = y;
    bone->scrollWithBg = 1;
    return bone;
}

void Skill_Skeleton_ZombieSoldier_RockArmor_WaiterSkeleton_GiantSkeleton_BomberArmor_Use(struct EwramData_EntityData *entity)
{
    const struct RedSoulShotInfo *info = &sRedSoulShotInfo[(u16)entity->ext.redSoul.param];
    struct EwramData_EntityData *parent = entity->ext.redSoul.owner;
    s32 result;

    switch (entity->state)
    {
    case GRENADE_SKILL_STATE_INIT:
    {
        struct SoulGraphicsResources *t = SkillGraphics_GetSet(info->graphicsIndex);
        u8 palette = info->param;
        void *gfx = t->graphics;
        void *pal = t->palette;
        void *oam = t->spriteSheet;
        Skill_AttachGraphics(entity, palette, gfx, pal, oam);
    }
        Entity_PlaceRelativeToWide(entity, parent, 8, -0x1A);
        if (info->flags & 0x80)
        {
            u16 slot = ObjAffine_Alloc(0);
            u16 spin;

            if ((s16)slot < 0)
            {
                gEwramData->playerState.activeRedSoulEntities[entity->ext.redSoul.slot] = NULL;
                EntityDelete(entity);
                return;
            }
            entity->affineIndex = slot;
            entity->affine = 1;
            spin = info->spin;
            SKILL_THROW_SPIN(entity) = spin;
            if (entity->flipX)
                SKILL_THROW_SPIN(entity) = -spin;
        }
        if (info->flags & 1)
            Anim_StartIndexed(entity, info->animation, 0, 1);
        else
            entity->animFrame = info->frame;
        entity->drawFunc = Sprite_DrawEntity;
        entity->spriteLayer = 0xD;
    {
        s32 vx = info->velX;
        entity->ext.skillThrow.speed = vx;
        entity->velX.whole = vx;
        if (entity->flipX)
            entity->velX.whole = -vx;
    }
        entity->velY.whole = info->velY;
        entity->accelY.whole = info->accelY;
        entity->scrollWithBg = 1;
        entity->state++;
        Hit_Enable(entity, 5, BoneSoul_OnPlayerContact, 0);
        if (info->flags & 0x60)
        {
            HitBox_SetAttackRaw(entity, HITBOX(-28, -30, 56, 40));
            entity->hit.flags |= HIT_NO_ATTACK;
            entity->timer = 0x50;
        }
        else if (info->flags & 0x200)
            Skill_SetFrameHitBox(entity);
        else
            HitBox_SetAttackRaw(entity, HITBOX(-8, -8, 16, 16));
        entity->hit.flags |= HIT_NO_DAMAGE;
        Hit_SetTimerOverride(1, 0x1E);
        if (info->flags & 0x400)
        {
            Hit_SetTimerOverride(1, 0x28);
            entity->timer = 0xC8;
        }
        if (info->flags & 8)
            gEwramData->playerState.enemyTarget = entity;
        if (info->song)
            PlaySong(info->song);
        gEwramData->playerState.nbrActiveRedSoulEntities++;
        break;
    case GRENADE_SKILL_STATE_FLY:
        if (info->flags & 0x60)
        {
            if (--entity->timer == 0)
            {
                Effect_SpawnParticleTemplateList(entity->posX.part16.integer, entity->posY.part16.integer, 0);
                entity->hit.flags &= ~HIT_NO_ATTACK;
                entity->palette = 4;
                entity->timer = 2;
                entity->state = GRENADE_SKILL_STATE_FLASH;
                PlaySong(0xD7);
                if (info->flags & 0x20)
                    BgPalette_StartColorFade(0x1F, 0x1F, 0x1F, 0x10000, 0x4000, 2);
            }
        }
        else if (info->flags & 0x400)
        {
            if (--entity->timer == 0x10)
                entity->drawSkip = 1;
            if (entity->timer <= 0xF && !(entity->timer & 1))
            {
                struct EwramData_EntityData *debris;

                debris = Effect_SpawnShared(entity->posX.whole + RandomSpread(0x80000), entity->posY.whole + RandomSpread(0x80000), 4, 6);
                if (debris != NULL)
                    debris->accelY.whole = (RandomNumberGenerator() & 0x3FF) + -0x1A00;
            }
            if (entity->timer == 0)
                entity->state = GRENADE_SKILL_STATE_END;
        }
        if (info->flags & 2)
        {
            if (!(info->flags & 0x400))
                result = Entity_Walk(entity, -entity->ext.skillThrow.speed, (u8 *)sRedSoulShotInfo + 0xC0, 0);
            else
                result = Entity_Walk(entity, -entity->ext.skillThrow.speed, (u8 *)sRedSoulShotInfo + 0xD4, 0);
            if (result & 3)
                entity->ext.skillThrow.speed = 0;
            if (result & 8)
            {
                if (info->flags & 0x10)
                {
                    BoneSoul_SpawnShatterDebris(entity);
                    PlaySong(0xD3);
                    entity->state = GRENADE_SKILL_STATE_END;
                }
                if (info->flags & 0x420)
                    entity->ext.skillThrow.speed = 0;
            }
            else if ((info->flags & 0x20) && !(entity->timer & 3))
                BoneSoul_SpawnFlyingEffect(entity);
        }
        else if (info->flags & 4)
        {
            s32 vy = entity->velY.whole;

            result = Entity_Walk(entity, -entity->ext.skillThrow.speed, (u8 *)sRedSoulShotInfo + 0xC0, 0);
            if (result & 3)
                entity->flipX ^= 1;
            if (result & 8)
            {
                if (vy > 0x10000)
                {
                    PlaySong(0x11B);
                    entity->velY.whole = -(vy / 2);
                }
                else
                    entity->ext.skillThrow.speed = 0;
            }
        }
        else
        {
            EntityAccelerateAndMoveX(entity, 0x80000);
            EntityAccelerateAndMoveY(entity, 0x80000);
            if ((info->flags & 0x100) && (u16)entity->ext.skillBone.hit != 0)
            {
                struct EwramData_EntityData *fx;
                s32 i;
                s32 x = entity->posX.whole;
                s32 y = entity->posY.whole;

                fx = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, RedSoulEffect_UpdateAccelerated);
                if (fx != NULL)
                {
                    Skill_LoadGraphicsSet(fx, 0, 17);
                    Anim_StartIndexed(fx, 2, 0, 0);
                    fx->spriteLayer = 0xD;
                    fx->posX.whole = x;
                    fx->posY.whole = y;
                    fx->scrollWithBg = 1;
                }
                PlaySong(0xD2);
                for (i = 0; i <= 2; i++)
                {
                    struct EwramData_EntityData *bone;
                    u8 frame = RandomNumberGenerator() % 2; /* % 2: result in the constant register */
                    s32 bx = entity->posX.whole;
                    s32 by = entity->posY.whole;

                    bone = SpawnBone(bx, by, frame + 10);

                    if (bone == NULL)
                        break;
                    bone->posX.part16.integer += RandomSpread(8);
                    bone->posY.part16.integer += RandomSpread(8);
                    bone->velX.whole = -entity->velX.whole / 2 + (RandomSpread(0x100) << 9);
                    bone->velY.whole = RandomNumberGenerator() | 0xFFFF8000;
                    bone->accelY.whole = Q16(0.25);
                    bone->posX.whole = entity->posX.whole;
                    bone->posY.whole = entity->posY.whole;
                }
                entity->hit.flags |= HIT_NO_ATTACK;
                entity->hidden = 1;
                entity->timer = 0x20;
                entity->state = GRENADE_SKILL_STATE_DELAY;
            }
        }
        break;
    case GRENADE_SKILL_STATE_FLASH:
        if (entity->timer == 0)
        {
            if (info->flags & 0x20)
                BgPalette_StartColorFade(0x1F, 0x1F, 0x1F, 0x4000, 0x10000, 0x10);
            entity->timer = 0x10;
            entity->state = GRENADE_SKILL_STATE_DELAY;
        }
        else
            entity->timer--;
        break;
    case GRENADE_SKILL_STATE_END:
        BgPalette_StopColorFade();
        ObjPalette_StopColorFade();
        gEwramData->playerState.enemyTarget = gEwramData->playerState.player;
        if ((info->flags & 0x80) && (ENTITY_RENDER_FLAGS16(entity) & 0x101F))
            ObjAffine_Free(entity->affineIndex);
        gEwramData->playerState.activeRedSoulEntities[entity->ext.redSoul.slot] = NULL;
        gEwramData->playerState.nbrActiveRedSoulEntities--;
        EntityDelete(entity);
        return;
    case GRENADE_SKILL_STATE_DELAY:
        if (entity->timer != 0)
            entity->timer--;
        else
            entity->state = GRENADE_SKILL_STATE_END;
        break;
    }
    if (EntityIsOutsideScreen(entity, 4) || !entity->roomActive)
    {
        entity->roomActive = 1;
        entity->state = GRENADE_SKILL_STATE_END;
        entity->hidden = 1;
    }
    if (info->flags & 0x80)
    {
        SKILL_THROW_ANGLE(entity) += SKILL_THROW_SPIN(entity);
        ObjAffine_Set((s16)SKILL_THROW_ANGLE(entity), 0x10000, 0x10000, entity->flipX, 0, entity->affineIndex);
    }
    entity->roomActive = 1;
    if (info->flags & 1)
        Anim_Update(entity);
}

/**
 * @brief Child of SkillWingedSkeletonUse: attack box 0x1010F8F8 (slot 5,
 * timer override 20) kept at the owner position plus its tipX/tipY
 * offset; frees its red soul slot when the owner reaches state 3.
 */
void SkillWingedSkeletonHitBoxUpdate(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *owner = entity->ext.redSoul.owner;
    entity->roomActive = 1;
    if (owner->state == WINGED_SKELETON_SKILL_STATE_END)
    {
        gEwramData->playerState.activeRedSoulEntities[entity->ext.redSoul.slot] = NULL;
        gEwramData->playerState.nbrActiveRedSoulEntities--;
        EntityDelete(entity);
        return;
    }
    if (entity->state == OBJ_STATE_INIT)
    {
        Hit_SetTimerOverride(1, 20);
        Hit_Enable(entity, 5, NULL, 0);
        HitBox_SetAttackRaw(entity, HITBOX(-8, -8, 16, 16));
        entity->hit.flags |= HIT_NO_DAMAGE;
        entity->state = OBJ_STATE_ACTIVE;
    }
    entity->posX.whole = owner->posX.whole + owner->ext.skillWingedSkeleton.tipX;
    entity->posY.whole = owner->posY.whole + owner->ext.skillWingedSkeleton.tipY;
}


/**
 * @brief 26008 | Winged Skeleton red soul: graphics set 0 in an affine slot,
 * the SkillWingedSkeletonHitBoxUpdate child, placed at the caster (8 / -0x1A), song 0xE4. It
 * flies off at 0x40000 / -0x12000 (gravity 0x2000) with the sprite angle
 * ENTITY_HALF_510 turning by mp = 0x100 from -0x800 towards 0x4000 (mirrored);
 * its velocity tipX / tipY follows the angle. When the point one step
 * ahead hits a solid tile (Collision_GetTile, not Collision_IsPointSolid) it waits 32
 * frames, then frees its slot.
 */
void SkillWingedSkeletonUse(struct EwramData_EntityData *entity)
{
    u16 slot;

    switch (entity->state)
    {
    case WINGED_SKELETON_SKILL_STATE_INIT:
        Skill_LoadGraphicsSet(entity, 0, 0);
        entity->animFrame = 0;
        slot = ObjAffine_Alloc(0);
        if ((s16)slot < 0)
        {
            gEwramData->playerState.activeRedSoulEntities[entity->ext.redSoul.slot] = NULL;
            EntityDelete(entity);
            return;
        }
        entity->drawFunc = Sprite_DrawEntity;
        entity->affineIndex = slot;
        entity->affine = 1;
    {
        struct EwramData_EntityData *child = RedSoul_CreateEntity(entity, SkillWingedSkeletonHitBoxUpdate);
        if (child == NULL)
        {
            ObjAffine_Free(entity->affineIndex);
            gEwramData->playerState.activeRedSoulEntities[entity->ext.redSoul.slot] = child;
            EntityDelete(entity);
            return;
        }
    }
        Entity_PlaceRelativeToWide(entity, entity->ext.redSoul.owner, 8, -0x1A);
        entity->scrollWithBg = 1;
        entity->spriteLayer = 0xD;
        entity->state++;
    {
        SKILL_WINGED_SKELETON_ANGLE(entity) = 0xF800;
        SKILL_WINGED_SKELETON_TURN_STEP(entity) = 0x100;
        entity->velX.whole = Q16(4);
        entity->velY.whole = -Q16(1.125);
        entity->accelY.whole = Q16(0.125);
        if (entity->flipX)
        {
            SKILL_WINGED_SKELETON_ANGLE(entity) = -SKILL_WINGED_SKELETON_ANGLE(entity);
            SKILL_WINGED_SKELETON_TURN_STEP(entity) = -SKILL_WINGED_SKELETON_TURN_STEP(entity);
            entity->velX.whole = -entity->velX.whole;
        }
    }
        PlaySong(0xE4);
        gEwramData->playerState.nbrActiveRedSoulEntities++;
    case WINGED_SKELETON_SKILL_STATE_FLY:
        if (EntityIsOutsideScreen(entity, 4) || !entity->roomActive)
        {
            entity->roomActive = 1;
            entity->state = WINGED_SKELETON_SKILL_STATE_END;
            entity->hidden = 1;
            break;
        }
    {
        s32 angle;
        u16 x, y;
        u16 step = SKILL_WINGED_SKELETON_TURN_STEP(entity);
        if (SKILL_WINGED_SKELETON_TURN_STEP(entity) != 0)
        {
            u16 cur = SKILL_WINGED_SKELETON_ANGLE(entity);
            if (SKILL_WINGED_SKELETON_ANGLE(entity) <= 0x3FFF)
                SKILL_WINGED_SKELETON_ANGLE(entity) = cur + step;
        }
        else
        {
            u16 cur = SKILL_WINGED_SKELETON_ANGLE(entity);
            if (SKILL_WINGED_SKELETON_ANGLE(entity) > 0x4000)
                SKILL_WINGED_SKELETON_ANGLE(entity) = cur + step;
        }
        angle = SKILL_WINGED_SKELETON_ANGLE(entity);
        if (entity->flipX)
            angle -= ANGLE_180;
        entity->ext.skillWingedSkeleton.tipX = Cos(angle) << 4;
        entity->ext.skillWingedSkeleton.tipY = Sin(angle) << 4;
        EntityAccelerateAndMoveX(entity, 0x80000);
        EntityAccelerateAndMoveY(entity, 0x80000);
        x = (s16)gEwramData->bgInfo[1].xPos.part16.integer + (s16)entity->posX.part16.integer + Q16_TO_INT(entity->ext.skillWingedSkeleton.tipX);
        y = (s16)gEwramData->bgInfo[1].yPos.part16.integer + (s16)entity->posY.part16.integer + Q16_TO_INT(entity->ext.skillWingedSkeleton.tipY);
        if (Collision_GetTile((s16)x, (s16)y) && !Collision_IsPointSolid((s16)x, (s16)y))
        {
            entity->state = WINGED_SKELETON_SKILL_STATE_FADE;
            entity->timer = 0x20;
        }
    }
        break;
    case WINGED_SKELETON_SKILL_STATE_FADE:
        entity->drawSkip = 1;
        if (entity->timer != 0)
        {
            entity->timer--;
            break;
        }
        entity->state = WINGED_SKELETON_SKILL_STATE_END;
        break;
    case WINGED_SKELETON_SKILL_STATE_END:
        ObjAffine_Free(entity->affineIndex);
        gEwramData->playerState.activeRedSoulEntities[entity->ext.redSoul.slot] = NULL;
        gEwramData->playerState.nbrActiveRedSoulEntities--;
        EntityDelete(entity);
        return;
    }
    entity->roomActive = 1;
    ObjAffine_Set(SKILL_WINGED_SKELETON_ANGLE(entity), 0x10000, 0x10000, entity->flipX, 0, entity->affineIndex);
}

/**
 * @brief 26368 | Siren red soul: a note (graphics set 0, frame 2/3; with
 * param set graphics set 7, frame 4/5 and accelX 0x800) chosen at random
 * together with its song (sSkillSirenNotes), placed at the caster (8 / -0x1A),
 * flying at 1 px per frame with a sine wave in velY (phase phase random, +=
 * 0x400), box 0x0808FCFC in slot 5 with SoulAttack_MarkHit on hit; with param
 * set it also gives RedSoul_CreateTrailCopy(7) / (3) objMode = 1. Ends on hit
 * or off screen.
 */
void SkillSirenUse(struct EwramData_EntityData *entity)
{
    s32 note;
    struct EwramData_EntityData *child;

    switch (entity->state)
    {
    case SKILL_STATE_INIT:
        note = RandomNumberGenerator() & 1;
        if ((u16)entity->ext.redSoul.param == 0)
        {
            Skill_LoadGraphicsSet(entity, 0, 0);
            entity->animFrame = note + 2;
        }
        else
        {
            Skill_LoadGraphicsSet(entity, 0, 7);
            entity->animFrame = note + 4;
            entity->accelX.whole = 0x800;
        }
        PlaySong(sSkillSirenNotes[note]);
        entity->drawFunc = Sprite_DrawEntity;
        Entity_PlaceRelativeToWide(entity, entity->ext.redSoul.owner, 8, -0x1A);
        entity->spriteLayer = 0xD;
        entity->scrollWithBg = 1;
        entity->velX.whole = Q16(1);
        if (entity->flipX)
        {
            entity->velX.whole = -entity->velX.whole;
            entity->accelX.whole = -entity->accelX.whole;
        }
        entity->flipX = 0;
        entity->state++;
        Hit_SetTimerOverride(1, 10);
        Hit_Enable(entity, 5, SoulAttack_MarkHit, 0);
        HitBox_SetAttackRaw(entity, HITBOX(-4, -4, 8, 8));
        entity->hit.flags |= HIT_NO_DAMAGE;
        gEwramData->playerState.nbrActiveRedSoulEntities++;
        entity->ext.skillSiren.phase = RandomNumberGenerator();
        if ((u16)entity->ext.redSoul.param != 0)
        {
            child = RedSoul_CreateTrailCopy(entity, 7);
            if (child != NULL)
            {
                child->drawSkip = 1;
                child->objMode = 1;
            }
            child = RedSoul_CreateTrailCopy(entity, 3);
            if (child != NULL)
                child->objMode = 1;
        }
    case SKILL_STATE_ACTIVE:
        entity->velY.whole = Sin(entity->ext.skillSiren.phase);
        entity->ext.skillSiren.phase += 0x400;
        EntityAccelerateAndMove(entity, 0x80000);
        if ((u8)entity->ext.redSoul.hit != 0)
            entity->state = SKILL_STATE_END;
        if (EntityIsOutsideScreen(entity, 1))
            entity->state = SKILL_STATE_END;
        break;
    case SKILL_STATE_END:
        gEwramData->playerState.activeRedSoulEntities[entity->ext.redSoul.slot] = NULL;
        gEwramData->playerState.nbrActiveRedSoulEntities--;
        EntityDelete(entity);
        return;
    }
    entity->roomActive = 1;
}

/**
 * @brief 265C0 | Une red soul: a seed (graphics set 0, animation 3) thrown
 * from the caster (8 / -0x1A) with velY -0x18000, gravity 0x2000 and
 * horizontal speed = 0xA000, box slot 5 (SoulAttack_MarkHit on hit,
 * disabled), Hit_SetTimerOverride(1, 20). It moves with Entity_Walk (probe
 * sSkillUneWalkProfile), halving and reversing speed on wall contact (bits 0-1);
 * on landing (bit 3, song 0xE0) it waits 0x80 frames or until hit, then
 * sprouts (animation 4, song 0xE8) with the frame hit box until it ends.
 */
void SkillUneUse(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *parent = entity->ext.redSoul.owner;
    s32 result;

    switch (entity->state)
    {
    case UNE_SKILL_STATE_INIT:
        Skill_LoadGraphicsSet(entity, 0, 0);
        Anim_StartIndexed(entity, 3, 0, 1);
        entity->drawFunc = Sprite_DrawEntity;
        Entity_PlaceRelativeToWide(entity, parent, 8, -0x1A);
        entity->ext.skillWalker.speed = 0xA000;
        entity->velY.whole = -Q16(1.5);
        entity->accelY.whole = Q16(0.125);
        entity->scrollWithBg = 1;
        entity->state++;
        Hit_SetTimerOverride(1, 20);
        Hit_Enable(entity, 5, SoulAttack_MarkHit, 0);
        entity->hit.flags |= HIT_NO_DAMAGE;
        entity->hit.flags |= HIT_NO_ATTACK;
        gEwramData->playerState.nbrActiveRedSoulEntities++;
    case UNE_SKILL_STATE_THROW:
        result = Entity_Walk(entity, -entity->ext.skillWalker.speed, sSkillUneWalkProfile, 0);
        if (result & 3)
            entity->ext.skillWalker.speed = -entity->ext.skillWalker.speed / 2;
        if (!(result & 8))
            break;
        PlaySong(0xE0);
        Skill_SetFrameHitBox(entity);
        entity->hit.flags &= ~HIT_NO_ATTACK;
        entity->state = UNE_SKILL_STATE_GROUND;
        entity->timer = 0x80;
        break;
    case UNE_SKILL_STATE_GROUND:
        entity->timer--;
        if ((u8)entity->ext.redSoul.hit != 0 || entity->timer == 0)
        {
            Anim_StartIndexed(entity, 4, 0, 0);
            entity->state = UNE_SKILL_STATE_BLOOM;
            PlaySong(0xE8);
        }
        break;
    case UNE_SKILL_STATE_BLOOM:
        Skill_SetFrameHitBox(entity);
        if (entity->animFlags & ANIM_FLAG_FINISHED)
            entity->state = UNE_SKILL_STATE_END;
        break;
    case UNE_SKILL_STATE_END:
        gEwramData->playerState.activeRedSoulEntities[entity->ext.redSoul.slot] = NULL;
        gEwramData->playerState.nbrActiveRedSoulEntities--;
        EntityDelete(entity);
        return;
    }
    if (EntityIsOutsideScreen(entity, 4) || !entity->roomActive)
    {
        entity->roomActive = 1;
        entity->state = UNE_SKILL_STATE_END;
        entity->hidden = 1;
    }
    entity->roomActive = 1;
    Anim_Update(entity);
}

#define ABS(x) ((x) < 0 ? -(x) : (x))

/**
 * @brief Child of SkillRedMinotaurUse: orbiting hit box (slot 5, box
 * 0x4040E0E0, timer override 60) placed 80 units along the owner angle
 * (ENTITY_HALF_510); enabled between owner states 2 and 3, removed with its red
 * soul slot at owner state 4.
 */
void SkillRedMinotaurHitBoxUpdate(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *parent = entity->ext.redSoul.owner;
    s32 angle, angle2;
    s32 dx, dy;

    entity->roomActive = 1;
    if (parent->state == MINOTAUR_SKILL_STATE_END)
    {
        gEwramData->playerState.activeRedSoulEntities[entity->ext.redSoul.slot] = NULL;
        gEwramData->playerState.nbrActiveRedSoulEntities--;
        EntityDelete(entity);
        return;
    }
    switch (entity->state)
    {
    case MINOTAUR_AXE_HIT_BOX_STATE_INIT:
        Hit_SetTimerOverride(1, 60);
        Hit_Enable(entity, 5, 0, 0);
        HitBox_SetAttackRaw(entity, HITBOX(-32, -32, 64, 64));
        entity->hit.flags |= HIT_NO_ATTACK;
        entity->hit.flags |= HIT_NO_DAMAGE;
        entity->state = MINOTAUR_AXE_HIT_BOX_STATE_WAIT;
        break;
    case MINOTAUR_AXE_HIT_BOX_STATE_WAIT:
        if (parent->state == MINOTAUR_SKILL_STATE_SWING)
        {
            entity->hit.flags &= ~HIT_NO_ATTACK;
            entity->state++;
        }
        break;
    case MINOTAUR_AXE_HIT_BOX_STATE_ACTIVE:
        if (parent->state == MINOTAUR_SKILL_STATE_SHRINK)
            entity->hit.flags |= HIT_NO_ATTACK;
        break;
    }
    angle = SKILL_RED_MINOTAUR_ANGLE(parent);
    angle2 = angle - ANGLE_90;
    dx = Sin(angle) * 80;
    dy = Sin(angle2) * 80;
    entity->posX.whole = parent->posX.whole + dx;
    entity->posY.whole = parent->posY.whole + dy;
    dy = ABS(Q16_TO_INT(dy));
    if (parent->ext.skillRedMinotaur.scale > 0xFFFF)
    {
        if (entity->posY.part16.integer < -dy || entity->posY.part16.integer > dy + 0xA0)
            parent->hidden = 1;
        else
            parent->hidden = 0;
    }
}

/**
 * @brief 269BC | Red Minotaur red soul: an affine axe (graphics set 5, frame 0)
 * at the caster (0 / -0x1A) with the orbiting hit box
 * SkillRedMinotaurHitBoxUpdate; songs 0x1A0 and 0xCF. Angle ENTITY_HALF_510
 * starts at 0x4000 with turn speed mp = -0x800 and acceleration swingAccel = 0x40
 * (all mirrored when flipped); the scale grows by 0x2000 up to 0x20000,
 * the swing lasts 0x50 frames, then it decelerates by 2 * swingAccel while
 * shrinking.
 */
void SkillRedMinotaurUse(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *parent = entity->ext.redSoul.owner;
    struct EwramData_EntityData *child;
    u16 slot;

    switch (entity->state)
    {
    case MINOTAUR_SKILL_STATE_INIT:
        Skill_LoadGraphicsSet(entity, 0, 5);
        entity->animFrame = 0;
        slot = ObjAffine_Alloc(0);
        if ((s16)slot < 0)
        {
            gEwramData->playerState.activeRedSoulEntities[entity->ext.redSoul.slot] = NULL;
            EntityDelete(entity);
            return;
        }
        child = RedSoul_CreateEntity(entity, SkillRedMinotaurHitBoxUpdate);
        if (child == NULL)
        {
            ObjAffine_Free(entity->affineIndex);
            gEwramData->playerState.activeRedSoulEntities[entity->ext.redSoul.slot] = child;
            EntityDelete(entity);
            return;
        }
        entity->drawFunc = Sprite_DrawEntity;
        entity->spriteLayer = 0xD;
        entity->affineIndex = slot;
        entity->affine = 1;
        entity->doubleSize = 1;
        Entity_PlaceRelativeToWide(entity, parent, 0, -0x1A);
        entity->scrollWithBg = 1;
        entity->state++;
        SKILL_RED_MINOTAUR_ANGLE(entity) = 0x4000;
        SKILL_RED_MINOTAUR_SWING_SPEED(entity) = 0xF800;
        entity->ext.skillRedMinotaur.swingAccel = 0x40;
        if (entity->flipX)
        {
            SKILL_RED_MINOTAUR_ANGLE(entity) = -SKILL_RED_MINOTAUR_ANGLE(entity);
            SKILL_RED_MINOTAUR_SWING_SPEED(entity) = -SKILL_RED_MINOTAUR_SWING_SPEED(entity);
            entity->ext.skillRedMinotaur.swingAccel = -entity->ext.skillRedMinotaur.swingAccel;
        }
        entity->timer = 0x50;
        gEwramData->playerState.nbrActiveRedSoulEntities++;
        PlaySong(0x1A0);
        PlaySong(0xCF);
    case MINOTAUR_SKILL_STATE_GROW:
        if (entity->ext.skillRedMinotaur.scale <= 0x1FFFF)
            entity->ext.skillRedMinotaur.scale += 0x2000;
        else
            entity->state = MINOTAUR_SKILL_STATE_SWING;
    case MINOTAUR_SKILL_STATE_SWING:
        SKILL_RED_MINOTAUR_ANGLE(entity) += SKILL_RED_MINOTAUR_SWING_SPEED(entity);
        SKILL_RED_MINOTAUR_SWING_SPEED(entity) += entity->ext.skillRedMinotaur.swingAccel;
        if (entity->timer != 0)
            entity->timer--;
        else
            entity->state = MINOTAUR_SKILL_STATE_SHRINK;
        break;
    case MINOTAUR_SKILL_STATE_SHRINK:
        SKILL_RED_MINOTAUR_ANGLE(entity) += SKILL_RED_MINOTAUR_SWING_SPEED(entity);
        SKILL_RED_MINOTAUR_SWING_SPEED(entity) -= entity->ext.skillRedMinotaur.swingAccel * 2;
        if (entity->ext.skillRedMinotaur.scale > 0)
            entity->ext.skillRedMinotaur.scale -= 0x2000;
        else
            entity->state = MINOTAUR_SKILL_STATE_END;
        break;
    case MINOTAUR_SKILL_STATE_END:
        ObjAffine_Free(entity->affineIndex);
        gEwramData->playerState.activeRedSoulEntities[entity->ext.redSoul.slot] = NULL;
        gEwramData->playerState.nbrActiveRedSoulEntities--;
        EntityDelete(entity);
        return;
    }
    if (EntityIsOutsideScreen(entity, 4) || !entity->roomActive)
    {
        entity->roomActive = 1;
        entity->state = MINOTAUR_SKILL_STATE_END;
        entity->hidden = 1;
    }
    ObjAffine_Set(SKILL_RED_MINOTAUR_ANGLE(entity), entity->ext.skillRedMinotaur.scale, entity->ext.skillRedMinotaur.scale, entity->flipX, 0, entity->affineIndex);
}

/**
 * @brief 26C54 | Bat red soul: graphics set 3, animation 0, layer 0xD,
 * placed at the caster (0 / -0x1A), Hit_SetTimerOverride(1, 15), box slot 5 (no
 * callback), song 0xE2; then animate with the current frame's hit box until
 * the animation ends, then free the red soul slot.
 */
void SkillBatUse(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *parent = entity->ext.redSoul.owner;

    if (entity->state == OBJ_STATE_INIT)
    {
        Skill_LoadGraphicsSet(entity, 0, 3);
        Anim_StartIndexed(entity, 0, 0, 0);
        entity->drawFunc = Sprite_DrawEntity;
        entity->spriteLayer = 0xD;
        Entity_PlaceRelativeToWide(entity, parent, 0, -0x1A);
        entity->scrollWithBg = 1;
        entity->state++;
        Hit_SetTimerOverride(1, 15);
        Hit_Enable(entity, 5, 0, 0);
        entity->hit.flags |= HIT_NO_DAMAGE;
        entity->hit.flags |= HIT_NO_ATTACK;
        PlaySong(0xE2);
        gEwramData->playerState.nbrActiveRedSoulEntities++;
    }
    entity->roomActive = 1;
    if (Anim_Update(entity) == 3)
    {
        gEwramData->playerState.activeRedSoulEntities[entity->ext.redSoul.slot] = NULL;
        gEwramData->playerState.nbrActiveRedSoulEntities--;
        EntityDelete(entity);
        return;
    }
    Skill_SetFrameHitBox(entity);
}

/**
 * @brief Child of SkillMermanUse: projectile (graphics set 0, animation 6,
 * box 0x1010F8F8) accelerating horizontally for 16 updates and dropping
 * one falling spark, then moving without its box until off screen.
 */
void SkillMermanProjectileUpdate(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *child;

    entity->roomActive = 1;
    switch (entity->state)
    {
    case MERMAN_PROJECTILE_STATE_INIT:
        Skill_LoadGraphicsSet(entity, 0, 0);
        Anim_StartIndexed(entity, 6, 0, 1);
        entity->drawFunc = Sprite_DrawEntity;
        entity->spriteLayer = 0xD;
        Hit_Enable(entity, 5, 0, 0);
        HitBox_SetAttackRaw(entity, HITBOX(-8, -8, 16, 16));
        entity->hit.flags |= HIT_NO_DAMAGE;
        entity->timer = 0x10;
        entity->state++;
    case MERMAN_PROJECTILE_STATE_FLY:
        EntityAccelerateAndMoveX(entity, 0x80000);
        if (entity->timer != 0)
        {
            if (entity->timer == entity->subState)
            {
                child = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, SkillMermanDropletUpdate);
                if (child != NULL)
                {
                    child->scrollWithBg = 1;
                    child->posX.whole = entity->posX.whole;
                    child->posY.whole = entity->posY.whole;
                    child->velX.whole = entity->velX.whole;
                    child->velY.whole = ((RandomNumberGenerator() & 0xF) << 14) - 0x38000;
                    child->accelY.whole = Q16(0.125);
                }
            }
            entity->timer--;
            break;
        }
        entity->hit.flags |= HIT_NO_ATTACK;
        entity->state = MERMAN_PROJECTILE_STATE_FALL;
    case MERMAN_PROJECTILE_STATE_FALL:
        EntityAccelerateAndMove(entity, 0x80000);
        break;
    case MERMAN_PROJECTILE_STATE_END:
        gEwramData->playerState.activeRedSoulEntities[entity->ext.redSoul.slot] = NULL;
        gEwramData->playerState.nbrActiveRedSoulEntities--;
        EntityDelete(entity);
        return;
    }
    if (EntityIsOutsideScreen(entity, 3) || !entity->roomActive)
    {
        entity->roomActive = 1;
        entity->state = MERMAN_PROJECTILE_STATE_END;
        entity->hidden = 1;
    }
    Anim_Update(entity);
}

static inline void FreeRedSoul(struct EwramData_EntityData *entity)
{
    gEwramData->playerState.activeRedSoulEntities[entity->ext.redSoul.slot] = NULL;
    gEwramData->playerState.nbrActiveRedSoulEntities--;
    EntityDelete(entity);
}

/**
 * @brief 26F74 | Merman red soul: graphics set 0, animation 0, layer 0xD,
 * Hit_SetTimerOverride(1, 30), placed at the caster (6 / -0x1A), song 0xED;
 * spawns five SkillMermanProjectileUpdate projectiles with speeds 1..5 px
 * (mirrored with the caster), accelX = -velX / 128, gravity 0x2000 and spark
 * frame i + 2; then follows the caster (0 / -0x1A) until its animation ends.
 */
void SkillMermanUse(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *parent = entity->ext.redSoul.owner;
    struct EwramData_EntityData *child;
    s32 i;

    entity->roomActive = 1;
    switch (entity->state)
    {
    case SKILL_STATE_INIT:
        Skill_LoadGraphicsSet(entity, 0, 0);
        Anim_StartIndexed(entity, 0, 0, 0);
        entity->drawFunc = Sprite_DrawEntity;
        entity->spriteLayer = 0xD;
        entity->scrollWithBg = 1;
        Hit_SetTimerOverride(1, 30);
        Entity_PlaceRelativeToWide(entity, parent, 6, -0x1A);
        PlaySong(0xED);
        gEwramData->playerState.nbrActiveRedSoulEntities++;
        entity->state++;
        for (i = 0; i <= 4; i++)
        {
            child = RedSoul_CreateEntity(entity, SkillMermanProjectileUpdate);
            if (child == NULL)
                continue;
            child->posX.whole = entity->posX.whole;
            child->posY.whole = entity->posY.whole;
            child->velX.whole = (i + 1) << 16;
            child->accelY.whole = Q16(0.125);
            child->flipX = entity->flipX;
            if (child->flipX)
                child->velX.whole = -child->velX.whole;
            child->accelX.whole = -child->velX.whole / 128;
            child->subState = i + 2;
        }
    case SKILL_STATE_ACTIVE:
        Entity_PlaceRelativeToWide(entity, parent, 0, -0x1A);
        break;
    case SKILL_STATE_END:
        FreeRedSoul(entity);
        return;
    }
    if (Anim_Update(entity) == 3)
        FreeRedSoul(entity);
}

/**
 * @brief Child of SkillDiscArmorUse: affine sprite (graphics set 7, frame 2)
 * at the owner target point, moving along the owner angle and drawn
 * rotated by it and stretched by the owner distance (at most 64 px).
 * Ends with owner state 2; the scale is uninitialised outside SKILL_STATE_ACTIVE.
 */
void SkillDiscArmorScaledSpriteUpdate(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *parent = entity->ext.redSoul.owner;
    s32 scale;
    u16 slot;
    s32 dx, dy, d;

    entity->roomActive = 1;
    switch (entity->state)
    {
    case SKILL_STATE_INIT:
        Skill_LoadGraphicsSet(entity, 0, 7);
        slot = ObjAffine_Alloc(0);
        if ((s16)slot < 0)
        {
            gEwramData->playerState.activeRedSoulEntities[entity->ext.redSoul.slot] = NULL;
            gEwramData->playerState.nbrActiveRedSoulEntities--;
            EntityDelete(entity);
            return;
        }
        entity->animFrame = 2;
        entity->drawFunc = Entity_DrawWithVelocityCopies;
        entity->spriteLayer = 0xD;
        entity->affineIndex = slot;
        entity->affine = 1;
        entity->flipX = parent->flipX ? 1 : 0;
        entity->state = SKILL_STATE_ACTIVE;
    case SKILL_STATE_ACTIVE:
        entity->posX.whole = parent->accelX.whole;
        entity->posY.whole = parent->accelY.whole;
        dx = (entity->posX.whole - parent->posX.whole) >> 16;
        dx *= dx;
        dy = (entity->posY.whole - parent->posY.whole) >> 16;
        dy *= dy;
        d = Sqrt(dx + dy) << 16;
        if (d > 0x400000)
            d = 0x400000;
        scale = (d >> 1) / 32;
        entity->velX.whole = Cos(SKILL_DISC_ARMOR_ANGLE(parent)) << 5;
        entity->velY.whole = Sin(SKILL_DISC_ARMOR_ANGLE(parent)) << 5;
        entity->velX.whole = entity->velX.whole / 0x10000 * scale;
        entity->velY.whole = entity->velY.whole / 0x10000 * scale;
        if (parent->state != 2)
            break;
    case SKILL_STATE_END:
        ObjAffine_Free(entity->affineIndex);
        gEwramData->playerState.activeRedSoulEntities[entity->ext.redSoul.slot] = NULL;
        gEwramData->playerState.nbrActiveRedSoulEntities--;
        EntityDelete(entity);
        return;
    }
    ObjAffine_Set(SKILL_DISC_ARMOR_ANGLE(parent), scale, 0x10000, entity->flipX, 0, entity->affineIndex);
}

/**
 * @brief 27340 | Disc Armor red soul: affine disc (graphics set 7, frame 1,
 * layer 0xD, box 0x2020F0F0 in slot 5, Hit_SetTimerOverride(1, 10), song 0xD4)
 * with the SkillDiscArmorScaledSpriteUpdate trail. For 27 frames it circles a
 * point 0x18 px above the caster: angle ENTITY_HALF_510 from 0x2000 (0x6000
 * flipped) turning by mp = -0x276 (mirrored), radius radius = 60 * sin(timer *
 * 1260) px; it spins by spawnParam0 += 0x1B00 and is scaled by the same sine
 * (scale).
 */
void SkillDiscArmorUse(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *parent = entity->ext.redSoul.owner;
    u16 slot;
    s32 dx, dy;
    s32 rot;

    entity->roomActive = 1;
    switch (entity->state)
    {
    case SKILL_STATE_INIT:
        Skill_LoadGraphicsSet(entity, 0, 7);
        entity->animFrame = 1;
        slot = ObjAffine_Alloc(0);
        if ((s16)slot < 0)
        {
            gEwramData->playerState.activeRedSoulEntities[entity->ext.redSoul.slot] = NULL;
            EntityDelete(entity);
            return;
        }
        entity->scrollWithBg = 1;
        entity->drawFunc = Sprite_DrawEntity;
        entity->spriteLayer = 0xD;
        entity->affineIndex = slot;
        entity->affine = 1;
        entity->flipX = parent->flipX ? 1 : 0;
        SKILL_DISC_ARMOR_ANGLE(entity) = 0x2000;
        SKILL_DISC_ARMOR_TURN(entity) = -0x276;
        if (entity->flipX)
        {
            SKILL_DISC_ARMOR_ANGLE(entity) = 0x6000;
            SKILL_DISC_ARMOR_TURN(entity) = -SKILL_DISC_ARMOR_TURN(entity);
        }
        Hit_SetTimerOverride(1, 10);
        Hit_Enable(entity, 5, 0, 0);
        HitBox_SetAttackRaw(entity, HITBOX(-16, -16, 32, 32));
        entity->hit.flags |= HIT_NO_DAMAGE;
        entity->timer = 0x1A;
        entity->state = SKILL_STATE_ACTIVE;
        PlaySong(0xD4);
        gEwramData->playerState.nbrActiveRedSoulEntities++;
        RedSoul_CreateEntity(entity, SkillDiscArmorScaledSpriteUpdate);
    case SKILL_STATE_ACTIVE:
        entity->accelX.whole = parent->posX.whole;
        entity->accelY.whole = parent->posY.whole - 0x180000;
        entity->ext.skillDiscArmor.radius = Q16_TO_INT(Sin(entity->timer * 1260) * 60);
        SKILL_DISC_ARMOR_ANGLE(entity) += SKILL_DISC_ARMOR_TURN(entity);
        entity->spawnParam0 += 0x1B00;
        dx = entity->ext.skillDiscArmor.radius * Cos(SKILL_DISC_ARMOR_ANGLE(entity));
        dy = entity->ext.skillDiscArmor.radius * Sin(SKILL_DISC_ARMOR_ANGLE(entity));
        entity->posX.whole = entity->accelX.whole + dx;
        entity->posY.whole = entity->accelY.whole + dy;
        if (entity->timer != 0)
            entity->timer--;
        else
            entity->state = SKILL_STATE_END;
        break;
    case SKILL_STATE_END:
        ObjAffine_Free(entity->affineIndex);
        gEwramData->playerState.activeRedSoulEntities[entity->ext.redSoul.slot] = NULL;
        gEwramData->playerState.nbrActiveRedSoulEntities--;
        EntityDelete(entity);
        return;
    }
    entity->ext.skillDiscArmor.scale = Sin(entity->timer * 1260);
    rot = entity->spawnParam0;
    if (entity->flipX)
        rot = -rot;
    ObjAffine_Set(rot, entity->ext.skillDiscArmor.scale, entity->ext.skillDiscArmor.scale, entity->flipX, 0, entity->affineIndex);
}

/**
 * @brief 27608 | Werejaguar / Weretiger red soul: graphics set 8 with the
 * animation in param, layer 0xE, Hit_SetTimerOverride(1, 15), box slot 5 (no
 * callback), song 0xEB; follows the caster with the current frame's hit box
 * while the caster has RED_SOUL without HURT, until the animation ends.
 */
void Skill_Werejaguar_Weretiger_Use(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *parent = entity->ext.redSoul.owner;

    entity->roomActive = 1;
    switch (entity->state)
    {
    case SKILL_STATE_INIT:
        Skill_LoadGraphicsSet(entity, 0, 8);
        Anim_StartIndexed(entity, entity->ext.redSoul.param, 0, 0);
        entity->spriteLayer = 0xE;
        entity->drawFunc = Sprite_DrawEntity;
        entity->scrollWithBg = 1;
        Hit_SetTimerOverride(1, 15);
        Hit_Enable(entity, 5, 0, 0);
        entity->hit.flags = (entity->hit.flags | HIT_NO_DAMAGE) & ~HIT_NO_ATTACK;
        gEwramData->playerState.nbrActiveRedSoulEntities++;
        PlaySong(0xEB);
        entity->state = SKILL_STATE_ACTIVE;
    case SKILL_STATE_ACTIVE:
        Entity_PlaceRelativeToWide(entity, parent, 0, 0);
        if ((parent->ext.player.actionFlags & (PLAYER_ACTION_HURT | PLAYER_ACTION_RED_SOUL)) == PLAYER_ACTION_RED_SOUL)
            break;
    case SKILL_STATE_END:
        gEwramData->playerState.activeRedSoulEntities[entity->ext.redSoul.slot] = NULL;
        gEwramData->playerState.nbrActiveRedSoulEntities--;
        EntityDelete(entity);
        return;
    }
    if (Anim_Update(entity) == 3)
    {
        gEwramData->playerState.activeRedSoulEntities[entity->ext.redSoul.slot] = NULL;
        gEwramData->playerState.nbrActiveRedSoulEntities--;
        EntityDelete(entity);
        return;
    }
    Skill_SetFrameHitBox(entity);
}

/**
 * @brief 277B0 | Lightning Doll red soul: graphics set 9, animation 0,
 * layer 0xE, Hit_SetTimerOverride(1, 10), box slot 5, random vertical flip, placed
 * at the caster (0x10 / -0x1C) with the caster's facing kept in stage;
 * song 0x1A2 or 0x1A9 (Player_IsBossTargetLowHp) and 0xE9. Follows the caster while
 * PLAYER_ACTION_RED_SOUL is set during the first frames, then the box width
 * (timer, from 0x10) grows by 8 per frame; on frame 8 the palette
 * sSkillLightningDollPalette is loaded once. Ends with the animation or off screen.
 */
void SkillLightningDollUse(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *parent = entity->ext.redSoul.owner;

    entity->roomActive = 1;
    switch (entity->state)
    {
    case OBJ_STATE_INIT:
        Skill_LoadGraphicsSet(entity, 0, 9);
        Anim_StartIndexed(entity, 0, 0, 0);
        entity->spriteLayer = 0xE;
        entity->drawFunc = Sprite_DrawEntity;
        entity->scrollWithBg = 1;
        Hit_SetTimerOverride(1, 10);
        Hit_Enable(entity, 5, 0, 0);
        entity->hit.flags |= HIT_NO_DAMAGE;
        entity->flipY = RandomNumberGenerator() & 1;
        Entity_PlaceRelativeToWide(entity, parent, 0x10, -0x1C);
        entity->stage = parent->flipX;
        entity->timer = 0x10;
        gEwramData->playerState.nbrActiveRedSoulEntities++;
        if (Player_IsBossTargetLowHp())
            PlaySong(0x1A2);
        else
            PlaySong(0x1A9);
        PlaySong(0xE9);
        entity->state = OBJ_STATE_ACTIVE;
    case OBJ_STATE_ACTIVE:
        if (entity->animStep > 3 && (s8)entity->timer >= 0)
            entity->timer += 8;
        if (entity->animStep <= 3 && (parent->ext.player.actionFlags & PLAYER_ACTION_RED_SOUL))
            Entity_PlaceRelativeToWide(entity, parent, 0x10, -0x1C);
        entity->flipX = entity->stage;
        HitBox_SetAttackRaw(entity, (entity->timer << 16) + 0x2000F000);
        if (entity->subState == 0 && entity->animStep == 8)
        {
            ObjPalette_LoadRange(sSkillLightningDollPalette, 1, 1, 2);
            entity->subState = 1;
        }
        if (Anim_Update(entity) == 3)
        {
            gEwramData->playerState.activeRedSoulEntities[entity->ext.redSoul.slot] = NULL;
            gEwramData->playerState.nbrActiveRedSoulEntities--;
            EntityDelete(entity);
            return;
        }
    }
    if (EntityIsOutsideScreen(entity, 2) || !entity->roomActive)
    {
        entity->roomActive = 1;
        gEwramData->playerState.activeRedSoulEntities[entity->ext.redSoul.slot] = NULL;
        gEwramData->playerState.nbrActiveRedSoulEntities--;
        EntityDelete(entity);
    }
}

/**
 * @brief 27A04 | Altair red soul: graphics set 10, animation 1, layer 0xD,
 * Hit_SetTimerOverride(1, 30), placed at the caster (0x14 / -0x1A) facing the
 * other way, velX -0x28000 (mirrored), box 0x1020F8F0 in slot 5 disabled, song
 * 0xD6. When the animation ends (ANIM_FLAG_FINISHED) it switches to animation 2
 * with blinking palette (2 / 4), then to the looping animation 0 with the box
 * enabled, flying off at 0x80000 acceleration (song 0xEE on frame 2).
 */
void SkillAltairUse(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *parent = entity->ext.redSoul.owner;
    s32 state;
    s32 timer;

    entity->roomActive = 1;
    state = entity->state;
    switch (state)
    {
    case ALTAIR_SKILL_STATE_INIT:
        Skill_LoadGraphicsSet(entity, 0, 10);
        Anim_StartIndexed(entity, 1, 0, 0);
        entity->spriteLayer = 0xD;
        entity->drawFunc = Sprite_DrawEntity;
        Hit_SetTimerOverride(1, 30);
        Entity_PlaceRelativeToWide(entity, parent, 0x14, -0x1A);
        entity->flipX ^= 1;
        entity->velX.whole = -Q16(2.5);
        if (entity->flipX)
            entity->velX.whole = -entity->velX.whole;
        entity->scrollWithBg = 1;
        entity->state = ALTAIR_SKILL_STATE_APPEAR;
        Hit_Enable(entity, 5, 0, 0);
        HitBox_SetAttackRaw(entity, HITBOX(-16, -8, 32, 16));
        entity->hit.flags |= HIT_NO_DAMAGE;
        entity->hit.flags |= HIT_NO_ATTACK;
        gEwramData->playerState.nbrActiveRedSoulEntities++;
        PlaySong(0xD6);
    case ALTAIR_SKILL_STATE_APPEAR:
        if (entity->animFlags & ANIM_FLAG_FINISHED)
        {
            entity->palette = 4;
            Anim_StartIndexed(entity, 2, 0, 0);
            entity->state = ALTAIR_SKILL_STATE_FLASH;
        }
        break;
    case ALTAIR_SKILL_STATE_FLASH:
        timer = entity->timer + 1;
        entity->timer = timer;
        if (timer & state) /* state == 2 here */
            entity->palette = 2;
        else
            entity->palette = 4;
        if (entity->animFlags & ANIM_FLAG_FINISHED)
        {
            entity->palette = 2;
            Anim_StartIndexed(entity, 0, 0, 1);
            entity->state = ALTAIR_SKILL_STATE_FLY;
            entity->hit.flags &= ~HIT_NO_ATTACK;
        }
        break;
    case ALTAIR_SKILL_STATE_FLY:
        EntityAccelerateAndMoveX(entity, 0x80000);
        if (entity->animStep == 2 && entity->animTimer == 0)
            PlaySong(0xEE);
        break;
    }
    if (EntityIsOutsideScreen(entity, 2) || !entity->roomActive)
    {
        entity->roomActive = 1;
        gEwramData->playerState.activeRedSoulEntities[entity->ext.redSoul.slot] = NULL;
        gEwramData->playerState.nbrActiveRedSoulEntities--;
        EntityDelete(entity);
        return;
    }
    Anim_Update(entity);
}

static inline struct EwramData_EntityData *NearestTarget(struct EwramData_EntityData *entity)
{
    u32 bestDistance = -1;
    struct EwramData_EntityData *best = NULL;
    struct EwramData_EntityData *selected = gEwramData->playerState.selectedTarget;
    s32 i;
    if (selected != NULL)
        return selected;
    for (i = 0; i < 4; i++)
    {
        struct EwramData_EntityData *target = gEwramData->playerState.trackedEntities[i];
        if (target != NULL)
        {
            s32 dx = (s16)target->posX.part16.integer - (s16)entity->posX.part16.integer;
            s32 dy = target->posY.part16.integer - entity->posY.part16.integer;
            u32 distance = dx * dx + dy * dy;
            if (bestDistance > distance)
            {
                bestDistance = distance;
                best = target;
            }
        }
    }
    return best;
}

void SkillKillerFishUse(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *parent = entity->ext.redSoul.owner;
    s32 r;

    entity->roomActive = 1;
    switch (entity->state)
    {
    case KILLER_FISH_SKILL_STATE_INIT:
        Skill_LoadGraphicsSet(entity, 0, 11);
        Anim_StartIndexed(entity, 1, 0, 0);
        entity->spriteLayer = 0xD;
        entity->drawFunc = Sprite_DrawEntity;
        Hit_SetTimerOverride(1, 30);
        Entity_PlaceRelativeToWide(entity, parent, 0x14, -0xC);
        entity->flipX ^= 1;
    {
        entity->velX.whole = -Q16(2.5);
        if (entity->flipX)
            entity->velX.whole = -entity->velX.whole;
    }
        entity->scrollWithBg = 1;
        entity->state = KILLER_FISH_SKILL_STATE_APPEAR;
        Hit_Enable(entity, 5, 0, 0);
        HitBox_SetAttackRaw(entity, HITBOX(-24, -16, 48, 32));
        entity->hit.flags |= HIT_NO_DAMAGE;
        entity->hit.flags |= HIT_NO_ATTACK;
        PlaySong(0x19C);
        gEwramData->playerState.nbrActiveRedSoulEntities++;
    case KILLER_FISH_SKILL_STATE_APPEAR:
        if (!(entity->animFlags & ANIM_FLAG_FINISHED))
            break;
    {
        s16 x = GetEntityRoomXPositionInteger(entity);
        s16 y = GetEntityRoomYPositionInteger(entity);
        if (Collision_IsPointSolid(x, y) || Collision_IsPointSolid(x, y - 0x10))
        {
            struct EwramData_EntityData *target = NearestTarget(entity);
            if (target != NULL)
            {
                s32 ady;
                r = target->posY.whole - entity->posY.whole;
                ady = r;
                if (r < 0)
                    ady = -r;
                if (ady > 0x200000)
                {
                    s32 q = r;
                    if (r < 0)
                        q += 127;
                    entity->velY.whole = q >> 7;
                    entity->accelY.whole = entity->velY.whole / 128;
                }
            }
            entity->hit.flags &= ~HIT_NO_ATTACK;
            entity->state = KILLER_FISH_SKILL_STATE_SWIM;
            PlaySong(0xDA);
        }
        else
        {
            entity->velX.whole /= 2;
            entity->velY.whole = -Q16(3.5);
            entity->accelY.whole = Q16(0.125);
            entity->flipY = 1;
            entity->state = KILLER_FISH_SKILL_STATE_FLY;
            entity->drawSkip = 1;
            PlaySong(0x1AD);
            PlaySong(0xDB);
        }
    }
        Anim_StartIndexed(entity, 0, 0, 1);
        break;
    case KILLER_FISH_SKILL_STATE_FLY:
        EntityAccelerateAndMove(entity, 0x80000);
        entity->timer++;
        if ((entity->timer & 3) == 0)
        Effect_SpawnShared(entity->posX.whole + RandomSpread(0x80000), entity->posY.whole + RandomSpread(0x80000), 0, 7);
        break;
    case KILLER_FISH_SKILL_STATE_SWIM:
    {
        r = Entity_MoveAndCollide(entity, 0x80000, -0x70000, 1, 0x30000);
        if (r & 3)
        {
            Effect_SpawnShared(entity->posX.whole, entity->posY.whole, 0, 7);
            entity->state = KILLER_FISH_SKILL_STATE_END;
        }
        if (!(r & 0x80))
        {
            entity->posY.part16.integer += Collision_FindWaterSurfaceOffset((s16)entity->posX.part16.integer, (s16)entity->posY.part16.integer - 7);
            entity->velY.whole = 0;
            entity->accelY.whole = 0x400;
        }
    }
        break;
    case KILLER_FISH_SKILL_STATE_END:
        gEwramData->playerState.activeRedSoulEntities[entity->ext.redSoul.slot] = NULL;
        gEwramData->playerState.nbrActiveRedSoulEntities--;
        EntityDelete(entity);
        return;
    }
    if (EntityIsOutsideScreen(entity, 4) || !entity->roomActive)
    {
        entity->roomActive = 1;
        entity->state = KILLER_FISH_SKILL_STATE_END;
        entity->hidden = 1;
    }
    Anim_Update(entity);
}

/* SkillNeedlesDraw. */
struct Unk_08028018 {
    s16 radius;
    s16 angle;
};

/* Four (radius 8.8, angle) pairs at entity offset 0x20 (0x504..basePalette);
 * addressed from the start of ext + 0x10 like the original. */
struct Unk_08028018_Block {
    u8 pad_0[0x10];
    struct Unk_08028018 parts[4];
};

/**
 * @brief Draw callback set by SkillNeedlesUse: draw once unless
 * ext.skillNeedles.spread is set; otherwise draw up to four copies on circles
 * around the entity, alternating halves by timer parity, with animFrame set to
 * the index.
 */
void SkillNeedlesDraw(struct EwramData_EntityData *entity)
{
    s32 x, y;
    s32 i;
    struct Unk_08028018_Block *block;

    if ((u8)entity->ext.skillNeedles.spread == 0)
    {
        Sprite_Draw(entity);
        return;
    }
    x = entity->posX.whole;
    y = entity->posY.whole;
    block = (struct Unk_08028018_Block *)&entity->ext;
    for (i = 0; i <= 3; i++)
    {
        if ((entity->timer & 1) != (i & 1))
        {
            s32 r = block->parts[i].radius / 256;
            s32 a = block->parts[i].angle;
            entity->posX.whole = r * Cos(a) + x;
            entity->posY.whole = r * Sin(a) + y;
            entity->animFrame = i;
            Sprite_Draw(entity);
        }
    }
    entity->posX.whole = x;
    entity->posY.whole = y;
}

/**
 * @brief 280B0 | Needles red soul: graphics set 12, animation 0, layer 0xD,
 * drawn by SkillNeedlesDraw, at the caster (0x14 / -0x1A), box 0x1010F8F8 in
 * slot 5 with SoulAttack_MarkHit on hit, Hit_SetTimerOverride(1, 15), song
 * 0xE0. On a hit or after 128 frames it bursts (song 0xD7, Effect_SpawnShared
 * flame): hops up with a random velY and gravity 0x2000 while four needles
 * spread out at angles 0xF000 + i * 0x3333 (+ random), radius growing by timer
 * * 32 for 33 frames.
 */
void SkillNeedlesUse(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *parent = entity->ext.redSoul.owner;
    struct Unk_08028018_Block *block;
    s32 i;
    s32 angle;

    entity->roomActive = 1;
    switch (entity->state)
    {
    case NEEDLES_SKILL_STATE_INIT:
        Skill_LoadGraphicsSet(entity, 0, 12);
        Anim_StartIndexed(entity, 0, 0, 1);
        entity->spriteLayer = 0xD;
        entity->drawFunc = SkillNeedlesDraw;
        Hit_SetTimerOverride(1, 15);
        Entity_PlaceRelativeToWide(entity, parent, 0x14, -0x1A);
        entity->scrollWithBg = 1;
        Hit_Enable(entity, 5, SoulAttack_MarkHit, 0);
        HitBox_SetAttackRaw(entity, HITBOX(-8, -8, 16, 16));
        entity->hit.flags |= HIT_NO_DAMAGE;
        entity->timer = 0x80;
        gEwramData->playerState.nbrActiveRedSoulEntities++;
        PlaySong(0xE0);
        entity->state = NEEDLES_SKILL_STATE_HOLD;
    case NEEDLES_SKILL_STATE_HOLD:
        Anim_Update(entity);
        if (--entity->timer == 0)
            entity->ext.redSoul.hit = 1;
        if ((u8)entity->ext.redSoul.hit == 0)
            break;
        entity->velY.whole = -0x10000 - (RandomNumberGenerator() & 0x7FFF);
        entity->accelY.whole = Q16(0.125);
        Effect_SpawnShared(entity->posX.whole, entity->posY.whole, 0xF, 7);
        block = (struct Unk_08028018_Block *)&entity->ext;
        for (i = 0, angle = 0; i <= 3; i++)
        {
            block->parts[i].radius = 0;
            block->parts[i].angle = angle + 0xF000 + (RandomNumberGenerator() & 0x3FF);
            angle += 0x3333;
        }
        PlaySong(0xD7);
        entity->timer = 0x20;
        entity->state = NEEDLES_SKILL_STATE_BURST;
        break;
    case NEEDLES_SKILL_STATE_BURST:
        EntityAccelerateAndMoveY(entity, 0x80000);
        block = (struct Unk_08028018_Block *)&entity->ext;
        for (i = 0; i <= 3; i++)
            block->parts[i].radius += entity->timer << 5;
        if (entity->timer != 0)
        {
            entity->timer--;
            break;
        }
    case NEEDLES_SKILL_STATE_END:
        gEwramData->playerState.activeRedSoulEntities[entity->ext.redSoul.slot] = NULL;
        gEwramData->playerState.nbrActiveRedSoulEntities--;
        EntityDelete(entity);
        break;
    }
    if (EntityIsOutsideScreen(entity, 3) || !entity->roomActive)
    {
        entity->roomActive = 1;
        entity->state = NEEDLES_SKILL_STATE_END;
    }
}

/**
 * @brief 282DC | Dryad red soul: a seed (graphics set 13, frame 0, layer 0xD)
 * thrown from the caster (0x14 / -0x1A) with velX 0x10000 (mirrored), velY
 * -0x20000 and gravity 0x2000, box 0x0202FFFF in slot 5 with
 * RedSoul_AnchorToHitTargetTimed on hit (linked entity in anchor),
 * Hit_SetTimerOverride(1, 20), song 0xE5. After a hit it plays animation 0
 * (song 0xD5 and Player_RestoreHP(8) on the first frame) for up to 21 frames
 * while the link holds and the target keeps its box, then stays 16 frames with
 * drawSkip set.
 */
void SkillDryadUse(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *parent = entity->ext.redSoul.owner;
    struct EwramData_EntityData *link;
    struct EwramData_EntityData *target;
    s32 r;

    switch (entity->state)
    {
    case DRYAD_SKILL_STATE_INIT:
        Skill_LoadGraphicsSet(entity, 0, 13);
        entity->animFrame = 0;
        entity->spriteLayer = 0xD;
        entity->drawFunc = Sprite_DrawEntity;
        entity->scrollWithBg = 1;
        entity->roomActive = 1;
        Hit_SetTimerOverride(1, 20);
        Hit_Enable(entity, 5, RedSoul_AnchorToHitTargetTimed, 0);
        HitBox_SetAttackRaw(entity, HITBOX(-1, -1, 2, 2));
        entity->hit.flags |= HIT_NO_DAMAGE;
        Entity_PlaceRelativeToWide(entity, parent, 0x14, -0x1A);
        entity->velY.whole = -Q16(2);
        entity->accelY.whole = Q16(0.125);
        entity->velX.whole = Q16(1);
        if (entity->flipX)
            entity->velX.whole = -entity->velX.whole;
        entity->state = DRYAD_SKILL_STATE_THROW;
        gEwramData->playerState.nbrActiveRedSoulEntities++;
        PlaySong(0xE5);
    case DRYAD_SKILL_STATE_THROW:
        EntityAccelerateAndMove(entity, 0x40000);
        if (entity->ext.redSoul.anchor == NULL)
            break;
        entity->state = DRYAD_SKILL_STATE_DRAIN;
        Anim_StartIndexed(entity, 0, 0, 0);
    case DRYAD_SKILL_STATE_DRAIN:
        link = entity->ext.redSoul.anchor;
        if (link != NULL)
        {
            if (link->ext.redSoulAnchor.targetDead != 0)
            {
                entity->state = DRYAD_SKILL_STATE_END;
                break;
            }
            target = link->ext.redSoulAnchor.target;
            if (entity->ext.redSoul.anchorTimer == 0)
            {
                PlaySong(0xD5);
                Player_RestoreHP(8);
            }
            if (entity->ext.redSoul.anchorTimer++ <= 0x14)
            {
                if (target->hit.flags & HIT_NO_DAMAGE)
                {
                    entity->state = DRYAD_SKILL_STATE_END;
                    break;
                }
            }
            else
            {
                entity->state = DRYAD_SKILL_STATE_END;
                break;
            }
        }
        r = Anim_Update(entity);
        if (r == 3)
        {
            entity->timer = 0x10;
            entity->state = r;
        }
        break;
    case DRYAD_SKILL_STATE_FADE:
        entity->drawSkip = 1;
        if (entity->timer != 0)
        {
            entity->timer--;
            break;
        }
    case DRYAD_SKILL_STATE_END:
        gEwramData->playerState.activeRedSoulEntities[entity->ext.redSoul.slot] = NULL;
        gEwramData->playerState.nbrActiveRedSoulEntities--;
        EntityDelete(entity);
        return;
    }
    if (EntityIsOutsideScreen(entity, 4) || !entity->roomActive)
    {
        entity->roomActive = 1;
        entity->state = DRYAD_SKILL_STATE_END;
    }
}

/**
 * @brief 284FC | Werewolf red soul: graphics set 14, animation 0, layer 0xD at
 * the caster (0x14 / -0xA), needs Entity_DropToFloor; Hit_SetTimerOverride(1,
 * 12), box slot 5 (no callback), song 0xD9. Dashes with Entity_Walk (speed
 * 0x4000, probe sRedSoulWalkProbe) with the current frame's hit box until the
 * animation ends.
 */
void SkillWerewolfUse(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *parent = entity->ext.redSoul.owner;

    entity->roomActive = 1;
    switch (entity->state)
    {
    case OBJ_STATE_INIT:
        Skill_LoadGraphicsSet(entity, 0, 14);
        Anim_StartIndexed(entity, 0, 0, 0);
        entity->spriteLayer = 0xD;
        entity->drawFunc = Sprite_DrawEntity;
        entity->scrollWithBg = 1;
        gEwramData->playerState.nbrActiveRedSoulEntities++;
        Entity_PlaceRelativeToWide(entity, parent, 0x14, -0xA);
        if (Entity_DropToFloor(entity) == 0)
        {
            gEwramData->playerState.activeRedSoulEntities[entity->ext.redSoul.slot] = NULL;
            gEwramData->playerState.nbrActiveRedSoulEntities--;
            EntityDelete(entity);
            break;
        }
        Hit_SetTimerOverride(1, 12);
        Hit_Enable(entity, 5, 0, 0);
        entity->hit.flags = (entity->hit.flags | HIT_NO_DAMAGE) & ~HIT_NO_ATTACK;
        PlaySong(0xD9);
        entity->state = OBJ_STATE_ACTIVE;
    case OBJ_STATE_ACTIVE:
        Entity_Walk(entity, -0x4000, sRedSoulWalkProbe, 4);
        if (Anim_Update(entity) == 3)
        {
            gEwramData->playerState.activeRedSoulEntities[entity->ext.redSoul.slot] = NULL;
            gEwramData->playerState.nbrActiveRedSoulEntities--;
            EntityDelete(entity);
            break;
        }
        Skill_SetFrameHitBox(entity);
        break;
    }
}

/**
 * @brief Child of SkillBiphronUse: graphics set 15, animation 0, box slot 5
 * and sound 0xD9; animate with frame hit boxes until the animation
 * ends, then free its red soul slot and delete.
 */
void SkillBiphronAttackUpdate(struct EwramData_EntityData *entity)
{
    entity->roomActive = 1;
    switch (entity->state)
    {
    case OBJ_STATE_INIT:
        Skill_LoadGraphicsSet(entity, 0, 15);
        Anim_StartIndexed(entity, 0, 0, 0);
        entity->spriteLayer = 0xF;
        entity->drawFunc = Sprite_DrawEntity;
        Hit_Enable(entity, 5, 0, 0);
        entity->hit.flags = (entity->hit.flags | HIT_NO_DAMAGE) & ~HIT_NO_ATTACK;
        PlaySong(0xD9);
        entity->state++;
    case OBJ_STATE_ACTIVE:
        if (Anim_Update(entity) == 3)
        {
            gEwramData->playerState.activeRedSoulEntities[entity->ext.redSoul.slot] = NULL;
            gEwramData->playerState.nbrActiveRedSoulEntities--;
            EntityDelete(entity);
            return;
        }
        Skill_SetFrameHitBox(entity);
    }
}

/**
 * @brief 28800 | Biphron red soul: graphics set 15 at the caster (0x14 / -0xA),
 * needs Entity_DropToFloor; Hit_SetTimerOverride(1, 12), song 0x1A4. For 65
 * frames it moves with Entity_Walk (probe sRedSoulWalkProbe) at a speed
 * growing from 0x8000 by 0x1000 up to 0x20000, turning around on walls, and
 * spawns a SkillBiphronAttackUpdate attack at its position every 8 frames.
 */
void SkillBiphronUse(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *parent = entity->ext.redSoul.owner;
    struct EwramData_EntityData *child;

    entity->roomActive = 1;
    switch (entity->state)
    {
    case OBJ_STATE_INIT:
        Skill_LoadGraphicsSet(entity, 0, 15);
        entity->scrollWithBg = 1;
        gEwramData->playerState.nbrActiveRedSoulEntities++;
        Entity_PlaceRelativeToWide(entity, parent, 0x14, -0xA);
        if (Entity_DropToFloor(entity) == 0)
        {
            gEwramData->playerState.activeRedSoulEntities[entity->ext.redSoul.slot] = NULL;
            gEwramData->playerState.nbrActiveRedSoulEntities--;
            EntityDelete(entity);
            break;
        }
        Hit_SetTimerOverride(1, 12);
        entity->state = OBJ_STATE_ACTIVE;
        entity->ext.skillWalker.speed = 0x8000;
        PlaySong(0x1A4);
        entity->timer = 0x40;
    case OBJ_STATE_ACTIVE:
        if (entity->ext.skillWalker.speed <= 0x1FFFF)
            entity->ext.skillWalker.speed += 0x1000;
        if (Entity_Walk(entity, -entity->ext.skillWalker.speed, sRedSoulWalkProbe, 4) & 3)
            entity->flipX ^= 1;
        if (!(entity->timer & 7))
        {
            child = RedSoul_CreateEntity(entity, SkillBiphronAttackUpdate);
            if (child != NULL)
            {
                child->posX.whole = entity->posX.whole;
                child->posY.whole = entity->posY.whole;
                child->flipX = entity->flipX;
            }
        }
        if (entity->timer != 0)
        {
            entity->timer--;
            break;
        }
        gEwramData->playerState.activeRedSoulEntities[entity->ext.redSoul.slot] = NULL;
        gEwramData->playerState.nbrActiveRedSoulEntities--;
        EntityDelete(entity);
        break;
    }
}

/**
 * @brief 289B4 | Beam Skeleton red soul: graphics set 19, animation 0,
 * layer 0xD, Hit_SetTimerOverride(1, 16), song 0x1A9, box slot 5 (no callback,
 * disabled) with the current frame's hit box; facing like the caster and
 * kept at pixel offset (0x14 mirrored, -0x10) from it, stored in the
 * integer halves of velX / velY. Sound 0xCE plays from frame 10 until the
 * animation ends or it leaves the screen.
 */
void SkillBeamSkeletonUse(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *parent = entity->ext.redSoul.owner;

    switch (entity->state)
    {
    case SKILL_STATE_INIT:
        Skill_LoadGraphicsSet(entity, 0, 19);
        Anim_StartIndexed(entity, 0, 0, 0);
        entity->drawFunc = Sprite_DrawEntity;
        entity->spriteLayer = 0xD;
        entity->scrollWithBg = 1;
        Hit_SetTimerOverride(1, 16);
        gEwramData->playerState.nbrActiveRedSoulEntities++;
        entity->flipX = parent->flipX;
        entity->velX.part16.integer = 0x14;
        entity->velY.part16.integer = -0x10;
        if (entity->flipX)
            entity->velX.part16.integer = -entity->velX.part16.integer;
        PlaySong(0x1A9);
        Hit_Enable(entity, 5, 0, 0);
        entity->hit.flags |= HIT_NO_DAMAGE;
        entity->hit.flags |= HIT_NO_ATTACK;
        entity->state++;
    case SKILL_STATE_ACTIVE:
        entity->posX.part16.integer = parent->posX.part16.integer + entity->velX.part16.integer;
        entity->posY.part16.integer = parent->posY.part16.integer + entity->velY.part16.integer;
        if (entity->animStep == 10 && entity->animTimer == 0)
            Sound_PlayTracked(0xCE);
        if (Anim_Update(entity) == 3)
            entity->state = SKILL_STATE_END;
        Skill_SetFrameHitBox(entity);
        break;
    case SKILL_STATE_END:
        Sound_StopTracked(0xCE);
        gEwramData->playerState.activeRedSoulEntities[entity->ext.redSoul.slot] = NULL;
        gEwramData->playerState.nbrActiveRedSoulEntities--;
        EntityDelete(entity);
        return;
    }
    if (EntityIsOutsideScreen(entity, 4) || !entity->roomActive)
    {
        entity->roomActive = 1;
        entity->state = SKILL_STATE_END;
    }
}

/**
 * @brief Child of SkillSkullArcherUse: arrow (graphics set 18, frame 1,
 * velX 0x60000, box 0x0202FF08) whose hit callback links a follower
 * entity; after a hit it stays 16 updates hidden, also ends off screen.
 */
void SkillSkullArcherArrowUpdate(struct EwramData_EntityData *entity)
{
    switch (entity->state)
    {
    case SKULL_ARROW_STATE_INIT:
        Skill_LoadGraphicsSet(entity, 0, 18);
        entity->animFrame = 1;
        entity->drawFunc = Sprite_DrawEntity;
        entity->spriteLayer = 0xD;
        Hit_Enable(entity, 5, RedSoul_AnchorToHitTarget, 0);
        HitBox_SetAttackRaw(entity, HITBOX(8, -1, 2, 2));
        entity->hit.flags |= HIT_NO_DAMAGE;
        entity->velX.whole = Q16(6);
        if (entity->flipX)
            entity->velX.whole = -entity->velX.whole;
        PlaySong(0xC8);
        entity->state++;
    case SKULL_ARROW_STATE_FLY:
        EntityAccelerateAndMove(entity, 0x80000);
        if (entity->ext.redSoul.anchor != NULL)
        {
            entity->state = SKULL_ARROW_STATE_STUCK;
            entity->timer = 0x10;
            entity->drawSkip = 1;
        }
        break;
    case SKULL_ARROW_STATE_STUCK:
        if (entity->ext.redSoul.anchor->ext.redSoulAnchor.targetDead != 0)
        {
            gEwramData->playerState.activeRedSoulEntities[entity->ext.redSoul.slot] = NULL;
            gEwramData->playerState.nbrActiveRedSoulEntities--;
            EntityDelete(entity);
            return;
        }
        if (entity->timer == 0)
        {
            gEwramData->playerState.activeRedSoulEntities[entity->ext.redSoul.slot] = NULL;
            gEwramData->playerState.nbrActiveRedSoulEntities--;
            EntityDelete(entity);
            return;
        }
        entity->timer--;
        break;
    }
    if (EntityIsOutsideScreen(entity, 2) || !entity->roomActive)
    {
        entity->roomActive = 1;
        gEwramData->playerState.activeRedSoulEntities[entity->ext.redSoul.slot] = NULL;
        gEwramData->playerState.nbrActiveRedSoulEntities--;
        EntityDelete(entity);
    }
}

/**
 * @brief 28D68 | Skull Archer red soul: graphics set 18, animation 0, layer
 * 0xD, placed at the caster (Entity_PlaceRelativeTo, -0xC / -0x18), Hit_SetTimerOverride(1, 10);
 * when the animation reaches frame 14 (animStep read as a halfword) spawn the
 * arrow SkillSkullArcherArrowUpdate at its position; ends when the animation ends or the
 * entity leaves the screen, then frees the red soul slot.
 */
void SkillSkullArcherUse(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *parent = entity->ext.redSoul.owner;

    switch (entity->state)
    {
    case SKILL_STATE_INIT:
        Skill_LoadGraphicsSet(entity, 0, 18);
        Anim_StartIndexed(entity, 0, 0, 0);
        entity->drawFunc = Sprite_DrawEntity;
        entity->spriteLayer = 0xD;
        entity->scrollWithBg = 1;
        Entity_PlaceRelativeToWide(entity, parent, -0xC, -0x18);
        Hit_SetTimerOverride(1, 10);
        gEwramData->playerState.nbrActiveRedSoulEntities++;
        entity->state++;
    case SKILL_STATE_ACTIVE:
        if (entity->animStep == 14 && entity->animTimer == 0)
        {
            struct EwramData_EntityData *child = RedSoul_CreateEntity(entity, SkillSkullArcherArrowUpdate);
            if (child != NULL)
                Entity_PlaceRelativeToWide(child, entity, 0, 0);
        }
        if (Anim_Update(entity) == 3)
            entity->state = SKILL_STATE_END;
        break;
    case SKILL_STATE_END:
        gEwramData->playerState.activeRedSoulEntities[entity->ext.redSoul.slot] = NULL;
        gEwramData->playerState.nbrActiveRedSoulEntities--;
        EntityDelete(entity);
        return;
    }
    if (EntityIsOutsideScreen(entity, 4) || !entity->roomActive)
    {
        entity->roomActive = 1;
        entity->state = SKILL_STATE_END;
    }
}

#define DEL(e) do { gEwramData->playerState.activeRedSoulEntities[(e)->ext.redSoul.slot] = NULL; gEwramData->playerState.nbrActiveRedSoulEntities--; EntityDelete(e); } while (0)

/* Arachne red soul: spawn bones and scatter them as in the skeleton skill. */
void SkillArachneUse(struct EwramData_EntityData *entity)
{
    const struct RedSoulShotInfo *info = &sRedSoulShotInfo[(u16)entity->ext.redSoul.param];
    struct EwramData_EntityData *parent = entity->ext.redSoul.owner;
    u32 v;
    s32 i;

    switch (entity->state)
    {
    case ARACHNE_SKILL_STATE_INIT:
    {
        struct SoulGraphicsResources *t = SkillGraphics_GetSet(info->graphicsIndex);
        void *gfx = t->graphics;
        void *pal = t->palette;
        void *oam = t->spriteSheet;
        Skill_AttachGraphics(entity, 0, gfx, pal, oam);
    }
        Anim_StartIndexed(entity, info->animation, 0, info->param);
        entity->drawFunc = Sprite_DrawEntity;
        entity->scrollWithBg = 1;
        Entity_PlaceRelativeToWide(entity, parent, 8, -0x1A);
    {
        s32 vx = info->velX;
        entity->velX.whole = vx;
        entity->accelY.whole = info->accelY;
        entity->velY.whole = info->velY;
        if (entity->flipX)
            entity->velX.whole = -vx;
    }
        Hit_SetTimerOverride(1, 30);
        Hit_Enable(entity, 5, RedSoul_AnchorToHitTarget, 0);
        { u8 v_ = entity->hit.flags; v_ |= 4; entity->hit.flags = v_; }
        if (info->song != 0)
            PlaySong(info->song);
        gEwramData->playerState.nbrActiveRedSoulEntities++;
        entity->state++;
    case ARACHNE_SKILL_STATE_FLY:
        EntityAccelerateAndMove(entity, 0x80000);
        Anim_Update(entity);
        Skill_SetFrameHitBox(entity);
        if (entity->ext.redSoul.anchor == NULL)
            break;
        if (!(info->flags & 0x100))
        {
            entity->state = ARACHNE_SKILL_STATE_STUCK;
            entity->timer = 0x10;
            entity->drawSkip = 1;
            entity->animFrame = 5;
            break;
        }
        PlaySong(0xD2);
        for (i = 0; i <= 2; i++)
        {
            struct EwramData_EntityData *bone;
            u8 frame = RandomNumberGenerator() % 2;
            s32 bx = entity->posX.whole;
            s32 by = entity->posY.whole;

            bone = SpawnBone(bx, by, frame + 10);

            if (bone == NULL)
                break;
            bone->posX.part16.integer += RandomSpread(8);
            bone->posY.part16.integer += RandomSpread(8);
            bone->velX.whole = -entity->velX.whole / 2 + (RandomSpread(0x100) << 9);
            bone->velY.whole = RandomNumberGenerator() | 0xFFFF8000;
            bone->accelY.whole = Q16(0.25);
            bone->posX.whole = entity->posX.whole;
            bone->posY.whole = entity->posY.whole;
        }
        Anim_StartIndexed(entity, 2, 0, 0);
        entity->state = ARACHNE_SKILL_STATE_ANIMATE;
        break;
    case ARACHNE_SKILL_STATE_STUCK:
        v = (u32)entity->ext.redSoul.anchor;
        if (((struct EwramData_EntityData *)v)->ext.redSoulAnchor.targetDead != 0)
        {
            DEL(entity);
            return;
        }
        if (entity->timer != 0)
        {
            entity->timer--;
            break;
        }
        DEL(entity);
        return;
    case ARACHNE_SKILL_STATE_ANIMATE:
        v = (u32)entity->ext.redSoul.anchor;
        v = ((struct EwramData_EntityData *)v)->ext.redSoulAnchor.targetDead;
        if (v != 0)
        {
            DEL(entity);
            return;
        }
        if (Anim_Update(entity) == 3)
        {
            DEL(entity);
            return;
        }
        break;
    }
    if (EntityIsOutsideScreen(entity, 2) || !entity->roomActive)
    {
        entity->roomActive = 1;
        DEL(entity);
    }
}

/**
 * @brief Child of SkillFlameDemonUse: projectile (graphics set 17,
 * animation 3, box 0x1010F8F8, SoulAttack_MarkHit) moving until off
 * screen, hidden or marked; frees its red soul slot on deletion.
 */
void SkillFlameDemonProjectileUpdate(struct EwramData_EntityData *entity)
{
    switch (entity->state)
    {
    case OBJ_STATE_INIT:
        Skill_LoadGraphicsSet(entity, 0, 17);
        Anim_StartIndexed(entity, 3, 0, 1);
        entity->drawFunc = Sprite_DrawEntity;
        entity->spriteLayer = 0xD;
        Hit_Enable(entity, 5, SoulAttack_MarkHit, 0);
        HitBox_SetAttackRaw(entity, HITBOX(-8, -8, 16, 16));
        entity->hit.flags |= HIT_NO_DAMAGE;
        entity->state++;
    case OBJ_STATE_ACTIVE:
        EntityAccelerateAndMove(entity, 0x80000);
        Anim_Update(entity);
    }
    if (EntityIsOutsideScreen(entity, 2) || !entity->roomActive)
        entity->roomActive = 1;
    else if ((u8)entity->ext.redSoul.hit == 0)
        return;
    gEwramData->playerState.activeRedSoulEntities[entity->ext.redSoul.slot] = NULL;
    gEwramData->playerState.nbrActiveRedSoulEntities--;
    EntityDelete(entity);
}

/**
 * @brief 293C4 | Flame Demon red soul: graphics set 17 at the caster (8 /
 * -0x10), Hit_SetTimerOverride(1, 4), song 0xD8 and a Effect_SpawnShared flame;
 * fans out 3 (1 in 8: 5) SkillFlameDemonProjectileUpdate fireballs at speed 2
 * px, starting angle velX = -(0x1000 / n) * (n / 2) and step velY = 0x1000 / n
 * (both kept in the entity's velocity fields), mirrored with the facing, each
 * with acceleration velocity / 64. The original then sets roomActive through
 * the last child pointer (NULL or uninitialised in some paths).
 */
void SkillFlameDemonUse(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *parent = entity->ext.redSoul.owner;
    struct EwramData_EntityData *child;
    s32 i, n;

    switch (entity->state)
    {
    case OBJ_STATE_INIT:
        Skill_LoadGraphicsSet(entity, 0, 17);
        entity->scrollWithBg = 1;
        Entity_PlaceRelativeToWide(entity, parent, 8, -0x10);
        Hit_SetTimerOverride(1, 4);
        gEwramData->playerState.nbrActiveRedSoulEntities++;
        entity->state++;
        n = 3;
        if ((RandomNumberGenerator() & 7) == 0)
            n = 5;
        entity->velY.whole = -0x1000 / n;
        entity->velX.whole = entity->velY.whole * (n >> 1);
        entity->velY.whole = 0x1000 / n;
        for (i = 0; i < n; i++)
        {
            child = RedSoul_CreateEntity(entity, SkillFlameDemonProjectileUpdate);
            if (child == NULL)
                break;
            Entity_PlaceRelativeToWide(child, entity, 0, 0);
            child->velX.whole = Cos(entity->velX.whole) << 1;
            child->velY.whole = Sin(entity->velX.whole) << 1;
            if (child->flipX)
                child->velX.whole = -child->velX.whole;
            child->accelX.whole = child->velX.whole / 64;
            child->accelY.whole = child->velY.whole / 64;
            entity->velX.whole += entity->velY.whole;
        }
        PlaySong(0xD8);
        Effect_SpawnShared(entity->posX.whole, entity->posY.whole, 0xC, 6);
        break;
    case OBJ_STATE_ACTIVE:
        gEwramData->playerState.activeRedSoulEntities[entity->ext.redSoul.slot] = NULL;
        gEwramData->playerState.nbrActiveRedSoulEntities--;
        EntityDelete(entity);
        return;
    }
    child->roomActive = 1;
}

/**
 * @brief Child of SkillCockatriceUse: effect (graphics set 27) following its
 * owner until the animation ends or it leaves the screen; frees its
 * red soul slot on deletion.
 */
void SkillCockatriceEffectUpdate(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *owner = entity->ext.redSoul.owner;

    switch (entity->state)
    {
    case OBJ_STATE_INIT:
        Skill_LoadGraphicsSet(entity, 0, 27);
        Anim_StartIndexed(entity, 0, 0, 0);
        entity->drawFunc = Sprite_DrawEntity;
        entity->spriteLayer = 0xD;
        entity->state++;
    case OBJ_STATE_ACTIVE:
        Entity_PlaceRelativeToWide(entity, owner, 0, 0);
        if (Anim_Update(entity) == 3)
        {
            gEwramData->playerState.activeRedSoulEntities[entity->ext.redSoul.slot] = NULL;
            gEwramData->playerState.nbrActiveRedSoulEntities--;
            EntityDelete(entity);
            return;
        }
    }
    if (EntityIsOutsideScreen(entity, 2) || !entity->roomActive)
    {
        entity->roomActive = 1;
        gEwramData->playerState.activeRedSoulEntities[entity->ext.redSoul.slot] = NULL;
        gEwramData->playerState.nbrActiveRedSoulEntities--;
        EntityDelete(entity);
    }
}

/**
 * @brief 2968C | Cockatrice red soul: an affine breath (graphics set 27, frame
 * 1, layer 0xD, drawn by SkillCockatriceDraw) at pixel offset (8 mirrored,
 * -0x1A) from the caster, with the SkillCockatriceEffectUpdate child,
 * Hit_SetTimerOverride(1, 60), box slot 5, sound 0xCD while active. For 33
 * frames the angle ENTITY_HALF_510 (0x2800, mirrored) turns by mp = -0x40, the
 * vertical scale is sin(timer << 10) and the box (16 x 16) is moved along the
 * angle by (timer & 7) * 32 * sin/cos.
 */
void SkillCockatriceUse(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *parent = entity->ext.redSoul.owner;
    u16 slot;
    u16 bx, by;

    switch (entity->state)
    {
    case SKILL_STATE_INIT:
        slot = ObjAffine_Alloc(0);
        if ((s16)slot < 0)
        {
            gEwramData->playerState.activeRedSoulEntities[entity->ext.redSoul.slot] = NULL;
            EntityDelete(entity);
            return;
        }
        entity->affineIndex = slot;
        entity->affine = 1;
        Skill_LoadGraphicsSet(entity, 0, 27);
        entity->scrollWithBg = 1;
        entity->animFrame = 1;
        entity->drawFunc = SkillCockatriceDraw;
        entity->spriteLayer = 0xD;
        SKILL_COCKATRICE_ANGLE(entity) = 0x2800;
        SKILL_COCKATRICE_TURN(entity) = -0x40;
        entity->velX.part16.integer = 8;
        entity->velY.part16.integer = -0x1A;
        if (parent->flipX)
        {
            entity->velX.part16.integer = -entity->velX.part16.integer;
            SKILL_COCKATRICE_ANGLE(entity) = -0x8000 - SKILL_COCKATRICE_ANGLE(entity);
            SKILL_COCKATRICE_TURN(entity) = -SKILL_COCKATRICE_TURN(entity);
        }
        entity->flipX = 0;
        Hit_SetTimerOverride(1, 60);
        Hit_Enable(entity, 5, 0, 0);
        entity->hit.flags |= HIT_NO_DAMAGE;
        gEwramData->playerState.nbrActiveRedSoulEntities++;
        Sound_PlayTracked(0xCD);
        entity->timer = 0x20;
        entity->state++;
        RedSoul_CreateEntity(entity, SkillCockatriceEffectUpdate);
    case SKILL_STATE_ACTIVE:
        entity->ext.skillCockatrice.scaleY = Sin(entity->timer << 10);
        SKILL_COCKATRICE_ANGLE(entity) += SKILL_COCKATRICE_TURN(entity);
        entity->posX.whole = parent->posX.whole + entity->velX.whole;
        entity->posY.whole = parent->posY.whole + entity->velY.whole;
        entity->accelX.whole = Cos(SKILL_COCKATRICE_ANGLE(entity)) << 5;
        entity->accelY.whole = Sin(SKILL_COCKATRICE_ANGLE(entity)) << 5;
        bx = Q16_TO_INT(entity->accelX.whole) * (entity->timer & 7);
        by = Q16_TO_INT(entity->accelY.whole) * (entity->timer & 7);
        HitBox_SetAttackRaw(entity, (((s16)bx - 8) & 0xFF) + ((((s16)by - 8) & 0xFF) << 8) + 0x10100000);
        if (entity->timer != 0)
        {
            entity->timer--;
            break;
        }
    case SKILL_STATE_END:
        Sound_StopTracked(0xCD);
        ObjAffine_Free(entity->affineIndex);
        gEwramData->playerState.activeRedSoulEntities[entity->ext.redSoul.slot] = NULL;
        gEwramData->playerState.nbrActiveRedSoulEntities--;
        EntityDelete(entity);
        return;
    }
    ObjAffine_Set(SKILL_COCKATRICE_ANGLE(entity), 0x10000, entity->ext.skillCockatrice.scaleY, 0, 0, entity->affineIndex);
    if (EntityIsOutsideScreen(entity, 2) || !entity->roomActive)
    {
        entity->roomActive = 1;
        Sound_StopTracked(0xCD);
        ObjAffine_Free(entity->affineIndex);
        gEwramData->playerState.activeRedSoulEntities[entity->ext.redSoul.slot] = NULL;
        gEwramData->playerState.nbrActiveRedSoulEntities--;
        EntityDelete(entity);
    }
}

/**
 * @brief 299A0 | Fleaman red soul: a hopping flea (graphics set 20, layer
 * 0xD) from the caster (8 / -0x1A) facing the other way, gravity 0x2000,
 * box slot 5 (no callback) with the current frame's hit box,
 * Hit_SetTimerOverride(1, 20), song 0x19C. For 160 frames it moves with
 * Entity_Walk (speed 0x18000, probe sRedSoulWalkProbe + 5): frame by velY, turns
 * on walls, hops again on landing (velY -0x10000, or 1 in 4 a random
 * -5..-4 px). Then animation 1 with drawSkip set and random Effect_SpawnShared
 * flames every 4 frames for 16 frames.
 */
void SkillFleamanUse(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *parent = entity->ext.redSoul.owner;
    s32 r;

    switch (entity->state)
    {
    case FLEAMAN_SKILL_STATE_INIT:
        Skill_LoadGraphicsSet(entity, 0, 20);
        entity->drawFunc = Sprite_DrawEntity;
        entity->spriteLayer = 0xD;
        entity->scrollWithBg = 1;
        Entity_PlaceRelativeToWide(entity, parent, 8, -0x1A);
        entity->accelY.whole = Q16(0.125);
        entity->flipX ^= 1;
        Hit_SetTimerOverride(1, 20);
        Hit_Enable(entity, 5, 0, 0);
        entity->hit.flags |= HIT_NO_DAMAGE;
        entity->timer = 0xA0;
        gEwramData->playerState.nbrActiveRedSoulEntities++;
        PlaySong(0x19C);
        entity->state = FLEAMAN_SKILL_STATE_HOP;
    case FLEAMAN_SKILL_STATE_HOP:
        r = Entity_Walk(entity, 0x18000, sRedSoulWalkProbe + 5, 8);
        if (entity->velY.whole < -Q16(0.5))
            entity->animFrame = 0;
        else if (entity->velY.whole > Q16(0.5))
            entity->animFrame = 2;
        else
            entity->animFrame = 1;
        if (r & 3)
            entity->flipX ^= 1;
        if (r & 8)
        {
            if (RandomNumberGenerator() & 3)
                entity->velY.whole = -Q16(1);
            else
                entity->velY.whole = RandomSpread(0x10000) - 0x48000;
        }
        if (entity->timer != 0)
        {
            entity->timer--;
            break;
        }
        Anim_StartIndexed(entity, 1, 0, 0);
        entity->drawSkip = 1;
        entity->state = FLEAMAN_SKILL_STATE_VANISH;
        entity->timer = 0x10;
        break;
    case FLEAMAN_SKILL_STATE_VANISH:
        if (!(entity->timer & 3))
        Effect_SpawnShared(entity->posX.whole + RandomSpread(0x80000), entity->posY.whole + RandomSpread(0x80000), 0, 7);
        Anim_Update(entity);
        if (entity->timer == 0)
        {
            gEwramData->playerState.activeRedSoulEntities[entity->ext.redSoul.slot] = NULL;
            gEwramData->playerState.nbrActiveRedSoulEntities--;
            EntityDelete(entity);
            return;
        }
        entity->timer--;
        break;
    }
    if (EntityIsOutsideScreen(entity, 2) || !entity->roomActive)
    {
        entity->roomActive = 1;
        gEwramData->playerState.activeRedSoulEntities[entity->ext.redSoul.slot] = NULL;
        gEwramData->playerState.nbrActiveRedSoulEntities--;
        EntityDelete(entity);
        return;
    }
    Skill_SetFrameHitBox(entity);
}

/* The selected target, else the first tracked entity from a random start slot. */
static inline struct EwramData_EntityData *TinyDevil_PickTarget(s32 mask)
{
    s32 i, j;

    if (gEwramData->playerState.selectedTarget != NULL)
        return gEwramData->playerState.selectedTarget;
    i = 0;
    j = RandomNumberGenerator() & mask;
    for (; i <= 3; i++)
    {
        if (gEwramData->playerState.trackedEntities[j] != NULL)
            return gEwramData->playerState.trackedEntities[j];
        j = (j + 1) & 3;
    }
    return NULL;
}

/* Homing bat of SkillTinyDevilUse: when the animation ends it targets
 * selectedTarget or a random non-empty entry of trackedEntities and turns
 * towards it for up to 64 frames, then flies straight. */
void SkillTinyDevilUpdate(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *target;
    struct EwramData_EntityData *child;
    struct EwramData_EntityData *victim;
    s32 r;
    s32 angle, diff;
    s32 timer;

    switch (entity->state)
    {
    case TINY_DEVIL_PROJECTILE_STATE_INIT:
    {
        struct SoulGraphicsResources *set = SkillGraphics_GetSet(21);
        void *gfx = set->graphics;
        void *pal = set->palette;
        void *oam = set->spriteSheet;
        Skill_AttachGraphics(entity, 0, gfx, pal, oam);
    }
        Anim_StartIndexed(entity, 0, 0, 0);
        entity->drawFunc = Sprite_DrawEntity;
        entity->spriteLayer = 0xD;
        entity->state = TINY_DEVIL_PROJECTILE_STATE_APPEAR;
    case TINY_DEVIL_PROJECTILE_STATE_APPEAR:
        r = Anim_Update(entity);
        if (r != 3)
            break;
        target = TinyDevil_PickTarget(r);
        entity->ext.skillHoming.target = target;
        if (target != NULL)
            entity->state = TINY_DEVIL_PROJECTILE_STATE_HOME;
        else
            entity->state = TINY_DEVIL_PROJECTILE_STATE_FLY;
        Hit_Enable(entity, 5, SoulAttack_MarkHit, 0);
        HitBox_SetAttackRaw(entity, HITBOX(-8, -8, 16, 16));
        entity->hit.flags |= HIT_NO_DAMAGE;
        entity->timer = 0x40;
        child = RedSoul_CreateTrailCopy(entity, 7);
        if (child != NULL)
        {
            child->drawSkip = 1;
            child->objMode = 1;
        }
        child = RedSoul_CreateTrailCopy(entity, 3);
        if (child != NULL)
            child->objMode = 1;
        PlaySong(0x134);
        break;
    case TINY_DEVIL_PROJECTILE_STATE_HOME:
        if (entity->ext.skillHoming.speed <= 0x4FFFF)
            entity->ext.skillHoming.speed += 0x4000;
        victim = entity->ext.skillHoming.target;
        {
            s32 tx = victim->posX.whole;
            s32 ty = victim->posY.whole;
            angle = (s16)SKILL_TINY_DEVIL_HEADING(entity);
            diff = (u16)ArcTan2((s16)(Q16_TO_INT(tx) - (s16)entity->posX.part16.integer),
                                (s16)(Q16_TO_INT(ty) - (s16)entity->posY.part16.integer)) - angle;
        }
        if (diff > 0)
        {
            if (diff <= 0x7FFF)
                angle += 0x100;
            else
                angle -= 0x100;
        }
        else
        {
            if (diff < -0x8000)
                angle += 0x100;
            else
                angle -= 0x100;
        }
        SKILL_TINY_DEVIL_HEADING(entity) = angle;
        entity->velX.whole = FixedMulFast(Cos((s16)SKILL_TINY_DEVIL_HEADING(entity)), entity->ext.skillHoming.speed);
        entity->velY.whole = FixedMulFast(Sin((s16)SKILL_TINY_DEVIL_HEADING(entity)), entity->ext.skillHoming.speed);
        EntityAccelerateAndMove(entity, 0x80000);
        timer = entity->timer - 1;
        entity->timer = timer;
        if ((s16)victim->hp <= 0 || (u8)entity->ext.redSoul.hit != 0 || (u8)timer == 0)
            entity->state = TINY_DEVIL_PROJECTILE_STATE_FLY;
        break;
    case TINY_DEVIL_PROJECTILE_STATE_FLY:
        if (entity->ext.skillHoming.speed <= 0x4FFFF)
            entity->ext.skillHoming.speed += 0x4000;
        entity->velX.whole = FixedMulFast(Cos((s16)SKILL_TINY_DEVIL_HEADING(entity)), entity->ext.skillHoming.speed);
        entity->velY.whole = FixedMulFast(Sin((s16)SKILL_TINY_DEVIL_HEADING(entity)), entity->ext.skillHoming.speed);
        EntityAccelerateAndMove(entity, 0x80000);
        break;
    case TINY_DEVIL_PROJECTILE_STATE_END:
        gEwramData->playerState.activeRedSoulEntities[entity->ext.redSoul.slot] = NULL;
        gEwramData->playerState.nbrActiveRedSoulEntities--;
        EntityDelete(entity);
        return;
    }
    if (EntityIsOutsideScreen(entity, 2) || !entity->roomActive)
    {
        entity->roomActive = 1;
        gEwramData->playerState.activeRedSoulEntities[entity->ext.redSoul.slot] = NULL;
        gEwramData->playerState.nbrActiveRedSoulEntities--;
        EntityDelete(entity);
        return;
    }
    if (entity->state > TINY_DEVIL_PROJECTILE_STATE_APPEAR)
        entity->animFrame = (((s16)SKILL_TINY_DEVIL_HEADING(entity) + 0x4000) / 0x1000) & 0xF;
}

/**
 * @brief 29FB0 | Tiny Devil red soul: graphics set 21, position at the caster
 * (Entity_PlaceRelativeTo, 8 / -0x1A), Hit_SetTimerOverride(1, 20), song 0x1A3;
 * spawn up to three SkillTinyDevilUpdate children at the caster's position with
 * angles -0x1800, 0, 0x1800 in ENTITY_HALF_510 (mirrored as -0x8000 - angle
 * when facing left); then free the red soul slot.
 */
void SkillTinyDevilUse(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *parent = entity->ext.redSoul.owner;
    s32 i;
    s32 angle;

    switch (entity->state)
    {
    case OBJ_STATE_INIT:
        Skill_LoadGraphicsSet(entity, 0, 21);
        entity->scrollWithBg = 1;
        Entity_PlaceRelativeToWide(entity, parent, 8, -0x1A);
        Hit_SetTimerOverride(1, 20);
        gEwramData->playerState.nbrActiveRedSoulEntities++;
        PlaySong(0x1A3);
        for (i = 0, angle = 0; i <= 2; angle += 0x1800, i++)
        {
            struct EwramData_EntityData *child = RedSoul_CreateEntity(entity, SkillTinyDevilUpdate);
            s32 a;
            if (child == NULL)
                break;
            child->posX.whole = entity->posX.whole;
            child->posY.whole = entity->posY.whole;
            a = angle - 0x1800;
            SKILL_TINY_DEVIL_HEADING(child) = a;
            if (entity->flipX)
                SKILL_TINY_DEVIL_HEADING(child) = -0x8000 - a;
        }
        entity->state = OBJ_STATE_ACTIVE;
        break;
    case OBJ_STATE_ACTIVE:
        gEwramData->playerState.activeRedSoulEntities[entity->ext.redSoul.slot] = NULL;
        gEwramData->playerState.nbrActiveRedSoulEntities--;
        EntityDelete(entity);
        break;
    }
}

/**
 * @brief 2A0DC | Ukoback red soul: affine fireball (graphics set 22, animation
 * 1, layer 0xD) at the caster (8 / -0x1A), box 0x1010F8F8 in slot 5 with
 * SoulAttack_MarkHit on hit, Hit_SetTimerOverride(1, 20), song 0xDC. Grows
 * (scale += 0x1000 up to 0x10000) and stays 240 frames or until hit,
 * then shrinks by 0x2000 per frame and ends; also ends off screen.
 */
void SkillUkobackUse(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *parent = entity->ext.redSoul.owner;
    u16 slot;

    switch (entity->state)
    {
    case UKOBACK_SKILL_STATE_INIT:
        slot = ObjAffine_Alloc(0);
        if ((s16)slot < 0)
        {
            gEwramData->playerState.activeRedSoulEntities[entity->ext.redSoul.slot] = NULL;
            EntityDelete(entity);
            return;
        }
        entity->affineIndex = slot;
        entity->affine = 1;
        Skill_LoadGraphicsSet(entity, 0, 22);
        Anim_StartIndexed(entity, 1, 0, 1);
        entity->drawFunc = Sprite_DrawEntity;
        entity->spriteLayer = 0xD;
        entity->scrollWithBg = 1;
        Entity_PlaceRelativeToWide(entity, parent, 8, -0x1A);
        Hit_SetTimerOverride(1, 20);
        Hit_Enable(entity, 5, SoulAttack_MarkHit, 0);
        HitBox_SetAttackRaw(entity, HITBOX(-8, -8, 16, 16));
        entity->hit.flags |= HIT_NO_DAMAGE;
        entity->timer = 0xF0;
        PlaySong(0xDC);
        gEwramData->playerState.nbrActiveRedSoulEntities++;
        entity->state = UKOBACK_SKILL_STATE_GROW;
    case UKOBACK_SKILL_STATE_GROW:
        if (entity->ext.skillUkoback.scale <= 0xFFFF)
            entity->ext.skillUkoback.scale += 0x1000;
        if ((u8)entity->ext.redSoul.hit != 0)
            entity->timer = 0;
        if (entity->timer != 0)
        {
            entity->timer--;
            break;
        }
        entity->state = UKOBACK_SKILL_STATE_SHRINK;
    case UKOBACK_SKILL_STATE_SHRINK:
        if (entity->ext.skillUkoback.scale <= 0)
        {
            ObjAffine_Free(entity->affineIndex);
            gEwramData->playerState.activeRedSoulEntities[entity->ext.redSoul.slot] = NULL;
            gEwramData->playerState.nbrActiveRedSoulEntities--;
            EntityDelete(entity);
            return;
        }
        entity->ext.skillUkoback.scale -= 0x2000;
        break;
    }
    Anim_Update(entity);
    ObjAffine_Set(0, entity->ext.skillUkoback.scale, entity->ext.skillUkoback.scale, entity->flipX, 0, entity->affineIndex);
    if (EntityIsOutsideScreen(entity, 2) || !entity->roomActive)
    {
        entity->roomActive = 1;
        ObjAffine_Free(entity->affineIndex);
        gEwramData->playerState.activeRedSoulEntities[entity->ext.redSoul.slot] = NULL;
        gEwramData->playerState.nbrActiveRedSoulEntities--;
        EntityDelete(entity);
    }
}
