/*
 * Castle Corridor (AREA_CORRIDOR): the rooms of sCorridorRooms and their entity lists.
 * Room names: sCorridorNN = room NN of the Castle Corridor.
 *
 * Each room: BG layers, graphics and palette loads, transitions (looked up
 * by map cell, no terminator) and then the definition itself, in ROM order.
 * Generated from the ROM (0x0850ef38-0x08511890). Zero fields are left out.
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
extern struct RoomBgDimensions sRoomBgMap_0811DB1C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0811DE2C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0811DEBC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0811E2CC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0811E6DC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0811E76C;
#endif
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
extern struct RoomBgDimensions sRoomBgMap_0811EE2C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0811F03C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0811F24C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0811F3DC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0811F4EC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0811F57C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0811F60C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0811F69C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0811FCAC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081202BC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812034C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812045C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812056C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081205FC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812068C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812071C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081209AC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08120C3C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08120CCC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08120D5C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08120DEC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08120E7C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812118C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812149C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081216AC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812193C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08121BCC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08121E5C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08121F6C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812207C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812240C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812279C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081229AC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08122A3C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08122ACC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08122DDC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081230EC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081232FC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812338C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812341C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081236AC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812393C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08123ACC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08123BDC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08123CEC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08123D7C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08123F0C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812409C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081241AC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081242BC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081243CC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812445C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812456C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812467C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812478C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812481C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081248AC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081249BC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08124ACC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08124C5C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08124DEC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08124EFC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812520C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812551C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812572C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081257BC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812584C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081258DC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812596C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081259FC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08125A8C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08125B1C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08125BAC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08125D3C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08125ECC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812605C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812626C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812647C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812668C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812671C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081267AC;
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
extern struct RoomDefinition sChapel04;
extern struct RoomDefinition sClockTower33;
extern struct RoomDefinition sCorridor00;
extern struct RoomDefinition sCorridor01;
extern struct RoomDefinition sCorridor02;
extern struct RoomDefinition sCorridor03;
extern struct RoomDefinition sCorridor04;
extern struct RoomDefinition sCorridor05;
extern struct RoomDefinition sCorridor06;
extern struct RoomDefinition sCorridor07;
extern struct RoomDefinition sCorridor08;
extern struct RoomDefinition sCorridor09;
extern struct RoomDefinition sCorridor10;
extern struct RoomDefinition sCorridor11;
extern struct RoomDefinition sCorridor12;
extern struct RoomDefinition sCorridor13;
extern struct RoomDefinition sCorridor14;
extern struct RoomDefinition sCorridor15;
extern struct RoomDefinition sCorridor16;
extern struct RoomDefinition sCorridor17;
extern struct RoomDefinition sCorridor18;
extern struct RoomDefinition sCorridor19;
extern struct RoomDefinition sCorridor20;
extern struct RoomDefinition sCorridor21;
extern struct RoomDefinition sCorridor22;
extern struct RoomDefinition sCorridor23;
extern struct RoomDefinition sCorridor24;
extern struct RoomDefinition sCorridor25;
extern struct RoomDefinition sCorridor26;
extern struct RoomDefinition sCorridor27;
extern struct RoomDefinition sCorridor28;
extern struct RoomDefinition sCorridor29;
extern struct RoomDefinition sCorridor30;
extern struct RoomDefinition sCorridor31;
extern struct RoomDefinition sCorridor32;
extern struct RoomDefinition sCorridor33;
extern struct RoomDefinition sCorridor34;
extern struct RoomDefinition sCorridor35;
extern struct RoomDefinition sCorridor36;
extern struct RoomDefinition sCorridor37;
extern struct RoomDefinition sCorridor38;
extern struct RoomDefinition sCorridor39;
extern struct RoomDefinition sCorridor40;
extern struct RoomDefinition sCorridor41;
extern struct RoomDefinition sCorridor42;
extern struct RoomDefinition sCorridor43;
extern struct RoomDefinition sCorridor44;
extern struct RoomDefinition sDanceHall14;
extern struct RoomDefinition sGarden01;
extern struct RoomDefinition sQuarters16;
extern struct RoomDefinition sReservoir00;
extern struct RoomDefinition sReservoir17;
extern struct RoomDefinition sTopFloor10;
extern struct RoomEntityRecord sCorridor00Entities[];
extern struct RoomEntityRecord sCorridor01Entities[];
extern struct RoomEntityRecord sCorridor02Entities[];
extern struct RoomEntityRecord sCorridor03Entities[];
extern struct RoomEntityRecord sCorridor04Entities[];
extern struct RoomEntityRecord sCorridor05Entities[];
extern struct RoomEntityRecord sCorridor06Entities[];
extern struct RoomEntityRecord sCorridor07Entities[];
extern struct RoomEntityRecord sCorridor08Entities[];
extern struct RoomEntityRecord sCorridor09Entities[];
extern struct RoomEntityRecord sCorridor10Entities[];
extern struct RoomEntityRecord sCorridor11Entities[];
extern struct RoomEntityRecord sCorridor12Entities[];
extern struct RoomEntityRecord sCorridor13Entities[];
extern struct RoomEntityRecord sCorridor14Entities[];
extern struct RoomEntityRecord sCorridor15Entities[];
extern struct RoomEntityRecord sCorridor16Entities[];
extern struct RoomEntityRecord sCorridor17Entities[];
extern struct RoomEntityRecord sCorridor18Entities[];
extern struct RoomEntityRecord sCorridor19Entities[];
extern struct RoomEntityRecord sCorridor20Entities[];
extern struct RoomEntityRecord sCorridor21Entities[];
extern struct RoomEntityRecord sCorridor22Entities[];
extern struct RoomEntityRecord sCorridor23Entities[];
extern struct RoomEntityRecord sCorridor24Entities[];
extern struct RoomEntityRecord sCorridor25Entities[];
extern struct RoomEntityRecord sCorridor26Entities[];
extern struct RoomEntityRecord sCorridor27Entities[];
extern struct RoomEntityRecord sCorridor28Entities[];
extern struct RoomEntityRecord sCorridor29Entities[];
extern struct RoomEntityRecord sCorridor30Entities[];
extern struct RoomEntityRecord sCorridor32Entities[];
extern struct RoomEntityRecord sCorridor33Entities[];
extern struct RoomEntityRecord sCorridor34Entities[];
extern struct RoomEntityRecord sCorridor35Entities[];
extern struct RoomEntityRecord sCorridor37Entities[];
extern struct RoomEntityRecord sCorridor38Entities[];
extern struct RoomEntityRecord sCorridor39Entities[];
extern struct RoomEntityRecord sCorridor40Entities[];
extern struct RoomEntityRecord sCorridor41Entities[];
extern struct RoomEntityRecord sCorridor42Entities[];
extern struct RoomEntityRecord sCorridor43Entities[];
extern struct RoomEntityRecord sCorridor44Entities[];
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
extern u32 sRoomGfx_081198B8[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_081198C0[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_081198C8[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_081198D0[];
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
extern u32 sRoomGfx_08119900[];
#endif
#ifndef AOS_PC
extern u32 sRoomPalette_08119C10[];
#endif
#ifndef AOS_PC
extern u32 sRoomPalette_08119F58[];
#endif
#ifndef AOS_PC
extern u32 sRoomPalette_0811A320[];
#endif
#ifndef AOS_PC
extern u32 sWarpRoomPalette[];
#endif

/* Room 0: map cell (0, 19), 2 x 3 screens. Items: Lucky Charm. */
struct RoomBgLayerDefinition sCorridor00Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 768, .dimensions = &sRoomBgMap_0811DB1C },  /* BG1 */
    { .layer = 23, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 768, .dimensions = &sRoomBgMap_0811DE2C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 768, .dimensions = &sRoomBgMap_0811DEBC },  /* BG3 */
};

struct RoomResourceLoad sCorridor00Gfx[] = {
    { sRoomGfx_081198E8, 16, 0, 4 },
    { sRoomGfx_081198F0, 20, 0, 4 },
    { sRoomGfx_081198C0, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sCorridor00Palettes[] = {
    { sRoomPalette_0811A320, 0, 32, 7 },
    { NULL },
};

struct RoomTransitionPart sCorridor00Exits[] = {
    { .destination = &sCorridor03, .cellX = 2, .cellY = 2, .unk_8 = 0xffd0 },
};

struct RoomDefinition sCorridor00 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sCorridor00Layers,
    .graphicsLoads = sCorridor00Gfx,
    .paletteLoads = sCorridor00Palettes,
    .entityRecords = sCorridor00Entities,
    .roomParts = sCorridor00Exits,
    .unk_1C = 0x1,
    .mapX = 0,
    .mapY = 19,
};

/* Room 1: map cell (2, 20), 1 x 1 screen. Warp room. */
struct RoomBgLayerDefinition sCorridor01Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D32C },  /* BG1 */
    { .layer = 27, .scrollMode = 36, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D3BC },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D44C },  /* BG3 */
};

struct RoomResourceLoad sCorridor01Gfx[] = {
    { sRoomGfx_08119878, 16, 0, 4 },
    { sRoomGfx_08119880, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sCorridor01Palettes[] = {
    { sWarpRoomPalette, 0, 0, 10 },
    { NULL },
};

struct RoomTransitionPart sCorridor01Exits[] = {
    { .destination = &sCorridor02, .cellX = 1, .cameraY = 768 },
};

struct RoomDefinition sCorridor01 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sCorridor01Layers,
    .graphicsLoads = sCorridor01Gfx,
    .paletteLoads = sCorridor01Palettes,
    .entityRecords = sCorridor01Entities,
    .roomParts = sCorridor01Exits,
    .unk_1C = 0x1,
    .blendControl = 0x1a44,
    .mapX = 2,
    .mapY = 20,
};

/*
 * Room 2: map cell (3, 17), 2 x 4 screens. Enemies: Winged Skeleton, Killer
 * Doll, Zombie Officer. Items: Vjaya, Cestus.
 */
struct RoomBgLayerDefinition sCorridor02Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 1024, .dimensions = &sRoomBgMap_0811E2CC },  /* BG1 */
    { .layer = 23, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 1024, .dimensions = &sRoomBgMap_0811E6DC },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 1024, .dimensions = &sRoomBgMap_0811E76C },  /* BG3 */
};

struct RoomResourceLoad sCorridor02Gfx[] = {
    { sRoomGfx_081198E8, 16, 0, 4 },
    { sRoomGfx_081198F0, 20, 0, 4 },
    { sRoomGfx_081198C0, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sCorridor02Palettes[] = {
    { sRoomPalette_0811A320, 0, 32, 7 },
    { NULL },
};

struct RoomTransitionPart sCorridor02Exits[] = {
    { .destination = &sCorridor01, .cellX = -1, .cellY = 3, .unk_8 = 0xffd0 },
    { .destination = &sCorridor03, .cellY = 4, .unk_8 = 0xffd0, .cameraX = 256 },
};

struct RoomDefinition sCorridor02 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sCorridor02Layers,
    .graphicsLoads = sCorridor02Gfx,
    .paletteLoads = sCorridor02Palettes,
    .entityRecords = sCorridor02Entities,
    .roomParts = sCorridor02Exits,
    .unk_1C = 0x2,
    .mapX = 3,
    .mapY = 17,
};

/* Room 3: map cell (2, 21), 5 x 1 screens. Enemies: Zombie. */
struct RoomBgLayerDefinition sCorridor03Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 1280, .pixelHeight = 256, .dimensions = &sRoomBgMap_0811E9FC },  /* BG1 */
    { .layer = 27, .scrollMode = 2, .control = 0x1e48, .pixelWidth = 1280, .pixelHeight = 256, .dimensions = &sRoomBgMap_0811EB8C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 1280, .pixelHeight = 256, .dimensions = &sRoomBgMap_0811EC1C },  /* BG3 */
};

struct RoomResourceLoad sCorridor03Gfx[] = {
    { sRoomGfx_081198B8, 16, 0, 4 },
    { sRoomGfx_081198C0, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sCorridor03Palettes[] = {
    { sRoomPalette_0811A320, 0, 48, 6 },
    { sRoomPalette_0811A320, 6, 37, 2 },
    { NULL },
};

struct RoomTransitionPart sCorridor03Exits[] = {
    { .destination = &sCorridor00, .cellX = -1, .cameraX = 272, .cameraY = 512 },
    { .destination = &sCorridor02, .cellX = 1, .cellY = -1, .unk_8 = 0x30, .cameraY = 768 },
    { .destination = &sCorridor05, .cellX = 5 },
};

struct RoomDefinition sCorridor03 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sCorridor03Layers,
    .graphicsLoads = sCorridor03Gfx,
    .paletteLoads = sCorridor03Palettes,
    .entityRecords = sCorridor03Entities,
    .roomParts = sCorridor03Exits,
    .unk_1C = 0x3,
    .mapX = 2,
    .mapY = 21,
};

/* Room 4: map cell (6, 22), 1 x 1 screen. Transition room. */
struct RoomBgLayerDefinition sCorridor04Layers[] = {
    { .layer = 6, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D4DC },  /* BG1 */
    { .layer = 22, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D56C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D5FC },  /* BG3 */
};

struct RoomResourceLoad sCorridor04Gfx[] = {
    { sRoomGfx_08119888, 16, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sCorridor04Palettes[] = {
    { sRoomPalette_08119F58, 0, 0, 4 },
    { NULL },
};

struct RoomTransitionPart sCorridor04Exits[] = {
    { .destination = &sReservoir00, .cellX = -1 },
    { .destination = &sCorridor05, .cellX = 1, .cameraY = 256 },
};

struct RoomDefinition sCorridor04 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sCorridor04Layers,
    .graphicsLoads = sCorridor04Gfx,
    .paletteLoads = sCorridor04Palettes,
    .entityRecords = sCorridor04Entities,
    .roomParts = sCorridor04Exits,
    .unk_1C = 0x2,
    .mapX = 6,
    .mapY = 22,
};

/*
 * Room 5: map cell (7, 21), 2 x 2 screens. Enemies: Merman, Bat. Items:
 * Short Sword, Cape, Ability soul 1.
 */
struct RoomBgLayerDefinition sCorridor05Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 512, .dimensions = &sRoomBgMap_0811F03C },  /* BG1 */
    { .layer = 6, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 512, .dimensions = &sRoomBgMap_0811EE2C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 512, .dimensions = &sRoomBgMap_0811F24C },  /* BG3 */
};

struct RoomResourceLoad sCorridor05Gfx[] = {
    { sRoomGfx_081198C8, 16, 0, 4 },
    { sRoomGfx_081198D0, 20, 0, 3 },
    { NULL },
};

struct RoomResourceLoad sCorridor05Palettes[] = {
    { sRoomPalette_0811A320, 0, 0, 6 },
    { NULL },
};

struct RoomTransitionPart sCorridor05Exits[] = {
    { .destination = &sCorridor03, .cellX = -1, .unk_8 = 0xffd0, .cameraX = 1040 },
    { .destination = &sCorridor06, .cellX = 2, .unk_8 = 0xffd0 },
    { .destination = &sCorridor04, .cellX = -1, .cellY = 1, .unk_8 = 0xffd0 },
    { .destination = &sCorridor36, .cellX = 2, .cellY = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sCorridor05 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sCorridor05Layers,
    .graphicsLoads = sCorridor05Gfx,
    .paletteLoads = sCorridor05Palettes,
    .entityRecords = sCorridor05Entities,
    .roomParts = sCorridor05Exits,
    .unk_1C = 0x4,
    .blendControl = 0x1a44,
    .mapX = 7,
    .mapY = 21,
};

/* Room 6: map cell (9, 21), 3 x 1 screens. Enemies: Skeleton. */
struct RoomBgLayerDefinition sCorridor06Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 768, .pixelHeight = 256, .dimensions = &sRoomBgMap_0811F3DC },  /* BG1 */
    { .layer = 27, .scrollMode = 2, .control = 0x1e48, .pixelWidth = 768, .pixelHeight = 256, .dimensions = &sRoomBgMap_0811F4EC },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 768, .pixelHeight = 256, .dimensions = &sRoomBgMap_0811F57C },  /* BG3 */
};

struct RoomResourceLoad sCorridor06Gfx[] = {
    { sRoomGfx_081198B8, 16, 0, 4 },
    { sRoomGfx_081198C0, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sCorridor06Palettes[] = {
    { sRoomPalette_0811A320, 0, 48, 6 },
    { sRoomPalette_0811A320, 6, 37, 2 },
    { NULL },
};

struct RoomTransitionPart sCorridor06Exits[] = {
    { .destination = &sCorridor05, .cellX = -1, .cameraX = 272 },
    { .destination = &sCorridor09, .cellX = 3, .cameraY = 1280 },
};

struct RoomDefinition sCorridor06 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sCorridor06Layers,
    .graphicsLoads = sCorridor06Gfx,
    .paletteLoads = sCorridor06Palettes,
    .entityRecords = sCorridor06Entities,
    .roomParts = sCorridor06Exits,
    .unk_1C = 0x2,
    .mapX = 9,
    .mapY = 21,
};

/* Room 7: map cell (12, 15), 1 x 1 screen. Transition room. */
struct RoomBgLayerDefinition sCorridor07Layers[] = {
    { .layer = 6, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D4DC },  /* BG1 */
    { .layer = 22, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D56C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D5FC },  /* BG3 */
};

struct RoomResourceLoad sCorridor07Gfx[] = {
    { sRoomGfx_08119888, 16, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sCorridor07Palettes[] = {
    { sRoomPalette_08119F58, 0, 0, 4 },
    { NULL },
};

struct RoomTransitionPart sCorridor07Exits[] = {
    { .destination = &sDanceHall14, .cellX = -1, .unk_8 = 0xffd0, .cameraX = 528 },
    { .destination = &sCorridor08, .cellX = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sCorridor07 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sCorridor07Layers,
    .graphicsLoads = sCorridor07Gfx,
    .paletteLoads = sCorridor07Palettes,
    .entityRecords = sCorridor07Entities,
    .roomParts = sCorridor07Exits,
    .unk_1C = 0x2,
    .mapX = 12,
    .mapY = 15,
};

/* Room 8: map cell (13, 15), 1 x 1 screen. */
struct RoomBgLayerDefinition sCorridor08Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0811F60C },  /* BG1 */
    { .layer = 23, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0811F69C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sCorridor08Gfx[] = {
    { sRoomGfx_081198E8, 16, 0, 4 },
    { sRoomGfx_081198F0, 20, 0, 4 },
    { sRoomGfx_081198C0, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sCorridor08Palettes[] = {
    { sRoomPalette_0811A320, 0, 32, 7 },
    { NULL },
};

struct RoomTransitionPart sCorridor08Exits[] = {
    { .destination = &sCorridor07, .cellX = -1, .unk_8 = 0xffd0 },
    { .destination = &sCorridor09, .cellY = 1, .cameraX = 272 },
};

struct RoomDefinition sCorridor08 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sCorridor08Layers,
    .graphicsLoads = sCorridor08Gfx,
    .paletteLoads = sCorridor08Palettes,
    .entityRecords = sCorridor08Entities,
    .roomParts = sCorridor08Exits,
    .unk_1C = 0x2,
    .mapX = 13,
    .mapY = 15,
};

/*
 * Room 9: map cell (12, 16), 2 x 6 screens. Enemies: Siren, Axe Armor, Skull
 * Archer. Items: Lance.
 */
struct RoomBgLayerDefinition sCorridor09Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 1536, .dimensions = &sRoomBgMap_0811FCAC },  /* BG1 */
    { .layer = 23, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 1536, .dimensions = &sRoomBgMap_081202BC },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 1536, .dimensions = &sRoomBgMap_0812034C },  /* BG3 */
};

struct RoomResourceLoad sCorridor09Gfx[] = {
    { sRoomGfx_081198E8, 16, 0, 4 },
    { sRoomGfx_081198F0, 20, 0, 4 },
    { sRoomGfx_081198C0, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sCorridor09Palettes[] = {
    { sRoomPalette_0811A320, 0, 32, 7 },
    { NULL },
};

struct RoomTransitionPart sCorridor09Exits[] = {
    { .destination = &sCorridor08, .cellX = 1, .cellY = -1, .entryXOffset = 65520 },
    { .destination = &sCorridor06, .cellX = -1, .cellY = 5, .unk_8 = 0xffd0, .cameraX = 528 },
    { .destination = &sCorridor10, .cellX = 2, .cellY = 5, .unk_8 = 0xffd0 },
};

struct RoomDefinition sCorridor09 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sCorridor09Layers,
    .graphicsLoads = sCorridor09Gfx,
    .paletteLoads = sCorridor09Palettes,
    .entityRecords = sCorridor09Entities,
    .roomParts = sCorridor09Exits,
    .unk_1C = 0x3,
    .mapX = 12,
    .mapY = 16,
};

/* Room 10: map cell (14, 21), 2 x 1 screens. Enemies: Creaking Skull. */
struct RoomBgLayerDefinition sCorridor10Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812045C },  /* BG1 */
    { .layer = 27, .scrollMode = 2, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812056C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_081205FC },  /* BG3 */
};

struct RoomResourceLoad sCorridor10Gfx[] = {
    { sRoomGfx_081198B8, 16, 0, 4 },
    { sRoomGfx_081198C0, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sCorridor10Palettes[] = {
    { sRoomPalette_0811A320, 0, 48, 6 },
    { sRoomPalette_0811A320, 6, 37, 2 },
    { NULL },
};

struct RoomTransitionPart sCorridor10Exits[] = {
    { .destination = &sCorridor09, .cellX = -1, .cameraX = 272, .cameraY = 1280 },
    { .destination = &sCorridor35, .cellX = 2 },
};

struct RoomDefinition sCorridor10 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sCorridor10Layers,
    .graphicsLoads = sCorridor10Gfx,
    .paletteLoads = sCorridor10Palettes,
    .entityRecords = sCorridor10Entities,
    .roomParts = sCorridor10Exits,
    .unk_1C = 0x2,
    .mapX = 14,
    .mapY = 21,
};

/* Room 11: map cell (15, 22), 1 x 1 screen. Items: Mind Up. */
struct RoomBgLayerDefinition sCorridor11Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812068C },  /* BG1 */
    { .layer = 27, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256 },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812071C },  /* BG3 */
};

struct RoomResourceLoad sCorridor11Gfx[] = {
    { sRoomGfx_081198C8, 16, 0, 4 },
    { sRoomGfx_081198D0, 20, 0, 2 },
    { NULL },
};

struct RoomResourceLoad sCorridor11Palettes[] = {
    { sRoomPalette_0811A320, 0, 0, 6 },
    { NULL },
};

struct RoomTransitionPart sCorridor11Exits[] = {
    { .destination = &sCorridor35, .cellX = 1, .cameraY = 256 },
};

struct RoomDefinition sCorridor11 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sCorridor11Layers,
    .graphicsLoads = sCorridor11Gfx,
    .paletteLoads = sCorridor11Palettes,
    .entityRecords = sCorridor11Entities,
    .roomParts = sCorridor11Exits,
    .unk_1C = 0x1,
    .mapX = 15,
    .mapY = 22,
};

/*
 * Room 12: map cell (16, 16), 1 x 5 screens. Enemies: Buer, Blue Crow, Skull
 * Archer.
 */
struct RoomBgLayerDefinition sCorridor12Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 1280, .dimensions = &sRoomBgMap_081209AC },  /* BG1 */
    { .layer = 27, .scrollMode = 13, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 768, .dimensions = &sRoomBgMap_08120C3C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08120CCC },  /* BG3 */
};

struct RoomResourceLoad sCorridor12Gfx[] = {
    { sRoomGfx_081198E8, 16, 0, 2 },
    { sRoomGfx_08119900, 18, 0, 2 },
    { sRoomGfx_081198F0, 20, 0, 2 },
    { sRoomGfx_081198D0, 22, 3, 1 },
    { sRoomGfx_081198F0, 23, 3, 1 },
    { sRoomGfx_081198C0, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sCorridor12Palettes[] = {
    { sRoomPalette_0811A320, 0, 44, 1 },
    { sRoomPalette_0811A320, 1, 39, 1 },
    { sRoomPalette_0811A320, 2, 34, 1 },
    { sRoomPalette_0811A320, 3, 40, 1 },
    { sRoomPalette_0811A320, 4, 36, 5 },
    { NULL },
};

struct RoomTransitionPart sCorridor12Exits[] = {
    { .destination = &sCorridor13, .cellX = 1, .unk_8 = 0xffd0 },
    { .destination = &sCorridor35, .cellY = 5 },
};

struct RoomDefinition sCorridor12 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sCorridor12Layers,
    .graphicsLoads = sCorridor12Gfx,
    .paletteLoads = sCorridor12Palettes,
    .entityRecords = sCorridor12Entities,
    .roomParts = sCorridor12Exits,
    .unk_1C = 0x2,
    .mapX = 16,
    .mapY = 16,
};

/*
 * Room 13: map cell (17, 16), 1 x 1 screen. Enemies: White Dragon. Items:
 * Potion.
 */
struct RoomBgLayerDefinition sCorridor13Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08120D5C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08120DEC },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08120E7C },  /* BG3 */
};

struct RoomResourceLoad sCorridor13Gfx[] = {
    { sRoomGfx_081198D8, 16, 0, 4 },
    { sRoomGfx_081198E0, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sCorridor13Palettes[] = {
    { sRoomPalette_0811A320, 0, 16, 8 },
    { sRoomPalette_0811A320, 3, 26, 1 },
    { NULL },
};

struct RoomTransitionPart sCorridor13Exits[] = {
    { .destination = &sCorridor12, .cellX = -1 },
    { .destination = &sCorridor15, .cellX = 1, .cameraY = 256 },
};

struct RoomDefinition sCorridor13 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sCorridor13Layers,
    .graphicsLoads = sCorridor13Gfx,
    .paletteLoads = sCorridor13Palettes,
    .entityRecords = sCorridor13Entities,
    .roomParts = sCorridor13Exits,
    .unk_1C = 0x2,
    .mapX = 17,
    .mapY = 16,
};

/* Room 14: map cell (17, 21), 1 x 1 screen. Save room. */
struct RoomBgLayerDefinition sCorridor14Layers[] = {
    { .layer = 22, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D17C },  /* BG1 */
    { .layer = 27, .scrollMode = 35, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D20C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D29C },  /* BG3 */
};

struct RoomResourceLoad sCorridor14Gfx[] = {
    { sRoomGfx_08119870, 16, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sCorridor14Palettes[] = {
    { sRoomPalette_08119C10, 0, 0, 6 },
    { NULL },
};

struct RoomTransitionPart sCorridor14Exits[] = {
    { .destination = &sCorridor35, .cellX = -1 },
};

struct RoomDefinition sCorridor14 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sCorridor14Layers,
    .graphicsLoads = sCorridor14Gfx,
    .paletteLoads = sCorridor14Palettes,
    .entityRecords = sCorridor14Entities,
    .roomParts = sCorridor14Exits,
    .unk_1C = 0x1,
    .mapX = 17,
    .mapY = 21,
};

/*
 * Room 15: map cell (18, 15), 3 x 2 screens. Enemies: Skeleton Knight,
 * Zombie Soldier, Axe Armor. Items: Potion, Leather Plate.
 */
struct RoomBgLayerDefinition sCorridor15Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 768, .pixelHeight = 512, .dimensions = &sRoomBgMap_0812118C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 768, .pixelHeight = 512, .dimensions = &sRoomBgMap_0812149C },  /* BG2 */
    { .layer = 31, .scrollMode = 13, .control = 0x1f48, .pixelWidth = 342, .pixelHeight = 384, .dimensions = &sRoomBgMap_081216AC },  /* BG3 */
};

struct RoomResourceLoad sCorridor15Gfx[] = {
    { sRoomGfx_081198D8, 16, 0, 4 },
    { sRoomGfx_081198E0, 20, 0, 4 },
    { sRoomGfx_081198F8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sCorridor15Palettes[] = {
    { sRoomPalette_0811A320, 0, 16, 10 },
    { NULL },
};

struct RoomTransitionPart sCorridor15Exits[] = {
    { .destination = &sCorridor33, .cellY = -1, .entryXOffset = 65520 },
    { .destination = &sCorridor37, .cellX = 3, .unk_8 = 0xffd0 },
    { .destination = &sCorridor13, .cellX = -1, .cellY = 1, .unk_8 = 0xffd0 },
    { .destination = &sCorridor18, .cellX = 3, .cellY = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sCorridor15 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sCorridor15Layers,
    .graphicsLoads = sCorridor15Gfx,
    .paletteLoads = sCorridor15Palettes,
    .entityRecords = sCorridor15Entities,
    .roomParts = sCorridor15Exits,
    .unk_1C = 0x4,
    .mapX = 18,
    .mapY = 15,
};

/*
 * Room 16: map cell (17, 22), 5 x 1 screens. Enemies: Killer Fish, Bat.
 * Items: Blue soul 1.
 */
struct RoomBgLayerDefinition sCorridor16Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 1280, .pixelHeight = 256, .dimensions = &sRoomBgMap_08121BCC },  /* BG1 */
    { .layer = 6, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 1280, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812193C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 1280, .pixelHeight = 256, .dimensions = &sRoomBgMap_08121E5C },  /* BG3 */
};

struct RoomResourceLoad sCorridor16Gfx[] = {
    { sRoomGfx_081198C8, 16, 0, 4 },
    { sRoomGfx_081198D0, 20, 0, 3 },
    { NULL },
};

struct RoomResourceLoad sCorridor16Palettes[] = {
    { sRoomPalette_0811A320, 0, 0, 10 },
    { NULL },
};

struct RoomTransitionPart sCorridor16Exits[] = {
    { .destination = &sCorridor35, .cellX = -1, .cameraY = 256 },
    { .destination = &sCorridor17, .cellX = 3, .cellY = -1, .entryXOffset = 65520, .unk_8 = 0x30, .cameraY = 256 },
    { .destination = &sCorridor28, .cellX = 5, .unk_8 = 0xffd0 },
};

struct RoomDefinition sCorridor16 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sCorridor16Layers,
    .graphicsLoads = sCorridor16Gfx,
    .paletteLoads = sCorridor16Palettes,
    .entityRecords = sCorridor16Entities,
    .roomParts = sCorridor16Exits,
    .unk_1C = 0x3,
    .blendControl = 0x1a44,
    .mapX = 17,
    .mapY = 22,
};

/* Room 17: map cell (20, 20), 1 x 2 screens. */
struct RoomBgLayerDefinition sCorridor17Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_08121F6C },  /* BG1 */
    { .layer = 27, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 512 },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0812207C },  /* BG3 */
};

struct RoomResourceLoad sCorridor17Gfx[] = {
    { sRoomGfx_081198C8, 16, 0, 4 },
    { sRoomGfx_081198D0, 20, 0, 3 },
    { NULL },
};

struct RoomResourceLoad sCorridor17Palettes[] = {
    { sRoomPalette_0811A320, 0, 0, 10 },
    { NULL },
};

struct RoomTransitionPart sCorridor17Exits[] = {
    { .destination = &sCorridor19, .cellX = 1, .unk_8 = 0xffd0 },
    { .destination = &sCorridor16, .cellY = 2, .unk_8 = 0xffd0, .cameraX = 784 },
};

struct RoomDefinition sCorridor17 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sCorridor17Layers,
    .graphicsLoads = sCorridor17Gfx,
    .paletteLoads = sCorridor17Palettes,
    .entityRecords = sCorridor17Entities,
    .roomParts = sCorridor17Exits,
    .unk_1C = 0x2,
    .mapX = 20,
    .mapY = 20,
};

/*
 * Room 18: map cell (21, 16), 7 x 1 screens. Enemies: Ghost, Zombie Soldier,
 * Peeping Eye.
 */
struct RoomBgLayerDefinition sCorridor18Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 1792, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812240C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 1792, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812279C },  /* BG2 */
    { .layer = 31, .scrollMode = 2, .control = 0x1f48, .pixelWidth = 1792, .pixelHeight = 256, .dimensions = &sRoomBgMap_081229AC },  /* BG3 */
};

struct RoomResourceLoad sCorridor18Gfx[] = {
    { sRoomGfx_081198D8, 16, 0, 4 },
    { sRoomGfx_081198E0, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sCorridor18Palettes[] = {
    { sRoomPalette_0811A320, 0, 16, 8 },
    { NULL },
};

struct RoomTransitionPart sCorridor18Exits[] = {
    { .destination = &sCorridor15, .cellX = -1, .cameraX = 528, .cameraY = 256 },
    { .destination = &sCorridor20, .cellX = 7, .cameraY = 512 },
};

struct RoomDefinition sCorridor18 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sCorridor18Layers,
    .graphicsLoads = sCorridor18Gfx,
    .paletteLoads = sCorridor18Palettes,
    .entityRecords = sCorridor18Entities,
    .roomParts = sCorridor18Exits,
    .unk_1C = 0x2,
    .mapX = 21,
    .mapY = 16,
};

/* Room 19: map cell (21, 20), 1 x 1 screen. */
struct RoomBgLayerDefinition sCorridor19Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08122A3C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08122ACC },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sCorridor19Gfx[] = {
    { sRoomGfx_081198C8, 16, 0, 4 },
    { sRoomGfx_081198D0, 20, 0, 3 },
    { NULL },
};

struct RoomResourceLoad sCorridor19Palettes[] = {
    { sRoomPalette_0811A320, 0, 0, 7 },
    { NULL },
};

struct RoomTransitionPart sCorridor19Exits[] = {
    { .destination = &sCorridor17, .cellX = -1 },
    { .destination = &sCorridor27, .cellX = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sCorridor19 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sCorridor19Layers,
    .graphicsLoads = sCorridor19Gfx,
    .paletteLoads = sCorridor19Palettes,
    .entityRecords = sCorridor19Entities,
    .roomParts = sCorridor19Exits,
    .unk_1C = 0x2,
    .mapX = 21,
    .mapY = 20,
};

/*
 * Room 20: map cell (28, 14), 2 x 3 screens. Enemies: Killer Doll, Skeleton,
 * Peeping Eye.
 */
struct RoomBgLayerDefinition sCorridor20Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 768, .dimensions = &sRoomBgMap_08122DDC },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 768, .dimensions = &sRoomBgMap_081230EC },  /* BG2 */
    { .layer = 31, .scrollMode = 13, .control = 0x1f48, .pixelWidth = 342, .pixelHeight = 448, .dimensions = &sRoomBgMap_081232FC },  /* BG3 */
};

struct RoomResourceLoad sCorridor20Gfx[] = {
    { sRoomGfx_081198D8, 16, 0, 4 },
    { sRoomGfx_081198E0, 20, 0, 4 },
    { sRoomGfx_081198F8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sCorridor20Palettes[] = {
    { sRoomPalette_0811A320, 0, 16, 10 },
    { NULL },
};

struct RoomTransitionPart sCorridor20Exits[] = {
    { .destination = &sCorridor21, .cellX = 1, .cellY = -1, .entryXOffset = 65520 },
    { .destination = &sCorridor18, .cellX = -1, .cellY = 2, .unk_8 = 0xffd0, .cameraX = 1552 },
    { .destination = &sCorridor22, .cellX = 2, .cellY = 2, .unk_8 = 0xffd0 },
};

struct RoomDefinition sCorridor20 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sCorridor20Layers,
    .graphicsLoads = sCorridor20Gfx,
    .paletteLoads = sCorridor20Palettes,
    .entityRecords = sCorridor20Entities,
    .roomParts = sCorridor20Exits,
    .unk_1C = 0x3,
    .mapX = 28,
    .mapY = 14,
};

/* Room 21: map cell (29, 13), 1 x 1 screen. */
struct RoomBgLayerDefinition sCorridor21Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812338C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812341C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sCorridor21Gfx[] = {
    { sRoomGfx_081198D8, 16, 0, 4 },
    { sRoomGfx_081198E0, 20, 0, 4 },
    { sRoomGfx_081198F8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sCorridor21Palettes[] = {
    { sRoomPalette_0811A320, 0, 16, 10 },
    { NULL },
};

struct RoomTransitionPart sCorridor21Exits[] = {
    { .destination = &sCorridor29, .cellX = -1, .unk_8 = 0xffd0 },
    { .destination = &sCorridor20, .cellY = 1, .cameraX = 272 },
};

struct RoomDefinition sCorridor21 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sCorridor21Layers,
    .graphicsLoads = sCorridor21Gfx,
    .paletteLoads = sCorridor21Palettes,
    .entityRecords = sCorridor21Entities,
    .roomParts = sCorridor21Exits,
    .unk_1C = 0x2,
    .mapX = 29,
    .mapY = 13,
};

/* Room 22: map cell (30, 16), 5 x 1 screens. Enemies: Zombie, Skeleton. */
struct RoomBgLayerDefinition sCorridor22Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 1280, .pixelHeight = 256, .dimensions = &sRoomBgMap_081236AC },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 1280, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812393C },  /* BG2 */
    { .layer = 31, .scrollMode = 2, .control = 0x1f48, .pixelWidth = 1280, .pixelHeight = 256, .dimensions = &sRoomBgMap_08123ACC },  /* BG3 */
};

struct RoomResourceLoad sCorridor22Gfx[] = {
    { sRoomGfx_081198D8, 16, 0, 4 },
    { sRoomGfx_081198E0, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sCorridor22Palettes[] = {
    { sRoomPalette_0811A320, 0, 16, 8 },
    { NULL },
};

struct RoomTransitionPart sCorridor22Exits[] = {
    { .destination = &sCorridor20, .cellX = -1, .cameraX = 272, .cameraY = 512 },
    { .destination = &sCorridor23, .cellX = 5, .cameraY = 256 },
};

struct RoomDefinition sCorridor22 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sCorridor22Layers,
    .graphicsLoads = sCorridor22Gfx,
    .paletteLoads = sCorridor22Palettes,
    .entityRecords = sCorridor22Entities,
    .roomParts = sCorridor22Exits,
    .unk_1C = 0x2,
    .mapX = 30,
    .mapY = 16,
};

/* Room 23: map cell (35, 15), 1 x 2 screens. Enemies: Skeleton Knight. */
struct RoomBgLayerDefinition sCorridor23Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_08123BDC },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_08123CEC },  /* BG2 */
    { .layer = 31, .scrollMode = 13, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 416, .dimensions = &sRoomBgMap_08123D7C },  /* BG3 */
};

struct RoomResourceLoad sCorridor23Gfx[] = {
    { sRoomGfx_081198E8, 16, 0, 4 },
    { sRoomGfx_081198F0, 20, 0, 4 },
    { sRoomGfx_081198C0, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sCorridor23Palettes[] = {
    { sRoomPalette_0811A320, 0, 32, 9 },
    { NULL },
};

struct RoomTransitionPart sCorridor23Exits[] = {
    { .destination = &sCorridor30, .cellX = 1, .unk_8 = 0xffd0 },
    { .destination = &sCorridor22, .cellX = -1, .cellY = 1, .unk_8 = 0xffd0, .cameraX = 1040 },
    { .destination = &sCorridor24, .cellX = 1, .cellY = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sCorridor23 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sCorridor23Layers,
    .graphicsLoads = sCorridor23Gfx,
    .paletteLoads = sCorridor23Palettes,
    .entityRecords = sCorridor23Entities,
    .roomParts = sCorridor23Exits,
    .unk_1C = 0x3,
    .mapX = 35,
    .mapY = 15,
};

/*
 * Room 24: map cell (36, 16), 3 x 1 screens. Enemies: Tiny Devil, Skull
 * Archer, Blue Crow, Rock Armor.
 */
struct RoomBgLayerDefinition sCorridor24Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 768, .pixelHeight = 256, .dimensions = &sRoomBgMap_08123F0C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 768, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812409C },  /* BG2 */
    { .layer = 31, .scrollMode = 2, .control = 0x1f48, .pixelWidth = 768, .pixelHeight = 256, .dimensions = &sRoomBgMap_081241AC },  /* BG3 */
};

struct RoomResourceLoad sCorridor24Gfx[] = {
    { sRoomGfx_081198D8, 16, 0, 4 },
    { sRoomGfx_081198E0, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sCorridor24Palettes[] = {
    { sRoomPalette_0811A320, 0, 16, 8 },
    { NULL },
};

struct RoomTransitionPart sCorridor24Exits[] = {
    { .destination = &sCorridor23, .cellX = -1, .cameraY = 256 },
    { .destination = &sCorridor25, .cellX = 3 },
};

struct RoomDefinition sCorridor24 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sCorridor24Layers,
    .graphicsLoads = sCorridor24Gfx,
    .paletteLoads = sCorridor24Palettes,
    .entityRecords = sCorridor24Entities,
    .roomParts = sCorridor24Exits,
    .unk_1C = 0x2,
    .mapX = 36,
    .mapY = 16,
};

/* Room 25: map cell (39, 16), 1 x 2 screens. Items: Yasutsuna. */
struct RoomBgLayerDefinition sCorridor25Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_081242BC },  /* BG1 */
    { .layer = 27, .scrollMode = 13, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 432, .dimensions = &sRoomBgMap_081243CC },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812445C },  /* BG3 */
};

struct RoomResourceLoad sCorridor25Gfx[] = {
    { sRoomGfx_081198E8, 16, 0, 2 },
    { sRoomGfx_08119900, 18, 0, 2 },
    { sRoomGfx_081198F0, 20, 0, 2 },
    { sRoomGfx_081198D0, 22, 3, 1 },
    { sRoomGfx_081198F0, 23, 3, 1 },
    { sRoomGfx_081198C0, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sCorridor25Palettes[] = {
    { sRoomPalette_0811A320, 0, 44, 1 },
    { sRoomPalette_0811A320, 1, 39, 1 },
    { sRoomPalette_0811A320, 2, 34, 1 },
    { sRoomPalette_0811A320, 3, 40, 1 },
    { sRoomPalette_0811A320, 4, 36, 5 },
    { NULL },
};

struct RoomTransitionPart sCorridor25Exits[] = {
    { .destination = &sCorridor24, .cellX = -1, .unk_8 = 0xffd0, .cameraX = 528 },
    { .destination = &sCorridor31, .cellX = 1, .unk_8 = 0xffd0 },
    { .destination = &sCorridor43, .cellX = -1, .cellY = 1, .cameraX = 272 },
    { .destination = &sCorridor26, .cellX = 1, .cellY = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sCorridor25 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sCorridor25Layers,
    .graphicsLoads = sCorridor25Gfx,
    .paletteLoads = sCorridor25Palettes,
    .entityRecords = sCorridor25Entities,
    .roomParts = sCorridor25Exits,
    .unk_1C = 0x4,
    .mapX = 39,
    .mapY = 16,
};

/* Room 26: map cell (40, 17), 2 x 1 screens. */
struct RoomBgLayerDefinition sCorridor26Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812456C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812467C },  /* BG2 */
    { .layer = 31, .scrollMode = 13, .control = 0x1f48, .pixelWidth = 416, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812478C },  /* BG3 */
};

struct RoomResourceLoad sCorridor26Gfx[] = {
    { sRoomGfx_081198D8, 16, 0, 4 },
    { sRoomGfx_081198E0, 20, 0, 4 },
    { sRoomGfx_081198F8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sCorridor26Palettes[] = {
    { sRoomPalette_0811A320, 0, 16, 10 },
    { NULL },
};

struct RoomTransitionPart sCorridor26Exits[] = {
    { .destination = &sCorridor25, .cellX = -1, .cameraY = 256 },
    { .destination = &sCorridor32, .cellX = 2, .unk_8 = 0xffd0 },
};

struct RoomDefinition sCorridor26 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sCorridor26Layers,
    .graphicsLoads = sCorridor26Gfx,
    .paletteLoads = sCorridor26Palettes,
    .entityRecords = sCorridor26Entities,
    .roomParts = sCorridor26Exits,
    .unk_1C = 0x2,
    .mapX = 40,
    .mapY = 17,
};

/* Room 27: map cell (22, 20), 1 x 1 screen. Transition room. */
struct RoomBgLayerDefinition sCorridor27Layers[] = {
    { .layer = 6, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D4DC },  /* BG1 */
    { .layer = 22, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D56C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D5FC },  /* BG3 */
};

struct RoomResourceLoad sCorridor27Gfx[] = {
    { sRoomGfx_08119888, 16, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sCorridor27Palettes[] = {
    { sRoomPalette_08119F58, 0, 0, 4 },
    { NULL },
};

struct RoomTransitionPart sCorridor27Exits[] = {
    { .destination = &sCorridor19, .cellX = -1, .unk_8 = 0xffd0 },
    { .destination = &sGarden01, .cellX = 1, .cameraY = 256 },
};

struct RoomDefinition sCorridor27 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sCorridor27Layers,
    .graphicsLoads = sCorridor27Gfx,
    .paletteLoads = sCorridor27Palettes,
    .entityRecords = sCorridor27Entities,
    .roomParts = sCorridor27Exits,
    .unk_1C = 0x2,
    .mapX = 22,
    .mapY = 20,
};

/* Room 28: map cell (22, 22), 1 x 1 screen. Transition room. */
struct RoomBgLayerDefinition sCorridor28Layers[] = {
    { .layer = 6, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D4DC },  /* BG1 */
    { .layer = 22, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D56C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D5FC },  /* BG3 */
};

struct RoomResourceLoad sCorridor28Gfx[] = {
    { sRoomGfx_08119888, 16, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sCorridor28Palettes[] = {
    { sRoomPalette_08119F58, 0, 0, 4 },
    { NULL },
};

struct RoomTransitionPart sCorridor28Exits[] = {
    { .destination = &sCorridor16, .cellX = -1, .unk_8 = 0xffd0, .cameraX = 1040 },
    { .destination = &sReservoir17, .cellX = 1 },
};

struct RoomDefinition sCorridor28 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sCorridor28Layers,
    .graphicsLoads = sCorridor28Gfx,
    .paletteLoads = sCorridor28Palettes,
    .entityRecords = sCorridor28Entities,
    .roomParts = sCorridor28Exits,
    .unk_1C = 0x2,
    .mapX = 22,
    .mapY = 22,
};

/* Room 29: map cell (28, 13), 1 x 1 screen. Transition room. */
struct RoomBgLayerDefinition sCorridor29Layers[] = {
    { .layer = 6, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D4DC },  /* BG1 */
    { .layer = 22, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D56C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D5FC },  /* BG3 */
};

struct RoomResourceLoad sCorridor29Gfx[] = {
    { sRoomGfx_08119888, 16, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sCorridor29Palettes[] = {
    { sRoomPalette_08119F58, 0, 0, 4 },
    { NULL },
};

struct RoomTransitionPart sCorridor29Exits[] = {
    { .destination = &sTopFloor10, .cellX = -1, .unk_8 = 0xffd0, .cameraX = 272 },
    { .destination = &sCorridor21, .cellX = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sCorridor29 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sCorridor29Layers,
    .graphicsLoads = sCorridor29Gfx,
    .paletteLoads = sCorridor29Palettes,
    .entityRecords = sCorridor29Entities,
    .roomParts = sCorridor29Exits,
    .unk_1C = 0x2,
    .mapX = 28,
    .mapY = 13,
};

/* Room 30: map cell (36, 15), 1 x 1 screen. Transition room. */
struct RoomBgLayerDefinition sCorridor30Layers[] = {
    { .layer = 6, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D4DC },  /* BG1 */
    { .layer = 22, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D56C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D5FC },  /* BG3 */
};

struct RoomResourceLoad sCorridor30Gfx[] = {
    { sRoomGfx_08119888, 16, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sCorridor30Palettes[] = {
    { sRoomPalette_08119F58, 0, 0, 4 },
    { NULL },
};

struct RoomTransitionPart sCorridor30Exits[] = {
    { .destination = &sCorridor23, .cellX = -1 },
    { .destination = &sClockTower33, .cellX = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sCorridor30 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sCorridor30Layers,
    .graphicsLoads = sCorridor30Gfx,
    .paletteLoads = sCorridor30Palettes,
    .entityRecords = sCorridor30Entities,
    .roomParts = sCorridor30Exits,
    .unk_1C = 0x2,
    .mapX = 36,
    .mapY = 15,
};

/* Room 31: map cell (40, 16), 1 x 1 screen. Save room. */
struct RoomBgLayerDefinition sCorridor31Layers[] = {
    { .layer = 22, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D17C },  /* BG1 */
    { .layer = 27, .scrollMode = 35, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D20C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D29C },  /* BG3 */
};

struct RoomResourceLoad sCorridor31Gfx[] = {
    { sRoomGfx_08119870, 16, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sCorridor31Palettes[] = {
    { sRoomPalette_08119C10, 0, 0, 6 },
    { NULL },
};

struct RoomTransitionPart sCorridor31Exits[] = {
    { .destination = &sCorridor25, .cellX = -1 },
};

struct RoomDefinition sCorridor31 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sCorridor31Layers,
    .graphicsLoads = sCorridor31Gfx,
    .paletteLoads = sCorridor31Palettes,
    .entityRecords = sCorridor14Entities,
    .roomParts = sCorridor31Exits,
    .unk_1C = 0x1,
    .mapX = 40,
    .mapY = 16,
};

/* Room 32: map cell (42, 17), 1 x 1 screen. Transition room. */
struct RoomBgLayerDefinition sCorridor32Layers[] = {
    { .layer = 6, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D4DC },  /* BG1 */
    { .layer = 22, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D56C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D5FC },  /* BG3 */
};

struct RoomResourceLoad sCorridor32Gfx[] = {
    { sRoomGfx_08119888, 16, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sCorridor32Palettes[] = {
    { sRoomPalette_08119F58, 0, 0, 4 },
    { NULL },
};

struct RoomTransitionPart sCorridor32Exits[] = {
    { .destination = &sCorridor26, .cellX = -1, .unk_8 = 0xffd0, .cameraX = 272 },
    { .destination = &sChapel04, .cellX = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sCorridor32 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sCorridor32Layers,
    .graphicsLoads = sCorridor32Gfx,
    .paletteLoads = sCorridor32Palettes,
    .entityRecords = sCorridor32Entities,
    .roomParts = sCorridor32Exits,
    .unk_1C = 0x2,
    .mapX = 42,
    .mapY = 17,
};

/* Room 33: map cell (18, 14), 1 x 1 screen. */
struct RoomBgLayerDefinition sCorridor33Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812481C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_081248AC },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sCorridor33Gfx[] = {
    { sRoomGfx_081198D8, 16, 0, 4 },
    { sRoomGfx_081198E0, 20, 0, 4 },
    { sRoomGfx_081198F8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sCorridor33Palettes[] = {
    { sRoomPalette_0811A320, 0, 16, 10 },
    { NULL },
};

struct RoomTransitionPart sCorridor33Exits[] = {
    { .destination = &sCorridor34, .cellX = 1, .unk_8 = 0xffd0 },
    { .destination = &sCorridor15, .cellY = 1, .cameraX = 16 },
};

struct RoomDefinition sCorridor33 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sCorridor33Layers,
    .graphicsLoads = sCorridor33Gfx,
    .paletteLoads = sCorridor33Palettes,
    .entityRecords = sCorridor33Entities,
    .roomParts = sCorridor33Exits,
    .unk_1C = 0x2,
    .mapX = 18,
    .mapY = 14,
};

/* Room 34: map cell (19, 14), 1 x 1 screen. Transition room. */
struct RoomBgLayerDefinition sCorridor34Layers[] = {
    { .layer = 6, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D4DC },  /* BG1 */
    { .layer = 22, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D56C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D5FC },  /* BG3 */
};

struct RoomResourceLoad sCorridor34Gfx[] = {
    { sRoomGfx_08119888, 16, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sCorridor34Palettes[] = {
    { sRoomPalette_08119F58, 0, 0, 4 },
    { NULL },
};

struct RoomTransitionPart sCorridor34Exits[] = {
    { .destination = &sCorridor33, .cellX = -1, .unk_8 = 0xffd0 },
    { .destination = &sQuarters16, .cellX = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sCorridor34 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sCorridor34Layers,
    .graphicsLoads = sCorridor34Gfx,
    .paletteLoads = sCorridor34Palettes,
    .entityRecords = sCorridor34Entities,
    .roomParts = sCorridor34Exits,
    .unk_1C = 0x2,
    .mapX = 19,
    .mapY = 14,
};

/*
 * Room 35: map cell (16, 21), 1 x 2 screens. Enemies: Bat, Peeping Eye.
 * Items: Castle Map 1.
 */
struct RoomBgLayerDefinition sCorridor35Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_081249BC },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_08124ACC },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 512 },  /* BG3 */
};

struct RoomResourceLoad sCorridor35Gfx[] = {
    { sRoomGfx_081198C8, 16, 0, 4 },
    { sRoomGfx_081198D0, 20, 0, 3 },
    { NULL },
};

struct RoomResourceLoad sCorridor35Palettes[] = {
    { sRoomPalette_0811A320, 0, 0, 7 },
    { sRoomPalette_0811A320, 7, 40, 1 },
    { NULL },
};

struct RoomTransitionPart sCorridor35Exits[] = {
    { .destination = &sCorridor12, .cellY = -1, .unk_8 = 0x30, .cameraY = 1024 },
    { .destination = &sCorridor10, .cellX = -1, .unk_8 = 0xffd0, .cameraX = 272 },
    { .destination = &sCorridor14, .cellX = 1, .unk_8 = 0xffd0 },
    { .destination = &sCorridor11, .cellX = -1, .cellY = 1, .unk_8 = 0xffd0 },
    { .destination = &sCorridor16, .cellX = 1, .cellY = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sCorridor35 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sCorridor35Layers,
    .graphicsLoads = sCorridor35Gfx,
    .paletteLoads = sCorridor35Palettes,
    .entityRecords = sCorridor35Entities,
    .roomParts = sCorridor35Exits,
    .unk_1C = 0x5,
    .mapX = 16,
    .mapY = 21,
};

/* Room 36: map cell (9, 22), 1 x 1 screen. Save room. */
struct RoomBgLayerDefinition sCorridor36Layers[] = {
    { .layer = 22, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D17C },  /* BG1 */
    { .layer = 27, .scrollMode = 35, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D20C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D29C },  /* BG3 */
};

struct RoomResourceLoad sCorridor36Gfx[] = {
    { sRoomGfx_08119870, 16, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sCorridor36Palettes[] = {
    { sRoomPalette_08119C10, 0, 0, 6 },
    { NULL },
};

struct RoomTransitionPart sCorridor36Exits[] = {
    { .destination = &sCorridor05, .cellX = -1, .cameraX = 272, .cameraY = 256 },
};

struct RoomDefinition sCorridor36 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sCorridor36Layers,
    .graphicsLoads = sCorridor36Gfx,
    .paletteLoads = sCorridor36Palettes,
    .entityRecords = sCorridor14Entities,
    .roomParts = sCorridor36Exits,
    .unk_1C = 0x1,
    .mapX = 9,
    .mapY = 22,
};

/*
 * Room 37: map cell (21, 15), 3 x 1 screens. Enemies: Axe Armor, Skull
 * Archer.
 */
struct RoomBgLayerDefinition sCorridor37Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 768, .pixelHeight = 256, .dimensions = &sRoomBgMap_08124C5C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 768, .pixelHeight = 256, .dimensions = &sRoomBgMap_08124DEC },  /* BG2 */
    { .layer = 31, .scrollMode = 11, .control = 0x1f48, .pixelWidth = 342, .pixelHeight = 256, .dimensions = &sRoomBgMap_08124EFC },  /* BG3 */
};

struct RoomResourceLoad sCorridor37Gfx[] = {
    { sRoomGfx_081198D8, 16, 0, 4 },
    { sRoomGfx_081198E0, 20, 0, 4 },
    { sRoomGfx_081198F8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sCorridor37Palettes[] = {
    { sRoomPalette_0811A320, 0, 16, 10 },
    { NULL },
};

struct RoomTransitionPart sCorridor37Exits[] = {
    { .destination = &sCorridor15, .cellX = -1, .cameraX = 528 },
    { .destination = &sCorridor38, .cellX = 3, .cameraY = 256 },
};

struct RoomDefinition sCorridor37 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sCorridor37Layers,
    .graphicsLoads = sCorridor37Gfx,
    .paletteLoads = sCorridor37Palettes,
    .entityRecords = sCorridor37Entities,
    .roomParts = sCorridor37Exits,
    .unk_1C = 0x2,
    .mapX = 21,
    .mapY = 15,
};

/*
 * Room 38: map cell (24, 14), 3 x 2 screens. Enemies: Bat, Axe Armor,
 * Skeleton Knight. Items: Armor Of Fire, Potion.
 */
struct RoomBgLayerDefinition sCorridor38Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 768, .pixelHeight = 512, .dimensions = &sRoomBgMap_0812520C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 768, .pixelHeight = 512, .dimensions = &sRoomBgMap_0812551C },  /* BG2 */
    { .layer = 31, .scrollMode = 13, .control = 0x1f48, .pixelWidth = 342, .pixelHeight = 384, .dimensions = &sRoomBgMap_0812572C },  /* BG3 */
};

struct RoomResourceLoad sCorridor38Gfx[] = {
    { sRoomGfx_081198D8, 16, 0, 4 },
    { sRoomGfx_081198E0, 20, 0, 4 },
    { sRoomGfx_081198F8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sCorridor38Palettes[] = {
    { sRoomPalette_0811A320, 0, 16, 10 },
    { NULL },
};

struct RoomTransitionPart sCorridor38Exits[] = {
    { .destination = &sCorridor39, .cellX = 3, .unk_8 = 0xffd0 },
    { .destination = &sCorridor37, .cellX = -1, .cellY = 1, .unk_8 = 0xffd0, .cameraX = 528 },
    { .destination = &sCorridor40, .cellX = 3, .cellY = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sCorridor38 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sCorridor38Layers,
    .graphicsLoads = sCorridor38Gfx,
    .paletteLoads = sCorridor38Palettes,
    .entityRecords = sCorridor38Entities,
    .roomParts = sCorridor38Exits,
    .unk_1C = 0x3,
    .mapX = 24,
    .mapY = 14,
};

/*
 * Room 39: map cell (27, 14), 1 x 1 screen. Enemies: Catoblepas. Items:
 * Copper Plate.
 */
struct RoomBgLayerDefinition sCorridor39Layers[] = {
    { .layer = 22, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_081257BC },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812584C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_081258DC },  /* BG3 */
};

struct RoomResourceLoad sCorridor39Gfx[] = {
    { sRoomGfx_081198D8, 16, 0, 4 },
    { sRoomGfx_081198E0, 20, 0, 4 },
    { sRoomGfx_081198F8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sCorridor39Palettes[] = {
    { sRoomPalette_0811A320, 0, 16, 10 },
    { NULL },
};

struct RoomTransitionPart sCorridor39Exits[] = {
    { .destination = &sCorridor38, .cellX = -1, .cameraX = 528 },
};

struct RoomDefinition sCorridor39 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sCorridor39Layers,
    .graphicsLoads = sCorridor39Gfx,
    .paletteLoads = sCorridor39Palettes,
    .entityRecords = sCorridor39Entities,
    .roomParts = sCorridor39Exits,
    .unk_1C = 0x1,
    .mapX = 27,
    .mapY = 14,
};

/*
 * Room 40: map cell (27, 15), 1 x 1 screen. Enemies: White Dragon. Items:
 * Scarf.
 */
struct RoomBgLayerDefinition sCorridor40Layers[] = {
    { .layer = 22, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812596C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_081259FC },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08125A8C },  /* BG3 */
};

struct RoomResourceLoad sCorridor40Gfx[] = {
    { sRoomGfx_081198D8, 16, 0, 4 },
    { sRoomGfx_081198E0, 20, 0, 4 },
    { sRoomGfx_081198F8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sCorridor40Palettes[] = {
    { sRoomPalette_0811A320, 0, 16, 10 },
    { NULL },
};

struct RoomTransitionPart sCorridor40Exits[] = {
    { .destination = &sCorridor38, .cellX = -1, .cameraX = 528, .cameraY = 256 },
};

struct RoomDefinition sCorridor40 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sCorridor40Layers,
    .graphicsLoads = sCorridor40Gfx,
    .paletteLoads = sCorridor40Palettes,
    .entityRecords = sCorridor40Entities,
    .roomParts = sCorridor40Exits,
    .unk_1C = 0x1,
    .mapX = 27,
    .mapY = 15,
};

/* Room 41: map cell (33, 18), 1 x 1 screen. Items: gold. */
struct RoomBgLayerDefinition sCorridor41Layers[] = {
    { .layer = 22, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08125B1C },  /* BG1 */
    { .layer = 27, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08125BAC },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sCorridor41Gfx[] = {
    { sRoomGfx_081198C8, 16, 0, 4 },
    { sRoomGfx_081198D0, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sCorridor41Palettes[] = {
    { sRoomPalette_0811A320, 0, 0, 6 },
    { NULL },
};

struct RoomTransitionPart sCorridor41Exits[] = {
    { .destination = &sCorridor42, .cellX = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sCorridor41 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sCorridor41Layers,
    .graphicsLoads = sCorridor41Gfx,
    .paletteLoads = sCorridor41Palettes,
    .entityRecords = sCorridor41Entities,
    .roomParts = sCorridor41Exits,
    .unk_1C = 0x1,
    .mapX = 33,
    .mapY = 18,
};

/* Room 42: map cell (34, 18), 3 x 1 screens. Enemies: Bat, Killer Fish. */
struct RoomBgLayerDefinition sCorridor42Layers[] = {
    { .layer = 27, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 768, .pixelHeight = 256, .dimensions = &sRoomBgMap_08125ECC },  /* BG1 */
    { .layer = 6, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 768, .pixelHeight = 256, .dimensions = &sRoomBgMap_08125D3C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 768, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812605C },  /* BG3 */
};

struct RoomResourceLoad sCorridor42Gfx[] = {
    { sRoomGfx_081198C8, 16, 0, 4 },
    { sRoomGfx_081198D0, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sCorridor42Palettes[] = {
    { sRoomPalette_0811A320, 0, 0, 6 },
    { NULL },
};

struct RoomTransitionPart sCorridor42Exits[] = {
    { .destination = &sCorridor41, .cellX = -1, .unk_8 = 0xffd0 },
    { .destination = &sCorridor43, .cellX = 3, .cameraY = 256 },
};

struct RoomDefinition sCorridor42 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sCorridor42Layers,
    .graphicsLoads = sCorridor42Gfx,
    .paletteLoads = sCorridor42Palettes,
    .entityRecords = sCorridor42Entities,
    .roomParts = sCorridor42Exits,
    .unk_1C = 0x2,
    .blendControl = 0x1a44,
    .mapX = 34,
    .mapY = 18,
};

/*
 * Room 43: map cell (37, 17), 2 x 2 screens. Enemies: Merman, Zombie
 * Soldier.
 */
struct RoomBgLayerDefinition sCorridor43Layers[] = {
    { .layer = 27, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 512, .dimensions = &sRoomBgMap_0812647C },  /* BG1 */
    { .layer = 6, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 512, .dimensions = &sRoomBgMap_0812626C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 512, .dimensions = &sRoomBgMap_0812668C },  /* BG3 */
};

struct RoomResourceLoad sCorridor43Gfx[] = {
    { sRoomGfx_081198C8, 16, 0, 4 },
    { sRoomGfx_081198D0, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sCorridor43Palettes[] = {
    { sRoomPalette_0811A320, 0, 0, 6 },
    { NULL },
};

struct RoomTransitionPart sCorridor43Exits[] = {
    { .destination = &sCorridor25, .cellX = 2, .cameraY = 256 },
    { .destination = &sCorridor42, .cellX = -1, .cellY = 1, .unk_8 = 0xffd0, .cameraX = 528 },
    { .destination = &sCorridor44, .cellX = 2, .cellY = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sCorridor43 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sCorridor43Layers,
    .graphicsLoads = sCorridor43Gfx,
    .paletteLoads = sCorridor43Palettes,
    .entityRecords = sCorridor43Entities,
    .roomParts = sCorridor43Exits,
    .unk_1C = 0x3,
    .blendControl = 0x1a44,
    .mapX = 37,
    .mapY = 17,
};

/*
 * Room 44: map cell (39, 18), 1 x 1 screen. Enemies: Zombie Soldier. Items:
 * Potion.
 */
struct RoomBgLayerDefinition sCorridor44Layers[] = {
    { .layer = 22, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812671C },  /* BG1 */
    { .layer = 27, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_081267AC },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sCorridor44Gfx[] = {
    { sRoomGfx_081198C8, 16, 0, 4 },
    { sRoomGfx_081198D0, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sCorridor44Palettes[] = {
    { sRoomPalette_0811A320, 0, 0, 6 },
    { NULL },
};

struct RoomTransitionPart sCorridor44Exits[] = {
    { .destination = &sCorridor43, .cellX = -1, .cameraX = 272, .cameraY = 256 },
};

struct RoomDefinition sCorridor44 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sCorridor44Layers,
    .graphicsLoads = sCorridor44Gfx,
    .paletteLoads = sCorridor44Palettes,
    .entityRecords = sCorridor44Entities,
    .roomParts = sCorridor44Exits,
    .unk_1C = 0x1,
    .mapX = 39,
    .mapY = 18,
};

struct RoomEntityRecord sCorridor00Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x4 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x6 },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x5 },
    { .x = 456, .y = 144, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 384, .y = 184, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_ARMOR, .spawnParam0 = 0x47, .spawnParam1 = ITEM_ID_LUCKY_CHARM - ITEM_ID_FIRST_ARMOR },
    { .x = 296, .y = 336, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 120, .y = 368, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 120, .y = 448, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 120, .y = 703, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_EVENT_SCENE_CONTROLLER, .flags = 0x1, .spawnParam0 = 0x3, .spawnParam1 = 0x3a },
    { .x = 138, .y = 704, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_EVENT_SCENE_CONTROLLER, .flags = 0x1, .spawnParam0 = 0x1b },
    { .x = 277, .y = 704, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_EVENT_SCENE_CONTROLLER, .flags = 0x1, .spawnParam0 = 0x1a },
    { .x = 106, .y = 704, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_EVENT_SCENE_CONTROLLER, .flags = 0x1, .spawnParam0 = 0x1c },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sCorridor01Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_WARP_ROOM },
    { .x = 224, .y = 160, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_SAVE_WARP_ROOM_WALL },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sCorridor02Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x4 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x6 },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1 },
    { .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_WINGED_SKELETON, .flags = 0x1 },
    { .x = 56, .y = 176, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE, .spawnParam0 = 0x1, .spawnParam1 = 0x2 },
    { .x = 80, .y = 208, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_KILLER_DOLL },
    { .x = 432, .y = 240, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_KILLER_DOLL },
    { .x = 456, .y = 208, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE, .spawnParam0 = 0x1, .spawnParam1 = 0x2 },
    { .x = 256, .y = 376, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ZOMBIE_OFFICER },
    { .x = 216, .y = 448, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE, .spawnParam1 = 0x1 },
    { .x = 296, .y = 448, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 256, .y = 472, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_WEAPON, .spawnParam0 = 0x21, .spawnParam1 = ITEM_ID_VJAYA - ITEM_ID_FIRST_WEAPON },
    { .x = 456, .y = 584, .spawnIndex = 12, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_WEAPON, .spawnParam0 = 0x2e, .spawnParam1 = ITEM_ID_CESTUS - ITEM_ID_FIRST_WEAPON },
    { .x = 456, .y = 768, .spawnIndex = 13, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 288, .y = 792, .spawnIndex = 14, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ZOMBIE_OFFICER },
    { .x = 288, .y = 952, .spawnIndex = 15, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ZOMBIE_OFFICER },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sCorridor03Entities[] = {
    { .x = 8, .y = 160, .kind = ROOM_ENTITY_KIND_OBJECT },
    { .x = 16, .y = 128, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam1 = 0x1 },
    { .x = 16, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x1 },
    { .x = 128, .y = 176, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ZOMBIE, .flags = 0x1, .spawnParam0 = 0x2, .spawnParam1 = 0x1 },
    { .x = 256, .y = 128, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x1 },
    { .x = 512, .y = 128, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x1 },
    { .x = 768, .y = 128, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .entityId = 1, .spawnParam0 = 0x1, .spawnParam1 = 0x1 },
    { .x = 1024, .y = 128, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x1 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sCorridor04Entities[] = {
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sCorridor05Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x3 },
    { .x = 8, .y = 416, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT },
    { .x = 16, .y = 464, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MERMAN, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x1 },
    { .x = 64, .y = 288, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x1 },
    { .x = 192, .y = 176, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY },
    { .x = 208, .y = 176, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY },
    { .x = 208, .y = 248, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_WEAPON, .spawnParam0 = 0x11, .spawnParam1 = ITEM_ID_SHORT_SWORD - ITEM_ID_FIRST_WEAPON },
    { .x = 208, .y = 344, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 256, .y = 88, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_ARMOR, .spawnParam0 = 0x40, .spawnParam1 = ITEM_ID_CAPE - ITEM_ID_FIRST_ARMOR },
    { .x = 256, .y = 376, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ROOM_ITEM_SOUL_BASE + SOUL_TYPE_ABILITY, .spawnParam0 = 0x1, .spawnParam1 = 1 },
    { .x = 304, .y = 344, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 304, .y = 176, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_ENEMY },
    { .x = 320, .y = 176, .spawnIndex = 12, .kind = ROOM_ENTITY_KIND_ENEMY },
    { .x = 448, .y = 288, .spawnIndex = 13, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x1 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sCorridor06Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam1 = 0x2 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x1 },
    { .x = 128, .y = 176, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SKELETON },
    { .x = 256, .y = 128, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x1 },
    { .x = 320, .y = 176, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SKELETON },
    { .x = 384, .y = 176, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SKELETON },
    { .x = 448, .y = 176, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SKELETON },
    { .x = 512, .y = 128, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x1 },
    { .x = 640, .y = 176, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SKELETON },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sCorridor07Entities[] = {
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sCorridor08Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x11, .spawnParam0 = 0x1, .spawnParam1 = 0x4 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x5 },
    { .x = 8, .y = 160, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sCorridor09Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x6 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x5 },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam1 = 0x3 },
    { .x = 256, .y = 256, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SIREN },
    { .x = 216, .y = 256, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 296, .y = 256, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 256, .y = 448, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SIREN },
    { .x = 296, .y = 448, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 216, .y = 480, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 256, .y = 640, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SIREN },
    { .x = 216, .y = 640, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 296, .y = 672, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 472, .y = 736, .spawnIndex = 12, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 216, .y = 832, .spawnIndex = 13, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 296, .y = 832, .spawnIndex = 14, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 256, .y = 888, .spawnIndex = 15, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_AXE_ARMOR },
    { .x = 48, .y = 1096, .spawnIndex = 16, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_WEAPON, .spawnParam0 = 0x12, .spawnParam1 = ITEM_ID_LANCE - ITEM_ID_FIRST_WEAPON },
    { .x = 120, .y = 1120, .spawnIndex = 17, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE, .spawnParam1 = 0x1 },
    { .x = 464, .y = 1176, .spawnIndex = 18, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SKULL_ARCHER },
    { .x = 264, .y = 1216, .spawnIndex = 19, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 48, .y = 1272, .spawnIndex = 20, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SKULL_ARCHER },
    { .x = 256, .y = 1280, .spawnIndex = 21, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_AXE_ARMOR },
    { .x = 128, .y = 1416, .spawnIndex = 22, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x1 },
    { .x = 224, .y = 1416, .spawnIndex = 23, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x1 },
    { .x = 320, .y = 1416, .spawnIndex = 24, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x1 },
    { .x = 504, .y = 1440, .spawnIndex = 25, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BOSS_DOOR, .spawnParam1 = 0xb },
    { .x = 256, .y = 1464, .spawnIndex = 26, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_AXE_ARMOR },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sCorridor10Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam1 = 0x5 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x2 },
    { .x = 8, .y = 160, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BOSS_DOOR, .spawnParam0 = 0x1, .spawnParam1 = 0xb },
    { .x = 128, .y = 176, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BOSS_SPAWNER, .flags = 0x1, .spawnParam0 = 0x2, .spawnParam1 = 0xb },
    { .x = 256, .y = 176, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_CREAKING_SKULL, .spawnParam0 = 0x1 },
    { .x = 256, .y = 176, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BOSS_SPAWNER, .flags = 0x1, .spawnParam0 = 0x2, .spawnParam1 = 0xb },
    { .x = 384, .y = 176, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BOSS_SPAWNER, .flags = 0x1, .spawnParam0 = 0x2, .spawnParam1 = 0xb },
    { .x = 504, .y = 160, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BOSS_DOOR, .spawnParam0 = 0x1, .spawnParam1 = 0xb },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sCorridor11Entities[] = {
    { .x = 48, .y = 144, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_CONSUMABLE, .spawnParam0 = 0x5f, .spawnParam1 = ITEM_ID_MIND_UP },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sCorridor12Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x5 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x6 },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam1 = 0x3 },
    { .x = 128, .y = 504, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BUER },
    { .x = 128, .y = 624, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BLUE_CROW },
    { .x = 96, .y = 752, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BLUE_CROW },
    { .x = 128, .y = 880, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BLUE_CROW },
    { .x = 96, .y = 1016, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SKULL_ARCHER, .spawnParam0 = 0x1 },
    { .x = 96, .y = 1096, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SKULL_ARCHER },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sCorridor13Entities[] = {
    { .x = 128, .y = 176, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_CONSUMABLE, .spawnParam0 = 0x5a, .spawnParam1 = ITEM_ID_POTION },
    { .x = 208, .y = 104, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_WHITE_DRAGON },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sCorridor14Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_SAVE_WARP_ROOM_WALL, .spawnParam0 = 0x1 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_SAVE_POINT },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sCorridor15Entities[] = {
    { .x = 48, .y = 296, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_CONSUMABLE, .spawnParam0 = 0x5c, .spawnParam1 = ITEM_ID_POTION },
    { .x = 160, .y = 408, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xa },
    { .x = 240, .y = 280, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SKELETON_KNIGHT },
    { .x = 264, .y = 240, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xa },
    { .x = 288, .y = 432, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ZOMBIE_SOLDIER },
    { .x = 384, .y = 432, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_AXE_ARMOR, .spawnParam0 = 0x2 },
    { .x = 384, .y = 216, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam1 = 0x1 },
    { .x = 384, .y = 440, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam1 = 0x3 },
    { .x = 480, .y = 432, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ZOMBIE_SOLDIER },
    { .x = 504, .y = 240, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xa },
    { .x = 560, .y = 152, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SKELETON_KNIGHT, .spawnParam0 = 0x2 },
    { .x = 608, .y = 408, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xa },
    { .x = 720, .y = 296, .spawnIndex = 12, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_ARMOR, .spawnParam0 = 0x32, .spawnParam1 = ITEM_ID_LEATHER_PLATE - ITEM_ID_FIRST_ARMOR },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sCorridor16Entities[] = {
    { .x = 16, .y = 128, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x3 },
    { .x = 80, .y = 120, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 176, .y = 120, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 304, .y = 128, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_DECORATION, .spawnParam0 = 0x1 },
    { .x = 384, .y = 80, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x1 },
    { .x = 384, .y = 184, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_KILLER_FISH },
    { .x = 496, .y = 128, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_DECORATION, .spawnParam0 = 0x1 },
    { .x = 560, .y = 80, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x1 },
    { .x = 624, .y = 128, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_DECORATION, .spawnParam0 = 0x1 },
    { .x = 640, .y = 104, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_ENEMY },
    { .x = 672, .y = 184, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_KILLER_FISH, .spawnParam1 = 0x1 },
    { .x = 752, .y = 128, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_DECORATION, .spawnParam0 = 0x1 },
    { .x = 784, .y = 104, .spawnIndex = 12, .kind = ROOM_ENTITY_KIND_ENEMY },
    { .x = 800, .y = 104, .spawnIndex = 13, .kind = ROOM_ENTITY_KIND_ENEMY },
    { .x = 816, .y = 104, .spawnIndex = 14, .kind = ROOM_ENTITY_KIND_ENEMY },
    { .x = 880, .y = 128, .spawnIndex = 15, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_DECORATION, .spawnParam0 = 0x1 },
    { .x = 944, .y = 128, .spawnIndex = 16, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_DECORATION, .spawnParam0 = 0x1 },
    { .x = 960, .y = 184, .spawnIndex = 17, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_KILLER_FISH },
    { .x = 976, .y = 104, .spawnIndex = 18, .kind = ROOM_ENTITY_KIND_ENEMY },
    { .x = 1008, .y = 128, .spawnIndex = 19, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_DECORATION, .spawnParam0 = 0x1 },
    { .x = 1136, .y = 104, .spawnIndex = 20, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ROOM_ITEM_SOUL_BASE + SOUL_TYPE_BLUE, .spawnParam0 = 0x2, .spawnParam1 = 1 },
    { .x = 1272, .y = 160, .spawnIndex = 21, .kind = ROOM_ENTITY_KIND_OBJECT },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sCorridor17Entities[] = {
    { .x = 48, .y = 240, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x1 },
    { .x = 192, .y = 368, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x1 },
    { .x = 48, .y = 408, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x8 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sCorridor18Entities[] = {
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GHOST, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x1 },
    { .x = 256, .y = 176, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ZOMBIE_SOLDIER },
    { .x = 232, .y = 152, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .entityId = 1, .spawnParam0 = 0x1, .spawnParam1 = 0x1 },
    { .x = 424, .y = 152, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x1 },
    { .x = 568, .y = 176, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_PEEPING_EYE, .spawnParam0 = 0x1 },
    { .x = 616, .y = 152, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x1 },
    { .x = 640, .y = 176, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ZOMBIE_SOLDIER },
    { .x = 896, .y = 176, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ZOMBIE_SOLDIER },
    { .x = 952, .y = 192, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_DECORATION },
    { .x = 1096, .y = 152, .spawnIndex = 12, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x1 },
    { .x = 1152, .y = 176, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ZOMBIE_SOLDIER },
    { .x = 1280, .y = 176, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_PEEPING_EYE },
    { .x = 1288, .y = 152, .spawnIndex = 13, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x1 },
    { .x = 1480, .y = 152, .spawnIndex = 14, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .entityId = 1, .spawnParam0 = 0x1, .spawnParam1 = 0x1 },
    { .x = 1536, .y = 176, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ZOMBIE_SOLDIER },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sCorridor19Entities[] = {
    { .x = 88, .y = 184, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x9 },
    { .x = 120, .y = 152, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 152, .y = 184, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x9 },
    { .x = 232, .y = 160, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sCorridor20Entities[] = {
    { .x = 208, .y = 216, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_KILLER_DOLL },
    { .x = 304, .y = 216, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_KILLER_DOLL },
    { .x = 256, .y = 376, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_KILLER_DOLL },
    { .x = 48, .y = 440, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP },
    { .x = 464, .y = 440, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP },
    { .x = 256, .y = 528, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam1 = 0x1 },
    { .x = 144, .y = 640, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xa },
    { .x = 368, .y = 640, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xa },
    { .x = 128, .y = 688, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SKELETON },
    { .x = 384, .y = 688, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SKELETON },
    { .x = 256, .y = 688, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_PEEPING_EYE },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sCorridor21Entities[] = {
    { .x = 8, .y = 160, .kind = ROOM_ENTITY_KIND_OBJECT },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sCorridor22Entities[] = {
    { .x = 128, .y = 191, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ZOMBIE, .flags = 0x1, .spawnParam0 = 0x2, .spawnParam1 = 0x1 },
    { .x = 232, .y = 152, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x1 },
    { .x = 320, .y = 160, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SKELETON },
    { .x = 424, .y = 152, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x1 },
    { .x = 728, .y = 192, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_DECORATION },
    { .x = 872, .y = 152, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x1 },
    { .x = 960, .y = 160, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SKELETON },
    { .x = 1064, .y = 152, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x1 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sCorridor23Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x5 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x6 },
    { .x = 232, .y = 160, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT },
    { .x = 40, .y = 224, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 40, .y = 224, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 184, .y = 224, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 96, .y = 320, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xc },
    { .x = 128, .y = 320, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xc },
    { .x = 112, .y = 376, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xc, .spawnParam1 = 0x1 },
    { .x = 120, .y = 440, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SKELETON_KNIGHT },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sCorridor24Entities[] = {
    { .x = 128, .y = 144, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_TINY_DEVIL },
    { .x = 136, .y = 152, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x1 },
    { .x = 232, .y = 176, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SKULL_ARCHER },
    { .x = 232, .y = 152, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BLUE_CROW },
    { .x = 384, .y = 144, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_TINY_DEVIL },
    { .x = 448, .y = 144, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_TINY_DEVIL },
    { .x = 512, .y = 184, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SKULL_ARCHER },
    { .x = 576, .y = 184, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ROCK_ARMOR },
    { .x = 616, .y = 152, .spawnIndex = 12, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x1 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sCorridor25Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x5 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x6 },
    { .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam1 = 0x3 },
    { .x = 32, .y = 88, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_WEAPON, .spawnParam0 = 0x27, .spawnParam1 = ITEM_ID_YASUTSUNA - ITEM_ID_FIRST_WEAPON },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sCorridor26Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_EVENT_SCENE_CONTROLLER, .flags = 0x1, .spawnParam0 = 0x4 },
    { .x = 504, .y = 160, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sCorridor27Entities[] = {
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sCorridor28Entities[] = {
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sCorridor29Entities[] = {
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sCorridor30Entities[] = {
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sCorridor32Entities[] = {
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sCorridor33Entities[] = {
    { .x = 232, .y = 160, .kind = ROOM_ENTITY_KIND_OBJECT },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sCorridor34Entities[] = {
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sCorridor35Entities[] = {
    { .x = 208, .y = 152, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_CONSUMABLE, .spawnParam0 = 0x51, .spawnParam1 = ITEM_ID_CASTLE_MAP_1 },
    { .x = 8, .y = 160, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BOSS_DOOR, .spawnParam1 = 0xb },
    { .x = 128, .y = 256, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY },
    { .x = 144, .y = 256, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY },
    { .x = 112, .y = 352, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY },
    { .x = 64, .y = 384, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_PEEPING_EYE },
    { .x = 16, .y = 392, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_BLOCK, .flags = 0x1, .spawnParam1 = 0x20 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sCorridor37Entities[] = {
    { .x = 184, .y = 176, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_AXE_ARMOR, .spawnParam0 = 0x1 },
    { .x = 232, .y = 152, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x1 },
    { .x = 376, .y = 176, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SKULL_ARCHER, .spawnParam0 = 0x1 },
    { .x = 424, .y = 152, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x1 },
    { .x = 568, .y = 176, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_AXE_ARMOR, .spawnParam0 = 0x1 },
    { .x = 616, .y = 152, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x1 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sCorridor38Entities[] = {
    { .x = 80, .y = 152, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_ARMOR, .spawnParam0 = 0x3e, .spawnParam1 = ITEM_ID_ARMOR_OF_FIRE - ITEM_ID_FIRST_ARMOR },
    { .x = 112, .y = 248, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x1 },
    { .x = 112, .y = 408, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x1 },
    { .x = 176, .y = 136, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_CONSUMABLE, .spawnParam0 = 0x5d, .spawnParam1 = ITEM_ID_POTION },
    { .x = 176, .y = 384, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY },
    { .x = 192, .y = 384, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY },
    { .x = 208, .y = 384, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY },
    { .x = 208, .y = 312, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x1 },
    { .x = 208, .y = 408, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x1 },
    { .x = 320, .y = 176, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP },
    { .x = 384, .y = 176, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_AXE_ARMOR },
    { .x = 448, .y = 176, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP },
    { .x = 560, .y = 304, .spawnIndex = 12, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x1 },
    { .x = 560, .y = 504, .spawnIndex = 13, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x1 },
    { .x = 608, .y = 432, .spawnIndex = 14, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SKELETON_KNIGHT },
    { .x = 656, .y = 248, .spawnIndex = 15, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x1 },
    { .x = 656, .y = 504, .spawnIndex = 16, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x1 },
    { .x = 704, .y = 272, .spawnIndex = 17, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sCorridor39Entities[] = {
    { .x = 112, .y = 152, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x1 },
    { .x = 144, .y = 184, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_CATOBLEPAS },
    { .x = 176, .y = 104, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_ARMOR, .spawnParam0 = 0x33, .spawnParam1 = ITEM_ID_COPPER_PLATE - ITEM_ID_FIRST_ARMOR },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sCorridor40Entities[] = {
    { .x = 112, .y = 152, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x1 },
    { .x = 176, .y = 136, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_ARMOR, .spawnParam0 = 0x44, .spawnParam1 = ITEM_ID_SCARF - ITEM_ID_FIRST_ARMOR },
    { .x = 192, .y = 120, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_WHITE_DRAGON },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sCorridor41Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x3 },
    { .x = 48, .y = 152, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_GOLD, .spawnParam0 = 0x9d, .spawnParam1 = 4 },
    { .x = 120, .y = 152, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sCorridor42Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x3 },
    { .x = 328, .y = 72, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY },
    { .x = 344, .y = 72, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY },
    { .x = 432, .y = 128, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_DECORATION, .spawnParam0 = 0x1 },
    { .x = 432, .y = 176, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_KILLER_FISH },
    { .x = 520, .y = 72, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY },
    { .x = 536, .y = 72, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sCorridor43Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x3 },
    { .y = 464, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MERMAN, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x1 },
    { .x = 48, .y = 152, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x8, .spawnParam1 = 0x1 },
    { .x = 112, .y = 344, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 208, .y = 208, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ZOMBIE_SOLDIER },
    { .x = 240, .y = 344, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 272, .y = 344, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 368, .y = 400, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_DECORATION, .spawnParam0 = 0x1 },
    { .x = 400, .y = 280, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sCorridor44Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x3 },
    { .x = 112, .y = 176, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ZOMBIE_SOLDIER },
    { .x = 192, .y = 152, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_CONSUMABLE, .spawnParam0 = 0x5e, .spawnParam1 = ITEM_ID_POTION },
    ROOM_ENTITY_LIST_END,
};
