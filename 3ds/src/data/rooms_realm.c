/*
 * Chaotic Realm (AREA_REALM): the rooms of sRealmRooms and their entity lists.
 * Room names: sRealmNN = room NN of the Chaotic Realm.
 *
 * Each room: BG layers, graphics and palette loads, transitions (looked up
 * by map cell, no terminator) and then the definition itself, in ROM order.
 * Generated from the ROM (0x08521e50-0x08523fbc). Zero fields are left out.
 */
#include "types.h"
#include "structs/ewram.h"
#include "data/rooms.h"
#include "constants/enemy_ids.h"
#include "constants/areas.h"
#include "constants/item_categories.h"
#include "constants/item_ids.h"
#include "constants/room_entities.h"
#include "constants/soul_types.h"

#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0811E9FC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0811EB8C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0811EC1C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0811F60C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0811F69C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812338C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812341C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812A80C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812AC5C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812AD6C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812C89C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812C92C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812C9BC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812F37C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812F48C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812F59C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812F98C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812FA1C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812FAAC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081333CC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081334DC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081335EC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08134EAC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081351BC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081362BC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813634C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081374DC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081375EC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081376FC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813CE9C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813ED5C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0814076C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08140D5C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08140DEC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0814113C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0814124C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08141A8C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08141B1C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08141BAC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081434CC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081435DC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081436EC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08144B9C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08144CAC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08144EBC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0814611C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0814662C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08146B3C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0814B9AC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0814BABC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0814BB4C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081532EC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081533FC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08153A3C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08153BCC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08153D5C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815433C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815464C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815495C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08155DCC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08155E5C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08155EEC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815680C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081576EC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081577FC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815A4AC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815A53C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815BB8C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815BC1C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815BCAC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815BF6C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815C07C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815C18C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815D17C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815D20C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815D29C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815D68C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815D71C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815D7AC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815D83C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815D8CC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815D95C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815D9EC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815DA7C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815DB0C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815DB9C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815DC2C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815DCBC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815DD4C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815DEFC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815DF8C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815E01C;
#endif
extern struct RoomDefinition sChaoticRealmPortalDestinationRoom1;
extern struct RoomDefinition sRealm00;
extern struct RoomDefinition sRealm01;
extern struct RoomDefinition sRealm02;
extern struct RoomDefinition sRealm03;
extern struct RoomDefinition sRealm04;
extern struct RoomDefinition sRealm05;
extern struct RoomDefinition sRealm06;
extern struct RoomDefinition sRealm07;
extern struct RoomDefinition sRealm08;
extern struct RoomDefinition sRealm09;
extern struct RoomDefinition sRealm10;
extern struct RoomDefinition sRealm11;
extern struct RoomDefinition sRealm12;
extern struct RoomDefinition sRealm13;
extern struct RoomDefinition sRealm14;
extern struct RoomDefinition sRealm15;
extern struct RoomDefinition sRealm16;
extern struct RoomDefinition sRealm17;
extern struct RoomDefinition sRealm18;
extern struct RoomDefinition sRealm19;
extern struct RoomDefinition sRealm21;
extern struct RoomDefinition sRealm24;
extern struct RoomDefinition sRealm25;
extern struct RoomDefinition sRealm26;
extern struct RoomDefinition sRealm27;
extern struct RoomDefinition sRealm28;
extern struct RoomDefinition sRealm29;
extern struct RoomDefinition sRealm30;
extern struct RoomDefinition sRealm31;
extern struct RoomDefinition sRealm33;
extern struct RoomDefinition sRealm34;
extern struct RoomDefinition sRealm35;
extern struct RoomDefinition sRealm36;
extern struct RoomDefinition sRealm37;
extern struct RoomDefinition sRealm38;
extern struct RoomDefinition sRealm39;
extern struct RoomEntityRecord sChaosDestinationRoomEntities[];
extern struct RoomEntityRecord sChaosFightDeathRoomEntities[];
extern struct RoomEntityRecord sChaoticRealmPortalDestinationRoom1Entities[];
extern struct RoomEntityRecord sCorridor14Entities[];
extern struct RoomEntityRecord sEndingRoomDefinitionEntities[];
extern struct RoomEntityRecord sRealm00Entities[];
extern struct RoomEntityRecord sRealm02Entities[];
extern struct RoomEntityRecord sRealm03Entities[];
extern struct RoomEntityRecord sRealm04Entities[];
extern struct RoomEntityRecord sRealm05Entities[];
extern struct RoomEntityRecord sRealm06Entities[];
extern struct RoomEntityRecord sRealm07Entities[];
extern struct RoomEntityRecord sRealm08Entities[];
extern struct RoomEntityRecord sRealm09Entities[];
extern struct RoomEntityRecord sRealm10Entities[];
extern struct RoomEntityRecord sRealm11Entities[];
extern struct RoomEntityRecord sRealm12Entities[];
extern struct RoomEntityRecord sRealm13Entities[];
extern struct RoomEntityRecord sRealm14Entities[];
extern struct RoomEntityRecord sRealm15Entities[];
extern struct RoomEntityRecord sRealm16Entities[];
extern struct RoomEntityRecord sRealm17Entities[];
extern struct RoomEntityRecord sRealm19Entities[];
extern struct RoomEntityRecord sRealm20Entities[];
extern struct RoomEntityRecord sRealm21Entities[];
extern struct RoomEntityRecord sRealm24Entities[];
extern struct RoomEntityRecord sRealm25Entities[];
extern struct RoomEntityRecord sRealm26Entities[];
extern struct RoomEntityRecord sRealm27Entities[];
extern struct RoomEntityRecord sRealm28Entities[];
extern struct RoomEntityRecord sRealm29Entities[];
extern struct RoomEntityRecord sRealm31Entities[];
extern struct RoomEntityRecord sRealm33Entities[];
extern struct RoomEntityRecord sRealm34Entities[];
extern struct RoomEntityRecord sRealm35Entities[];
extern struct RoomEntityRecord sRealm36Entities[];
extern struct RoomEntityRecord sRealm37Entities[];
extern struct RoomEntityRecord sRealm38Entities[];
extern struct RoomEntityRecord sRealm39Entities[];
extern struct RoomEntityRecord sRealm40Entities[];
#ifndef AOS_PC
extern u32 sConveyorSwitchBgPalette[];
#endif
#ifndef AOS_PC
extern u32 sDebugBgDispTestBgPalette[];
#endif
#ifndef AOS_PC
extern u32 sEventSceneEndingTransformationPalette[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119870[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_081198A0[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_081198A8[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_081198B0[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_081198B8[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_081198C0[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_081198D8[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_081198E0[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_081198E8[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_081198F0[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_081198F8[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119930[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119938[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119940[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119950[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119958[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119960[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119980[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119988[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119990[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119998[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_081199A0[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_081199A8[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_081199B0[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_081199D0[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_081199D8[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_081199E0[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_081199E8[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_081199F0[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_081199F8[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119A30[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119A38[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119A40[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119A60[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119A68[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119A70[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119A78[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119A80[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119A88[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119A90[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119A98[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119AB8[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119AC0[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119AC8[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119AD0[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119AD8[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119AE0[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119AE8[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119B10[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119B18[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119B20[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119B28[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119B30[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119B38[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119B40[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119B48[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119B50[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119B60[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119B68[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119B70[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119B78[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119B80[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119B98[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119BA0[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119BA8[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119BB0[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119BB8[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119BC8[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119BD0[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119BD8[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119BE0[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119BE8[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119BF0[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119BF8[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119C00[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119C08[];
#endif
#ifndef AOS_PC
extern u32 sRoomPalette_08119C10[];
#endif
#ifndef AOS_PC
extern u32 sRoomPalette_0811A320[];
#endif
#ifndef AOS_PC
extern u32 sRoomPalette_0811A9E4[];
#endif
#ifndef AOS_PC
extern u32 sRoomPalette_0811AF08[];
#endif
#ifndef AOS_PC
extern u32 sRoomPalette_0811B06C[];
#endif
#ifndef AOS_PC
extern u32 sRoomPalette_0811B590[];
#endif
#ifndef AOS_PC
extern u32 sRoomPalette_0811BAB4[];
#endif
#ifndef AOS_PC
extern u32 sRoomPalette_0811BFD8[];
#endif
#ifndef AOS_PC
extern u32 sRoomPalette_0811C4FC[];
#endif
#ifndef AOS_PC
extern u32 sRoomPalette_0811CF88[];
#endif
#ifndef AOS_PC
extern u32 sRoomPalette_0811D4AC[];
#endif
#ifndef AOS_PC
extern u32 sRoomPalette_0811D4D0[];
#endif
#ifndef AOS_PC
extern u32 sRoomPalette_0811D5F4[];
#endif
#ifndef AOS_PC
extern u32 sRoomPalette_0811D698[];
#endif

/* Room 0: map cell (1, 37), 1 x 1 screen. Items: Chaos Ring (all souls). */
struct RoomBgLayerDefinition sRealm00Layers[] = {
    { .layer = 22, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D8CC },  /* BG1 */
    { .layer = 31, .scrollMode = 32, .control = 0x7ec0, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815DD4C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sRealm00Gfx[] = {
    { sRoomGfx_08119BE0, 16, 0, 4 },
    { sRoomGfx_08119BE8, 0, 0, 8 },
    { NULL },
};

struct RoomResourceLoad sRealm00Palettes[] = {
    { sRoomPalette_0811D698, 0, 0, 4 },
    { NULL },
};

struct RoomTransitionPart sRealm00Exits[] = {
    { .destination = &sRealm04, .cellX = 1 },
};

struct RoomDefinition sRealm00 = {
    .displayControl = 0x1f01,
    .definitionChainMarker = 0xffff,
    .bgLayers = sRealm00Layers,
    .graphicsLoads = sRealm00Gfx,
    .paletteLoads = sRealm00Palettes,
    .entityRecords = sRealm00Entities,
    .roomParts = sRealm00Exits,
    .unk_1C = 0x1,
    .mapX = 1,
    .mapY = 37,
};

/* Room 1: map cell (1, 40), 1 x 1 screen. Save room. */
struct RoomBgLayerDefinition sRealm01Layers[] = {
    { .layer = 22, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D17C },  /* BG1 */
    { .layer = 27, .scrollMode = 35, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D20C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D29C },  /* BG3 */
};

struct RoomResourceLoad sRealm01Gfx[] = {
    { sRoomGfx_08119870, 16, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sRealm01Palettes[] = {
    { sRoomPalette_08119C10, 0, 0, 6 },
    { NULL },
};

struct RoomTransitionPart sRealm01Exits[] = {
    { .destination = &sRealm05, .cellX = 1 },
};

struct RoomDefinition sRealm01 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sRealm01Layers,
    .graphicsLoads = sRealm01Gfx,
    .paletteLoads = sRealm01Palettes,
    .entityRecords = sCorridor14Entities,
    .roomParts = sRealm01Exits,
    .unk_1C = 0x1,
    .mapX = 1,
    .mapY = 40,
};

/* Room 2: map cell (1, 41), 1 x 1 screen. */
struct RoomBgLayerDefinition sRealm02Layers[] = {
    { .layer = 22, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815A4AC },  /* BG1 */
    { .layer = 27, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815A53C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sRealm02Gfx[] = {
    { sRoomGfx_08119B98, 16, 0, 4 },
    { sRoomGfx_08119BA0, 20, 0, 4 },
    { sRoomGfx_08119BA8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sRealm02Palettes[] = {
    { sRoomPalette_0811CF88, 0, 16, 9 },
    { NULL },
};

struct RoomTransitionPart sRealm02Exits[] = {
    { .destination = &sRealm05, .cellX = 1, .cameraY = 256 },
    { .destination = &sRealm03, .cellY = 1, .cameraX = 16 },
};

struct RoomDefinition sRealm02 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sRealm02Layers,
    .graphicsLoads = sRealm02Gfx,
    .paletteLoads = sRealm02Palettes,
    .entityRecords = sRealm02Entities,
    .roomParts = sRealm02Exits,
    .unk_1C = 0x2,
    .mapX = 1,
    .mapY = 41,
};

/* Room 3: map cell (1, 42), 2 x 3 screens. Enemies: Erinys, Demon Lord. */
struct RoomBgLayerDefinition sRealm03Layers[] = {
    { .layer = 6, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 768, .dimensions = &sRoomBgMap_08134EAC },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 768, .dimensions = &sRoomBgMap_081351BC },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 768 },  /* BG3 */
};

struct RoomResourceLoad sRealm03Gfx[] = {
    { sRoomGfx_081199E8, 16, 0, 4 },
    { sRoomGfx_081199F0, 20, 0, 4 },
    { sRoomGfx_081199E0, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sRealm03Palettes[] = {
    { sRoomPalette_0811B590, 0, 16, 4 },
    { sRoomPalette_0811B590, 6, 6, 1 },
    { NULL },
};

struct RoomTransitionPart sRealm03Exits[] = {
    { .destination = &sRealm02, .cellY = -1, .entryXOffset = 65520 },
    { .destination = &sRealm09, .cellX = 2, .cellY = 1 },
};

struct RoomDefinition sRealm03 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sRealm03Layers,
    .graphicsLoads = sRealm03Gfx,
    .paletteLoads = sRealm03Palettes,
    .entityRecords = sRealm03Entities,
    .roomParts = sRealm03Exits,
    .unk_1C = 0x2,
    .mapX = 1,
    .mapY = 42,
};

/* Room 4: map cell (2, 37), 1 x 2 screens. Enemies: Erinys, Alastor. */
struct RoomBgLayerDefinition sRealm04Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_08140D5C },  /* BG1 */
    { .layer = 27, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08140DEC },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 512 },  /* BG3 */
};

struct RoomResourceLoad sRealm04Gfx[] = {
    { sRoomGfx_08119A68, 16, 0, 4 },
    { sRoomGfx_08119A70, 20, 0, 4 },
    { sRoomGfx_08119A78, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sRealm04Palettes[] = {
    { sRoomPalette_0811BFD8, 0, 0, 8 },
    { NULL },
};

struct RoomTransitionPart sRealm04Exits[] = {
    { .destination = &sRealm00, .cellX = -1, .unk_8 = 0xffd0 },
    { .destination = &sRealm06, .cellX = 1, .unk_8 = 0xffd0 },
    { .destination = &sRealm21, .cellX = -1, .cellY = 1 },
};

struct RoomDefinition sRealm04 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sRealm04Layers,
    .graphicsLoads = sRealm04Gfx,
    .paletteLoads = sRealm04Palettes,
    .entityRecords = sRealm04Entities,
    .roomParts = sRealm04Exits,
    .unk_1C = 0x3,
    .mapX = 2,
    .mapY = 37,
};

/* Room 5: map cell (2, 40), 1 x 2 screens. Enemies: Mimic. */
struct RoomBgLayerDefinition sRealm05Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0812AC5C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0812AD6C },  /* BG2 */
    { .layer = 31, .scrollMode = 14, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812A80C },  /* BG3 */
};

struct RoomResourceLoad sRealm05Gfx[] = {
    { sRoomGfx_08119930, 16, 0, 4 },
    { sRoomGfx_08119938, 20, 0, 4 },
    { sRoomGfx_08119940, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sRealm05Palettes[] = {
    { sRoomPalette_0811A9E4, 0, 31, 1 },
    { sRoomPalette_0811A9E4, 1, 1, 1 },
    { sRoomPalette_0811A9E4, 2, 34, 7 },
    { sRoomPalette_0811A9E4, 9, 9, 1 },
    { NULL },
};

struct RoomTransitionPart sRealm05Exits[] = {
    { .destination = &sRealm36, .cellY = -1 },
    { .destination = &sRealm01, .cellX = -1, .unk_8 = 0xffd0 },
    { .destination = &sRealm02, .cellX = -1, .cellY = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sRealm05 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sRealm05Layers,
    .graphicsLoads = sRealm05Gfx,
    .paletteLoads = sRealm05Palettes,
    .entityRecords = sRealm05Entities,
    .roomParts = sRealm05Exits,
    .unk_1C = 0x3,
    .mapX = 2,
    .mapY = 40,
};

/* Room 6: map cell (3, 37), 2 x 1 screens. Enemies: Giant Skeleton. */
struct RoomBgLayerDefinition sRealm06Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_081374DC },  /* BG1 */
    { .layer = 27, .scrollMode = 19, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_081375EC },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_081376FC },  /* BG3 */
};

struct RoomResourceLoad sRealm06Gfx[] = {
    { sRoomGfx_081199D0, 16, 0, 4 },
    { sRoomGfx_081199D8, 20, 0, 4 },
    { sRoomGfx_081199E0, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sRealm06Palettes[] = {
    { sRoomPalette_0811B590, 0, 0, 10 },
    { NULL },
};

struct RoomTransitionPart sRealm06Exits[] = {
    { .destination = &sRealm04, .cellX = -1 },
    { .destination = &sRealm12, .cellX = 2, .unk_8 = 0xffd0 },
};

struct RoomDefinition sRealm06 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sRealm06Layers,
    .graphicsLoads = sRealm06Gfx,
    .paletteLoads = sRealm06Palettes,
    .entityRecords = sRealm06Entities,
    .roomParts = sRealm06Exits,
    .unk_1C = 0x2,
    .mapX = 3,
    .mapY = 37,
};

/* Room 7: map cell (3, 38), 1 x 2 screens. Enemies: Medusa Head. */
struct RoomBgLayerDefinition sRealm07Layers[] = {
    { .layer = 27, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0814124C },  /* BG1 */
    { .layer = 22, .scrollMode = 22, .control = 0x5ec0, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814113C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 512 },  /* BG3 */
};

struct RoomResourceLoad sRealm07Gfx[] = {
    { sRoomGfx_08119A80, 16, 0, 4 },
    { sRoomGfx_08119A90, 20, 0, 4 },
    { sRoomGfx_08119A88, 0, 0, 8 },
    { NULL },
};

struct RoomResourceLoad sRealm07Palettes[] = {
    { sRoomPalette_0811BFD8, 0, 16, 8 },
    { NULL },
};

struct RoomTransitionPart sRealm07Exits[] = {
    { .destination = &sRealm10, .cellX = 1, .unk_8 = 0xffd0 },
    { .destination = &sRealm08, .cellY = 2, .cameraX = 16 },
};

struct RoomDefinition sRealm07 = {
    .displayControl = 0x1f01,
    .definitionChainMarker = 0xffff,
    .bgLayers = sRealm07Layers,
    .graphicsLoads = sRealm07Gfx,
    .paletteLoads = sRealm07Palettes,
    .entityRecords = sRealm07Entities,
    .roomParts = sRealm07Exits,
    .unk_1C = 0x2,
    .mapX = 3,
    .mapY = 38,
};

/*
 * Room 8: map cell (3, 40), 2 x 3 screens. Enemies: Demon Lord, Alastor,
 * Succubus.
 */
struct RoomBgLayerDefinition sRealm08Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 768, .dimensions = &sRoomBgMap_0815433C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 768, .dimensions = &sRoomBgMap_0815464C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 768, .dimensions = &sRoomBgMap_0815495C },  /* BG3 */
};

struct RoomResourceLoad sRealm08Gfx[] = {
    { sRoomGfx_08119B28, 16, 0, 4 },
    { sRoomGfx_08119B30, 20, 0, 4 },
    { sRoomGfx_08119B38, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sRealm08Palettes[] = {
    { sConveyorSwitchBgPalette, 0, 16, 10 },
    { NULL },
};

struct RoomTransitionPart sRealm08Exits[] = {
    { .destination = &sRealm07, .cellY = -1, .entryXOffset = 65520, .unk_8 = 0x30, .cameraY = 256 },
    { .destination = &sRealm15, .cellX = 2, .cellY = 2, .unk_8 = 0xffd0 },
};

struct RoomDefinition sRealm08 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sRealm08Layers,
    .graphicsLoads = sRealm08Gfx,
    .paletteLoads = sRealm08Palettes,
    .entityRecords = sRealm08Entities,
    .roomParts = sRealm08Exits,
    .unk_1C = 0x2,
    .mapX = 3,
    .mapY = 40,
};

/*
 * Room 9: map cell (3, 43), 5 x 2 screens. Enemies: Triton, Fish Head, Dead
 * Crusader.
 */
struct RoomBgLayerDefinition sRealm09Layers[] = {
    { .layer = 6, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 1280, .pixelHeight = 512, .dimensions = &sRoomBgMap_0814611C },  /* BG1 */
    { .layer = 22, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 1280, .pixelHeight = 512, .dimensions = &sRoomBgMap_0814662C },  /* BG2 */
    { .layer = 31, .scrollMode = 11, .control = 0x1f48, .pixelWidth = 640, .pixelHeight = 512, .dimensions = &sRoomBgMap_08146B3C },  /* BG3 */
};

struct RoomResourceLoad sRealm09Gfx[] = {
    { sRoomGfx_08119AB8, 16, 0, 4 },
    { sRoomGfx_08119AC0, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sRealm09Palettes[] = {
    { sRoomPalette_0811C4FC, 0, 0, 4 },
    { NULL },
};

struct RoomTransitionPart sRealm09Exits[] = {
    { .destination = &sRealm03, .cellX = -1, .cameraX = 272, .cameraY = 256 },
    { .destination = &sRealm37, .cellX = 5, .cellY = 1, .cameraY = 256 },
};

struct RoomDefinition sRealm09 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sRealm09Layers,
    .graphicsLoads = sRealm09Gfx,
    .paletteLoads = sRealm09Palettes,
    .entityRecords = sRealm09Entities,
    .roomParts = sRealm09Exits,
    .unk_1C = 0x2,
    .blendControl = 0x1c42,
    .mapX = 3,
    .mapY = 43,
};

/* Room 10: map cell (4, 38), 2 x 1 screens. Enemies: Stolas. */
struct RoomBgLayerDefinition sRealm10Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_081532EC },  /* BG1 */
    { .layer = 27, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 256 },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_081533FC },  /* BG3 */
};

struct RoomResourceLoad sRealm10Gfx[] = {
    { sRoomGfx_08119B10, 16, 0, 4 },
    { sRoomGfx_08119B18, 20, 0, 4 },
    { sRoomGfx_08119B20, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sRealm10Palettes[] = {
    { sConveyorSwitchBgPalette, 0, 0, 10 },
    { NULL },
};

struct RoomTransitionPart sRealm10Exits[] = {
    { .destination = &sRealm07, .cellX = -1 },
    { .destination = &sRealm17, .cellX = 2, .unk_8 = 0xffd0 },
};

struct RoomDefinition sRealm10 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sRealm10Layers,
    .graphicsLoads = sRealm10Gfx,
    .paletteLoads = sRealm10Palettes,
    .entityRecords = sRealm10Entities,
    .roomParts = sRealm10Exits,
    .unk_1C = 0x2,
    .mapX = 4,
    .mapY = 38,
};

/* Room 11: map cell (4, 39), 1 x 1 screen. */
struct RoomBgLayerDefinition sRealm11Layers[] = {
    { .layer = 27, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D95C },  /* BG1 */
    { .layer = 6, .scrollMode = 33, .control = 0x5ec0, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D9EC },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sRealm11Gfx[] = {
    { sRoomGfx_08119BE0, 16, 0, 4 },
    { sRoomGfx_08119BF0, 0, 0, 8 },
    { NULL },
};

struct RoomResourceLoad sRealm11Palettes[] = {
    { sRoomPalette_0811D698, 0, 11, 1 },
    { sRoomPalette_0811D698, 1, 1, 5 },
    { NULL },
};

struct RoomTransitionPart sRealm11Exits[] = {
    { .destination = &sRealm13, .cellX = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sRealm11 = {
    .displayControl = 0x1f01,
    .definitionChainMarker = 0xffff,
    .bgLayers = sRealm11Layers,
    .graphicsLoads = sRealm11Gfx,
    .paletteLoads = sRealm11Palettes,
    .entityRecords = sRealm11Entities,
    .roomParts = sRealm11Exits,
    .unk_1C = 0x1,
    .blendControl = 0x1a44,
    .mapX = 4,
    .mapY = 39,
};

/* Room 12: map cell (5, 37), 5 x 1 screens. Enemies: Gladiator, Basilisk. */
struct RoomBgLayerDefinition sRealm12Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 1280, .pixelHeight = 256, .dimensions = &sRoomBgMap_0811E9FC },  /* BG1 */
    { .layer = 27, .scrollMode = 2, .control = 0x1e48, .pixelWidth = 1280, .pixelHeight = 256, .dimensions = &sRoomBgMap_0811EB8C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 1280, .pixelHeight = 256, .dimensions = &sRoomBgMap_0811EC1C },  /* BG3 */
};

struct RoomResourceLoad sRealm12Gfx[] = {
    { sRoomGfx_081198B8, 16, 0, 4 },
    { sRoomGfx_081198C0, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sRealm12Palettes[] = {
    { sRoomPalette_0811A320, 0, 48, 6 },
    { sRoomPalette_0811A320, 6, 37, 2 },
    { NULL },
};

struct RoomTransitionPart sRealm12Exits[] = {
    { .destination = &sRealm06, .cellX = -1, .unk_8 = 0xffd0, .cameraX = 272 },
    { .destination = &sRealm16, .cellX = 1, .cellY = -1, .entryXOffset = 65520 },
    { .destination = &sRealm31, .cellX = 5 },
};

struct RoomDefinition sRealm12 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sRealm12Layers,
    .graphicsLoads = sRealm12Gfx,
    .paletteLoads = sRealm12Palettes,
    .entityRecords = sRealm12Entities,
    .roomParts = sRealm12Exits,
    .unk_1C = 0x3,
    .mapX = 5,
    .mapY = 37,
};

/* Room 13: map cell (5, 39), 1 x 1 screen. */
struct RoomBgLayerDefinition sRealm13Layers[] = {
    { .layer = 22, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08141B1C },  /* BG1 */
    { .layer = 6, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08141A8C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08141BAC },  /* BG3 */
};

struct RoomResourceLoad sRealm13Gfx[] = {
    { sRoomGfx_08119A80, 16, 0, 4 },
    { sRoomGfx_08119A90, 20, 0, 4 },
    { sRoomGfx_08119A98, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sRealm13Palettes[] = {
    { sRoomPalette_0811BFD8, 1, 17, 4 },
    { sRoomPalette_0811BFD8, 6, 22, 1 },
    { sRoomPalette_0811BFD8, 9, 25, 1 },
    { NULL },
};

struct RoomTransitionPart sRealm13Exits[] = {
    { .destination = &sRealm11, .cellX = -1, .unk_8 = 0xffd0 },
    { .destination = &sRealm18, .cellX = 1, .unk_8 = 0xffd0 },
    { .destination = &sRealm14, .cellY = 1 },
};

struct RoomDefinition sRealm13 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sRealm13Layers,
    .graphicsLoads = sRealm13Gfx,
    .paletteLoads = sRealm13Palettes,
    .entityRecords = sRealm13Entities,
    .roomParts = sRealm13Exits,
    .unk_1C = 0x3,
    .blendControl = 0x1a44,
    .mapX = 5,
    .mapY = 39,
};

/* Room 14: map cell (5, 40), 1 x 2 screens. */
struct RoomBgLayerDefinition sRealm14Layers[] = {
    { .layer = 6, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0814B9AC },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0814BABC },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0814BB4C },  /* BG3 */
};

struct RoomResourceLoad sRealm14Gfx[] = {
    { sRoomGfx_08119AE8, 16, 0, 4 },
    { sRoomGfx_08119AE0, 20, 0, 4 },
    { sRoomGfx_08119AD8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sRealm14Palettes[] = {
    { sRoomPalette_0811C4FC, 0, 32, 1 },
    { sRoomPalette_0811C4FC, 1, 1, 1 },
    { sRoomPalette_0811C4FC, 2, 34, 1 },
    { sRoomPalette_0811C4FC, 3, 2, 1 },
    { sRoomPalette_0811C4FC, 4, 36, 1 },
    { sRoomPalette_0811C4FC, 5, 3, 1 },
    { sRoomPalette_0811C4FC, 6, 38, 4 },
    { NULL },
};

struct RoomTransitionPart sRealm14Exits[] = {
    { .destination = &sRealm13, .cellY = -1 },
    { .destination = &sRealm19, .cellX = 1, .cellY = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sRealm14 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sRealm14Layers,
    .graphicsLoads = sRealm14Gfx,
    .paletteLoads = sRealm14Palettes,
    .entityRecords = sRealm14Entities,
    .roomParts = sRealm14Exits,
    .unk_1C = 0x2,
    .blendControl = 0x1c42,
    .mapX = 5,
    .mapY = 40,
};

/* Room 15: map cell (5, 42), 2 x 1 screens. Enemies: Shadow Knight. */
struct RoomBgLayerDefinition sRealm15Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_081576EC },  /* BG1 */
    { .layer = 27, .scrollMode = 30, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815680C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_081577FC },  /* BG3 */
};

struct RoomResourceLoad sRealm15Gfx[] = {
    { sRoomGfx_08119B78, 16, 0, 4 },
    { sRoomGfx_08119B80, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sRealm15Palettes[] = {
    { sDebugBgDispTestBgPalette, 0, 32, 2 },
    { sDebugBgDispTestBgPalette, 3, 35, 1 },
    { sDebugBgDispTestBgPalette, 5, 37, 1 },
    { NULL },
};

struct RoomTransitionPart sRealm15Exits[] = {
    { .destination = &sRealm08, .cellX = -1, .cameraX = 272, .cameraY = 512 },
    { .destination = &sRealm19, .cellX = 1, .cellY = -1, .entryXOffset = 65520 },
    { .destination = &sRealm25, .cellX = 2, .unk_8 = 0xffd0 },
};

struct RoomDefinition sRealm15 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sRealm15Layers,
    .graphicsLoads = sRealm15Gfx,
    .paletteLoads = sRealm15Palettes,
    .entityRecords = sRealm15Entities,
    .roomParts = sRealm15Exits,
    .unk_1C = 0x3,
    .blendControl = 0x1a44,
    .mapX = 5,
    .mapY = 42,
};

/* Room 16: map cell (6, 36), 1 x 1 screen. */
struct RoomBgLayerDefinition sRealm16Layers[] = {
    { .layer = 22, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815DA7C },  /* BG1 */
    { .layer = 31, .scrollMode = 32, .control = 0x7ec0, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815DD4C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sRealm16Gfx[] = {
    { sRoomGfx_08119BE0, 16, 0, 4 },
    { sRoomGfx_08119BE8, 0, 0, 8 },
    { NULL },
};

struct RoomResourceLoad sRealm16Palettes[] = {
    { sRoomPalette_0811D698, 0, 0, 4 },
    { NULL },
};

struct RoomTransitionPart sRealm16Exits[] = {
    { .destination = &sRealm12, .cellY = 1, .unk_8 = 0xffd0, .cameraX = 272 },
};

struct RoomDefinition sRealm16 = {
    .displayControl = 0x1f01,
    .definitionChainMarker = 0xffff,
    .bgLayers = sRealm16Layers,
    .graphicsLoads = sRealm16Gfx,
    .paletteLoads = sRealm16Palettes,
    .entityRecords = sRealm16Entities,
    .roomParts = sRealm16Exits,
    .unk_1C = 0x1,
    .mapX = 6,
    .mapY = 36,
};

/* Room 17: map cell (6, 38), 2 x 1 screens. Enemies: Shadow Knight. */
struct RoomBgLayerDefinition sRealm17Layers[] = {
    { .layer = 27, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_081333CC },  /* BG1 */
    { .layer = 22, .scrollMode = 16, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_081334DC },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_081335EC },  /* BG3 */
};

struct RoomResourceLoad sRealm17Gfx[] = {
    { sRoomGfx_08119998, 16, 0, 4 },
    { sRoomGfx_081199A0, 20, 0, 4 },
    { sRoomGfx_081199A8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sRealm17Palettes[] = {
    { sRoomPalette_0811B06C, 0, 16, 10 },
    { NULL },
};

struct RoomTransitionPart sRealm17Exits[] = {
    { .destination = &sRealm10, .cellX = -1, .unk_8 = 0xffd0, .cameraX = 272 },
    { .destination = &sRealm26, .cellX = 2 },
};

struct RoomDefinition sRealm17 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sRealm17Layers,
    .graphicsLoads = sRealm17Gfx,
    .paletteLoads = sRealm17Palettes,
    .entityRecords = sRealm17Entities,
    .roomParts = sRealm17Exits,
    .unk_1C = 0x2,
    .blendControl = 0x1a44,
    .mapX = 6,
    .mapY = 38,
};

/* Room 18: map cell (6, 39), 1 x 1 screen. Save room. */
struct RoomBgLayerDefinition sRealm18Layers[] = {
    { .layer = 22, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D17C },  /* BG1 */
    { .layer = 27, .scrollMode = 35, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D20C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D29C },  /* BG3 */
};

struct RoomResourceLoad sRealm18Gfx[] = {
    { sRoomGfx_08119870, 16, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sRealm18Palettes[] = {
    { sRoomPalette_08119C10, 0, 0, 6 },
    { NULL },
};

struct RoomTransitionPart sRealm18Exits[] = {
    { .destination = &sRealm13, .cellX = -1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sRealm18 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sRealm18Layers,
    .graphicsLoads = sRealm18Gfx,
    .paletteLoads = sRealm18Palettes,
    .entityRecords = sCorridor14Entities,
    .roomParts = sRealm18Exits,
    .unk_1C = 0x1,
    .mapX = 6,
    .mapY = 39,
};

/* Room 19: map cell (6, 41), 1 x 1 screen. */
struct RoomBgLayerDefinition sRealm19Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812338C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812341C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sRealm19Gfx[] = {
    { sRoomGfx_081198D8, 16, 0, 4 },
    { sRoomGfx_081198E0, 20, 0, 4 },
    { sRoomGfx_081198F8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sRealm19Palettes[] = {
    { sRoomPalette_0811A320, 0, 16, 10 },
    { NULL },
};

struct RoomTransitionPart sRealm19Exits[] = {
    { .destination = &sRealm14, .cellX = -1, .cameraY = 256 },
    { .destination = &sRealm15, .cellY = 1, .unk_8 = 0xffd0, .cameraX = 272 },
};

struct RoomDefinition sRealm19 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sRealm19Layers,
    .graphicsLoads = sRealm19Gfx,
    .paletteLoads = sRealm19Palettes,
    .entityRecords = sRealm19Entities,
    .roomParts = sRealm19Exits,
    .unk_1C = 0x2,
    .mapX = 6,
    .mapY = 41,
};

/* Room 20: map cell (12, 36), 1 x 1 screen. Enemies: Chaos. */
struct RoomBgLayerDefinition sRealm20Layers[] = {
    { .layer = 31, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D71C },  /* BG1 */
    { .layer = 22, .scrollMode = 34, .control = 0x5ec0, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D68C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sRealm20Gfx[] = {
    { sRoomGfx_08119BD8, 16, 0, 4 },
    { sRoomGfx_08119BF8, 20, 0, 4 },
    { sRoomGfx_08119BD0, 0, 0, 8 },
    { NULL },
};

struct RoomResourceLoad sRealm20Palettes[] = {
    { sRoomPalette_0811D4AC, 0, 0, 1 },
    { sRoomPalette_0811D4D0, 1, 1, 1 },
    { NULL },
};

struct RoomDefinition sRealm20 = {
    .displayControl = 0x1f01,
    .definitionChainMarker = 0xffff,
    .bgLayers = sRealm20Layers,
    .graphicsLoads = sRealm20Gfx,
    .paletteLoads = sRealm20Palettes,
    .entityRecords = sRealm20Entities,
    .roomParts = (struct RoomTransitionPart *)&sRealm20,
    .mapX = 12,
    .mapY = 36,
};

/* Room 21: map cell (1, 38), 1 x 2 screens. Enemies: Slime, Beam Skeleton. */
struct RoomBgLayerDefinition sRealm21Layers[] = {
    { .layer = 6, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0812F37C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0812F48C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0812F59C },  /* BG3 */
};

struct RoomResourceLoad sRealm21Gfx[] = {
    { sRoomGfx_08119980, 16, 0, 4 },
    { sRoomGfx_08119988, 20, 0, 4 },
    { sRoomGfx_081199B0, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sRealm21Palettes[] = {
    { sRoomPalette_0811B06C, 0, 0, 3 },
    { sRoomPalette_0811B06C, 3, 15, 1 },
    { sRoomPalette_0811B06C, 5, 31, 1 },
    { sRoomPalette_0811B06C, 6, 30, 1 },
    { NULL },
};

struct RoomTransitionPart sRealm21Exits[] = {
    { .destination = &sRealm04, .cellX = 1, .cameraY = 256 },
    { .destination = &sRealm36, .cellX = 1, .cellY = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sRealm21 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sRealm21Layers,
    .graphicsLoads = sRealm21Gfx,
    .paletteLoads = sRealm21Palettes,
    .entityRecords = sRealm21Entities,
    .roomParts = sRealm21Exits,
    .unk_1C = 0x2,
    .mapX = 1,
    .mapY = 38,
};

/*
 * Room 22 (sChaosDestinationRoom): map cell (13, 36), 1 x 1 screen. Enemies:
 * Chaos.
 */
struct RoomBgLayerDefinition sChaosDestinationRoomLayers[] = {
    { .layer = 22, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D7AC },  /* BG1 */
    { .layer = 27, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D83C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sChaosDestinationRoomGfx[] = {
    { sRoomGfx_08119C00, 16, 0, 4 },
    { sRoomGfx_08119C08, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sChaosDestinationRoomPalettes[] = {
    { sRoomPalette_0811D5F4, 0, 0, 2 },
    { NULL },
};

struct RoomDefinition sChaosDestinationRoom = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sChaosDestinationRoomLayers,
    .graphicsLoads = sChaosDestinationRoomGfx,
    .paletteLoads = sChaosDestinationRoomPalettes,
    .entityRecords = sChaosDestinationRoomEntities,
    .roomParts = (struct RoomTransitionPart *)&sChaosDestinationRoom,
    .mapX = 13,
    .mapY = 36,
};

/* Room 23 (sEndingRoomDefinition): map cell (14, 36), 1 x 1 screen. */
struct RoomBgLayerDefinition sEndingRoomDefinitionLayers[] = {
    { .layer = 27, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815DF8C },  /* BG1 */
    { .layer = 22, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815DEFC },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815E01C },  /* BG3 */
};

struct RoomResourceLoad sEndingRoomDefinitionGfx[] = {
    { sRoomGfx_081198A0, 16, 0, 4 },
    { sRoomGfx_081198A8, 20, 0, 4 },
    { sRoomGfx_081198B0, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sEndingRoomDefinitionPalettes[] = {
    { sEventSceneEndingTransformationPalette, 0, 16, 5 },
    { NULL },
};

struct RoomDefinition sEndingRoomDefinition = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sEndingRoomDefinitionLayers,
    .graphicsLoads = sEndingRoomDefinitionGfx,
    .paletteLoads = sEndingRoomDefinitionPalettes,
    .entityRecords = sEndingRoomDefinitionEntities,
    .roomParts = (struct RoomTransitionPart *)&sEndingRoomDefinition,
    .mapX = 14,
    .mapY = 36,
};

/*
 * Room 24: map cell (7, 41), 1 x 1 screen. Enemies: Final Guard. Items:
 * Super Potion.
 */
struct RoomBgLayerDefinition sRealm24Layers[] = {
    { .layer = 6, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812F98C },  /* BG1 */
    { .layer = 22, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812FA1C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812FAAC },  /* BG3 */
};

struct RoomResourceLoad sRealm24Gfx[] = {
    { sRoomGfx_08119980, 16, 0, 4 },
    { sRoomGfx_08119988, 20, 0, 4 },
    { sRoomGfx_08119990, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sRealm24Palettes[] = {
    { sRoomPalette_0811B06C, 0, 0, 10 },
    { NULL },
};

struct RoomTransitionPart sRealm24Exits[] = {
    { .destination = &sRealm27, .cellX = 1, .cameraY = 256 },
};

struct RoomDefinition sRealm24 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sRealm24Layers,
    .graphicsLoads = sRealm24Gfx,
    .paletteLoads = sRealm24Palettes,
    .entityRecords = sRealm24Entities,
    .roomParts = sRealm24Exits,
    .unk_1C = 0x1,
    .mapX = 7,
    .mapY = 41,
};

/* Room 25: map cell (7, 42), 1 x 1 screen. Enemies: Mimic. */
struct RoomBgLayerDefinition sRealm25Layers[] = {
    { .layer = 6, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815BB8C },  /* BG1 */
    { .layer = 22, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815BC1C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815BCAC },  /* BG3 */
};

struct RoomResourceLoad sRealm25Gfx[] = {
    { sRoomGfx_08119BB0, 16, 0, 4 },
    { sRoomGfx_08119BB8, 20, 0, 4 },
    { sRoomGfx_08119BC8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sRealm25Palettes[] = {
    { sRoomPalette_0811CF88, 0, 16, 9 },
    { NULL },
};

struct RoomTransitionPart sRealm25Exits[] = {
    { .destination = &sRealm15, .cellX = -1, .unk_8 = 0xffd0, .cameraX = 272 },
};

struct RoomDefinition sRealm25 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sRealm25Layers,
    .graphicsLoads = sRealm25Gfx,
    .paletteLoads = sRealm25Palettes,
    .entityRecords = sRealm25Entities,
    .roomParts = sRealm25Exits,
    .unk_1C = 0x1,
    .mapX = 7,
    .mapY = 42,
};

/* Room 26: map cell (8, 38), 1 x 2 screens. Enemies: Alastor. */
struct RoomBgLayerDefinition sRealm26Layers[] = {
    { .layer = 6, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_081434CC },  /* BG1 */
    { .layer = 22, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_081435DC },  /* BG2 */
    { .layer = 31, .scrollMode = 24, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_081436EC },  /* BG3 */
};

struct RoomResourceLoad sRealm26Gfx[] = {
    { sRoomGfx_08119AC8, 16, 0, 4 },
    { sRoomGfx_08119AD0, 20, 0, 4 },
    { sRoomGfx_08119AD8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sRealm26Palettes[] = {
    { sRoomPalette_0811C4FC, 0, 16, 1 },
    { sRoomPalette_0811C4FC, 1, 1, 2 },
    { sRoomPalette_0811C4FC, 5, 3, 1 },
    { sRoomPalette_0811C4FC, 6, 22, 1 },
    { sRoomPalette_0811C4FC, 7, 3, 1 },
    { NULL },
};

struct RoomTransitionPart sRealm26Exits[] = {
    { .destination = &sRealm17, .cellX = -1, .unk_8 = 0xffd0, .cameraX = 272 },
    { .destination = &sRealm28, .cellX = 1, .unk_8 = 0xffd0 },
    { .destination = &sRealm38, .cellX = 1, .cellY = 1 },
};

struct RoomDefinition sRealm26 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sRealm26Layers,
    .graphicsLoads = sRealm26Gfx,
    .paletteLoads = sRealm26Palettes,
    .entityRecords = sRealm26Entities,
    .roomParts = sRealm26Exits,
    .unk_1C = 0x3,
    .blendControl = 0x1c42,
    .mapX = 8,
    .mapY = 38,
};

/* Room 27: map cell (8, 40), 1 x 3 screens. Enemies: Erinys, Succubus. */
struct RoomBgLayerDefinition sRealm27Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 768, .dimensions = &sRoomBgMap_08153A3C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 768, .dimensions = &sRoomBgMap_08153BCC },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 768, .dimensions = &sRoomBgMap_08153D5C },  /* BG3 */
};

struct RoomResourceLoad sRealm27Gfx[] = {
    { sRoomGfx_08119B40, 16, 0, 4 },
    { sRoomGfx_08119B48, 20, 0, 4 },
    { sRoomGfx_08119B50, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sRealm27Palettes[] = {
    { sConveyorSwitchBgPalette, 0, 32, 9 },
    { NULL },
};

struct RoomTransitionPart sRealm27Exits[] = {
    { .destination = &sRealm38, .cellX = 1, .cameraY = 256 },
    { .destination = &sRealm24, .cellX = -1, .cellY = 1, .unk_8 = 0xffd0 },
    { .destination = &sRealm37, .cellY = 3 },
};

struct RoomDefinition sRealm27 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sRealm27Layers,
    .graphicsLoads = sRealm27Gfx,
    .paletteLoads = sRealm27Palettes,
    .entityRecords = sRealm27Entities,
    .roomParts = sRealm27Exits,
    .unk_1C = 0x3,
    .mapX = 8,
    .mapY = 40,
};

/*
 * Room 28: map cell (9, 38), 1 x 1 screen. Enemies: Iron Golem. Items: High
 * Mind Up.
 */
struct RoomBgLayerDefinition sRealm28Layers[] = {
    { .layer = 6, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_081362BC },  /* BG1 */
    { .layer = 22, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813634C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sRealm28Gfx[] = {
    { sRoomGfx_081199D0, 16, 0, 4 },
    { sRoomGfx_081199F8, 20, 0, 4 },
    { sRoomGfx_081199E0, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sRealm28Palettes[] = {
    { sRoomPalette_0811B590, 0, 0, 3 },
    { sRoomPalette_0811B590, 6, 6, 4 },
    { NULL },
};

struct RoomTransitionPart sRealm28Exits[] = {
    { .destination = &sRealm26, .cellX = -1 },
};

struct RoomDefinition sRealm28 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sRealm28Layers,
    .graphicsLoads = sRealm28Gfx,
    .paletteLoads = sRealm28Palettes,
    .entityRecords = sRealm28Entities,
    .roomParts = sRealm28Exits,
    .unk_1C = 0x1,
    .mapX = 9,
    .mapY = 38,
};

/*
 * Room 29: map cell (9, 41), 1 x 1 screen. Enemies: Iron Golem. Items: Mana
 * Prism.
 */
struct RoomBgLayerDefinition sRealm29Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812C89C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812C92C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812C9BC },  /* BG3 */
};

struct RoomResourceLoad sRealm29Gfx[] = {
    { sRoomGfx_08119950, 16, 0, 4 },
    { sRoomGfx_08119958, 20, 0, 4 },
    { sRoomGfx_08119960, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sRealm29Palettes[] = {
    { sRoomPalette_0811AF08, 0, 0, 7 },
    { NULL },
};

struct RoomTransitionPart sRealm29Exits[] = {
    { .destination = &sRealm31, .cellX = 1, .cameraY = 1024 },
};

struct RoomDefinition sRealm29 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sRealm29Layers,
    .graphicsLoads = sRealm29Gfx,
    .paletteLoads = sRealm29Palettes,
    .entityRecords = sRealm29Entities,
    .roomParts = sRealm29Exits,
    .unk_1C = 0x1,
    .mapX = 9,
    .mapY = 41,
};

/* Room 30: map cell (9, 44), 1 x 1 screen. Save room. */
struct RoomBgLayerDefinition sRealm30Layers[] = {
    { .layer = 22, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D17C },  /* BG1 */
    { .layer = 27, .scrollMode = 35, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D20C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D29C },  /* BG3 */
};

struct RoomResourceLoad sRealm30Gfx[] = {
    { sRoomGfx_08119870, 16, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sRealm30Palettes[] = {
    { sRoomPalette_08119C10, 0, 0, 6 },
    { NULL },
};

struct RoomTransitionPart sRealm30Exits[] = {
    { .destination = &sChaoticRealmPortalDestinationRoom1, .cellX = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sRealm30 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sRealm30Layers,
    .graphicsLoads = sRealm30Gfx,
    .paletteLoads = sRealm30Palettes,
    .entityRecords = sCorridor14Entities,
    .roomParts = sRealm30Exits,
    .unk_1C = 0x1,
    .mapX = 9,
    .mapY = 44,
};

/*
 * Room 31: map cell (10, 37), 1 x 7 screens. Enemies: Beam Skeleton,
 * Lubicant, Dead Crusader.
 */
struct RoomBgLayerDefinition sRealm31Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 1792, .dimensions = &sRoomBgMap_08144B9C },  /* BG1 */
    { .layer = 27, .scrollMode = 12, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 464, .dimensions = &sRoomBgMap_08144CAC },  /* BG2 */
    { .layer = 31, .scrollMode = 12, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 976, .dimensions = &sRoomBgMap_08144EBC },  /* BG3 */
};

struct RoomResourceLoad sRealm31Gfx[] = {
    { sRoomGfx_08119AC8, 16, 0, 4 },
    { sRoomGfx_08119AD0, 20, 0, 4 },
    { sRoomGfx_08119AD8, 24, 0, 4 },
    { sRoomGfx_08119AC0, 25, 1, 1 },
    { NULL },
};

struct RoomResourceLoad sRealm31Palettes[] = {
    { sRoomPalette_0811C4FC, 0, 16, 1 },
    { sRoomPalette_0811C4FC, 1, 1, 4 },
    { sRoomPalette_0811C4FC, 3, 19, 1 },
    { sRoomPalette_0811C4FC, 5, 3, 1 },
    { NULL },
};

struct RoomTransitionPart sRealm31Exits[] = {
    { .destination = &sRealm12, .cellX = -1, .unk_8 = 0xffd0, .cameraX = 1040 },
    { .destination = &sRealm33, .cellX = 1, .unk_8 = 0xffd0 },
    { .destination = &sRealm34, .cellX = 1, .cellY = 3, .unk_8 = 0xffd0 },
    { .destination = &sRealm29, .cellX = -1, .cellY = 4, .unk_8 = 0xffd0 },
    { .destination = &sRealm35, .cellX = 1, .cellY = 6, .unk_8 = 0xffd0 },
    { .destination = &sChaoticRealmPortalDestinationRoom1, .cellY = 7, .unk_8 = 0xffd0 },
};

struct RoomDefinition sRealm31 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sRealm31Layers,
    .graphicsLoads = sRealm31Gfx,
    .paletteLoads = sRealm31Palettes,
    .entityRecords = sRealm31Entities,
    .roomParts = sRealm31Exits,
    .unk_1C = 0x6,
    .blendControl = 0x1a44,
    .mapX = 10,
    .mapY = 37,
};

/*
 * Room 32 (sChaoticRealmPortalDestinationRoom1): map cell (10, 44), 1 x 1
 * screen.
 */
struct RoomBgLayerDefinition sChaoticRealmPortalDestinationRoom1Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813ED5C },  /* BG1 */
    { .layer = 6, .scrollMode = 21, .control = 0x5ec0, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813CE9C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sChaoticRealmPortalDestinationRoom1Gfx[] = {
    { sRoomGfx_08119A30, 16, 0, 4 },
    { sRoomGfx_08119A38, 20, 0, 4 },
    { sRoomGfx_08119A40, 24, 0, 4 },
    { sRoomGfx_08119A60, 0, 0, 8 },
    { NULL },
};

struct RoomResourceLoad sChaoticRealmPortalDestinationRoom1Palettes[] = {
    { sRoomPalette_0811BAB4, 0, 16, 10 },
    { NULL },
};

struct RoomTransitionPart sChaoticRealmPortalDestinationRoom1Exits[] = {
    { .destination = &sRealm31, .cellY = -1, .unk_8 = 0x30, .cameraY = 1536 },
    { .destination = &sRealm30, .cellX = -1, .unk_8 = 0xffd0 },
    { .destination = &sRealm39, .cellX = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sChaoticRealmPortalDestinationRoom1 = {
    .displayControl = 0x1f01,
    .definitionChainMarker = 0xffff,
    .bgLayers = sChaoticRealmPortalDestinationRoom1Layers,
    .graphicsLoads = sChaoticRealmPortalDestinationRoom1Gfx,
    .paletteLoads = sChaoticRealmPortalDestinationRoom1Palettes,
    .entityRecords = sChaoticRealmPortalDestinationRoom1Entities,
    .roomParts = sChaoticRealmPortalDestinationRoom1Exits,
    .unk_1C = 0x3,
    .blendControl = 0x1a44,
    .mapX = 10,
    .mapY = 44,
};

/* Room 33: map cell (11, 37), 1 x 1 screen. */
struct RoomBgLayerDefinition sRealm33Layers[] = {
    { .layer = 22, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815DB0C },  /* BG1 */
    { .layer = 31, .scrollMode = 32, .control = 0x7ec0, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815DD4C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sRealm33Gfx[] = {
    { sRoomGfx_08119BE0, 16, 0, 4 },
    { sRoomGfx_08119BE8, 0, 0, 8 },
    { NULL },
};

struct RoomResourceLoad sRealm33Palettes[] = {
    { sRoomPalette_0811D698, 0, 0, 4 },
    { NULL },
};

struct RoomTransitionPart sRealm33Exits[] = {
    { .destination = &sRealm31, .cellX = -1 },
};

struct RoomDefinition sRealm33 = {
    .displayControl = 0x1f01,
    .definitionChainMarker = 0xffff,
    .bgLayers = sRealm33Layers,
    .graphicsLoads = sRealm33Gfx,
    .paletteLoads = sRealm33Palettes,
    .entityRecords = sRealm33Entities,
    .roomParts = sRealm33Exits,
    .unk_1C = 0x1,
    .mapX = 11,
    .mapY = 37,
};

/* Room 34: map cell (11, 40), 1 x 1 screen. */
struct RoomBgLayerDefinition sRealm34Layers[] = {
    { .layer = 22, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815DB9C },  /* BG1 */
    { .layer = 31, .scrollMode = 32, .control = 0x7ec0, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815DD4C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sRealm34Gfx[] = {
    { sRoomGfx_08119BE0, 16, 0, 4 },
    { sRoomGfx_08119BE8, 0, 0, 8 },
    { NULL },
};

struct RoomResourceLoad sRealm34Palettes[] = {
    { sRoomPalette_0811D698, 0, 0, 4 },
    { NULL },
};

struct RoomTransitionPart sRealm34Exits[] = {
    { .destination = &sRealm31, .cellX = -1, .cameraY = 768 },
};

struct RoomDefinition sRealm34 = {
    .displayControl = 0x1f01,
    .definitionChainMarker = 0xffff,
    .bgLayers = sRealm34Layers,
    .graphicsLoads = sRealm34Gfx,
    .paletteLoads = sRealm34Palettes,
    .entityRecords = sRealm34Entities,
    .roomParts = sRealm34Exits,
    .unk_1C = 0x1,
    .mapX = 11,
    .mapY = 40,
};

/* Room 35: map cell (11, 43), 1 x 1 screen. */
struct RoomBgLayerDefinition sRealm35Layers[] = {
    { .layer = 22, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815DC2C },  /* BG1 */
    { .layer = 31, .scrollMode = 32, .control = 0x7ec0, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815DD4C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sRealm35Gfx[] = {
    { sRoomGfx_08119BE0, 16, 0, 4 },
    { sRoomGfx_08119BE8, 0, 0, 8 },
    { NULL },
};

struct RoomResourceLoad sRealm35Palettes[] = {
    { sRoomPalette_0811D698, 0, 0, 4 },
    { NULL },
};

struct RoomTransitionPart sRealm35Exits[] = {
    { .destination = &sRealm31, .cellX = -1, .cameraY = 1536 },
};

struct RoomDefinition sRealm35 = {
    .displayControl = 0x1f01,
    .definitionChainMarker = 0xffff,
    .bgLayers = sRealm35Layers,
    .graphicsLoads = sRealm35Gfx,
    .paletteLoads = sRealm35Palettes,
    .entityRecords = sRealm35Entities,
    .roomParts = sRealm35Exits,
    .unk_1C = 0x1,
    .mapX = 11,
    .mapY = 43,
};

/* Room 36: map cell (2, 39), 1 x 1 screen. */
struct RoomBgLayerDefinition sRealm36Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0811F60C },  /* BG1 */
    { .layer = 23, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0811F69C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sRealm36Gfx[] = {
    { sRoomGfx_081198E8, 16, 0, 4 },
    { sRoomGfx_081198F0, 20, 0, 4 },
    { sRoomGfx_081198C0, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sRealm36Palettes[] = {
    { sRoomPalette_0811A320, 0, 32, 7 },
    { NULL },
};

struct RoomTransitionPart sRealm36Exits[] = {
    { .destination = &sRealm21, .cellX = -1, .cameraY = 256 },
    { .destination = &sRealm05, .cellY = 1 },
};

struct RoomDefinition sRealm36 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sRealm36Layers,
    .graphicsLoads = sRealm36Gfx,
    .paletteLoads = sRealm36Palettes,
    .entityRecords = sRealm36Entities,
    .roomParts = sRealm36Exits,
    .unk_1C = 0x2,
    .mapX = 2,
    .mapY = 39,
};

/* Room 37: map cell (8, 43), 1 x 2 screens. */
struct RoomBgLayerDefinition sRealm37Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0815BF6C },  /* BG1 */
    { .layer = 27, .scrollMode = 12, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 464, .dimensions = &sRoomBgMap_0815C07C },  /* BG2 */
    { .layer = 31, .scrollMode = 12, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 464, .dimensions = &sRoomBgMap_0815C18C },  /* BG3 */
};

struct RoomResourceLoad sRealm37Gfx[] = {
    { sRoomGfx_08119B98, 16, 0, 4 },
    { sRoomGfx_08119BA0, 20, 0, 4 },
    { sRoomGfx_08119BA8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sRealm37Palettes[] = {
    { sRoomPalette_0811CF88, 0, 16, 9 },
    { NULL },
};

struct RoomTransitionPart sRealm37Exits[] = {
    { .destination = &sRealm27, .cellY = -1, .unk_8 = 0x30, .cameraY = 512 },
    { .destination = &sRealm09, .cellX = -1, .cellY = 1, .cameraX = 1040, .cameraY = 256 },
};

struct RoomDefinition sRealm37 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sRealm37Layers,
    .graphicsLoads = sRealm37Gfx,
    .paletteLoads = sRealm37Palettes,
    .entityRecords = sRealm37Entities,
    .roomParts = sRealm37Exits,
    .unk_1C = 0x2,
    .blendControl = 0x1a44,
    .mapX = 8,
    .mapY = 43,
};

/* Room 38: map cell (9, 39), 1 x 2 screens. Enemies: Medusa Head, Erinys. */
struct RoomBgLayerDefinition sRealm38Layers[] = {
    { .layer = 27, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0814076C },  /* BG1 */
    { .layer = 22, .scrollMode = 22, .control = 0x5ec0, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814113C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 512 },  /* BG3 */
};

struct RoomResourceLoad sRealm38Gfx[] = {
    { sRoomGfx_08119A80, 16, 0, 4 },
    { sRoomGfx_08119A90, 20, 0, 4 },
    { sRoomGfx_08119A88, 0, 0, 8 },
    { NULL },
};

struct RoomResourceLoad sRealm38Palettes[] = {
    { sRoomPalette_0811BFD8, 0, 16, 8 },
    { NULL },
};

struct RoomTransitionPart sRealm38Exits[] = {
    { .destination = &sRealm26, .cellX = -1, .cameraY = 256 },
    { .destination = &sRealm27, .cellX = -1, .cellY = 1 },
};

struct RoomDefinition sRealm38 = {
    .displayControl = 0x1f01,
    .definitionChainMarker = 0xffff,
    .bgLayers = sRealm38Layers,
    .graphicsLoads = sRealm38Gfx,
    .paletteLoads = sRealm38Palettes,
    .entityRecords = sRealm38Entities,
    .roomParts = sRealm38Exits,
    .unk_1C = 0x2,
    .mapX = 9,
    .mapY = 39,
};

/* Room 39: map cell (11, 44), 1 x 1 screen. */
struct RoomBgLayerDefinition sRealm39Layers[] = {
    { .layer = 22, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815DCBC },  /* BG1 */
    { .layer = 31, .scrollMode = 32, .control = 0x7ec0, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815DD4C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sRealm39Gfx[] = {
    { sRoomGfx_08119BE0, 16, 0, 4 },
    { sRoomGfx_08119BE8, 0, 0, 8 },
    { NULL },
};

struct RoomResourceLoad sRealm39Palettes[] = {
    { sRoomPalette_0811D698, 0, 0, 4 },
    { NULL },
};

struct RoomTransitionPart sRealm39Exits[] = {
    { .destination = &sChaoticRealmPortalDestinationRoom1, .cellX = -1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sRealm39 = {
    .displayControl = 0x1f01,
    .definitionChainMarker = 0xffff,
    .bgLayers = sRealm39Layers,
    .graphicsLoads = sRealm39Gfx,
    .paletteLoads = sRealm39Palettes,
    .entityRecords = sRealm39Entities,
    .roomParts = sRealm39Exits,
    .unk_1C = 0x1,
    .mapX = 11,
    .mapY = 44,
};

/* Room 40: map cell (12, 37). */
struct RoomBgLayerDefinition sRealm40Layers[] = {
    { .layer = 22, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256 },  /* BG1 */
    { .layer = 27, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256 },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sRealm40Gfx[] = {
    { NULL },
};

struct RoomResourceLoad sRealm40Palettes[] = {
    { NULL },
};

struct RoomDefinition sRealm40 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sRealm40Layers,
    .graphicsLoads = sRealm40Gfx,
    .paletteLoads = sRealm40Palettes,
    .entityRecords = sRealm40Entities,
    .roomParts = (struct RoomTransitionPart *)&sRealm40,
    .mapX = 12,
    .mapY = 37,
};

/* sChaosFightDeathRoom: map cell (13, 37), 1 x 1 screen. */
struct RoomBgLayerDefinition sChaosFightDeathRoomLayers[] = {
    { .layer = 27, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08155E5C },  /* BG1 */
    { .layer = 22, .scrollMode = 29, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08155DCC },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08155EEC },  /* BG3 */
};

struct RoomResourceLoad sChaosFightDeathRoomGfx[] = {
    { sRoomGfx_08119B60, 16, 0, 4 },
    { sRoomGfx_08119B68, 20, 0, 4 },
    { sRoomGfx_08119B70, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sChaosFightDeathRoomPalettes[] = {
    { sDebugBgDispTestBgPalette, 0, 0, 10 },
    { NULL },
};

struct RoomDefinition sChaosFightDeathRoom = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sChaosFightDeathRoomLayers,
    .graphicsLoads = sChaosFightDeathRoomGfx,
    .paletteLoads = sChaosFightDeathRoomPalettes,
    .entityRecords = sChaosFightDeathRoomEntities,
    .roomParts = (struct RoomTransitionPart *)&sChaosFightDeathRoom,
    .mapX = 13,
    .mapY = 37,
};

struct RoomEntityRecord sRealm00Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x3 },
    { .x = 120, .y = 152, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_COMPLETION_ITEM, .entityId = ITEM_CATEGORY_ARMOR, .spawnParam0 = 0x4c, .spawnParam1 = ITEM_ID_CHAOS_RING - ITEM_ID_FIRST_ARMOR },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sRealm02Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x3 },
    { .x = 48, .y = 144, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x8 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sRealm03Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x3 },
    { .x = 464, .y = 152, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0xc, .spawnParam1 = 0x6 },
    { .x = 240, .y = 216, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0xc },
    { .x = 88, .y = 224, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ERINYS },
    { .x = 304, .y = 280, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0xc },
    { .x = 80, .y = 312, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0xc },
    { .x = 232, .y = 352, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ERINYS },
    { .x = 240, .y = 408, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0xc },
    { .x = 336, .y = 512, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_DEMON_LORD },
    { .x = 432, .y = 584, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0xc },
    { .x = 400, .y = 696, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0xc, .spawnParam1 = 0x1 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sRealm04Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x3 },
    { .x = 64, .y = 256, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ERINYS },
    { .x = 112, .y = 352, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ALASTOR },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sRealm05Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x3 },
    { .x = 136, .y = 272, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP },
    { .x = 128, .y = 352, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MIMIC },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sRealm06Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x3 },
    { .x = 256, .y = 176, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GIANT_SKELETON },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sRealm07Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x3 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MEDUSA_HEAD, .flags = 0x1, .spawnParam0 = 0x2, .spawnParam1 = 0x3 },
    { .x = 104, .y = 288, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROTATING_PLATFORM, .flags = 0x1 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sRealm08Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x3 },
    { .x = 72, .y = 168, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE, .spawnParam0 = 0x900 },
    { .x = 224, .y = 192, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_DEMON_LORD },
    { .x = 456, .y = 200, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE, .spawnParam0 = 0x900 },
    { .x = 128, .y = 320, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ALASTOR },
    { .x = 72, .y = 392, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE, .spawnParam0 = 0x900 },
    { .x = 200, .y = 392, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE, .spawnParam0 = 0x900 },
    { .x = 256, .y = 411, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SUCCUBUS, .spawnParam0 = 0x1 },
    { .x = 456, .y = 520, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE, .spawnParam0 = 0x900 },
    { .x = 416, .y = 536, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SUCCUBUS, .spawnParam0 = 0x1 },
    { .x = 160, .y = 616, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SUCCUBUS, .spawnParam0 = 0x1 },
    { .x = 72, .y = 648, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE, .spawnParam0 = 0x900 },
    { .x = 456, .y = 648, .spawnIndex = 12, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE, .spawnParam0 = 0x900 },
    { .x = 352, .y = 656, .spawnIndex = 13, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SUCCUBUS, .spawnParam0 = 0x1 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sRealm09Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x3 },
    { .x = 144, .y = 96, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE, .spawnParam0 = 0x900 },
    { .x = 160, .y = 432, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_TRITON },
    { .x = 240, .y = 96, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE, .spawnParam0 = 0x900 },
    { .x = 272, .y = 256, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE, .spawnParam0 = 0x900, .spawnParam1 = 0x1 },
    { .x = 288, .y = 432, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_FISH_HEAD, .spawnParam0 = 0x6 },
    { .x = 336, .y = 96, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE, .spawnParam0 = 0x900 },
    { .x = 336, .y = 176, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_DEAD_CRUSADER },
    { .x = 560, .y = 144, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_DEAD_CRUSADER },
    { .x = 656, .y = 96, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE, .spawnParam0 = 0x900 },
    { .x = 864, .y = 400, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_TRITON },
    { .x = 896, .y = 176, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_DEAD_CRUSADER },
    { .x = 928, .y = 400, .spawnIndex = 12, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_FISH_HEAD, .spawnParam0 = 0x3 },
    { .x = 976, .y = 96, .spawnIndex = 13, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE, .spawnParam0 = 0x900 },
    { .x = 992, .y = 400, .spawnIndex = 14, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_TRITON },
    { .x = 1024, .y = 176, .spawnIndex = 15, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_DEAD_CRUSADER },
    { .x = 1056, .y = 400, .spawnIndex = 16, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_FISH_HEAD, .spawnParam0 = 0x3 },
    { .x = 1136, .y = 96, .spawnIndex = 17, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE, .spawnParam0 = 0x900 },
    { .x = 1232, .y = 160, .spawnIndex = 18, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE, .spawnParam0 = 0x900 },
    { .x = 1232, .y = 256, .spawnIndex = 19, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE, .spawnParam0 = 0x900 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sRealm10Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x3 },
    { .x = 256, .y = 176, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_STOLAS, .spawnParam0 = 0x58, .spawnParam1 = 0x58 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sRealm11Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_EVENT_SCENE_CONTROLLER, .flags = 0x1, .spawnParam0 = 0x16 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x3 },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x4, .spawnParam1 = 0x2d },
    { .x = 128, .y = 192, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CHAOTIC_REALM_VORTEX, .flags = 0x1 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sRealm12Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x3 },
    { .x = 256, .y = 176, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GLADIATOR },
    { .x = 256, .y = 128, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE },
    { .x = 512, .y = 128, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE },
    { .x = 512, .y = 176, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BASILISK },
    { .x = 768, .y = 128, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .entityId = 1, .spawnParam1 = 0x1 },
    { .x = 768, .y = 176, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BASILISK },
    { .x = 1024, .y = 128, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE },
    { .x = 1024, .y = 176, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GLADIATOR },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sRealm13Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x3 },
    { .x = 8, .y = 160, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BOSS_DOOR, .spawnParam1 = 0x7 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sRealm14Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x3 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sRealm15Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x3 },
    { .x = 256, .y = 176, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SHADOW_KNIGHT },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sRealm16Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x3 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sRealm17Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x3 },
    { .x = 256, .y = 176, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SHADOW_KNIGHT },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sRealm19Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x3 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sRealm20Entities[] = {
    { .x = 128, .y = 128, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_CHAOS, .spawnParam0 = 0x1 },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x42 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sRealm21Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x3 },
    { .x = 176, .y = 96, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE, .spawnParam0 = 0x900 },
    { .x = 176, .y = 136, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE, .spawnParam0 = 0x900 },
    { .x = 80, .y = 144, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SLIME, .spawnParam0 = 0x1 },
    { .x = 48, .y = 224, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BEAM_SKELETON },
    { .x = 192, .y = 320, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BEAM_SKELETON },
    { .x = 176, .y = 392, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE, .spawnParam0 = 0x900 },
    { .x = 112, .y = 440, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SLIME },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sChaosDestinationRoomEntities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x25 },
    { .x = 120, .y = 128, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_CHAOS, .spawnParam0 = 0x1, .spawnParam1 = 0x1 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sEndingRoomDefinitionEntities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x37 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x38 },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x39 },
    { .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x3a },
    { .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x3b },
    { .x = 138, .y = 703, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_EVENT_SCENE_CONTROLLER, .flags = 0x1, .spawnParam0 = 0x17 },
    { .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_EVENT_SCENE_CONTROLLER, .flags = 0x1, .spawnParam0 = 0x18 },
    { .x = 138, .y = 703, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_EVENT_SCENE_CONTROLLER, .flags = 0x1, .spawnParam0 = 0x1d },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sRealm24Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x3 },
    { .x = 48, .y = 184, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_CONSUMABLE, .spawnParam0 = 0x72, .spawnParam1 = ITEM_ID_SUPER_POTION },
    { .x = 80, .y = 176, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_FINAL_GUARD },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sRealm25Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x3 },
    { .x = 128, .y = 184, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MIMIC, .spawnParam0 = 0x1 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sRealm26Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x3 },
    { .x = 176, .y = 304, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ALASTOR },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sRealm27Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x3 },
    { .x = 200, .y = 136, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE, .spawnParam0 = 0x900 },
    { .x = 80, .y = 144, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ERINYS },
    { .x = 160, .y = 336, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ERINYS },
    { .x = 40, .y = 392, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE, .spawnParam0 = 0x900 },
    { .x = 144, .y = 608, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SUCCUBUS },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sRealm28Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x3 },
    { .x = 144, .y = 176, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_IRON_GOLEM },
    { .x = 176, .y = 184, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_CONSUMABLE, .spawnParam0 = 0x6c, .spawnParam1 = ITEM_ID_HIGH_MIND_UP },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sRealm29Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x3 },
    { .x = 24, .y = 120, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_CONSUMABLE, .spawnParam0 = 0x77, .spawnParam1 = ITEM_ID_MANA_PRISM },
    { .x = 120, .y = 152, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_IRON_GOLEM },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sRealm31Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x3 },
    { .x = 48, .y = 256, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BEAM_SKELETON },
    { .x = 112, .y = 384, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_LUBICANT },
    { .x = 144, .y = 640, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_DEAD_CRUSADER },
    { .x = 56, .y = 808, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BEAM_SKELETON },
    { .x = 144, .y = 944, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_DEAD_CRUSADER },
    { .x = 184, .y = 1160, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BEAM_SKELETON },
    { .x = 112, .y = 1408, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_LUBICANT },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sChaoticRealmPortalDestinationRoom1Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x3 },
    { .x = 112, .y = 104, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CHAOTIC_REALM_PORTAL, .flags = 0x1, .spawnParam0 = 0x1 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sRealm33Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x3 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sRealm34Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x3 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sRealm35Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x3 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sRealm36Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x3 },
    { .x = 192, .y = 144, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0xa },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sRealm37Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x3 },
    { .x = 152, .y = 152, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x6 },
    { .x = 80, .y = 280, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x1 },
    { .x = 184, .y = 312, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x6 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sRealm38Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x3 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MEDUSA_HEAD, .flags = 0x1, .spawnParam0 = 0x3, .spawnParam1 = 0x3 },
    { .x = 128, .y = 128, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ERINYS },
    { .x = 192, .y = 256, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ERINYS },
    { .x = 96, .y = 288, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROTATING_PLATFORM, .flags = 0x1, .spawnParam0 = 0x4 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sRealm39Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x3 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sRealm40Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_EVENT_SCENE_CONTROLLER, .flags = 0x1, .spawnParam0 = 0x1e },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sChaosFightDeathRoomEntities[] = {
    { .x = 8, .y = 160, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BOSS_DOOR, .flags = 0x1, .spawnParam0 = 0x1 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_EVENT_SCENE_CONTROLLER, .flags = 0x1, .spawnParam0 = 0x1f },
    { .x = 233, .y = 160, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BOSS_DOOR, .flags = 0x1 },
    ROOM_ENTITY_LIST_END,
};
