#ifndef SOUL_SKILL_INLINE_H
#define SOUL_SKILL_INLINE_H

/* Helpers shared by the red soul skill entities (soul/red_soul_skills.c, soul/red_soul_skills_shared.c). */

#include "types.h"
#include "structs/ewram.h"
#include "hitbox.h"
#include "sprite_slot.h"
#include "data/data_0E0B68.h"

static inline struct SoulGraphicsResources *SkillGraphics_GetSet(s32 index)
{
    return &sSkillGraphicsSets[index];
}

static inline void Skill_SetFrameHitBox(struct EwramData_EntityData *entity)
{
    struct SpriteBox *boxes = SpriteSlot_GetSheet(&entity->spriteSlot)->frames[entity->animFrame].boxes;

    if (boxes != NULL)
    {
        entity->hit.flags &= ~2;
        HitBox_SetAttack(entity, boxes);
    }
    else
    {
        entity->hit.flags |= 2;
    }
}

static inline void Skill_AttachGraphics(struct EwramData_EntityData *entity, u8 paletteSlot, void *gfxSrc, void *palette, void *sheet)
{
    gEwramData->playerState.redSoulGfx = ObjGfx_LoadResource(gfxSrc, 0x10000);
    ObjPalette_LoadRange(palette, paletteSlot, 1, 2);
    Sprite_Attach(entity, sheet, gEwramData->playerState.redSoulGfx, 2);
}

static inline void Skill_LoadGraphicsSet(struct EwramData_EntityData *entity, s32 paletteSlot, s32 index)
{
    struct SoulGraphicsResources *set = SkillGraphics_GetSet(index);

    Skill_AttachGraphics(entity, paletteSlot, set->graphics, set->palette, set->spriteSheet);
}

#endif // SOUL_SKILL_INLINE_H
