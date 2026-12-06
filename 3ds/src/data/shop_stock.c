/*
 * Shop data, generated from the ROM: sShopStock (everything the shop can
 * sell), the shop lists (count, then indices into sShopStock) and
 * sShopLists (one list per gameState.shopId).
 */
#include "types.h"
#include "constants/item_categories.h"
#include "constants/item_ids.h"
#include "data/data_4F1444.h"

#define SHOP_CONSUMABLE(id) { ITEM_CATEGORY_CONSUMABLE, (id) }
#define SHOP_WEAPON(id) { ITEM_CATEGORY_WEAPON, (id) - ITEM_ID_FIRST_WEAPON }
#define SHOP_ARMOR(id) { ITEM_CATEGORY_ARMOR, (id) - ITEM_ID_FIRST_ARMOR }

const struct ShopStockEntry sShopStock[] = {
    [0] = SHOP_CONSUMABLE(ITEM_ID_POTION),
    [1] = SHOP_CONSUMABLE(ITEM_ID_HIGH_POTION),
    [2] = SHOP_CONSUMABLE(ITEM_ID_SUPER_POTION),
    [3] = SHOP_CONSUMABLE(ITEM_ID_MEAT_STRIP),
    [4] = SHOP_CONSUMABLE(ITEM_ID_TASTY_MEAT),
    [5] = SHOP_CONSUMABLE(ITEM_ID_MIND_UP),
    [6] = SHOP_CONSUMABLE(ITEM_ID_HIGH_MIND_UP),
    [7] = SHOP_CONSUMABLE(ITEM_ID_MANA_PRISM),
    [8] = SHOP_CONSUMABLE(ITEM_ID_ANTI_VENOM),
    [9] = SHOP_CONSUMABLE(ITEM_ID_UNCURSE_POTION),
    [10] = SHOP_CONSUMABLE(ITEM_ID_POTATO_PANCAKE),
    [11] = SHOP_CONSUMABLE(ITEM_ID_BEEF_CURRY),
    [12] = SHOP_CONSUMABLE(ITEM_ID_RAMEN),
    [13] = SHOP_CONSUMABLE(ITEM_ID_CREAM_SODA),
    [14] = SHOP_CONSUMABLE(ITEM_ID_CREAM_PUFF),
    [15] = SHOP_CONSUMABLE(ITEM_ID_MILK),
    [16] = SHOP_CONSUMABLE(ITEM_ID_COFFEE),
    [17] = SHOP_CONSUMABLE(ITEM_ID_TEA),
    [18] = SHOP_CONSUMABLE(ITEM_ID_PUDDING),
    [19] = SHOP_CONSUMABLE(ITEM_ID_STRAWBERRY),
    [20] = SHOP_CONSUMABLE(ITEM_ID_MELON),
    [21] = SHOP_CONSUMABLE(ITEM_ID_GRAPES),
    [22] = SHOP_CONSUMABLE(ITEM_ID_PERSIMMON),
    [23] = SHOP_CONSUMABLE(ITEM_ID_ROTTEN_MEAT),
    [24] = SHOP_CONSUMABLE(ITEM_ID_SPOILED_MILK),
    [25] = SHOP_WEAPON(ITEM_ID_KNIFE),
    [26] = SHOP_WEAPON(ITEM_ID_BASELARD),
    [27] = SHOP_WEAPON(ITEM_ID_COMBAT_KNIFE),
    [28] = SHOP_WEAPON(ITEM_ID_SHORT_SWORD),
    [29] = SHOP_WEAPON(ITEM_ID_BASTARD_SWORD),
    [30] = SHOP_WEAPON(ITEM_ID_WHIP_SWORD),
    [31] = SHOP_WEAPON(ITEM_ID_BALMUNG),
    [32] = SHOP_WEAPON(ITEM_ID_GLADIUS),
    [33] = SHOP_WEAPON(ITEM_ID_MILICANS_SWORD),
    [34] = SHOP_WEAPON(ITEM_ID_RAHABS_SWORD),
    [35] = SHOP_WEAPON(ITEM_ID_DURANDAL),
    [36] = SHOP_WEAPON(ITEM_ID_LAEVATAIN),
    [37] = SHOP_WEAPON(ITEM_ID_MYSTLETAIN),
    [38] = SHOP_WEAPON(ITEM_ID_GRAM),
    [39] = SHOP_WEAPON(ITEM_ID_HRUNTING),
    [40] = SHOP_WEAPON(ITEM_ID_BURTGANG),
    [41] = SHOP_WEAPON(ITEM_ID_KALADBOLG),
    [42] = SHOP_WEAPON(ITEM_ID_VJAYA),
    [43] = SHOP_WEAPON(ITEM_ID_BROADSWORD),
    [44] = SHOP_WEAPON(ITEM_ID_SCIMITAR),
    [45] = SHOP_WEAPON(ITEM_ID_CLAYMORE),
    [46] = SHOP_WEAPON(ITEM_ID_GREAT_SWORD),
    [47] = SHOP_WEAPON(ITEM_ID_JOYEUSE),
    [48] = SHOP_WEAPON(ITEM_ID_DAINSLEF),
    [49] = SHOP_WEAPON(ITEM_ID_CLAIMH_SOLAIS),
    [50] = SHOP_WEAPON(ITEM_ID_ASCALON),
    [51] = SHOP_WEAPON(ITEM_ID_FINAL_SWORD),
    [52] = SHOP_WEAPON(ITEM_ID_BAMBOO_SWORD),
    [53] = SHOP_WEAPON(ITEM_ID_KATANA),
    [54] = SHOP_WEAPON(ITEM_ID_OSAFUNE),
    [55] = SHOP_WEAPON(ITEM_ID_ONIKIRI),
    [56] = SHOP_WEAPON(ITEM_ID_KUNITSUNA),
    [57] = SHOP_WEAPON(ITEM_ID_YASUTSUNA),
    [58] = SHOP_WEAPON(ITEM_ID_MURAMASA),
    [59] = SHOP_WEAPON(ITEM_ID_HAMMER),
    [60] = SHOP_WEAPON(ITEM_ID_WARHAMMER),
    [61] = SHOP_WEAPON(ITEM_ID_EXCALIBUR),
    [62] = SHOP_WEAPON(ITEM_ID_TALLHAMMER),
    [63] = SHOP_WEAPON(ITEM_ID_BATTLE_AXE),
    [64] = SHOP_WEAPON(ITEM_ID_DEATHS_SICKLE),
    [65] = SHOP_WEAPON(ITEM_ID_RAPIER),
    [66] = SHOP_WEAPON(ITEM_ID_ESTOC),
    [67] = SHOP_WEAPON(ITEM_ID_CUTALL),
    [68] = SHOP_WEAPON(ITEM_ID_SPEAR),
    [69] = SHOP_WEAPON(ITEM_ID_TRIDENT),
    [70] = SHOP_WEAPON(ITEM_ID_LANCE),
    [71] = SHOP_WEAPON(ITEM_ID_PARTIZAN),
    [72] = SHOP_WEAPON(ITEM_ID_GABOLG),
    [73] = SHOP_WEAPON(ITEM_ID_GUNGNER),
    [74] = SHOP_WEAPON(ITEM_ID_RONGINUS_SPEAR),
    [75] = SHOP_WEAPON(ITEM_ID_CESTUS),
    [76] = SHOP_WEAPON(ITEM_ID_KAISER_KNUCKLE),
    [77] = SHOP_WEAPON(ITEM_ID_MACH_PUNCH),
    [78] = SHOP_WEAPON(ITEM_ID_WHIP_KNUCKLE),
    [79] = SHOP_WEAPON(ITEM_ID_POISON_FIST),
    [80] = SHOP_WEAPON(ITEM_ID_HANDGUN),
    [81] = SHOP_WEAPON(ITEM_ID_SILVER_GUN),
    [82] = SHOP_WEAPON(ITEM_ID_POSITRON_RIFLE),
    [83] = SHOP_WEAPON(ITEM_ID_VALMANWAY),
    [84] = SHOP_ARMOR(ITEM_ID_CASUAL_CLOTHES),
    [85] = SHOP_ARMOR(ITEM_ID_CLOTH_TUNIC),
    [86] = SHOP_ARMOR(ITEM_ID_GYM_CLOTHES),
    [87] = SHOP_ARMOR(ITEM_ID_WAR_FATIGUES),
    [88] = SHOP_ARMOR(ITEM_ID_NINJA_SUIT),
    [89] = SHOP_ARMOR(ITEM_ID_SOLDIER_UNIFORM),
    [90] = SHOP_ARMOR(ITEM_ID_PITCH_BLACK_SUIT),
    [91] = SHOP_ARMOR(ITEM_ID_OLROXS_SUIT),
    [92] = SHOP_ARMOR(ITEM_ID_DRACULAS_TUNIC),
    [93] = SHOP_ARMOR(ITEM_ID_LEATHER_PLATE),
    [94] = SHOP_ARMOR(ITEM_ID_COPPER_PLATE),
    [95] = SHOP_ARMOR(ITEM_ID_IRON_PLATE),
    [96] = SHOP_ARMOR(ITEM_ID_STEEL_PLATE),
    [97] = SHOP_ARMOR(ITEM_ID_SILVER_PLATE),
    [98] = SHOP_ARMOR(ITEM_ID_GOLD_PLATE),
    [99] = SHOP_ARMOR(ITEM_ID_EVERSING),
    [100] = SHOP_ARMOR(ITEM_ID_SAMURAI_ARMOR),
    [101] = SHOP_ARMOR(ITEM_ID_SILK_ROBE),
    [102] = SHOP_ARMOR(ITEM_ID_ELFIN_ROBE),
    [103] = SHOP_ARMOR(ITEM_ID_DEATHS_ROBE),
    [104] = SHOP_ARMOR(ITEM_ID_DEMONS_MAIL),
    [105] = SHOP_ARMOR(ITEM_ID_ARMOR_OF_FIRE),
    [106] = SHOP_ARMOR(ITEM_ID_ARMOR_OF_WATER),
    [107] = SHOP_ARMOR(ITEM_ID_BLOCKING_MAIL),
    [108] = SHOP_ARMOR(ITEM_ID_ARMY_JACKET),
    [109] = SHOP_ARMOR(ITEM_ID_CAPE),
    [110] = SHOP_ARMOR(ITEM_ID_CRIMSON_CLOAK),
    [111] = SHOP_ARMOR(ITEM_ID_BLACK_CLOAK),
    [112] = SHOP_ARMOR(ITEM_ID_PENDANT),
    [113] = SHOP_ARMOR(ITEM_ID_HEART_PENDANT),
    [114] = SHOP_ARMOR(ITEM_ID_SCARF),
    [115] = SHOP_ARMOR(ITEM_ID_RED_SCARF),
    [116] = SHOP_ARMOR(ITEM_ID_ANCIENT_BELT),
    [117] = SHOP_ARMOR(ITEM_ID_BLACK_BELT),
    [118] = SHOP_ARMOR(ITEM_ID_SKULL_NECKLACE),
    [119] = SHOP_ARMOR(ITEM_ID_FLAME_NECKLACE),
    [120] = SHOP_ARMOR(ITEM_ID_SATANS_RING),
    [121] = SHOP_ARMOR(ITEM_ID_TEAR_OF_BLOOD),
    [122] = SHOP_ARMOR(ITEM_ID_LUCKY_CHARM),
    [123] = SHOP_ARMOR(ITEM_ID_RARE_RING),
    [124] = SHOP_ARMOR(ITEM_ID_SOUL_EATER_RING),
    [125] = SHOP_ARMOR(ITEM_ID_RUNE_RING),
    [126] = SHOP_ARMOR(ITEM_ID_SHERMAN_RING),
    [127] = SHOP_ARMOR(ITEM_ID_GOLD_RING),
    [128] = SHOP_CONSUMABLE(ITEM_ID_CASTLE_MAP_1),
    [129] = SHOP_CONSUMABLE(ITEM_ID_CASTLE_MAP_2),
};

const u8 sShopList0[] = {
    18,
    128, /* Castle Map 1 */
    129, /* Castle Map 2 */
    0, /* Potion */
    5, /* Mind Up */
    8, /* Anti Venom */
    9, /* Uncurse Potion */
    26, /* Baselard */
    27, /* Combat Knife */
    65, /* Rapier */
    59, /* Hammer */
    43, /* Broadsword */
    68, /* Spear */
    32, /* Gladius */
    44, /* Scimitar */
    53, /* Katana */
    93, /* Leather Plate */
    87, /* War Fatigues */
    94, /* Copper Plate */
    0, 0, 0, 0, 0, /* zero bytes after the list, not read by the shop code */
};

const u8 sShopList1[] = {
    31,
    128, /* Castle Map 1 */
    129, /* Castle Map 2 */
    0, /* Potion */
    5, /* Mind Up */
    8, /* Anti Venom */
    9, /* Uncurse Potion */
    26, /* Baselard */
    27, /* Combat Knife */
    65, /* Rapier */
    59, /* Hammer */
    43, /* Broadsword */
    68, /* Spear */
    32, /* Gladius */
    44, /* Scimitar */
    53, /* Katana */
    67, /* Cutall */
    60, /* Warhammer */
    66, /* Estoc */
    69, /* Trident */
    70, /* Lance */
    45, /* Claymore */
    71, /* Partizan */
    38, /* Gram */
    93, /* Leather Plate */
    87, /* War Fatigues */
    94, /* Copper Plate */
    89, /* Soldier Uniform */
    95, /* Iron Plate */
    108, /* Army Jacket */
    96, /* Steel Plate */
    110, /* Crimson Cloak */
    0, 0, 0, 0, /* zero bytes after the list, not read by the shop code */
};

const u8 sShopList2[] = {
    38,
    128, /* Castle Map 1 */
    129, /* Castle Map 2 */
    0, /* Potion */
    5, /* Mind Up */
    8, /* Anti Venom */
    9, /* Uncurse Potion */
    1, /* High Potion */
    6, /* High Mind Up */
    26, /* Baselard */
    27, /* Combat Knife */
    65, /* Rapier */
    59, /* Hammer */
    43, /* Broadsword */
    68, /* Spear */
    32, /* Gladius */
    44, /* Scimitar */
    53, /* Katana */
    67, /* Cutall */
    60, /* Warhammer */
    66, /* Estoc */
    69, /* Trident */
    70, /* Lance */
    45, /* Claymore */
    71, /* Partizan */
    38, /* Gram */
    50, /* Ascalon */
    93, /* Leather Plate */
    87, /* War Fatigues */
    94, /* Copper Plate */
    89, /* Soldier Uniform */
    95, /* Iron Plate */
    108, /* Army Jacket */
    96, /* Steel Plate */
    106, /* Armor Of Water */
    97, /* Silver Plate */
    98, /* Gold Plate */
    110, /* Crimson Cloak */
    124, /* Soul Eater Ring */
    0, 0, 0, 0, 0, /* zero bytes after the list, not read by the shop code */
};

struct ShopList *const sShopLists[] = {
    (struct ShopList *)sShopList0,
    (struct ShopList *)sShopList1,
    (struct ShopList *)sShopList2,
};
