#ifndef DATA_0E1CD0_H
#define DATA_0E1CD0_H

/* Data of asm/data/data_0E1CD0.s used by C files. */

#include "types.h"

struct Text12GlyphMetrics {
    u8 sourceBitSkip;
    u8 width;
    u8 unused[2]; /* never read */
};

struct Text8GlyphMetrics {
    u8 sourceBitSkip;
    u8 width;
    u8 unused[2]; /* never read */
};

#ifndef AOS_PC
extern const u8 sSpriteSheetDefault1[];
#endif
#ifndef AOS_PC
extern const u8 sSpriteSheetDefault2[];
#endif
#ifndef AOS_PC
extern const u8 sSpriteSheetDefault4[];
#endif
#ifndef AOS_PC
extern const s32 sObjSizeExtents[3][4][2];
#endif
/* First tile of each slot in OBJ_TILES_GRID mode (2D mapping, 32 tiles per
 * row): 4bpp has two columns of 16 tiles x 8 bands of 4 rows, 8bpp one
 * column of 8 bands. */
#ifndef AOS_PC
extern u16 sObjTileGrid4bpp[];
#endif
#ifndef AOS_PC
extern u16 sObjTileGrid8bpp[];
#endif
extern void *const sAnimStepFuncs[];
extern const struct Text12GlyphMetrics sText12GlyphMetrics[];
extern const struct Text8GlyphMetrics sText8GlyphMetrics[];
extern const u8 sHitTimers[];
#ifndef AOS_PC
extern const s32 sObjSizeExtentsArm[3][4][2];
#endif

#endif /* DATA_0E1CD0_H */
