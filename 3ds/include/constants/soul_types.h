#ifndef SOUL_TYPES_CONSTANTS_H
#define SOUL_TYPES_CONSTANTS_H

/*
 * Soul kinds (sEnemyData soulType, sKeySouls). Soul numbers are 1-based per
 * kind; the red, blue and yellow ones index sSomaRedSoulInfo, sBlueSoulInfo
 * and sYellowSoulInfo.
 */
#define SOUL_TYPE_RED     0 /* bullet souls, cast with up + attack */
#define SOUL_TYPE_BLUE    1 /* guardian souls, toggled or held */
#define SOUL_TYPE_YELLOW  2 /* enchanted souls, passive */
#define SOUL_TYPE_ABILITY 3 /* ability souls, always active */

#endif /* SOUL_TYPES_CONSTANTS_H */
