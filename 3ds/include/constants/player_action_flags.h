#ifndef PLAYER_ACTION_FLAGS_CONSTANTS_H
#define PLAYER_ACTION_FLAGS_CONSTANTS_H

/*
 * Bits of the player action flags (ext.player.actionFlags of Soma, Julius and
 * the link partner; Player_GetFocusedActionFlags).
 */
#define PLAYER_ACTION_AIRBORNE              0x2 /* in the air or swimming */
#define PLAYER_ACTION_AIR_JUMP_USED         0x4 /* the double jump has been used (allows the dive attack) */
#define PLAYER_ACTION_LAUNCHED_UP           0x8 /* thrown upwards by a dive attack rebound or a skill */
#define PLAYER_ACTION_HIGH_JUMP             0x10 /* the high jump (super jump) is running */
#define PLAYER_ACTION_WEAPON_ATTACK         0x20 /* weapon attack, also the slide */
#define PLAYER_ACTION_AIR_ATTACK            0x40 /* the weapon attack started in the air */
#define PLAYER_ACTION_HURT                  0x80 /* damage reaction */
#define PLAYER_ACTION_RED_SOUL              0x100 /* casting a red soul */
#define PLAYER_ACTION_BLUE_SOUL             0x200 /* a blue soul is active */
#define PLAYER_ACTION_CROUCHING             0x400
#define PLAYER_ACTION_HEAD_ABOVE_WATER      0x800 /* in water, but the point 0x1A above the feet is not */
#define PLAYER_ACTION_ON_DROP_THROUGH_FLOOR 0x1000 /* down + jump falls through the floor */
#define PLAYER_ACTION_SLOPE_UP_LEFT         0x2000 /* on a slope rising to the left */
#define PLAYER_ACTION_SLOPE_UP_RIGHT        0x4000 /* on a slope rising to the right */
#define PLAYER_ACTION_LOW_CEILING           0x8000 /* no room to stand up, forced to crouch */
#define PLAYER_ACTION_HEAVY_LANDING         0x10000 /* landing recovery after a long fall or a hit */
#define PLAYER_ACTION_TOUCHING_WALL         0x40000 /* pushed out of a wall this frame */
#define PLAYER_ACTION_ATTACK_CONNECTED      0x80000 /* an attack hit something this frame */
#define PLAYER_ACTION_ON_GROUND             0x100000
#define PLAYER_ACTION_ANIM_FINISHED         0x200000 /* the current animation has ended; cleared when one starts */
#define PLAYER_ACTION_SUBMERGED             0x400000 /* in water (point 0x19 above the feet) */
#define PLAYER_ACTION_SWIMMING              0x800000 /* SUBMERGED without Skula and outside currents */
#define PLAYER_ACTION_TOUCHING_WATER        0x1000000 /* point 8 above the feet is in water */
#define PLAYER_ACTION_SWIM_STROKE           0x2000000 /* jump button stroke while swimming */
#define PLAYER_ACTION_IN_CURRENT            0x4000000 /* inside a trigger zone with weaker jumps (breakables.c) */
#define PLAYER_ACTION_SNAPPED_TO_FLOOR      0x8000000 /* moved onto the floor by the collision this frame */
#define PLAYER_ACTION_BACKDASHING           0x10000000
#define PLAYER_ACTION_CEILING_ABOVE         0x20000000 /* ceiling right above the head (no jump), also the slide */
#define PLAYER_ACTION_SCRIPTED_MOTION       0x40000000 /* Player_StartScriptedAnimation is running */

#define PLAYER_ACTION_ANY_ATTACK            (PLAYER_ACTION_WEAPON_ATTACK | PLAYER_ACTION_AIR_ATTACK | PLAYER_ACTION_RED_SOUL)
#define PLAYER_ACTION_ANY_AIR               (PLAYER_ACTION_AIRBORNE | PLAYER_ACTION_AIR_JUMP_USED | PLAYER_ACTION_LAUNCHED_UP | PLAYER_ACTION_HIGH_JUMP)
#define PLAYER_ACTION_ANY_WEAPON            (PLAYER_ACTION_WEAPON_ATTACK | PLAYER_ACTION_AIR_ATTACK)
#define PLAYER_ACTION_ON_SLOPE              (PLAYER_ACTION_SLOPE_UP_LEFT | PLAYER_ACTION_SLOPE_UP_RIGHT)

#endif /* PLAYER_ACTION_FLAGS_CONSTANTS_H */
