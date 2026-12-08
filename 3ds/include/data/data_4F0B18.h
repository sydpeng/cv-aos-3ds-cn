#ifndef DATA_4F0B18_H
#define DATA_4F0B18_H

/* Data of asm/data/data_4F0B18.s used by C files. */

#include "types.h"
#include "structs/equipment_stats.h"

struct SoulKey {
    u8 soulType;
    u8 oneBasedSoulId;
    u8 pad_2[0x4 - 0x2];
};

/* Red soul skill parameters (sRedSoulShotInfo, 0x18 bytes, indexed by the
 * soul's parameter). */
struct RedSoulShotInfo {
    s32 velX;
    s32 velY;
    s32 accelY; // gravity
    u8 graphicsIndex; // into sSkillGraphicsSets
    u8 frame;
    u8 animation;
    u8 param; // palette (bone souls) / animation flags (skill shots)
    u16 song;
    u16 flags;
    u16 spin;
    u16 pad_16;
};

struct BladeSoulVariant {
    void *graphics;
    void *palette;
    void *spriteSheet;
    u8 animFrame;
    u8 unused_D;
    u8 paletteIndex;
    u8 sticksToWall; /* 0: bounces off a wall (clank, spins away); else stays and blinks out */
};

#ifndef AOS_PC
extern u8 *sSomaDashFormAnims[];
#endif
#ifndef AOS_PC
extern u8 sPlayerStatusIconPalettes[];
#endif
#ifndef AOS_PC
extern void *sWeaponGfxTable[];
#endif
#ifndef AOS_PC
extern void *sWeaponSpriteSheetTable[];
#endif
#ifndef AOS_PC
extern u8 *sWeaponAttackAnims[];
#endif
extern const u16 sWeaponSwingSounds[];
extern const u16 sJuliusWhipSounds[];
extern const struct WeaponInfo sUnarmedWeaponInfo;
extern const struct BladeSoulVariant sBladeSoulVariants[];
extern const struct RedSoulShotInfo sRedSoulShotInfo[];
extern const s16 sSkillStudentWitchWalkProfile[];
#ifndef AOS_PC
extern const u16 sSkillSirenNotes[];
#endif
#ifndef AOS_PC
extern const u8 sSkillUneWalkProfile[];
#endif
extern const s16 sRedSoulWalkProbe[];
extern const s16 sSkillGladiatorWalkProfile[];
#ifndef AOS_PC
extern u8 sSkillCreakingSkullFrames[];
#endif
#ifndef AOS_PC
extern u8 sSkillCreakingSkullBiteFrames[];
#endif
extern const struct SoulKey sKeySouls[];
extern const s16 sJuliusHolyWaterFlameWalkProfile[];

#endif /* DATA_4F0B18_H */
