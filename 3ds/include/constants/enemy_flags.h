#ifndef ENEMY_FLAGS_CONSTANTS_H
#define ENEMY_FLAGS_CONSTANTS_H

/* Bits of entity->enemyFlags. */
#define ENEMY_FLAG_NAME_SHOWN    1 /* name already shown in the HUD (set by Hud_RequestEnemyName; boss parts set it up front) */
#define ENEMY_FLAG_DEFEATED      2 /* rewards given (Enemy_DropRewards) or killed; no more hit checks or player tracking */
#define ENEMY_FLAG_TARGET_PLAYER 4 /* aim at the player, not at the selected target (enemyTarget / link partner) */

#endif /* ENEMY_FLAGS_CONSTANTS_H */
