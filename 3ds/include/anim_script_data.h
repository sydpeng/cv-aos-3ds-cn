#ifndef ANIM_SCRIPT_DATA_H
#define ANIM_SCRIPT_DATA_H

/*
 * Byte layout of inline animation scripts (struct AnimScript type 1, see
 * structs/ewram.h) in data tables: u16 stepCount, u16 type = 1, then
 * stepCount 4-byte steps {frame, duration, 0, 0}. The tables are u8 arrays
 * because one table can hold several scripts back to back and the code
 * addresses them by byte offset.
 */
#define ANIM_SCRIPT_INLINE(stepCount) ((stepCount) & 0xFF), ((stepCount) >> 8), 1, 0
#define ANIM_STEP(frame, duration) (frame), (duration), 0, 0

#endif // ANIM_SCRIPT_DATA_H
