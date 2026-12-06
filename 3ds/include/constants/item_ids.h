#ifndef ITEM_IDS_CONSTANTS_H
#define ITEM_IDS_CONSTANTS_H

/*
 * Global item ids: index into sItemNameTextIds / sItemDescriptionTextIds and
 * the value of the records' name field. Consumables (sConsumableInfo) come
 * first, then weapons (sWeaponInfo) and armor / accessories (sArmorInfo).
 * Enemy drops (sEnemyData dropItem0/1) store the id + 1, 0 = none. The
 * names are the English item names of the game.
 */
#define ITEM_ID_POTION           0x00
#define ITEM_ID_HIGH_POTION      0x01
#define ITEM_ID_SUPER_POTION     0x02
#define ITEM_ID_MEAT_STRIP       0x03
#define ITEM_ID_TASTY_MEAT       0x04
#define ITEM_ID_MIND_UP          0x05
#define ITEM_ID_HIGH_MIND_UP     0x06
#define ITEM_ID_MANA_PRISM       0x07
#define ITEM_ID_ANTI_VENOM       0x08
#define ITEM_ID_UNCURSE_POTION   0x09
#define ITEM_ID_POTATO_PANCAKE   0x0A
#define ITEM_ID_BEEF_CURRY       0x0B
#define ITEM_ID_RAMEN            0x0C
#define ITEM_ID_CREAM_SODA       0x0D
#define ITEM_ID_CREAM_PUFF       0x0E
#define ITEM_ID_MILK             0x0F
#define ITEM_ID_COFFEE           0x10
#define ITEM_ID_TEA              0x11
#define ITEM_ID_PUDDING          0x12
#define ITEM_ID_STRAWBERRY       0x13
#define ITEM_ID_MELON            0x14
#define ITEM_ID_GRAPES           0x15
#define ITEM_ID_PERSIMMON        0x16
#define ITEM_ID_ROTTEN_MEAT      0x17
#define ITEM_ID_SPOILED_MILK     0x18
#define ITEM_ID_SKULL_KEY        0x19
#define ITEM_ID_ANCIENT_BOOK_1   0x1A
#define ITEM_ID_ANCIENT_BOOK_2   0x1B
#define ITEM_ID_ANCIENT_BOOK_3   0x1C
#define ITEM_ID_CASTLE_MAP_1     0x1D
#define ITEM_ID_CASTLE_MAP_2     0x1E
#define ITEM_ID_CASTLE_MAP_3     0x1F

#define ITEM_ID_KNIFE            0x20
#define ITEM_ID_BASELARD         0x21
#define ITEM_ID_COMBAT_KNIFE     0x22
#define ITEM_ID_SHORT_SWORD      0x23
#define ITEM_ID_BASTARD_SWORD    0x24
#define ITEM_ID_WHIP_SWORD       0x25
#define ITEM_ID_GLADIUS          0x26
#define ITEM_ID_GRAM             0x27
#define ITEM_ID_MILICANS_SWORD   0x28
#define ITEM_ID_HRUNTING         0x29
#define ITEM_ID_MYSTLETAIN       0x2A
#define ITEM_ID_RAHABS_SWORD     0x2B
#define ITEM_ID_DURANDAL         0x2C
#define ITEM_ID_LAEVATAIN        0x2D
#define ITEM_ID_BURTGANG         0x2E
#define ITEM_ID_KALADBOLG        0x2F
#define ITEM_ID_VJAYA            0x30
#define ITEM_ID_BALMUNG          0x31
#define ITEM_ID_BROADSWORD       0x32
#define ITEM_ID_SCIMITAR         0x33
#define ITEM_ID_CLAYMORE         0x34
#define ITEM_ID_GREAT_SWORD      0x35
#define ITEM_ID_JOYEUSE          0x36
#define ITEM_ID_DAINSLEF         0x37
#define ITEM_ID_ASCALON          0x38
#define ITEM_ID_CLAIMH_SOLAIS    0x39
#define ITEM_ID_FINAL_SWORD      0x3A
#define ITEM_ID_BAMBOO_SWORD     0x3B
#define ITEM_ID_KATANA           0x3C
#define ITEM_ID_OSAFUNE          0x3D
#define ITEM_ID_ONIKIRI          0x3E
#define ITEM_ID_KUNITSUNA        0x3F
#define ITEM_ID_YASUTSUNA        0x40
#define ITEM_ID_MURAMASA         0x41
#define ITEM_ID_HAMMER           0x42
#define ITEM_ID_WARHAMMER        0x43
#define ITEM_ID_EXCALIBUR        0x44
#define ITEM_ID_TALLHAMMER       0x45
#define ITEM_ID_BATTLE_AXE       0x46
#define ITEM_ID_DEATHS_SICKLE    0x47
#define ITEM_ID_RAPIER           0x48
#define ITEM_ID_ESTOC            0x49
#define ITEM_ID_CUTALL           0x4A
#define ITEM_ID_SPEAR            0x4B
#define ITEM_ID_TRIDENT          0x4C
#define ITEM_ID_LANCE            0x4D
#define ITEM_ID_PARTIZAN         0x4E
#define ITEM_ID_GABOLG           0x4F
#define ITEM_ID_GUNGNER          0x50
#define ITEM_ID_RONGINUS_SPEAR   0x51
#define ITEM_ID_CESTUS           0x52
#define ITEM_ID_KAISER_KNUCKLE   0x53
#define ITEM_ID_MACH_PUNCH       0x54
#define ITEM_ID_WHIP_KNUCKLE     0x55
#define ITEM_ID_POISON_FIST      0x56
#define ITEM_ID_HANDGUN          0x57
#define ITEM_ID_SILVER_GUN       0x58
#define ITEM_ID_POSITRON_RIFLE   0x59
#define ITEM_ID_VALMANWAY        0x5A

#define ITEM_ID_CASUAL_CLOTHES   0x5B
#define ITEM_ID_CLOTH_TUNIC      0x5C
#define ITEM_ID_GYM_CLOTHES      0x5D
#define ITEM_ID_WAR_FATIGUES     0x5E
#define ITEM_ID_NINJA_SUIT       0x5F
#define ITEM_ID_SOLDIER_UNIFORM  0x60
#define ITEM_ID_PITCH_BLACK_SUIT 0x61
#define ITEM_ID_OLROXS_SUIT      0x62
#define ITEM_ID_DRACULAS_TUNIC   0x63
#define ITEM_ID_LEATHER_PLATE    0x64
#define ITEM_ID_COPPER_PLATE     0x65
#define ITEM_ID_IRON_PLATE       0x66
#define ITEM_ID_STEEL_PLATE      0x67
#define ITEM_ID_SILVER_PLATE     0x68
#define ITEM_ID_GOLD_PLATE       0x69
#define ITEM_ID_EVERSING         0x6A
#define ITEM_ID_SAMURAI_ARMOR    0x6B
#define ITEM_ID_SILK_ROBE        0x6C
#define ITEM_ID_ELFIN_ROBE       0x6D
#define ITEM_ID_DEATHS_ROBE      0x6E
#define ITEM_ID_DEMONS_MAIL      0x6F
#define ITEM_ID_ARMOR_OF_FIRE    0x70
#define ITEM_ID_ARMOR_OF_WATER   0x71
#define ITEM_ID_BLOCKING_MAIL    0x72
#define ITEM_ID_ARMY_JACKET      0x73
#define ITEM_ID_CAPE             0x74
#define ITEM_ID_CRIMSON_CLOAK    0x75
#define ITEM_ID_BLACK_CLOAK      0x76
#define ITEM_ID_PENDANT          0x77
#define ITEM_ID_HEART_PENDANT    0x78
#define ITEM_ID_SCARF            0x79
#define ITEM_ID_RED_SCARF        0x7A
#define ITEM_ID_ANCIENT_BELT     0x7B
#define ITEM_ID_BLACK_BELT       0x7C
#define ITEM_ID_SKULL_NECKLACE   0x7D
#define ITEM_ID_FLAME_NECKLACE   0x7E
#define ITEM_ID_SATANS_RING      0x7F
#define ITEM_ID_TEAR_OF_BLOOD    0x80
#define ITEM_ID_LUCKY_CHARM      0x81
#define ITEM_ID_RARE_RING        0x82
#define ITEM_ID_SOUL_EATER_RING  0x83
#define ITEM_ID_RUNE_RING        0x84
#define ITEM_ID_SHERMAN_RING     0x85
#define ITEM_ID_GOLD_RING        0x86
#define ITEM_ID_CHAOS_RING       0x87

#define ITEM_ID_FIRST_WEAPON ITEM_ID_KNIFE
#define ITEM_ID_FIRST_ARMOR  ITEM_ID_CASUAL_CLOTHES
#define ITEM_COUNT           136

#endif /* ITEM_IDS_CONSTANTS_H */
