/*
 * Study (AREA_STUDY): the rooms of sStudyRooms and their entity lists.
 * Room names: sStudyNN = room NN of the Study.
 *
 * Each room: BG layers, graphics and palette loads, transitions (looked up
 * by map cell, no terminator) and then the definition itself, in ROM order.
 * Generated from the ROM (0x08512b80-0x08513f0c). Zero fields are left out.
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
extern struct RoomBgDimensions sRoomBgMap_0812B23C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812B2CC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812B35C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812B56C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812B77C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812B98C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812BC1C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812BEAC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812C13C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812C3CC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812C65C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812C6EC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812C77C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812C80C;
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
extern struct RoomBgDimensions sRoomBgMap_0812CACC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812CBDC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812CCEC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812CDFC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812CF0C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812CF9C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812D02C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812D0BC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812D1CC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812D2DC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812D4EC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812D6FC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812D90C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812DB1C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812DD2C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812DF3C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812E14C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812E35C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812E46C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812E57C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812E68C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812E79C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812E8AC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812E93C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812E9CC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812EA5C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812EAEC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812EB7C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812EC0C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812ED1C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812EE2C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812EF3C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812F04C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812F15C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812F26C;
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
extern struct RoomBgDimensions sRoomBgMap_0815D4DC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815D56C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815D5FC;
#endif
extern struct RoomDefinition sChapel13;
extern struct RoomDefinition sForbidden01;
extern struct RoomDefinition sStudy00;
extern struct RoomDefinition sStudy01;
extern struct RoomDefinition sStudy02;
extern struct RoomDefinition sStudy03;
extern struct RoomDefinition sStudy04;
extern struct RoomDefinition sStudy05;
extern struct RoomDefinition sStudy06;
extern struct RoomDefinition sStudy07;
extern struct RoomDefinition sStudy08;
extern struct RoomDefinition sStudy09;
extern struct RoomDefinition sStudy10;
extern struct RoomDefinition sStudy11;
extern struct RoomDefinition sStudy12;
extern struct RoomDefinition sStudy13;
extern struct RoomDefinition sStudy14;
extern struct RoomDefinition sStudy15;
extern struct RoomDefinition sStudy16;
extern struct RoomDefinition sStudy17;
extern struct RoomDefinition sStudy18;
extern struct RoomDefinition sStudy19;
extern struct RoomDefinition sStudy20;
extern struct RoomDefinition sStudy21;
extern struct RoomEntityRecord sCorridor14Entities[];
extern struct RoomEntityRecord sStudy00Entities[];
extern struct RoomEntityRecord sStudy01Entities[];
extern struct RoomEntityRecord sStudy02Entities[];
extern struct RoomEntityRecord sStudy03Entities[];
extern struct RoomEntityRecord sStudy04Entities[];
extern struct RoomEntityRecord sStudy05Entities[];
extern struct RoomEntityRecord sStudy06Entities[];
extern struct RoomEntityRecord sStudy07Entities[];
extern struct RoomEntityRecord sStudy08Entities[];
extern struct RoomEntityRecord sStudy09Entities[];
extern struct RoomEntityRecord sStudy10Entities[];
extern struct RoomEntityRecord sStudy11Entities[];
extern struct RoomEntityRecord sStudy13Entities[];
extern struct RoomEntityRecord sStudy14Entities[];
extern struct RoomEntityRecord sStudy15Entities[];
extern struct RoomEntityRecord sStudy16Entities[];
extern struct RoomEntityRecord sStudy17Entities[];
extern struct RoomEntityRecord sStudy18Entities[];
extern struct RoomEntityRecord sStudy19Entities[];
extern struct RoomEntityRecord sStudy20Entities[];
extern struct RoomEntityRecord sStudy21Entities[];
#ifndef AOS_PC
extern u32 sRoomGfx_08119870[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119888[];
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
extern u32 sRoomGfx_08119968[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119970[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119978[];
#endif
#ifndef AOS_PC
extern u32 sRoomPalette_08119C10[];
#endif
#ifndef AOS_PC
extern u32 sRoomPalette_08119F58[];
#endif
#ifndef AOS_PC
extern u32 sRoomPalette_0811AF08[];
#endif

/*
 * Room 0: map cell (39, 24), 1 x 1 screen. Items: Melon, Kaiser Knuckle
 * (hard mode).
 */
struct RoomBgLayerDefinition sStudy00Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812B23C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812B2CC },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812B35C },  /* BG3 */
};

struct RoomResourceLoad sStudy00Gfx[] = {
    { sRoomGfx_08119950, 16, 0, 4 },
    { sRoomGfx_08119958, 20, 0, 4 },
    { sRoomGfx_08119960, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sStudy00Palettes[] = {
    { sRoomPalette_0811AF08, 0, 0, 7 },
    { NULL },
};

struct RoomTransitionPart sStudy00Exits[] = {
    { .destination = &sStudy01, .cellX = 1 },
};

struct RoomDefinition sStudy00 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sStudy00Layers,
    .graphicsLoads = sStudy00Gfx,
    .paletteLoads = sStudy00Palettes,
    .entityRecords = sStudy00Entities,
    .roomParts = sStudy00Exits,
    .unk_1C = 0x1,
    .mapX = 39,
    .mapY = 24,
};

/*
 * Room 1: map cell (40, 24), 2 x 2 screens. Enemies: Ectoplasm, Rock Armor,
 * Catoblepas. Items: gold.
 */
struct RoomBgLayerDefinition sStudy01Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 512, .dimensions = &sRoomBgMap_0812B56C },  /* BG1 */
    { .layer = 27, .scrollMode = 13, .control = 0x1e48, .pixelWidth = 448, .pixelHeight = 448, .dimensions = &sRoomBgMap_0812B77C },  /* BG2 */
    { .layer = 31, .scrollMode = 13, .control = 0x1f48, .pixelWidth = 448, .pixelHeight = 448, .dimensions = &sRoomBgMap_0812B98C },  /* BG3 */
};

struct RoomResourceLoad sStudy01Gfx[] = {
    { sRoomGfx_08119968, 16, 0, 4 },
    { sRoomGfx_08119970, 20, 0, 4 },
    { sRoomGfx_08119978, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sStudy01Palettes[] = {
    { sRoomPalette_0811AF08, 0, 0, 8 },
    { NULL },
};

struct RoomTransitionPart sStudy01Exits[] = {
    { .destination = &sStudy00, .cellX = -1, .unk_8 = 0xffd0 },
    { .destination = &sStudy14, .cellY = 2 },
    { .destination = &sStudy03, .cellX = 2, .cellY = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sStudy01 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sStudy01Layers,
    .graphicsLoads = sStudy01Gfx,
    .paletteLoads = sStudy01Palettes,
    .entityRecords = sStudy01Entities,
    .roomParts = sStudy01Exits,
    .unk_1C = 0x3,
    .blendControl = 0x1a44,
    .mapX = 40,
    .mapY = 24,
};

/*
 * Room 2: map cell (42, 24), 5 x 1 screens. Enemies: Evil Butcher, Giant
 * Ghost, Bone Pillar. Items: Uncurse Potion.
 */
struct RoomBgLayerDefinition sStudy02Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 1280, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812BC1C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 1280, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812BEAC },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 1280, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812C13C },  /* BG3 */
};

struct RoomResourceLoad sStudy02Gfx[] = {
    { sRoomGfx_08119950, 16, 0, 4 },
    { sRoomGfx_08119958, 20, 0, 4 },
    { sRoomGfx_08119960, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sStudy02Palettes[] = {
    { sRoomPalette_0811AF08, 0, 0, 7 },
    { NULL },
};

struct RoomTransitionPart sStudy02Exits[] = {
    { .destination = &sStudy06, .cellX = 1, .cellY = -1, .entryXOffset = 65520, .unk_8 = 0x30, .cameraY = 256 },
    { .destination = &sStudy10, .cellX = 5 },
};

struct RoomDefinition sStudy02 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sStudy02Layers,
    .graphicsLoads = sStudy02Gfx,
    .paletteLoads = sStudy02Palettes,
    .entityRecords = sStudy02Entities,
    .roomParts = sStudy02Exits,
    .unk_1C = 0x2,
    .mapX = 42,
    .mapY = 24,
};

/*
 * Room 3: map cell (42, 25), 5 x 1 screens. Enemies: Fleaman, Ectoplasm,
 * Arachne.
 */
struct RoomBgLayerDefinition sStudy03Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 1280, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812C3CC },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 1280, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812C65C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 1280, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sStudy03Gfx[] = {
    { sRoomGfx_08119950, 16, 0, 4 },
    { sRoomGfx_08119958, 20, 0, 4 },
    { sRoomGfx_08119960, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sStudy03Palettes[] = {
    { sRoomPalette_0811AF08, 0, 0, 7 },
    { NULL },
};

struct RoomTransitionPart sStudy03Exits[] = {
    { .destination = &sStudy01, .cellX = -1, .cameraX = 272, .cameraY = 256 },
    { .destination = &sStudy10, .cellX = 5, .cameraY = 256 },
};

struct RoomDefinition sStudy03 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sStudy03Layers,
    .graphicsLoads = sStudy03Gfx,
    .paletteLoads = sStudy03Palettes,
    .entityRecords = sStudy03Entities,
    .roomParts = sStudy03Exits,
    .unk_1C = 0x2,
    .mapX = 42,
    .mapY = 25,
};

/* Room 4: map cell (42, 26), 1 x 1 screen. */
struct RoomBgLayerDefinition sStudy04Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812C6EC },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812C77C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812C80C },  /* BG3 */
};

struct RoomResourceLoad sStudy04Gfx[] = {
    { sRoomGfx_08119950, 16, 0, 4 },
    { sRoomGfx_08119958, 20, 0, 4 },
    { sRoomGfx_08119960, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sStudy04Palettes[] = {
    { sRoomPalette_0811AF08, 0, 0, 7 },
    { NULL },
};

struct RoomTransitionPart sStudy04Exits[] = {
    { .destination = &sStudy14, .cellX = -1, .cameraX = 272 },
    { .destination = &sStudy07, .cellX = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sStudy04 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sStudy04Layers,
    .graphicsLoads = sStudy04Gfx,
    .paletteLoads = sStudy04Palettes,
    .entityRecords = sStudy04Entities,
    .roomParts = sStudy04Exits,
    .unk_1C = 0x2,
    .mapX = 42,
    .mapY = 26,
};

/* Room 5: map cell (42, 27), 1 x 1 screen. Items: Ability soul 3. */
struct RoomBgLayerDefinition sStudy05Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812C89C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812C92C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812C9BC },  /* BG3 */
};

struct RoomResourceLoad sStudy05Gfx[] = {
    { sRoomGfx_08119950, 16, 0, 4 },
    { sRoomGfx_08119958, 20, 0, 4 },
    { sRoomGfx_08119960, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sStudy05Palettes[] = {
    { sRoomPalette_0811AF08, 0, 0, 7 },
    { NULL },
};

struct RoomTransitionPart sStudy05Exits[] = {
    { .destination = &sStudy15, .cellX = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sStudy05 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sStudy05Layers,
    .graphicsLoads = sStudy05Gfx,
    .paletteLoads = sStudy05Palettes,
    .entityRecords = sStudy05Entities,
    .roomParts = sStudy05Exits,
    .unk_1C = 0x1,
    .mapX = 42,
    .mapY = 27,
};

/* Room 6: map cell (43, 22), 1 x 2 screens. Enemies: Winged Skeleton. */
struct RoomBgLayerDefinition sStudy06Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0812CACC },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0812CBDC },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0812CCEC },  /* BG3 */
};

struct RoomResourceLoad sStudy06Gfx[] = {
    { sRoomGfx_08119968, 16, 0, 4 },
    { sRoomGfx_08119970, 20, 0, 4 },
    { sRoomGfx_08119978, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sStudy06Palettes[] = {
    { sRoomPalette_0811AF08, 0, 0, 8 },
    { NULL },
};

struct RoomTransitionPart sStudy06Exits[] = {
    { .destination = &sChapel13, .cellX = -1, .unk_8 = 0xffd0 },
    { .destination = &sStudy19, .cellX = 1, .unk_8 = 0xffd0 },
    { .destination = &sStudy02, .cellY = 2, .unk_8 = 0xffd0, .cameraX = 272 },
};

struct RoomDefinition sStudy06 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sStudy06Layers,
    .graphicsLoads = sStudy06Gfx,
    .paletteLoads = sStudy06Palettes,
    .entityRecords = sStudy06Entities,
    .roomParts = sStudy06Exits,
    .unk_1C = 0x3,
    .mapX = 43,
    .mapY = 22,
};

/*
 * Room 7: map cell (43, 26), 2 x 1 screens. Enemies: Catoblepas, Ectoplasm,
 * Minotaur.
 */
struct RoomBgLayerDefinition sStudy07Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812CDFC },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812CF0C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sStudy07Gfx[] = {
    { sRoomGfx_08119950, 16, 0, 4 },
    { sRoomGfx_08119958, 20, 0, 4 },
    { sRoomGfx_08119960, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sStudy07Palettes[] = {
    { sRoomPalette_0811AF08, 0, 0, 7 },
    { NULL },
};

struct RoomTransitionPart sStudy07Exits[] = {
    { .destination = &sStudy04, .cellX = -1, .unk_8 = 0xffd0 },
    { .destination = &sStudy16, .cellX = 2 },
};

struct RoomDefinition sStudy07 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sStudy07Layers,
    .graphicsLoads = sStudy07Gfx,
    .paletteLoads = sStudy07Palettes,
    .entityRecords = sStudy07Entities,
    .roomParts = sStudy07Exits,
    .unk_1C = 0x2,
    .mapX = 43,
    .mapY = 26,
};

/* Room 8: map cell (47, 22), 1 x 1 screen. Items: Hammer. */
struct RoomBgLayerDefinition sStudy08Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812CF9C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812D02C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812D0BC },  /* BG3 */
};

struct RoomResourceLoad sStudy08Gfx[] = {
    { sRoomGfx_08119950, 16, 0, 4 },
    { sRoomGfx_08119958, 20, 0, 4 },
    { sRoomGfx_08119960, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sStudy08Palettes[] = {
    { sRoomPalette_0811AF08, 0, 0, 7 },
    { NULL },
};

struct RoomTransitionPart sStudy08Exits[] = {
    { .destination = &sStudy20, .cellX = -1 },
};

struct RoomDefinition sStudy08 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sStudy08Layers,
    .graphicsLoads = sStudy08Gfx,
    .paletteLoads = sStudy08Palettes,
    .entityRecords = sStudy08Entities,
    .roomParts = sStudy08Exits,
    .unk_1C = 0x1,
    .mapX = 47,
    .mapY = 22,
};

/* Room 9: map cell (47, 23), 2 x 1 screens. Items: Heart Pendant. */
struct RoomBgLayerDefinition sStudy09Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812D1CC },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812D2DC },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sStudy09Gfx[] = {
    { sRoomGfx_08119950, 16, 0, 4 },
    { sRoomGfx_08119958, 20, 0, 4 },
    { sRoomGfx_08119960, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sStudy09Palettes[] = {
    { sRoomPalette_0811AF08, 0, 0, 7 },
    { NULL },
};

struct RoomTransitionPart sStudy09Exits[] = {
    { .destination = &sStudy10, .cellX = 1, .cellY = 1, .cameraX = 256 },
};

struct RoomDefinition sStudy09 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sStudy09Layers,
    .graphicsLoads = sStudy09Gfx,
    .paletteLoads = sStudy09Palettes,
    .entityRecords = sStudy09Entities,
    .roomParts = sStudy09Exits,
    .unk_1C = 0x1,
    .mapX = 47,
    .mapY = 23,
};

/* Room 10: map cell (47, 24), 2 x 2 screens. Items: Broadsword. */
struct RoomBgLayerDefinition sStudy10Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 512, .dimensions = &sRoomBgMap_0812D4EC },  /* BG1 */
    { .layer = 27, .scrollMode = 13, .control = 0x1e48, .pixelWidth = 448, .pixelHeight = 448, .dimensions = &sRoomBgMap_0812D6FC },  /* BG2 */
    { .layer = 31, .scrollMode = 13, .control = 0x1f48, .pixelWidth = 448, .pixelHeight = 448, .dimensions = &sRoomBgMap_0812D90C },  /* BG3 */
};

struct RoomResourceLoad sStudy10Gfx[] = {
    { sRoomGfx_08119968, 16, 0, 4 },
    { sRoomGfx_08119970, 20, 0, 4 },
    { sRoomGfx_08119978, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sStudy10Palettes[] = {
    { sRoomPalette_0811AF08, 0, 0, 8 },
    { NULL },
};

struct RoomTransitionPart sStudy10Exits[] = {
    { .destination = &sStudy02, .cellX = -1, .unk_8 = 0xffd0, .cameraX = 1040 },
    { .destination = &sStudy09, .cellX = 1, .cellY = -1, .cameraX = 256 },
    { .destination = &sStudy03, .cellX = -1, .cellY = 1, .unk_8 = 0xffd0, .cameraX = 1040 },
};

struct RoomDefinition sStudy10 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sStudy10Layers,
    .graphicsLoads = sStudy10Gfx,
    .paletteLoads = sStudy10Palettes,
    .entityRecords = sStudy10Entities,
    .roomParts = sStudy10Exits,
    .unk_1C = 0x3,
    .blendControl = 0x1a44,
    .mapX = 47,
    .mapY = 24,
};

/*
 * Room 11: map cell (47, 26), 2 x 2 screens. Enemies: Catoblepas, Student
 * Witch. Items: Whip Sword.
 */
struct RoomBgLayerDefinition sStudy11Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 512, .dimensions = &sRoomBgMap_0812DB1C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 512, .dimensions = &sRoomBgMap_0812DD2C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 512, .dimensions = &sRoomBgMap_0812DF3C },  /* BG3 */
};

struct RoomResourceLoad sStudy11Gfx[] = {
    { sRoomGfx_08119950, 16, 0, 4 },
    { sRoomGfx_08119970, 20, 0, 4 },
    { sRoomGfx_08119978, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sStudy11Palettes[] = {
    { sRoomPalette_0811AF08, 0, 0, 8 },
    { NULL },
};

struct RoomTransitionPart sStudy11Exits[] = {
    { .destination = &sStudy18, .cellX = -1, .cellY = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sStudy11 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sStudy11Layers,
    .graphicsLoads = sStudy11Gfx,
    .paletteLoads = sStudy11Palettes,
    .entityRecords = sStudy11Entities,
    .roomParts = sStudy11Exits,
    .unk_1C = 0x1,
    .mapX = 47,
    .mapY = 26,
};

/* Room 12: map cell (39, 26), 1 x 1 screen. Save room. */
struct RoomBgLayerDefinition sStudy12Layers[] = {
    { .layer = 22, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D17C },  /* BG1 */
    { .layer = 27, .scrollMode = 35, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D20C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D29C },  /* BG3 */
};

struct RoomResourceLoad sStudy12Gfx[] = {
    { sRoomGfx_08119870, 16, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sStudy12Palettes[] = {
    { sRoomPalette_08119C10, 0, 0, 6 },
    { NULL },
};

struct RoomTransitionPart sStudy12Exits[] = {
    { .destination = &sStudy14, .cellX = 1 },
};

struct RoomDefinition sStudy12 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sStudy12Layers,
    .graphicsLoads = sStudy12Gfx,
    .paletteLoads = sStudy12Palettes,
    .entityRecords = sCorridor14Entities,
    .roomParts = sStudy12Exits,
    .unk_1C = 0x1,
    .mapX = 39,
    .mapY = 26,
};

/* Room 13: map cell (39, 27), 1 x 1 screen. Transition room. */
struct RoomBgLayerDefinition sStudy13Layers[] = {
    { .layer = 6, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D4DC },  /* BG1 */
    { .layer = 22, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D56C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D5FC },  /* BG3 */
};

struct RoomResourceLoad sStudy13Gfx[] = {
    { sRoomGfx_08119888, 16, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sStudy13Palettes[] = {
    { sRoomPalette_08119F58, 0, 0, 4 },
    { NULL },
};

struct RoomTransitionPart sStudy13Exits[] = {
    { .destination = &sForbidden01, .cellX = -1, .unk_8 = 0xffd0 },
    { .destination = &sStudy14, .cellX = 1, .cameraY = 256 },
};

struct RoomDefinition sStudy13 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sStudy13Layers,
    .graphicsLoads = sStudy13Gfx,
    .paletteLoads = sStudy13Palettes,
    .entityRecords = sStudy13Entities,
    .roomParts = sStudy13Exits,
    .unk_1C = 0x2,
    .mapX = 39,
    .mapY = 27,
};

/*
 * Room 14: map cell (40, 26), 2 x 2 screens. Enemies: Bone Pillar, Skull
 * Archer, Student Witch. Items: Ancient Book 1.
 */
struct RoomBgLayerDefinition sStudy14Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 512, .dimensions = &sRoomBgMap_0812E14C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 512, .dimensions = &sRoomBgMap_0812E35C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 512 },  /* BG3 */
};

struct RoomResourceLoad sStudy14Gfx[] = {
    { sRoomGfx_08119968, 16, 0, 4 },
    { sRoomGfx_08119970, 20, 0, 4 },
    { sRoomGfx_08119978, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sStudy14Palettes[] = {
    { sRoomPalette_0811AF08, 0, 0, 8 },
    { NULL },
};

struct RoomTransitionPart sStudy14Exits[] = {
    { .destination = &sStudy01, .cellY = -1, .unk_8 = 0x30, .cameraY = 256 },
    { .destination = &sStudy12, .cellX = -1, .unk_8 = 0xffd0 },
    { .destination = &sStudy04, .cellX = 2, .unk_8 = 0xffd0 },
    { .destination = &sStudy13, .cellX = -1, .cellY = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sStudy14 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sStudy14Layers,
    .graphicsLoads = sStudy14Gfx,
    .paletteLoads = sStudy14Palettes,
    .entityRecords = sStudy14Entities,
    .roomParts = sStudy14Exits,
    .unk_1C = 0x4,
    .mapX = 40,
    .mapY = 26,
};

/* Room 15: map cell (43, 27), 2 x 1 screens. Enemies: Great Armor. */
struct RoomBgLayerDefinition sStudy15Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812E46C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812E57C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sStudy15Gfx[] = {
    { sRoomGfx_08119950, 16, 0, 4 },
    { sRoomGfx_08119958, 20, 0, 4 },
    { sRoomGfx_08119960, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sStudy15Palettes[] = {
    { sRoomPalette_0811AF08, 0, 0, 7 },
    { NULL },
};

struct RoomTransitionPart sStudy15Exits[] = {
    { .destination = &sStudy05, .cellX = -1, .unk_8 = 0xffd0 },
    { .destination = &sStudy16, .cellX = 2, .cameraY = 256 },
};

struct RoomDefinition sStudy15 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sStudy15Layers,
    .graphicsLoads = sStudy15Gfx,
    .paletteLoads = sStudy15Palettes,
    .entityRecords = sStudy15Entities,
    .roomParts = sStudy15Exits,
    .unk_1C = 0x2,
    .mapX = 43,
    .mapY = 27,
};

/* Room 16: map cell (45, 26), 1 x 2 screens. */
struct RoomBgLayerDefinition sStudy16Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0812E68C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0812E79C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0812E8AC },  /* BG3 */
};

struct RoomResourceLoad sStudy16Gfx[] = {
    { sRoomGfx_08119968, 16, 0, 4 },
    { sRoomGfx_08119970, 20, 0, 4 },
    { sRoomGfx_08119978, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sStudy16Palettes[] = {
    { sRoomPalette_0811AF08, 0, 0, 8 },
    { NULL },
};

struct RoomTransitionPart sStudy16Exits[] = {
    { .destination = &sStudy07, .cellX = -1, .unk_8 = 0xffd0, .cameraX = 272 },
    { .destination = &sStudy17, .cellX = 1, .unk_8 = 0xffd0 },
    { .destination = &sStudy15, .cellX = -1, .cellY = 1, .unk_8 = 0xffd0, .cameraX = 272 },
    { .destination = &sStudy18, .cellX = 1, .cellY = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sStudy16 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sStudy16Layers,
    .graphicsLoads = sStudy16Gfx,
    .paletteLoads = sStudy16Palettes,
    .entityRecords = sStudy16Entities,
    .roomParts = sStudy16Exits,
    .unk_1C = 0x4,
    .mapX = 45,
    .mapY = 26,
};

/* Room 17: map cell (46, 26), 1 x 1 screen. Items: gold. */
struct RoomBgLayerDefinition sStudy17Layers[] = {
    { .layer = 22, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812E93C },  /* BG1 */
    { .layer = 27, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812E9CC },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812EA5C },  /* BG3 */
};

struct RoomResourceLoad sStudy17Gfx[] = {
    { sRoomGfx_08119950, 16, 0, 4 },
    { sRoomGfx_08119958, 20, 0, 4 },
    { sRoomGfx_08119960, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sStudy17Palettes[] = {
    { sRoomPalette_0811AF08, 0, 0, 7 },
    { NULL },
};

struct RoomTransitionPart sStudy17Exits[] = {
    { .destination = &sStudy16, .cellX = -1 },
};

struct RoomDefinition sStudy17 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sStudy17Layers,
    .graphicsLoads = sStudy17Gfx,
    .paletteLoads = sStudy17Palettes,
    .entityRecords = sStudy17Entities,
    .roomParts = sStudy17Exits,
    .unk_1C = 0x1,
    .mapX = 46,
    .mapY = 26,
};

/* Room 18: map cell (46, 27), 1 x 1 screen. */
struct RoomBgLayerDefinition sStudy18Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812EAEC },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812EB7C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812EC0C },  /* BG3 */
};

struct RoomResourceLoad sStudy18Gfx[] = {
    { sRoomGfx_08119950, 16, 0, 4 },
    { sRoomGfx_08119958, 20, 0, 4 },
    { sRoomGfx_08119960, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sStudy18Palettes[] = {
    { sRoomPalette_0811AF08, 0, 0, 7 },
    { NULL },
};

struct RoomTransitionPart sStudy18Exits[] = {
    { .destination = &sStudy16, .cellX = -1, .cameraY = 256 },
    { .destination = &sStudy11, .cellX = 1, .cameraY = 256 },
};

struct RoomDefinition sStudy18 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sStudy18Layers,
    .graphicsLoads = sStudy18Gfx,
    .paletteLoads = sStudy18Palettes,
    .entityRecords = sStudy18Entities,
    .roomParts = sStudy18Exits,
    .unk_1C = 0x2,
    .mapX = 46,
    .mapY = 27,
};

/* Room 19: map cell (44, 22), 2 x 1 screens. Enemies: Durga, Tiny Devil. */
struct RoomBgLayerDefinition sStudy19Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812ED1C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812EE2C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sStudy19Gfx[] = {
    { sRoomGfx_08119950, 16, 0, 4 },
    { sRoomGfx_08119958, 20, 0, 4 },
    { sRoomGfx_08119960, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sStudy19Palettes[] = {
    { sRoomPalette_0811AF08, 0, 0, 7 },
    { NULL },
};

struct RoomTransitionPart sStudy19Exits[] = {
    { .destination = &sStudy06, .cellX = -1 },
    { .destination = &sStudy20, .cellX = 2 },
};

struct RoomDefinition sStudy19 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sStudy19Layers,
    .graphicsLoads = sStudy19Gfx,
    .paletteLoads = sStudy19Palettes,
    .entityRecords = sStudy19Entities,
    .roomParts = sStudy19Exits,
    .unk_1C = 0x2,
    .mapX = 44,
    .mapY = 22,
};

/* Room 20: map cell (46, 22), 1 x 2 screens. */
struct RoomBgLayerDefinition sStudy20Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0812EF3C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0812F04C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0812E8AC },  /* BG3 */
};

struct RoomResourceLoad sStudy20Gfx[] = {
    { sRoomGfx_08119968, 16, 0, 4 },
    { sRoomGfx_08119970, 20, 0, 4 },
    { sRoomGfx_08119978, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sStudy20Palettes[] = {
    { sRoomPalette_0811AF08, 0, 0, 8 },
    { NULL },
};

struct RoomTransitionPart sStudy20Exits[] = {
    { .destination = &sStudy19, .cellX = -1, .unk_8 = 0xffd0, .cameraX = 272 },
    { .destination = &sStudy08, .cellX = 1, .unk_8 = 0xffd0 },
    { .destination = &sStudy21, .cellX = -1, .cellY = 1, .unk_8 = 0xffd0, .cameraX = 272 },
};

struct RoomDefinition sStudy20 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sStudy20Layers,
    .graphicsLoads = sStudy20Gfx,
    .paletteLoads = sStudy20Palettes,
    .entityRecords = sStudy20Entities,
    .roomParts = sStudy20Exits,
    .unk_1C = 0x3,
    .mapX = 46,
    .mapY = 22,
};

/*
 * Room 21: map cell (44, 23), 2 x 1 screens. Enemies: Student Witch, Giant
 * Ghost. Items: Bastard Sword.
 */
struct RoomBgLayerDefinition sStudy21Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812F15C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812F26C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sStudy21Gfx[] = {
    { sRoomGfx_08119950, 16, 0, 4 },
    { sRoomGfx_08119958, 20, 0, 4 },
    { sRoomGfx_08119960, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sStudy21Palettes[] = {
    { sRoomPalette_0811AF08, 0, 0, 7 },
    { NULL },
};

struct RoomTransitionPart sStudy21Exits[] = {
    { .destination = &sStudy20, .cellX = 2, .cameraY = 256 },
};

struct RoomDefinition sStudy21 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sStudy21Layers,
    .graphicsLoads = sStudy21Gfx,
    .paletteLoads = sStudy21Palettes,
    .entityRecords = sStudy21Entities,
    .roomParts = sStudy21Exits,
    .unk_1C = 0x1,
    .mapX = 44,
    .mapY = 23,
};

struct RoomEntityRecord sStudy00Entities[] = {
    { .x = 24, .y = 120, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_CONSUMABLE, .spawnParam0 = 0x85, .spawnParam1 = ITEM_ID_MELON },
    { .x = 128, .y = 184, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_HARD_MODE_ITEM, .entityId = ITEM_CATEGORY_WEAPON, .spawnParam0 = 0x2f, .spawnParam1 = ITEM_ID_KAISER_KNUCKLE - ITEM_ID_FIRST_WEAPON },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sStudy01Entities[] = {
    { .x = 16, .y = 128, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_BLOCK, .flags = 0x1, .spawnParam0 = 0x6, .spawnParam1 = 0x22 },
    { .x = 92, .y = 320, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ECTOPLASM },
    { .x = 154, .y = 255, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ROCK_ARMOR },
    { .x = 207, .y = 340, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ECTOPLASM },
    { .x = 208, .y = 384, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x5, .spawnParam1 = 0x1 },
    { .x = 288, .y = 432, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_CATOBLEPAS },
    { .x = 304, .y = 318, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ECTOPLASM },
    { .x = 338, .y = 164, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ECTOPLASM },
    { .x = 448, .y = 127, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_GOLD, .spawnParam0 = 0x90, .spawnParam1 = 3 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sStudy02Entities[] = {
    { .x = 128, .y = 184, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_CONSUMABLE, .spawnParam0 = 0x84, .spawnParam1 = ITEM_ID_UNCURSE_POTION },
    { .x = 256, .y = 127, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x2 },
    { .x = 448, .y = 151, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x2 },
    { .x = 512, .y = 176, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_EVIL_BUTCHER, .spawnParam1 = 0x1 },
    { .x = 528, .y = 151, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x2 },
    { .x = 608, .y = 112, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GIANT_GHOST },
    { .x = 624, .y = 151, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x2, .spawnParam1 = 0x1 },
    { .x = 720, .y = 151, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x2 },
    { .x = 768, .y = 151, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x2 },
    { .x = 768, .y = 176, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_EVIL_BUTCHER, .spawnParam1 = 0x1 },
    { .x = 816, .y = 151, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x2, .spawnParam1 = 0x1 },
    { .x = 912, .y = 151, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x2 },
    { .x = 960, .y = 176, .spawnIndex = 12, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_EVIL_BUTCHER, .spawnParam1 = 0x1 },
    { .x = 976, .y = 151, .spawnIndex = 13, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x2 },
    { .x = 1040, .y = 176, .spawnIndex = 14, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BONE_PILLAR, .spawnParam0 = 0x4 },
    { .x = 1104, .y = 151, .spawnIndex = 15, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x2 },
    { .x = 1168, .y = 151, .spawnIndex = 16, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x2 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sStudy03Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x19 },
    { .x = 160, .y = 151, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x5 },
    { .x = 208, .y = 176, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_FLEAMAN },
    { .x = 256, .y = 112, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ECTOPLASM },
    { .x = 272, .y = 176, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ARACHNE },
    { .x = 304, .y = 128, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ECTOPLASM },
    { .x = 352, .y = 151, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x5 },
    { .x = 496, .y = 144, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_FLEAMAN },
    { .x = 640, .y = 151, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x5, .spawnParam1 = 0x1 },
    { .x = 648, .y = 128, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ECTOPLASM },
    { .x = 768, .y = 112, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ECTOPLASM },
    { .x = 800, .y = 144, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ARACHNE },
    { .x = 832, .y = 151, .spawnIndex = 12, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x5 },
    { .x = 1008, .y = 127, .spawnIndex = 13, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x5 },
    { .x = 1136, .y = 144, .spawnIndex = 14, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_FLEAMAN },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sStudy04Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_EVENT_SCENE_CONTROLLER, .flags = 0x1, .spawnParam0 = 0x5 },
    { .x = 24, .y = 135, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x5 },
    { .x = 216, .y = 135, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x5 },
    { .x = 80, .y = 159, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_FLAG_SPAWNER, .flags = 0x1, .spawnParam0 = 0xa, .spawnParam1 = 0x22 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sStudy05Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_EVENT_SCENE_CONTROLLER, .flags = 0x1, .spawnParam0 = 0x19 },
    { .x = 24, .y = 112, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ROOM_ITEM_SOUL_BASE + SOUL_TYPE_ABILITY, .spawnParam0 = 0x3, .spawnParam1 = 3 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sStudy06Entities[] = {
    { .x = 8, .y = 160, .kind = ROOM_ENTITY_KIND_OBJECT },
    { .x = 56, .y = 119, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x5 },
    { .x = 168, .y = 119, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x5, .spawnParam1 = 0x1 },
    { .x = 112, .y = 176, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_SPINNING_BLADE, .spawnParam0 = 0x20 },
    { .x = 48, .y = 336, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_SPINNING_BLADE, .spawnParam0 = 0x20, .spawnParam1 = 0x1 },
    { .x = 176, .y = 336, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_SPINNING_BLADE, .spawnParam0 = 0x20 },
    { .y = 343, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_WINGED_SKELETON, .spawnParam0 = 0x1, .spawnParam1 = 0x1 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sStudy07Entities[] = {
    { .x = 112, .y = 151, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xa },
    { .x = 176, .y = 151, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xa },
    { .x = 248, .y = 151, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xa },
    { .x = 144, .y = 191, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_CATOBLEPAS },
    { .x = 256, .y = 159, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ECTOPLASM },
    { .x = 264, .y = 151, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xa },
    { .x = 304, .y = 191, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MINOTAUR },
    { .x = 336, .y = 151, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xa },
    { .x = 400, .y = 151, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xa },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sStudy08Entities[] = {
    { .x = 120, .y = 184, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_WEAPON, .spawnParam0 = 0x29, .spawnParam1 = ITEM_ID_HAMMER - ITEM_ID_FIRST_WEAPON },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sStudy09Entities[] = {
    { .x = 48, .y = 127, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_ARMOR, .spawnParam0 = 0x43, .spawnParam1 = ITEM_ID_HEART_PENDANT - ITEM_ID_FIRST_ARMOR },
    { .x = 160, .y = 127, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x1 },
    { .x = 208, .y = 127, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x1 },
    { .x = 256, .y = 127, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x1 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sStudy10Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_PUSH_BLOCK_GROUP, .flags = 0x1 },
    { .x = 400, .y = 191, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP },
    { .x = 400, .y = 447, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP },
    { .x = 416, .y = 280, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_WEAPON, .spawnParam0 = 0x13, .spawnParam1 = ITEM_ID_BROADSWORD - ITEM_ID_FIRST_WEAPON },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sStudy11Entities[] = {
    { .x = 48, .y = 232, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_WEAPON, .spawnParam0 = 0x16, .spawnParam1 = ITEM_ID_WHIP_SWORD - ITEM_ID_FIRST_WEAPON },
    { .x = 80, .y = 375, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x5 },
    { .x = 112, .y = 198, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x5 },
    { .x = 175, .y = 415, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_CATOBLEPAS },
    { .x = 176, .y = 134, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x5, .spawnParam1 = 0x1 },
    { .x = 176, .y = 375, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x5 },
    { .x = 292, .y = 96, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_STUDENT_WITCH },
    { .x = 392, .y = 234, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x5 },
    { .x = 392, .y = 298, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x5 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sStudy13Entities[] = {
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sStudy14Entities[] = {
    { .x = 112, .y = 415, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BONE_PILLAR, .spawnParam0 = 0x3 },
    { .x = 144, .y = 375, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x5 },
    { .x = 184, .y = 440, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_CONSUMABLE, .spawnParam0 = 0x4e, .spawnParam1 = ITEM_ID_ANCIENT_BOOK_1 },
    { .x = 232, .y = 119, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x5 },
    { .x = 312, .y = 119, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x5 },
    { .x = 328, .y = 231, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x5 },
    { .x = 288, .y = 159, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SKULL_ARCHER },
    { .x = 388, .y = 159, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_STUDENT_WITCH },
    { .x = 393, .y = 447, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_STUDENT_WITCH },
    { .x = 424, .y = 119, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x5 },
    { .x = 456, .y = 407, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x5 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sStudy15Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x19 },
    { .x = 8, .y = 160, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BOSS_DOOR, .spawnParam0 = 0x1, .spawnParam1 = 0xf },
    { .x = 144, .y = 144, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GREAT_ARMOR, .spawnParam0 = 0xf },
    { .x = 504, .y = 160, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BOSS_DOOR, .spawnParam0 = 0x1, .spawnParam1 = 0xf },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sStudy16Entities[] = {
    { .x = 88, .y = 119, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x5, .spawnParam1 = 0x1 },
    { .x = 168, .y = 119, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x5, .spawnParam1 = 0x1 },
    { .x = 128, .y = 208, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_SPINNING_BLADE, .spawnParam0 = 0x20 },
    { .x = 8, .y = 416, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BOSS_DOOR, .spawnParam1 = 0xf },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sStudy17Entities[] = {
    { .x = 128, .y = 191, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_GOLD, .spawnParam0 = 0x91, .spawnParam1 = 3 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sStudy18Entities[] = {
    { .x = 40, .y = 135, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x1 },
    { .x = 80, .y = 135, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x1 },
    { .x = 120, .y = 135, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x1 },
    { .x = 160, .y = 135, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x1 },
    { .x = 232, .y = 144, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_SWING_DOOR, .flags = 0x1 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sStudy19Entities[] = {
    { .x = 144, .y = 152, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x2 },
    { .x = 176, .y = 184, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_DURGA },
    { .x = 256, .y = 128, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_TINY_DEVIL },
    { .x = 336, .y = 184, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_DURGA },
    { .x = 368, .y = 152, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x2 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sStudy20Entities[] = {
    { .x = 128, .y = 408, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x5 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sStudy21Entities[] = {
    { .x = 48, .y = 152, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_WEAPON, .spawnParam0 = 0x17, .spawnParam1 = ITEM_ID_BASTARD_SWORD - ITEM_ID_FIRST_WEAPON },
    { .x = 144, .y = 184, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_STUDENT_WITCH },
    { .x = 144, .y = 152, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x2 },
    { .x = 256, .y = 144, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GIANT_GHOST },
    { .x = 368, .y = 184, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_STUDENT_WITCH },
    { .x = 368, .y = 152, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x2 },
    ROOM_ENTITY_LIST_END,
};
