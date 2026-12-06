#ifndef ANIM_FLAGS_CONSTANTS_H
#define ANIM_FLAGS_CONSTANTS_H

/*
 * Bits of entity->animFlags (see the animation script notes in
 * structs/ewram.h): set by Anim_Start* and the Anim_Update* steppers.
 */
#define ANIM_FLAG_LOOP          1 /* restart the script at its end */
#define ANIM_FLAG_PAUSED        2 /* Anim_Update* do not advance */
#define ANIM_FLAG_FINISHED      4 /* the script reached its end */
#define ANIM_FLAG_DIRECT_SCRIPT 8 /* animScript given directly, not by index into the sheet */

#endif /* ANIM_FLAGS_CONSTANTS_H */
