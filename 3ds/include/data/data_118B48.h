#ifndef DATA_118B48_H
#define DATA_118B48_H

/* Data of asm/data/data_118B48.s used by C files. */

#include "types.h"
#include "structs/ewram.h"

struct OrbitSpeed {
    s16 x;
    s16 y;
};

struct MarkFrames {
    s32 v[3];
};

struct HaloOffset { s32 x; s32 y; };

struct HaloOffsets { struct HaloOffset o[3]; };

struct ChaosAngleFrames { u16 entries[13][2]; };

struct SingleFrameAnimation {
    u16 count;
    u16 format;
    u8 frame;
    u8 duration;
    u16 unk_6;
};

struct GrahamSpawnTable { s32 coordinate[10]; };

struct Wait16 { s32 t[16]; };

struct Wait8 { s32 t[8]; };

struct BurstOffset { s16 x, y; };

struct FragmentPoint { s16 x,y; };

/* Graphics of a head stack enemy type (sHeadStackDebrisGraphics, indexed by type). */
struct HeadStackGraphics {
    void *graphics;
    void *palette;
    void *spriteSheet;
    u8 firstDebrisFrame;
    u8 lastDebrisFrame;
    u8 pad_E[2];
};

struct ShellRadii {
    s32 r[2][3];
};

union MimicAnimation { u32 words[2]; u8 bytes[8]; };

struct StolasPreviewAnimation {
    u16 stepCount;
    u16 type;
    u8 frame;
    u8 duration;
    u16 unk_6;
};

struct PartOffset { u16 index; s8 x, y; };

struct AnimViewerFrame
{
    u32 scriptHeader;
    u8 frame;
    u8 pad_5[3];
};

struct TalkTable { u8 entry[7][8]; };

extern const u8 sEventSceneEndingPieceEmitterFrames[];
extern const u8 sEventSceneEndingPieceEmitterAltFrames[];
#ifndef AOS_PC
extern s32 sEventSceneEndingCenterEffectOffsets[21];
#endif
#ifndef AOS_PC
extern struct TalkTable sEventSceneMinaTalkTalkTable;
#endif
/* Seven (x, y) s16 margin pairs at ROM 0x08118D08, copied by EntityIsOutsideScreen.
 * Declared as bytes: the original calls memcpy instead of an inline copy. */
extern const u8 sOffscreenMargins[];
#ifndef AOS_PC
extern const struct AnimViewerFrame sAnimViewerInitialFrame;
#endif
#ifndef AOS_PC
extern const char sAssertFileLtInline[];
#endif
#ifndef AOS_PC
extern const char sAssertExprOpdId[];
#endif
extern const u8 sArachneLegsFrames[];
extern const u8 sGolemFrames[11];
extern const u8 sGolemFrames65[11];
extern const u8 sGolemFrames22[11];
extern const u8 sGolemFrames22Rare[11];
extern const u8 sGolemFrames50[11];
extern const u8 sGolemAnchors[11];
extern const s8 sGolemOrder[11];
extern const s8 sGolemOrder50[11];
extern const u8 sGolemHopTimes[4];
extern const u8 sGolemLandTimes[4];
extern const s8 sGolemChain[11];
extern const u8 sGolemStompRaiseTimes[4];
extern const u8 sGolemStompHoldTimes[4];
extern const u8 sGolemPunchWindupTimes[4];
extern const u8 sGolemPunchHoldTimes[4];
extern const u8 sGolemDelay[4];
#ifndef AOS_PC
extern u8 sHeadhunterGfx[];
#endif
extern const struct SingleFrameAnimation sHeadhunterFrameAnim;
extern const struct SingleFrameAnimation sHeadhunterAttackTipFrameAnim;
extern const struct SingleFrameAnimation sHeadhunterAttackSegmentFrameAnim;
extern const s8 sTritonSpearOffsets[32];
extern const struct SingleFrameAnimation sPeepingEyeFrameAnim;
extern const struct SingleFrameAnimation sGorgonFrameAnim;
extern const s8 sGorgonWalk[16];
extern const s8 sGorgonTurn[12];
extern const u8 sGreatArmorPartOrder[14];
extern const u8 sGreatArmorFrames67[14];
extern const u8 sGreatArmorFrames69[14];
extern const u8 sGreatArmorAnchors[14];
extern const s8 sGreatArmorChain[14];
extern const s8 sGreatArmorWalkTimes0[3];
extern const s8 sGreatArmorWalkTimes1[3];
extern const s8 sGreatArmorWalkTimes2[3];
extern const s8 sGreatArmorAttackTimes0[3];
extern const s8 sGreatArmorAttackTimes1[3];
extern const s8 sGreatArmorAttackTimes3[3];
extern const s8 sGreatArmorAttackTimes4[3];
extern const s8 sGreatArmorAttackTimes5[3];
extern const s8 sGreatArmorAttackTimes6[3];
extern const s8 sGreatArmorAttackTimes7[3];
extern const s8 sGreatArmorAttackTimes8[3];
extern const u8 sGreatArmorPartTimers[14];
extern const s16 sGreatArmorPartOffsets[14];
extern const u8 sDevilFrames30[8];
extern const u8 sDevilFrames48[8];
extern const u8 sDevilAnchors[8];
extern const s8 sDevilOrder[8];
extern const s8 sDevilUnusedTable[8];
extern const u8 sDevilPartTimers[8];
extern const u8 sCreakingSkullFrames0[13];
extern const u8 sCreakingSkullAnchors[13];
extern const s8 sCreakingSkullOrder[13];
extern const s8 sCreakingSkullChain[13];
extern const u8 sCreakingSkullTimes0[2];
extern const u8 sCreakingSkullTimes1[2];
extern const u8 sCreakingSkullTimes2[2];
extern const u8 sCreakingSkullPhaseTimes[2];
extern const u8 sCreakingSkullSwingTimes[3];
extern const u8 sCreakingSkullArmTimes[3];
extern const u8 sCreakingSkullSpitTimes[3];
extern const u8 sCreakingSkullPartTimers[13];
#ifndef AOS_PC
extern union MimicAnimation sMimicAnimation;
#endif
extern const struct StolasPreviewAnimation sStolasPreviewAnimation;
extern const u8 sStolasFrames0[6];
extern const u8 sStolasAnchors[6];
extern const s8 sStolasPartOrder[6];
extern const u8 sStolasPartUnusedTable[13];
#ifndef AOS_PC
extern u8 sLegionGfx[];
#endif
extern const struct ShellRadii sLegionShellRadii;
extern const s16 sGladiatorOffsetsA[12];
extern const s16 sGladiatorOffsetsB[12];
extern const s16 sGladiatorBodyDy[4];
extern const s16 sGladiatorBodyDx[12];
extern const s16 sGladiatorArmDx[12];
#ifndef AOS_PC
extern u8 sChaosGfx[];
#endif
extern const struct MarkFrames sChaosMarkFrames;
#ifndef AOS_PC
extern const struct HaloOffsets sChaosMarkOffsets;
#endif
#ifndef AOS_PC
extern u8 sChaos2Gfx[];
#endif
extern const struct ChaosAngleFrames sChaos2ShotAngleFrames;
extern const u8 sChaos2SnakeUnusedBytes[];
extern const u16 sChaos2SnakePath0[];
extern const u16 sChaos2SnakePath1[];
extern const u16 sChaos2SnakeUnusedPath[];
extern const u16 sChaos2SnakePath2[];
extern const u8 sBigGolemFrames[14];
extern const u8 sBigGolemAnchors[14];
extern const s8 sBigGolemOrder[14];
extern const s8 sBigGolemChain[14];
extern const s8 sBigGolemOrderA[14];
extern const s8 sBigGolemOrderB[14];
extern const s8 sBigGolemOrderC[14];
extern const u8 sBigGolemPartTimers[14];
extern const s16 sBigGolemPartOffsets[14];
extern const struct PartOffset sWaiterSkeletonTrayOffsets[];
#ifndef AOS_PC
extern struct HeadStackGraphics sHeadStackDebrisGraphics[];
#endif
#ifndef AOS_PC
extern u8 sBaloreGfx[];
#endif
#ifndef AOS_PC
extern u8 sBaloreGfx2[];
#endif
#ifndef AOS_PC
extern const struct OrbitSpeed sBaloreIntroPieceOrbitSpeeds[16];
#endif
/* x offset of the Cockatrice/Basilisk part (CockatriceFamilyPart_FollowOwner). */
extern const u16 sCockatricePartOffsets[];
#ifndef AOS_PC
extern u8 sDeathGfx[];
#endif
extern const u8 sDeathFirstPhaseAnims[];
#ifndef AOS_PC
extern const u16 sNemesisTurn[3];
#endif
#ifndef AOS_PC
extern s16 sBuerPositions[8][2];
#endif
extern const s16 sBaelPositions[8][2];
#ifndef AOS_PC
extern u8 sBelmontGfx[];
#endif
extern const struct SolidObjectCallbackStorage sBelmontWeaponSolidCallbacks;
#ifndef AOS_PC
extern u8 sGrahamFirstFormGfx[];
#endif
extern const struct GrahamSpawnTable sGrahamSpawnTable;
extern const struct Wait16 sGrahamSidePartRiseWait;
extern const struct Wait8 sGrahamSidePartWaitA;
extern const struct Wait8 sGrahamSidePartWaitB;
extern const s16 sGrahamAttackerPositions[32][2];
extern const u8 sGrahamPartSteps[];
extern const struct BurstOffset sBossDefeatBurstOffsets[4][15];
#ifndef AOS_PC
extern struct FragmentPoint sGrahamBreakupFragmentPoints[4][15];
#endif
#ifndef AOS_PC
extern u8 sEventSceneEndingTransformationGfx[];
#endif
#ifndef AOS_PC
extern u8 sSavePointBgResource[];
#endif
#ifndef AOS_PC
extern u8 sWarpRoomPalette[];
#endif
#ifndef AOS_PC
extern u8 sEventSceneEndingTransformationPalette[];
#endif
#ifndef AOS_PC
extern u8 sConveyorSwitchBgPalette[];
#endif
#ifndef AOS_PC
extern struct BgMapMetadata sEventSceneEndingTransformationBg2Map;
#endif
#ifndef AOS_PC
extern struct BgMapMetadata sEventSceneEndingBgMap;
#endif
#ifndef AOS_PC
extern u8 sPauseMenuBgGfx[];
#endif
#ifndef AOS_PC
extern u8 sBestiaryMenuGfx[];
#endif
#ifndef AOS_PC
extern u8 sShopBgGfx[];
#endif
#ifndef AOS_PC
extern u8 sShopBgGfxLanguage3[];
#endif
#ifndef AOS_PC
extern u8 sShopBgGfxLanguage3Extra[];
#endif
#ifndef AOS_PC
extern u8 sShopBgGfxLanguage2[];
#endif
#ifndef AOS_PC
extern u8 sBestiaryMenuBgPalette[];
#endif
#ifndef AOS_PC
extern u8 sShopBgPalette[];
#endif
#ifndef AOS_PC
extern u8 sPauseMenuBgMap[];
#endif
#ifndef AOS_PC
extern struct BgMapMetadata sBestiaryDetailBgMap;
#endif
#ifndef AOS_PC
extern u8 sBestiaryMenuBgMap[];
#endif
#ifndef AOS_PC
extern u8 sShopBgMap[];
#endif
#ifndef AOS_PC
extern u8 sShopBgMap2[];
#endif
#ifndef AOS_PC
extern u8 sShopBgMap3[];
#endif
#ifndef AOS_PC
extern u8 *sTitleScreenGfx;
#endif
#ifndef AOS_PC
extern u8 *sTitleFlashGfx;
#endif
#ifndef AOS_PC
extern u8 sIntroCutsceneGfx3[];
#endif
#ifndef AOS_PC
extern u8 sIntroCutsceneGfx4[];
#endif
#ifndef AOS_PC
extern u8 sBossRushResultGfx[];
#endif
#ifndef AOS_PC
extern u8 sCommonObjectGfx[];
#endif
#ifndef AOS_PC
extern u8 sCommonObjectGfxTiles[];
#endif
/* Two 0x200-byte tile blocks copied into the slot of sCommonObjectGfx. */
#ifndef AOS_PC
extern u8 sDefeatEffectTiles[];
#endif
#ifndef AOS_PC
extern u8 sPickupIconTiles[];
#endif
#ifndef AOS_PC
extern u8 sItemIconSheet0[];
#endif
#ifndef AOS_PC
extern u8 sItemIconSheet1[];
#endif
#ifndef AOS_PC
extern u8 sItemIconSheet2[];
#endif
#ifndef AOS_PC
extern u8 sGateGfx[];
#endif
#ifndef AOS_PC
extern u8 sPushBlockGroupGfx[];
#endif
#ifndef AOS_PC
extern u8 sRoomEffectParallaxSpriteGfx[];
#endif
#ifndef AOS_PC
extern u8 sSwingingPlatformGfx[];
#endif
#ifndef AOS_PC
extern u8 sArenaTrapGfx[];
#endif
#ifndef AOS_PC
extern u8 sConveyorSwitchGfx[];
#endif
#ifndef AOS_PC
extern u8 sInputChallengePlatformGfx[];
#endif
#ifndef AOS_PC
extern u8 sCrusherArenaPropGfx[];
#endif
#ifndef AOS_PC
extern u8 sElevatorGfx[];
#endif
#ifndef AOS_PC
extern u8 sRollerGfx[];
#endif
#ifndef AOS_PC
extern u8 sBgParticleGfx[];
#endif
#ifndef AOS_PC
extern u8 sReactivePropGfx[];
#endif
#ifndef AOS_PC
extern u8 sProximityBurstGfx[];
#endif
#ifndef AOS_PC
extern u8 sDriftingCloudsGfx[];
#endif
#ifndef AOS_PC
extern u8 sGardenAnimatedPropGfx[];
#endif
#ifndef AOS_PC
extern u8 sChaoticRealmPortalGfx[];
#endif
#ifndef AOS_PC
extern u8 sGardenPropGfx[];
#endif
#ifndef AOS_PC
extern u8 sSparkEmitterGfx[];
#endif
#ifndef AOS_PC
extern u8 sCrumblingPlatformGfx[];
#endif
#ifndef AOS_PC
extern u8 sPendulumPlatformGfx[];
#endif
#ifndef AOS_PC
extern u8 sFloorSwitchGateGfx[];
#endif
#ifndef AOS_PC
extern u8 sDebugJitterSpriteGfx[];
#endif
#ifndef AOS_PC
extern u8 sValkyrieGfx[];
#endif
#ifndef AOS_PC
extern u8 sWerewolfGfx[];
#endif
#ifndef AOS_PC
extern u8 sKillerFishGfx[];
#endif
#ifndef AOS_PC
extern u8 sMermanGfx[];
#endif
#ifndef AOS_PC
extern u8 sMudmanGfx[];
#endif
#ifndef AOS_PC
extern u8 sManticoreGfx[];
#endif
#ifndef AOS_PC
extern u8 sUneGfx[];
#endif
#ifndef AOS_PC
extern u8 sWingedSkeletonGfx[];
#endif
#ifndef AOS_PC
extern u8 sHarpyGfx[];
#endif
#ifndef AOS_PC
extern u8 sQuezlcoatlWhiteDragonGfx[];
#endif
#ifndef AOS_PC
extern u8 sWerejaguarGfx[];
#endif
#ifndef AOS_PC
extern u8 sArachneGfx[];
#endif
#ifndef AOS_PC
extern u8 sZombieGfx[];
#endif
#ifndef AOS_PC
extern u8 sPersephoneGfx[];
#endif
#ifndef AOS_PC
extern u8 sAluraUneGfx[];
#endif
#ifndef AOS_PC
extern u8 sGiantGhostGfx[];
#endif
#ifndef AOS_PC
extern u8 sGolemGfx[];
#endif
#ifndef AOS_PC
extern u8 sGolemGfxEnemy50[];
#endif
#ifndef AOS_PC
extern u8 sGargoyleGfx[];
#endif
#ifndef AOS_PC
extern u8 sTritonGfx[];
#endif
#ifndef AOS_PC
extern u8 sPeepingEyeGfx[];
#endif
#ifndef AOS_PC
extern u8 sGorgonGfx[];
#endif
#ifndef AOS_PC
extern u8 sGhostGfx[];
#endif
#ifndef AOS_PC
extern u8 sGreatArmorGfx[];
#endif
#ifndef AOS_PC
extern u8 sDeadCrusaderSkeletonKnightGfx[];
#endif
#ifndef AOS_PC
extern u8 sDevilGfx[];
#endif
#ifndef AOS_PC
extern u8 sZombieOfficerGfx[];
#endif
#ifndef AOS_PC
extern u8 sZombieSoldierGfx[];
#endif
#ifndef AOS_PC
extern u8 sCurlyGfx[];
#endif
#ifndef AOS_PC
extern u8 sMedusaHeadGfx[];
#endif
#ifndef AOS_PC
extern u8 sLilithSuccubusGfx[];
#endif
#ifndef AOS_PC
extern u8 sCreakingSkullGfx[];
#endif
#ifndef AOS_PC
extern u8 sMimicGfx[];
#endif
#ifndef AOS_PC
extern u8 sEctoplasmGfx[];
#endif
#ifndef AOS_PC
extern u8 sBiphronGfx[];
#endif
#ifndef AOS_PC
extern u8 sStolasGfx[];
#endif
#ifndef AOS_PC
extern u8 sLegionWalkingCorpseGfx[];
#endif
#ifndef AOS_PC
extern u8 sKyomaDemonGfx[];
#endif
#ifndef AOS_PC
extern u8 sGladiatorGfx[];
#endif
#ifndef AOS_PC
extern u8 sTsuchinokoGfx[];
#endif
#ifndef AOS_PC
extern u8 sSkyFishGfx[];
#endif
#ifndef AOS_PC
extern u8 sDebugLinkTestWalkerGfx[];
#endif
#ifndef AOS_PC
extern u8 sSkillCagnazzoGfx[];
#endif
#ifndef AOS_PC
extern u8 sSkillBonePillarGfx[];
#endif
#ifndef AOS_PC
extern u8 sSkillDevilManticoreSparkGfx[];
#endif
#ifndef AOS_PC
extern u8 sSkillSkyFishGfx[];
#endif
#ifndef AOS_PC
extern u8 sSkillAluraUneGfx[];
#endif
#ifndef AOS_PC
extern u8 sSkillWitchGfx[];
#endif
#ifndef AOS_PC
extern u8 sSkillShadowKnightGfx[];
#endif
#ifndef AOS_PC
extern u8 sSkillFinalGuardGfx[];
#endif
#ifndef AOS_PC
extern u8 sSkillBuerOrbitGfx[];
#endif
#ifndef AOS_PC
extern u8 sSkillGiantGhostGfx[];
#endif
#ifndef AOS_PC
extern u8 sBlueSoulSkillGfx[];
#endif
#ifndef AOS_PC
extern u8 sSkillCreakingSkullGfx[];
#endif
#ifndef AOS_PC
extern u8 sSkillDeathGfx[];
#endif
#ifndef AOS_PC
extern u8 sSkillCatoblepasGfx[];
#endif
#ifndef AOS_PC
extern u8 sSkillImpGfx[];
#endif
#ifndef AOS_PC
extern u8 sSkillAlastorGfx[];
#endif
#ifndef AOS_PC
extern u8 sWormGfx[];
#endif
#ifndef AOS_PC
extern u8 sDryadGfx[];
#endif
#ifndef AOS_PC
extern u8 sWaiterSkeletonGfx[];
#endif
#ifndef AOS_PC
extern u8 sSkullArcherGfx[];
#endif
#ifndef AOS_PC
extern u8 sMinotaurGfx[];
#endif
#ifndef AOS_PC
extern u8 sAxeArmorGfx[];
#endif
#ifndef AOS_PC
extern u8 sDiscArmorGfx[];
#endif
#ifndef AOS_PC
extern u8 sBomberArmorRockArmorGfx[];
#endif
#ifndef AOS_PC
extern u8 sWitchGfx[];
#endif
#ifndef AOS_PC
extern u8 sCockatriceFamilyGfx[];
#endif
#ifndef AOS_PC
extern u8 sChronomageGfx[];
#endif
#ifndef AOS_PC
extern u8 sDeadWarriorGfx[];
#endif
#ifndef AOS_PC
extern u8 sNightmareGfx[];
#endif
#ifndef AOS_PC
extern u8 sSkullMillioneFamilyGfx[];
#endif
#ifndef AOS_PC
extern u8 sKillerMantleGfx[];
#endif
#ifndef AOS_PC
extern u8 sManEaterGfx[];
#endif
#ifndef AOS_PC
extern u8 sBatGfx[];
#endif
#ifndef AOS_PC
extern u8 sAltairGfx[];
#endif
#ifndef AOS_PC
extern u8 sFleamanRipperGfx[];
#endif
#ifndef AOS_PC
extern u8 sGhostDancerGfx[];
#endif
#ifndef AOS_PC
extern u8 sSkeletonGfx[];
#endif
#ifndef AOS_PC
extern u8 sImpTinyDevilGfx[];
#endif
#ifndef AOS_PC
extern u8 sUkobackGfx[];
#endif
#ifndef AOS_PC
extern u8 sNemesisGfx[];
#endif
#ifndef AOS_PC
extern u8 sKillerDollLightningDollGfx[];
#endif
#ifndef AOS_PC
extern u8 sBlueCrowRedCrowGfx[];
#endif
#ifndef AOS_PC
extern u8 sBeamSkeletonGfx[];
#endif
#ifndef AOS_PC
extern u8 sNeedlesGfx[];
#endif
#ifndef AOS_PC
extern u8 sBaelBuerGfx[];
#endif
#ifndef AOS_PC
extern u8 sAlastorGfx[];
#endif
#ifndef AOS_PC
extern u8 sMandragoraGfx[];
#endif
#ifndef AOS_PC
extern u8 sBelmontWeaponGfx[];
#endif
#ifndef AOS_PC
extern u8 sJuliusGfx[];
#endif
#ifndef AOS_PC
extern u8 sGrahamGfx1[];
#endif
#ifndef AOS_PC
extern u8 sGrahamGfx2[];
#endif
#ifndef AOS_PC
extern u8 sGrahamGfx3[];
#endif
#ifndef AOS_PC
extern u8 sEvilButcherGfx[];
#endif
#ifndef AOS_PC
extern u8 sMenuCursorGfx[];
#endif
#ifndef AOS_PC
extern u8 sSaveMenuSpriteGfx2[];
#endif
#ifndef AOS_PC
extern u8 sSaveWarpRoomGfx[];
#endif
#ifndef AOS_PC
extern u8 sWarpRoomGfx[];
#endif
#ifndef AOS_PC
extern u8 sTitleScreenLogoPalette[];
#endif
#ifndef AOS_PC
extern u8 sIntroCutscenePalette[];
#endif
#ifndef AOS_PC
extern u8 sBossRushResultPalette[];
#endif
#ifndef AOS_PC
extern u8 sSomaPalette[];
#endif
#ifndef AOS_PC
extern u8 sWeaponPalettes[];
#endif
#ifndef AOS_PC
extern u8 sSavePointPalette[];
#endif
#ifndef AOS_PC
extern u8 sGatePalette[];
#endif
#ifndef AOS_PC
extern u8 sPushBlockGroupPalette[];
#endif
#ifndef AOS_PC
extern u8 sRoomEffectParallaxSpritePalette[];
#endif
#ifndef AOS_PC
extern u8 sSwingingPlatformPalette[];
#endif
#ifndef AOS_PC
extern u8 sAreaPropsPalette[];
#endif
#ifndef AOS_PC
extern u8 sRollerPalette[];
#endif
#ifndef AOS_PC
extern u8 sTopFloorPropPalette[];
#endif
#ifndef AOS_PC
extern u8 sAreaPropsPalette2[];
#endif
#ifndef AOS_PC
extern u8 sSparkEmitterPalette[];
#endif
#ifndef AOS_PC
extern u8 sClockTowerPlatformPalette[];
#endif
#ifndef AOS_PC
extern u8 sFloorSwitchGatePalette[];
#endif
#ifndef AOS_PC
extern u8 sDebugJitterSpritePalette[];
#endif
#ifndef AOS_PC
extern u8 sValkyriePalette[];
#endif
#ifndef AOS_PC
extern u8 sWerewolfPalette[];
#endif
#ifndef AOS_PC
extern u8 sKillerFishPalette[];
#endif
#ifndef AOS_PC
extern u8 sMermanPalette[];
#endif
#ifndef AOS_PC
extern u8 sMudmanPalette[];
#endif
#ifndef AOS_PC
extern u8 sManticorePalette[];
#endif
#ifndef AOS_PC
extern u8 sUnePalette[];
#endif
#ifndef AOS_PC
extern u8 sWingedSkeletonPalette[];
#endif
#ifndef AOS_PC
extern u8 sHarpyPalette[];
#endif
#ifndef AOS_PC
extern u8 sQuezlcoatlWhiteDragonPalette[];
#endif
#ifndef AOS_PC
extern u8 sWerejaguarPalette[];
#endif
#ifndef AOS_PC
extern u8 sArachnePalette[];
#endif
#ifndef AOS_PC
extern u8 sZombiePalette[];
#endif
#ifndef AOS_PC
extern u8 sPersephonePalette[];
#endif
#ifndef AOS_PC
extern u8 sAluraUnePalette[];
#endif
#ifndef AOS_PC
extern u8 sGiantGhostPalette[];
#endif
#ifndef AOS_PC
extern u8 sGolemPalette[];
#endif
#ifndef AOS_PC
extern u8 sHeadhunterPalette[];
#endif
#ifndef AOS_PC
extern u8 sGargoylePalette[];
#endif
#ifndef AOS_PC
extern u8 sTritonPalette[];
#endif
#ifndef AOS_PC
extern u8 sPeepingEyePalette[];
#endif
#ifndef AOS_PC
extern u8 sGorgonPalette[];
#endif
#ifndef AOS_PC
extern u8 sGhostPalette[];
#endif
#ifndef AOS_PC
extern u8 sGreatArmorPalette[];
#endif
#ifndef AOS_PC
extern u8 sDeadCrusaderSkeletonKnightPalette[];
#endif
#ifndef AOS_PC
extern u8 sDevilPalette[];
#endif
#ifndef AOS_PC
extern u8 sZombieOfficerPalette[];
#endif
#ifndef AOS_PC
extern u8 sZombieSoldierPalette[];
#endif
#ifndef AOS_PC
extern u8 sCurlyPalette[];
#endif
#ifndef AOS_PC
extern u8 sMedusaHeadPalette[];
#endif
#ifndef AOS_PC
extern u8 sLilithSuccubusPalette[];
#endif
#ifndef AOS_PC
extern u8 sCreakingSkullPalette[];
#endif
#ifndef AOS_PC
extern u8 sMimicPalette[];
#endif
#ifndef AOS_PC
extern u8 sEctoplasmPalette[];
#endif
#ifndef AOS_PC
extern u8 sBiphronPalette[];
#endif
#ifndef AOS_PC
extern u8 sStolasPalette[];
#endif
#ifndef AOS_PC
extern u8 sLegionWalkingCorpsePalette[];
#endif
#ifndef AOS_PC
extern u8 sChaosPalette[];
#endif
#ifndef AOS_PC
extern u8 sKyomaDemonPalette[];
#endif
#ifndef AOS_PC
extern u8 sGladiatorPalette[];
#endif
#ifndef AOS_PC
extern u8 sTsuchinokoPalette[];
#endif
#ifndef AOS_PC
extern u8 sSkyFishPalette[];
#endif
#ifndef AOS_PC
extern u8 sDebugLinkTestWalkerPalette[];
#endif
#ifndef AOS_PC
extern u8 sSkillLightningDollPalette[];
#endif
#ifndef AOS_PC
extern u8 sSkillCagnazzoPalette[];
#endif
#ifndef AOS_PC
extern u8 sSkillBonePillarPalette[];
#endif
#ifndef AOS_PC
extern u8 sSkillDevilManticoreSparkPalette[];
#endif
#ifndef AOS_PC
extern u8 sSkillSkyFishPalette[];
#endif
#ifndef AOS_PC
extern u8 sSkillAluraUnePalette[];
#endif
#ifndef AOS_PC
extern u8 sSkillWitchPalette[];
#endif
#ifndef AOS_PC
extern u8 sSkillShadowKnightPalette[];
#endif
#ifndef AOS_PC
extern u8 sSkillFinalGuardPalette[];
#endif
#ifndef AOS_PC
extern u8 sSkillBuerOrbitPalette[];
#endif
#ifndef AOS_PC
extern u8 sSkillGiantGhostPalette[];
#endif
#ifndef AOS_PC
extern u8 sBlueSoulSkillPalette[];
#endif
#ifndef AOS_PC
extern u8 sSkillCreakingSkullPalette[];
#endif
#ifndef AOS_PC
extern u8 sSkillDeathPalette[];
#endif
#ifndef AOS_PC
extern u8 sSkillCatoblepasPalette[];
#endif
#ifndef AOS_PC
extern u8 sSkillImpPalette[];
#endif
#ifndef AOS_PC
extern u8 sSkillAlastorPalette[];
#endif
#ifndef AOS_PC
extern u8 sWormPalette[];
#endif
#ifndef AOS_PC
extern u8 sDryadPalette[];
#endif
#ifndef AOS_PC
extern u8 sSkullArcherPalette[];
#endif
#ifndef AOS_PC
extern u8 sMinotaurPalette[];
#endif
#ifndef AOS_PC
extern u8 sAxeArmorPalette[];
#endif
#ifndef AOS_PC
extern u8 sDiscArmorPalette[];
#endif
#ifndef AOS_PC
extern u8 sBomberArmorRockArmorPalette[];
#endif
#ifndef AOS_PC
extern u8 sWitchPalette[];
#endif
#ifndef AOS_PC
extern u8 sCockatriceFamilyPalette[];
#endif
#ifndef AOS_PC
extern u8 sBalorePalette[];
#endif
#ifndef AOS_PC
extern u8 sChronomagePalette[];
#endif
#ifndef AOS_PC
extern u8 sDeadWarriorPalette[];
#endif
#ifndef AOS_PC
extern u8 sNightmarePalette[];
#endif
#ifndef AOS_PC
extern u8 sDeathPalette[];
#endif
#ifndef AOS_PC
extern u8 sSkullMillioneFamilyPalette[];
#endif
#ifndef AOS_PC
extern u8 sKillerMantlePalette[];
#endif
#ifndef AOS_PC
extern u8 sManEaterPalette[];
#endif
#ifndef AOS_PC
extern u8 sBatPalette[];
#endif
#ifndef AOS_PC
extern u8 sAltairPalette[];
#endif
#ifndef AOS_PC
extern u8 sFleamanRipperPalette[];
#endif
#ifndef AOS_PC
extern u8 sGhostDancerPalette[];
#endif
#ifndef AOS_PC
extern u8 sSkeletonWaiterSkeletonPalette[];
#endif
#ifndef AOS_PC
extern u8 sImpTinyDevilPalette[];
#endif
#ifndef AOS_PC
extern u8 sUkobackPalette[];
#endif
#ifndef AOS_PC
extern u8 sNemesisPalette[];
#endif
#ifndef AOS_PC
extern u8 sKillerDollLightningDollPalette[];
#endif
#ifndef AOS_PC
extern u8 sBlueCrowRedCrowPalette[];
#endif
#ifndef AOS_PC
extern u8 sBeamSkeletonPalette[];
#endif
#ifndef AOS_PC
extern u8 sNeedlesPalette[];
#endif
#ifndef AOS_PC
extern u8 sBaelBuerPalette[];
#endif
#ifndef AOS_PC
extern u8 sAlastorPalette[];
#endif
#ifndef AOS_PC
extern u8 sMandragoraPalette[];
#endif
#ifndef AOS_PC
extern u8 sJuliusEntityPalette[];
#endif
#ifndef AOS_PC
extern u8 sJuliusPalette[];
#endif
#ifndef AOS_PC
extern u8 sGrahamPalette1[];
#endif
#ifndef AOS_PC
extern u8 sGrahamShotPalette[];
#endif
#ifndef AOS_PC
extern u8 sGrahamPalette2[];
#endif
#ifndef AOS_PC
extern u8 sEvilButcherPalette[];
#endif
#ifndef AOS_PC
extern u8 sCursorSpritePalette[];
#endif
#ifndef AOS_PC
extern u8 sSaveWarpRoomPalette[];
#endif
#ifndef AOS_PC
extern u8 sSavePromptBgPalette[];
#endif
#ifndef AOS_PC
extern u8 *sTitleScreenSpriteSheet;
#endif
#ifndef AOS_PC
extern u8 *sTitleFlashSpriteSheet;
#endif
#ifndef AOS_PC
extern u8 sIntroCutsceneSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sIntroCutsceneSpriteSheet2[];
#endif
#ifndef AOS_PC
extern u8 sBossRushResultSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sCommonObjectSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sDefeatParticleSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sGateSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sPushBlockGroupSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sRoomEffectParallaxSpriteSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sSwingingPlatformSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sArenaTrapSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sConveyorSwitchSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sInputChallengePlatformSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sCrusherArenaPropSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sElevatorSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sRollerSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sBgParticleSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sReactivePropSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sProximityBurstSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sDriftingCloudsSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sGardenAnimatedPropSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sChaoticRealmPortalSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sGardenPropSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sSparkEmitterSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sPendulumPlatformSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sCrumblingPlatformSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sFloorSwitchGateSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sDebugJitterSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sValkyrieSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sWerewolfSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sKillerFishSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sMermanSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sMudmanSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sManticoreSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sManticoreOverlaySpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sUneSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sWingedSkeletonSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sHarpySpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sQuezlcoatlWhiteDragonSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sWerejaguarSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sArachneSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sZombieSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sPersephoneSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sAluraUneSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sGiantGhostSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sGolemSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sHeadhunterSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sGargoyleSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sTritonSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sPeepingEyeSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sGorgonSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sGhostSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sGreatArmorSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sDeadCrusaderSkeletonKnightSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sDevilSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sZombieOfficerSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sZombieSoldierSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sCurlySpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sMedusaHeadSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sLilithSuccubusSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sCreakingSkullSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sMimicSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sEctoplasmSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sBiphronSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sStolasSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sLegionSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sLegionWalkingCorpseSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sChaosSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sChaos2SpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sKyomaDemonSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sGladiatorSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sTsuchinokoSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sSkyFishSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sDebugLinkTestWalkerSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sSkillCagnazzoSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sSkillBonePillarProjectileSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sSkillDevilManticoreSparkSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sSkillSkyFishSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sSkillAluraUneSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sSkillWitchSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sSkillShadowKnightSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sSkillFinalGuardSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sSkillBuerOrbitSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sSkillGiantGhostSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sBlueSoulSkillSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sSkillCreakingSkullSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sSkillDeathSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sSkillCatoblepasProjectileSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sSkillImpSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sSkillAlastorSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sWormSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sDryadSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sWaiterSkeletonSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sSkullArcherSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sMinotaurSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sAxeArmorSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sDiscArmorSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sBomberArmorSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sRockArmorSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sWitchSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sCockatriceFamilySpriteSheet[];
#endif
#ifndef AOS_PC
extern struct SpriteSheet sBaloreSpriteSheet;
#endif
#ifndef AOS_PC
extern u8 sBaloreSpriteSheet2[];
#endif
#ifndef AOS_PC
extern u8 sChronomageSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sDeadWarriorSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sNightmareSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sDeathSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sKillerMantleSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sManEaterSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sBatSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sAltairSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sFleamanRipperSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sGhostDancerSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sSkeletonSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sImpTinyDevilSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sUkobackSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sNemesisSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sKillerDollSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sLightningDollSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sBlueCrowRedCrowSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sBeamSkeletonSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sNeedlesSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sBaelBuerSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sAlastorSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sMandragoraSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sJuliusSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sBelmontSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sJuliusSpriteSheet2[];
#endif
#ifndef AOS_PC
extern u8 sGrahamSpriteSheet1[];
#endif
#ifndef AOS_PC
extern u8 sGrahamSpriteSheet2[];
#endif
#ifndef AOS_PC
extern u8 sGrahamSideSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sGrahamFirstFormSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sEvilButcherSpriteSheet[];
#endif
/* With sMenuPageTitleSpriteSheet: animation sets for Sprite_Attach; the second one is used for German. */
#ifndef AOS_PC
extern u8 sMenuSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sSaveMenuSpriteSheet0[];
#endif
#ifndef AOS_PC
extern u8 sSaveWarpRoomSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sWarpRoomSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sSaveMenuSpriteSheet2[];
#endif
#ifndef AOS_PC
extern u8 sSwingDoorGfx[];
#endif
#ifndef AOS_PC
extern u8 sSwingDoorPalette[];
#endif
#ifndef AOS_PC
extern u8 sSwingDoorSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sFlickeringFlameGfx[];
#endif
#ifndef AOS_PC
extern u8 sKickerSkeletonGfx[];
#endif
#ifndef AOS_PC
extern u8 sGameOverGfx3[];
#endif
#ifndef AOS_PC
extern u8 sKickerSkeletonPalette[];
#endif
#ifndef AOS_PC
extern u8 sGameOverPalette[];
#endif
#ifndef AOS_PC
extern u8 sFlickeringFlameSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sKickerSkeletonSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sGameOverSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sChaoticRealmVortexGfx[];
#endif
#ifndef AOS_PC
extern u8 sSkillFlyingArmorGfx[];
#endif
#ifndef AOS_PC
extern u8 sChaoticRealmVortexPalette[];
#endif
#ifndef AOS_PC
extern u8 sSkillFlyingArmorPalette[];
#endif
#ifndef AOS_PC
extern u8 sChaoticRealmVortexSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sSkillFlyingArmorSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 *sTitleMenuGfx;
#endif
#ifndef AOS_PC
extern u8 sBreakableCoinContainerGfx[];
#endif
#ifndef AOS_PC
extern u8 sSpinningBladeGfx[];
#endif
#ifndef AOS_PC
extern u8 sBigGolemGfx[];
#endif
#ifndef AOS_PC
extern u8 sBigGolemGfx2[];
#endif
#ifndef AOS_PC
extern u8 sSkillBigGolemGfx[];
#endif
#ifndef AOS_PC
extern u8 sSlimeGfx[];
#endif
#ifndef AOS_PC
extern u8 sAreaNameGfx0[];
#endif
#ifndef AOS_PC
extern u8 sAreaNameGfx1[];
#endif
#ifndef AOS_PC
extern u8 sAreaNameGfx2[];
#endif
#ifndef AOS_PC
extern u8 sAreaNameGfx3[];
#endif
#ifndef AOS_PC
extern u8 sAreaNameGfx4[];
#endif
#ifndef AOS_PC
extern u8 sAreaNameGfx5[];
#endif
#ifndef AOS_PC
extern u8 sAreaNameGfx6[];
#endif
#ifndef AOS_PC
extern u8 sAreaNameGfx7[];
#endif
#ifndef AOS_PC
extern u8 sAreaNameGfx12[];
#endif
#ifndef AOS_PC
extern u8 sAreaNameGfx10[];
#endif
#ifndef AOS_PC
extern u8 sAreaNameGfx8[];
#endif
#ifndef AOS_PC
extern u8 sAreaNameGfx9[];
#endif
#ifndef AOS_PC
extern u8 sAreaNameGfx11[];
#endif
#ifndef AOS_PC
extern u8 sEventSceneEndingGfx[];
#endif
#ifndef AOS_PC
extern u8 sPauseMenuBgGfxFlag3A[];
#endif
#ifndef AOS_PC
extern u8 sBreakableCoinContainerPalette[];
#endif
#ifndef AOS_PC
extern u8 sSpinningBladePalette[];
#endif
#ifndef AOS_PC
extern u8 sBigGolemPalette[];
#endif
#ifndef AOS_PC
extern u8 sSkillBigGolemPalette[];
#endif
#ifndef AOS_PC
extern u8 sSlimePalette[];
#endif
#ifndef AOS_PC
extern u8 sAreaNameBgPalette[];
#endif
#ifndef AOS_PC
extern u8 sEventSceneEndingPalette[];
#endif
#ifndef AOS_PC
extern u8 sPauseMenuBgPalette[];
#endif
#ifndef AOS_PC
extern u8 *sTitleMenuSpriteSheet;
#endif
#ifndef AOS_PC
extern u8 sBreakableCoinContainerSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sSpinningBladeSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sBigGolemSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sBigGolemSpriteSheet2[];
#endif
#ifndef AOS_PC
extern u8 sSkillBigGolemSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sSlimeSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sSaveMenuSpriteSheet3[];
#endif
#ifndef AOS_PC
extern u8 sEventSceneEndingSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 *sTitleMenuGfxLanguage2;
#endif
#ifndef AOS_PC
extern u8 *sTitleMenuGfxLanguage3;
#endif
#ifndef AOS_PC
extern u8 *sTitleMenuSpriteSheetLanguage2;
#endif
#ifndef AOS_PC
extern u8 *sTitleMenuSpriteSheetLanguage3;
#endif
#ifndef AOS_PC
extern u8 sBossRushResultGfxLanguage2[];
#endif
#ifndef AOS_PC
extern u8 sBossRushResultGfxLanguage3[];
#endif
#ifndef AOS_PC
extern u8 sBossRushResultSpriteSheetLanguage2[];
#endif
#ifndef AOS_PC
extern u8 sBossRushResultSpriteSheetLanguage3[];
#endif
#ifndef AOS_PC
extern u8 sPauseMenuBgGfxLanguage3[];
#endif
#ifndef AOS_PC
extern u8 sPauseMenuBgGfxFlag3ALanguage3[];
#endif
#ifndef AOS_PC
extern u8 sMenuCursorGfxLanguage3[];
#endif
#ifndef AOS_PC
extern u8 sLocalizedWindowGfxLanguage3[];
#endif
#ifndef AOS_PC
extern u8 sSaveMenuSpriteGfx15[];
#endif
#ifndef AOS_PC
extern u8 sBestiaryMenuGfx2[];
#endif
#ifndef AOS_PC
extern u8 sGameOverGfx4[];
#endif
#ifndef AOS_PC
extern u8 sGameOverSpriteSheet2[];
#endif
#ifndef AOS_PC
extern u8 sCommonObjectGfxLanguage2[];
#endif
#ifndef AOS_PC
extern u8 sCommonObjectGfxLanguage3[];
#endif
#ifndef AOS_PC
extern u8 sAreaNameGfxLanguage3_0[];
#endif
#ifndef AOS_PC
extern u8 sAreaNameGfxLanguage3_1[];
#endif
#ifndef AOS_PC
extern u8 sAreaNameGfxLanguage3_2[];
#endif
#ifndef AOS_PC
extern u8 sAreaNameGfxLanguage3_3[];
#endif
#ifndef AOS_PC
extern u8 sAreaNameGfxLanguage3_4[];
#endif
#ifndef AOS_PC
extern u8 sAreaNameGfxLanguage3_5[];
#endif
#ifndef AOS_PC
extern u8 sAreaNameGfxLanguage3_6[];
#endif
#ifndef AOS_PC
extern u8 sAreaNameGfxLanguage3_7[];
#endif
#ifndef AOS_PC
extern u8 sAreaNameGfxLanguage3_12[];
#endif
#ifndef AOS_PC
extern u8 sAreaNameGfxLanguage3_10[];
#endif
#ifndef AOS_PC
extern u8 sAreaNameGfxLanguage3_8[];
#endif
#ifndef AOS_PC
extern u8 sAreaNameGfxLanguage3_9[];
#endif
#ifndef AOS_PC
extern u8 sAreaNameGfxLanguage3_11[];
#endif
#ifndef AOS_PC
extern u8 sAreaNameGfxLanguage2_0[];
#endif
#ifndef AOS_PC
extern u8 sAreaNameGfxLanguage2_1[];
#endif
#ifndef AOS_PC
extern u8 sAreaNameGfxLanguage2_2[];
#endif
#ifndef AOS_PC
extern u8 sAreaNameGfxLanguage2_3[];
#endif
#ifndef AOS_PC
extern u8 sAreaNameGfxLanguage2_4[];
#endif
#ifndef AOS_PC
extern u8 sAreaNameGfxLanguage2_5[];
#endif
#ifndef AOS_PC
extern u8 sAreaNameGfxLanguage2_6[];
#endif
#ifndef AOS_PC
extern u8 sAreaNameGfxLanguage2_7[];
#endif
#ifndef AOS_PC
extern u8 sAreaNameGfxLanguage2_12[];
#endif
#ifndef AOS_PC
extern u8 sAreaNameGfxLanguage2_10[];
#endif
#ifndef AOS_PC
extern u8 sAreaNameGfxLanguage2_8[];
#endif
#ifndef AOS_PC
extern u8 sAreaNameGfxLanguage2_9[];
#endif
#ifndef AOS_PC
extern u8 sAreaNameGfxLanguage2_11[];
#endif
#ifndef AOS_PC
extern u8 sPauseMenuBgGfxLanguage2[];
#endif
#ifndef AOS_PC
extern u8 sPauseMenuBgGfxFlag3ALanguage2[];
#endif
#ifndef AOS_PC
extern u8 sLocalizedWindowGfxLanguage2[];
#endif
/* Language dependent menu cursor graphics (French, German). */
#ifndef AOS_PC
extern u8 sMenuCursorGfxLanguage2[];
#endif
#ifndef AOS_PC
extern u8 sSaveMenuSpriteGfx9[];
#endif
#ifndef AOS_PC
extern u8 sBestiaryMenuGfx3[];
#endif
#ifndef AOS_PC
extern u8 sGameOverGfx5[];
#endif
#ifndef AOS_PC
extern u8 sGameOverSpriteSheet3[];
#endif
#ifndef AOS_PC
extern u8 sSaveMenuSpriteGfx14[];
#endif
#ifndef AOS_PC
extern u8 sSaveMenuSpriteGfx8[];
#endif
#ifndef AOS_PC
extern u8 sMenuPageTitleSpriteSheet[];
#endif
#ifndef AOS_PC
extern u8 sLocalizedWindowGfx[];
#endif
#ifndef AOS_PC
extern u8 sHudGfx[];
#endif

#endif /* DATA_118B48_H */
