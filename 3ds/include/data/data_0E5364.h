#ifndef DATA_0E5364_H
#define DATA_0E5364_H

/* Data of asm/data/data_0E5364.s used by C files. */

#include "types.h"

/* Spawn spots of EventScenePrologueBattle_SpawnPartsA: room x and flags for EventScenePrologueBattle_SpawnRisingPart. */
struct PrologueBattleSpot {
    s32 x;
    s32 flags;
};

struct FragmentFrames { u32 frame[3]; };

struct BurstFrames {u32 frame[3];};

struct BurstAnimations {u32 frame[5];};

struct BurstPosition {s16 x,y;u8 delay;u8 pad[3];};

struct EffectStep { u16 x,y; u8 delay; u8 padding[3]; };

struct EffectSequence { struct EffectStep steps[5]; };

struct BestiaryUnusedWords
{
    s32 values[4]; /* copied by BestiaryMenu_DrawList, never read */
};

struct FourBoxes { u32 box[4]; };

/* Object 0x31 per variant (spawnParam0): start x, start y, animation, unk_4F8. */
struct JuliusArenaDebrisWords {
    s32 v[4];
};

/* Two hit boxes of object 0x32 (by spawnParam1). */
struct CrumblingPlatformBoxes {
    u32 box[2];
};

/* Twelve resource tuples in palette, sprite-sheet, graphics order. */
struct ObjectTableGraphics {
    void *palette;
    void *spriteSheet;
    u8 *graphics;
};

extern u8 sDebugBgDispTestGfx[];
extern u8 sDebugBgDispTestGfx2[];
extern u8 sDebugBgDispTestGfx3[];
extern u8 sDebugBgDispTestBgPalette[];
extern u8 sDebugBgDispTestBgMap[];
extern u8 sSaveSelectGfx[];
extern u8 sSaveSelectGfx2[];
extern u8 sSaveMenuSpriteGfx3[];
extern u8 sCreditsGfx[];
extern u8 sCreditsGfx2[];
extern u8 sCreditsGfx3[];
extern u8 sTitleScreenGfx2[];
extern u8 sTitleScreenGfx3[];
extern u8 sIntroCutsceneGfx[];
extern u8 sIntroCutsceneGfx2[];
extern u8 sLicensedByNintendoGfx[];
extern u8 sGameOverGfx[];
extern u8 sGameOverGfx2[];
extern u8 sKonamiLogoGfx[];
extern u8 sSaveSelectBgPalette[];
extern u8 sMainMenuPalette[];
extern u8 sCreditsBgPalette[];
extern u8 sTitleLogoBlendPalette[];
extern u8 sTitleScreenBgPalette[];
extern u8 sIntroCutsceneBgPalette[];
extern u8 sLicensedByNintendoBgPalette[];
extern u8 sGameOverBgPalette[];
extern u8 sKonamiLogoBgPalette[];
extern u8 sSoundTestMenuBgMap[];
extern u8 sSoundTestMenuBgMap2[];
extern u32 *sMainMenuDeleteBg2Map;
extern u8 sMainMenuBgMap[];
extern u8 sSoulTradeMenuBgMap[];
extern u32 *sMainMenuCopyBg2Map;
extern u8 sMainMenuBgMap2[];
extern u8 sMainMenuBgMap3[];
extern u8 sSoulTradeMenuBgMap2[];
extern u32 *sMainMenuDeleteBg1Map;
extern u32 *sMainMenuCopyBg1Map;
extern u8 sMainMenuBgMap4[];
extern u8 sMainMenuBgMap5[];
extern u8 sMainMenuBgMap6[];
extern u8 sSaveSelectBgMap[];
extern u8 sCreditsBgMap[];
extern u8 sCreditsBgMap2[];
extern u8 sCreditsBgMap3[];
extern u8 sCreditsBgMap4[];
extern u8 sTitleScreenBgMap[];
extern u8 sTitleScreenBgMap2[];
extern u8 sTitleScreenBgMap3[];
extern u8 sIntroCutsceneBgMap[];
extern u8 sIntroCutsceneBgMap2[];
extern u8 sIntroCutsceneBgMap3[];
extern u8 sLicensedByNintendoBgMap[];
extern u8 sGameOverBgMap[];
extern u8 sKonamiLogoBgMap[];
extern const u16 sMapCellRoomInfo[]; /* castle map cells, see constants/castle_map.h */
extern const u8 sMapCellEdges[];
extern const s8 sBreakableWallMapEdges[][2]; /* indexed by FLAG_BROKEN_WALL_* */
extern u8 sMapScreenBgPalette[];
extern u8 sTextBgPalette[];
extern const s32 sHudMapTiles[3];
extern const s32 sHudMapPalettes[3];
extern const struct BestiaryUnusedWords sBestiaryUnusedWords;
extern const struct SolidObjectCallbackStorage sTriggerZoneSolidCallbacks;
extern const u8 sRoomDecorationVariant0AnimScript0[];
extern const u8 sRoomDecorationVariant0AnimScript1[];
extern const u8 sRoomDecorationVariant0AnimScript2[];
extern const struct SolidObjectCallbackStorage sRollerVariant1SolidCallbacks;
extern const s16 sElevatorFloorY[];
extern const struct SolidObjectCallbackStorage sElevatorSolidCallbacks;
extern const u16 sElevatorXs[];
extern const u16 sElevatorYs[];
extern const u16 sConveyorSwitchColors[];
extern const struct FourBoxes sVerticalPlatformBoxes;
extern const struct FourBoxes sHorizontalPlatformBoxes;
/* Start x / y of object 0x2F per variant (spawnParam0). */
extern const u16 sJuliusArenaPropXs[3];
extern const u16 sJuliusArenaPropYs[3];
extern const u16 sJuliusArenaDebrisXs[4];
extern const u16 sJuliusArenaDebrisYs[4];
extern const u16 sJuliusArenaDebrisAnims[4];
extern const struct JuliusArenaDebrisWords sJuliusArenaDebrisValues;
extern const struct CrumblingPlatformBoxes sCrumblingPlatformBoxes;
extern const struct SolidObjectCallbackStorage sRotatingPlatformSolidCallbacks;
/* Object 0x36 per variant: { rotation speed * 2 / scale step, rotation speed }. */
extern const s16 sRotatingPlatformShapes[9][2];
extern struct ObjectTableGraphics sObjectTableGraphics[12];
extern const struct PrologueBattleSpot sEventScenePrologueBattleSpotsA[5];
extern const struct PrologueBattleSpot sEventScenePrologueBattleSpotsB[2];
extern const u8 sEventSceneSomaAwakensPeriods[];
extern u8 sEventSceneJuliusBattleStartGfx[];
extern const struct FragmentFrames sEventSceneEndingFragmentFrames;
extern const struct BurstFrames sEventSceneEndingBurstFrames;
extern const struct BurstAnimations sEventSceneEndingBurstAnimations;
extern const struct BurstPosition sEventSceneEndingBurstPositions[15];
extern const struct EffectStep sEventSceneEndingEmitterBSteps[];
extern const struct EffectSequence sEventSceneEndingEmitterCSequence;
extern const struct EffectStep sEventSceneEndingEmitterDSteps[];
extern const struct EffectSequence sEventSceneEndingEmitterESequence;

#endif /* DATA_0E5364_H */
