#ifndef DATA_4F1444_H
#define DATA_4F1444_H

/* Data of asm/data/data_4F1444.s used by C files. */

#include "types.h"
#include "doors.h"
#include "structs/ewram.h"
#include "data/rooms.h"

/* Flight parameters, e.g. sBaloreHandSteeringParams1 (BaloreHand_FadeIn). */
struct BaloreFlightSteeringParameters {
    /* 0x00 */ u16 offsetX;     // point relative to unk_508/unk_50A, mirrored when not flipX
    /* 0x02 */ u16 offsetY;
    /* 0x04 */ u16 targetAngle; // for unk_500, negated when not flipX
    /* 0x06 */ u16 turnStep;
    /* 0x08 */ s32 targetRadius;
    /* 0x0C */ s32 radiusStep;
    /* 0x10 */ s32 targetSpeed;
    /* 0x14 */ s32 stepSpeed;
};

struct FragmentSpec { s8 x,y; u8 frame; s8 vx,vy; u8 timer; } __attribute__((packed));

struct ArmPose {
    u16 angle;
    u16 dx;
    u16 dy;
    u8 layer;
    u8 flag;
};

struct WeaponFrame {
    s16 frame;
    s16 pad;
    s32 angle;
    s8 dx;
    s8 dy;
    u8 pad2[2];
};

/* One movement step of sNemesisScriptedAttackSteps; dx == 0x7FFF ends the table. */
struct NemesisAttackStep {
    s16 dx;       // pixels over the whole step, mirrored with flag bit 1
    s16 dy;
    s16 rotation; // total affine angle change
    u16 frames;
};

struct PartPoint {
    u16 point;
    s8 dx;
    s8 dy;
};

struct ParticleAnimEntry { u8 frame; u8 life; u16 pad; struct AnimScript *anim; };

struct ParticleTemplate {
    u8 animation, palette, layer, lifetime;
    s16 x, y;
    s32 vx, vy, ax, ay;
};

struct HitEffectEntry {
    u8 animation;
    u8 palette;
    u16 song;
};

struct GoldDrop { u16 amount; u16 pad_2; s32 message; u8 palette; u8 frame; u16 animated; };

struct TimedFragment {u32 frame;s16 x,y;u8 delay;u8 pad[3];};

struct PaletteTransition { void *data; u16 count,duration; };

/* Debris piece of EventSceneJuliusKeepsPromise_SpawnBlockDebris (8-byte records, 12 pieces). */
struct EventSceneJuliusKeepsPromiseDebrisDefinition {
    u8 frame;
    s8 dx;
    s8 dy;
    s8 vx;
    s8 vy;
    u8 initialTimer;
    u8 pad_6[2];
};

/* Palette animation step of EventSceneJuliusKeepsPromise_StepPaletteAnim (4 steps). */
struct EventSceneJuliusKeepsPromisePaletteStep {
    u8 *palette;
    u16 sourcePalette;
    u16 duration;
};

struct ParticleFrame {
    u8 *data;
    u16 size;
    u16 pad;
};

struct ParticleFrames {
    u16 count;
    u16 destination;
    struct ParticleFrame *frames;
};

struct ConversationTextList {
    u16 unused_0;
    u16 closingText;
    u16 count;
    u16 entries[1];
};

struct ConversationTextTable {
    u32 unused_0;
    struct ConversationTextList *lists[1];
};

struct BestiaryAttributeIcon {
    s32 tileColumn; // low four bits of the tile coordinate
    s32 tileRow; // row in the 16-column tile layout
};

struct ShopStockEntry {
    u8 type;
    u8 id;
    u8 pad_2[2];
};

struct ShopList {
    u8 count;
    u8 items[1];
};

struct WindowGfx {
    void *tiles;
    u8 *palette;
    void *layer;
};

/* Palette animation frame: palette data, palette slot, duration. */
struct BgPaletteCycleFrame {
    u8 *paletteResource;
    u16 sourcePalette;
    u16 duration;
};

/* Palette animation (variant spawnParam1 of object 0x07 type 1). */
struct BgPaletteCycle {
    u16 frameCount; // number of frames
    u16 destinationPalette;
    struct BgPaletteCycleFrame *frames;
};

struct BreakableBlockVariant {
    u16 graphicsIndex; // index into sBreakableBlockGraphics
    u8 paletteIndex; // palette
    u8 animFrame; // animation frame (animFrame)
    s8 collisionOffsetX;
    s8 collisionOffsetY;
    u8 collisionWidth;
    u8 collisionHeight;
    u8 spriteLayer; // layer (spriteLayer)
    u8 collisionMode; // mode (unk_4F8)
    u16 unused; /* never read by the code */
};

struct BreakableBlockGraphics {
    void *graphics; // graphics
    void *palette; // palette
    void *spriteSheet; // animation set
};

struct TriggerZoneTrigger {
    u16 type;
    u16 unused_2;
    s32 value;
    s16 x;
    s16 y;
    u16 width;
    u16 height;
};

struct BreakablePropGraphics {
    void *graphics;
    void *palette;
    void *sprites;
};

struct BreakablePropVariant {
    u8 graphics;
    u8 palette;
    u8 animation;
    u8 firstPieceFrame; // BreakableProp_SpawnPieces
    u8 pieceCount;
    u8 overlayFrame; // drawn every other two frames when nonzero (BreakableProp_Draw)
    u16 skipGroundSnap;
    u32 box;
};

struct BossRushReward
{
    u32 maxValue;
    s32 item;
};

/* Object 0x12 variants (spawnParam0). */
struct RoomDecorationVariantDefinition {
    void *graphics; // graphics
    void *palette; // palette
    void *spriteSheet; // animation set
    u8 paletteIndex; // palette index
    u8 animationIndex; // animation
    u8 pad_E;
    u8 spriteLayer; // layer (spriteLayer)
    u16 flags; // flags: 1 OBJ mode 1, 2 room coordinates, 4 no animation, 8 only near the screen
    u8 pad_12[2];
    EntityFunc updateFunc; // update, NULL for the plain animation
};

struct ObjectVariant { u8 *graphics; void *palette; void *sprites; u8 animation; u8 paletteIndex; u16 delay; }; /* delay: frames at each end */

/* A spawn point of object 0x25 (16.16 world coordinates). */
struct LegionWalkingCorpsePoint {
    s32 x;
    s32 y;
};

/* Biased bases for lookups by global item id: sWeaponInfoByGlobalId + 32 * 28
 * is sWeaponInfo, sArmorInfoByGlobalId + 91 * 20 is sArmorInfo. */
#ifndef AOS_PC
extern u8 sWeaponInfoByGlobalId[];
#endif
#ifndef AOS_PC
extern u8 sArmorInfoByGlobalId[];
#endif
extern const u16 sItemNameTextIds[]; /* name text ids */
extern const u16 sItemDescriptionTextIds[]; /* description text ids */
#ifndef AOS_PC
extern u8 sText8Font[][10]; // TODO: array or struct?
#endif
#ifndef AOS_PC
extern u8 sText12Font[][14]; // TODO: array or struct?
#endif
extern const struct GoldDrop sGoldDrops[];
extern const u8 sTimedParticleFrames[];
#ifndef AOS_PC
extern struct ParticleAnimEntry sParticleAnimEntries[];
#endif
#ifndef AOS_PC
extern u8 *const sPlayerFlashInfo[];
#endif
#ifndef AOS_PC
extern struct ParticleTemplate *sParticleTemplateLists[];
#endif
#ifndef AOS_PC
extern struct BgMapMetadata *const sPauseMenuBgMaps[];
#endif
/* Cursor frames for the four entries unk_4FC..4FF (ButtonConfigMenu_DrawCursor). */
extern const u8 sButtonConfigCursorFrames[];
#ifndef AOS_PC
extern u8 *sMenuCursorPalette;
#endif
extern const u16 sButtonConfigButtons[];
extern const u8 sButtonConfigDefaultChoices[4];
#ifndef AOS_PC
extern const u8 sButtonConfigChoiceSlots[4];
#endif
#ifndef AOS_PC
extern const struct BestiaryAttributeIcon sBestiaryAttributeIcons[];
#endif
#ifndef AOS_PC
extern u8 sGatePaletteAnim0[];
#endif
#ifndef AOS_PC
extern u8 sGatePaletteAnim1[];
#endif
extern const s32 sBgParticleScrollScale[];
extern const s32 sBgParticleCounts[];
extern const u16 sParallaxSpriteVariantOffsets[];
#ifndef AOS_PC
extern const u8 sParallaxSpriteEntries[];
#endif
#ifndef AOS_PC
extern struct BgPaletteCycle sBgPaletteCycles[];
#endif
#ifndef AOS_PC
extern struct WarpRoomEntry sWarpRoomEntries[];
#endif
#ifndef AOS_PC
extern struct BreakableBlockGraphics sBreakableBlockGraphics[];
#endif
extern const struct BreakableBlockVariant sBreakableBlockVariants[];
#ifndef AOS_PC
extern struct TriggerZoneTrigger *sTriggerZoneTriggerLists[];
#endif
#ifndef AOS_PC
extern struct BreakablePropGraphics sBreakablePropGraphics[];
#endif
extern const struct BreakablePropVariant sBreakablePropVariants[];
extern const u8 sBreakablePropDrops[][4];
extern const struct BossRushReward sBossRushRewards[];
#ifndef AOS_PC
extern const struct RoomDecorationVariantDefinition sRoomDecorationVariants[];
#endif
#ifndef AOS_PC
extern u8 sChaoticRealmVortexPaletteAnim[];
#endif
#ifndef AOS_PC
extern struct AnimScript sChaoticRealmVortexEffectAnimScriptVariant0[];
#endif
#ifndef AOS_PC
extern struct AnimScript sChaoticRealmVortexEffectAnimScript[];
#endif
extern const s16 sInputChallengePlatformLevelThresholds[];
#ifndef AOS_PC
extern u8 *sInputChallengePlatformLevelPatterns[];
#endif
#ifndef AOS_PC
extern struct ObjectVariant sVerticalPlatformVariants[];
#endif
#ifndef AOS_PC
extern struct ObjectVariant sHorizontalPlatformVariants[];
#endif
extern const u8 sLegionWalkingCorpseAnimScript0[];
extern const u8 sLegionWalkingCorpseAnimScript1[];
extern const u8 sLegionWalkingCorpseAnimScript2[];
#ifndef AOS_PC
extern const struct LegionWalkingCorpsePoint *const sLegionWalkingCorpsePoints[];
#endif
extern const u32 sLegionWalkingCorpsePointIndices[];
#ifndef AOS_PC
extern u8 sGardenAnimatedPropPaletteAnim[];
#endif
extern const u8 sProximityBurstAnimScript[];
#ifndef AOS_PC
extern struct BgMapMetadata *sShopBgMaps[];
#endif
extern const struct EventSceneJuliusKeepsPromiseDebrisDefinition sEventSceneJuliusKeepsPromiseDebrisDefinitions[];
#ifndef AOS_PC
extern const struct EventSceneJuliusKeepsPromisePaletteStep sEventSceneJuliusKeepsPromisePaletteSteps[];
#endif
extern const s8 sEventScenePrologueBattleUnusedDebris[];
extern const s8 sEventScenePrologueBattleDebris[];
#ifndef AOS_PC
extern const u8 sEventSceneMeetGrahamAnimList[];
#endif
#ifndef AOS_PC
extern struct ParticleFrames sEventSceneEndingParticleFrames;
#endif
extern const struct TimedFragment sEventSceneEndingTimedFragments[9];
#ifndef AOS_PC
extern struct PaletteTransition sEventSceneEndingPaletteTransitions[];
#endif
#ifndef AOS_PC
extern struct ConversationTextTable sConversationTextTable;
#endif
extern const struct ShopStockEntry sShopStock[];
extern struct ShopList *const sShopLists[];
#ifndef AOS_PC
extern struct WindowGfx sTextWindowGfx[];
#endif
// Not const: the original code reloads it after stores (agbcc CSEs const reads).
extern u8 sTextWindowScrollOffsets[];
extern const struct HitEffectEntry sHitEffects[];
#ifndef AOS_PC
extern struct AnimScript sManticoreWalkAnimScript;
#endif
#ifndef AOS_PC
extern u8 sGiantGhostPaletteAnim[];
#endif
#ifndef AOS_PC
extern const u8 *const sGolemPartPoses[];
#endif
#ifndef AOS_PC
extern const s32 *const sGolemPartAngles[];
#endif
#ifndef AOS_PC
extern struct AnimScript sHeadhunterAnimScript0;
#endif
#ifndef AOS_PC
extern struct AnimScript sHeadhunterAnimScript1;
#endif
#ifndef AOS_PC
extern struct AnimScript sHeadhunterAnimScript2;
#endif
extern const u8 sPeepingEyeMoveSteps[];
#ifndef AOS_PC
extern u8 *sPeepingEyeAnimSets[];
#endif
#ifndef AOS_PC
extern const u8 *const sGreatArmorPartPoses[];
#endif
#ifndef AOS_PC
extern const s32 *const sGreatArmorPartAngles[];
#endif
#ifndef AOS_PC
extern const s8 *const sDevilPartPoses[];
#endif
#ifndef AOS_PC
extern const s32 *const sDevilPartAngles[];
#endif
#ifndef AOS_PC
extern const u8 *const sCreakingSkullPartPoses[];
#endif
#ifndef AOS_PC
extern const s32 *const sCreakingSkullPartAngles[];
#endif
extern const u8 sBiphronShotAnimScript[];
#ifndef AOS_PC
extern const u8 *const sStolasPartPoses[];
#endif
#ifndef AOS_PC
extern const s32 *const sStolasPartAngles[];
#endif
extern const u8 sLegionAnimScript0[];
extern const u8 sLegionAnimScript1[];
extern const u8 sLegionAnimScript2[];
#ifndef AOS_PC
extern u8 sLegionPaletteAnim0[];
#endif
#ifndef AOS_PC
extern u8 sLegionPaletteAnim1[];
#endif
#ifndef AOS_PC
extern struct AnimScript sLegionAnimScript3[];
#endif
#ifndef AOS_PC
extern struct AnimScript sLegionDestructibleFragmentAnimScript[];
#endif
extern const u8 sLegionFragmentBreakAnimScript[];
extern const u8 sLegionCirclePartAnimScript[];
extern const u8 sLegionCircleCoreAnimScript[];
extern const u8 sKyomaDemonEmergeAnimScript[];
#ifndef AOS_PC
extern struct AnimScript sKyomaDemonHitAnimScript;
#endif
#ifndef AOS_PC
extern u8 sChaos2PaletteSequence0[];
#endif
#ifndef AOS_PC
extern u8 sChaos2PaletteSequence1[];
#endif
#ifndef AOS_PC
extern u8 sChaos2PaletteSequence2[];
#endif
#ifndef AOS_PC
extern u8 sChaos2PaletteSequence3[];
#endif
#ifndef AOS_PC
extern struct AnimScript sChaos2SparkAnimScript;
#endif
#ifndef AOS_PC
extern struct AnimScript sTsuchinokoHitAnimScript;
#endif
#ifndef AOS_PC
extern struct AnimScript sSkyFishFlyAnimScript;
#endif
#ifndef AOS_PC
extern struct AnimScript sSkyFishHitAnimScript;
#endif
#ifndef AOS_PC
extern const s16 *const sBigGolemPartPoses[];
#endif
#ifndef AOS_PC
extern const s32 *const sBigGolemPartAngles[];
#endif
extern const u8 sDryadEffectAnimList[];
extern const s16 sWaiterSkeletonWalkProfile[];
#ifndef AOS_PC
extern s32 sSkullArcherPatterns[];
#endif
extern const s16 sSkullArcherWalkProfile[];
#ifndef AOS_PC
extern struct WeaponFrame *sMinotaurAxeFrames[];
#endif
extern const s16 sMinotaurWalkProfile[];
/* Axe Armor walk speeds per animation frame. */
extern const s16 sAxeArmorWalkProfile[];
extern const s16 sDiscArmorWalkProfile[];
extern const s16 sBomberRockArmorWalkProfile[];
extern const s16 sBomberArmorBombWalkProfile[];
extern const struct BaloreFlightSteeringParameters sBaloreHandSteeringParams0[];
extern const struct BaloreFlightSteeringParameters sBaloreHandSteeringParams1[];
extern const struct BaloreFlightSteeringParameters sBaloreHandSteeringParams2[];
extern const struct BaloreFlightSteeringParameters sBaloreHandSwipeParams[];
extern const struct BaloreFlightSteeringParameters sBaloreHandSteeringParams3[];
#ifndef AOS_PC
extern const u8 sBaloreEyeAnimOffsets[];
#endif
#ifndef AOS_PC
extern const u8 sBalorePartAnimOffsets[];
#endif
#ifndef AOS_PC
extern const u8 sBaloreIntroFlashPalettes[4];
#endif
extern const struct BaloreFlightSteeringParameters sBaloreHandBSteeringParams0[];
extern const struct BaloreFlightSteeringParameters sBaloreHandBSteeringParams1[];
extern const struct BaloreFlightSteeringParameters sBaloreHandBSteeringParams2[];
extern const s16 sChronomageWalkProfile[];
extern const s16 sDeadWarriorWalkProfile[];
extern const s16 sNightmareWalkProfile[];
extern const s16 sStudentWitchWalkProfile[];
extern const s16 sWitchGroundProjectileWalkProfile[];
extern const u8 sManEaterPartSlots[][4];
extern const s16 sKillerMantleWalkProfile[];
extern const s16 sCockatriceFamilyWalkProfile[];
extern const struct ArmPose sDeathWeaponArmPoses[];
extern const s16 sEvilButcherWalkProfile[];
extern const s16 sKickerSkeletonWalkProfile[];
extern const s16 sSlimeWalkProfile[];
extern const u16 sSlimeSurfaceTurnTargets[];
extern const struct PartPoint sSkeletonPartPoints[];
extern const s16 sSkeletonWalkProfile[];
extern const s8 sSkeletonDeathPieceOffsets[][6];
extern const struct NemesisAttackStep sNemesisScriptedAttackSteps[];
extern const s32 sNemesisAttackSets[][9];
/* 6 bytes per child index; byte 1 is a y offset (s8). */
#ifndef AOS_PC
extern s8 sKillerDollPartOffsets[][6];
#endif
/* 6 bytes per child index; byte 1 is a y offset (s8). */
#ifndef AOS_PC
extern s8 sLightningDollPartOffsets[][6];
#endif
#ifndef AOS_PC
extern s16 sBeamSkeletonWalkProfile[];
#endif
#ifndef AOS_PC
extern const s8 sBeamSkeletonDeathPieceOffsets[][6];
#endif
extern const s8 sNeedlesDeathParts[5][6];
extern const s16 sBuerWalkProfile[];
extern const s16 sBaelWalkProfile[];
extern const s16 sAlastorAttackSegments[][4];
extern const s32 sAlastorAttackSets[][9];
extern const s32 sMandragoraAttackBox[];
extern const s32 sMandragoraTerminalPartAttackBox[];
#ifndef AOS_PC
extern const s8 sMandragoraDeathParts[5][6];
#endif
extern const s16 sBelmontMoveProfile[];
extern const struct RoomEntityRecord sBelmontSceneObjects[];
extern const u16 sBelmontMeleeSounds[];
#ifndef AOS_PC
extern struct FragmentSpec sFragmentSpecs[];
#endif
extern const struct RoomEntityRecord sGrahamSceneObjects[];
#ifndef AOS_PC
extern struct AnimScript sRecoveryPickupParticleAnimScript[];
#endif
#ifndef AOS_PC
extern u8 sDebugTestEnemyAnimScripts[];
#endif

#endif /* DATA_4F1444_H */
