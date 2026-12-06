#ifndef ENTITY_POSITION_H
#define ENTITY_POSITION_H

#include "types.h"

/* Pixel coordinate `*origin` (e.g. &parent->posX.part16.integer) moved by a small signed offset. */
static inline s32 Pos_AddOffset(const u16 *origin, s16 offset)
{
    s32 value = offset;
    value += *origin;
    return value;
}

/* Pixel coordinate `*origin` moved by a random amount. */
static inline s32 Pos_AddRandom(const u16 *origin, s32 random)
{
    s32 value = *origin;
    value += random;
    return value;
}

#endif // ENTITY_POSITION_H
