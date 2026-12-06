#ifndef CORE_H
#define CORE_H

#include "types.h"
#include "structs/ewram.h"
#include "structs/main.h"
#include "constants/entity_slots.h"

u32 SetPlayerInput(s32 priority, s32 playerInputs);
s32 Sin(s32 angle);

/* Angles are 16-bit: 0x10000 is a full turn. */
#define ANGLE_45  0x2000
#define ANGLE_90  0x4000
#define ANGLE_135 0x6000
#define ANGLE_180 0x8000
#define ANGLE_225 0xA000
#define ANGLE_270 0xC000
#define ANGLE_315 0xE000
#define ANGLE_360 0x10000

/* Cosine through the sine table (a quarter turn ahead). */
#define Cos(angle) Sin((angle) + ANGLE_90)

u32 RandomNumberGenerator(void);
u32 RandomNumberGenerator2(void);
struct EwramData_EntityData* EntityCreate(EntityFunc updateFunc);
void Entity_UpdateAll(void);
void Entity_RemoveFromDrawList(struct EwramData_EntityData *entity);
void Entity_UpdateReserved(void);
void EntityDeleteAll(void);
struct EwramData_EntityData *EntityCreateInRange(s32 minSlot, s32 maxSlot, EntityFunc updateFunc);
void EntityDelete(struct EwramData_EntityData *entity);
void EntityFreeAll(void);
s32 EntityDeleteGroup(u8 group);
void EntityUpdateNothing(struct EwramData_EntityData *entity);
u8 EntityGetSlot(struct EwramData_EntityData *entity);
void Entity_ScrollWithBg(s32 bg);
void Entity_AddToDrawList(struct EwramData_EntityData *entity);

#endif /* CORE_H */
