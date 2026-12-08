/*
 * The Arena (AREA_ARENA): the rooms of sArenaRooms and their entity lists.
 * Room names: sArenaNN = room NN of the The Arena.
 *
 * Each room: BG layers, graphics and palette loads, transitions (looked up
 * by map cell, no terminator) and then the definition itself, in ROM order.
 * Generated from the ROM (0x0851e42c-0x0851fa84). Zero fields are left out.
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
extern struct RoomBgDimensions sRoomBgMap_0814FA3C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0814FACC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0814FB5C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0814FC6C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0814FD7C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0814FE8C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815019C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081504AC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081507BC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815094C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08150ADC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08150C6C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08150CFC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08150D8C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08150F1C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081510AC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815123C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815144C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815165C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815176C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815197C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08151B8C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08151D9C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08151E2C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08151EBC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08151F4C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815215C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815236C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815257C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815278C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815299C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08152BAC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08152DBC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08152FCC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081531DC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081532EC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081533FC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815358C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815371C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081538AC;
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
extern struct RoomBgDimensions sRoomBgMap_08153DEC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08153E7C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08153F0C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08153F9C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815402C;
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
extern struct RoomBgDimensions sRoomBgMap_081549EC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08154A7C;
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
extern struct RoomDefinition sArena00;
extern struct RoomDefinition sArena01;
extern struct RoomDefinition sArena02;
extern struct RoomDefinition sArena03;
extern struct RoomDefinition sArena04;
extern struct RoomDefinition sArena05;
extern struct RoomDefinition sArena06;
extern struct RoomDefinition sArena07;
extern struct RoomDefinition sArena08;
extern struct RoomDefinition sArena09;
extern struct RoomDefinition sArena10;
extern struct RoomDefinition sArena11;
extern struct RoomDefinition sArena12;
extern struct RoomDefinition sArena13;
extern struct RoomDefinition sArena14;
extern struct RoomDefinition sArena15;
extern struct RoomDefinition sArena16;
extern struct RoomDefinition sArena17;
extern struct RoomDefinition sArena18;
extern struct RoomDefinition sArena19;
extern struct RoomDefinition sArena20;
extern struct RoomDefinition sArena21;
extern struct RoomDefinition sArena22;
extern struct RoomDefinition sReservoir38;
extern struct RoomEntityRecord sArena00Entities[];
extern struct RoomEntityRecord sArena01Entities[];
extern struct RoomEntityRecord sArena02Entities[];
extern struct RoomEntityRecord sArena03Entities[];
extern struct RoomEntityRecord sArena04Entities[];
extern struct RoomEntityRecord sArena05Entities[];
extern struct RoomEntityRecord sArena06Entities[];
extern struct RoomEntityRecord sArena07Entities[];
extern struct RoomEntityRecord sArena08Entities[];
extern struct RoomEntityRecord sArena09Entities[];
extern struct RoomEntityRecord sArena10Entities[];
extern struct RoomEntityRecord sArena11Entities[];
extern struct RoomEntityRecord sArena12Entities[];
extern struct RoomEntityRecord sArena13Entities[];
extern struct RoomEntityRecord sArena14Entities[];
extern struct RoomEntityRecord sArena15Entities[];
extern struct RoomEntityRecord sArena16Entities[];
extern struct RoomEntityRecord sArena17Entities[];
extern struct RoomEntityRecord sArena18Entities[];
extern struct RoomEntityRecord sArena19Entities[];
extern struct RoomEntityRecord sArena20Entities[];
extern struct RoomEntityRecord sCorridor01Entities[];
extern struct RoomEntityRecord sCorridor14Entities[];
#ifndef AOS_PC
extern u32 sConveyorSwitchBgPalette[];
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
extern u32 sRoomGfx_08119B58[];
#endif
#ifndef AOS_PC
extern u32 sRoomPalette_08119C10[];
#endif
#ifndef AOS_PC
extern u32 sWarpRoomPalette[];
#endif

/* Room 0: map cell (1, 31), 1 x 1 screen. Items: Blue soul 2. */
struct RoomBgLayerDefinition sArena00Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814FA3C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814FACC },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814FB5C },  /* BG3 */
};

struct RoomResourceLoad sArena00Gfx[] = {
    { sRoomGfx_08119B40, 16, 0, 4 },
    { sRoomGfx_08119B48, 20, 0, 4 },
    { sRoomGfx_08119B50, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sArena00Palettes[] = {
    { sConveyorSwitchBgPalette, 0, 32, 9 },
    { NULL },
};

struct RoomTransitionPart sArena00Exits[] = {
    { .destination = &sArena01, .cellX = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sArena00 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sArena00Layers,
    .graphicsLoads = sArena00Gfx,
    .paletteLoads = sArena00Palettes,
    .entityRecords = sArena00Entities,
    .roomParts = sArena00Exits,
    .unk_1C = 0x1,
    .mapX = 1,
    .mapY = 31,
};

/* Room 1: map cell (2, 31), 2 x 1 screens. Enemies: Balore. */
struct RoomBgLayerDefinition sArena01Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814FC6C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814FD7C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814FE8C },  /* BG3 */
};

struct RoomResourceLoad sArena01Gfx[] = {
    { sRoomGfx_08119B40, 16, 0, 4 },
    { sRoomGfx_08119B48, 20, 0, 4 },
    { sRoomGfx_08119B50, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sArena01Palettes[] = {
    { sConveyorSwitchBgPalette, 0, 32, 9 },
    { NULL },
};

struct RoomTransitionPart sArena01Exits[] = {
    { .destination = &sArena00, .cellX = -1, .unk_8 = 0xffd0 },
    { .destination = &sArena05, .cellX = 2, .cameraY = 512 },
};

struct RoomDefinition sArena01 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sArena01Layers,
    .graphicsLoads = sArena01Gfx,
    .paletteLoads = sArena01Palettes,
    .entityRecords = sArena01Entities,
    .roomParts = sArena01Exits,
    .unk_1C = 0x2,
    .mapX = 2,
    .mapY = 31,
};

/*
 * Room 2: map cell (3, 25), 2 x 3 screens. Enemies: Bael, Dead Crusader,
 * Skull Millione, Beam Skeleton. Items: Laevatain.
 */
struct RoomBgLayerDefinition sArena02Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 768, .dimensions = &sRoomBgMap_0815019C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 768, .dimensions = &sRoomBgMap_081504AC },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 768, .dimensions = &sRoomBgMap_081507BC },  /* BG3 */
};

struct RoomResourceLoad sArena02Gfx[] = {
    { sRoomGfx_08119B28, 16, 0, 4 },
    { sRoomGfx_08119B30, 20, 0, 4 },
    { sRoomGfx_08119B38, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sArena02Palettes[] = {
    { sConveyorSwitchBgPalette, 0, 16, 10 },
    { NULL },
};

struct RoomTransitionPart sArena02Exits[] = {
    { .destination = &sArena06, .cellX = 2, .unk_8 = 0xffd0 },
    { .destination = &sArena07, .cellX = 2, .cellY = 1, .unk_8 = 0xffd0 },
    { .destination = &sArena03, .cellY = 3, .unk_8 = 0xffd0 },
    { .destination = &sArena08, .cellX = 2, .cellY = 2, .unk_8 = 0xffd0 },
};

struct RoomDefinition sArena02 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sArena02Layers,
    .graphicsLoads = sArena02Gfx,
    .paletteLoads = sArena02Palettes,
    .entityRecords = sArena02Entities,
    .roomParts = sArena02Exits,
    .unk_1C = 0x4,
    .mapX = 3,
    .mapY = 25,
};

/*
 * Room 3: map cell (3, 28), 3 x 1 screens. Enemies: Killer Mantle,
 * Weretiger, Beam Skeleton.
 */
struct RoomBgLayerDefinition sArena03Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 768, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815094C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 768, .pixelHeight = 256, .dimensions = &sRoomBgMap_08150ADC },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 768, .pixelHeight = 256, .dimensions = &sRoomBgMap_08150C6C },  /* BG3 */
};

struct RoomResourceLoad sArena03Gfx[] = {
    { sRoomGfx_08119B10, 16, 0, 4 },
    { sRoomGfx_08119B58, 20, 0, 4 },
    { sRoomGfx_08119B20, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sArena03Palettes[] = {
    { sConveyorSwitchBgPalette, 0, 0, 10 },
    { NULL },
};

struct RoomTransitionPart sArena03Exits[] = {
    { .destination = &sArena02, .cellY = -1, .unk_8 = 0x30, .cameraY = 512 },
    { .destination = &sArena04, .cellY = 1, .entryXOffset = 65520, .unk_8 = 0xffd0 },
    { .destination = &sArena12, .cellX = 3, .unk_8 = 0xffd0 },
};

struct RoomDefinition sArena03 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sArena03Layers,
    .graphicsLoads = sArena03Gfx,
    .paletteLoads = sArena03Palettes,
    .entityRecords = sArena03Entities,
    .roomParts = sArena03Exits,
    .unk_1C = 0x3,
    .mapX = 3,
    .mapY = 28,
};

/* Room 4: map cell (3, 29), 1 x 1 screen. Enemies: Killer Mantle. */
struct RoomBgLayerDefinition sArena04Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08150CFC },  /* BG1 */
    { .layer = 27, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256 },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08150D8C },  /* BG3 */
};

struct RoomResourceLoad sArena04Gfx[] = {
    { sRoomGfx_08119B10, 16, 0, 4 },
    { sRoomGfx_08119B18, 20, 0, 4 },
    { sRoomGfx_08119B20, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sArena04Palettes[] = {
    { sConveyorSwitchBgPalette, 0, 0, 10 },
    { NULL },
};

struct RoomTransitionPart sArena04Exits[] = {
    { .destination = &sArena03, .cellY = -1, .cameraX = 16 },
    { .destination = &sArena21, .cellX = -1, .unk_8 = 0xffd0 },
    { .destination = &sArena05, .cellX = 1 },
};

struct RoomDefinition sArena04 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sArena04Layers,
    .graphicsLoads = sArena04Gfx,
    .paletteLoads = sArena04Palettes,
    .entityRecords = sArena04Entities,
    .roomParts = sArena04Exits,
    .unk_1C = 0x3,
    .mapX = 3,
    .mapY = 29,
};

/* Room 5: map cell (4, 29), 1 x 3 screens. */
struct RoomBgLayerDefinition sArena05Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 768, .dimensions = &sRoomBgMap_08150F1C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 768, .dimensions = &sRoomBgMap_081510AC },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 768, .dimensions = &sRoomBgMap_0815123C },  /* BG3 */
};

struct RoomResourceLoad sArena05Gfx[] = {
    { sRoomGfx_08119B40, 16, 0, 4 },
    { sRoomGfx_08119B48, 20, 0, 4 },
    { sRoomGfx_08119B50, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sArena05Palettes[] = {
    { sConveyorSwitchBgPalette, 0, 32, 9 },
    { NULL },
};

struct RoomTransitionPart sArena05Exits[] = {
    { .destination = &sArena04, .cellX = -1, .unk_8 = 0xffd0 },
    { .destination = &sArena09, .cellX = 1, .unk_8 = 0xffd0 },
    { .destination = &sArena10, .cellX = 1, .cellY = 1, .unk_8 = 0xffd0 },
    { .destination = &sArena01, .cellX = -1, .cellY = 2, .unk_8 = 0xffd0, .cameraX = 272 },
    { .destination = &sArena11, .cellX = 1, .cellY = 2, .unk_8 = 0xffd0 },
};

struct RoomDefinition sArena05 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sArena05Layers,
    .graphicsLoads = sArena05Gfx,
    .paletteLoads = sArena05Palettes,
    .entityRecords = sArena05Entities,
    .roomParts = sArena05Exits,
    .unk_1C = 0x5,
    .mapX = 4,
    .mapY = 29,
};

/*
 * Room 6: map cell (5, 25), 4 x 1 screens. Enemies: Weretiger, Killer
 * Mantle, Giant Skeleton.
 */
struct RoomBgLayerDefinition sArena06Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 1024, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815144C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 1024, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815165C },  /* BG2 */
    { .layer = 31, .scrollMode = 11, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815176C },  /* BG3 */
};

struct RoomResourceLoad sArena06Gfx[] = {
    { sRoomGfx_08119B10, 16, 0, 4 },
    { sRoomGfx_08119B18, 20, 0, 4 },
    { sRoomGfx_08119B20, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sArena06Palettes[] = {
    { sConveyorSwitchBgPalette, 0, 0, 10 },
    { NULL },
};

struct RoomTransitionPart sArena06Exits[] = {
    { .destination = &sArena02, .cellX = -1, .cameraX = 272 },
};

struct RoomDefinition sArena06 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sArena06Layers,
    .graphicsLoads = sArena06Gfx,
    .paletteLoads = sArena06Palettes,
    .entityRecords = sArena06Entities,
    .roomParts = sArena06Exits,
    .unk_1C = 0x1,
    .mapX = 5,
    .mapY = 25,
};

/*
 * Room 7: map cell (5, 26), 4 x 1 screens. Enemies: Red Minotaur, Weretiger,
 * Killer Mantle.
 */
struct RoomBgLayerDefinition sArena07Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 1024, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815197C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 1024, .pixelHeight = 256, .dimensions = &sRoomBgMap_08151B8C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 1024, .pixelHeight = 256, .dimensions = &sRoomBgMap_08151D9C },  /* BG3 */
};

struct RoomResourceLoad sArena07Gfx[] = {
    { sRoomGfx_08119B10, 16, 0, 4 },
    { sRoomGfx_08119B18, 20, 0, 4 },
    { sRoomGfx_08119B20, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sArena07Palettes[] = {
    { sConveyorSwitchBgPalette, 0, 0, 10 },
    { NULL },
};

struct RoomTransitionPart sArena07Exits[] = {
    { .destination = &sArena02, .cellX = -1, .cameraX = 272, .cameraY = 256 },
    { .destination = &sArena14, .cellX = 4, .cameraY = 256 },
};

struct RoomDefinition sArena07 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sArena07Layers,
    .graphicsLoads = sArena07Gfx,
    .paletteLoads = sArena07Palettes,
    .entityRecords = sArena07Entities,
    .roomParts = sArena07Exits,
    .unk_1C = 0x2,
    .mapX = 5,
    .mapY = 26,
};

/*
 * Room 8: map cell (5, 27), 1 x 1 screen. Enemies: Lilith, Succubus. Items:
 * Black Cloak.
 */
struct RoomBgLayerDefinition sArena08Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08151EBC },  /* BG1 */
    { .layer = 6, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08151E2C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08151F4C },  /* BG3 */
};

struct RoomResourceLoad sArena08Gfx[] = {
    { sRoomGfx_08119B28, 16, 0, 4 },
    { sRoomGfx_08119B30, 20, 0, 4 },
    { sRoomGfx_08119B38, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sArena08Palettes[] = {
    { sConveyorSwitchBgPalette, 0, 16, 10 },
    { NULL },
};

struct RoomTransitionPart sArena08Exits[] = {
    { .destination = &sArena02, .cellX = -1, .cameraX = 272, .cameraY = 512 },
};

struct RoomDefinition sArena08 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sArena08Layers,
    .graphicsLoads = sArena08Gfx,
    .paletteLoads = sArena08Palettes,
    .entityRecords = sArena08Entities,
    .roomParts = sArena08Exits,
    .unk_1C = 0x1,
    .blendControl = 0x1a44,
    .mapX = 5,
    .mapY = 27,
};

/* Room 9: map cell (5, 29), 4 x 1 screens. Enemies: Lubicant. */
struct RoomBgLayerDefinition sArena09Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 1024, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815215C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 1024, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815236C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 1024, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815257C },  /* BG3 */
};

struct RoomResourceLoad sArena09Gfx[] = {
    { sRoomGfx_08119B28, 16, 0, 4 },
    { sRoomGfx_08119B30, 20, 0, 4 },
    { sRoomGfx_08119B38, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sArena09Palettes[] = {
    { sConveyorSwitchBgPalette, 0, 16, 10 },
    { NULL },
};

struct RoomTransitionPart sArena09Exits[] = {
    { .destination = &sArena05, .cellX = -1 },
    { .destination = &sArena15, .cellX = 4, .unk_8 = 0xffd0 },
};

struct RoomDefinition sArena09 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sArena09Layers,
    .graphicsLoads = sArena09Gfx,
    .paletteLoads = sArena09Palettes,
    .entityRecords = sArena09Entities,
    .roomParts = sArena09Exits,
    .unk_1C = 0x2,
    .mapX = 5,
    .mapY = 29,
};

/*
 * Room 10: map cell (5, 30), 4 x 1 screens. Enemies: Medusa Head, Erinys,
 * Arc Demon.
 */
struct RoomBgLayerDefinition sArena10Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 1024, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815278C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 1024, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815299C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 1024, .pixelHeight = 256, .dimensions = &sRoomBgMap_08152BAC },  /* BG3 */
};

struct RoomResourceLoad sArena10Gfx[] = {
    { sRoomGfx_08119B28, 16, 0, 4 },
    { sRoomGfx_08119B30, 20, 0, 4 },
    { sRoomGfx_08119B38, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sArena10Palettes[] = {
    { sConveyorSwitchBgPalette, 0, 16, 10 },
    { NULL },
};

struct RoomTransitionPart sArena10Exits[] = {
    { .destination = &sArena05, .cellX = -1, .cameraY = 256 },
    { .destination = &sArena16, .cellX = 4, .unk_8 = 0xffd0 },
};

struct RoomDefinition sArena10 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sArena10Layers,
    .graphicsLoads = sArena10Gfx,
    .paletteLoads = sArena10Palettes,
    .entityRecords = sArena10Entities,
    .roomParts = sArena10Exits,
    .unk_1C = 0x2,
    .mapX = 5,
    .mapY = 30,
};

/* Room 11: map cell (5, 31), 4 x 1 screens. Enemies: Beam Skeleton. */
struct RoomBgLayerDefinition sArena11Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 1024, .pixelHeight = 256, .dimensions = &sRoomBgMap_08152DBC },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 1024, .pixelHeight = 256, .dimensions = &sRoomBgMap_08152FCC },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 1024, .pixelHeight = 256, .dimensions = &sRoomBgMap_081531DC },  /* BG3 */
};

struct RoomResourceLoad sArena11Gfx[] = {
    { sRoomGfx_08119B28, 16, 0, 4 },
    { sRoomGfx_08119B30, 20, 0, 4 },
    { sRoomGfx_08119B38, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sArena11Palettes[] = {
    { sConveyorSwitchBgPalette, 0, 16, 10 },
    { NULL },
};

struct RoomTransitionPart sArena11Exits[] = {
    { .destination = &sArena05, .cellX = -1, .cameraY = 512 },
    { .destination = &sArena17, .cellX = 4, .unk_8 = 0xffd0 },
};

struct RoomDefinition sArena11 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sArena11Layers,
    .graphicsLoads = sArena11Gfx,
    .paletteLoads = sArena11Palettes,
    .entityRecords = sArena11Entities,
    .roomParts = sArena11Exits,
    .unk_1C = 0x2,
    .mapX = 5,
    .mapY = 31,
};

/* Room 12: map cell (6, 28), 2 x 1 screens. Enemies: Gargoyle, Gladiator. */
struct RoomBgLayerDefinition sArena12Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_081532EC },  /* BG1 */
    { .layer = 27, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 256 },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_081533FC },  /* BG3 */
};

struct RoomResourceLoad sArena12Gfx[] = {
    { sRoomGfx_08119B10, 16, 0, 4 },
    { sRoomGfx_08119B18, 20, 0, 4 },
    { sRoomGfx_08119B20, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sArena12Palettes[] = {
    { sConveyorSwitchBgPalette, 0, 0, 10 },
    { NULL },
};

struct RoomTransitionPart sArena12Exits[] = {
    { .destination = &sArena03, .cellX = -1, .unk_8 = 0xffd0, .cameraX = 528 },
    { .destination = &sArena13, .cellX = 2, .unk_8 = 0xffd0 },
};

struct RoomDefinition sArena12 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sArena12Layers,
    .graphicsLoads = sArena12Gfx,
    .paletteLoads = sArena12Palettes,
    .entityRecords = sArena12Entities,
    .roomParts = sArena12Exits,
    .unk_1C = 0x2,
    .mapX = 6,
    .mapY = 28,
};

/*
 * Room 13: map cell (8, 28), 3 x 1 screens. Enemies: Skull Millione, Dead
 * Crusader, Beam Skeleton.
 */
struct RoomBgLayerDefinition sArena13Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 768, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815358C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 768, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815371C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 768, .pixelHeight = 256, .dimensions = &sRoomBgMap_081538AC },  /* BG3 */
};

struct RoomResourceLoad sArena13Gfx[] = {
    { sRoomGfx_08119B10, 16, 0, 4 },
    { sRoomGfx_08119B58, 20, 0, 4 },
    { sRoomGfx_08119B20, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sArena13Palettes[] = {
    { sConveyorSwitchBgPalette, 0, 0, 10 },
    { NULL },
};

struct RoomTransitionPart sArena13Exits[] = {
    { .destination = &sArena12, .cellX = -1, .unk_8 = 0xffd0, .cameraX = 272 },
    { .destination = &sArena14, .cellX = 1, .cellY = -1, .entryXOffset = 65520, .unk_8 = 0x30, .cameraY = 512 },
    { .destination = &sArena22, .cellX = 3, .unk_8 = 0xffd0 },
    { .destination = &sArena19, .cellX = 2, .cellY = 1 },
};

struct RoomDefinition sArena13 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sArena13Layers,
    .graphicsLoads = sArena13Gfx,
    .paletteLoads = sArena13Palettes,
    .entityRecords = sArena13Entities,
    .roomParts = sArena13Exits,
    .unk_1C = 0x4,
    .mapX = 8,
    .mapY = 28,
};

/*
 * Room 14: map cell (9, 25), 1 x 3 screens. Enemies: Gargoyle, Dead
 * Crusader.
 */
struct RoomBgLayerDefinition sArena14Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 768, .dimensions = &sRoomBgMap_08153A3C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 768, .dimensions = &sRoomBgMap_08153BCC },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 768, .dimensions = &sRoomBgMap_08153D5C },  /* BG3 */
};

struct RoomResourceLoad sArena14Gfx[] = {
    { sRoomGfx_08119B40, 16, 0, 4 },
    { sRoomGfx_08119B48, 20, 0, 4 },
    { sRoomGfx_08119B50, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sArena14Palettes[] = {
    { sConveyorSwitchBgPalette, 0, 32, 9 },
    { NULL },
};

struct RoomTransitionPart sArena14Exits[] = {
    { .destination = &sArena18, .cellX = 1, .unk_8 = 0xffd0 },
    { .destination = &sArena07, .cellX = -1, .cellY = 1, .unk_8 = 0xffd0, .cameraX = 784 },
    { .destination = &sArena13, .cellY = 3, .unk_8 = 0xffd0, .cameraX = 272 },
};

struct RoomDefinition sArena14 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sArena14Layers,
    .graphicsLoads = sArena14Gfx,
    .paletteLoads = sArena14Palettes,
    .entityRecords = sArena14Entities,
    .roomParts = sArena14Exits,
    .unk_1C = 0x3,
    .mapX = 9,
    .mapY = 25,
};

/* Room 15: map cell (9, 29), 1 x 1 screen. Items: Olroxs Suit. */
struct RoomBgLayerDefinition sArena15Layers[] = {
    { .layer = 23, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08153E7C },  /* BG1 */
    { .layer = 22, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08153DEC },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08153F0C },  /* BG3 */
};

struct RoomResourceLoad sArena15Gfx[] = {
    { sRoomGfx_08119B28, 16, 0, 4 },
    { sRoomGfx_08119B30, 20, 0, 4 },
    { sRoomGfx_08119B38, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sArena15Palettes[] = {
    { sConveyorSwitchBgPalette, 0, 16, 10 },
    { NULL },
};

struct RoomTransitionPart sArena15Exits[] = {
    { .destination = &sArena09, .cellX = -1, .unk_8 = 0xffd0, .cameraX = 784 },
};

struct RoomDefinition sArena15 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sArena15Layers,
    .graphicsLoads = sArena15Gfx,
    .paletteLoads = sArena15Palettes,
    .entityRecords = sArena15Entities,
    .roomParts = sArena15Exits,
    .unk_1C = 0x1,
    .mapX = 9,
    .mapY = 29,
};

/*
 * Room 16: map cell (9, 30), 1 x 1 screen. Items: Silver Gun (hard mode),
 * Balmung.
 */
struct RoomBgLayerDefinition sArena16Layers[] = {
    { .layer = 23, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08153E7C },  /* BG1 */
    { .layer = 22, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08153DEC },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08153F0C },  /* BG3 */
};

struct RoomResourceLoad sArena16Gfx[] = {
    { sRoomGfx_08119B28, 16, 0, 4 },
    { sRoomGfx_08119B30, 20, 0, 4 },
    { sRoomGfx_08119B38, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sArena16Palettes[] = {
    { sConveyorSwitchBgPalette, 0, 16, 10 },
    { NULL },
};

struct RoomTransitionPart sArena16Exits[] = {
    { .destination = &sArena10, .cellX = -1, .unk_8 = 0xffd0, .cameraX = 784 },
};

struct RoomDefinition sArena16 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sArena16Layers,
    .graphicsLoads = sArena16Gfx,
    .paletteLoads = sArena16Palettes,
    .entityRecords = sArena16Entities,
    .roomParts = sArena16Exits,
    .unk_1C = 0x1,
    .mapX = 9,
    .mapY = 30,
};

/* Room 17: map cell (9, 31), 1 x 1 screen. Items: Rare Ring. */
struct RoomBgLayerDefinition sArena17Layers[] = {
    { .layer = 23, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08153E7C },  /* BG1 */
    { .layer = 22, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08153DEC },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08153F0C },  /* BG3 */
};

struct RoomResourceLoad sArena17Gfx[] = {
    { sRoomGfx_08119B28, 16, 0, 4 },
    { sRoomGfx_08119B30, 20, 0, 4 },
    { sRoomGfx_08119B38, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sArena17Palettes[] = {
    { sConveyorSwitchBgPalette, 0, 16, 10 },
    { NULL },
};

struct RoomTransitionPart sArena17Exits[] = {
    { .destination = &sArena11, .cellX = -1, .unk_8 = 0xffd0, .cameraX = 784 },
};

struct RoomDefinition sArena17 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sArena17Layers,
    .graphicsLoads = sArena17Gfx,
    .paletteLoads = sArena17Palettes,
    .entityRecords = sArena17Entities,
    .roomParts = sArena17Exits,
    .unk_1C = 0x1,
    .mapX = 9,
    .mapY = 31,
};

/* Room 18: map cell (10, 25), 1 x 1 screen. Items: High Potion. */
struct RoomBgLayerDefinition sArena18Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08153F9C },  /* BG1 */
    { .layer = 27, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256 },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815402C },  /* BG3 */
};

struct RoomResourceLoad sArena18Gfx[] = {
    { sRoomGfx_08119B28, 16, 0, 4 },
    { sRoomGfx_08119B30, 20, 0, 4 },
    { sRoomGfx_08119B38, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sArena18Palettes[] = {
    { sConveyorSwitchBgPalette, 0, 16, 10 },
    { NULL },
};

struct RoomTransitionPart sArena18Exits[] = {
    { .destination = &sArena14, .cellX = -1 },
};

struct RoomDefinition sArena18 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sArena18Layers,
    .graphicsLoads = sArena18Gfx,
    .paletteLoads = sArena18Palettes,
    .entityRecords = sArena18Entities,
    .roomParts = sArena18Exits,
    .unk_1C = 0x1,
    .mapX = 10,
    .mapY = 25,
};

/*
 * Room 19: map cell (10, 29), 2 x 3 screens. Enemies: Beam Skeleton,
 * Gargoyle, Killer Mantle, Dead Crusader.
 */
struct RoomBgLayerDefinition sArena19Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 768, .dimensions = &sRoomBgMap_0815433C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 768, .dimensions = &sRoomBgMap_0815464C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 768, .dimensions = &sRoomBgMap_0815495C },  /* BG3 */
};

struct RoomResourceLoad sArena19Gfx[] = {
    { sRoomGfx_08119B28, 16, 0, 4 },
    { sRoomGfx_08119B30, 20, 0, 4 },
    { sRoomGfx_08119B38, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sArena19Palettes[] = {
    { sConveyorSwitchBgPalette, 0, 16, 10 },
    { NULL },
};

struct RoomTransitionPart sArena19Exits[] = {
    { .destination = &sArena13, .cellY = -1, .cameraX = 512 },
    { .destination = &sArena20, .cellX = 2, .cellY = 2, .unk_8 = 0xffd0 },
};

struct RoomDefinition sArena19 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sArena19Layers,
    .graphicsLoads = sArena19Gfx,
    .paletteLoads = sArena19Palettes,
    .entityRecords = sArena19Entities,
    .roomParts = sArena19Exits,
    .unk_1C = 0x2,
    .mapX = 10,
    .mapY = 29,
};

/* Room 20: map cell (12, 31), 1 x 1 screen. */
struct RoomBgLayerDefinition sArena20Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_081549EC },  /* BG1 */
    { .layer = 27, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256 },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08154A7C },  /* BG3 */
};

struct RoomResourceLoad sArena20Gfx[] = {
    { sRoomGfx_08119B10, 16, 0, 4 },
    { sRoomGfx_08119B18, 20, 0, 4 },
    { sRoomGfx_08119B20, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sArena20Palettes[] = {
    { sConveyorSwitchBgPalette, 0, 0, 10 },
    { NULL },
};

struct RoomTransitionPart sArena20Exits[] = {
    { .destination = &sArena19, .cellX = -1, .cameraX = 272, .cameraY = 512 },
    { .destination = &sReservoir38, .cellX = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sArena20 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sArena20Layers,
    .graphicsLoads = sArena20Gfx,
    .paletteLoads = sArena20Palettes,
    .entityRecords = sArena20Entities,
    .roomParts = sArena20Exits,
    .unk_1C = 0x2,
    .mapX = 12,
    .mapY = 31,
};

/* Room 21: map cell (2, 29), 1 x 1 screen. Save room. */
struct RoomBgLayerDefinition sArena21Layers[] = {
    { .layer = 22, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D17C },  /* BG1 */
    { .layer = 27, .scrollMode = 35, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D20C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D29C },  /* BG3 */
};

struct RoomResourceLoad sArena21Gfx[] = {
    { sRoomGfx_08119870, 16, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sArena21Palettes[] = {
    { sRoomPalette_08119C10, 0, 0, 6 },
    { NULL },
};

struct RoomTransitionPart sArena21Exits[] = {
    { .destination = &sArena04, .cellX = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sArena21 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sArena21Layers,
    .graphicsLoads = sArena21Gfx,
    .paletteLoads = sArena21Palettes,
    .entityRecords = sCorridor14Entities,
    .roomParts = sArena21Exits,
    .unk_1C = 0x1,
    .mapX = 2,
    .mapY = 29,
};

/* Room 22: map cell (11, 28), 1 x 1 screen. Warp room. */
struct RoomBgLayerDefinition sArena22Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D32C },  /* BG1 */
    { .layer = 27, .scrollMode = 36, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D3BC },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D44C },  /* BG3 */
};

struct RoomResourceLoad sArena22Gfx[] = {
    { sRoomGfx_08119878, 16, 0, 4 },
    { sRoomGfx_08119880, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sArena22Palettes[] = {
    { sWarpRoomPalette, 0, 0, 10 },
    { NULL },
};

struct RoomTransitionPart sArena22Exits[] = {
    { .destination = &sArena13, .cellX = -1, .unk_8 = 0xffd0, .cameraX = 528 },
};

struct RoomDefinition sArena22 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sArena22Layers,
    .graphicsLoads = sArena22Gfx,
    .paletteLoads = sArena22Palettes,
    .entityRecords = sCorridor01Entities,
    .roomParts = sArena22Exits,
    .unk_1C = 0x1,
    .blendControl = 0x1a44,
    .mapX = 11,
    .mapY = 28,
};

struct RoomEntityRecord sArena00Entities[] = {
    { .x = 80, .y = 128, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ROOM_ITEM_SOUL_BASE + SOUL_TYPE_BLUE, .spawnParam0 = 0x8, .spawnParam1 = 2 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sArena01Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_EVENT_SCENE_CONTROLLER, .flags = 0x1, .spawnParam0 = 0xa },
    { .x = 8, .y = 160, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BOSS_DOOR, .spawnParam0 = 0x1, .spawnParam1 = 0x6 },
    { .x = 256, .y = 128, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BALORE, .spawnParam0 = 0x1 },
    { .x = 504, .y = 160, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BOSS_DOOR, .spawnParam0 = 0x1, .spawnParam1 = 0x6 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sArena02Entities[] = {
    { .x = 72, .y = 167, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 48, .y = 176, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BAEL },
    { .x = 392, .y = 223, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_DEAD_CRUSADER },
    { .x = 424, .y = 199, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 88, .y = 307, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SKULL_MILLIONE },
    { .x = 232, .y = 391, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 440, .y = 391, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 208, .y = 415, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BEAM_SKELETON },
    { .x = 464, .y = 408, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_WEAPON, .spawnParam0 = 0x1d, .spawnParam1 = ITEM_ID_LAEVATAIN - ITEM_ID_FIRST_WEAPON },
    { .x = 432, .y = 543, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_DEAD_CRUSADER },
    { .x = 240, .y = 560, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SKULL_MILLIONE },
    { .x = 60, .y = 592, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SKULL_MILLIONE },
    { .x = 72, .y = 679, .spawnIndex = 12, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 424, .y = 679, .spawnIndex = 13, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 384, .y = 703, .spawnIndex = 14, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BEAM_SKELETON },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sArena03Entities[] = {
    { .x = 56, .y = 167, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 280, .y = 159, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_KILLER_MANTLE },
    { .x = 312, .y = 167, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 352, .y = 184, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0xb },
    { .x = 392, .y = 191, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_WERETIGER },
    { .x = 584, .y = 167, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 592, .y = 191, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BEAM_SKELETON },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sArena04Entities[] = {
    { .x = 96, .y = 184, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0xb },
    { .x = 120, .y = 143, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_KILLER_MANTLE },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sArena05Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0xd },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ELEVATOR, .flags = 0x1 },
    { .x = 200, .y = 135, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 232, .y = 160, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_PROXIMITY_DOOR },
    { .x = 200, .y = 391, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 232, .y = 416, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_PROXIMITY_DOOR },
    { .x = 40, .y = 647, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 200, .y = 647, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 8, .y = 672, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BOSS_DOOR, .spawnParam1 = 0x6 },
    { .x = 232, .y = 672, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_PROXIMITY_DOOR },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sArena06Entities[] = {
    { .x = 104, .y = 119, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x3 },
    { .x = 184, .y = 119, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x3 },
    { .x = 224, .y = 159, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_WERETIGER },
    { .x = 264, .y = 119, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x3 },
    { .x = 296, .y = 127, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_KILLER_MANTLE },
    { .x = 344, .y = 119, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x3, .spawnParam1 = 0x1 },
    { .x = 424, .y = 119, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x3 },
    { .x = 504, .y = 119, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x3 },
    { .x = 584, .y = 119, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x3, .spawnParam1 = 0x1 },
    { .x = 624, .y = 159, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_WERETIGER },
    { .x = 664, .y = 119, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x3 },
    { .x = 744, .y = 119, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x3 },
    { .x = 824, .y = 119, .spawnIndex = 12, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x3 },
    { .x = 856, .y = 159, .spawnIndex = 13, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GIANT_SKELETON },
    { .x = 904, .y = 119, .spawnIndex = 14, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x3, .spawnParam1 = 0x1 },
    { .x = 984, .y = 119, .spawnIndex = 15, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .entityId = 1, .spawnParam0 = 0x3, .spawnParam1 = 0x5 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sArena07Entities[] = {
    { .x = 104, .y = 119, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x3 },
    { .x = 184, .y = 119, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x3 },
    { .x = 224, .y = 112, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_RED_MINOTAUR },
    { .x = 264, .y = 119, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x3 },
    { .x = 344, .y = 119, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x3, .spawnParam1 = 0x1 },
    { .x = 368, .y = 159, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_WERETIGER },
    { .x = 424, .y = 119, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x3 },
    { .x = 504, .y = 119, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x3 },
    { .x = 544, .y = 112, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_KILLER_MANTLE },
    { .x = 584, .y = 119, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x3 },
    { .x = 664, .y = 119, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x3, .spawnParam1 = 0x1 },
    { .x = 704, .y = 112, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_RED_MINOTAUR },
    { .x = 744, .y = 119, .spawnIndex = 12, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x3 },
    { .x = 824, .y = 119, .spawnIndex = 13, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x3 },
    { .x = 904, .y = 119, .spawnIndex = 14, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x3 },
    { .x = 984, .y = 119, .spawnIndex = 15, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x3 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sArena08Entities[] = {
    { .x = 72, .y = 176, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_FLICKERING_FLAME },
    { .x = 88, .y = 176, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_FLICKERING_FLAME },
    { .x = 104, .y = 176, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_FLICKERING_FLAME },
    { .x = 120, .y = 176, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_FLICKERING_FLAME },
    { .x = 120, .y = 192, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ARENA_ANIMATED_PROP },
    { .x = 128, .y = 184, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_LILITH },
    { .x = 136, .y = 176, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_FLICKERING_FLAME },
    { .x = 136, .y = 176, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SUCCUBUS, .spawnParam0 = 0x1 },
    { .x = 152, .y = 176, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_FLICKERING_FLAME },
    { .x = 168, .y = 176, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_FLICKERING_FLAME },
    { .x = 184, .y = 152, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_ARMOR, .spawnParam0 = 0x41, .spawnParam1 = ITEM_ID_BLACK_CLOAK - ITEM_ID_FIRST_ARMOR },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sArena09Entities[] = {
    { .x = 56, .y = 112, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_LUBICANT },
    { .x = 113, .y = 123, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_POP_UP_TRAP },
    { .x = 152, .y = 112, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_LUBICANT },
    { .x = 273, .y = 123, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_POP_UP_TRAP },
    { .x = 312, .y = 112, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_LUBICANT },
    { .x = 433, .y = 123, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_POP_UP_TRAP },
    { .x = 472, .y = 112, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_LUBICANT },
    { .x = 593, .y = 123, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_POP_UP_TRAP },
    { .x = 640, .y = 112, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_LUBICANT },
    { .x = 753, .y = 123, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_POP_UP_TRAP },
    { .x = 792, .y = 112, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_LUBICANT },
    { .x = 912, .y = 64, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_WRECKING_BALL, .flags = 0x1, .spawnParam1 = 0x2d },
    { .x = 1008, .y = 137, .spawnIndex = 12, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CRUMBLING_WALL, .flags = 0x1, .spawnParam0 = 0x4, .spawnParam1 = 0x2d },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sArena10Entities[] = {
    { .y = 128, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MEDUSA_HEAD, .flags = 0x1, .spawnParam0 = 0x3, .spawnParam1 = 0x3 },
    { .x = 160, .y = 128, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ERINYS },
    { .x = 352, .y = 128, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ERINYS },
    { .x = 456, .y = 192, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CONVEYOR_SWITCH, .flags = 0x1 },
    { .x = 672, .y = 128, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ARC_DEMON },
    { .x = 928, .y = 128, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ERINYS },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sArena11Entities[] = {
    { .x = 64, .y = 128, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_INPUT_CHALLENGE_PLATFORM, .flags = 0x1 },
    { .x = 64, .y = 191, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BEAM_SKELETON },
    { .x = 128, .y = 191, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BEAM_SKELETON },
    { .x = 192, .y = 191, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BEAM_SKELETON },
    { .x = 256, .y = 191, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BEAM_SKELETON },
    { .x = 320, .y = 191, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BEAM_SKELETON },
    { .x = 384, .y = 191, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BEAM_SKELETON },
    { .x = 448, .y = 191, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BEAM_SKELETON },
    { .x = 512, .y = 191, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BEAM_SKELETON },
    { .x = 576, .y = 191, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BEAM_SKELETON },
    { .x = 640, .y = 191, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BEAM_SKELETON },
    { .x = 704, .y = 191, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BEAM_SKELETON },
    { .x = 768, .y = 191, .spawnIndex = 12, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BEAM_SKELETON },
    { .x = 880, .y = 136, .spawnIndex = 13, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CRUMBLING_WALL, .flags = 0x1, .spawnParam0 = 0x4, .spawnParam1 = 0x2f },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sArena12Entities[] = {
    { .x = 200, .y = 128, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GARGOYLE },
    { .x = 256, .y = 128, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GLADIATOR },
    { .x = 312, .y = 128, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GARGOYLE },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sArena13Entities[] = {
    { .x = 96, .y = 112, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SKULL_MILLIONE },
    { .x = 184, .y = 167, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE, .spawnParam1 = 0x1 },
    { .x = 208, .y = 176, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_DEAD_CRUSADER },
    { .x = 232, .y = 167, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 544, .y = 144, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BEAM_SKELETON },
    { .x = 576, .y = 112, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SKULL_MILLIONE },
    { .x = 696, .y = 167, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sArena14Entities[] = {
    { .x = 40, .y = 111, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GARGOYLE },
    { .x = 200, .y = 135, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 40, .y = 287, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GARGOYLE },
    { .x = 40, .y = 391, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 224, .y = 473, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GARGOYLE },
    { .x = 128, .y = 615, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_DEAD_CRUSADER },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sArena15Entities[] = {
    { .x = 64, .y = 128, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CRUSHER },
    { .x = 200, .y = 136, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_ARMOR, .spawnParam0 = 0x36, .spawnParam1 = ITEM_ID_OLROXS_SUIT - ITEM_ID_FIRST_ARMOR },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sArena16Entities[] = {
    { .x = 64, .y = 128, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CRUSHER },
    { .x = 152, .y = 152, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_HARD_MODE_ITEM, .entityId = ITEM_CATEGORY_WEAPON, .spawnParam0 = 0x31, .spawnParam1 = ITEM_ID_SILVER_GUN - ITEM_ID_FIRST_WEAPON },
    { .x = 200, .y = 136, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_WEAPON, .spawnParam0 = 0x18, .spawnParam1 = ITEM_ID_BALMUNG - ITEM_ID_FIRST_WEAPON },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sArena17Entities[] = {
    { .x = 64, .y = 128, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CRUSHER },
    { .x = 200, .y = 136, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_ARMOR, .spawnParam0 = 0x48, .spawnParam1 = ITEM_ID_RARE_RING - ITEM_ID_FIRST_ARMOR },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sArena18Entities[] = {
    { .x = 40, .y = 135, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 88, .y = 152, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0xb },
    { .x = 136, .y = 135, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 200, .y = 127, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_CONSUMABLE, .spawnParam0 = 0x67, .spawnParam1 = ITEM_ID_HIGH_POTION },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sArena19Entities[] = {
    { .x = 72, .y = 167, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 48, .y = 191, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BEAM_SKELETON },
    { .x = 304, .y = 176, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GARGOYLE },
    { .x = 456, .y = 199, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 432, .y = 223, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BEAM_SKELETON },
    { .x = 221, .y = 239, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_KILLER_MANTLE },
    { .x = 100, .y = 317, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GARGOYLE },
    { .x = 408, .y = 399, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BEAM_SKELETON },
    { .x = 72, .y = 391, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 200, .y = 391, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 96, .y = 415, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_DEAD_CRUSADER },
    { .x = 184, .y = 415, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BEAM_SKELETON },
    { .x = 414, .y = 453, .spawnIndex = 12, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GARGOYLE },
    { .x = 456, .y = 519, .spawnIndex = 13, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 384, .y = 543, .spawnIndex = 14, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BEAM_SKELETON },
    { .x = 227, .y = 551, .spawnIndex = 15, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GARGOYLE },
    { .x = 112, .y = 623, .spawnIndex = 16, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BEAM_SKELETON },
    { .x = 192, .y = 623, .spawnIndex = 17, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_KILLER_MANTLE },
    { .x = 84, .y = 603, .spawnIndex = 18, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GARGOYLE },
    { .x = 72, .y = 647, .spawnIndex = 19, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 456, .y = 647, .spawnIndex = 20, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 240, .y = 671, .spawnIndex = 21, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BEAM_SKELETON },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sArena20Entities[] = {
    { .x = 232, .y = 160, .kind = ROOM_ENTITY_KIND_OBJECT },
    ROOM_ENTITY_LIST_END,
};
