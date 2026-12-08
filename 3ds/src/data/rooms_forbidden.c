/*
 * Forbidden Area (AREA_FORBIDDEN): the rooms of sForbiddenRooms and their entity lists.
 * Room names: sForbiddenNN = room NN of the Forbidden Area.
 *
 * Each room: BG layers, graphics and palette loads, transitions (looked up
 * by map cell, no terminator) and then the definition itself, in ROM order.
 * Generated from the ROM (0x08521404-0x08521e50). Zero fields are left out.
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
extern struct RoomBgDimensions sRoomBgMap_08159FFC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815A20C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815A41C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815A4AC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815A53C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815A64C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815A75C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815A86C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815AAFC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815AD8C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815B01C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815B0AC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815B13C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815B1CC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815B4DC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815B7EC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815BAFC;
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
extern struct RoomBgDimensions sRoomBgMap_0815BD3C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815BDCC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815BE5C;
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
extern struct RoomBgDimensions sRoomBgMap_0815C59C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815C9AC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815CDBC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815CECC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815CFDC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815D0EC;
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
extern struct RoomDefinition sForbidden00;
extern struct RoomDefinition sForbidden01;
extern struct RoomDefinition sForbidden02;
extern struct RoomDefinition sForbidden03;
extern struct RoomDefinition sForbidden04;
extern struct RoomDefinition sForbidden05;
extern struct RoomDefinition sForbidden06;
extern struct RoomDefinition sForbidden07;
extern struct RoomDefinition sForbidden08;
extern struct RoomDefinition sForbidden09;
extern struct RoomDefinition sForbidden10;
extern struct RoomDefinition sForbidden11;
extern struct RoomDefinition sReservoir27;
extern struct RoomDefinition sStudy13;
extern struct RoomEntityRecord sForbidden00Entities[];
extern struct RoomEntityRecord sForbidden01Entities[];
extern struct RoomEntityRecord sForbidden02Entities[];
extern struct RoomEntityRecord sForbidden03Entities[];
extern struct RoomEntityRecord sForbidden04Entities[];
extern struct RoomEntityRecord sForbidden05Entities[];
extern struct RoomEntityRecord sForbidden06Entities[];
extern struct RoomEntityRecord sForbidden07Entities[];
extern struct RoomEntityRecord sForbidden08Entities[];
extern struct RoomEntityRecord sForbidden09Entities[];
extern struct RoomEntityRecord sForbidden10Entities[];
extern struct RoomEntityRecord sForbidden11Entities[];
#ifndef AOS_PC
extern u32 sRoomGfx_08119888[];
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
extern u32 sRoomGfx_08119BC0[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119BC8[];
#endif
#ifndef AOS_PC
extern u32 sRoomPalette_08119F58[];
#endif
#ifndef AOS_PC
extern u32 sRoomPalette_0811CF88[];
#endif

/*
 * Room 0: map cell (34, 29), 4 x 1 screens. Enemies: Dryad, Mudman,
 * Werejaguar.
 */
struct RoomBgLayerDefinition sForbidden00Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 1024, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815A20C },  /* BG1 */
    { .layer = 6, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 1024, .pixelHeight = 256, .dimensions = &sRoomBgMap_08159FFC },  /* BG2 */
    { .layer = 31, .scrollMode = 11, .control = 0x1f48, .pixelWidth = 768, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815A41C },  /* BG3 */
};

struct RoomResourceLoad sForbidden00Gfx[] = {
    { sRoomGfx_08119B98, 16, 0, 4 },
    { sRoomGfx_08119BA0, 20, 0, 4 },
    { sRoomGfx_08119BA8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sForbidden00Palettes[] = {
    { sRoomPalette_0811CF88, 0, 16, 9 },
    { NULL },
};

struct RoomTransitionPart sForbidden00Exits[] = {
    { .destination = &sForbidden07, .cellX = -1, .unk_8 = 0xffd0 },
    { .destination = &sForbidden02, .cellX = 4, .cameraY = 256 },
};

struct RoomDefinition sForbidden00 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sForbidden00Layers,
    .graphicsLoads = sForbidden00Gfx,
    .paletteLoads = sForbidden00Palettes,
    .entityRecords = sForbidden00Entities,
    .roomParts = sForbidden00Exits,
    .unk_1C = 0x2,
    .blendControl = 0x1a44,
    .mapX = 34,
    .mapY = 29,
};

/* Room 1: map cell (38, 27), 1 x 1 screen. */
struct RoomBgLayerDefinition sForbidden01Layers[] = {
    { .layer = 22, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815A4AC },  /* BG1 */
    { .layer = 27, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815A53C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sForbidden01Gfx[] = {
    { sRoomGfx_08119B98, 16, 0, 4 },
    { sRoomGfx_08119BA0, 20, 0, 4 },
    { sRoomGfx_08119BA8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sForbidden01Palettes[] = {
    { sRoomPalette_0811CF88, 0, 16, 9 },
    { NULL },
};

struct RoomTransitionPart sForbidden01Exits[] = {
    { .destination = &sStudy13, .cellX = 1, .unk_8 = 0xffd0 },
    { .destination = &sForbidden02, .cellY = 1 },
};

struct RoomDefinition sForbidden01 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sForbidden01Layers,
    .graphicsLoads = sForbidden01Gfx,
    .paletteLoads = sForbidden01Palettes,
    .entityRecords = sForbidden01Entities,
    .roomParts = sForbidden01Exits,
    .unk_1C = 0x2,
    .mapX = 38,
    .mapY = 27,
};

/* Room 2: map cell (38, 28), 1 x 2 screens. Enemies: Gargoyle. */
struct RoomBgLayerDefinition sForbidden02Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0815A64C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0815A75C },  /* BG2 */
    { .layer = 31, .scrollMode = 12, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 448, .dimensions = &sRoomBgMap_0815A86C },  /* BG3 */
};

struct RoomResourceLoad sForbidden02Gfx[] = {
    { sRoomGfx_08119B98, 16, 0, 4 },
    { sRoomGfx_08119BA0, 20, 0, 4 },
    { sRoomGfx_08119BA8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sForbidden02Palettes[] = {
    { sRoomPalette_0811CF88, 0, 16, 9 },
    { NULL },
};

struct RoomTransitionPart sForbidden02Exits[] = {
    { .destination = &sForbidden01, .cellY = -1 },
    { .destination = &sForbidden00, .cellX = -1, .cellY = 1, .unk_8 = 0xffd0, .cameraX = 784 },
    { .destination = &sForbidden03, .cellX = 1, .cellY = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sForbidden02 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sForbidden02Layers,
    .graphicsLoads = sForbidden02Gfx,
    .paletteLoads = sForbidden02Palettes,
    .entityRecords = sForbidden02Entities,
    .roomParts = sForbidden02Exits,
    .unk_1C = 0x3,
    .blendControl = 0x1a44,
    .mapX = 38,
    .mapY = 28,
};

/*
 * Room 3: map cell (39, 29), 5 x 1 screens. Enemies: Alura Une, Poison Worm,
 * Dryad.
 */
struct RoomBgLayerDefinition sForbidden03Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 1280, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815AD8C },  /* BG1 */
    { .layer = 6, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 1280, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815AAFC },  /* BG2 */
    { .layer = 31, .scrollMode = 11, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815B01C },  /* BG3 */
};

struct RoomResourceLoad sForbidden03Gfx[] = {
    { sRoomGfx_08119B98, 16, 0, 4 },
    { sRoomGfx_08119BA0, 20, 0, 4 },
    { sRoomGfx_08119BA8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sForbidden03Palettes[] = {
    { sRoomPalette_0811CF88, 0, 16, 9 },
    { NULL },
};

struct RoomTransitionPart sForbidden03Exits[] = {
    { .destination = &sForbidden02, .cellX = -1, .cameraY = 256 },
    { .destination = &sForbidden05, .cellX = 4, .cellY = 1 },
};

struct RoomDefinition sForbidden03 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sForbidden03Layers,
    .graphicsLoads = sForbidden03Gfx,
    .paletteLoads = sForbidden03Palettes,
    .entityRecords = sForbidden03Entities,
    .roomParts = sForbidden03Exits,
    .unk_1C = 0x2,
    .blendControl = 0x1a44,
    .mapX = 39,
    .mapY = 29,
};

/* Room 4: map cell (42, 31), 1 x 1 screen. Items: Claimh Solais. */
struct RoomBgLayerDefinition sForbidden04Layers[] = {
    { .layer = 6, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815B0AC },  /* BG1 */
    { .layer = 22, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815B13C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815B1CC },  /* BG3 */
};

struct RoomResourceLoad sForbidden04Gfx[] = {
    { sRoomGfx_08119BB0, 16, 0, 4 },
    { sRoomGfx_08119BB8, 20, 0, 4 },
    { sRoomGfx_08119BC0, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sForbidden04Palettes[] = {
    { sRoomPalette_0811CF88, 0, 16, 9 },
    { NULL },
};

struct RoomTransitionPart sForbidden04Exits[] = {
    { .destination = &sForbidden05, .cellX = 1, .cameraY = 256 },
};

struct RoomDefinition sForbidden04 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sForbidden04Layers,
    .graphicsLoads = sForbidden04Gfx,
    .paletteLoads = sForbidden04Palettes,
    .entityRecords = sForbidden04Entities,
    .roomParts = sForbidden04Exits,
    .unk_1C = 0x1,
    .blendControl = 0x1c42,
    .mapX = 42,
    .mapY = 31,
};

/*
 * Room 5: map cell (43, 30), 3 x 2 screens. Enemies: Killer Fish, Fish Head,
 * Harpy.
 */
struct RoomBgLayerDefinition sForbidden05Layers[] = {
    { .layer = 6, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 768, .pixelHeight = 512, .dimensions = &sRoomBgMap_0815B4DC },  /* BG1 */
    { .layer = 22, .scrollMode = 31, .control = 0x1e48, .pixelWidth = 768, .pixelHeight = 512, .dimensions = &sRoomBgMap_0815B7EC },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 768, .pixelHeight = 512, .dimensions = &sRoomBgMap_0815BAFC },  /* BG3 */
};

struct RoomResourceLoad sForbidden05Gfx[] = {
    { sRoomGfx_08119BB0, 16, 0, 4 },
    { sRoomGfx_08119BB8, 20, 0, 4 },
    { sRoomGfx_08119BC0, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sForbidden05Palettes[] = {
    { sRoomPalette_0811CF88, 0, 16, 9 },
    { NULL },
};

struct RoomTransitionPart sForbidden05Exits[] = {
    { .destination = &sForbidden03, .cellY = -1, .cameraX = 1024 },
    { .destination = &sForbidden04, .cellX = -1, .cellY = 1, .unk_8 = 0xffd0 },
    { .destination = &sForbidden08, .cellX = 3, .cellY = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sForbidden05 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sForbidden05Layers,
    .graphicsLoads = sForbidden05Gfx,
    .paletteLoads = sForbidden05Palettes,
    .entityRecords = sForbidden05Entities,
    .roomParts = sForbidden05Exits,
    .unk_1C = 0x3,
    .blendControl = 0x1c42,
    .mapX = 43,
    .mapY = 30,
};

/* Room 6: map cell (38, 32), 1 x 1 screen. Enemies: Mimic. Items: Joyeuse. */
struct RoomBgLayerDefinition sForbidden06Layers[] = {
    { .layer = 6, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815BB8C },  /* BG1 */
    { .layer = 22, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815BC1C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815BCAC },  /* BG3 */
};

struct RoomResourceLoad sForbidden06Gfx[] = {
    { sRoomGfx_08119BB0, 16, 0, 4 },
    { sRoomGfx_08119BB8, 20, 0, 4 },
    { sRoomGfx_08119BC8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sForbidden06Palettes[] = {
    { sRoomPalette_0811CF88, 0, 16, 9 },
    { NULL },
};

struct RoomTransitionPart sForbidden06Exits[] = {
    { .destination = &sForbidden11, .cellX = -1 },
};

struct RoomDefinition sForbidden06 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sForbidden06Layers,
    .graphicsLoads = sForbidden06Gfx,
    .paletteLoads = sForbidden06Palettes,
    .entityRecords = sForbidden06Entities,
    .roomParts = sForbidden06Exits,
    .unk_1C = 0x1,
    .mapX = 38,
    .mapY = 32,
};

/* Room 7: map cell (33, 29), 1 x 1 screen. Transition room. */
struct RoomBgLayerDefinition sForbidden07Layers[] = {
    { .layer = 6, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D4DC },  /* BG1 */
    { .layer = 22, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D56C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D5FC },  /* BG3 */
};

struct RoomResourceLoad sForbidden07Gfx[] = {
    { sRoomGfx_08119888, 16, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sForbidden07Palettes[] = {
    { sRoomPalette_08119F58, 0, 0, 4 },
    { NULL },
};

struct RoomTransitionPart sForbidden07Exits[] = {
    { .destination = &sReservoir27, .cellX = -1, .unk_8 = 0xffd0 },
    { .destination = &sForbidden00, .cellX = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sForbidden07 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sForbidden07Layers,
    .graphicsLoads = sForbidden07Gfx,
    .paletteLoads = sForbidden07Palettes,
    .entityRecords = sForbidden07Entities,
    .roomParts = sForbidden07Exits,
    .unk_1C = 0x2,
    .mapX = 33,
    .mapY = 29,
};

/* Room 8: map cell (46, 31), 1 x 1 screen. */
struct RoomBgLayerDefinition sForbidden08Layers[] = {
    { .layer = 22, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815BDCC },  /* BG1 */
    { .layer = 6, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815BD3C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815BE5C },  /* BG3 */
};

struct RoomResourceLoad sForbidden08Gfx[] = {
    { sRoomGfx_08119B98, 16, 0, 4 },
    { sRoomGfx_08119BA0, 20, 0, 4 },
    { sRoomGfx_08119BA8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sForbidden08Palettes[] = {
    { sRoomPalette_0811CF88, 0, 16, 9 },
    { NULL },
};

struct RoomTransitionPart sForbidden08Exits[] = {
    { .destination = &sForbidden05, .cellX = -1, .cameraX = 528, .cameraY = 256 },
    { .destination = &sForbidden09, .cellY = 1 },
};

struct RoomDefinition sForbidden08 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sForbidden08Layers,
    .graphicsLoads = sForbidden08Gfx,
    .paletteLoads = sForbidden08Palettes,
    .entityRecords = sForbidden08Entities,
    .roomParts = sForbidden08Exits,
    .unk_1C = 0x2,
    .blendControl = 0x1a44,
    .mapX = 46,
    .mapY = 31,
};

/* Room 9: map cell (46, 32), 1 x 2 screens. Enemies: Cagnazzo. */
struct RoomBgLayerDefinition sForbidden09Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0815BF6C },  /* BG1 */
    { .layer = 27, .scrollMode = 12, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 464, .dimensions = &sRoomBgMap_0815C07C },  /* BG2 */
    { .layer = 31, .scrollMode = 12, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 464, .dimensions = &sRoomBgMap_0815C18C },  /* BG3 */
};

struct RoomResourceLoad sForbidden09Gfx[] = {
    { sRoomGfx_08119B98, 16, 0, 4 },
    { sRoomGfx_08119BA0, 20, 0, 4 },
    { sRoomGfx_08119BA8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sForbidden09Palettes[] = {
    { sRoomPalette_0811CF88, 0, 16, 9 },
    { NULL },
};

struct RoomTransitionPart sForbidden09Exits[] = {
    { .destination = &sForbidden08, .cellY = -1 },
    { .destination = &sForbidden10, .cellX = -1, .cellY = 1, .unk_8 = 0xffd0, .cameraX = 1808 },
};

struct RoomDefinition sForbidden09 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sForbidden09Layers,
    .graphicsLoads = sForbidden09Gfx,
    .paletteLoads = sForbidden09Palettes,
    .entityRecords = sForbidden09Entities,
    .roomParts = sForbidden09Exits,
    .unk_1C = 0x2,
    .blendControl = 0x1a44,
    .mapX = 46,
    .mapY = 32,
};

/* Room 10: map cell (38, 33), 8 x 1 screens. Enemies: Flame Demon, Mudman. */
struct RoomBgLayerDefinition sForbidden10Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 2048, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815C9AC },  /* BG1 */
    { .layer = 6, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 2048, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815C59C },  /* BG2 */
    { .layer = 31, .scrollMode = 11, .control = 0x1f48, .pixelWidth = 1792, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815CDBC },  /* BG3 */
};

struct RoomResourceLoad sForbidden10Gfx[] = {
    { sRoomGfx_08119B98, 16, 0, 4 },
    { sRoomGfx_08119BA0, 20, 0, 4 },
    { sRoomGfx_08119BA8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sForbidden10Palettes[] = {
    { sRoomPalette_0811CF88, 0, 16, 9 },
    { NULL },
};

struct RoomTransitionPart sForbidden10Exits[] = {
    { .destination = &sForbidden11, .cellX = -1, .cameraY = 256 },
    { .destination = &sForbidden09, .cellX = 8, .cameraY = 256 },
};

struct RoomDefinition sForbidden10 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sForbidden10Layers,
    .graphicsLoads = sForbidden10Gfx,
    .paletteLoads = sForbidden10Palettes,
    .entityRecords = sForbidden10Entities,
    .roomParts = sForbidden10Exits,
    .unk_1C = 0x2,
    .blendControl = 0x1a44,
    .mapX = 38,
    .mapY = 33,
};

/* Room 11: map cell (37, 32), 1 x 2 screens. Enemies: Gargoyle. */
struct RoomBgLayerDefinition sForbidden11Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0815CECC },  /* BG1 */
    { .layer = 27, .scrollMode = 12, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 464, .dimensions = &sRoomBgMap_0815CFDC },  /* BG2 */
    { .layer = 31, .scrollMode = 12, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 464, .dimensions = &sRoomBgMap_0815D0EC },  /* BG3 */
};

struct RoomResourceLoad sForbidden11Gfx[] = {
    { sRoomGfx_08119B98, 16, 0, 4 },
    { sRoomGfx_08119BA0, 20, 0, 4 },
    { sRoomGfx_08119BA8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sForbidden11Palettes[] = {
    { sRoomPalette_0811CF88, 0, 16, 9 },
    { NULL },
};

struct RoomTransitionPart sForbidden11Exits[] = {
    { .destination = &sForbidden06, .cellX = 1, .unk_8 = 0xffd0 },
    { .destination = &sForbidden10, .cellX = 1, .cellY = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sForbidden11 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sForbidden11Layers,
    .graphicsLoads = sForbidden11Gfx,
    .paletteLoads = sForbidden11Palettes,
    .entityRecords = sForbidden11Entities,
    .roomParts = sForbidden11Exits,
    .unk_1C = 0x2,
    .blendControl = 0x1a44,
    .mapX = 37,
    .mapY = 32,
};

struct RoomEntityRecord sForbidden00Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x1d },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x1e },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x1f },
    { .x = 8, .y = 160, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT },
    { .x = 240, .y = 175, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_DRYAD },
    { .x = 320, .y = 175, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_DRYAD },
    { .x = 496, .y = 143, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MUDMAN },
    { .x = 688, .y = 159, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_WEREJAGUAR },
    { .x = 896, .y = 143, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MUDMAN },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sForbidden01Entities[] = {
    { .x = 48, .y = 160, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_FLOOR_SWITCH_GATE, .flags = 0x1, .spawnParam1 = 0x30 },
    { .x = 196, .y = 160, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_FLOOR_SWITCH_GATE, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x30 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sForbidden02Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x1d },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x1f },
    { .x = 64, .y = 176, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GARGOYLE },
    { .x = 165, .y = 282, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GARGOYLE },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sForbidden03Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x1d },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x1e },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x1f },
    { .x = 320, .y = 159, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ALURA_UNE },
    { .x = 534, .y = 153, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_POISON_WORM },
    { .x = 768, .y = 191, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_DRYAD },
    { .x = 880, .y = 191, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_DRYAD },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sForbidden04Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x1d },
    { .x = 48, .y = 88, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_WEAPON, .spawnParam0 = 0x23, .spawnParam1 = ITEM_ID_CLAIMH_SOLAIS - ITEM_ID_FIRST_WEAPON },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sForbidden05Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x1d },
    { .x = 16, .y = 384, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_BLOCK, .flags = 0x1, .spawnParam0 = 0x7, .spawnParam1 = 0x2c },
    { .x = 162, .y = 408, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_KILLER_FISH },
    { .x = 208, .y = 447, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_FISH_HEAD, .spawnParam0 = 0x3 },
    { .x = 256, .y = 385, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_KILLER_FISH },
    { .x = 304, .y = 142, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_HARPY },
    { .x = 560, .y = 120, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_HARPY },
    { .x = 592, .y = 308, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_KILLER_FISH },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sForbidden06Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x1d },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x20 },
    { .x = 128, .y = 191, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MIMIC, .spawnParam0 = 0x1 },
    { .x = 208, .y = 88, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_WEAPON, .spawnParam0 = 0x24, .spawnParam1 = ITEM_ID_JOYEUSE - ITEM_ID_FIRST_WEAPON },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sForbidden07Entities[] = {
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sForbidden08Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x1d },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x1f },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sForbidden09Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x1d },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x1f },
    { .x = 83, .y = 191, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_CAGNAZZO },
    { .x = 132, .y = 296, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_CAGNAZZO },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sForbidden10Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x1d },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x1f },
    { .x = 256, .y = 159, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_FLAME_DEMON },
    { .x = 432, .y = 159, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MUDMAN },
    { .x = 752, .y = 191, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MUDMAN },
    { .x = 1072, .y = 159, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MUDMAN },
    { .x = 1152, .y = 152, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_COIN_CONTAINER },
    { .x = 1280, .y = 159, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MUDMAN },
    { .x = 1408, .y = 152, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_COIN_CONTAINER },
    { .x = 1792, .y = 159, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_FLAME_DEMON },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sForbidden11Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x1d },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x1f },
    { .x = 66, .y = 117, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GARGOYLE },
    { .x = 176, .y = 270, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GARGOYLE },
    { .x = 64, .y = 408, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_COIN_CONTAINER, .spawnParam0 = 0x1 },
    ROOM_ENTITY_LIST_END,
};
