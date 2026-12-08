/*
 * Chapel (AREA_CHAPEL): the rooms of sChapelRooms and their entity lists.
 * Room names: sChapelNN = room NN of the Chapel.
 *
 * Each room: BG layers, graphics and palette loads, transitions (looked up
 * by map cell, no terminator) and then the definition itself, in ROM order.
 * Generated from the ROM (0x08511890-0x08512b80). Zero fields are left out.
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
extern struct RoomBgDimensions sRoomBgMap_081268BC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081269CC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08126A5C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08126AEC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08126C7C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08126E0C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812761C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08127E2C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08127EBC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081280CC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081282DC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081285EC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081288FC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08128C0C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812901C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812942C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812983C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08129B4C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08129E5C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812A2EC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812A77C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812A80C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812A89C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812A92C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812AA3C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812AB4C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812AC5C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812AD6C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812AE7C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812AF8C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812B09C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812B1AC;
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
extern struct RoomDefinition sChapel00;
extern struct RoomDefinition sChapel01;
extern struct RoomDefinition sChapel02;
extern struct RoomDefinition sChapel03;
extern struct RoomDefinition sChapel04;
extern struct RoomDefinition sChapel05;
extern struct RoomDefinition sChapel06;
extern struct RoomDefinition sChapel07;
extern struct RoomDefinition sChapel08;
extern struct RoomDefinition sChapel09;
extern struct RoomDefinition sChapel10;
extern struct RoomDefinition sChapel11;
extern struct RoomDefinition sChapel12;
extern struct RoomDefinition sChapel13;
extern struct RoomDefinition sChapel14;
extern struct RoomDefinition sChapel15;
extern struct RoomDefinition sChapel16;
extern struct RoomDefinition sCorridor32;
extern struct RoomDefinition sStudy06;
extern struct RoomEntityRecord sChapel00Entities[];
extern struct RoomEntityRecord sChapel01Entities[];
extern struct RoomEntityRecord sChapel02Entities[];
extern struct RoomEntityRecord sChapel03Entities[];
extern struct RoomEntityRecord sChapel04Entities[];
extern struct RoomEntityRecord sChapel05Entities[];
extern struct RoomEntityRecord sChapel06Entities[];
extern struct RoomEntityRecord sChapel07Entities[];
extern struct RoomEntityRecord sChapel08Entities[];
extern struct RoomEntityRecord sChapel09Entities[];
extern struct RoomEntityRecord sChapel10Entities[];
extern struct RoomEntityRecord sChapel11Entities[];
extern struct RoomEntityRecord sChapel13Entities[];
extern struct RoomEntityRecord sChapel15Entities[];
extern struct RoomEntityRecord sChapel16Entities[];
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
extern u32 sRoomGfx_08119908[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119910[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119918[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119920[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119928[];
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
extern u32 sRoomGfx_08119948[];
#endif
#ifndef AOS_PC
extern u32 sRoomPalette_08119C10[];
#endif
#ifndef AOS_PC
extern u32 sRoomPalette_08119F58[];
#endif
#ifndef AOS_PC
extern u32 sRoomPalette_0811A9E4[];
#endif
#ifndef AOS_PC
extern u32 sWarpRoomPalette[];
#endif

/*
 * Room 0: map cell (41, 21), 1 x 2 screens. Enemies: Tiny Devil, Zombie
 * Officer.
 */
struct RoomBgLayerDefinition sChapel00Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_081268BC },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_081269CC },  /* BG2 */
    { .layer = 31, .scrollMode = 14, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812A80C },  /* BG3 */
};

struct RoomResourceLoad sChapel00Gfx[] = {
    { sRoomGfx_08119930, 16, 0, 4 },
    { sRoomGfx_08119938, 20, 0, 4 },
    { sRoomGfx_08119940, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sChapel00Palettes[] = {
    { sRoomPalette_0811A9E4, 0, 31, 1 },
    { sRoomPalette_0811A9E4, 1, 1, 1 },
    { sRoomPalette_0811A9E4, 2, 34, 7 },
    { sRoomPalette_0811A9E4, 9, 9, 1 },
    { NULL },
};

struct RoomTransitionPart sChapel00Exits[] = {
    { .destination = &sChapel15, .cellX = -1, .cameraY = 256 },
    { .destination = &sChapel02, .cellX = 1, .unk_8 = 0xffd0 },
    { .destination = &sChapel13, .cellX = 1, .cellY = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sChapel00 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sChapel00Layers,
    .graphicsLoads = sChapel00Gfx,
    .paletteLoads = sChapel00Palettes,
    .entityRecords = sChapel00Entities,
    .roomParts = sChapel00Exits,
    .unk_1C = 0x3,
    .mapX = 41,
    .mapY = 21,
};

/* Room 1: map cell (42, 19), 1 x 1 screen. Enemies: Une. Items: Anti Venom. */
struct RoomBgLayerDefinition sChapel01Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08126A5C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08126AEC },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sChapel01Gfx[] = {
    { sRoomGfx_08119920, 16, 0, 4 },
    { sRoomGfx_08119928, 20, 0, 4 },
    { sRoomGfx_08119948, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sChapel01Palettes[] = {
    { sRoomPalette_0811A9E4, 0, 32, 1 },
    { sRoomPalette_0811A9E4, 1, 17, 1 },
    { sRoomPalette_0811A9E4, 2, 2, 1 },
    { sRoomPalette_0811A9E4, 3, 19, 1 },
    { sRoomPalette_0811A9E4, 4, 4, 1 },
    { sRoomPalette_0811A9E4, 5, 21, 1 },
    { sRoomPalette_0811A9E4, 6, 12, 4 },
    { NULL },
};

struct RoomTransitionPart sChapel01Exits[] = {
    { .destination = &sChapel05, .cellX = 1, .cameraY = 256 },
};

struct RoomDefinition sChapel01 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sChapel01Layers,
    .graphicsLoads = sChapel01Gfx,
    .paletteLoads = sChapel01Palettes,
    .entityRecords = sChapel01Entities,
    .roomParts = sChapel01Exits,
    .unk_1C = 0x1,
    .mapX = 42,
    .mapY = 19,
};

/*
 * Room 2: map cell (42, 21), 3 x 1 screens. Enemies: Rock Armor, Fleaman,
 * Bat.
 */
struct RoomBgLayerDefinition sChapel02Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 768, .pixelHeight = 256, .dimensions = &sRoomBgMap_08126C7C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 768, .pixelHeight = 256, .dimensions = &sRoomBgMap_08126E0C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 768, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sChapel02Gfx[] = {
    { sRoomGfx_08119920, 16, 0, 4 },
    { sRoomGfx_08119928, 20, 0, 4 },
    { sRoomGfx_08119948, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sChapel02Palettes[] = {
    { sRoomPalette_0811A9E4, 0, 32, 1 },
    { sRoomPalette_0811A9E4, 1, 17, 1 },
    { sRoomPalette_0811A9E4, 2, 22, 1 },
    { sRoomPalette_0811A9E4, 3, 19, 1 },
    { sRoomPalette_0811A9E4, 4, 26, 1 },
    { sRoomPalette_0811A9E4, 5, 21, 1 },
    { sRoomPalette_0811A9E4, 6, 12, 1 },
    { sRoomPalette_0811A9E4, 7, 7, 2 },
    { sRoomPalette_0811A9E4, 9, 15, 1 },
    { NULL },
};

struct RoomTransitionPart sChapel02Exits[] = {
    { .destination = &sChapel00, .cellX = -1 },
    { .destination = &sChapel06, .cellX = 3, .cameraY = 768 },
};

struct RoomDefinition sChapel02 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sChapel02Layers,
    .graphicsLoads = sChapel02Gfx,
    .paletteLoads = sChapel02Palettes,
    .entityRecords = sChapel02Entities,
    .roomParts = sChapel02Exits,
    .unk_1C = 0x2,
    .mapX = 42,
    .mapY = 21,
};

/*
 * Room 3: map cell (43, 13), 4 x 4 screens. Enemies: Ghost, Axe Armor, Bone
 * Pillar. Items: High Mind Up, gold, Bamboo Sword, High Potion, Mind Up.
 */
struct RoomBgLayerDefinition sChapel03Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 1024, .pixelHeight = 1024, .dimensions = &sRoomBgMap_0812761C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 1024, .pixelHeight = 1024, .dimensions = &sRoomBgMap_08127E2C },  /* BG2 */
    { .layer = 31, .scrollMode = 14, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08127EBC },  /* BG3 */
};

struct RoomResourceLoad sChapel03Gfx[] = {
    { sRoomGfx_08119920, 16, 0, 4 },
    { sRoomGfx_08119928, 20, 0, 4 },
    { sRoomGfx_08119948, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sChapel03Palettes[] = {
    { sRoomPalette_0811A9E4, 0, 31, 1 },
    { sRoomPalette_0811A9E4, 1, 1, 1 },
    { sRoomPalette_0811A9E4, 2, 27, 1 },
    { sRoomPalette_0811A9E4, 3, 19, 3 },
    { sRoomPalette_0811A9E4, 6, 12, 1 },
    { sRoomPalette_0811A9E4, 7, 29, 1 },
    { sRoomPalette_0811A9E4, 8, 14, 2 },
    { NULL },
};

struct RoomTransitionPart sChapel03Exits[] = {
    { .destination = &sChapel04, .cellX = 1, .cellY = 4, .unk_8 = 0xffd0, .cameraX = 256 },
    { .destination = &sChapel04, .cellX = 2, .cellY = 4, .unk_8 = 0xffd0, .cameraX = 512 },
};

struct RoomDefinition sChapel03 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sChapel03Layers,
    .graphicsLoads = sChapel03Gfx,
    .paletteLoads = sChapel03Palettes,
    .entityRecords = sChapel03Entities,
    .roomParts = sChapel03Exits,
    .unk_1C = 0x2,
    .mapX = 43,
    .mapY = 13,
};

/* Room 4: map cell (43, 17), 4 x 1 screens. Enemies: Ghost. */
struct RoomBgLayerDefinition sChapel04Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 1024, .pixelHeight = 256, .dimensions = &sRoomBgMap_081280CC },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 1024, .pixelHeight = 256, .dimensions = &sRoomBgMap_081282DC },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 1024, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sChapel04Gfx[] = {
    { sRoomGfx_08119930, 16, 0, 4 },
    { sRoomGfx_08119938, 20, 0, 4 },
    { sRoomGfx_08119940, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sChapel04Palettes[] = {
    { sRoomPalette_0811A9E4, 0, 16, 1 },
    { sRoomPalette_0811A9E4, 1, 1, 1 },
    { sRoomPalette_0811A9E4, 2, 34, 7 },
    { sRoomPalette_0811A9E4, 9, 9, 1 },
    { NULL },
};

struct RoomTransitionPart sChapel04Exits[] = {
    { .destination = &sCorridor32, .cellX = -1, .unk_8 = 0xffd0 },
    { .destination = &sChapel03, .cellX = 1, .cellY = -1, .unk_8 = 0x30, .cameraX = 256, .cameraY = 768 },
    { .destination = &sChapel03, .cellX = 2, .cellY = -1, .unk_8 = 0x30, .cameraX = 512, .cameraY = 768 },
    { .destination = &sChapel08, .cellX = 4 },
};

struct RoomDefinition sChapel04 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sChapel04Layers,
    .graphicsLoads = sChapel04Gfx,
    .paletteLoads = sChapel04Palettes,
    .entityRecords = sChapel04Entities,
    .roomParts = sChapel04Exits,
    .unk_1C = 0x4,
    .mapX = 43,
    .mapY = 17,
};

/*
 * Room 5: map cell (43, 18), 2 x 3 screens. Enemies: Ghost Dancer, White
 * Dragon. Items: gold.
 */
struct RoomBgLayerDefinition sChapel05Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 752, .dimensions = &sRoomBgMap_081285EC },  /* BG1 */
    { .layer = 27, .scrollMode = 13, .control = 0x1e48, .pixelWidth = 384, .pixelHeight = 576, .dimensions = &sRoomBgMap_081288FC },  /* BG2 */
    { .layer = 31, .scrollMode = 13, .control = 0x1f48, .pixelWidth = 384, .pixelHeight = 576, .dimensions = &sRoomBgMap_08128C0C },  /* BG3 */
};

struct RoomResourceLoad sChapel05Gfx[] = {
    { sRoomGfx_08119908, 16, 0, 4 },
    { sRoomGfx_08119910, 20, 0, 4 },
    { sRoomGfx_08119918, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sChapel05Palettes[] = {
    { sRoomPalette_0811A9E4, 0, 0, 10 },
    { sRoomPalette_0811A9E4, 2, 10, 1 },
    { NULL },
};

struct RoomTransitionPart sChapel05Exits[] = {
    { .destination = &sChapel12, .cellX = -1, .unk_8 = 0xffd0 },
    { .destination = &sChapel01, .cellX = -1, .cellY = 1, .unk_8 = 0xffd0 },
    { .destination = &sChapel16, .cellX = -1, .cellY = 2, .unk_8 = 0xffd0, .cameraX = 272 },
    { .destination = &sChapel06, .cellX = 2, .cellY = 2, .cameraY = 512 },
};

struct RoomDefinition sChapel05 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sChapel05Layers,
    .graphicsLoads = sChapel05Gfx,
    .paletteLoads = sChapel05Palettes,
    .entityRecords = sChapel05Entities,
    .roomParts = sChapel05Exits,
    .unk_1C = 0x4,
    .blendControl = 0x1a44,
    .mapX = 43,
    .mapY = 18,
};

/*
 * Room 6: map cell (45, 18), 2 x 4 screens. Enemies: Manticore. Items:
 * Tallhammer.
 */
struct RoomBgLayerDefinition sChapel06Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 1024, .dimensions = &sRoomBgMap_0812901C },  /* BG1 */
    { .layer = 27, .scrollMode = 13, .control = 0x1e48, .pixelWidth = 384, .pixelHeight = 768, .dimensions = &sRoomBgMap_0812942C },  /* BG2 */
    { .layer = 31, .scrollMode = 13, .control = 0x1f48, .pixelWidth = 384, .pixelHeight = 768, .dimensions = &sRoomBgMap_0812983C },  /* BG3 */
};

struct RoomResourceLoad sChapel06Gfx[] = {
    { sRoomGfx_08119908, 16, 0, 4 },
    { sRoomGfx_08119910, 20, 0, 4 },
    { sRoomGfx_08119918, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sChapel06Palettes[] = {
    { sRoomPalette_0811A9E4, 0, 0, 10 },
    { NULL },
};

struct RoomTransitionPart sChapel06Exits[] = {
    { .destination = &sChapel05, .cellX = -1, .cellY = 2, .cameraX = 272, .cameraY = 512 },
    { .destination = &sChapel09, .cellX = 2, .cellY = 2, .unk_8 = 0xffd0 },
    { .destination = &sChapel02, .cellX = -1, .cellY = 3, .unk_8 = 0xffd0, .cameraX = 528 },
    { .destination = &sChapel10, .cellX = 2, .cellY = 3, .unk_8 = 0xffd0 },
};

struct RoomDefinition sChapel06 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sChapel06Layers,
    .graphicsLoads = sChapel06Gfx,
    .paletteLoads = sChapel06Palettes,
    .entityRecords = sChapel06Entities,
    .roomParts = sChapel06Exits,
    .unk_1C = 0x4,
    .blendControl = 0x1a44,
    .mapX = 45,
    .mapY = 18,
};

/*
 * Room 7: map cell (47, 15), 3 x 2 screens. Enemies: Durga, Axe Armor, Bone
 * Pillar. Items: Rapier.
 */
struct RoomBgLayerDefinition sChapel07Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 768, .pixelHeight = 512, .dimensions = &sRoomBgMap_08129B4C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 768, .pixelHeight = 512, .dimensions = &sRoomBgMap_08129E5C },  /* BG2 */
    { .layer = 31, .scrollMode = 14, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812A80C },  /* BG3 */
};

struct RoomResourceLoad sChapel07Gfx[] = {
    { sRoomGfx_08119930, 16, 0, 4 },
    { sRoomGfx_08119938, 20, 0, 4 },
    { sRoomGfx_08119940, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sChapel07Palettes[] = {
    { sRoomPalette_0811A9E4, 0, 31, 1 },
    { sRoomPalette_0811A9E4, 1, 33, 8 },
    { sRoomPalette_0811A9E4, 9, 9, 1 },
    { NULL },
};

struct RoomTransitionPart sChapel07Exits[] = {
    { .destination = &sChapel08, .cellX = 1, .cellY = 2, .cameraX = 256 },
};

struct RoomDefinition sChapel07 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sChapel07Layers,
    .graphicsLoads = sChapel07Gfx,
    .paletteLoads = sChapel07Palettes,
    .entityRecords = sChapel07Entities,
    .roomParts = sChapel07Exits,
    .unk_1C = 0x1,
    .mapX = 47,
    .mapY = 15,
};

/*
 * Room 8: map cell (47, 17), 3 x 3 screens. Enemies: Giant Ghost, Skeleton
 * Knight, Tiny Devil. Items: gold, gold.
 */
struct RoomBgLayerDefinition sChapel08Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 768, .pixelHeight = 768, .dimensions = &sRoomBgMap_0812A2EC },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 768, .pixelHeight = 768, .dimensions = &sRoomBgMap_0812A77C },  /* BG2 */
    { .layer = 31, .scrollMode = 14, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812A80C },  /* BG3 */
};

struct RoomResourceLoad sChapel08Gfx[] = {
    { sRoomGfx_08119930, 16, 0, 4 },
    { sRoomGfx_08119938, 20, 0, 4 },
    { sRoomGfx_08119940, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sChapel08Palettes[] = {
    { sRoomPalette_0811A9E4, 0, 31, 1 },
    { sRoomPalette_0811A9E4, 1, 1, 1 },
    { sRoomPalette_0811A9E4, 2, 34, 7 },
    { sRoomPalette_0811A9E4, 9, 9, 1 },
    { NULL },
};

struct RoomTransitionPart sChapel08Exits[] = {
    { .destination = &sChapel04, .cellX = -1, .unk_8 = 0xffd0, .cameraX = 784 },
    { .destination = &sChapel07, .cellX = 1, .cellY = -1, .unk_8 = 0x30, .cameraX = 256, .cameraY = 256 },
    { .destination = &sChapel09, .cellY = 3, .entryXOffset = 65520, .unk_8 = 0xffd0 },
    { .destination = &sChapel11, .cellX = 2, .cellY = 3, .entryXOffset = 65520 },
};

struct RoomDefinition sChapel08 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sChapel08Layers,
    .graphicsLoads = sChapel08Gfx,
    .paletteLoads = sChapel08Palettes,
    .entityRecords = sChapel08Entities,
    .roomParts = sChapel08Exits,
    .unk_1C = 0x4,
    .mapX = 47,
    .mapY = 17,
};

/*
 * Room 9: map cell (47, 20), 1 x 1 screen. Enemies: Skeleton Knight. Items:
 * Silk Robe.
 */
struct RoomBgLayerDefinition sChapel09Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812A89C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812A92C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sChapel09Gfx[] = {
    { sRoomGfx_08119920, 16, 0, 4 },
    { sRoomGfx_08119928, 20, 0, 4 },
    { sRoomGfx_08119948, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sChapel09Palettes[] = {
    { sRoomPalette_0811A9E4, 0, 1, 1 },
    { sRoomPalette_0811A9E4, 1, 17, 1 },
    { sRoomPalette_0811A9E4, 2, 2, 4 },
    { sRoomPalette_0811A9E4, 6, 12, 4 },
    { NULL },
};

struct RoomTransitionPart sChapel09Exits[] = {
    { .destination = &sChapel08, .cellY = -1, .unk_8 = 0x30, .cameraX = 16, .cameraY = 512 },
    { .destination = &sChapel06, .cellX = -1, .cameraX = 272, .cameraY = 512 },
};

struct RoomDefinition sChapel09 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sChapel09Layers,
    .graphicsLoads = sChapel09Gfx,
    .paletteLoads = sChapel09Palettes,
    .entityRecords = sChapel09Entities,
    .roomParts = sChapel09Exits,
    .unk_1C = 0x2,
    .mapX = 47,
    .mapY = 20,
};

/*
 * Room 10: map cell (47, 21), 2 x 1 screens. Enemies: Une, Skeleton, Rock
 * Armor.
 */
struct RoomBgLayerDefinition sChapel10Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812AA3C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812AB4C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sChapel10Gfx[] = {
    { sRoomGfx_08119920, 16, 0, 4 },
    { sRoomGfx_08119928, 20, 0, 4 },
    { sRoomGfx_08119948, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sChapel10Palettes[] = {
    { sRoomPalette_0811A9E4, 0, 32, 1 },
    { sRoomPalette_0811A9E4, 1, 17, 1 },
    { sRoomPalette_0811A9E4, 2, 22, 1 },
    { sRoomPalette_0811A9E4, 3, 19, 1 },
    { sRoomPalette_0811A9E4, 4, 26, 1 },
    { sRoomPalette_0811A9E4, 5, 21, 1 },
    { sRoomPalette_0811A9E4, 6, 12, 1 },
    { sRoomPalette_0811A9E4, 7, 7, 2 },
    { sRoomPalette_0811A9E4, 9, 15, 1 },
    { NULL },
};

struct RoomTransitionPart sChapel10Exits[] = {
    { .destination = &sChapel06, .cellX = -1, .cameraX = 272, .cameraY = 768 },
    { .destination = &sChapel11, .cellX = 2, .cameraY = 256 },
};

struct RoomDefinition sChapel10 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sChapel10Layers,
    .graphicsLoads = sChapel10Gfx,
    .paletteLoads = sChapel10Palettes,
    .entityRecords = sChapel10Entities,
    .roomParts = sChapel10Exits,
    .unk_1C = 0x2,
    .mapX = 47,
    .mapY = 21,
};

/*
 * Room 11: map cell (49, 20), 1 x 2 screens. Enemies: Tiny Devil, Bat,
 * Ghost.
 */
struct RoomBgLayerDefinition sChapel11Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0812AC5C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0812AD6C },  /* BG2 */
    { .layer = 31, .scrollMode = 14, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812A80C },  /* BG3 */
};

struct RoomResourceLoad sChapel11Gfx[] = {
    { sRoomGfx_08119930, 16, 0, 4 },
    { sRoomGfx_08119938, 20, 0, 4 },
    { sRoomGfx_08119940, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sChapel11Palettes[] = {
    { sRoomPalette_0811A9E4, 0, 31, 1 },
    { sRoomPalette_0811A9E4, 1, 1, 1 },
    { sRoomPalette_0811A9E4, 2, 34, 7 },
    { sRoomPalette_0811A9E4, 9, 9, 1 },
    { NULL },
};

struct RoomTransitionPart sChapel11Exits[] = {
    { .destination = &sChapel08, .cellY = -1, .unk_8 = 0x30, .cameraX = 528, .cameraY = 512 },
    { .destination = &sChapel14, .cellX = -1, .unk_8 = 0xffd0 },
    { .destination = &sChapel10, .cellX = -1, .cellY = 1, .unk_8 = 0xffd0, .cameraX = 272 },
};

struct RoomDefinition sChapel11 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sChapel11Layers,
    .graphicsLoads = sChapel11Gfx,
    .paletteLoads = sChapel11Palettes,
    .entityRecords = sChapel11Entities,
    .roomParts = sChapel11Exits,
    .unk_1C = 0x3,
    .mapX = 49,
    .mapY = 20,
};

/* Room 12: map cell (42, 18), 1 x 1 screen. Warp room. */
struct RoomBgLayerDefinition sChapel12Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D32C },  /* BG1 */
    { .layer = 27, .scrollMode = 36, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D3BC },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D44C },  /* BG3 */
};

struct RoomResourceLoad sChapel12Gfx[] = {
    { sRoomGfx_08119878, 16, 0, 4 },
    { sRoomGfx_08119880, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sChapel12Palettes[] = {
    { sWarpRoomPalette, 0, 0, 10 },
    { NULL },
};

struct RoomTransitionPart sChapel12Exits[] = {
    { .destination = &sChapel05, .cellX = 1 },
};

struct RoomDefinition sChapel12 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sChapel12Layers,
    .graphicsLoads = sChapel12Gfx,
    .paletteLoads = sChapel12Palettes,
    .entityRecords = sCorridor01Entities,
    .roomParts = sChapel12Exits,
    .unk_1C = 0x1,
    .blendControl = 0x1a44,
    .mapX = 42,
    .mapY = 18,
};

/* Room 13: map cell (42, 22), 1 x 1 screen. Transition room. */
struct RoomBgLayerDefinition sChapel13Layers[] = {
    { .layer = 6, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D4DC },  /* BG1 */
    { .layer = 22, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D56C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D5FC },  /* BG3 */
};

struct RoomResourceLoad sChapel13Gfx[] = {
    { sRoomGfx_08119888, 16, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sChapel13Palettes[] = {
    { sRoomPalette_08119F58, 0, 0, 4 },
    { NULL },
};

struct RoomTransitionPart sChapel13Exits[] = {
    { .destination = &sChapel00, .cellX = -1, .cameraY = 256 },
    { .destination = &sStudy06, .cellX = 1 },
};

struct RoomDefinition sChapel13 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sChapel13Layers,
    .graphicsLoads = sChapel13Gfx,
    .paletteLoads = sChapel13Palettes,
    .entityRecords = sChapel13Entities,
    .roomParts = sChapel13Exits,
    .unk_1C = 0x2,
    .mapX = 42,
    .mapY = 22,
};

/* Room 14: map cell (48, 20), 1 x 1 screen. Save room. */
struct RoomBgLayerDefinition sChapel14Layers[] = {
    { .layer = 22, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D17C },  /* BG1 */
    { .layer = 27, .scrollMode = 35, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D20C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D29C },  /* BG3 */
};

struct RoomResourceLoad sChapel14Gfx[] = {
    { sRoomGfx_08119870, 16, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sChapel14Palettes[] = {
    { sRoomPalette_08119C10, 0, 0, 6 },
    { NULL },
};

struct RoomTransitionPart sChapel14Exits[] = {
    { .destination = &sChapel11, .cellX = 1 },
};

struct RoomDefinition sChapel14 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sChapel14Layers,
    .graphicsLoads = sChapel14Gfx,
    .paletteLoads = sChapel14Palettes,
    .entityRecords = sCorridor14Entities,
    .roomParts = sChapel14Exits,
    .unk_1C = 0x1,
    .mapX = 48,
    .mapY = 20,
};

/*
 * Room 15: map cell (40, 20), 1 x 2 screens. Enemies: Winged Skeleton,
 * Zombie Officer.
 */
struct RoomBgLayerDefinition sChapel15Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0812AE7C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0812AF8C },  /* BG2 */
    { .layer = 31, .scrollMode = 14, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812A80C },  /* BG3 */
};

struct RoomResourceLoad sChapel15Gfx[] = {
    { sRoomGfx_08119930, 16, 0, 4 },
    { sRoomGfx_08119938, 20, 0, 4 },
    { sRoomGfx_08119940, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sChapel15Palettes[] = {
    { sRoomPalette_0811A9E4, 0, 31, 1 },
    { sRoomPalette_0811A9E4, 1, 1, 1 },
    { sRoomPalette_0811A9E4, 2, 34, 7 },
    { sRoomPalette_0811A9E4, 9, 9, 1 },
    { NULL },
};

struct RoomTransitionPart sChapel15Exits[] = {
    { .destination = &sChapel16, .cellX = 1, .unk_8 = 0xffd0 },
    { .destination = &sChapel00, .cellX = 1, .cellY = 1 },
};

struct RoomDefinition sChapel15 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sChapel15Layers,
    .graphicsLoads = sChapel15Gfx,
    .paletteLoads = sChapel15Palettes,
    .entityRecords = sChapel15Entities,
    .roomParts = sChapel15Exits,
    .unk_1C = 0x2,
    .mapX = 40,
    .mapY = 20,
};

/*
 * Room 16: map cell (41, 20), 2 x 1 screens. Enemies: Rock Armor, Skeleton
 * Knight.
 */
struct RoomBgLayerDefinition sChapel16Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812B09C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812B1AC },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sChapel16Gfx[] = {
    { sRoomGfx_08119920, 16, 0, 4 },
    { sRoomGfx_08119928, 20, 0, 4 },
    { sRoomGfx_08119948, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sChapel16Palettes[] = {
    { sRoomPalette_0811A9E4, 0, 32, 1 },
    { sRoomPalette_0811A9E4, 1, 17, 1 },
    { sRoomPalette_0811A9E4, 2, 22, 1 },
    { sRoomPalette_0811A9E4, 3, 19, 1 },
    { sRoomPalette_0811A9E4, 4, 26, 1 },
    { sRoomPalette_0811A9E4, 5, 21, 1 },
    { sRoomPalette_0811A9E4, 6, 12, 1 },
    { sRoomPalette_0811A9E4, 7, 7, 2 },
    { sRoomPalette_0811A9E4, 9, 15, 1 },
    { NULL },
};

struct RoomTransitionPart sChapel16Exits[] = {
    { .destination = &sChapel15, .cellX = -1 },
    { .destination = &sChapel05, .cellX = 2, .cameraY = 512 },
};

struct RoomDefinition sChapel16 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sChapel16Layers,
    .graphicsLoads = sChapel16Gfx,
    .paletteLoads = sChapel16Palettes,
    .entityRecords = sChapel16Entities,
    .roomParts = sChapel16Exits,
    .unk_1C = 0x2,
    .mapX = 41,
    .mapY = 20,
};

struct RoomEntityRecord sChapel00Entities[] = {
    { .x = 80, .y = 120, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x4 },
    { .x = 128, .y = 144, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_TINY_DEVIL },
    { .x = 80, .y = 248, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x4 },
    { .x = 168, .y = 288, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_TINY_DEVIL },
    { .x = 80, .y = 400, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .entityId = 1, .spawnParam0 = 0x4, .spawnParam1 = 0x1 },
    { .x = 232, .y = 416, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_OBJECT },
    { .x = 48, .y = 447, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ZOMBIE_OFFICER },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sChapel01Entities[] = {
    { .x = 48, .y = 120, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_CONSUMABLE, .spawnParam0 = 0x83, .spawnParam1 = ITEM_ID_ANTI_VENOM },
    { .x = 104, .y = 159, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_UNE, .spawnParam0 = 0x8, .spawnParam1 = 0x1 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sChapel02Entities[] = {
    { .x = 128, .y = 144, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ROCK_ARMOR },
    { .x = 160, .y = 144, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_FLEAMAN },
    { .x = 256, .y = 112, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY },
    { .x = 256, .y = 128, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x3 },
    { .x = 336, .y = 144, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ROCK_ARMOR },
    { .x = 432, .y = 160, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_FLEAMAN },
    { .x = 512, .y = 112, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY },
    { .x = 512, .y = 128, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x3 },
    { .x = 576, .y = 144, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ROCK_ARMOR },
    { .x = 760, .y = 160, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BOSS_DOOR, .spawnParam1 = 0xa },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sChapel03Entities[] = {
    { .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GHOST, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x12c },
    { .x = 96, .y = 239, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_AXE_ARMOR },
    { .x = 128, .y = 152, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_CONSUMABLE, .spawnParam0 = 0x69, .spawnParam1 = ITEM_ID_HIGH_MIND_UP },
    { .x = 128, .y = 856, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_GOLD, .spawnParam0 = 0x8d, .spawnParam1 = 3 },
    { .x = 176, .y = 543, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_AXE_ARMOR },
    { .x = 224, .y = 368, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_SWINGING_PLATFORM },
    { .x = 288, .y = 368, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_SWINGING_PLATFORM },
    { .x = 312, .y = 632, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_WEAPON, .spawnParam0 = 0x25, .spawnParam1 = ITEM_ID_BAMBOO_SWORD - ITEM_ID_FIRST_WEAPON },
    { .x = 320, .y = 152, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_CONSUMABLE, .spawnParam0 = 0x64, .spawnParam1 = ITEM_ID_HIGH_POTION },
    { .x = 352, .y = 767, .spawnIndex = 12, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BONE_PILLAR, .spawnParam0 = 0x4 },
    { .x = 512, .y = 944, .spawnIndex = 13, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_AXE_ARMOR },
    { .x = 544, .y = 280, .spawnIndex = 14, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BONE_PILLAR, .spawnParam0 = 0x2 },
    { .x = 640, .y = 216, .spawnIndex = 15, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_AXE_ARMOR },
    { .x = 752, .y = 752, .spawnIndex = 16, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BONE_PILLAR, .spawnParam0 = 0x2 },
    { .x = 768, .y = 400, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_SWINGING_PLATFORM },
    { .x = 784, .y = 152, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_CONSUMABLE, .spawnParam0 = 0x60, .spawnParam1 = ITEM_ID_MIND_UP },
    { .x = 832, .y = 400, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_SWINGING_PLATFORM },
    { .x = 888, .y = 704, .spawnIndex = 17, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BONE_PILLAR, .spawnParam0 = 0x2 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sChapel04Entities[] = {
    { .x = 8, .y = 160, .kind = ROOM_ENTITY_KIND_OBJECT },
    { .x = 64, .y = 160, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP },
    { .x = 160, .y = 160, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP },
    { .x = 256, .y = 160, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP },
    { .x = 352, .y = 160, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP },
    { .x = 512, .y = 128, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GHOST, .flags = 0x1, .spawnParam0 = 0x3, .spawnParam1 = 0x3c },
    { .x = 640, .y = 160, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP },
    { .x = 736, .y = 160, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP },
    { .x = 832, .y = 160, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP },
    { .x = 928, .y = 160, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sChapel05Entities[] = {
    { .x = 400, .y = 184, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_GOLD, .spawnParam0 = 0x8f, .spawnParam1 = 3 },
    { .x = 128, .y = 384, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GHOST_DANCER },
    { .x = 384, .y = 384, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GHOST_DANCER },
    { .x = 160, .y = 416, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GHOST_DANCER, .spawnParam0 = 0x1 },
    { .x = 352, .y = 416, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GHOST_DANCER, .spawnParam0 = 0x1 },
    { .x = 192, .y = 448, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GHOST_DANCER },
    { .x = 320, .y = 448, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GHOST_DANCER },
    { .x = 32, .y = 608, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_WHITE_DRAGON, .spawnParam0 = 0x1 },
    { .x = 112, .y = 664, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .flags = 0x1 },
    { .x = 504, .y = 672, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BOSS_DOOR, .spawnParam1 = 0xa },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sChapel06Entities[] = {
    { .x = 448, .y = 120, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_WEAPON, .spawnParam0 = 0x2a, .spawnParam1 = ITEM_ID_TALLHAMMER - ITEM_ID_FIRST_WEAPON },
    { .x = 144, .y = 223, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BOSS_SPAWNER, .flags = 0x1, .spawnParam0 = 0x57, .spawnParam1 = 0xa },
    { .x = 368, .y = 223, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BOSS_SPAWNER, .flags = 0x1, .spawnParam0 = 0x57, .spawnParam1 = 0xa },
    { .x = 256, .y = 256, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BOSS_SPAWNER, .flags = 0x1, .spawnParam0 = 0x57, .spawnParam1 = 0xa },
    { .x = 208, .y = 543, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BOSS_SPAWNER, .flags = 0x1, .spawnParam0 = 0x1d, .spawnParam1 = 0xa },
    { .x = 304, .y = 543, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BOSS_SPAWNER, .flags = 0x1, .spawnParam0 = 0x1d, .spawnParam1 = 0xa },
    { .x = 192, .y = 607, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BOSS_SPAWNER, .flags = 0x1, .spawnParam0 = 0x1d, .spawnParam1 = 0xa },
    { .x = 320, .y = 607, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BOSS_SPAWNER, .flags = 0x1, .spawnParam0 = 0x1d, .spawnParam1 = 0xa },
    { .x = 8, .y = 672, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BOSS_DOOR, .spawnParam0 = 0x1, .spawnParam1 = 0xa },
    { .x = 504, .y = 672, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BOSS_DOOR, .spawnParam0 = 0x1, .spawnParam1 = 0xa },
    { .x = 168, .y = 856, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_SPINNING_BLADE, .spawnParam0 = 0x30, .spawnParam1 = 0x1 },
    { .x = 344, .y = 856, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_SPINNING_BLADE, .spawnParam0 = 0x30 },
    { .x = 8, .y = 928, .spawnIndex = 12, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BOSS_DOOR, .spawnParam0 = 0x1, .spawnParam1 = 0xa },
    { .x = 504, .y = 928, .spawnIndex = 13, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BOSS_DOOR, .spawnParam0 = 0x1, .spawnParam1 = 0xa },
    { .x = 256, .y = 959, .spawnIndex = 14, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MANTICORE, .spawnParam0 = 0x1 },
    { .x = 256, .y = 959, .spawnIndex = 15, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BOSS_SPAWNER, .flags = 0x1, .spawnParam0 = 0x1a, .spawnParam1 = 0xa },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sChapel07Entities[] = {
    { .x = 80, .y = 280, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_DURGA },
    { .x = 96, .y = 447, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x1 },
    { .x = 144, .y = 152, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x1 },
    { .x = 304, .y = 184, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_DURGA },
    { .x = 336, .y = 319, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_AXE_ARMOR },
    { .x = 368, .y = 152, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BONE_PILLAR, .spawnParam0 = 0x2 },
    { .x = 368, .y = 216, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam1 = 0x1 },
    { .x = 368, .y = 296, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE },
    { .x = 528, .y = 152, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x1 },
    { .x = 592, .y = 312, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BONE_PILLAR, .spawnParam0 = 0x2 },
    { .x = 608, .y = 447, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x1 },
    { .x = 616, .y = 216, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_WEAPON, .spawnParam0 = 0x14, .spawnParam1 = ITEM_ID_RAPIER - ITEM_ID_FIRST_WEAPON },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sChapel08Entities[] = {
    { .x = 112, .y = 112, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x4 },
    { .x = 112, .y = 304, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x4, .spawnParam1 = 0x1 },
    { .x = 160, .y = 224, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GIANT_GHOST },
    { .x = 208, .y = 112, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x4 },
    { .x = 208, .y = 664, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_GOLD, .spawnParam0 = 0x8c, .spawnParam1 = 5 },
    { .x = 224, .y = 496, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SKELETON_KNIGHT },
    { .x = 288, .y = 288, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_TINY_DEVIL },
    { .x = 304, .y = 112, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x4 },
    { .x = 304, .y = 304, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x4 },
    { .x = 400, .y = 304, .spawnIndex = 12, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x4 },
    { .x = 400, .y = 432, .spawnIndex = 13, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x4 },
    { .x = 400, .y = 432, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_TINY_DEVIL },
    { .x = 416, .y = 592, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SKELETON_KNIGHT },
    { .x = 496, .y = 304, .spawnIndex = 14, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x4 },
    { .x = 496, .y = 432, .spawnIndex = 15, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x4 },
    { .x = 592, .y = 152, .spawnIndex = 16, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x4 },
    { .x = 672, .y = 152, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_GOLD, .spawnParam0 = 0x8e, .spawnParam1 = 3 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sChapel09Entities[] = {
    { .x = 56, .y = 120, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x3 },
    { .x = 112, .y = 56, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_BLOCK, .flags = 0x1, .spawnParam0 = 0x3, .spawnParam1 = 0x21 },
    { .x = 159, .y = 159, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SKELETON_KNIGHT },
    { .x = 200, .y = 120, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_ARMOR, .spawnParam0 = 0x3a, .spawnParam1 = ITEM_ID_SILK_ROBE - ITEM_ID_FIRST_ARMOR },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sChapel10Entities[] = {
    { .x = 8, .y = 160, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BOSS_DOOR, .spawnParam1 = 0xa },
    { .x = 80, .y = 175, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_UNE },
    { .x = 192, .y = 159, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SKELETON },
    { .x = 256, .y = 128, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x3 },
    { .x = 304, .y = 175, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_UNE },
    { .x = 352, .y = 159, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ROCK_ARMOR },
    { .x = 400, .y = 175, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_UNE },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sChapel11Entities[] = {
    { .x = 64, .y = 96, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x4 },
    { .x = 184, .y = 112, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_TINY_DEVIL },
    { .x = 168, .y = 264, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY },
    { .x = 64, .y = 272, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x4 },
    { .x = 120, .y = 328, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY },
    { .x = 136, .y = 328, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY },
    { .x = 176, .y = 384, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GHOST },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sChapel13Entities[] = {
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sChapel15Entities[] = {
    { .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_WINGED_SKELETON, .flags = 0x1, .spawnParam0 = 0x2, .spawnParam1 = 0x1 },
    { .x = 48, .y = 176, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x4 },
    { .x = 144, .y = 248, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_SPINNING_BLADE, .spawnParam0 = 0x20 },
    { .x = 48, .y = 304, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x4 },
    { .x = 192, .y = 312, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ZOMBIE_OFFICER },
    { .x = 144, .y = 440, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ZOMBIE_OFFICER },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sChapel16Entities[] = {
    { .x = 128, .y = 152, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ROCK_ARMOR },
    { .x = 208, .y = 152, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SKELETON_KNIGHT },
    { .x = 256, .y = 128, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x3, .spawnParam1 = 0x1 },
    { .x = 304, .y = 152, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SKELETON_KNIGHT },
    { .x = 384, .y = 152, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ROCK_ARMOR },
    ROOM_ENTITY_LIST_END,
};
