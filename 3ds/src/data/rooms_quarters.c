/*
 * Inner Quarters (AREA_QUARTERS): the rooms of sQuartersRooms and their entity lists.
 * Room names: sQuartersNN = room NN of the Inner Quarters.
 *
 * Each room: BG layers, graphics and palette loads, transitions (looked up
 * by map cell, no terminator) and then the definition itself, in ROM order.
 * Generated from the ROM (0x08515a7c-0x08517214). Zero fields are left out.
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
extern struct RoomBgDimensions sRoomBgMap_08134B9C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08134EAC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081351BC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081353CC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081354DC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081355EC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081356FC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813580C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813591C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08135A2C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08135C3C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08135E4C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08135F5C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08135FEC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813607C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813610C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813619C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813622C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081362BC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813634C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081363DC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081366EC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081369FC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08136A8C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08136B1C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08136BAC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813733C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081373CC;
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
extern struct RoomBgDimensions sRoomBgMap_0813780C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813791C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08137B2C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08137D3C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08137F4C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813835C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813856C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813877C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813898C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08138A1C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08138AAC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08138B3C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08138CCC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08138E5C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08138F6C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813907C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813918C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813929C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081393AC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081394BC;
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
extern struct RoomBgDimensions sRoomBgMap_0815D32C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815D3BC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815D44C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815D4DC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815D56C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815D5FC;
#endif
extern struct RoomDefinition sChronomageDestinationRoom;
extern struct RoomDefinition sCorridor34;
extern struct RoomDefinition sDanceHall23;
extern struct RoomDefinition sQuarters00;
extern struct RoomDefinition sQuarters01;
extern struct RoomDefinition sQuarters02;
extern struct RoomDefinition sQuarters03;
extern struct RoomDefinition sQuarters05;
extern struct RoomDefinition sQuarters06;
extern struct RoomDefinition sQuarters07;
extern struct RoomDefinition sQuarters08;
extern struct RoomDefinition sQuarters09;
extern struct RoomDefinition sQuarters10;
extern struct RoomDefinition sQuarters11;
extern struct RoomDefinition sQuarters12;
extern struct RoomDefinition sQuarters13;
extern struct RoomDefinition sQuarters14;
extern struct RoomDefinition sQuarters15;
extern struct RoomDefinition sQuarters16;
extern struct RoomDefinition sQuarters17;
extern struct RoomDefinition sQuarters18;
extern struct RoomDefinition sQuarters19;
extern struct RoomDefinition sQuarters20;
extern struct RoomDefinition sQuarters21;
extern struct RoomDefinition sTopFloor10;
extern struct RoomEntityRecord sChronomageDestinationRoomEntities[];
extern struct RoomEntityRecord sCorridor01Entities[];
extern struct RoomEntityRecord sCorridor14Entities[];
extern struct RoomEntityRecord sQuarters00Entities[];
extern struct RoomEntityRecord sQuarters01Entities[];
extern struct RoomEntityRecord sQuarters02Entities[];
extern struct RoomEntityRecord sQuarters03Entities[];
extern struct RoomEntityRecord sQuarters05Entities[];
extern struct RoomEntityRecord sQuarters06Entities[];
extern struct RoomEntityRecord sQuarters07Entities[];
extern struct RoomEntityRecord sQuarters08Entities[];
extern struct RoomEntityRecord sQuarters09Entities[];
extern struct RoomEntityRecord sQuarters10Entities[];
extern struct RoomEntityRecord sQuarters11Entities[];
extern struct RoomEntityRecord sQuarters12Entities[];
extern struct RoomEntityRecord sQuarters13Entities[];
extern struct RoomEntityRecord sQuarters14Entities[];
extern struct RoomEntityRecord sQuarters15Entities[];
extern struct RoomEntityRecord sQuarters16Entities[];
extern struct RoomEntityRecord sQuarters17Entities[];
extern struct RoomEntityRecord sQuarters18Entities[];
extern struct RoomEntityRecord sQuarters19Entities[];
#ifndef AOS_PC
extern u32 sRoomGfx_08119870[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119878[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119880[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119888[];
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
extern u32 sRoomGfx_08119A00[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119A08[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119A10[];
#endif
#ifndef AOS_PC
extern u32 sRoomPalette_08119C10[];
#endif
#ifndef AOS_PC
extern u32 sRoomPalette_08119F58[];
#endif
#ifndef AOS_PC
extern u32 sRoomPalette_0811B590[];
#endif
#ifndef AOS_PC
extern u32 sWarpRoomPalette[];
#endif

/*
 * Room 0: map cell (12, 9), 2 x 1 screens. Enemies: Arc Demon. Items:
 * Dainslef, Ancient Book 2.
 */
struct RoomBgLayerDefinition sQuarters00Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_08134B9C },  /* BG1 */
    { .layer = 27, .scrollMode = 18, .control = 0x7ec0, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_081373CC },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sQuarters00Gfx[] = {
    { sRoomGfx_081199E8, 16, 0, 4 },
    { sRoomGfx_081199F0, 20, 0, 4 },
    { sRoomGfx_081199E0, 24, 0, 4 },
    { sRoomGfx_08119A10, 0, 0, 8 },
    { NULL },
};

struct RoomResourceLoad sQuarters00Palettes[] = {
    { sRoomPalette_0811B590, 0, 16, 4 },
    { sRoomPalette_0811B590, 6, 6, 1 },
    { NULL },
};

struct RoomTransitionPart sQuarters00Exits[] = {
    { .destination = &sQuarters01, .cellY = 1 },
};

struct RoomDefinition sQuarters00 = {
    .displayControl = 0x1f01,
    .definitionChainMarker = 0xffff,
    .bgLayers = sQuarters00Layers,
    .graphicsLoads = sQuarters00Gfx,
    .paletteLoads = sQuarters00Palettes,
    .entityRecords = sQuarters00Entities,
    .roomParts = sQuarters00Exits,
    .unk_1C = 0x1,
    .mapX = 12,
    .mapY = 9,
};

/*
 * Room 1: map cell (12, 10), 2 x 3 screens. Enemies: Lightning Doll,
 * Persephone, Imp.
 */
struct RoomBgLayerDefinition sQuarters01Layers[] = {
    { .layer = 6, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 768, .dimensions = &sRoomBgMap_08134EAC },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 768, .dimensions = &sRoomBgMap_081351BC },  /* BG2 */
    { .layer = 31, .scrollMode = 13, .control = 0x1f48, .pixelWidth = 300, .pixelHeight = 384, .dimensions = &sRoomBgMap_081353CC },  /* BG3 */
};

struct RoomResourceLoad sQuarters01Gfx[] = {
    { sRoomGfx_081199E8, 16, 0, 4 },
    { sRoomGfx_081199F0, 20, 0, 4 },
    { sRoomGfx_081199E0, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sQuarters01Palettes[] = {
    { sRoomPalette_0811B590, 1, 17, 5 },
    { sRoomPalette_0811B590, 6, 6, 3 },
    { NULL },
};

struct RoomTransitionPart sQuarters01Exits[] = {
    { .destination = &sQuarters00, .cellY = -1 },
    { .destination = &sQuarters02, .cellX = 2, .cellY = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sQuarters01 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sQuarters01Layers,
    .graphicsLoads = sQuarters01Gfx,
    .paletteLoads = sQuarters01Palettes,
    .entityRecords = sQuarters01Entities,
    .roomParts = sQuarters01Exits,
    .unk_1C = 0x2,
    .mapX = 12,
    .mapY = 10,
};

/* Room 2: map cell (14, 11), 2 x 1 screens. Enemies: Chronomage. */
struct RoomBgLayerDefinition sQuarters02Layers[] = {
    { .layer = 6, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_081354DC },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_081355EC },  /* BG2 */
    { .layer = 31, .scrollMode = 11, .control = 0x1f48, .pixelWidth = 300, .pixelHeight = 256, .dimensions = &sRoomBgMap_081356FC },  /* BG3 */
};

struct RoomResourceLoad sQuarters02Gfx[] = {
    { sRoomGfx_081199E8, 16, 0, 4 },
    { sRoomGfx_081199F0, 20, 0, 4 },
    { sRoomGfx_081199E0, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sQuarters02Palettes[] = {
    { sRoomPalette_0811B590, 1, 17, 5 },
    { sRoomPalette_0811B590, 6, 6, 3 },
    { NULL },
};

struct RoomTransitionPart sQuarters02Exits[] = {
    { .destination = &sQuarters01, .cellX = -1, .cameraX = 272, .cameraY = 256 },
    { .destination = &sChronomageDestinationRoom, .cellX = 2, .cameraY = 256 },
};

struct RoomDefinition sQuarters02 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sQuarters02Layers,
    .graphicsLoads = sQuarters02Gfx,
    .paletteLoads = sQuarters02Palettes,
    .entityRecords = sQuarters02Entities,
    .roomParts = sQuarters02Exits,
    .unk_1C = 0x2,
    .mapX = 14,
    .mapY = 11,
};

/*
 * Room 3: map cell (15, 13), 1 x 2 screens. Enemies: Durga, Persephone.
 * Items: High Mind Up.
 */
struct RoomBgLayerDefinition sQuarters03Layers[] = {
    { .layer = 6, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0813580C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0813591C },  /* BG2 */
    { .layer = 31, .scrollMode = 12, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 280, .dimensions = &sRoomBgMap_08135A2C },  /* BG3 */
};

struct RoomResourceLoad sQuarters03Gfx[] = {
    { sRoomGfx_081199E8, 16, 0, 4 },
    { sRoomGfx_081199F0, 20, 0, 4 },
    { sRoomGfx_081199E0, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sQuarters03Palettes[] = {
    { sRoomPalette_0811B590, 1, 17, 5 },
    { sRoomPalette_0811B590, 6, 6, 3 },
    { NULL },
};

struct RoomTransitionPart sQuarters03Exits[] = {
    { .destination = &sChronomageDestinationRoom, .cellX = 1, .cameraY = 768 },
    { .destination = &sDanceHall23, .cellX = -1, .cellY = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sQuarters03 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sQuarters03Layers,
    .graphicsLoads = sQuarters03Gfx,
    .paletteLoads = sQuarters03Palettes,
    .entityRecords = sQuarters03Entities,
    .roomParts = sQuarters03Exits,
    .unk_1C = 0x2,
    .mapX = 15,
    .mapY = 13,
};

/*
 * Room 4 (sChronomageDestinationRoom): map cell (16, 10), 1 x 4 screens.
 * Enemies: Durga, Nemesis.
 */
struct RoomBgLayerDefinition sChronomageDestinationRoomLayers[] = {
    { .layer = 6, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 1024, .dimensions = &sRoomBgMap_08135C3C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 1024, .dimensions = &sRoomBgMap_08135E4C },  /* BG2 */
    { .layer = 31, .scrollMode = 12, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 464, .dimensions = &sRoomBgMap_08135F5C },  /* BG3 */
};

struct RoomResourceLoad sChronomageDestinationRoomGfx[] = {
    { sRoomGfx_081199E8, 16, 0, 4 },
    { sRoomGfx_081199F0, 20, 0, 4 },
    { sRoomGfx_081199E0, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sChronomageDestinationRoomPalettes[] = {
    { sRoomPalette_0811B590, 1, 17, 5 },
    { sRoomPalette_0811B590, 6, 6, 3 },
    { NULL },
};

struct RoomTransitionPart sChronomageDestinationRoomExits[] = {
    { .destination = &sQuarters20, .cellX = -1, .unk_8 = 0xffd0 },
    { .destination = &sQuarters06, .cellX = 1, .unk_8 = 0xffd0 },
    { .destination = &sQuarters02, .cellX = -1, .cellY = 1, .unk_8 = 0xffd0, .cameraX = 272 },
    { .destination = &sQuarters07, .cellX = 1, .cellY = 1, .unk_8 = 0xffd0 },
    { .destination = &sQuarters03, .cellX = -1, .cellY = 3 },
    { .destination = &sQuarters05, .cellY = 4, .unk_8 = 0xffd0 },
};

struct RoomDefinition sChronomageDestinationRoom = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sChronomageDestinationRoomLayers,
    .graphicsLoads = sChronomageDestinationRoomGfx,
    .paletteLoads = sChronomageDestinationRoomPalettes,
    .entityRecords = sChronomageDestinationRoomEntities,
    .roomParts = sChronomageDestinationRoomExits,
    .unk_1C = 0x6,
    .mapX = 16,
    .mapY = 10,
};

/*
 * Room 5: map cell (16, 14), 1 x 1 screen. Enemies: Student Witch. Items:
 * High Potion.
 */
struct RoomBgLayerDefinition sQuarters05Layers[] = {
    { .layer = 6, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08135FEC },  /* BG1 */
    { .layer = 22, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813607C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813610C },  /* BG3 */
};

struct RoomResourceLoad sQuarters05Gfx[] = {
    { sRoomGfx_081199D0, 16, 0, 4 },
    { sRoomGfx_081199F8, 20, 0, 4 },
    { sRoomGfx_081199E0, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sQuarters05Palettes[] = {
    { sRoomPalette_0811B590, 0, 0, 10 },
    { sRoomPalette_0811B590, 4, 21, 1 },
    { sRoomPalette_0811B590, 5, 20, 1 },
    { NULL },
};

struct RoomTransitionPart sQuarters05Exits[] = {
    { .destination = &sChronomageDestinationRoom, .cellY = -1, .unk_8 = 0x30, .cameraY = 768 },
    { .destination = &sQuarters09, .cellX = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sQuarters05 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sQuarters05Layers,
    .graphicsLoads = sQuarters05Gfx,
    .paletteLoads = sQuarters05Palettes,
    .entityRecords = sQuarters05Entities,
    .roomParts = sQuarters05Exits,
    .unk_1C = 0x2,
    .mapX = 16,
    .mapY = 14,
};

/* Room 6: map cell (17, 10), 1 x 1 screen. */
struct RoomBgLayerDefinition sQuarters06Layers[] = {
    { .layer = 22, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813619C },  /* BG1 */
    { .layer = 27, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813622C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sQuarters06Gfx[] = {
    { sRoomGfx_081199D0, 16, 0, 4 },
    { sRoomGfx_081199D8, 20, 0, 4 },
    { sRoomGfx_081199E0, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sQuarters06Palettes[] = {
    { sRoomPalette_0811B590, 0, 0, 8 },
    { NULL },
};

struct RoomTransitionPart sQuarters06Exits[] = {
    { .destination = &sChronomageDestinationRoom, .cellX = -1 },
    { .destination = &sQuarters11, .cellX = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sQuarters06 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sQuarters06Layers,
    .graphicsLoads = sQuarters06Gfx,
    .paletteLoads = sQuarters06Palettes,
    .entityRecords = sQuarters06Entities,
    .roomParts = sQuarters06Exits,
    .unk_1C = 0x2,
    .mapX = 17,
    .mapY = 10,
};

/* Room 7: map cell (17, 11), 1 x 1 screen. Enemies: Persephone. */
struct RoomBgLayerDefinition sQuarters07Layers[] = {
    { .layer = 6, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_081362BC },  /* BG1 */
    { .layer = 22, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813634C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_081363DC },  /* BG3 */
};

struct RoomResourceLoad sQuarters07Gfx[] = {
    { sRoomGfx_081199D0, 16, 0, 4 },
    { sRoomGfx_081199F8, 20, 0, 4 },
    { sRoomGfx_081199E0, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sQuarters07Palettes[] = {
    { sRoomPalette_0811B590, 0, 0, 10 },
    { sRoomPalette_0811B590, 4, 21, 1 },
    { sRoomPalette_0811B590, 5, 20, 1 },
    { NULL },
};

struct RoomTransitionPart sQuarters07Exits[] = {
    { .destination = &sChronomageDestinationRoom, .cellX = -1, .cameraY = 256 },
};

struct RoomDefinition sQuarters07 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sQuarters07Layers,
    .graphicsLoads = sQuarters07Gfx,
    .paletteLoads = sQuarters07Palettes,
    .entityRecords = sQuarters07Entities,
    .roomParts = sQuarters07Exits,
    .unk_1C = 0x1,
    .mapX = 17,
    .mapY = 11,
};

/*
 * Room 8: map cell (17, 13), 6 x 1 screens. Enemies: Lilith, Persephone,
 * Valkyrie.
 */
struct RoomBgLayerDefinition sQuarters08Layers[] = {
    { .layer = 6, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 1536, .pixelHeight = 256, .dimensions = &sRoomBgMap_081366EC },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 1536, .pixelHeight = 256, .dimensions = &sRoomBgMap_081369FC },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 1536, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sQuarters08Gfx[] = {
    { sRoomGfx_081199D0, 16, 0, 4 },
    { sRoomGfx_081199D8, 20, 0, 4 },
    { sRoomGfx_081199E0, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sQuarters08Palettes[] = {
    { sRoomPalette_0811B590, 0, 0, 8 },
    { NULL },
};

struct RoomTransitionPart sQuarters08Exits[] = {
    { .destination = &sQuarters16, .cellX = 3, .cellY = 1, .entryXOffset = 65520, .unk_8 = 0xffd0 },
    { .destination = &sQuarters17, .cellX = 5, .cellY = -1, .entryXOffset = 65520, .unk_8 = 0x30, .cameraY = 512 },
    { .destination = &sQuarters19, .cellX = 6, .unk_8 = 0xffd0 },
    { .destination = &sQuarters18, .cellX = 5, .cellY = 1, .unk_8 = 0xffd0, .cameraX = 256 },
};

struct RoomDefinition sQuarters08 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sQuarters08Layers,
    .graphicsLoads = sQuarters08Gfx,
    .paletteLoads = sQuarters08Palettes,
    .entityRecords = sQuarters08Entities,
    .roomParts = sQuarters08Exits,
    .unk_1C = 0x4,
    .mapX = 17,
    .mapY = 13,
};

/*
 * Room 9: map cell (17, 14), 1 x 1 screen. Enemies: Witch. Items: Ninja
 * Suit.
 */
struct RoomBgLayerDefinition sQuarters09Layers[] = {
    { .layer = 6, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08136A8C },  /* BG1 */
    { .layer = 22, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08136B1C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08136BAC },  /* BG3 */
};

struct RoomResourceLoad sQuarters09Gfx[] = {
    { sRoomGfx_081199D0, 16, 0, 4 },
    { sRoomGfx_081199F8, 20, 0, 4 },
    { sRoomGfx_081199E0, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sQuarters09Palettes[] = {
    { sRoomPalette_0811B590, 0, 0, 10 },
    { sRoomPalette_0811B590, 4, 21, 1 },
    { sRoomPalette_0811B590, 5, 20, 1 },
    { NULL },
};

struct RoomTransitionPart sQuarters09Exits[] = {
    { .destination = &sQuarters05, .cellX = -1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sQuarters09 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sQuarters09Layers,
    .graphicsLoads = sQuarters09Gfx,
    .paletteLoads = sQuarters09Palettes,
    .entityRecords = sQuarters09Entities,
    .roomParts = sQuarters09Exits,
    .unk_1C = 0x1,
    .mapX = 17,
    .mapY = 14,
};

/*
 * Room 10: map cell (18, 5), 3 x 5 screens. Enemies: Disc Armor, Valkyrie,
 * Curly. Items: Hrunting, Yellow soul 1.
 */
struct RoomBgLayerDefinition sQuarters10Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 768, .pixelHeight = 1280, .dimensions = &sRoomBgMap_0813733C },  /* BG1 */
    { .layer = 27, .scrollMode = 18, .control = 0x7ec0, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_081373CC },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 768, .pixelHeight = 1280 },  /* BG3 */
};

struct RoomResourceLoad sQuarters10Gfx[] = {
    { sRoomGfx_08119A00, 16, 0, 4 },
    { sRoomGfx_08119A08, 20, 0, 4 },
    { sRoomGfx_08119A10, 0, 0, 8 },
    { NULL },
};

struct RoomResourceLoad sQuarters10Palettes[] = {
    { sRoomPalette_0811B590, 0, 32, 1 },
    { sRoomPalette_0811B590, 1, 33, 6 },
    { NULL },
};

struct RoomTransitionPart sQuarters10Exits[] = {
    { .destination = &sQuarters14, .cellX = 2, .cellY = 5 },
};

struct RoomDefinition sQuarters10 = {
    .displayControl = 0x1f01,
    .definitionChainMarker = 0xffff,
    .bgLayers = sQuarters10Layers,
    .graphicsLoads = sQuarters10Gfx,
    .paletteLoads = sQuarters10Palettes,
    .entityRecords = sQuarters10Entities,
    .roomParts = sQuarters10Exits,
    .unk_1C = 0x1,
    .mapX = 18,
    .mapY = 5,
};

/* Room 11: map cell (18, 10), 2 x 1 screens. Enemies: Headhunter. */
struct RoomBgLayerDefinition sQuarters11Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_081374DC },  /* BG1 */
    { .layer = 27, .scrollMode = 19, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_081375EC },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_081376FC },  /* BG3 */
};

struct RoomResourceLoad sQuarters11Gfx[] = {
    { sRoomGfx_081199D0, 16, 0, 4 },
    { sRoomGfx_081199D8, 20, 0, 4 },
    { sRoomGfx_081199E0, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sQuarters11Palettes[] = {
    { sRoomPalette_0811B590, 0, 0, 10 },
    { NULL },
};

struct RoomTransitionPart sQuarters11Exits[] = {
    { .destination = &sQuarters06, .cellX = -1, .unk_8 = 0xffd0 },
    { .destination = &sQuarters14, .cellX = 2 },
};

struct RoomDefinition sQuarters11 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sQuarters11Layers,
    .graphicsLoads = sQuarters11Gfx,
    .paletteLoads = sQuarters11Palettes,
    .entityRecords = sQuarters11Entities,
    .roomParts = sQuarters11Exits,
    .unk_1C = 0x2,
    .mapX = 18,
    .mapY = 10,
};

/*
 * Room 12: map cell (18, 11), 2 x 1 screens. Enemies: Kyoma Demon, Curly,
 * Valkyrie.
 */
struct RoomBgLayerDefinition sQuarters12Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813780C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813791C },  /* BG2 */
    { .layer = 31, .scrollMode = 11, .control = 0x1f48, .pixelWidth = 640, .pixelHeight = 256, .dimensions = &sRoomBgMap_08137B2C },  /* BG3 */
};

struct RoomResourceLoad sQuarters12Gfx[] = {
    { sRoomGfx_081199D0, 16, 0, 4 },
    { sRoomGfx_081199D8, 20, 0, 4 },
    { sRoomGfx_081199E0, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sQuarters12Palettes[] = {
    { sRoomPalette_0811B590, 0, 0, 10 },
    { NULL },
};

struct RoomTransitionPart sQuarters12Exits[] = {
    { .destination = &sQuarters14, .cellX = 2, .cameraY = 256 },
};

struct RoomDefinition sQuarters12 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sQuarters12Layers,
    .graphicsLoads = sQuarters12Gfx,
    .paletteLoads = sQuarters12Palettes,
    .entityRecords = sQuarters12Entities,
    .roomParts = sQuarters12Exits,
    .unk_1C = 0x1,
    .blendControl = 0x1a44,
    .mapX = 18,
    .mapY = 11,
};

/*
 * Room 13: map cell (18, 12), 4 x 1 screens. Enemies: Persephone, Kyoma
 * Demon, Valkyrie.
 */
struct RoomBgLayerDefinition sQuarters13Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 1024, .pixelHeight = 256, .dimensions = &sRoomBgMap_08137D3C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 1024, .pixelHeight = 256, .dimensions = &sRoomBgMap_08137F4C },  /* BG2 */
    { .layer = 31, .scrollMode = 11, .control = 0x1f48, .pixelWidth = 1280, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813835C },  /* BG3 */
};

struct RoomResourceLoad sQuarters13Gfx[] = {
    { sRoomGfx_081199D0, 16, 0, 4 },
    { sRoomGfx_081199D8, 20, 0, 4 },
    { sRoomGfx_081199E0, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sQuarters13Palettes[] = {
    { sRoomPalette_0811B590, 0, 0, 10 },
    { NULL },
};

struct RoomTransitionPart sQuarters13Exits[] = {
    { .destination = &sQuarters21, .cellX = -1, .unk_8 = 0xffd0 },
    { .destination = &sQuarters17, .cellX = 4, .cameraY = 512 },
};

struct RoomDefinition sQuarters13 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sQuarters13Layers,
    .graphicsLoads = sQuarters13Gfx,
    .paletteLoads = sQuarters13Palettes,
    .entityRecords = sQuarters13Entities,
    .roomParts = sQuarters13Exits,
    .unk_1C = 0x2,
    .blendControl = 0x1a44,
    .mapX = 18,
    .mapY = 12,
};

/* Room 14: map cell (20, 10), 2 x 2 screens. Enemies: Curly, Valkyrie. */
struct RoomBgLayerDefinition sQuarters14Layers[] = {
    { .layer = 7, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 512, .dimensions = &sRoomBgMap_0813877C },  /* BG1 */
    { .layer = 6, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 512, .dimensions = &sRoomBgMap_0813856C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 512, .dimensions = &sRoomBgMap_0813898C },  /* BG3 */
};

struct RoomResourceLoad sQuarters14Gfx[] = {
    { sRoomGfx_081199D0, 16, 0, 4 },
    { sRoomGfx_081199F8, 20, 0, 4 },
    { sRoomGfx_081199E0, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sQuarters14Palettes[] = {
    { sRoomPalette_0811B590, 0, 0, 3 },
    { sRoomPalette_0811B590, 6, 6, 4 },
    { NULL },
};

struct RoomTransitionPart sQuarters14Exits[] = {
    { .destination = &sQuarters10, .cellY = -1, .unk_8 = 0x30, .cameraX = 512, .cameraY = 1024 },
    { .destination = &sQuarters11, .cellX = -1, .unk_8 = 0xffd0, .cameraX = 272 },
    { .destination = &sQuarters17, .cellX = 2 },
    { .destination = &sQuarters12, .cellX = -1, .cellY = 1, .unk_8 = 0xffd0, .cameraX = 272 },
};

struct RoomDefinition sQuarters14 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sQuarters14Layers,
    .graphicsLoads = sQuarters14Gfx,
    .paletteLoads = sQuarters14Palettes,
    .entityRecords = sQuarters14Entities,
    .roomParts = sQuarters14Exits,
    .unk_1C = 0x4,
    .blendControl = 0x1a44,
    .mapX = 20,
    .mapY = 10,
};

/* Room 15: map cell (25, 13), 1 x 1 screen. Transition room. */
struct RoomBgLayerDefinition sQuarters15Layers[] = {
    { .layer = 6, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D4DC },  /* BG1 */
    { .layer = 22, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D56C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D5FC },  /* BG3 */
};

struct RoomResourceLoad sQuarters15Gfx[] = {
    { sRoomGfx_08119888, 16, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sQuarters15Palettes[] = {
    { sRoomPalette_08119F58, 0, 0, 4 },
    { NULL },
};

struct RoomTransitionPart sQuarters15Exits[] = {
    { .destination = &sQuarters19, .cellX = -1, .unk_8 = 0xffd0, .cameraX = 272 },
    { .destination = &sTopFloor10, .cellX = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sQuarters15 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sQuarters15Layers,
    .graphicsLoads = sQuarters15Gfx,
    .paletteLoads = sQuarters15Palettes,
    .entityRecords = sQuarters15Entities,
    .roomParts = sQuarters15Exits,
    .unk_1C = 0x2,
    .mapX = 25,
    .mapY = 13,
};

/*
 * Room 16: map cell (20, 14), 1 x 1 screen. Enemies: Persephone, Killer
 * Doll.
 */
struct RoomBgLayerDefinition sQuarters16Layers[] = {
    { .layer = 6, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08138A1C },  /* BG1 */
    { .layer = 22, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08138AAC },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08138B3C },  /* BG3 */
};

struct RoomResourceLoad sQuarters16Gfx[] = {
    { sRoomGfx_081199D0, 16, 0, 4 },
    { sRoomGfx_081199F8, 20, 0, 4 },
    { sRoomGfx_081199E0, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sQuarters16Palettes[] = {
    { sRoomPalette_0811B590, 0, 0, 10 },
    { sRoomPalette_0811B590, 4, 21, 1 },
    { sRoomPalette_0811B590, 5, 20, 1 },
    { NULL },
};

struct RoomTransitionPart sQuarters16Exits[] = {
    { .destination = &sQuarters08, .cellY = -1, .cameraX = 784 },
    { .destination = &sCorridor34, .cellX = -1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sQuarters16 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sQuarters16Layers,
    .graphicsLoads = sQuarters16Gfx,
    .paletteLoads = sQuarters16Palettes,
    .entityRecords = sQuarters16Entities,
    .roomParts = sQuarters16Exits,
    .unk_1C = 0x2,
    .mapX = 20,
    .mapY = 14,
};

/* Room 17: map cell (22, 10), 1 x 3 screens. Enemies: Curly, Imp, Nemesis. */
struct RoomBgLayerDefinition sQuarters17Layers[] = {
    { .layer = 6, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 768, .dimensions = &sRoomBgMap_08138CCC },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 768, .dimensions = &sRoomBgMap_08138E5C },  /* BG2 */
    { .layer = 31, .scrollMode = 12, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 384, .dimensions = &sRoomBgMap_08138F6C },  /* BG3 */
};

struct RoomResourceLoad sQuarters17Gfx[] = {
    { sRoomGfx_081199E8, 16, 0, 4 },
    { sRoomGfx_081199F0, 20, 0, 4 },
    { sRoomGfx_081199E0, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sQuarters17Palettes[] = {
    { sRoomPalette_0811B590, 1, 17, 5 },
    { sRoomPalette_0811B590, 6, 6, 3 },
    { NULL },
};

struct RoomTransitionPart sQuarters17Exits[] = {
    { .destination = &sQuarters14, .cellX = -1, .cameraX = 272 },
    { .destination = &sQuarters13, .cellX = -1, .cellY = 2, .unk_8 = 0xffd0, .cameraX = 784 },
    { .destination = &sQuarters08, .cellY = 3, .unk_8 = 0xffd0, .cameraX = 1296 },
};

struct RoomDefinition sQuarters17 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sQuarters17Layers,
    .graphicsLoads = sQuarters17Gfx,
    .paletteLoads = sQuarters17Palettes,
    .entityRecords = sQuarters17Entities,
    .roomParts = sQuarters17Exits,
    .unk_1C = 0x3,
    .mapX = 22,
    .mapY = 10,
};

/*
 * Room 18: map cell (21, 14), 2 x 1 screens. Enemies: Curly, Lilith,
 * Persephone. Items: Mind Up.
 */
struct RoomBgLayerDefinition sQuarters18Layers[] = {
    { .layer = 6, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813907C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813918C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sQuarters18Gfx[] = {
    { sRoomGfx_081199D0, 16, 0, 4 },
    { sRoomGfx_081199D8, 20, 0, 4 },
    { sRoomGfx_081199E0, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sQuarters18Palettes[] = {
    { sRoomPalette_0811B590, 0, 0, 8 },
    { NULL },
};

struct RoomTransitionPart sQuarters18Exits[] = {
    { .destination = &sQuarters08, .cellX = 1, .cellY = -1, .cameraX = 1280 },
};

struct RoomDefinition sQuarters18 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sQuarters18Layers,
    .graphicsLoads = sQuarters18Gfx,
    .paletteLoads = sQuarters18Palettes,
    .entityRecords = sQuarters18Entities,
    .roomParts = sQuarters18Exits,
    .unk_1C = 0x1,
    .mapX = 21,
    .mapY = 14,
};

/* Room 19: map cell (23, 13), 2 x 1 screens. Enemies: Witch, Student Witch. */
struct RoomBgLayerDefinition sQuarters19Layers[] = {
    { .layer = 6, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813929C },  /* BG1 */
    { .layer = 22, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_081393AC },  /* BG2 */
    { .layer = 31, .scrollMode = 11, .control = 0x1f48, .pixelWidth = 360, .pixelHeight = 256, .dimensions = &sRoomBgMap_081394BC },  /* BG3 */
};

struct RoomResourceLoad sQuarters19Gfx[] = {
    { sRoomGfx_081199D0, 16, 0, 4 },
    { sRoomGfx_081199F8, 20, 0, 4 },
    { sRoomGfx_081199E0, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sQuarters19Palettes[] = {
    { sRoomPalette_0811B590, 0, 0, 10 },
    { sRoomPalette_0811B590, 4, 21, 1 },
    { sRoomPalette_0811B590, 5, 20, 1 },
    { NULL },
};

struct RoomTransitionPart sQuarters19Exits[] = {
    { .destination = &sQuarters08, .cellX = -1, .unk_8 = 0xffd0, .cameraX = 1296 },
    { .destination = &sQuarters15, .cellX = 2, .unk_8 = 0xffd0 },
};

struct RoomDefinition sQuarters19 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sQuarters19Layers,
    .graphicsLoads = sQuarters19Gfx,
    .paletteLoads = sQuarters19Palettes,
    .entityRecords = sQuarters19Entities,
    .roomParts = sQuarters19Exits,
    .unk_1C = 0x2,
    .mapX = 23,
    .mapY = 13,
};

/* Room 20: map cell (15, 10), 1 x 1 screen. Save room. */
struct RoomBgLayerDefinition sQuarters20Layers[] = {
    { .layer = 22, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D17C },  /* BG1 */
    { .layer = 27, .scrollMode = 35, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D20C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D29C },  /* BG3 */
};

struct RoomResourceLoad sQuarters20Gfx[] = {
    { sRoomGfx_08119870, 16, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sQuarters20Palettes[] = {
    { sRoomPalette_08119C10, 0, 0, 6 },
    { NULL },
};

struct RoomTransitionPart sQuarters20Exits[] = {
    { .destination = &sChronomageDestinationRoom, .cellX = 1 },
};

struct RoomDefinition sQuarters20 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sQuarters20Layers,
    .graphicsLoads = sQuarters20Gfx,
    .paletteLoads = sQuarters20Palettes,
    .entityRecords = sCorridor14Entities,
    .roomParts = sQuarters20Exits,
    .unk_1C = 0x1,
    .mapX = 15,
    .mapY = 10,
};

/* Room 21: map cell (17, 12), 1 x 1 screen. Warp room. */
struct RoomBgLayerDefinition sQuarters21Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D32C },  /* BG1 */
    { .layer = 27, .scrollMode = 36, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D3BC },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D44C },  /* BG3 */
};

struct RoomResourceLoad sQuarters21Gfx[] = {
    { sRoomGfx_08119878, 16, 0, 4 },
    { sRoomGfx_08119880, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sQuarters21Palettes[] = {
    { sWarpRoomPalette, 0, 0, 10 },
    { NULL },
};

struct RoomTransitionPart sQuarters21Exits[] = {
    { .destination = &sQuarters13, .cellX = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sQuarters21 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sQuarters21Layers,
    .graphicsLoads = sQuarters21Gfx,
    .paletteLoads = sQuarters21Palettes,
    .entityRecords = sCorridor01Entities,
    .roomParts = sQuarters21Exits,
    .unk_1C = 0x1,
    .blendControl = 0x1a44,
    .mapX = 17,
    .mapY = 12,
};

struct RoomEntityRecord sQuarters00Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x36 },
    { .x = 240, .y = 160, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ARC_DEMON },
    { .x = 256, .y = 184, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_WEAPON, .spawnParam0 = 0x22, .spawnParam1 = ITEM_ID_DAINSLEF - ITEM_ID_FIRST_WEAPON },
    { .x = 358, .y = 159, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_CONSUMABLE, .spawnParam0 = 0x4f, .spawnParam1 = ITEM_ID_ANCIENT_BOOK_2 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sQuarters01Entities[] = {
    { .spawnIndex = 12, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x3f },
    { .spawnIndex = 13, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x40 },
    { .spawnIndex = 14, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x41 },
    { .x = 304, .y = 159, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_LIGHTNING_DOLL },
    { .x = 464, .y = 159, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_PERSEPHONE },
    { .x = 240, .y = 223, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_LIGHTNING_DOLL },
    { .x = 296, .y = 287, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_PERSEPHONE },
    { .x = 80, .y = 319, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x2, .spawnParam1 = 0x1 },
    { .x = 240, .y = 415, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_LIGHTNING_DOLL },
    { .x = 80, .y = 511, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x2, .spawnParam1 = 0x1 },
    { .x = 400, .y = 591, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_PERSEPHONE },
    { .x = 464, .y = 591, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_LIGHTNING_DOLL },
    { .x = 368, .y = 703, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_PERSEPHONE },
    { .x = 444, .y = 703, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_IMP },
    { .x = 464, .y = 703, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_LIGHTNING_DOLL },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sQuarters02Entities[] = {
    { .x = 256, .y = 176, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_CHRONOMAGE },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x3f },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x40 },
    { .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x41 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sQuarters03Entities[] = {
    { .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x3f },
    { .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x40 },
    { .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x41 },
    { .x = 64, .y = 88, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_CONSUMABLE, .spawnParam0 = 0x6a, .spawnParam1 = ITEM_ID_HIGH_MIND_UP },
    { .x = 160, .y = 191, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_DURGA },
    { .x = 120, .y = 223, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x2, .spawnParam1 = 0x1 },
    { .x = 48, .y = 287, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x2, .spawnParam1 = 0x1 },
    { .x = 103, .y = 327, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_DURGA },
    { .x = 8, .y = 416, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_OBJECT },
    { .x = 192, .y = 415, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x2, .spawnParam1 = 0x1 },
    { .x = 120, .y = 447, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_PERSEPHONE, .spawnParam0 = 0x1 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sChronomageDestinationRoomEntities[] = {
    { .spawnIndex = 12, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x3f },
    { .spawnIndex = 13, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x40 },
    { .spawnIndex = 14, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x41 },
    { .x = 40, .y = 159, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x2 },
    { .x = 120, .y = 223, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_DURGA },
    { .x = 112, .y = 335, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_DURGA },
    { .x = 48, .y = 543, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x2, .spawnParam1 = 0x1 },
    { .x = 184, .y = 543, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_NEMESIS },
    { .x = 112, .y = 591, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_DURGA },
    { .x = 48, .y = 671, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x2, .spawnParam1 = 0x1 },
    { .x = 160, .y = 703, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_DURGA },
    { .x = 48, .y = 799, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x2, .spawnParam1 = 0x1 },
    { .x = 112, .y = 847, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_DURGA },
    { .x = 184, .y = 799, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_NEMESIS },
    { .x = 112, .y = 976, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_BLOCK, .flags = 0x1, .spawnParam0 = 0xb, .spawnParam1 = 0x25 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sQuarters05Entities[] = {
    { .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x3c },
    { .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x3d },
    { .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x3e },
    { .x = 48, .y = 152, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_CONSUMABLE, .spawnParam0 = 0x66, .spawnParam1 = ITEM_ID_HIGH_POTION },
    { .x = 72, .y = 191, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_STUDENT_WITCH },
    { .x = 88, .y = 160, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x7, .spawnParam1 = 0x1 },
    { .x = 96, .y = 191, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_STUDENT_WITCH },
    { .x = 152, .y = 160, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x7 },
    { .x = 224, .y = 136, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_BLOCK, .flags = 0x1, .spawnParam0 = 0xc, .spawnParam1 = 0x26 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sQuarters06Entities[] = {
    { .x = 232, .y = 160, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BOSS_DOOR, .spawnParam1 = 0x4 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sQuarters07Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x3c },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x3d },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x3e },
    { .x = 160, .y = 191, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_PERSEPHONE },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sQuarters08Entities[] = {
    { .x = 64, .y = 191, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_LILITH },
    { .x = 104, .y = 191, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x2, .spawnParam1 = 0x1 },
    { .x = 148, .y = 191, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_PERSEPHONE },
    { .x = 256, .y = 111, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_VALKYRIE },
    { .x = 344, .y = 191, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_PERSEPHONE },
    { .x = 364, .y = 191, .spawnIndex = 12, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x2, .spawnParam1 = 0x1 },
    { .x = 512, .y = 127, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_VALKYRIE },
    { .x = 620, .y = 191, .spawnIndex = 13, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x2, .spawnParam1 = 0x1 },
    { .x = 662, .y = 191, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_LILITH },
    { .x = 752, .y = 191, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_PERSEPHONE },
    { .x = 852, .y = 191, .spawnIndex = 14, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x2, .spawnParam1 = 0x1 },
    { .x = 1088, .y = 96, .spawnIndex = 20, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x6, .spawnParam1 = 0x1 },
    { .x = 1048, .y = 127, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_PERSEPHONE },
    { .x = 1052, .y = 191, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_PERSEPHONE },
    { .x = 1132, .y = 191, .spawnIndex = 16, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x2, .spawnParam1 = 0x1 },
    { .x = 1216, .y = 96, .spawnIndex = 21, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x6 },
    { .x = 1280, .y = 111, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_PERSEPHONE },
    { .x = 1300, .y = 191, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_PERSEPHONE },
    { .x = 1344, .y = 80, .spawnIndex = 22, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x6 },
    { .x = 1324, .y = 191, .spawnIndex = 18, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x2, .spawnParam1 = 0x1 },
    { .x = 1472, .y = 191, .spawnIndex = 19, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x2, .spawnParam1 = 0x1 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sQuarters09Entities[] = {
    { .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x3c },
    { .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x3d },
    { .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x3e },
    { .x = 144, .y = 127, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_WITCH },
    { .x = 192, .y = 191, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_ARMOR, .spawnParam0 = 0x34, .spawnParam1 = ITEM_ID_NINJA_SUIT - ITEM_ID_FIRST_ARMOR },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sQuarters10Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x2c },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x2d },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x2e },
    { .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x2f },
    { .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x30 },
    { .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x31 },
    { .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x32 },
    { .x = 112, .y = 184, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_WEAPON, .spawnParam0 = 0x1a, .spawnParam1 = ITEM_ID_HRUNTING - ITEM_ID_FIRST_WEAPON },
    { .x = 656, .y = 184, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ROOM_ITEM_SOUL_BASE + SOUL_TYPE_YELLOW, .spawnParam0 = 0x6, .spawnParam1 = 1 },
    { .x = 304, .y = 267, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_DISC_ARMOR },
    { .x = 432, .y = 403, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_DISC_ARMOR },
    { .x = 304, .y = 504, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_VALKYRIE },
    { .x = 464, .y = 595, .spawnIndex = 12, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_CURLY },
    { .x = 464, .y = 715, .spawnIndex = 13, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_DISC_ARMOR },
    { .x = 304, .y = 875, .spawnIndex = 14, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_CURLY },
    { .x = 464, .y = 1034, .spawnIndex = 15, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_DISC_ARMOR },
    { .x = 368, .y = 1120, .spawnIndex = 16, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_VALKYRIE },
    { .x = 304, .y = 1135, .spawnIndex = 17, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_VALKYRIE },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sQuarters11Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x29 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x2a },
    { .x = 88, .y = 160, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ONE_WAY_BOSS_DOOR, .spawnParam0 = 0x1, .spawnParam1 = 0x4 },
    { .x = 240, .y = 127, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BOSS_SPAWNER, .flags = 0x1, .spawnParam0 = 0x2a, .spawnParam1 = 0x4 },
    { .x = 304, .y = 192, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_HEADHUNTER, .flags = 0x1, .spawnParam0 = 0x1 },
    { .x = 424, .y = 160, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ONE_WAY_BOSS_DOOR, .spawnParam0 = 0x1, .spawnParam1 = 0x4 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sQuarters12Entities[] = {
    { .x = 48, .y = 191, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x2 },
    { .x = 160, .y = 176, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_KYOMA_DEMON },
    { .x = 200, .y = 191, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_CURLY },
    { .x = 208, .y = 191, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x2 },
    { .x = 256, .y = 143, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_VALKYRIE },
    { .x = 256, .y = 176, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_KYOMA_DEMON, .spawnParam0 = 0x1 },
    { .x = 304, .y = 191, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_CURLY },
    { .x = 352, .y = 176, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_KYOMA_DEMON, .spawnParam0 = 0x1 },
    { .x = 400, .y = 191, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x2 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sQuarters13Entities[] = {
    { .x = 160, .y = 191, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x2 },
    { .x = 176, .y = 191, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_PERSEPHONE },
    { .x = 224, .y = 176, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_KYOMA_DEMON, .spawnParam0 = 0x1 },
    { .x = 320, .y = 127, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_VALKYRIE },
    { .x = 352, .y = 191, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x2 },
    { .x = 412, .y = 176, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_KYOMA_DEMON },
    { .x = 512, .y = 127, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_VALKYRIE },
    { .x = 544, .y = 191, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x2 },
    { .x = 608, .y = 176, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_KYOMA_DEMON, .spawnParam0 = 0x1 },
    { .x = 704, .y = 127, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_VALKYRIE },
    { .x = 736, .y = 191, .spawnIndex = 12, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x2 },
    { .x = 800, .y = 176, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_KYOMA_DEMON, .spawnParam0 = 0x1 },
    { .x = 848, .y = 191, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_PERSEPHONE },
    { .x = 928, .y = 191, .spawnIndex = 13, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x2 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sQuarters14Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x2b },
    { .x = 8, .y = 160, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BOSS_DOOR, .spawnParam1 = 0x4 },
    { .x = 64, .y = 255, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x2, .spawnParam1 = 0x1 },
    { .x = 112, .y = 127, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x2 },
    { .x = 128, .y = 447, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x2 },
    { .x = 144, .y = 127, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x2 },
    { .x = 256, .y = 175, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_CURLY },
    { .x = 256, .y = 255, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_CURLY },
    { .x = 256, .y = 400, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_VALKYRIE },
    { .x = 304, .y = 224, .spawnIndex = 12, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x7 },
    { .x = 336, .y = 384, .spawnIndex = 13, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x7 },
    { .x = 336, .y = 415, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_CURLY },
    { .x = 376, .y = 127, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x2, .spawnParam1 = 0x1 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sQuarters15Entities[] = {
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sQuarters16Entities[] = {
    { .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x3c },
    { .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x3d },
    { .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x3e },
    { .x = 8, .y = 160, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT },
    { .x = 120, .y = 191, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x2 },
    { .x = 184, .y = 191, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_PERSEPHONE },
    { .x = 192, .y = 111, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_KILLER_DOLL },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sQuarters17Entities[] = {
    { .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x3f },
    { .spawnIndex = 12, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x40 },
    { .spawnIndex = 13, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x41 },
    { .x = 192, .y = 159, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x2 },
    { .x = 120, .y = 223, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_CURLY },
    { .x = 48, .y = 287, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x2 },
    { .x = 152, .y = 367, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_CURLY },
    { .x = 40, .y = 415, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_IMP },
    { .x = 192, .y = 415, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x2 },
    { .x = 68, .y = 431, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_NEMESIS },
    { .x = 120, .y = 479, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_CURLY },
    { .x = 48, .y = 543, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x2 },
    { .x = 152, .y = 623, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_CURLY },
    { .x = 192, .y = 671, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x2 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sQuarters18Entities[] = {
    { .x = 48, .y = 84, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x6, .spawnParam1 = 0x1 },
    { .x = 80, .y = 191, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_CURLY },
    { .x = 152, .y = 127, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_CURLY },
    { .x = 192, .y = 84, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x6 },
    { .x = 256, .y = 127, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_LILITH },
    { .x = 256, .y = 191, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_PERSEPHONE },
    { .x = 288, .y = 191, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x2, .spawnParam1 = 0x1 },
    { .x = 320, .y = 84, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x6 },
    { .x = 384, .y = 191, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_LILITH },
    { .x = 384, .y = 184, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_CONSUMABLE, .spawnParam0 = 0x61, .spawnParam1 = ITEM_ID_MIND_UP },
    { .x = 432, .y = 191, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x2, .spawnParam1 = 0x1 },
    { .x = 448, .y = 84, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x6 },
    { .x = 464, .y = 191, .spawnIndex = 12, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x2, .spawnParam1 = 0x3 },
    { .x = 471, .y = 111, .spawnIndex = 13, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_PERSEPHONE },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sQuarters19Entities[] = {
    { .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x3c },
    { .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x3d },
    { .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x3e },
    { .x = 184, .y = 127, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_WITCH },
    { .x = 192, .y = 144, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x7 },
    { .x = 256, .y = 191, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x2 },
    { .x = 280, .y = 191, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_STUDENT_WITCH },
    { .x = 320, .y = 144, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x7 },
    { .x = 328, .y = 111, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_WITCH },
    { .x = 504, .y = 160, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_OBJECT },
    ROOM_ENTITY_LIST_END,
};
