#ifndef DATA_0E0B68_H
#define DATA_0E0B68_H

/* Data of asm/data/data_0E0B68.s used by C files. */

#include "types.h"
#include "structs/entity_func.h"

struct StatusEffectApplication {
    u16 initialCounter;
    u16 soundId;
};

/* Graphics resources of a red soul skill (sSkillGraphicsSets). */
struct SoulGraphicsResources {
    void *graphics;
    void *palette;
    void *spriteSheet;
};

// TODO: investigate Soma_InitEntity and the data
struct PlayerBodyBox {
    u8 x;
    u8 y;
    u8 width;
    u8 height;
};

struct BlueSoulForm {
    void (*func)(struct EwramData_EntityData *);
    u16 baseAttack;
    u16 attackAttributes;
    u16 song;
    u16 pad_A;
};

/* Blue soul info, indexed by equippedBlueSoul (12-byte records). */
struct BlueSoulInfo {
    EntityFunc updateFunc;
    u8 mpPerSecond;
    s8 activationFlags; // bit 1: active while the button is held (soul menu icon row)
    u16 effectParam;
    u32 effectValue; // e.g. the transformation form
};

/* Yellow soul info, indexed by equippedYellowSoul (12-byte records). */
struct YellowSoulInfo {
    EntityFunc updateFunc; // update function of the soul entity
    u16 allowUnforcedRestart; // nonzero: may be started without param_1 (YellowSoul_Restart)
    u16 effectParam; // -> unk_4FE
    s32 effectValue; // -> unk_500 (effect value)
};

#ifndef AOS_PC
extern u8 sSomaSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sSomaGfx[];
#endif
#ifndef AOS_PC
extern u8 sSomaAnimPalettes[];
#endif
#ifndef AOS_PC
extern u8 sJuliusFrameList[];
#endif
/* Wall probe sets: a count, then that many y offsets (px) tested against walls.
 * Stand is the default; Set2 is used while action flag 0x800000 is set, Set3 in
 * state 3 or with action flag 0x8000; Set1 is not referenced. */
extern const u8 sSomaWallProbesStand[];
extern const u8 sSomaWallProbesSet1[];
extern const u8 sSomaWallProbesSet2[];
extern const u8 sSomaWallProbesSet3[];
extern const u8 sSomaWallProbesBat[];
extern const u8 sSomaWallProbesDash[];
extern const u8 sSomaOffsets[];
extern const struct PlayerBodyBox sSomaStandingBodyBox[];
extern const struct PlayerBodyBox sSomaAirborneBodyBox[];
extern const struct PlayerBodyBox sSomaCrouchBodyBoxes[];
extern const struct PlayerBodyBox sSomaBatFormBodyBoxes[];
extern const u8 sSomaDiveAttackBoxFast[];
extern const u8 sSomaDiveAttackBoxSlow[];
extern const u16 sAttackPowerMultipliers[];
extern const struct StatusEffectApplication sStatusEffectApplications[];
extern const u8 sWeaponAttackEndTimes[];
#ifndef AOS_PC
extern struct SoulGraphicsResources sSkillGraphicsSets[];
#endif
extern const u8 sRedSoulCastAnims[][2];
extern const s32 sSkillProjectileLaunchVelocities[];
#ifndef AOS_PC
extern struct BlueSoulForm sBlueSoulForms[];
#endif
#ifndef AOS_PC
extern u8 sSkillCreakingSkullAngles[];
#endif
extern const u8 sSkillCreakingSkullSegmentFrames[];
extern const s16 sSkillCreakingSkullSegmentRadii[];
extern const struct BlueSoulInfo sBlueSoulInfo[];
extern const struct YellowSoulInfo sYellowSoulInfo[];

#endif /* DATA_0E0B68_H */
