#ifndef ACTION_LOCK_FLAGS_CONSTANTS_H
#define ACTION_LOCK_FLAGS_CONSTANTS_H

/*
 * Bits of playerState.actionLockFlags: parts of the player update that are
 * switched off for this frame (FRAME_MASK is cleared at the end of the update).
 */
#define ACTION_LOCK_WORLD_COLLISION 0x1 /* skip the collision with the room */
#define ACTION_LOCK_WALL_PROBES     0x2 /* do not choose new wall probes */
#define ACTION_LOCK_WALK            0x4 /* no walking control and animation on the ground or in the air */
#define ACTION_LOCK_LANDING         0x8 /* no landing recovery */
#define ACTION_LOCK_JUMP_CONTROL    0x10 /* no variable jump height */
#define ACTION_LOCK_HORIZONTAL_MOVE 0x20
#define ACTION_LOCK_WEAPON_ATTACK   0x80
#define ACTION_LOCK_RED_SOUL        0x100
#define ACTION_LOCK_BLUE_SOUL       0x200
#define ACTION_LOCK_YELLOW_SOUL     0x400
#define ACTION_LOCK_ANIMATION       0x800 /* the player code starts no animation */

#define ACTION_LOCK_ALL_SOULS       (ACTION_LOCK_RED_SOUL | ACTION_LOCK_BLUE_SOUL | ACTION_LOCK_YELLOW_SOUL)
#define ACTION_LOCK_FRAME_MASK      0x8FE /* bits cleared after every player update */

#endif /* ACTION_LOCK_FLAGS_CONSTANTS_H */
