#ifndef FIXED_POINT_H
#define FIXED_POINT_H

/*
 * 16.16 fixed point, used for positions, velocities and accelerations:
 * 0x10000 is one pixel (per frame for velocities). Q16(1.5) == 0x18000;
 * the compiler folds the multiplication, so the code holds the same integer.
 * Fine values (1/256 px and below) are clearer in hex and stay written so.
 */
#define Q16(x) ((s32)((x) * 0x10000))

/* Whole pixels of a 16.16 value, rounded toward zero. */
#define Q16_TO_INT(x) ((x) < 0 ? -(-(x) >> 16) : (x) >> 16)

#endif /* FIXED_POINT_H */
