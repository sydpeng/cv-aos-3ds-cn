#ifndef SOUL_STATE_FLAGS_CONSTANTS_H
#define SOUL_STATE_FLAGS_CONSTANTS_H

/*
 * Bits of playerStatus.soulStateFlags (effects of the active souls, see
 * Player_TestSoulStateFlags). The comment names the soul that sets the bit.
 */
#define SOUL_STATE_SLOW_FALL             0x100 /* Flying Armor */
#define SOUL_STATE_BAT_FORM              0x200 /* Giant Bat */
#define SOUL_STATE_DASH                  0x400 /* Black Panther */
#define SOUL_STATE_HOVER                 0x800 /* stops vertical movement in the air; no soul sets it */
#define SOUL_STATE_TRANSFORMED           0x1000 /* Devil, Manticore, Curly */
#define SOUL_STATE_INVINCIBLE            0x2000 /* Final Guard */
#define SOUL_STATE_WALK_ON_WATER         0x4000 /* Undine */
#define SOUL_STATE_SINK_IN_WATER         0x8000 /* Skula */
#define SOUL_STATE_ABSORB_HP             0x10000 /* Succubus */
#define SOUL_STATE_STEADFAST             0x20000 /* Iron Golem: no knockback */
#define SOUL_STATE_DAMAGE_TO_GOLD        0x40000 /* Mimic */
#define SOUL_STATE_DAMAGE_TO_MP          0x80000 /* Arc Demon */
#define SOUL_STATE_EAT_ROTTEN_FOOD       0x100000 /* Flesh Golem */
#define SOUL_STATE_SHOP_DISCOUNT         0x200000 /* Tsuchinoko; never tested, the shop compares equippedYellowSoul */
#define SOUL_STATE_JUMP_OUT_OF_KNOCKBACK 0x400000 /* Zombie Officer */
#define SOUL_STATE_CAST_DURING_ATTACK    0x800000 /* Dead Warrior: up + attack casts the red soul during a weapon attack */
#define SOUL_STATE_SEE_BREAKABLES        0x1000000 /* Peeping Eye */
#define SOUL_STATE_EXP_BONUS             0x2000000 /* Erinys */

#define SOUL_STATE_BLUE_SOUL_MASK        0x3F00 /* bits set by blue souls */
#define SOUL_STATE_YELLOW_SOUL_MASK      0x7FFC000 /* bits set by yellow souls */

#endif /* SOUL_STATE_FLAGS_CONSTANTS_H */
