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

#ifndef AOS_PC
extern u8 sDebugBgDispTestGfx[];
#endif
#ifndef AOS_PC
extern u8 sDebugBgDispTestGfx2[];
#endif
#ifndef AOS_PC
extern u8 sDebugBgDispTestGfx3[];
#endif
#ifndef AOS_PC
extern u8 sDebugBgDispTestBgPalette[];
#endif
#ifndef AOS_PC
extern u8 sDebugBgDispTestBgMap[];
#endif
#ifndef AOS_PC
extern u8 sSaveSelectGfx[];
#endif
#ifndef AOS_PC
extern u8 sSaveSelectGfx2[];
#endif
#ifndef AOS_PC
extern u8 sSaveMenuSpriteGfx3[];
#endif
#ifndef AOS_PC
extern u8 sCreditsGfx[];
#endif
#ifndef AOS_PC
extern u8 sCreditsGfx2[];
#endif
#ifndef AOS_PC
extern u8 sCreditsGfx3[];
#endif
#ifndef AOS_PC
extern u8 sTitleScreenGfx2[];
#endif
#ifndef AOS_PC
extern u8 sTitleScreenGfx3[];
#endif
#ifndef AOS_PC
extern u8 sIntroCutsceneGfx[];
#endif
#ifndef AOS_PC
extern u8 sIntroCutsceneGfx2[];
#endif
#ifndef AOS_PC
extern u8 sLicensedByNintendoGfx[];
#endif
#ifndef AOS_PC
extern u8 sGameOverGfx[];
#endif
#ifndef AOS_PC
extern u8 sGameOverGfx2[];
#endif
#ifndef AOS_PC
extern u8 sKonamiLogoGfx[];
#endif
#ifndef AOS_PC
extern u8 sSaveSelectBgPalette[];
#endif
#ifndef AOS_PC
extern u8 sMainMenuPalette[];
#endif
#ifndef AOS_PC
extern u8 sCreditsBgPalette[];
#endif
#ifndef AOS_PC
extern u8 sTitleLogoBlendPalette[];
#endif
#ifndef AOS_PC
extern u8 sTitleScreenBgPalette[];
#endif
#ifndef AOS_PC
extern u8 sIntroCutsceneBgPalette[];
#endif
#ifndef AOS_PC
extern u8 sLicensedByNintendoBgPalette[];
#endif
#ifndef AOS_PC
extern u8 sGameOverBgPalette[];
#endif
#ifndef AOS_PC
extern u8 sKonamiLogoBgPalette[];
#endif
#ifndef AOS_PC
extern u8 sSoundTestMenuBgMap[];
#endif
#ifndef AOS_PC
extern u8 sSoundTestMenuBgMap2[];
#endif
#ifndef AOS_PC
extern u32 *sMainMenuDeleteBg2Map;
#endif
#ifndef AOS_PC
extern u8 sMainMenuBgMap[];
#endif
#ifndef AOS_PC
extern u8 sSoulTradeMenuBgMap[];
#endif
#ifndef AOS_PC
extern u32 *sMainMenuCopyBg2Map;
#endif
#ifndef AOS_PC
extern u8 sMainMenuBgMap2[];
#endif
#ifndef AOS_PC
extern u8 sMainMenuBgMap3[];
#endif
#ifndef AOS_PC
extern u8 sSoulTradeMenuBgMap2[];
#endif
#ifndef AOS_PC
extern u32 *sMainMenuDeleteBg1Map;
#endif
#ifndef AOS_PC
extern u32 *sMainMenuCopyBg1Map;
#endif
#ifndef AOS_PC
extern u8 sMainMenuBgMap4[];
#endif
#ifndef AOS_PC
extern u8 sMainMenuBgMap5[];
#endif
#ifndef AOS_PC
extern u8 sMainMenuBgMap6[];
#endif
#ifndef AOS_PC
extern u8 sSaveSelectBgMap[];
#endif
#ifndef AOS_PC
extern u8 sCreditsBgMap[];
#endif
#ifndef AOS_PC
extern u8 sCreditsBgMap2[];
#endif
#ifndef AOS_PC
extern u8 sCreditsBgMap3[];
#endif
#ifndef AOS_PC
extern u8 sCreditsBgMap4[];
#endif
#ifndef AOS_PC
extern u8 sTitleScreenBgMap[];
#endif
#ifndef AOS_PC
extern u8 sTitleScreenBgMap2[];
#endif
#ifndef AOS_PC
extern u8 sTitleScreenBgMap3[];
#endif
#ifndef AOS_PC
extern u8 sIntroCutsceneBgMap[];
#endif
#ifndef AOS_PC
extern u8 sIntroCutsceneBgMap2[];
#endif
#ifndef AOS_PC
extern u8 sIntroCutsceneBgMap3[];
#endif
#ifndef AOS_PC
extern u8 sLicensedByNintendoBgMap[];
#endif
#ifndef AOS_PC
extern u8 sGameOverBgMap[];
#endif
#ifndef AOS_PC
extern u8 sKonamiLogoBgMap[];
#endif
extern const u16 sMapCellRoomInfo[]; /* castle map cells, see constants/castle_map.h */
extern const u8 sMapCellEdges[];
extern const s8 sBreakableWallMapEdges[][2]; /* indexed by FLAG_BROKEN_WALL_* */
#ifndef AOS_PC
extern u8 sMapScreenBgPalette[];
#endif
#ifndef AOS_PC
extern u8 sTextBgPalette[];
#endif
#ifndef AOS_PC
extern const s32 sHudMapTiles[3];
#endif
#ifndef AOS_PC
extern const s32 sHudMapPalettes[3];
#endif
extern const struct BestiaryUnusedWords sBestiaryUnusedWords;
#ifndef AOS_PC
extern const struct SolidObjectCallbackStorage sTriggerZoneSolidCallbacks;
#endif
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
#ifndef AOS_PC
extern const s16 sRotatingPlatformShapes[9][2];
#endif
#ifndef AOS_PC
extern struct ObjectTableGraphics sObjectTableGraphics[12];
#endif
extern const struct PrologueBattleSpot sEventScenePrologueBattleSpotsA[5];
#ifndef AOS_PC
extern const struct PrologueBattleSpot sEventScenePrologueBattleSpotsB[2];
#endif
extern const u8 sEventSceneSomaAwakensPeriods[];
#ifndef AOS_PC
extern u8 sEventSceneJuliusBattleStartGfx[];
#endif
extern const struct FragmentFrames sEventSceneEndingFragmentFrames;
extern const struct BurstFrames sEventSceneEndingBurstFrames;
extern const struct BurstAnimations sEventSceneEndingBurstAnimations;
extern const struct BurstPosition sEventSceneEndingBurstPositions[15];
extern const struct EffectStep sEventSceneEndingEmitterBSteps[];
extern const struct EffectSequence sEventSceneEndingEmitterCSequence;
extern const struct EffectStep sEventSceneEndingEmitterDSteps[];
extern const struct EffectSequence sEventSceneEndingEmitterESequence;

#endif /* DATA_0E5364_H */
