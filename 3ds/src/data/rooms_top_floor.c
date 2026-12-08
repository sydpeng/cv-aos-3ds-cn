/*
 * Top Floor (AREA_TOP_FLOOR): the rooms of sTopFloorRooms and their entity lists.
 * Room names: sTopFloorNN = room NN of the Top Floor.
 *
 * Each room: BG layers, graphics and palette loads, transitions (looked up
 * by map cell, no terminator) and then the definition itself, in ROM order.
 * Generated from the ROM (0x0851fa84-0x08521404). Zero fields are left out.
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
extern struct RoomBgDimensions sDebugBgDispTestBgMap;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08154B0C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08154B9C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08154C2C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815503C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815544C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815555C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081555EC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815567C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815570C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815591C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08155B2C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08155D3C;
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
extern struct RoomBgDimensions sRoomBgMap_08155FFC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815610C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815619C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815622C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815633C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815644C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815655C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815666C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815677C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815680C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815691C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08156A2C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08156ABC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08156BCC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08156CDC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08156DEC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08156E7C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08156F8C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815709C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815712C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815733C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815754C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081575DC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081576EC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081577FC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08157A0C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08157C1C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08157E2C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08157EBC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08157F4C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08157FDC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815806C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081580FC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815818C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815831C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081584AC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081585BC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815874C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081588DC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08158A6C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08158AFC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08158B8C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08158C1C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08158CAC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08158D3C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08158DCC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081595DC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08159DEC;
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
extern struct RoomDefinition sClockTower00;
extern struct RoomDefinition sCorridor29;
extern struct RoomDefinition sQuarters15;
extern struct RoomDefinition sTopFloor00;
extern struct RoomDefinition sTopFloor01;
extern struct RoomDefinition sTopFloor02;
extern struct RoomDefinition sTopFloor03;
extern struct RoomDefinition sTopFloor04;
extern struct RoomDefinition sTopFloor05;
extern struct RoomDefinition sTopFloor06;
extern struct RoomDefinition sTopFloor07;
extern struct RoomDefinition sTopFloor08;
extern struct RoomDefinition sTopFloor09;
extern struct RoomDefinition sTopFloor10;
extern struct RoomDefinition sTopFloor11;
extern struct RoomDefinition sTopFloor12;
extern struct RoomDefinition sTopFloor13;
extern struct RoomDefinition sTopFloor14;
extern struct RoomDefinition sTopFloor15;
extern struct RoomDefinition sTopFloor16;
extern struct RoomDefinition sTopFloor17;
extern struct RoomDefinition sTopFloor18;
extern struct RoomDefinition sTopFloor19;
extern struct RoomDefinition sTopFloor20;
extern struct RoomDefinition sTopFloor21;
extern struct RoomDefinition sTopFloor22;
extern struct RoomDefinition sTopFloor23;
extern struct RoomDefinition sTopFloor24;
extern struct RoomDefinition sTopFloor25;
extern struct RoomEntityRecord sCorridor01Entities[];
extern struct RoomEntityRecord sCorridor14Entities[];
extern struct RoomEntityRecord sTopFloor00Entities[];
extern struct RoomEntityRecord sTopFloor01Entities[];
extern struct RoomEntityRecord sTopFloor02Entities[];
extern struct RoomEntityRecord sTopFloor03Entities[];
extern struct RoomEntityRecord sTopFloor04Entities[];
extern struct RoomEntityRecord sTopFloor05Entities[];
extern struct RoomEntityRecord sTopFloor06Entities[];
extern struct RoomEntityRecord sTopFloor07Entities[];
extern struct RoomEntityRecord sTopFloor08Entities[];
extern struct RoomEntityRecord sTopFloor09Entities[];
extern struct RoomEntityRecord sTopFloor10Entities[];
extern struct RoomEntityRecord sTopFloor11Entities[];
extern struct RoomEntityRecord sTopFloor12Entities[];
extern struct RoomEntityRecord sTopFloor13Entities[];
extern struct RoomEntityRecord sTopFloor14Entities[];
extern struct RoomEntityRecord sTopFloor15Entities[];
extern struct RoomEntityRecord sTopFloor16Entities[];
extern struct RoomEntityRecord sTopFloor17Entities[];
extern struct RoomEntityRecord sTopFloor18Entities[];
extern struct RoomEntityRecord sTopFloor19Entities[];
extern struct RoomEntityRecord sTopFloor20Entities[];
extern struct RoomEntityRecord sTopFloor21Entities[];
extern struct RoomEntityRecord sTopFloor23Entities[];
extern struct RoomEntityRecord sTopFloor24Entities[];
#ifndef AOS_PC
extern u32 sDebugBgDispTestBgPalette[];
#endif
#ifndef AOS_PC
extern u32 sDebugBgDispTestGfx2[];
#endif
#ifndef AOS_PC
extern u32 sDebugBgDispTestGfx3[];
#endif
#ifndef AOS_PC
extern u32 sDebugBgDispTestGfx[];
#endif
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
extern u32 sRoomGfx_08119B88[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119B90[];
#endif
#ifndef AOS_PC
extern u32 sRoomPalette_08119C10[];
#endif
#ifndef AOS_PC
extern u32 sRoomPalette_08119F58[];
#endif
#ifndef AOS_PC
extern u32 sWarpRoomPalette[];
#endif

/*
 * Room 0: map cell (24, 3), 1 x 1 screen. Items: Draculas Tunic, Blue soul
 * 3.
 */
struct RoomBgLayerDefinition sTopFloor00Layers[] = {
    { .layer = 27, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08154B9C },  /* BG1 */
    { .layer = 22, .scrollMode = 28, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08154B0C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08154C2C },  /* BG3 */
};

struct RoomResourceLoad sTopFloor00Gfx[] = {
    { sRoomGfx_08119B60, 16, 0, 4 },
    { sRoomGfx_08119B68, 20, 0, 4 },
    { sRoomGfx_08119B70, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sTopFloor00Palettes[] = {
    { sDebugBgDispTestBgPalette, 0, 0, 10 },
    { sDebugBgDispTestBgPalette, 2, 10, 1 },
    { NULL },
};

struct RoomTransitionPart sTopFloor00Exits[] = {
    { .destination = &sTopFloor04, .cellX = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sTopFloor00 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sTopFloor00Layers,
    .graphicsLoads = sTopFloor00Gfx,
    .paletteLoads = sTopFloor00Palettes,
    .entityRecords = sTopFloor00Entities,
    .roomParts = sTopFloor00Exits,
    .unk_1C = 0x1,
    .mapX = 24,
    .mapY = 3,
};

/*
 * Room 1: map cell (24, 3), 4 x 2 screens. Enemies: Gargoyle. Items: Mana
 * Prism, Tear Of Blood (hard mode).
 */
struct RoomBgLayerDefinition sTopFloor01Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 1024, .pixelHeight = 512, .dimensions = &sRoomBgMap_0815503C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 1024, .pixelHeight = 512, .dimensions = &sRoomBgMap_0815544C },  /* BG2 */
    { .layer = 31, .scrollMode = 13, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815555C },  /* BG3 */
};

struct RoomResourceLoad sTopFloor01Gfx[] = {
    { sDebugBgDispTestGfx, 16, 0, 4 },
    { sDebugBgDispTestGfx2, 20, 0, 4 },
    { sDebugBgDispTestGfx3, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sTopFloor01Palettes[] = {
    { sDebugBgDispTestBgPalette, 0, 16, 10 },
    { NULL },
};

struct RoomTransitionPart sTopFloor01Exits[] = {
    { .destination = &sTopFloor04, .cellX = 1, .entryXOffset = 224, .unk_8 = 0xffd0 },
    { .destination = &sTopFloor23, .cellX = 2, .cellY = 2, .cameraX = 512 },
    { .destination = &sTopFloor11, .cellX = 4, .cellY = 1 },
};

struct RoomDefinition sTopFloor01 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sTopFloor01Layers,
    .graphicsLoads = sTopFloor01Gfx,
    .paletteLoads = sTopFloor01Palettes,
    .entityRecords = sTopFloor01Entities,
    .roomParts = sTopFloor01Exits,
    .unk_1C = 0x3,
    .mapX = 24,
    .mapY = 3,
};

/* Room 2: map cell (24, 9), 1 x 1 screen. Items: Gungner. */
struct RoomBgLayerDefinition sTopFloor02Layers[] = {
    { .layer = 22, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_081555EC },  /* BG1 */
    { .layer = 27, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815567C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815570C },  /* BG3 */
};

struct RoomResourceLoad sTopFloor02Gfx[] = {
    { sRoomGfx_08119B78, 16, 0, 4 },
    { sRoomGfx_08119B80, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sTopFloor02Palettes[] = {
    { sDebugBgDispTestBgPalette, 0, 32, 1 },
    { sDebugBgDispTestBgPalette, 1, 38, 1 },
    { sDebugBgDispTestBgPalette, 3, 39, 1 },
    { NULL },
};

struct RoomTransitionPart sTopFloor02Exits[] = {
    { .destination = &sTopFloor03, .cellY = 1, .cameraX = 16 },
};

struct RoomDefinition sTopFloor02 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sTopFloor02Layers,
    .graphicsLoads = sTopFloor02Gfx,
    .paletteLoads = sTopFloor02Palettes,
    .entityRecords = sTopFloor02Entities,
    .roomParts = sTopFloor02Exits,
    .unk_1C = 0x1,
    .mapX = 24,
    .mapY = 9,
};

/*
 * Room 3: map cell (24, 10), 2 x 2 screens. Enemies: Erinys, Final Guard,
 * Gargoyle.
 */
struct RoomBgLayerDefinition sTopFloor03Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 512, .dimensions = &sRoomBgMap_0815591C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 512, .dimensions = &sRoomBgMap_08155B2C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 512, .dimensions = &sRoomBgMap_08155D3C },  /* BG3 */
};

struct RoomResourceLoad sTopFloor03Gfx[] = {
    { sRoomGfx_08119B78, 16, 0, 4 },
    { sRoomGfx_08119B80, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sTopFloor03Palettes[] = {
    { sDebugBgDispTestBgPalette, 0, 32, 1 },
    { sDebugBgDispTestBgPalette, 1, 38, 1 },
    { sDebugBgDispTestBgPalette, 3, 39, 1 },
    { NULL },
};

struct RoomTransitionPart sTopFloor03Exits[] = {
    { .destination = &sTopFloor02, .cellY = -1, .entryXOffset = 65520 },
    { .destination = &sTopFloor07, .cellX = 2, .unk_8 = 0xffd0 },
    { .destination = &sTopFloor08, .cellX = 2, .cellY = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sTopFloor03 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sTopFloor03Layers,
    .graphicsLoads = sTopFloor03Gfx,
    .paletteLoads = sTopFloor03Palettes,
    .entityRecords = sTopFloor03Entities,
    .roomParts = sTopFloor03Exits,
    .unk_1C = 0x3,
    .mapX = 24,
    .mapY = 10,
};

/* Room 4: map cell (25, 3), 1 x 1 screen. Enemies: Graham. */
struct RoomBgLayerDefinition sTopFloor04Layers[] = {
    { .layer = 27, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08155E5C },  /* BG1 */
    { .layer = 22, .scrollMode = 29, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08155DCC },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08155EEC },  /* BG3 */
};

struct RoomResourceLoad sTopFloor04Gfx[] = {
    { sRoomGfx_08119B60, 16, 0, 4 },
    { sRoomGfx_08119B68, 20, 0, 4 },
    { sRoomGfx_08119B70, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sTopFloor04Palettes[] = {
    { sDebugBgDispTestBgPalette, 0, 0, 10 },
    { NULL },
};

struct RoomTransitionPart sTopFloor04Exits[] = {
    { .destination = &sTopFloor00, .cellX = -1, .unk_8 = 0xffd0 },
    { .destination = &sTopFloor01, .cellX = 1, .cameraX = 512 },
};

struct RoomDefinition sTopFloor04 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sTopFloor04Layers,
    .graphicsLoads = sTopFloor04Gfx,
    .paletteLoads = sTopFloor04Palettes,
    .entityRecords = sTopFloor04Entities,
    .roomParts = sTopFloor04Exits,
    .unk_1C = 0x2,
    .mapX = 25,
    .mapY = 3,
};

/* Room 5: map cell (25, 9), 2 x 1 screens. Enemies: Iron Golem. */
struct RoomBgLayerDefinition sTopFloor05Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_08155FFC },  /* BG1 */
    { .layer = 27, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 256 },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815610C },  /* BG3 */
};

struct RoomResourceLoad sTopFloor05Gfx[] = {
    { sRoomGfx_08119B60, 16, 0, 4 },
    { sRoomGfx_08119B68, 20, 0, 4 },
    { sRoomGfx_08119B70, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sTopFloor05Palettes[] = {
    { sDebugBgDispTestBgPalette, 0, 16, 1 },
    { sDebugBgDispTestBgPalette, 7, 12, 1 },
    { sDebugBgDispTestBgPalette, 8, 8, 1 },
    { sDebugBgDispTestBgPalette, 9, 11, 1 },
    { NULL },
};

struct RoomTransitionPart sTopFloor05Exits[] = {
    { .destination = &sTopFloor23, .cellY = -1, .unk_8 = 0x30, .cameraX = 256, .cameraY = 768 },
    { .destination = &sTopFloor06, .cellX = 2, .unk_8 = 0xffd0 },
};

struct RoomDefinition sTopFloor05 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sTopFloor05Layers,
    .graphicsLoads = sTopFloor05Gfx,
    .paletteLoads = sTopFloor05Palettes,
    .entityRecords = sTopFloor05Entities,
    .roomParts = sTopFloor05Exits,
    .unk_1C = 0x2,
    .mapX = 25,
    .mapY = 9,
};

/* Room 6: map cell (27, 9), 1 x 1 screen. Items: Ability soul 5. */
struct RoomBgLayerDefinition sTopFloor06Layers[] = {
    { .layer = 22, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815619C },  /* BG1 */
    { .layer = 27, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256 },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815622C },  /* BG3 */
};

struct RoomResourceLoad sTopFloor06Gfx[] = {
    { sRoomGfx_08119B60, 16, 0, 4 },
    { sRoomGfx_08119B68, 20, 0, 4 },
    { sRoomGfx_08119B70, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sTopFloor06Palettes[] = {
    { sDebugBgDispTestBgPalette, 0, 16, 1 },
    { sDebugBgDispTestBgPalette, 7, 12, 1 },
    { sDebugBgDispTestBgPalette, 8, 8, 1 },
    { sDebugBgDispTestBgPalette, 9, 11, 1 },
    { NULL },
};

struct RoomTransitionPart sTopFloor06Exits[] = {
    { .destination = &sTopFloor05, .cellX = -1, .unk_8 = 0xffd0, .cameraX = 272 },
};

struct RoomDefinition sTopFloor06 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sTopFloor06Layers,
    .graphicsLoads = sTopFloor06Gfx,
    .paletteLoads = sTopFloor06Palettes,
    .entityRecords = sTopFloor06Entities,
    .roomParts = sTopFloor06Exits,
    .unk_1C = 0x1,
    .mapX = 27,
    .mapY = 9,
};

/* Room 7: map cell (26, 10), 2 x 1 screens. Enemies: Lubicant, Stolas. */
struct RoomBgLayerDefinition sTopFloor07Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815633C },  /* BG1 */
    { .layer = 27, .scrollMode = 30, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815680C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815644C },  /* BG3 */
};

struct RoomResourceLoad sTopFloor07Gfx[] = {
    { sRoomGfx_08119B78, 16, 0, 4 },
    { sRoomGfx_08119B80, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sTopFloor07Palettes[] = {
    { sDebugBgDispTestBgPalette, 0, 32, 2 },
    { sDebugBgDispTestBgPalette, 3, 35, 1 },
    { sDebugBgDispTestBgPalette, 5, 37, 1 },
    { NULL },
};

struct RoomTransitionPart sTopFloor07Exits[] = {
    { .destination = &sTopFloor03, .cellX = -1, .cameraX = 272 },
    { .destination = &sTopFloor14, .cellX = 2, .unk_8 = 0xffd0 },
};

struct RoomDefinition sTopFloor07 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sTopFloor07Layers,
    .graphicsLoads = sTopFloor07Gfx,
    .paletteLoads = sTopFloor07Palettes,
    .entityRecords = sTopFloor07Entities,
    .roomParts = sTopFloor07Exits,
    .unk_1C = 0x2,
    .blendControl = 0x1a44,
    .mapX = 26,
    .mapY = 10,
};

/*
 * Room 8: map cell (26, 11), 2 x 1 screens. Enemies: Final Guard. Items:
 * Satans Ring.
 */
struct RoomBgLayerDefinition sTopFloor08Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815655C },  /* BG1 */
    { .layer = 27, .scrollMode = 30, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815680C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815666C },  /* BG3 */
};

struct RoomResourceLoad sTopFloor08Gfx[] = {
    { sRoomGfx_08119B78, 16, 0, 4 },
    { sRoomGfx_08119B80, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sTopFloor08Palettes[] = {
    { sDebugBgDispTestBgPalette, 0, 32, 2 },
    { sDebugBgDispTestBgPalette, 3, 35, 1 },
    { sDebugBgDispTestBgPalette, 5, 37, 1 },
    { NULL },
};

struct RoomTransitionPart sTopFloor08Exits[] = {
    { .destination = &sTopFloor03, .cellX = -1, .cameraX = 272, .cameraY = 256 },
    { .destination = &sTopFloor09, .cellY = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sTopFloor08 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sTopFloor08Layers,
    .graphicsLoads = sTopFloor08Gfx,
    .paletteLoads = sTopFloor08Palettes,
    .entityRecords = sTopFloor08Entities,
    .roomParts = sTopFloor08Exits,
    .unk_1C = 0x2,
    .blendControl = 0x1a44,
    .mapX = 26,
    .mapY = 11,
};

/*
 * Room 9: map cell (26, 12), 2 x 1 screens. Enemies: Erinys, Succubus,
 * Gargoyle.
 */
struct RoomBgLayerDefinition sTopFloor09Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815677C },  /* BG1 */
    { .layer = 27, .scrollMode = 30, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815680C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815691C },  /* BG3 */
};

struct RoomResourceLoad sTopFloor09Gfx[] = {
    { sRoomGfx_08119B78, 16, 0, 4 },
    { sRoomGfx_08119B80, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sTopFloor09Palettes[] = {
    { sDebugBgDispTestBgPalette, 0, 32, 2 },
    { sDebugBgDispTestBgPalette, 3, 35, 1 },
    { sDebugBgDispTestBgPalette, 5, 37, 1 },
    { NULL },
};

struct RoomTransitionPart sTopFloor09Exits[] = {
    { .destination = &sTopFloor08, .cellY = -1 },
    { .destination = &sTopFloor15, .cellX = 2, .cameraY = 256 },
    { .destination = &sTopFloor10, .cellX = 1, .cellY = 1, .unk_8 = 0xffd0, .cameraX = 256 },
};

struct RoomDefinition sTopFloor09 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sTopFloor09Layers,
    .graphicsLoads = sTopFloor09Gfx,
    .paletteLoads = sTopFloor09Palettes,
    .entityRecords = sTopFloor09Entities,
    .roomParts = sTopFloor09Exits,
    .unk_1C = 0x3,
    .blendControl = 0x1a44,
    .mapX = 26,
    .mapY = 12,
};

/* Room 10: map cell (26, 13), 2 x 1 screens. */
struct RoomBgLayerDefinition sTopFloor10Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_08156A2C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_08156ABC },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_08156BCC },  /* BG3 */
};

struct RoomResourceLoad sTopFloor10Gfx[] = {
    { sRoomGfx_08119B78, 16, 0, 4 },
    { sRoomGfx_08119B80, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sTopFloor10Palettes[] = {
    { sDebugBgDispTestBgPalette, 0, 32, 1 },
    { sDebugBgDispTestBgPalette, 1, 38, 1 },
    { sDebugBgDispTestBgPalette, 3, 39, 1 },
    { NULL },
};

struct RoomTransitionPart sTopFloor10Exits[] = {
    { .destination = &sQuarters15, .cellX = -1, .unk_8 = 0xffd0 },
    { .destination = &sTopFloor09, .cellX = 1, .cellY = -1, .cameraX = 256 },
    { .destination = &sCorridor29, .cellX = 2, .unk_8 = 0xffd0 },
};

struct RoomDefinition sTopFloor10 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sTopFloor10Layers,
    .graphicsLoads = sTopFloor10Gfx,
    .paletteLoads = sTopFloor10Palettes,
    .entityRecords = sTopFloor10Entities,
    .roomParts = sTopFloor10Exits,
    .unk_1C = 0x3,
    .mapX = 26,
    .mapY = 13,
};

/* Room 11: map cell (28, 4), 1 x 2 screens. */
struct RoomBgLayerDefinition sTopFloor11Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_08156CDC },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_08156DEC },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08156E7C },  /* BG3 */
};

struct RoomResourceLoad sTopFloor11Gfx[] = {
    { sRoomGfx_08119B60, 16, 0, 4 },
    { sRoomGfx_08119B68, 20, 0, 4 },
    { sRoomGfx_08119B70, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sTopFloor11Palettes[] = {
    { sDebugBgDispTestBgPalette, 0, 16, 1 },
    { sDebugBgDispTestBgPalette, 7, 12, 1 },
    { sDebugBgDispTestBgPalette, 8, 8, 1 },
    { sDebugBgDispTestBgPalette, 9, 11, 1 },
    { NULL },
};

struct RoomTransitionPart sTopFloor11Exits[] = {
    { .destination = &sTopFloor01, .cellX = -1, .cameraX = 784, .cameraY = 256 },
    { .destination = &sTopFloor16, .cellX = 1, .unk_8 = 0xffd0 },
    { .destination = &sTopFloor23, .cellX = -1, .cellY = 1, .cameraX = 784 },
    { .destination = &sTopFloor17, .cellX = 1, .cellY = 1, .unk_8 = 0xffd0 },
    { .destination = &sTopFloor12, .cellY = 2 },
};

struct RoomDefinition sTopFloor11 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sTopFloor11Layers,
    .graphicsLoads = sTopFloor11Gfx,
    .paletteLoads = sTopFloor11Palettes,
    .entityRecords = sTopFloor11Entities,
    .roomParts = sTopFloor11Exits,
    .unk_1C = 0x5,
    .mapX = 28,
    .mapY = 4,
};

/* Room 12: map cell (28, 6), 1 x 2 screens. */
struct RoomBgLayerDefinition sTopFloor12Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_08156F8C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0815709C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815712C },  /* BG3 */
};

struct RoomResourceLoad sTopFloor12Gfx[] = {
    { sRoomGfx_08119B60, 16, 0, 4 },
    { sRoomGfx_08119B68, 20, 0, 4 },
    { sRoomGfx_08119B70, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sTopFloor12Palettes[] = {
    { sDebugBgDispTestBgPalette, 0, 16, 1 },
    { sDebugBgDispTestBgPalette, 7, 12, 1 },
    { sDebugBgDispTestBgPalette, 8, 8, 1 },
    { sDebugBgDispTestBgPalette, 9, 11, 1 },
    { NULL },
};

struct RoomTransitionPart sTopFloor12Exits[] = {
    { .destination = &sTopFloor11, .cellY = -1, .unk_8 = 0x30, .cameraY = 256 },
    { .destination = &sTopFloor22, .cellX = 1, .unk_8 = 0xffd0 },
    { .destination = &sTopFloor23, .cellX = -1, .cellY = 1, .cameraX = 784, .cameraY = 512 },
    { .destination = &sTopFloor18, .cellX = 1, .cellY = 1, .unk_8 = 0xffd0 },
    { .destination = &sTopFloor13, .cellY = 2, .cameraX = 16 },
};

struct RoomDefinition sTopFloor12 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sTopFloor12Layers,
    .graphicsLoads = sTopFloor12Gfx,
    .paletteLoads = sTopFloor12Palettes,
    .entityRecords = sTopFloor12Entities,
    .roomParts = sTopFloor12Exits,
    .unk_1C = 0x5,
    .mapX = 28,
    .mapY = 6,
};

/*
 * Room 13: map cell (28, 8), 2 x 2 screens. Enemies: Bael, Succubus,
 * Gargoyle.
 */
struct RoomBgLayerDefinition sTopFloor13Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 512, .dimensions = &sRoomBgMap_0815733C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 512, .dimensions = &sRoomBgMap_0815754C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_081575DC },  /* BG3 */
};

struct RoomResourceLoad sTopFloor13Gfx[] = {
    { sRoomGfx_08119B60, 16, 0, 4 },
    { sRoomGfx_08119B68, 20, 0, 4 },
    { sRoomGfx_08119B70, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sTopFloor13Palettes[] = {
    { sDebugBgDispTestBgPalette, 0, 16, 1 },
    { sDebugBgDispTestBgPalette, 7, 12, 1 },
    { sDebugBgDispTestBgPalette, 8, 8, 1 },
    { sDebugBgDispTestBgPalette, 9, 11, 1 },
    { NULL },
};

struct RoomTransitionPart sTopFloor13Exits[] = {
    { .destination = &sTopFloor12, .cellY = -1, .entryXOffset = 65520, .unk_8 = 0x30, .cameraY = 256 },
    { .destination = &sTopFloor23, .cellX = -1, .cameraX = 784, .cameraY = 768 },
    { .destination = &sTopFloor14, .cellX = 1, .cellY = 2, .unk_8 = 0xffd0, .cameraX = 256 },
};

struct RoomDefinition sTopFloor13 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sTopFloor13Layers,
    .graphicsLoads = sTopFloor13Gfx,
    .paletteLoads = sTopFloor13Palettes,
    .entityRecords = sTopFloor13Entities,
    .roomParts = sTopFloor13Exits,
    .unk_1C = 0x3,
    .mapX = 28,
    .mapY = 8,
};

/*
 * Room 14: map cell (28, 10), 2 x 1 screens. Enemies: Succubus, Erinys, Red
 * Minotaur.
 */
struct RoomBgLayerDefinition sTopFloor14Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_081576EC },  /* BG1 */
    { .layer = 27, .scrollMode = 30, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815680C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_081577FC },  /* BG3 */
};

struct RoomResourceLoad sTopFloor14Gfx[] = {
    { sRoomGfx_08119B78, 16, 0, 4 },
    { sRoomGfx_08119B80, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sTopFloor14Palettes[] = {
    { sDebugBgDispTestBgPalette, 0, 32, 2 },
    { sDebugBgDispTestBgPalette, 3, 35, 1 },
    { sDebugBgDispTestBgPalette, 5, 37, 1 },
    { NULL },
};

struct RoomTransitionPart sTopFloor14Exits[] = {
    { .destination = &sTopFloor07, .cellX = -1, .unk_8 = 0xffd0, .cameraX = 272 },
    { .destination = &sTopFloor13, .cellX = 1, .cellY = -1, .unk_8 = 0x30, .cameraX = 256, .cameraY = 256 },
    { .destination = &sTopFloor19, .cellX = 2 },
};

struct RoomDefinition sTopFloor14 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sTopFloor14Layers,
    .graphicsLoads = sTopFloor14Gfx,
    .paletteLoads = sTopFloor14Palettes,
    .entityRecords = sTopFloor14Entities,
    .roomParts = sTopFloor14Exits,
    .unk_1C = 0x3,
    .blendControl = 0x1a44,
    .mapX = 28,
    .mapY = 10,
};

/*
 * Room 15: map cell (28, 11), 2 x 2 screens. Enemies: Basilisk, Gargoyle,
 * Final Guard.
 */
struct RoomBgLayerDefinition sTopFloor15Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 512, .dimensions = &sRoomBgMap_08157A0C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 512, .dimensions = &sRoomBgMap_08157C1C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 512, .dimensions = &sRoomBgMap_08157E2C },  /* BG3 */
};

struct RoomResourceLoad sTopFloor15Gfx[] = {
    { sRoomGfx_08119B78, 16, 0, 4 },
    { sRoomGfx_08119B80, 20, 0, 4 },
    { sRoomGfx_08119B88, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sTopFloor15Palettes[] = {
    { sDebugBgDispTestBgPalette, 0, 32, 1 },
    { sDebugBgDispTestBgPalette, 1, 38, 1 },
    { sDebugBgDispTestBgPalette, 3, 39, 1 },
    { sDebugBgDispTestBgPalette, 8, 40, 1 },
    { NULL },
};

struct RoomTransitionPart sTopFloor15Exits[] = {
    { .destination = &sTopFloor09, .cellX = -1, .cellY = 1, .unk_8 = 0xffd0, .cameraX = 272 },
    { .destination = &sTopFloor19, .cellX = 2, .cellY = 1, .cameraY = 512 },
};

struct RoomDefinition sTopFloor15 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sTopFloor15Layers,
    .graphicsLoads = sTopFloor15Gfx,
    .paletteLoads = sTopFloor15Palettes,
    .entityRecords = sTopFloor15Entities,
    .roomParts = sTopFloor15Exits,
    .unk_1C = 0x2,
    .mapX = 28,
    .mapY = 11,
};

/* Room 16: map cell (29, 4), 1 x 1 screen. Items: Mana Prism. */
struct RoomBgLayerDefinition sTopFloor16Layers[] = {
    { .layer = 22, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08157EBC },  /* BG1 */
    { .layer = 27, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08157F4C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08157FDC },  /* BG3 */
};

struct RoomResourceLoad sTopFloor16Gfx[] = {
    { sRoomGfx_08119B60, 16, 0, 4 },
    { sRoomGfx_08119B68, 20, 0, 4 },
    { sRoomGfx_08119B70, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sTopFloor16Palettes[] = {
    { sDebugBgDispTestBgPalette, 0, 16, 1 },
    { sDebugBgDispTestBgPalette, 7, 12, 1 },
    { sDebugBgDispTestBgPalette, 8, 8, 1 },
    { sDebugBgDispTestBgPalette, 9, 11, 1 },
    { NULL },
};

struct RoomTransitionPart sTopFloor16Exits[] = {
    { .destination = &sTopFloor11, .cellX = -1 },
};

struct RoomDefinition sTopFloor16 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sTopFloor16Layers,
    .graphicsLoads = sTopFloor16Gfx,
    .paletteLoads = sTopFloor16Palettes,
    .entityRecords = sTopFloor16Entities,
    .roomParts = sTopFloor16Exits,
    .unk_1C = 0x1,
    .mapX = 29,
    .mapY = 4,
};

/* Room 17: map cell (29, 5), 1 x 1 screen. */
struct RoomBgLayerDefinition sTopFloor17Layers[] = {
    { .layer = 22, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815806C },  /* BG1 */
    { .layer = 27, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_081580FC },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815818C },  /* BG3 */
};

struct RoomResourceLoad sTopFloor17Gfx[] = {
    { sRoomGfx_08119B60, 16, 0, 4 },
    { sRoomGfx_08119B68, 20, 0, 4 },
    { sRoomGfx_08119B70, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sTopFloor17Palettes[] = {
    { sDebugBgDispTestBgPalette, 0, 16, 1 },
    { sDebugBgDispTestBgPalette, 7, 12, 1 },
    { sDebugBgDispTestBgPalette, 8, 8, 1 },
    { sDebugBgDispTestBgPalette, 9, 11, 1 },
    { NULL },
};

struct RoomTransitionPart sTopFloor17Exits[] = {
    { .destination = &sTopFloor11, .cellX = -1, .cameraY = 256 },
};

struct RoomDefinition sTopFloor17 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sTopFloor17Layers,
    .graphicsLoads = sTopFloor17Gfx,
    .paletteLoads = sTopFloor17Palettes,
    .entityRecords = sTopFloor17Entities,
    .roomParts = sTopFloor17Exits,
    .unk_1C = 0x1,
    .mapX = 29,
    .mapY = 5,
};

/* Room 18: map cell (29, 7), 3 x 1 screens. */
struct RoomBgLayerDefinition sTopFloor18Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 768, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815831C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 768, .pixelHeight = 256, .dimensions = &sRoomBgMap_081584AC },  /* BG2 */
    { .layer = 31, .scrollMode = 11, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_081585BC },  /* BG3 */
};

struct RoomResourceLoad sTopFloor18Gfx[] = {
    { sDebugBgDispTestGfx, 16, 0, 4 },
    { sRoomGfx_08119B90, 20, 0, 4 },
    { sRoomGfx_08119B70, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sTopFloor18Palettes[] = {
    { sDebugBgDispTestBgPalette, 0, 16, 1 },
    { sDebugBgDispTestBgPalette, 1, 11, 1 },
    { sDebugBgDispTestBgPalette, 2, 26, 1 },
    { sDebugBgDispTestBgPalette, 3, 19, 1 },
    { sDebugBgDispTestBgPalette, 4, 27, 4 },
    { sDebugBgDispTestBgPalette, 8, 8, 1 },
    { NULL },
};

struct RoomTransitionPart sTopFloor18Exits[] = {
    { .destination = &sTopFloor12, .cellX = -1, .cameraY = 256 },
    { .destination = &sTopFloor24, .cellX = 3, .unk_8 = 0xffd0 },
};

struct RoomDefinition sTopFloor18 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sTopFloor18Layers,
    .graphicsLoads = sTopFloor18Gfx,
    .paletteLoads = sTopFloor18Palettes,
    .entityRecords = sTopFloor18Entities,
    .roomParts = sTopFloor18Exits,
    .unk_1C = 0x2,
    .mapX = 29,
    .mapY = 7,
};

/* Room 19: map cell (30, 10), 1 x 3 screens. Enemies: Lubicant. */
struct RoomBgLayerDefinition sTopFloor19Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 768, .dimensions = &sRoomBgMap_0815874C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 768, .dimensions = &sRoomBgMap_081588DC },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 768, .dimensions = &sRoomBgMap_08158A6C },  /* BG3 */
};

struct RoomResourceLoad sTopFloor19Gfx[] = {
    { sRoomGfx_08119B78, 16, 0, 4 },
    { sRoomGfx_08119B80, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sTopFloor19Palettes[] = {
    { sDebugBgDispTestBgPalette, 0, 32, 1 },
    { sDebugBgDispTestBgPalette, 1, 38, 1 },
    { sDebugBgDispTestBgPalette, 3, 39, 1 },
    { NULL },
};

struct RoomTransitionPart sTopFloor19Exits[] = {
    { .destination = &sTopFloor14, .cellX = -1, .unk_8 = 0xffd0, .cameraX = 272 },
    { .destination = &sTopFloor20, .cellX = 1, .unk_8 = 0xffd0 },
    { .destination = &sTopFloor25, .cellX = 1, .cellY = 1, .unk_8 = 0xffd0 },
    { .destination = &sTopFloor15, .cellX = -1, .cellY = 2, .cameraX = 272, .cameraY = 256 },
    { .destination = &sTopFloor21, .cellX = 1, .cellY = 2, .unk_8 = 0xffd0 },
};

struct RoomDefinition sTopFloor19 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sTopFloor19Layers,
    .graphicsLoads = sTopFloor19Gfx,
    .paletteLoads = sTopFloor19Palettes,
    .entityRecords = sTopFloor19Entities,
    .roomParts = sTopFloor19Exits,
    .unk_1C = 0x5,
    .mapX = 30,
    .mapY = 10,
};

/* Room 20: map cell (31, 10), 1 x 1 screen. */
struct RoomBgLayerDefinition sTopFloor20Layers[] = {
    { .layer = 22, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08158AFC },  /* BG1 */
    { .layer = 27, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08158B8C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08158C1C },  /* BG3 */
};

struct RoomResourceLoad sTopFloor20Gfx[] = {
    { sRoomGfx_08119B78, 16, 0, 4 },
    { sRoomGfx_08119B80, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sTopFloor20Palettes[] = {
    { sDebugBgDispTestBgPalette, 0, 32, 1 },
    { sDebugBgDispTestBgPalette, 1, 38, 1 },
    { sDebugBgDispTestBgPalette, 3, 39, 1 },
    { NULL },
};

struct RoomTransitionPart sTopFloor20Exits[] = {
    { .destination = &sTopFloor19, .cellX = -1 },
};

struct RoomDefinition sTopFloor20 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sTopFloor20Layers,
    .graphicsLoads = sTopFloor20Gfx,
    .paletteLoads = sTopFloor20Palettes,
    .entityRecords = sTopFloor20Entities,
    .roomParts = sTopFloor20Exits,
    .unk_1C = 0x1,
    .mapX = 31,
    .mapY = 10,
};

/* Room 21: map cell (31, 12), 1 x 1 screen. Items: Super Potion. */
struct RoomBgLayerDefinition sTopFloor21Layers[] = {
    { .layer = 22, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08158CAC },  /* BG1 */
    { .layer = 27, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08158D3C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08158DCC },  /* BG3 */
};

struct RoomResourceLoad sTopFloor21Gfx[] = {
    { sRoomGfx_08119B78, 16, 0, 4 },
    { sRoomGfx_08119B80, 20, 0, 4 },
    { sRoomGfx_08119B88, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sTopFloor21Palettes[] = {
    { sDebugBgDispTestBgPalette, 0, 32, 1 },
    { sDebugBgDispTestBgPalette, 1, 38, 1 },
    { sDebugBgDispTestBgPalette, 3, 39, 1 },
    { sDebugBgDispTestBgPalette, 8, 40, 1 },
    { NULL },
};

struct RoomTransitionPart sTopFloor21Exits[] = {
    { .destination = &sTopFloor19, .cellX = -1, .cameraY = 512 },
};

struct RoomDefinition sTopFloor21 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sTopFloor21Layers,
    .graphicsLoads = sTopFloor21Gfx,
    .paletteLoads = sTopFloor21Palettes,
    .entityRecords = sTopFloor21Entities,
    .roomParts = sTopFloor21Exits,
    .unk_1C = 0x1,
    .mapX = 31,
    .mapY = 12,
};

/* Room 22: map cell (29, 6), 1 x 1 screen. Save room. */
struct RoomBgLayerDefinition sTopFloor22Layers[] = {
    { .layer = 22, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D17C },  /* BG1 */
    { .layer = 27, .scrollMode = 35, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D20C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D29C },  /* BG3 */
};

struct RoomResourceLoad sTopFloor22Gfx[] = {
    { sRoomGfx_08119870, 16, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sTopFloor22Palettes[] = {
    { sRoomPalette_08119C10, 0, 0, 6 },
    { NULL },
};

struct RoomTransitionPart sTopFloor22Exits[] = {
    { .destination = &sTopFloor12, .cellX = -1 },
};

struct RoomDefinition sTopFloor22 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sTopFloor22Layers,
    .graphicsLoads = sTopFloor22Gfx,
    .paletteLoads = sTopFloor22Palettes,
    .entityRecords = sCorridor14Entities,
    .roomParts = sTopFloor22Exits,
    .unk_1C = 0x1,
    .mapX = 29,
    .mapY = 6,
};

/*
 * Room 23: map cell (24, 5), 4 x 4 screens. Enemies: Basilisk, Erinys, Red
 * Minotaur. Items: Kaladbolg.
 */
struct RoomBgLayerDefinition sTopFloor23Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 1024, .pixelHeight = 1024, .dimensions = &sRoomBgMap_081595DC },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 1024, .pixelHeight = 1024, .dimensions = &sRoomBgMap_08159DEC },  /* BG2 */
    { .layer = 31, .scrollMode = 13, .control = 0x1f48, .pixelWidth = 768, .pixelHeight = 448, .dimensions = &sDebugBgDispTestBgMap },  /* BG3 */
};

struct RoomResourceLoad sTopFloor23Gfx[] = {
    { sDebugBgDispTestGfx, 16, 0, 4 },
    { sDebugBgDispTestGfx2, 20, 0, 4 },
    { sDebugBgDispTestGfx3, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sTopFloor23Palettes[] = {
    { sDebugBgDispTestBgPalette, 0, 16, 10 },
    { NULL },
};

struct RoomTransitionPart sTopFloor23Exits[] = {
    { .destination = &sTopFloor01, .cellX = 2, .cellY = -1, .unk_8 = 0x30, .cameraX = 512, .cameraY = 256 },
    { .destination = &sTopFloor11, .cellX = 4, .cameraY = 256 },
    { .destination = &sTopFloor12, .cellX = 4, .cellY = 2, .cameraY = 256 },
    { .destination = &sTopFloor05, .cellX = 1, .cellY = 4, .unk_8 = 0xffd0 },
    { .destination = &sTopFloor13, .cellX = 4, .cellY = 3 },
};

struct RoomDefinition sTopFloor23 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sTopFloor23Layers,
    .graphicsLoads = sTopFloor23Gfx,
    .paletteLoads = sTopFloor23Palettes,
    .entityRecords = sTopFloor23Entities,
    .roomParts = sTopFloor23Exits,
    .unk_1C = 0x5,
    .mapX = 24,
    .mapY = 5,
};

/* Room 24: map cell (32, 7), 1 x 1 screen. Transition room. */
struct RoomBgLayerDefinition sTopFloor24Layers[] = {
    { .layer = 6, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D4DC },  /* BG1 */
    { .layer = 22, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D56C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D5FC },  /* BG3 */
};

struct RoomResourceLoad sTopFloor24Gfx[] = {
    { sRoomGfx_08119888, 16, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sTopFloor24Palettes[] = {
    { sRoomPalette_08119F58, 0, 0, 4 },
    { NULL },
};

struct RoomTransitionPart sTopFloor24Exits[] = {
    { .destination = &sTopFloor18, .cellX = -1, .unk_8 = 0xffd0, .cameraX = 528 },
    { .destination = &sClockTower00, .cellX = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sTopFloor24 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sTopFloor24Layers,
    .graphicsLoads = sTopFloor24Gfx,
    .paletteLoads = sTopFloor24Palettes,
    .entityRecords = sTopFloor24Entities,
    .roomParts = sTopFloor24Exits,
    .unk_1C = 0x2,
    .mapX = 32,
    .mapY = 7,
};

/* Room 25: map cell (31, 11), 1 x 1 screen. Warp room. */
struct RoomBgLayerDefinition sTopFloor25Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D32C },  /* BG1 */
    { .layer = 27, .scrollMode = 36, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D3BC },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D44C },  /* BG3 */
};

struct RoomResourceLoad sTopFloor25Gfx[] = {
    { sRoomGfx_08119878, 16, 0, 4 },
    { sRoomGfx_08119880, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sTopFloor25Palettes[] = {
    { sWarpRoomPalette, 0, 0, 10 },
    { NULL },
};

struct RoomTransitionPart sTopFloor25Exits[] = {
    { .destination = &sTopFloor19, .cellX = -1, .cameraY = 256 },
};

struct RoomDefinition sTopFloor25 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sTopFloor25Layers,
    .graphicsLoads = sTopFloor25Gfx,
    .paletteLoads = sTopFloor25Palettes,
    .entityRecords = sCorridor01Entities,
    .roomParts = sTopFloor25Exits,
    .unk_1C = 0x1,
    .blendControl = 0x1a44,
    .mapX = 31,
    .mapY = 11,
};

struct RoomEntityRecord sTopFloor00Entities[] = {
    { .x = 64, .y = 167, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_ARMOR, .spawnParam0 = 0x37, .spawnParam1 = ITEM_ID_DRACULAS_TUNIC - ITEM_ID_FIRST_ARMOR },
    { .x = 120, .y = 168, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ROOM_ITEM_SOUL_BASE + SOUL_TYPE_BLUE, .spawnParam0 = 0xa, .spawnParam1 = 3 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sTopFloor01Entities[] = {
    { .x = 88, .y = 423, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_CONSUMABLE, .spawnParam0 = 0x74, .spawnParam1 = ITEM_ID_MANA_PRISM },
    { .x = 128, .y = 128, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x2, .spawnParam1 = 0x4 },
    { .x = 176, .y = 64, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_DECORATION, .flags = 0x1, .spawnParam0 = 0x3 },
    { .x = 208, .y = 431, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GARGOYLE },
    { .x = 272, .y = 431, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GARGOYLE },
    { .x = 504, .y = 160, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BOSS_DOOR, .flags = 0x1 },
    { .x = 976, .y = 87, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_HARD_MODE_ITEM, .entityId = ITEM_CATEGORY_ARMOR, .spawnParam0 = 0x46, .spawnParam1 = ITEM_ID_TEAR_OF_BLOOD - ITEM_ID_FIRST_ARMOR },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sTopFloor02Entities[] = {
    { .x = 128, .y = 103, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_WEAPON, .spawnParam0 = 0x2c, .spawnParam1 = ITEM_ID_GUNGNER - ITEM_ID_FIRST_WEAPON },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sTopFloor03Entities[] = {
    { .x = 80, .y = 359, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE, .spawnParam0 = 0x600 },
    { .x = 112, .y = 231, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE, .spawnParam0 = 0x600 },
    { .x = 128, .y = 48, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_BLOCK, .flags = 0x1, .spawnParam0 = 0xd, .spawnParam1 = 0x2a },
    { .x = 144, .y = 391, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE, .spawnParam0 = 0x600 },
    { .x = 160, .y = 208, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ERINYS },
    { .x = 256, .y = 447, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_FINAL_GUARD },
    { .x = 336, .y = 231, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE, .spawnParam0 = 0x600 },
    { .x = 384, .y = 287, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GARGOYLE },
    { .x = 432, .y = 391, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE, .spawnParam0 = 0x600 },
    { .x = 464, .y = 103, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE, .spawnParam0 = 0x600 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sTopFloor04Entities[] = {
    { .x = 8, .y = 160, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BOSS_DOOR, .flags = 0x1, .spawnParam0 = 0x1 },
    { .x = 233, .y = 175, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GRAHAM, .flags = 0x1, .spawnParam0 = 0x1 },
    { .x = 233, .y = 160, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BOSS_DOOR, .flags = 0x1, .spawnParam0 = 0x1 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sTopFloor05Entities[] = {
    { .x = 224, .y = 152, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0xc },
    { .x = 296, .y = 119, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE },
    { .x = 344, .y = 119, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE },
    { .x = 376, .y = 191, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_IRON_GOLEM },
    { .x = 392, .y = 119, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE },
    { .x = 440, .y = 119, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE },
    { .x = 496, .y = 135, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_BLOCK, .flags = 0x1, .spawnParam0 = 0xe, .spawnParam1 = 0x2b },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sTopFloor06Entities[] = {
    { .x = 104, .y = 152, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0xc },
    { .x = 152, .y = 144, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ROOM_ITEM_SOUL_BASE + SOUL_TYPE_ABILITY, .spawnParam0 = 0x5, .spawnParam1 = 5 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sTopFloor07Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x33 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x34 },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x35 },
    { .x = 144, .y = 112, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_LUBICANT },
    { .x = 256, .y = 191, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_STOLAS },
    { .x = 352, .y = 112, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_LUBICANT },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sTopFloor08Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x33 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x34 },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x35 },
    { .x = 352, .y = 191, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_FINAL_GUARD },
    { .x = 464, .y = 151, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_ARMOR, .spawnParam0 = 0x45, .spawnParam1 = ITEM_ID_SATANS_RING - ITEM_ID_FIRST_ARMOR },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sTopFloor09Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x33 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x34 },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x35 },
    { .x = 240, .y = 135, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 277, .y = 112, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ERINYS },
    { .x = 277, .y = 191, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SUCCUBUS },
    { .x = 432, .y = 120, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GARGOYLE },
    { .x = 432, .y = 135, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sTopFloor10Entities[] = {
    { .x = 8, .y = 160, .kind = ROOM_ENTITY_KIND_OBJECT },
    { .x = 128, .y = 184, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0xd },
    { .x = 192, .y = 184, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0xd },
    { .x = 256, .y = 184, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0xd },
    { .x = 320, .y = 184, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0xd },
    { .x = 384, .y = 184, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0xd },
    { .x = 504, .y = 160, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_OBJECT },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sTopFloor11Entities[] = {
    { .x = 160, .y = 80, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_DECORATION, .flags = 0x1, .spawnParam0 = 0x3 },
    { .x = 120, .y = 104, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xf },
    { .x = 168, .y = 104, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xf },
    { .x = 48, .y = 128, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_REACTIVE_PROP },
    { .x = 120, .y = 295, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xf },
    { .x = 168, .y = 295, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xf },
    { .x = 72, .y = 391, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xf },
    { .x = 120, .y = 391, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xf },
    { .x = 168, .y = 391, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xf },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sTopFloor12Entities[] = {
    { .x = 200, .y = 95, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x1 },
    { .x = 160, .y = 112, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_DECORATION, .flags = 0x1, .spawnParam0 = 0x3 },
    { .x = 32, .y = 159, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x1 },
    { .x = 104, .y = 167, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xf },
    { .x = 152, .y = 167, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xf },
    { .x = 104, .y = 295, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xf },
    { .x = 152, .y = 295, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xf },
    { .x = 200, .y = 295, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xf },
    { .x = 56, .y = 391, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xf },
    { .x = 104, .y = 391, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xf },
    { .x = 152, .y = 391, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xf },
    { .x = 200, .y = 391, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xf },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sTopFloor13Entities[] = {
    { .x = 144, .y = 112, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_PROXIMITY_BURST },
    { .x = 144, .y = 240, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_PROXIMITY_BURST },
    { .x = 168, .y = 119, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xf },
    { .x = 168, .y = 247, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xf },
    { .x = 168, .y = 391, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xf },
    { .x = 216, .y = 111, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BAEL },
    { .x = 240, .y = 112, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_PROXIMITY_BURST },
    { .x = 240, .y = 240, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_PROXIMITY_BURST },
    { .x = 240, .y = 368, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_PROXIMITY_BURST },
    { .x = 240, .y = 286, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SUCCUBUS, .spawnParam0 = 0x1 },
    { .x = 240, .y = 384, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GARGOYLE },
    { .x = 240, .y = 399, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SUCCUBUS, .spawnParam0 = 0x1 },
    { .x = 264, .y = 119, .spawnIndex = 12, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xf },
    { .x = 264, .y = 247, .spawnIndex = 13, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xf },
    { .x = 264, .y = 407, .spawnIndex = 14, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xf },
    { .x = 336, .y = 112, .spawnIndex = 15, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_PROXIMITY_BURST },
    { .x = 336, .y = 240, .spawnIndex = 16, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_PROXIMITY_BURST },
    { .x = 336, .y = 368, .spawnIndex = 17, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_PROXIMITY_BURST },
    { .x = 360, .y = 119, .spawnIndex = 18, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xf },
    { .x = 360, .y = 215, .spawnIndex = 19, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xf },
    { .x = 360, .y = 407, .spawnIndex = 20, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xf },
    { .x = 384, .y = 112, .spawnIndex = 21, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GARGOYLE },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sTopFloor14Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x33 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x34 },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x35 },
    { .x = 128, .y = 191, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SUCCUBUS },
    { .x = 208, .y = 128, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ERINYS },
    { .x = 208, .y = 191, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_RED_MINOTAUR },
    { .x = 304, .y = 191, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SUCCUBUS },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sTopFloor15Entities[] = {
    { .x = 80, .y = 391, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE, .spawnParam0 = 0x600 },
    { .x = 144, .y = 231, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE, .spawnParam0 = 0x600 },
    { .x = 176, .y = 287, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BASILISK },
    { .x = 176, .y = 368, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GARGOYLE },
    { .x = 176, .y = 447, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_FINAL_GUARD },
    { .x = 272, .y = 391, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE, .spawnParam0 = 0x600 },
    { .x = 448, .y = 127, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x1 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sTopFloor16Entities[] = {
    { .x = 72, .y = 135, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xf },
    { .x = 120, .y = 135, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xf },
    { .x = 176, .y = 151, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_CONSUMABLE, .spawnParam0 = 0x75, .spawnParam1 = ITEM_ID_MANA_PRISM },
    { .x = 206, .y = 82, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_DECORATION, .flags = 0x1, .spawnParam0 = 0x2 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sTopFloor17Entities[] = {
    { .x = 72, .y = 135, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xf },
    { .x = 120, .y = 135, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xf },
    { .x = 176, .y = 159, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x1 },
    { .x = 206, .y = 82, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_DECORATION, .flags = 0x1, .spawnParam0 = 0x2 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sTopFloor18Entities[] = {
    { .x = 72, .y = 64, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_WRECKING_BALL, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x2e },
    { .x = 144, .y = 192, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CRUMBLING_WALL, .flags = 0x1, .spawnParam0 = 0x8, .spawnParam1 = 0x2e },
    { .x = 336, .y = 128, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 464, .y = 128, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 592, .y = 128, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 760, .y = 160, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_OBJECT },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sTopFloor19Entities[] = {
    { .x = 128, .y = 112, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_LUBICANT },
    { .x = 80, .y = 135, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE, .spawnParam0 = 0x600 },
    { .x = 160, .y = 135, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE, .spawnParam0 = 0x600 },
    { .x = 192, .y = 272, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_LUBICANT },
    { .x = 48, .y = 295, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE, .spawnParam0 = 0x600 },
    { .x = 192, .y = 295, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE, .spawnParam0 = 0x600 },
    { .x = 128, .y = 432, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_LUBICANT },
    { .x = 48, .y = 455, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE, .spawnParam0 = 0x600 },
    { .x = 192, .y = 455, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE, .spawnParam0 = 0x600 },
    { .x = 128, .y = 624, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_LUBICANT },
    { .x = 80, .y = 647, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE, .spawnParam0 = 0x600 },
    { .x = 160, .y = 647, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE, .spawnParam0 = 0x600 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sTopFloor20Entities[] = {
    { .x = 128, .y = 191, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x1 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sTopFloor21Entities[] = {
    { .x = 112, .y = 135, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE, .spawnParam0 = 0x600 },
    { .x = 144, .y = 151, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_CONSUMABLE, .spawnParam0 = 0x70, .spawnParam1 = ITEM_ID_SUPER_POTION },
    { .x = 176, .y = 135, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE, .spawnParam0 = 0x600 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sTopFloor23Entities[] = {
    { .x = 80, .y = 119, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_WEAPON, .spawnParam0 = 0x20, .spawnParam1 = ITEM_ID_KALADBOLG - ITEM_ID_FIRST_WEAPON },
    { .x = 176, .y = 927, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BASILISK },
    { .x = 200, .y = 600, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ERINYS },
    { .x = 344, .y = 735, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_RED_MINOTAUR },
    { .x = 352, .y = 191, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ERINYS },
    { .x = 565, .y = 415, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ERINYS },
    { .x = 584, .y = 927, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BASILISK },
    { .x = 768, .y = 735, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_RED_MINOTAUR },
    { .x = 840, .y = 927, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BASILISK },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sTopFloor24Entities[] = {
    ROOM_ENTITY_LIST_END,
};
