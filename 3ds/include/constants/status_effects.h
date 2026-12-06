#ifndef STATUS_EFFECTS_CONSTANTS_H
#define STATUS_EFFECTS_CONSTANTS_H

/*
 * Bits of playerStatus.statusEffects (also bits 6..8 of an attack's
 * attributes). Poison and curse wear off with statusEffectTimers[0] / [1],
 * petrification when petrifyCounter is shaken down to zero.
 */
#define STATUS_EFFECT_POISON  1 /* STR, CON and INT quartered */
#define STATUS_EFFECT_CURSE   2 /* MP drained every 4 frames */
#define STATUS_EFFECT_PETRIFY 4 /* turned to stone, double damage taken */

#endif /* STATUS_EFFECTS_CONSTANTS_H */
