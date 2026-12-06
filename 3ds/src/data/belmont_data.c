/*
 * sBelmontWeaponSolidCallbacks: solid callback table of Belmont's weapon
 * (Player_RegisterSolidObject).
 */
#include "types.h"
#include "structs/ewram.h"
#include "data/data_118B48.h"

void SolidObject_NoCorrection();
void BelmontWeaponSolid_GetCarryVelocity();

const struct SolidObjectCallbackStorage sBelmontWeaponSolidCallbacks = {
    .flags = 1,
    .ceilingCorrection = SolidObject_NoCorrection,
    .floorCorrection = SolidObject_NoCorrection,
    .wallRightCorrection = SolidObject_NoCorrection,
    .wallLeftCorrection = SolidObject_NoCorrection,
    .push = BelmontWeaponSolid_GetCarryVelocity,
};
