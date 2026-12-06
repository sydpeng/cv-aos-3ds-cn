/*
 * Generated from the ROM (4 tables).
 * Struct fields that are zero are left out.
 */
#include "types.h"
#include "structs/entity_func.h"
#include "data/data_4F0B18.h"
#include "structs/equipment_stats.h"

void WeaponMelee_Update(struct EwramData_EntityData *entity);
void WeaponHeavy_Update(struct EwramData_EntityData *entity);
void WeaponGun_Update(struct EwramData_EntityData *entity);
void WeaponValmanway_Update(struct EwramData_EntityData *entity);

const EntityFunc sWeaponAttackUpdateFuncs[] = {
    WeaponMelee_Update, WeaponHeavy_Update, WeaponMelee_Update, WeaponMelee_Update, WeaponGun_Update, WeaponValmanway_Update,
};

const u16 sWeaponSwingSounds[] = {
    0x191, 0x192, 0x193, 0x194,
};

const u16 sJuliusWhipSounds[] = {
    0x1DF, 0x1E0,
};

const struct WeaponInfo sUnarmedWeaponInfo = {
    .name = 0x57,
    .oneBasedIconId = 111,
    .iconPalette = 6,
    .attackAnimKind = 3,
    .graphicsIndex = 23,
    .spriteSheetIndex = 23,
    .hitTimer = 15,
    .attackSound = 0xC8,
};

