/*
 * Generated from the ROM (3 tables).
 * Struct fields that are zero are left out.
 */
#include "types.h"
#include "anim_script_data.h"
#include "fixed_point.h"
#include "data/data_4F1444.h"

const u8 sLegionWalkingCorpseAnimScript0[] = {
    ANIM_SCRIPT_INLINE(4),
        ANIM_STEP(0, 16), ANIM_STEP(1, 16), ANIM_STEP(2, 16), ANIM_STEP(3, 16),
};

const u8 sLegionWalkingCorpseAnimScript1[] = {
    ANIM_SCRIPT_INLINE(6),
        ANIM_STEP(4, 10), ANIM_STEP(5, 10), ANIM_STEP(6, 10), ANIM_STEP(7, 10),
        ANIM_STEP(6, 10), ANIM_STEP(5, 10),
};

const u8 sLegionWalkingCorpseAnimScript2[] = {
    ANIM_SCRIPT_INLINE(1),
        ANIM_STEP(8, 200),
};

/* Fourteen 16.16 x, y pairs after the script; no code reads them. */
const s32 sLegionWalkingCorpseUnusedPositions[][2] = {
    { Q16(192), Q16(176) },
    { Q16(320), Q16(176) },
    { Q16(672), Q16(176) },
    { Q16(736), Q16(176) },
    { Q16(800), Q16(176) },
    { Q16(864), Q16(176) },
    { Q16(160), Q16(176) },
    { Q16(288), Q16(176) },
    { Q16(704), Q16(176) },
    { Q16(832), Q16(176) },
    { Q16(-16), Q16(160) },
    { Q16(120), Q16(168) },
    { Q16(-16), Q16(416) },
    { Q16(120), Q16(424) },
};

