#ifndef SPRITE_SLOT_H
#define SPRITE_SLOT_H

#include "types.h"
#include "structs/ewram.h"

/* Sprite sheet loaded in the sprite slot that `slot` names (pass &entity->spriteSlot). */
static inline struct SpriteSheet *SpriteSlot_GetSheet(const u8 *slot)
{
    struct SpriteSheet *sheet = gEwramData->spriteSlots[*slot].sheet;
    return sheet;
}

static inline s32 SpriteSlot_GetMaxBoxCount(const u8 *slot)
{
    const struct SpriteSheet *sheet = SpriteSlot_GetSheet(slot);
    s32 maximum = 0;
    for (s32 i = 0; sheet && i < sheet->frameCount; ++i)
    {
        if (sheet->frames[i].boxCount > maximum)
            maximum = sheet->frames[i].boxCount;
    }
    return maximum;
}

/* Graphics source of the object graphics entry used by that sprite slot. */
static inline u8 *SpriteSlot_GetGfxSource(const u8 *slot)
{
    return gEwramData->objGfx[gEwramData->spriteSlots[*slot].gfxEntry].source;
}

#endif // SPRITE_SLOT_H
