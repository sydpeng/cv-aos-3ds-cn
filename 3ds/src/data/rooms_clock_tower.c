/*
 * Clock Tower (AREA_CLOCK_TOWER): the rooms of sClockTowerRooms and their entity lists.
 * Room names: sClockTowerNN = room NN of the Clock Tower.
 *
 * Each room: BG layers, graphics and palette loads, transitions (looked up
 * by map cell, no terminator) and then the definition itself, in ROM order.
 * Generated from the ROM (0x0851838c-0x0851a518). Zero fields are left out.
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
extern struct RoomBgDimensions sRoomBgMap_0813EE6C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813EF7C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813F00C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813F09C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813F1AC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813F23C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813F2CC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813F3DC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813F4EC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813F5FC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813F70C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813F81C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813F92C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813FABC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813FC4C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813FD5C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813FEEC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813FFFC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0814010C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0814021C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0814032C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0814043C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0814054C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0814065C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0814076C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081407FC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0814088C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0814091C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08140A2C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08140B3C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08140C4C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08140D5C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08140DEC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08140E7C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08140F0C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08140F9C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081410AC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0814113C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0814124C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0814135C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0814146C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0814157C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0814160C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0814169C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0814172C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081417BC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0814184C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081418DC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0814196C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081419FC;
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
extern struct RoomBgDimensions sRoomBgMap_08141C3C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08141CCC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08141D5C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08141DEC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08141E7C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08141F0C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08141F9C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0814202C;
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
extern struct RoomDefinition sClockTower01;
extern struct RoomDefinition sClockTower02;
extern struct RoomDefinition sClockTower03;
extern struct RoomDefinition sClockTower04;
extern struct RoomDefinition sClockTower05;
extern struct RoomDefinition sClockTower06;
extern struct RoomDefinition sClockTower07;
extern struct RoomDefinition sClockTower08;
extern struct RoomDefinition sClockTower09;
extern struct RoomDefinition sClockTower10;
extern struct RoomDefinition sClockTower11;
extern struct RoomDefinition sClockTower12;
extern struct RoomDefinition sClockTower13;
extern struct RoomDefinition sClockTower14;
extern struct RoomDefinition sClockTower15;
extern struct RoomDefinition sClockTower16;
extern struct RoomDefinition sClockTower17;
extern struct RoomDefinition sClockTower18;
extern struct RoomDefinition sClockTower19;
extern struct RoomDefinition sClockTower20;
extern struct RoomDefinition sClockTower21;
extern struct RoomDefinition sClockTower22;
extern struct RoomDefinition sClockTower23;
extern struct RoomDefinition sClockTower24;
extern struct RoomDefinition sClockTower25;
extern struct RoomDefinition sClockTower26;
extern struct RoomDefinition sClockTower27;
extern struct RoomDefinition sClockTower28;
extern struct RoomDefinition sClockTower29;
extern struct RoomDefinition sClockTower30;
extern struct RoomDefinition sClockTower31;
extern struct RoomDefinition sClockTower32;
extern struct RoomDefinition sClockTower33;
extern struct RoomDefinition sClockTower34;
extern struct RoomDefinition sCorridor30;
extern struct RoomDefinition sGarden10;
extern struct RoomDefinition sTopFloor24;
extern struct RoomEntityRecord sClockTower00Entities[];
extern struct RoomEntityRecord sClockTower01Entities[];
extern struct RoomEntityRecord sClockTower02Entities[];
extern struct RoomEntityRecord sClockTower03Entities[];
extern struct RoomEntityRecord sClockTower04Entities[];
extern struct RoomEntityRecord sClockTower05Entities[];
extern struct RoomEntityRecord sClockTower06Entities[];
extern struct RoomEntityRecord sClockTower07Entities[];
extern struct RoomEntityRecord sClockTower08Entities[];
extern struct RoomEntityRecord sClockTower09Entities[];
extern struct RoomEntityRecord sClockTower10Entities[];
extern struct RoomEntityRecord sClockTower11Entities[];
extern struct RoomEntityRecord sClockTower12Entities[];
extern struct RoomEntityRecord sClockTower13Entities[];
extern struct RoomEntityRecord sClockTower14Entities[];
extern struct RoomEntityRecord sClockTower17Entities[];
extern struct RoomEntityRecord sClockTower18Entities[];
extern struct RoomEntityRecord sClockTower19Entities[];
extern struct RoomEntityRecord sClockTower20Entities[];
extern struct RoomEntityRecord sClockTower21Entities[];
extern struct RoomEntityRecord sClockTower22Entities[];
extern struct RoomEntityRecord sClockTower23Entities[];
extern struct RoomEntityRecord sClockTower24Entities[];
extern struct RoomEntityRecord sClockTower25Entities[];
extern struct RoomEntityRecord sClockTower26Entities[];
extern struct RoomEntityRecord sClockTower27Entities[];
extern struct RoomEntityRecord sClockTower28Entities[];
extern struct RoomEntityRecord sClockTower29Entities[];
extern struct RoomEntityRecord sClockTower30Entities[];
extern struct RoomEntityRecord sClockTower32Entities[];
extern struct RoomEntityRecord sClockTower33Entities[];
extern struct RoomEntityRecord sClockTower34Entities[];
extern struct RoomEntityRecord sCorridor01Entities[];
extern struct RoomEntityRecord sCorridor14Entities[];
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
extern u32 sRoomGfx_08119AA0[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119AA8[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119AB0[];
#endif
#ifndef AOS_PC
extern u32 sRoomPalette_08119C10[];
#endif
#ifndef AOS_PC
extern u32 sRoomPalette_08119F58[];
#endif
#ifndef AOS_PC
extern u32 sRoomPalette_0811BFD8[];
#endif
#ifndef AOS_PC
extern u32 sWarpRoomPalette[];
#endif

/* Room 0: map cell (33, 7), 2 x 1 screens. Enemies: Harpy, Siren. */
struct RoomBgLayerDefinition sClockTower00Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813EE6C },  /* BG1 */
    { .layer = 27, .scrollMode = 11, .control = 0x1e48, .pixelWidth = 384, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813EF7C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sClockTower00Gfx[] = {
    { sRoomGfx_08119A68, 16, 0, 4 },
    { sRoomGfx_08119A70, 20, 0, 4 },
    { sRoomGfx_08119A78, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sClockTower00Palettes[] = {
    { sRoomPalette_0811BFD8, 0, 0, 8 },
    { NULL },
};

struct RoomTransitionPart sClockTower00Exits[] = {
    { .destination = &sTopFloor24, .cellX = -1, .unk_8 = 0xffd0 },
    { .destination = &sClockTower20, .cellX = 2, .unk_8 = 0xffd0 },
};

struct RoomDefinition sClockTower00 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sClockTower00Layers,
    .graphicsLoads = sClockTower00Gfx,
    .paletteLoads = sClockTower00Palettes,
    .entityRecords = sClockTower00Entities,
    .roomParts = sClockTower00Exits,
    .unk_1C = 0x2,
    .mapX = 33,
    .mapY = 7,
};

/* Room 1: map cell (33, 12), 1 x 1 screen. Enemies: Lightning Doll. */
struct RoomBgLayerDefinition sClockTower01Layers[] = {
    { .layer = 22, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813F00C },  /* BG1 */
    { .layer = 27, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813F09C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814091C },  /* BG3 */
};

struct RoomResourceLoad sClockTower01Gfx[] = {
    { sRoomGfx_08119AA0, 16, 0, 4 },
    { sRoomGfx_08119AA8, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sClockTower01Palettes[] = {
    { sRoomPalette_0811BFD8, 0, 32, 1 },
    { sRoomPalette_0811BFD8, 4, 4, 1 },
    { sRoomPalette_0811BFD8, 6, 6, 1 },
    { NULL },
};

struct RoomTransitionPart sClockTower01Exits[] = {
    { .destination = &sClockTower05, .cellX = 1 },
};

struct RoomDefinition sClockTower01 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sClockTower01Layers,
    .graphicsLoads = sClockTower01Gfx,
    .paletteLoads = sClockTower01Palettes,
    .entityRecords = sClockTower01Entities,
    .roomParts = sClockTower01Exits,
    .unk_1C = 0x1,
    .mapX = 33,
    .mapY = 12,
};

/* Room 2: map cell (33, 13), 1 x 2 screens. Enemies: Medusa Head. */
struct RoomBgLayerDefinition sClockTower02Layers[] = {
    { .layer = 27, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0813F1AC },  /* BG1 */
    { .layer = 27, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 512 },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 512 },  /* BG3 */
};

struct RoomResourceLoad sClockTower02Gfx[] = {
    { sRoomGfx_08119A80, 16, 0, 4 },
    { sRoomGfx_08119A90, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sClockTower02Palettes[] = {
    { sRoomPalette_0811BFD8, 0, 16, 8 },
    { NULL },
};

struct RoomTransitionPart sClockTower02Exits[] = {
    { .destination = &sClockTower05, .cellX = 1, .cameraY = 256 },
    { .destination = &sClockTower06, .cellX = 1, .cellY = 1 },
};

struct RoomDefinition sClockTower02 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sClockTower02Layers,
    .graphicsLoads = sClockTower02Gfx,
    .paletteLoads = sClockTower02Palettes,
    .entityRecords = sClockTower02Entities,
    .roomParts = sClockTower02Exits,
    .unk_1C = 0x2,
    .mapX = 33,
    .mapY = 13,
};

/* Room 3: map cell (33, 15), 1 x 1 screen. Items: Pitch Black Suit. */
struct RoomBgLayerDefinition sClockTower03Layers[] = {
    { .layer = 22, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813F23C },  /* BG1 */
    { .layer = 27, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813F2CC },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814091C },  /* BG3 */
};

struct RoomResourceLoad sClockTower03Gfx[] = {
    { sRoomGfx_08119AA0, 16, 0, 4 },
    { sRoomGfx_08119AA8, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sClockTower03Palettes[] = {
    { sRoomPalette_0811BFD8, 0, 32, 1 },
    { sRoomPalette_0811BFD8, 4, 4, 1 },
    { sRoomPalette_0811BFD8, 6, 6, 1 },
    { NULL },
};

struct RoomTransitionPart sClockTower03Exits[] = {
    { .destination = &sClockTower06, .cellX = 1, .cameraY = 256 },
};

struct RoomDefinition sClockTower03 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sClockTower03Layers,
    .graphicsLoads = sClockTower03Gfx,
    .paletteLoads = sClockTower03Palettes,
    .entityRecords = sClockTower03Entities,
    .roomParts = sClockTower03Exits,
    .unk_1C = 0x1,
    .mapX = 33,
    .mapY = 15,
};

/* Room 4: map cell (34, 10), 1 x 2 screens. Enemies: Harpy, Lightning Doll. */
struct RoomBgLayerDefinition sClockTower04Layers[] = {
    { .layer = 27, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0813F3DC },  /* BG1 */
    { .layer = 22, .scrollMode = 22, .control = 0x5ec0, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814113C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 512 },  /* BG3 */
};

struct RoomResourceLoad sClockTower04Gfx[] = {
    { sRoomGfx_08119A80, 16, 0, 4 },
    { sRoomGfx_08119A90, 20, 0, 4 },
    { sRoomGfx_08119A88, 0, 0, 8 },
    { NULL },
};

struct RoomResourceLoad sClockTower04Palettes[] = {
    { sRoomPalette_0811BFD8, 0, 16, 8 },
    { NULL },
};

struct RoomTransitionPart sClockTower04Exits[] = {
    { .destination = &sClockTower26, .cellX = 1, .unk_8 = 0xffd0 },
    { .destination = &sClockTower27, .cellX = -1, .cellY = 1, .unk_8 = 0xffd0 },
    { .destination = &sClockTower28, .cellX = 1, .cellY = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sClockTower04 = {
    .displayControl = 0x1f01,
    .definitionChainMarker = 0xffff,
    .bgLayers = sClockTower04Layers,
    .graphicsLoads = sClockTower04Gfx,
    .paletteLoads = sClockTower04Palettes,
    .entityRecords = sClockTower04Entities,
    .roomParts = sClockTower04Exits,
    .unk_1C = 0x3,
    .mapX = 34,
    .mapY = 10,
};

/* Room 5: map cell (34, 12), 1 x 2 screens. Enemies: Harpy, Bomber Armor. */
struct RoomBgLayerDefinition sClockTower05Layers[] = {
    { .layer = 27, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0813F4EC },  /* BG1 */
    { .layer = 22, .scrollMode = 22, .control = 0x5ec0, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814113C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 512 },  /* BG3 */
};

struct RoomResourceLoad sClockTower05Gfx[] = {
    { sRoomGfx_08119A80, 16, 0, 4 },
    { sRoomGfx_08119A90, 20, 0, 4 },
    { sRoomGfx_08119A88, 0, 0, 8 },
    { NULL },
};

struct RoomResourceLoad sClockTower05Palettes[] = {
    { sRoomPalette_0811BFD8, 0, 16, 8 },
    { NULL },
};

struct RoomTransitionPart sClockTower05Exits[] = {
    { .destination = &sClockTower01, .cellX = -1, .unk_8 = 0xffd0 },
    { .destination = &sClockTower08, .cellX = 1, .unk_8 = 0xffd0 },
    { .destination = &sClockTower02, .cellX = -1, .cellY = 1 },
    { .destination = &sClockTower09, .cellX = 1, .cellY = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sClockTower05 = {
    .displayControl = 0x1f01,
    .definitionChainMarker = 0xffff,
    .bgLayers = sClockTower05Layers,
    .graphicsLoads = sClockTower05Gfx,
    .paletteLoads = sClockTower05Palettes,
    .entityRecords = sClockTower05Entities,
    .roomParts = sClockTower05Exits,
    .unk_1C = 0x4,
    .mapX = 34,
    .mapY = 12,
};

/*
 * Room 6: map cell (34, 14), 1 x 2 screens. Enemies: Medusa Head, Lightning
 * Doll, Valkyrie.
 */
struct RoomBgLayerDefinition sClockTower06Layers[] = {
    { .layer = 27, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0813F5FC },  /* BG1 */
    { .layer = 27, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 512 },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 512 },  /* BG3 */
};

struct RoomResourceLoad sClockTower06Gfx[] = {
    { sRoomGfx_08119A80, 16, 0, 4 },
    { sRoomGfx_08119A90, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sClockTower06Palettes[] = {
    { sRoomPalette_0811BFD8, 0, 16, 8 },
    { NULL },
};

struct RoomTransitionPart sClockTower06Exits[] = {
    { .destination = &sClockTower02, .cellX = -1, .cameraY = 256 },
    { .destination = &sClockTower03, .cellX = -1, .cellY = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sClockTower06 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sClockTower06Layers,
    .graphicsLoads = sClockTower06Gfx,
    .paletteLoads = sClockTower06Palettes,
    .entityRecords = sClockTower06Entities,
    .roomParts = sClockTower06Exits,
    .unk_1C = 0x2,
    .mapX = 34,
    .mapY = 14,
};

/* Room 7: map cell (35, 5), 2 x 1 screens. Enemies: Death. */
struct RoomBgLayerDefinition sClockTower07Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813F70C },  /* BG1 */
    { .layer = 27, .scrollMode = 11, .control = 0x1e48, .pixelWidth = 352, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813F81C },  /* BG2 */
    { .layer = 31, .scrollMode = 11, .control = 0x1f48, .pixelWidth = 288, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813F92C },  /* BG3 */
};

struct RoomResourceLoad sClockTower07Gfx[] = {
    { sRoomGfx_08119A68, 16, 0, 4 },
    { sRoomGfx_08119A70, 20, 0, 4 },
    { sRoomGfx_08119A78, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sClockTower07Palettes[] = {
    { sRoomPalette_0811BFD8, 0, 0, 8 },
    { NULL },
};

struct RoomTransitionPart sClockTower07Exits[] = {
    { .destination = &sClockTower17, .cellX = -1, .unk_8 = 0xffd0 },
    { .destination = &sClockTower19, .cellX = 2 },
};

struct RoomDefinition sClockTower07 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sClockTower07Layers,
    .graphicsLoads = sClockTower07Gfx,
    .paletteLoads = sClockTower07Palettes,
    .entityRecords = sClockTower07Entities,
    .roomParts = sClockTower07Exits,
    .unk_1C = 0x2,
    .mapX = 35,
    .mapY = 5,
};

/* Room 8: map cell (35, 12), 3 x 1 screens. Enemies: Devil, Needles. */
struct RoomBgLayerDefinition sClockTower08Layers[] = {
    { .layer = 6, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 768, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813FABC },  /* BG1 */
    { .layer = 22, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 768, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813FC4C },  /* BG2 */
    { .layer = 31, .scrollMode = 11, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813FD5C },  /* BG3 */
};

struct RoomResourceLoad sClockTower08Gfx[] = {
    { sRoomGfx_08119A90, 16, 0, 4 },
    { sRoomGfx_08119A98, 20, 0, 4 },
    { sRoomGfx_08119AB0, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sClockTower08Palettes[] = {
    { sRoomPalette_0811BFD8, 0, 34, 1 },
    { sRoomPalette_0811BFD8, 1, 17, 4 },
    { sRoomPalette_0811BFD8, 9, 25, 1 },
    { NULL },
};

struct RoomTransitionPart sClockTower08Exits[] = {
    { .destination = &sClockTower05, .cellX = -1 },
    { .destination = &sClockTower29, .cellX = 1, .cellY = -1, .entryXOffset = 65520 },
    { .destination = &sClockTower13, .cellX = 3 },
};

struct RoomDefinition sClockTower08 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sClockTower08Layers,
    .graphicsLoads = sClockTower08Gfx,
    .paletteLoads = sClockTower08Palettes,
    .entityRecords = sClockTower08Entities,
    .roomParts = sClockTower08Exits,
    .unk_1C = 0x3,
    .blendControl = 0x1c42,
    .mapX = 35,
    .mapY = 12,
};

/*
 * Room 9: map cell (35, 13), 3 x 1 screens. Enemies: Medusa Head. Items:
 * Burtgang.
 */
struct RoomBgLayerDefinition sClockTower09Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 768, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813FEEC },  /* BG1 */
    { .layer = 27, .scrollMode = 11, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813FFFC },  /* BG2 */
    { .layer = 31, .scrollMode = 11, .control = 0x1f48, .pixelWidth = 384, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814010C },  /* BG3 */
};

struct RoomResourceLoad sClockTower09Gfx[] = {
    { sRoomGfx_08119A80, 16, 0, 4 },
    { sRoomGfx_08119A90, 20, 0, 4 },
    { sRoomGfx_08119A98, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sClockTower09Palettes[] = {
    { sRoomPalette_0811BFD8, 1, 17, 4 },
    { sRoomPalette_0811BFD8, 6, 22, 1 },
    { sRoomPalette_0811BFD8, 9, 25, 1 },
    { NULL },
};

struct RoomTransitionPart sClockTower09Exits[] = {
    { .destination = &sClockTower05, .cellX = -1, .cameraY = 256 },
};

struct RoomDefinition sClockTower09 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sClockTower09Layers,
    .graphicsLoads = sClockTower09Gfx,
    .paletteLoads = sClockTower09Palettes,
    .entityRecords = sClockTower09Entities,
    .roomParts = sClockTower09Exits,
    .unk_1C = 0x1,
    .mapX = 35,
    .mapY = 13,
};

/*
 * Room 10: map cell (38, 14), 1 x 2 screens. Enemies: Medusa Head, Lightning
 * Doll, Bomber Armor.
 */
struct RoomBgLayerDefinition sClockTower10Layers[] = {
    { .layer = 27, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0814021C },  /* BG1 */
    { .layer = 22, .scrollMode = 22, .control = 0x5ec0, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814113C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 512 },  /* BG3 */
};

struct RoomResourceLoad sClockTower10Gfx[] = {
    { sRoomGfx_08119A80, 16, 0, 4 },
    { sRoomGfx_08119A90, 20, 0, 4 },
    { sRoomGfx_08119A88, 0, 0, 8 },
    { NULL },
};

struct RoomResourceLoad sClockTower10Palettes[] = {
    { sRoomPalette_0811BFD8, 0, 16, 8 },
    { NULL },
};

struct RoomTransitionPart sClockTower10Exits[] = {
    { .destination = &sClockTower14, .cellX = 1, .cameraY = 256 },
    { .destination = &sClockTower33, .cellX = -1, .cellY = 1, .unk_8 = 0xffd0 },
    { .destination = &sClockTower16, .cellX = 1, .cellY = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sClockTower10 = {
    .displayControl = 0x1f01,
    .definitionChainMarker = 0xffff,
    .bgLayers = sClockTower10Layers,
    .graphicsLoads = sClockTower10Gfx,
    .paletteLoads = sClockTower10Palettes,
    .entityRecords = sClockTower10Entities,
    .roomParts = sClockTower10Exits,
    .unk_1C = 0x3,
    .mapX = 38,
    .mapY = 14,
};

/* Room 11: map cell (38, 7), 2 x 1 screens. */
struct RoomBgLayerDefinition sClockTower11Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814032C },  /* BG1 */
    { .layer = 27, .scrollMode = 11, .control = 0x1e48, .pixelWidth = 384, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814043C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sClockTower11Gfx[] = {
    { sRoomGfx_08119A68, 16, 0, 4 },
    { sRoomGfx_08119A70, 20, 0, 4 },
    { sRoomGfx_08119A78, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sClockTower11Palettes[] = {
    { sRoomPalette_0811BFD8, 0, 0, 8 },
    { NULL },
};

struct RoomTransitionPart sClockTower11Exits[] = {
    { .destination = &sClockTower22, .cellX = -1 },
    { .destination = &sClockTower34, .cellX = 2, .unk_8 = 0xffd0 },
};

struct RoomDefinition sClockTower11 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sClockTower11Layers,
    .graphicsLoads = sClockTower11Gfx,
    .paletteLoads = sClockTower11Palettes,
    .entityRecords = sClockTower11Entities,
    .roomParts = sClockTower11Exits,
    .unk_1C = 0x2,
    .mapX = 38,
    .mapY = 7,
};

/*
 * Room 12: map cell (38, 10), 1 x 2 screens. Enemies: Medusa Head, Lightning
 * Doll.
 */
struct RoomBgLayerDefinition sClockTower12Layers[] = {
    { .layer = 27, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0814054C },  /* BG1 */
    { .layer = 22, .scrollMode = 22, .control = 0x5ec0, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814113C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 512 },  /* BG3 */
};

struct RoomResourceLoad sClockTower12Gfx[] = {
    { sRoomGfx_08119A80, 16, 0, 4 },
    { sRoomGfx_08119A90, 20, 0, 4 },
    { sRoomGfx_08119A88, 0, 0, 8 },
    { NULL },
};

struct RoomResourceLoad sClockTower12Palettes[] = {
    { sRoomPalette_0811BFD8, 0, 16, 8 },
    { NULL },
};

struct RoomTransitionPart sClockTower12Exits[] = {
    { .destination = &sClockTower25, .cellX = -1, .cameraY = 256 },
    { .destination = &sClockTower30, .cellX = -1, .cellY = 1, .unk_8 = 0xffd0 },
    { .destination = &sClockTower15, .cellX = 1, .cellY = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sClockTower12 = {
    .displayControl = 0x1f01,
    .definitionChainMarker = 0xffff,
    .bgLayers = sClockTower12Layers,
    .graphicsLoads = sClockTower12Gfx,
    .paletteLoads = sClockTower12Palettes,
    .entityRecords = sClockTower12Entities,
    .roomParts = sClockTower12Exits,
    .unk_1C = 0x3,
    .mapX = 38,
    .mapY = 10,
};

/* Room 13: map cell (38, 12), 1 x 2 screens. Enemies: Medusa Head, Harpy. */
struct RoomBgLayerDefinition sClockTower13Layers[] = {
    { .layer = 27, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0814065C },  /* BG1 */
    { .layer = 22, .scrollMode = 22, .control = 0x5ec0, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814113C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 512 },  /* BG3 */
};

struct RoomResourceLoad sClockTower13Gfx[] = {
    { sRoomGfx_08119A80, 16, 0, 4 },
    { sRoomGfx_08119A90, 20, 0, 4 },
    { sRoomGfx_08119A88, 0, 0, 8 },
    { NULL },
};

struct RoomResourceLoad sClockTower13Palettes[] = {
    { sRoomPalette_0811BFD8, 0, 16, 8 },
    { NULL },
};

struct RoomTransitionPart sClockTower13Exits[] = {
    { .destination = &sClockTower08, .cellX = -1, .unk_8 = 0xffd0, .cameraX = 528 },
    { .destination = &sClockTower32, .cellX = 1, .unk_8 = 0xffd0 },
    { .destination = &sClockTower14, .cellX = 1, .cellY = 1 },
};

struct RoomDefinition sClockTower13 = {
    .displayControl = 0x1f01,
    .definitionChainMarker = 0xffff,
    .bgLayers = sClockTower13Layers,
    .graphicsLoads = sClockTower13Gfx,
    .paletteLoads = sClockTower13Palettes,
    .entityRecords = sClockTower13Entities,
    .roomParts = sClockTower13Exits,
    .unk_1C = 0x3,
    .mapX = 38,
    .mapY = 12,
};

/*
 * Room 14: map cell (39, 13), 1 x 2 screens. Enemies: Gremlin, Lightning
 * Doll, Valkyrie.
 */
struct RoomBgLayerDefinition sClockTower14Layers[] = {
    { .layer = 27, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0814076C },  /* BG1 */
    { .layer = 22, .scrollMode = 22, .control = 0x5ec0, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814113C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 512 },  /* BG3 */
};

struct RoomResourceLoad sClockTower14Gfx[] = {
    { sRoomGfx_08119A80, 16, 0, 4 },
    { sRoomGfx_08119A90, 20, 0, 4 },
    { sRoomGfx_08119A88, 0, 0, 8 },
    { NULL },
};

struct RoomResourceLoad sClockTower14Palettes[] = {
    { sRoomPalette_0811BFD8, 0, 16, 8 },
    { NULL },
};

struct RoomTransitionPart sClockTower14Exits[] = {
    { .destination = &sClockTower13, .cellX = -1, .cameraY = 256 },
    { .destination = &sClockTower10, .cellX = -1, .cellY = 1 },
};

struct RoomDefinition sClockTower14 = {
    .displayControl = 0x1f01,
    .definitionChainMarker = 0xffff,
    .bgLayers = sClockTower14Layers,
    .graphicsLoads = sClockTower14Gfx,
    .paletteLoads = sClockTower14Palettes,
    .entityRecords = sClockTower14Entities,
    .roomParts = sClockTower14Exits,
    .unk_1C = 0x2,
    .mapX = 39,
    .mapY = 13,
};

/* Room 15: map cell (39, 11), 1 x 1 screen. Save room. */
struct RoomBgLayerDefinition sClockTower15Layers[] = {
    { .layer = 22, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D17C },  /* BG1 */
    { .layer = 27, .scrollMode = 35, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D20C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D29C },  /* BG3 */
};

struct RoomResourceLoad sClockTower15Gfx[] = {
    { sRoomGfx_08119870, 16, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sClockTower15Palettes[] = {
    { sRoomPalette_08119C10, 0, 0, 6 },
    { NULL },
};

struct RoomTransitionPart sClockTower15Exits[] = {
    { .destination = &sClockTower12, .cellX = -1, .cameraY = 256 },
};

struct RoomDefinition sClockTower15 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sClockTower15Layers,
    .graphicsLoads = sClockTower15Gfx,
    .paletteLoads = sClockTower15Palettes,
    .entityRecords = sCorridor14Entities,
    .roomParts = sClockTower15Exits,
    .unk_1C = 0x1,
    .mapX = 39,
    .mapY = 11,
};

/* Room 16: map cell (39, 15), 1 x 1 screen. Warp room. */
struct RoomBgLayerDefinition sClockTower16Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D32C },  /* BG1 */
    { .layer = 27, .scrollMode = 36, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D3BC },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D44C },  /* BG3 */
};

struct RoomResourceLoad sClockTower16Gfx[] = {
    { sRoomGfx_08119878, 16, 0, 4 },
    { sRoomGfx_08119880, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sClockTower16Palettes[] = {
    { sWarpRoomPalette, 0, 0, 10 },
    { NULL },
};

struct RoomTransitionPart sClockTower16Exits[] = {
    { .destination = &sClockTower10, .cellX = -1, .cameraY = 256 },
};

struct RoomDefinition sClockTower16 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sClockTower16Layers,
    .graphicsLoads = sClockTower16Gfx,
    .paletteLoads = sClockTower16Palettes,
    .entityRecords = sCorridor01Entities,
    .roomParts = sClockTower16Exits,
    .unk_1C = 0x1,
    .blendControl = 0x1a44,
    .mapX = 39,
    .mapY = 15,
};

/* Room 17: map cell (34, 5), 1 x 1 screen. Items: Yellow soul 2. */
struct RoomBgLayerDefinition sClockTower17Layers[] = {
    { .layer = 22, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_081407FC },  /* BG1 */
    { .layer = 27, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814088C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814091C },  /* BG3 */
};

struct RoomResourceLoad sClockTower17Gfx[] = {
    { sRoomGfx_08119AA0, 16, 0, 4 },
    { sRoomGfx_08119AA8, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sClockTower17Palettes[] = {
    { sRoomPalette_0811BFD8, 0, 32, 1 },
    { sRoomPalette_0811BFD8, 4, 4, 1 },
    { sRoomPalette_0811BFD8, 6, 6, 1 },
    { NULL },
};

struct RoomTransitionPart sClockTower17Exits[] = {
    { .destination = &sClockTower07, .cellX = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sClockTower17 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sClockTower17Layers,
    .graphicsLoads = sClockTower17Gfx,
    .paletteLoads = sClockTower17Palettes,
    .entityRecords = sClockTower17Entities,
    .roomParts = sClockTower17Exits,
    .unk_1C = 0x1,
    .mapX = 34,
    .mapY = 5,
};

/* Room 18: map cell (35, 6), 2 x 1 screens. Enemies: Great Armor. */
struct RoomBgLayerDefinition sClockTower18Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_08140A2C },  /* BG1 */
    { .layer = 27, .scrollMode = 11, .control = 0x1e48, .pixelWidth = 352, .pixelHeight = 256, .dimensions = &sRoomBgMap_08140B3C },  /* BG2 */
    { .layer = 31, .scrollMode = 11, .control = 0x1f48, .pixelWidth = 288, .pixelHeight = 256, .dimensions = &sRoomBgMap_08140C4C },  /* BG3 */
};

struct RoomResourceLoad sClockTower18Gfx[] = {
    { sRoomGfx_08119A68, 16, 0, 4 },
    { sRoomGfx_08119A70, 20, 0, 4 },
    { sRoomGfx_08119A78, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sClockTower18Palettes[] = {
    { sRoomPalette_0811BFD8, 0, 0, 8 },
    { NULL },
};

struct RoomTransitionPart sClockTower18Exits[] = {
    { .destination = &sClockTower20, .cellY = 1, .entryXOffset = 65520, .unk_8 = 0xffd0 },
    { .destination = &sClockTower19, .cellX = 2, .cameraY = 256 },
};

struct RoomDefinition sClockTower18 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sClockTower18Layers,
    .graphicsLoads = sClockTower18Gfx,
    .paletteLoads = sClockTower18Palettes,
    .entityRecords = sClockTower18Entities,
    .roomParts = sClockTower18Exits,
    .unk_1C = 0x2,
    .mapX = 35,
    .mapY = 6,
};

/*
 * Room 19: map cell (37, 5), 1 x 2 screens. Enemies: Harpy. Items: Deaths
 * Sickle (hard mode).
 */
struct RoomBgLayerDefinition sClockTower19Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_08140D5C },  /* BG1 */
    { .layer = 27, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08140DEC },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 512 },  /* BG3 */
};

struct RoomResourceLoad sClockTower19Gfx[] = {
    { sRoomGfx_08119A68, 16, 0, 4 },
    { sRoomGfx_08119A70, 20, 0, 4 },
    { sRoomGfx_08119A78, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sClockTower19Palettes[] = {
    { sRoomPalette_0811BFD8, 0, 0, 8 },
    { NULL },
};

struct RoomTransitionPart sClockTower19Exits[] = {
    { .destination = &sClockTower07, .cellX = -1, .unk_8 = 0xffd0, .cameraX = 272 },
    { .destination = &sClockTower31, .cellX = 1, .unk_8 = 0xffd0 },
    { .destination = &sClockTower18, .cellX = -1, .cellY = 1, .unk_8 = 0xffd0, .cameraX = 272 },
};

struct RoomDefinition sClockTower19 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sClockTower19Layers,
    .graphicsLoads = sClockTower19Gfx,
    .paletteLoads = sClockTower19Palettes,
    .entityRecords = sClockTower19Entities,
    .roomParts = sClockTower19Exits,
    .unk_1C = 0x3,
    .mapX = 37,
    .mapY = 5,
};

/* Room 20: map cell (35, 7), 1 x 1 screen. Enemies: Lightning Doll. */
struct RoomBgLayerDefinition sClockTower20Layers[] = {
    { .layer = 22, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08140E7C },  /* BG1 */
    { .layer = 27, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08140F0C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08140F9C },  /* BG3 */
};

struct RoomResourceLoad sClockTower20Gfx[] = {
    { sRoomGfx_08119A80, 16, 0, 4 },
    { sRoomGfx_08119A90, 20, 0, 4 },
    { sRoomGfx_08119A98, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sClockTower20Palettes[] = {
    { sRoomPalette_0811BFD8, 1, 17, 4 },
    { sRoomPalette_0811BFD8, 6, 22, 1 },
    { sRoomPalette_0811BFD8, 9, 25, 1 },
    { NULL },
};

struct RoomTransitionPart sClockTower20Exits[] = {
    { .destination = &sClockTower18, .cellY = -1, .cameraX = 16 },
    { .destination = &sClockTower00, .cellX = -1, .unk_8 = 0xffd0, .cameraX = 272 },
    { .destination = &sClockTower21, .cellX = 1 },
};

struct RoomDefinition sClockTower20 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sClockTower20Layers,
    .graphicsLoads = sClockTower20Gfx,
    .paletteLoads = sClockTower20Palettes,
    .entityRecords = sClockTower20Entities,
    .roomParts = sClockTower20Exits,
    .unk_1C = 0x3,
    .mapX = 35,
    .mapY = 7,
};

/*
 * Room 21: map cell (36, 7), 1 x 2 screens. Enemies: Medusa Head, Lightning
 * Doll. Items: gold.
 */
struct RoomBgLayerDefinition sClockTower21Layers[] = {
    { .layer = 27, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_081410AC },  /* BG1 */
    { .layer = 22, .scrollMode = 22, .control = 0x5ec0, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814113C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 512 },  /* BG3 */
};

struct RoomResourceLoad sClockTower21Gfx[] = {
    { sRoomGfx_08119A80, 16, 0, 4 },
    { sRoomGfx_08119A90, 20, 0, 4 },
    { sRoomGfx_08119A88, 0, 0, 8 },
    { NULL },
};

struct RoomResourceLoad sClockTower21Palettes[] = {
    { sRoomPalette_0811BFD8, 0, 16, 8 },
    { NULL },
};

struct RoomTransitionPart sClockTower21Exits[] = {
    { .destination = &sClockTower20, .cellX = -1, .unk_8 = 0xffd0 },
    { .destination = &sClockTower23, .cellX = -1, .cellY = 1 },
};

struct RoomDefinition sClockTower21 = {
    .displayControl = 0x1f01,
    .definitionChainMarker = 0xffff,
    .bgLayers = sClockTower21Layers,
    .graphicsLoads = sClockTower21Gfx,
    .paletteLoads = sClockTower21Palettes,
    .entityRecords = sClockTower21Entities,
    .roomParts = sClockTower21Exits,
    .unk_1C = 0x2,
    .mapX = 36,
    .mapY = 7,
};

/* Room 22: map cell (37, 7), 1 x 2 screens. */
struct RoomBgLayerDefinition sClockTower22Layers[] = {
    { .layer = 27, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0814124C },  /* BG1 */
    { .layer = 22, .scrollMode = 22, .control = 0x5ec0, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814113C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 512 },  /* BG3 */
};

struct RoomResourceLoad sClockTower22Gfx[] = {
    { sRoomGfx_08119A80, 16, 0, 4 },
    { sRoomGfx_08119A90, 20, 0, 4 },
    { sRoomGfx_08119A88, 0, 0, 8 },
    { NULL },
};

struct RoomResourceLoad sClockTower22Palettes[] = {
    { sRoomPalette_0811BFD8, 0, 16, 8 },
    { NULL },
};

struct RoomTransitionPart sClockTower22Exits[] = {
    { .destination = &sClockTower11, .cellX = 1, .unk_8 = 0xffd0 },
    { .destination = &sClockTower25, .cellY = 2 },
};

struct RoomDefinition sClockTower22 = {
    .displayControl = 0x1f01,
    .definitionChainMarker = 0xffff,
    .bgLayers = sClockTower22Layers,
    .graphicsLoads = sClockTower22Gfx,
    .paletteLoads = sClockTower22Palettes,
    .entityRecords = sClockTower22Entities,
    .roomParts = sClockTower22Exits,
    .unk_1C = 0x2,
    .mapX = 37,
    .mapY = 7,
};

/*
 * Room 23: map cell (35, 8), 1 x 2 screens. Enemies: Medusa Head, Gremlin,
 * Valkyrie. Items: Deaths Robe (hard mode).
 */
struct RoomBgLayerDefinition sClockTower23Layers[] = {
    { .layer = 27, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0814135C },  /* BG1 */
    { .layer = 22, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 512 },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 512 },  /* BG3 */
};

struct RoomResourceLoad sClockTower23Gfx[] = {
    { sRoomGfx_08119A80, 16, 0, 4 },
    { sRoomGfx_08119A90, 20, 0, 4 },
    { sRoomGfx_08119A88, 0, 0, 8 },
    { NULL },
};

struct RoomResourceLoad sClockTower23Palettes[] = {
    { sRoomPalette_0811BFD8, 0, 16, 8 },
    { NULL },
};

struct RoomTransitionPart sClockTower23Exits[] = {
    { .destination = &sClockTower21, .cellX = 1, .cameraY = 256 },
    { .destination = &sClockTower24, .cellX = 1, .cellY = 1 },
};

struct RoomDefinition sClockTower23 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sClockTower23Layers,
    .graphicsLoads = sClockTower23Gfx,
    .paletteLoads = sClockTower23Palettes,
    .entityRecords = sClockTower23Entities,
    .roomParts = sClockTower23Exits,
    .unk_1C = 0x2,
    .mapX = 35,
    .mapY = 8,
};

/* Room 24: map cell (36, 9), 1 x 2 screens. Enemies: Harpy, Lightning Doll. */
struct RoomBgLayerDefinition sClockTower24Layers[] = {
    { .layer = 27, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0814146C },  /* BG1 */
    { .layer = 22, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 512 },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 512 },  /* BG3 */
};

struct RoomResourceLoad sClockTower24Gfx[] = {
    { sRoomGfx_08119A80, 16, 0, 4 },
    { sRoomGfx_08119A90, 20, 0, 4 },
    { sRoomGfx_08119A88, 0, 0, 8 },
    { NULL },
};

struct RoomResourceLoad sClockTower24Palettes[] = {
    { sRoomPalette_0811BFD8, 0, 16, 8 },
    { NULL },
};

struct RoomTransitionPart sClockTower24Exits[] = {
    { .destination = &sClockTower23, .cellX = -1, .cameraY = 256 },
    { .destination = &sClockTower26, .cellX = -1, .cellY = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sClockTower24 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sClockTower24Layers,
    .graphicsLoads = sClockTower24Gfx,
    .paletteLoads = sClockTower24Palettes,
    .entityRecords = sClockTower24Entities,
    .roomParts = sClockTower24Exits,
    .unk_1C = 0x2,
    .mapX = 36,
    .mapY = 9,
};

/* Room 25: map cell (37, 9), 1 x 2 screens. Enemies: Lightning Doll, Golem. */
struct RoomBgLayerDefinition sClockTower25Layers[] = {
    { .layer = 27, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0814157C },  /* BG1 */
    { .layer = 22, .scrollMode = 22, .control = 0x5ec0, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814113C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 512 },  /* BG3 */
};

struct RoomResourceLoad sClockTower25Gfx[] = {
    { sRoomGfx_08119A80, 16, 0, 4 },
    { sRoomGfx_08119A90, 20, 0, 4 },
    { sRoomGfx_08119A88, 0, 0, 8 },
    { NULL },
};

struct RoomResourceLoad sClockTower25Palettes[] = {
    { sRoomPalette_0811BFD8, 0, 16, 8 },
    { NULL },
};

struct RoomTransitionPart sClockTower25Exits[] = {
    { .destination = &sClockTower22, .cellY = -1, .unk_8 = 0x30, .cameraY = 256 },
    { .destination = &sClockTower12, .cellX = 1, .cellY = 1 },
};

struct RoomDefinition sClockTower25 = {
    .displayControl = 0x1f01,
    .definitionChainMarker = 0xffff,
    .bgLayers = sClockTower25Layers,
    .graphicsLoads = sClockTower25Gfx,
    .paletteLoads = sClockTower25Palettes,
    .entityRecords = sClockTower25Entities,
    .roomParts = sClockTower25Exits,
    .unk_1C = 0x2,
    .mapX = 37,
    .mapY = 9,
};

/* Room 26: map cell (35, 10), 1 x 1 screen. Enemies: Bomber Armor. */
struct RoomBgLayerDefinition sClockTower26Layers[] = {
    { .layer = 22, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814169C },  /* BG1 */
    { .layer = 6, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814160C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814172C },  /* BG3 */
};

struct RoomResourceLoad sClockTower26Gfx[] = {
    { sRoomGfx_08119A80, 16, 0, 4 },
    { sRoomGfx_08119A90, 20, 0, 4 },
    { sRoomGfx_08119A98, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sClockTower26Palettes[] = {
    { sRoomPalette_0811BFD8, 1, 17, 4 },
    { sRoomPalette_0811BFD8, 6, 22, 1 },
    { sRoomPalette_0811BFD8, 9, 25, 1 },
    { NULL },
};

struct RoomTransitionPart sClockTower26Exits[] = {
    { .destination = &sClockTower04, .cellX = -1 },
    { .destination = &sClockTower24, .cellX = 1, .cameraY = 256 },
};

struct RoomDefinition sClockTower26 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sClockTower26Layers,
    .graphicsLoads = sClockTower26Gfx,
    .paletteLoads = sClockTower26Palettes,
    .entityRecords = sClockTower26Entities,
    .roomParts = sClockTower26Exits,
    .unk_1C = 0x2,
    .blendControl = 0x1a44,
    .mapX = 35,
    .mapY = 10,
};

/*
 * Room 27: map cell (33, 11), 1 x 1 screen. Enemies: Lightning Doll. Items:
 * Mystletain.
 */
struct RoomBgLayerDefinition sClockTower27Layers[] = {
    { .layer = 22, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_081417BC },  /* BG1 */
    { .layer = 27, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814184C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814091C },  /* BG3 */
};

struct RoomResourceLoad sClockTower27Gfx[] = {
    { sRoomGfx_08119AA0, 16, 0, 4 },
    { sRoomGfx_08119AA8, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sClockTower27Palettes[] = {
    { sRoomPalette_0811BFD8, 0, 32, 1 },
    { sRoomPalette_0811BFD8, 4, 4, 1 },
    { sRoomPalette_0811BFD8, 6, 6, 1 },
    { NULL },
};

struct RoomTransitionPart sClockTower27Exits[] = {
    { .destination = &sClockTower04, .cellX = 1, .cameraY = 256 },
};

struct RoomDefinition sClockTower27 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sClockTower27Layers,
    .graphicsLoads = sClockTower27Gfx,
    .paletteLoads = sClockTower27Palettes,
    .entityRecords = sClockTower27Entities,
    .roomParts = sClockTower27Exits,
    .unk_1C = 0x1,
    .mapX = 33,
    .mapY = 11,
};

/* Room 28: map cell (35, 11), 1 x 1 screen. Enemies: Bomber Armor. */
struct RoomBgLayerDefinition sClockTower28Layers[] = {
    { .layer = 22, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814196C },  /* BG1 */
    { .layer = 6, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_081418DC },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_081419FC },  /* BG3 */
};

struct RoomResourceLoad sClockTower28Gfx[] = {
    { sRoomGfx_08119A80, 16, 0, 4 },
    { sRoomGfx_08119A90, 20, 0, 4 },
    { sRoomGfx_08119A98, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sClockTower28Palettes[] = {
    { sRoomPalette_0811BFD8, 1, 17, 4 },
    { sRoomPalette_0811BFD8, 6, 22, 1 },
    { sRoomPalette_0811BFD8, 9, 25, 1 },
    { NULL },
};

struct RoomTransitionPart sClockTower28Exits[] = {
    { .destination = &sClockTower04, .cellX = -1, .cameraY = 256 },
    { .destination = &sClockTower29, .cellX = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sClockTower28 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sClockTower28Layers,
    .graphicsLoads = sClockTower28Gfx,
    .paletteLoads = sClockTower28Palettes,
    .entityRecords = sClockTower28Entities,
    .roomParts = sClockTower28Exits,
    .unk_1C = 0x2,
    .blendControl = 0x1a44,
    .mapX = 35,
    .mapY = 11,
};

/* Room 29: map cell (36, 11), 1 x 1 screen. */
struct RoomBgLayerDefinition sClockTower29Layers[] = {
    { .layer = 22, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08141B1C },  /* BG1 */
    { .layer = 6, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08141A8C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08141BAC },  /* BG3 */
};

struct RoomResourceLoad sClockTower29Gfx[] = {
    { sRoomGfx_08119A80, 16, 0, 4 },
    { sRoomGfx_08119A90, 20, 0, 4 },
    { sRoomGfx_08119A98, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sClockTower29Palettes[] = {
    { sRoomPalette_0811BFD8, 1, 17, 4 },
    { sRoomPalette_0811BFD8, 6, 22, 1 },
    { sRoomPalette_0811BFD8, 9, 25, 1 },
    { NULL },
};

struct RoomTransitionPart sClockTower29Exits[] = {
    { .destination = &sClockTower28, .cellX = -1, .unk_8 = 0xffd0 },
    { .destination = &sClockTower30, .cellX = 1, .unk_8 = 0xffd0 },
    { .destination = &sClockTower08, .cellY = 1, .unk_8 = 0xffd0, .cameraX = 272 },
};

struct RoomDefinition sClockTower29 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sClockTower29Layers,
    .graphicsLoads = sClockTower29Gfx,
    .paletteLoads = sClockTower29Palettes,
    .entityRecords = sClockTower29Entities,
    .roomParts = sClockTower29Exits,
    .unk_1C = 0x3,
    .blendControl = 0x1a44,
    .mapX = 36,
    .mapY = 11,
};

/* Room 30: map cell (37, 11), 1 x 1 screen. */
struct RoomBgLayerDefinition sClockTower30Layers[] = {
    { .layer = 22, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08141C3C },  /* BG1 */
    { .layer = 27, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08141CCC },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sClockTower30Gfx[] = {
    { sRoomGfx_08119A80, 16, 0, 4 },
    { sRoomGfx_08119A90, 20, 0, 4 },
    { sRoomGfx_08119A98, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sClockTower30Palettes[] = {
    { sRoomPalette_0811BFD8, 1, 17, 4 },
    { sRoomPalette_0811BFD8, 6, 22, 1 },
    { sRoomPalette_0811BFD8, 9, 25, 1 },
    { NULL },
};

struct RoomTransitionPart sClockTower30Exits[] = {
    { .destination = &sClockTower29, .cellX = -1, .unk_8 = 0xffd0 },
    { .destination = &sClockTower12, .cellX = 1, .cameraY = 256 },
};

struct RoomDefinition sClockTower30 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sClockTower30Layers,
    .graphicsLoads = sClockTower30Gfx,
    .paletteLoads = sClockTower30Palettes,
    .entityRecords = sClockTower30Entities,
    .roomParts = sClockTower30Exits,
    .unk_1C = 0x2,
    .mapX = 37,
    .mapY = 11,
};

/* Room 31: map cell (38, 5), 1 x 1 screen. Save room. */
struct RoomBgLayerDefinition sClockTower31Layers[] = {
    { .layer = 22, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D17C },  /* BG1 */
    { .layer = 27, .scrollMode = 35, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D20C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D29C },  /* BG3 */
};

struct RoomResourceLoad sClockTower31Gfx[] = {
    { sRoomGfx_08119870, 16, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sClockTower31Palettes[] = {
    { sRoomPalette_08119C10, 0, 0, 6 },
    { NULL },
};

struct RoomTransitionPart sClockTower31Exits[] = {
    { .destination = &sClockTower19, .cellX = -1 },
};

struct RoomDefinition sClockTower31 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sClockTower31Layers,
    .graphicsLoads = sClockTower31Gfx,
    .paletteLoads = sClockTower31Palettes,
    .entityRecords = sCorridor14Entities,
    .roomParts = sClockTower31Exits,
    .unk_1C = 0x1,
    .mapX = 38,
    .mapY = 5,
};

/* Room 32: map cell (39, 12), 1 x 1 screen. Enemies: Lightning Doll. */
struct RoomBgLayerDefinition sClockTower32Layers[] = {
    { .layer = 22, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08141D5C },  /* BG1 */
    { .layer = 27, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08141DEC },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08141E7C },  /* BG3 */
};

struct RoomResourceLoad sClockTower32Gfx[] = {
    { sRoomGfx_08119AA0, 16, 0, 4 },
    { sRoomGfx_08119AA8, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sClockTower32Palettes[] = {
    { sRoomPalette_0811BFD8, 0, 32, 1 },
    { sRoomPalette_0811BFD8, 4, 4, 1 },
    { sRoomPalette_0811BFD8, 6, 6, 1 },
    { NULL },
};

struct RoomTransitionPart sClockTower32Exits[] = {
    { .destination = &sClockTower13, .cellX = -1 },
};

struct RoomDefinition sClockTower32 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sClockTower32Layers,
    .graphicsLoads = sClockTower32Gfx,
    .paletteLoads = sClockTower32Palettes,
    .entityRecords = sClockTower32Entities,
    .roomParts = sClockTower32Exits,
    .unk_1C = 0x1,
    .mapX = 39,
    .mapY = 12,
};

/* Room 33: map cell (37, 15), 1 x 1 screen. Enemies: Needles. */
struct RoomBgLayerDefinition sClockTower33Layers[] = {
    { .layer = 22, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08141F9C },  /* BG1 */
    { .layer = 6, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08141F0C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814202C },  /* BG3 */
};

struct RoomResourceLoad sClockTower33Gfx[] = {
    { sRoomGfx_08119A80, 16, 0, 4 },
    { sRoomGfx_08119A90, 20, 0, 4 },
    { sRoomGfx_08119A98, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sClockTower33Palettes[] = {
    { sRoomPalette_0811BFD8, 1, 17, 4 },
    { sRoomPalette_0811BFD8, 6, 22, 1 },
    { sRoomPalette_0811BFD8, 9, 25, 1 },
    { NULL },
};

struct RoomTransitionPart sClockTower33Exits[] = {
    { .destination = &sCorridor30, .cellX = -1, .unk_8 = 0xffd0 },
    { .destination = &sClockTower10, .cellX = 1, .cameraY = 256 },
};

struct RoomDefinition sClockTower33 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sClockTower33Layers,
    .graphicsLoads = sClockTower33Gfx,
    .paletteLoads = sClockTower33Palettes,
    .entityRecords = sClockTower33Entities,
    .roomParts = sClockTower33Exits,
    .unk_1C = 0x2,
    .blendControl = 0x1a44,
    .mapX = 37,
    .mapY = 15,
};

/* Room 34: map cell (40, 7), 1 x 1 screen. Transition room. */
struct RoomBgLayerDefinition sClockTower34Layers[] = {
    { .layer = 6, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D4DC },  /* BG1 */
    { .layer = 22, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D56C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D5FC },  /* BG3 */
};

struct RoomResourceLoad sClockTower34Gfx[] = {
    { sRoomGfx_08119888, 16, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sClockTower34Palettes[] = {
    { sRoomPalette_08119F58, 0, 0, 4 },
    { NULL },
};

struct RoomTransitionPart sClockTower34Exits[] = {
    { .destination = &sClockTower11, .cellX = -1, .unk_8 = 0xffd0, .cameraX = 272 },
    { .destination = &sGarden10, .cellX = 1, .cameraY = 256 },
};

struct RoomDefinition sClockTower34 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sClockTower34Layers,
    .graphicsLoads = sClockTower34Gfx,
    .paletteLoads = sClockTower34Palettes,
    .entityRecords = sClockTower34Entities,
    .roomParts = sClockTower34Exits,
    .unk_1C = 0x2,
    .mapX = 40,
    .mapY = 7,
};

struct RoomEntityRecord sClockTower00Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x1a },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x1b },
    { .x = 8, .y = 160, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT },
    { .x = 80, .y = 128, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 192, .y = 111, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_HARPY },
    { .x = 208, .y = 128, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 256, .y = 176, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SIREN },
    { .x = 320, .y = 111, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_HARPY },
    { .x = 336, .y = 128, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sClockTower01Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x1b },
    { .x = 68, .y = 127, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_LIGHTNING_DOLL },
    { .x = 96, .y = 159, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_LIGHTNING_DOLL },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sClockTower02Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x1c },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x22 },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x23 },
    { .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MEDUSA_HEAD, .flags = 0x1, .spawnParam0 = 0x3, .spawnParam1 = 0x2 },
    { .x = 128, .y = 152, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0xe },
    { .x = 120, .y = 440, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0xe },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sClockTower03Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x1b },
    { .x = 72, .y = 184, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_ARMOR, .spawnParam0 = 0x35, .spawnParam1 = ITEM_ID_PITCH_BLACK_SUIT - ITEM_ID_FIRST_ARMOR },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sClockTower04Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x1c },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x22 },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x23 },
    { .x = 80, .y = 96, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_HARPY },
    { .x = 208, .y = 127, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x9 },
    { .x = 40, .y = 159, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x9 },
    { .x = 48, .y = 191, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_LIGHTNING_DOLL },
    { .x = 183, .y = 255, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x9 },
    { .x = 16, .y = 392, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_BLOCK, .flags = 0x1, .spawnParam0 = 0x2, .spawnParam1 = 0x27 },
    { .x = 96, .y = 288, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROTATING_PLATFORM, .flags = 0x1, .spawnParam0 = 0x7 },
    { .x = 208, .y = 383, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x9 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sClockTower05Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x1c },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x22 },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x23 },
    { .x = 120, .y = 96, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_HARPY },
    { .x = 208, .y = 127, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x9 },
    { .x = 199, .y = 255, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x9 },
    { .x = 176, .y = 256, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_HARPY },
    { .x = 199, .y = 383, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x9 },
    { .x = 128, .y = 374, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROTATING_PLATFORM, .flags = 0x1, .spawnParam0 = 0x8 },
    { .x = 120, .y = 447, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BOMBER_ARMOR, .spawnParam0 = 0x3 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sClockTower06Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x1c },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x22 },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x23 },
    { .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MEDUSA_HEAD, .flags = 0x1, .spawnParam0 = 0x3, .spawnParam1 = 0x3 },
    { .x = 215, .y = 95, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x9, .spawnParam1 = 0x1 },
    { .x = 200, .y = 127, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_LIGHTNING_DOLL },
    { .x = 176, .y = 136, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_VALKYRIE },
    { .x = 48, .y = 216, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_HORIZONTAL_PLATFORM, .flags = 0x1, .spawnParam0 = 0xa0, .spawnParam1 = 0x3 },
    { .x = 160, .y = 272, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_HORIZONTAL_PLATFORM, .flags = 0x1, .spawnParam0 = 0x60, .spawnParam1 = 0x3 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sClockTower07Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x1a },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x1b },
    { .x = 8, .y = 160, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BOSS_DOOR, .spawnParam0 = 0x1, .spawnParam1 = 0x1 },
    { .x = 256, .y = 128, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_DEATH, .spawnParam0 = 0x1 },
    { .x = 504, .y = 160, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BOSS_DOOR, .spawnParam0 = 0x1, .spawnParam1 = 0x1 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sClockTower08Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x26 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x27 },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x28 },
    { .x = 112, .y = 191, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0xe, .spawnParam1 = 0x1 },
    { .x = 144, .y = 144, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_DEVIL },
    { .x = 256, .y = 183, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_NEEDLES },
    { .x = 296, .y = 183, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_NEEDLES },
    { .x = 336, .y = 183, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_NEEDLES },
    { .x = 376, .y = 183, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_NEEDLES },
    { .x = 464, .y = 183, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_NEEDLES },
    { .x = 504, .y = 183, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_NEEDLES },
    { .x = 656, .y = 183, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0xe, .spawnParam1 = 0x1 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sClockTower09Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x24 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MEDUSA_HEAD, .flags = 0x1, .spawnParam0 = 0x2, .spawnParam1 = 0x2 },
    { .x = 128, .y = 80, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_PENDULUM_PLATFORM, .flags = 0x1, .spawnParam1 = 0x5 },
    { .x = 256, .y = 80, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_PENDULUM_PLATFORM, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x6 },
    { .x = 384, .y = 80, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_PENDULUM_PLATFORM, .flags = 0x1, .spawnParam1 = 0x4 },
    { .x = 512, .y = 80, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_PENDULUM_PLATFORM, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x5 },
    { .x = 640, .y = 80, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_PENDULUM_PLATFORM, .flags = 0x1, .spawnParam1 = 0x6 },
    { .x = 720, .y = 120, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_WEAPON, .spawnParam0 = 0x1f, .spawnParam1 = ITEM_ID_BURTGANG - ITEM_ID_FIRST_WEAPON },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sClockTower10Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x1c },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x22 },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x23 },
    { .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MEDUSA_HEAD, .flags = 0x1, .spawnParam0 = 0x3, .spawnParam1 = 0x3 },
    { .x = 40, .y = 159, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x9 },
    { .x = 48, .y = 191, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_LIGHTNING_DOLL },
    { .x = 183, .y = 255, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x9 },
    { .x = 96, .y = 288, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROTATING_PLATFORM, .flags = 0x1, .spawnParam0 = 0x5 },
    { .x = 120, .y = 415, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BOMBER_ARMOR, .spawnParam0 = 0x4 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sClockTower11Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x1a },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x1b },
    { .x = 176, .y = 128, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 174, .y = 159, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_EVENT_SCENE_CONTROLLER, .spawnParam0 = 0x7 },
    { .x = 280, .y = 111, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_FLAG_SPAWNER, .flags = 0x1, .spawnParam0 = 0x38, .spawnParam1 = 0x24 },
    { .x = 304, .y = 128, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 432, .y = 128, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 504, .y = 160, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sClockTower12Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x1c },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x22 },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x23 },
    { .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MEDUSA_HEAD, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x2 },
    { .x = 208, .y = 88, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x9, .spawnParam1 = 0x1 },
    { .x = 208, .y = 127, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_LIGHTNING_DOLL },
    { .x = 40, .y = 264, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x9 },
    { .x = 128, .y = 288, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROTATING_PLATFORM, .flags = 0x1, .spawnParam0 = 0x2 },
    { .x = 208, .y = 383, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x9 },
    { .x = 224, .y = 383, .spawnIndex = 12, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x9 },
    { .x = 112, .y = 416, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CRUMBLING_PLATFORM, .flags = 0x1 },
    { .x = 144, .y = 416, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CRUMBLING_PLATFORM, .flags = 0x1 },
    { .x = 176, .y = 416, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CRUMBLING_PLATFORM, .flags = 0x1 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sClockTower13Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x1c },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x22 },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x23 },
    { .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MEDUSA_HEAD, .flags = 0x1, .spawnParam0 = 0x3, .spawnParam1 = 0x3 },
    { .x = 199, .y = 127, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x9 },
    { .x = 199, .y = 255, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x9, .spawnParam1 = 0x1 },
    { .x = 192, .y = 272, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_HARPY },
    { .x = 128, .y = 374, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROTATING_PLATFORM, .flags = 0x1, .spawnParam0 = 0x3 },
    { .x = 208, .y = 383, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x9 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sClockTower14Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x1c },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x22 },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x23 },
    { .x = 215, .y = 95, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x9, .spawnParam1 = 0x1 },
    { .x = 144, .y = 96, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GREMLIN },
    { .x = 200, .y = 127, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_LIGHTNING_DOLL },
    { .x = 208, .y = 255, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x9 },
    { .x = 96, .y = 288, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROTATING_PLATFORM, .flags = 0x1, .spawnParam0 = 0x4 },
    { .x = 64, .y = 304, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_VALKYRIE },
    { .x = 80, .y = 416, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CRUMBLING_PLATFORM, .flags = 0x1 },
    { .x = 112, .y = 416, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CRUMBLING_PLATFORM, .flags = 0x1 },
    { .x = 136, .y = 416, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CRUMBLING_PLATFORM, .flags = 0x1, .spawnParam1 = 0x1 },
    { .x = 208, .y = 447, .spawnIndex = 12, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_LIGHTNING_DOLL },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sClockTower17Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x1b },
    { .x = 120, .y = 176, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ROOM_ITEM_SOUL_BASE + SOUL_TYPE_YELLOW, .spawnParam0 = 0x7, .spawnParam1 = 2 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sClockTower18Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x1a },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x1b },
    { .x = 80, .y = 159, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xe, .spawnParam1 = 0x1 },
    { .x = 320, .y = 191, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GREAT_ARMOR },
    { .x = 432, .y = 159, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xe, .spawnParam1 = 0x1 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sClockTower19Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x1a },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x1b },
    { .x = 200, .y = 79, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_HARD_MODE_ITEM, .entityId = ITEM_CATEGORY_WEAPON, .spawnParam0 = 0x2b, .spawnParam1 = ITEM_ID_DEATHS_SICKLE - ITEM_ID_FIRST_WEAPON },
    { .x = 8, .y = 160, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BOSS_DOOR, .spawnParam1 = 0x1 },
    { .x = 96, .y = 256, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_HARPY },
    { .x = 64, .y = 280, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_HARPY },
    { .x = 48, .y = 304, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_HARPY },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sClockTower20Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x24 },
    { .x = 80, .y = 159, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_LIGHTNING_DOLL },
    { .x = 144, .y = 159, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_LIGHTNING_DOLL },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sClockTower21Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x1c },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x22 },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x23 },
    { .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MEDUSA_HEAD, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x3 },
    { .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MEDUSA_HEAD, .flags = 0x1, .spawnParam0 = 0x3, .spawnParam1 = 0x2 },
    { .x = 215, .y = 95, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x9, .spawnParam1 = 0x1 },
    { .x = 200, .y = 127, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_LIGHTNING_DOLL },
    { .x = 199, .y = 255, .spawnIndex = 12, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x9 },
    { .x = 96, .y = 288, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROTATING_PLATFORM, .flags = 0x1, .spawnParam0 = 0x6 },
    { .x = 80, .y = 416, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CRUMBLING_PLATFORM, .flags = 0x1 },
    { .x = 112, .y = 416, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CRUMBLING_PLATFORM, .flags = 0x1 },
    { .x = 136, .y = 416, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CRUMBLING_PLATFORM, .flags = 0x1, .spawnParam1 = 0x1 },
    { .x = 208, .y = 440, .spawnIndex = 13, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_GOLD, .spawnParam0 = 0x97, .spawnParam1 = 6 },
    { .x = 192, .y = 447, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_LIGHTNING_DOLL },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sClockTower22Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x1c },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x22 },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x23 },
    { .x = 40, .y = 144, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x9 },
    { .x = 199, .y = 248, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x9 },
    { .x = 104, .y = 288, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROTATING_PLATFORM, .flags = 0x1 },
    { .x = 40, .y = 376, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x9 },
    { .x = 199, .y = 408, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x9 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sClockTower23Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x1c },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x22 },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x23 },
    { .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MEDUSA_HEAD, .flags = 0x1, .spawnParam0 = 0x3, .spawnParam1 = 0x2 },
    { .x = 80, .y = 120, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GREMLIN },
    { .x = 208, .y = 127, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x9 },
    { .x = 48, .y = 232, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_HORIZONTAL_PLATFORM, .flags = 0x1, .spawnParam0 = 0xa0, .spawnParam1 = 0x3 },
    { .x = 208, .y = 312, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_HARD_MODE_ITEM, .entityId = ITEM_CATEGORY_ARMOR, .spawnParam0 = 0x3c, .spawnParam1 = ITEM_ID_DEATHS_ROBE - ITEM_ID_FIRST_ARMOR },
    { .x = 144, .y = 320, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_VERTICAL_PLATFORM, .flags = 0x1, .spawnParam0 = 0x1a0, .spawnParam1 = 0x3 },
    { .x = 48, .y = 400, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_VALKYRIE },
    { .x = 40, .y = 415, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x9, .spawnParam1 = 0x1 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sClockTower24Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x1c },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x22 },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x23 },
    { .x = 208, .y = 95, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x9, .spawnParam1 = 0x1 },
    { .x = 160, .y = 120, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_HARPY },
    { .x = 200, .y = 127, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_LIGHTNING_DOLL },
    { .x = 183, .y = 255, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x9 },
    { .x = 196, .y = 287, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_LIGHTNING_DOLL },
    { .x = 208, .y = 288, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CRUMBLING_PLATFORM, .flags = 0x1 },
    { .x = 208, .y = 320, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CRUMBLING_PLATFORM, .flags = 0x1 },
    { .x = 160, .y = 328, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_HARPY },
    { .x = 208, .y = 352, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CRUMBLING_PLATFORM, .flags = 0x1 },
    { .x = 40, .y = 383, .spawnIndex = 12, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x9 },
    { .x = 208, .y = 383, .spawnIndex = 13, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x9 },
    { .x = 80, .y = 416, .spawnIndex = 14, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CRUMBLING_PLATFORM, .flags = 0x1 },
    { .x = 112, .y = 416, .spawnIndex = 15, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CRUMBLING_PLATFORM, .flags = 0x1 },
    { .x = 136, .y = 416, .spawnIndex = 16, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CRUMBLING_PLATFORM, .flags = 0x1, .spawnParam1 = 0x1 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sClockTower25Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x1c },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x22 },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x23 },
    { .x = 40, .y = 96, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x9 },
    { .x = 200, .y = 144, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x9 },
    { .x = 208, .y = 255, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_LIGHTNING_DOLL },
    { .x = 40, .y = 272, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x9 },
    { .x = 40, .y = 368, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x9 },
    { .x = 128, .y = 374, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROTATING_PLATFORM, .flags = 0x1, .spawnParam0 = 0x1 },
    { .x = 208, .y = 383, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x9 },
    { .x = 128, .y = 440, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GOLEM },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sClockTower26Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x24 },
    { .x = 119, .y = 159, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BOMBER_ARMOR, .spawnParam0 = 0x6 },
    { .x = 120, .y = 159, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0xe, .spawnParam1 = 0x1 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sClockTower27Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x1b },
    { .x = 56, .y = 127, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_LIGHTNING_DOLL },
    { .x = 120, .y = 120, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_WEAPON, .spawnParam0 = 0x1e, .spawnParam1 = ITEM_ID_MYSTLETAIN - ITEM_ID_FIRST_WEAPON },
    { .x = 104, .y = 159, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_LIGHTNING_DOLL },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sClockTower28Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x24 },
    { .x = 120, .y = 159, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BOMBER_ARMOR, .spawnParam0 = 0x6 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sClockTower29Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x24 },
    { .x = 56, .y = 152, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0xe },
    { .x = 112, .y = 160, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CRUMBLING_PLATFORM, .flags = 0x1 },
    { .x = 184, .y = 152, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0xe },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sClockTower30Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_EVENT_SCENE_CONTROLLER, .flags = 0x1, .spawnParam0 = 0x8 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x24 },
    { .x = 120, .y = 159, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_FLAG_SPAWNER, .flags = 0x1, .spawnParam0 = 0x34, .spawnParam1 = 0x25 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sClockTower32Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x1b },
    { .x = 112, .y = 175, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_LIGHTNING_DOLL },
    { .x = 160, .y = 159, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_LIGHTNING_DOLL },
    { .x = 192, .y = 95, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x8, .spawnParam1 = 0x1 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sClockTower33Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x24 },
    { .x = 8, .y = 160, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT },
    { .x = 68, .y = 151, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_NEEDLES },
    { .x = 96, .y = 152, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_NEEDLES },
    { .x = 152, .y = 150, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_NEEDLES },
    { .x = 166, .y = 151, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_NEEDLES },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sClockTower34Entities[] = {
    ROOM_ENTITY_LIST_END,
};
