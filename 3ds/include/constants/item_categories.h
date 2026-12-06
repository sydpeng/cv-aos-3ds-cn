#ifndef ITEM_CATEGORIES_CONSTANTS_H
#define ITEM_CATEGORIES_CONSTANTS_H

/*
 * Item categories as used by Item_GetInfo and the shop: the category selects
 * the record table, the index is relative to that table.
 */
#define ITEM_CATEGORY_GOLD       1 /* Pickup_CreateItem only: gold, the index selects sGoldDrops */
#define ITEM_CATEGORY_CONSUMABLE 2 /* sConsumableInfo */
#define ITEM_CATEGORY_WEAPON     3 /* sWeaponInfo */
#define ITEM_CATEGORY_ARMOR      4 /* sArmorInfo */

#endif
