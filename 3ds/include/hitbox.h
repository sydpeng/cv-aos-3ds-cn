#ifndef HITBOX_H
#define HITBOX_H

/* Functions of engine/hitbox.c used by other files. */

#include "types.h"
#include "structs/ewram.h"
#include "structs/main.h"
#include "constants/hit_flags.h"

struct HitResult;

/* Hit box passed to HitBox_SetAttack / HitBox_SetBody: offset from the entity
 * position and size in pixels. */
struct HitBoxBytes {
    s8 x;
    s8 y;
    s8 w;
    s8 h;
};

/* The same box packed into one word (built with bit-field stores). */
struct HitBoxBits {
    s32 x:8;
    s32 y:8;
    u32 w:8;
    u32 h:8;
};

extern u32 HitBox_Overlap(struct EwramData_EntityData *e1, struct SpriteBox *hb1, struct EwramData_EntityData *e2, struct SpriteBox *hb2);
extern u32 Hit_Check(u8 *a, u8 *b);
extern u32 Hit_CheckPlayerAttack(u8 *e);
extern u32 Hit_CheckPlayerHurt(u8 *e);
extern s32 HitBox_GetBoxes(struct SpriteBox *attack, struct SpriteBox *body, struct EwramData_EntityData *entity); // param types?
extern u32 Hit_CheckPair(struct HitResult *res, u8 *a, u8 *b);
extern void HitBox_UpdatePlayerRects(void);
extern void Hit_UpdateTimers(struct EwramData_EntityData *entity);
extern void HitBox_ClearAll(void);
extern void Hit_Disable(struct EwramData_EntityData *entity);
extern s32 HitBox_SetAttack(struct EwramData_EntityData *entity, const void *box);
extern s32 HitBox_SetBody(struct EwramData_EntityData *entity, void *box);
/* Box packed in one word: offset from the entity position, width and height. */
#define HITBOX(x, y, width, height)     ((u8)(x) | (u8)(y) << 8 | (u8)(width) << 16 | (u8)(height) << 24)

extern s32 HitBox_SetBodyRaw(struct EwramData_EntityData *entity, s32 box);
extern u16 Hit_CheckWithPlayer(struct HitResult *res, struct EwramData_EntityData *entity);
extern s32 HitBox_SetAttackRaw(struct EwramData_EntityData *entity, s32 box);
extern s32 Hit_EnableContact(struct EwramData_EntityData *entity, s32 type, void *onHit, void *onHurt);
extern s32 Hit_Enable(struct EwramData_EntityData *entity, s32 type, void *onHit, void *onHurt);

static inline void Hit_AddFlags(struct EwramData_EntityData *entity, u16 flags)
{
    entity->hit.flags |= flags;
}

/* The entity hurts others but cannot be hurt itself. */
static inline void Hit_SetAttackOnly(struct EwramData_EntityData *entity, u16 extraFlags)
{
    entity->hit.flags |= HIT_NO_DAMAGE;
    entity->hit.flags |= extraFlags;
    entity->hit.flags &= ~HIT_NO_ATTACK;
}

#endif /* HITBOX_H */
