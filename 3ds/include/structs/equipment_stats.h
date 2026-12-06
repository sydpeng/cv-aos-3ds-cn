#ifndef EQUIPMENT_STATS_H
#define EQUIPMENT_STATS_H

#include "types.h"

/* Aggregate in the shared buffer at 0x133F4. */
struct EquipmentStats {
    u16 attack;
    u16 defense;
    u16 stats[4];
    u16 flags;
    u16 pad;
};

/*
 * Item records (sConsumableInfo, sWeaponInfo, sArmorInfo) share the first
 * eight bytes: the item id (ITEM_ID_*), a one-based icon, its palette and the
 * shop price (selling gives half). Weapons and armor also share the bonus
 * fields at 0x8..0x11, which the equipment code reads through struct ArmorInfo.
 */

/* 0x14-byte armor/accessory record. */
struct ArmorInfo {
    u16 name; // ITEM_ID_*: index into sItemNameTextIds / sItemDescriptionTextIds
    u8 oneBasedIconId;
    u8 iconPalette;
    s32 price;
    u8 type; // equipment slot kind: 0 body armor, 1 accessory
    u8 pad_9;
    u8 attack;
    u8 defense;
    s8 stats[4]; // STR, CON, INT, LCK
    u16 flags;
    u8 pad_12[2];
};

/* 0x1C-byte weapon record (sWeaponInfo). */
struct WeaponInfo {
    u16 name; // ITEM_ID_*: index into sItemNameTextIds / sItemDescriptionTextIds
    u8 oneBasedIconId;
    u8 iconPalette;
    s32 price;
    u8 attackAnimKind; // weapon type: index into sWeaponAttackUpdateFuncs
    u8 pad_9;
    u8 attack;
    u8 defense;
    s8 stats[4]; // STR, CON, INT, LCK
    u16 attackAttributes;
    u8 graphicsIndex;
    u8 spriteSheetIndex;
    u8 animScriptIndex;
    u8 paletteIndex;
    u8 attackVariant;
    u8 hitTimer;
    u16 attackSound;
    u8 pad_1A[0x1C - 0x1A];
};

/* 0x10-byte usable item record (sConsumableInfo, Item_GetInfo type 2). */
struct ConsumableInfo {
    u16 name; // ITEM_ID_*: index into sItemNameTextIds
    u8 oneBasedIconId;
    u8 iconPalette;
    s32 price;
    u8 effect; // ItemMenu_UseItem: 1 HP, 2 MP, 3 status cure, ...
    u8 pad_9;
    u16 value;
    u8 pad_C[0x10 - 0xC];
};

extern const struct ConsumableInfo sConsumableInfo[];
extern const struct WeaponInfo sWeaponInfo[];
extern const struct ArmorInfo sArmorInfo[];

#endif
