/*
 * Room decoration animations, roller, elevator and conveyor switch data.
 *
 * Generated from the ROM (9 tables).
 * Struct fields that are zero are left out.
 * Tables that lie next to each other in the ROM share one file (link order).
 */
#include "types.h"
#include "anim_script_data.h"
#include "data/data_0E5364.h"
#include "structs/ewram.h"

void Roller_CeilingCorrection();
void Roller_FloorCorrection();
void Roller_WallRightCorrection();
void Roller_WallLeftCorrection();
void SolidObject_NoCarry();
void Elevator_CeilingCorrection();
void Elevator_FloorCorrection();
void Elevator_WallRightCorrection();
void Elevator_WallLeftCorrection();

const u8 sRoomDecorationVariant0AnimScript0[] = {
    ANIM_SCRIPT_INLINE(1),
        ANIM_STEP(0, 3),
};

const u8 sRoomDecorationVariant0AnimScript1[] = {
    ANIM_SCRIPT_INLINE(4),
        ANIM_STEP(0, 3), ANIM_STEP(1, 43), ANIM_STEP(2, 33), ANIM_STEP(3, 3),
};

const u8 sRoomDecorationVariant0AnimScript2[] = {
    ANIM_SCRIPT_INLINE(4),
        ANIM_STEP(3, 3), ANIM_STEP(2, 23), ANIM_STEP(1, 43), ANIM_STEP(0, 3),
};

/* Three boxes (x, y, width, height) after the script; no code reads them. */
const s8 sRoomDecorationVariant0UnusedBoxes[][4] = {
    { -16, -12, 32, 32 },
    { -24, 0, 48, 16 },
    { -24, -2, 46, 16 },
};

const struct SolidObjectCallbackStorage sRollerVariant1SolidCallbacks = {
    .ceilingCorrection = Roller_CeilingCorrection,
    .floorCorrection = Roller_FloorCorrection,
    .wallRightCorrection = Roller_WallRightCorrection,
    .wallLeftCorrection = Roller_WallLeftCorrection,
    .push = SolidObject_NoCarry,
};

const s16 sElevatorFloorY[] = {
    0x80, 0x180, 0x280, 0,
};

const struct SolidObjectCallbackStorage sElevatorSolidCallbacks = {
    .ceilingCorrection = Elevator_CeilingCorrection,
    .floorCorrection = Elevator_FloorCorrection,
    .wallRightCorrection = Elevator_WallRightCorrection,
    .wallLeftCorrection = Elevator_WallLeftCorrection,
    .push = SolidObject_NoCarry,
};

const u16 sElevatorXs[] = {
    0x30, 0xBF,
};

const u16 sElevatorYs[] = {
    0xD1, 0xF1, 0x111, 0x131, 0x1D1, 0x1F1, 0x211, 0x231,
    0xFAFA, 0xC0C,
};

const u16 sConveyorSwitchColors[] = {
    0x18, 0x1D, 0x1E, 0, 4, 1, 0xF00, 0,
    0xF01, 0, 0xF02, 0, 0xF01, 0, 4, 1,
    0x503, 0, 0x504, 0, 0x505, 0, 0x504, 0,
};

