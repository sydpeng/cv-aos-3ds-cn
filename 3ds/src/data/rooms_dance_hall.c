/*
 * Dance Hall (AREA_DANCE_HALL): the rooms of sDanceHallRooms and their entity lists.
 * Room names: sDanceHallNN = room NN of the Dance Hall.
 *
 * Each room: BG layers, graphics and palette loads, transitions (looked up
 * by map cell, no terminator) and then the definition itself, in ROM order.
 * Generated from the ROM (0x08513f0c-0x08515a7c). Zero fields are left out.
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
extern struct RoomBgDimensions sRoomBgMap_0812F37C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812F48C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812F59C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812F62C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812F6BC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812F74C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812F7DC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812F86C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812F8FC;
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
extern struct RoomBgDimensions sRoomBgMap_0812FCBC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812FECC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081300DC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813016C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081301FC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813040C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813061C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813082C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08130A3C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08130C4C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08130E5C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08130F6C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813107C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813118C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813131C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081314AC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813163C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081316CC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813175C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081317EC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081318FC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08131A0C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08131B1C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08131BAC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08131C3C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08131CCC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08131F5C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081321EC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813247C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813260C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813279C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813292C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08132A3C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08132B4C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08132C5C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08132D6C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08132E7C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08132F8C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813309C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081331AC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081332BC;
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
extern struct RoomBgDimensions sRoomBgMap_0813367C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813370C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813379C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081338AC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081339BC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08133ACC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08133BDC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08133CEC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08133DFC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08133F0C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813401C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813412C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813423C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813434C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813445C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813466C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0813487C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08134A8C;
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
extern struct RoomDefinition sCorridor07;
extern struct RoomDefinition sDanceHall00;
extern struct RoomDefinition sDanceHall01;
extern struct RoomDefinition sDanceHall02;
extern struct RoomDefinition sDanceHall03;
extern struct RoomDefinition sDanceHall04;
extern struct RoomDefinition sDanceHall05;
extern struct RoomDefinition sDanceHall06;
extern struct RoomDefinition sDanceHall07;
extern struct RoomDefinition sDanceHall08;
extern struct RoomDefinition sDanceHall09;
extern struct RoomDefinition sDanceHall10;
extern struct RoomDefinition sDanceHall11;
extern struct RoomDefinition sDanceHall12;
extern struct RoomDefinition sDanceHall13;
extern struct RoomDefinition sDanceHall14;
extern struct RoomDefinition sDanceHall15;
extern struct RoomDefinition sDanceHall16;
extern struct RoomDefinition sDanceHall17;
extern struct RoomDefinition sDanceHall18;
extern struct RoomDefinition sDanceHall19;
extern struct RoomDefinition sDanceHall20;
extern struct RoomDefinition sDanceHall21;
extern struct RoomDefinition sDanceHall22;
extern struct RoomDefinition sDanceHall23;
extern struct RoomDefinition sDanceHall24;
extern struct RoomDefinition sDanceHall25;
extern struct RoomDefinition sDanceHall26;
extern struct RoomDefinition sDanceHall27;
extern struct RoomDefinition sDanceHall28;
extern struct RoomDefinition sQuarters03;
extern struct RoomEntityRecord sCorridor01Entities[];
extern struct RoomEntityRecord sCorridor14Entities[];
extern struct RoomEntityRecord sDanceHall00Entities[];
extern struct RoomEntityRecord sDanceHall01Entities[];
extern struct RoomEntityRecord sDanceHall02Entities[];
extern struct RoomEntityRecord sDanceHall03Entities[];
extern struct RoomEntityRecord sDanceHall04Entities[];
extern struct RoomEntityRecord sDanceHall05Entities[];
extern struct RoomEntityRecord sDanceHall06Entities[];
extern struct RoomEntityRecord sDanceHall07Entities[];
extern struct RoomEntityRecord sDanceHall08Entities[];
extern struct RoomEntityRecord sDanceHall09Entities[];
extern struct RoomEntityRecord sDanceHall10Entities[];
extern struct RoomEntityRecord sDanceHall11Entities[];
extern struct RoomEntityRecord sDanceHall12Entities[];
extern struct RoomEntityRecord sDanceHall13Entities[];
extern struct RoomEntityRecord sDanceHall14Entities[];
extern struct RoomEntityRecord sDanceHall15Entities[];
extern struct RoomEntityRecord sDanceHall16Entities[];
extern struct RoomEntityRecord sDanceHall18Entities[];
extern struct RoomEntityRecord sDanceHall19Entities[];
extern struct RoomEntityRecord sDanceHall20Entities[];
extern struct RoomEntityRecord sDanceHall23Entities[];
extern struct RoomEntityRecord sDanceHall24Entities[];
extern struct RoomEntityRecord sDanceHall25Entities[];
extern struct RoomEntityRecord sDanceHall26Entities[];
extern struct RoomEntityRecord sDanceHall27Entities[];
extern struct RoomEntityRecord sDanceHall28Entities[];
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
extern u32 sRoomGfx_081199B8[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_081199C0[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_081199C8[];
#endif
#ifndef AOS_PC
extern u32 sRoomPalette_08119C10[];
#endif
#ifndef AOS_PC
extern u32 sRoomPalette_08119F58[];
#endif
#ifndef AOS_PC
extern u32 sRoomPalette_0811B06C[];
#endif
#ifndef AOS_PC
extern u32 sWarpRoomPalette[];
#endif

/*
 * Room 0: map cell (3, 14), 1 x 2 screens. Enemies: Killer Doll, Skeleton
 * Knight, Nemesis.
 */
struct RoomBgLayerDefinition sDanceHall00Layers[] = {
    { .layer = 6, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0812F37C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0812F48C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0812F59C },  /* BG3 */
};

struct RoomResourceLoad sDanceHall00Gfx[] = {
    { sRoomGfx_08119980, 16, 0, 4 },
    { sRoomGfx_08119988, 20, 0, 4 },
    { sRoomGfx_081199B0, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sDanceHall00Palettes[] = {
    { sRoomPalette_0811B06C, 0, 0, 3 },
    { sRoomPalette_0811B06C, 3, 15, 1 },
    { sRoomPalette_0811B06C, 5, 31, 1 },
    { sRoomPalette_0811B06C, 6, 30, 1 },
    { NULL },
};

struct RoomTransitionPart sDanceHall00Exits[] = {
    { .destination = &sDanceHall02, .cellX = 1, .unk_8 = 0xffd0 },
    { .destination = &sDanceHall17, .cellX = 1, .cellY = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sDanceHall00 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sDanceHall00Layers,
    .graphicsLoads = sDanceHall00Gfx,
    .paletteLoads = sDanceHall00Palettes,
    .entityRecords = sDanceHall00Entities,
    .roomParts = sDanceHall00Exits,
    .unk_1C = 0x2,
    .mapX = 3,
    .mapY = 14,
};

/* Room 1: map cell (4, 13), 1 x 1 screen. Items: Samurai Armor. */
struct RoomBgLayerDefinition sDanceHall01Layers[] = {
    { .layer = 6, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812F62C },  /* BG1 */
    { .layer = 22, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812F6BC },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812F74C },  /* BG3 */
};

struct RoomResourceLoad sDanceHall01Gfx[] = {
    { sRoomGfx_08119980, 16, 0, 4 },
    { sRoomGfx_08119988, 20, 0, 4 },
    { sRoomGfx_08119990, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sDanceHall01Palettes[] = {
    { sRoomPalette_0811B06C, 0, 0, 10 },
    { NULL },
};

struct RoomTransitionPart sDanceHall01Exits[] = {
    { .destination = &sDanceHall05, .cellX = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sDanceHall01 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sDanceHall01Layers,
    .graphicsLoads = sDanceHall01Gfx,
    .paletteLoads = sDanceHall01Palettes,
    .entityRecords = sDanceHall01Entities,
    .roomParts = sDanceHall01Exits,
    .unk_1C = 0x1,
    .mapX = 4,
    .mapY = 13,
};

/* Room 2: map cell (4, 14), 1 x 1 screen. Enemies: Quezlcoatl. */
struct RoomBgLayerDefinition sDanceHall02Layers[] = {
    { .layer = 6, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812F7DC },  /* BG1 */
    { .layer = 22, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812F86C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812F8FC },  /* BG3 */
};

struct RoomResourceLoad sDanceHall02Gfx[] = {
    { sRoomGfx_08119980, 16, 0, 4 },
    { sRoomGfx_08119988, 20, 0, 4 },
    { sRoomGfx_08119990, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sDanceHall02Palettes[] = {
    { sRoomPalette_0811B06C, 0, 0, 10 },
    { sRoomPalette_0811B06C, 3, 15, 1 },
    { NULL },
};

struct RoomTransitionPart sDanceHall02Exits[] = {
    { .destination = &sDanceHall00, .cellX = -1 },
    { .destination = &sDanceHall24, .cellX = 1 },
};

struct RoomDefinition sDanceHall02 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sDanceHall02Layers,
    .graphicsLoads = sDanceHall02Gfx,
    .paletteLoads = sDanceHall02Palettes,
    .entityRecords = sDanceHall02Entities,
    .roomParts = sDanceHall02Exits,
    .unk_1C = 0x2,
    .mapX = 4,
    .mapY = 14,
};

/*
 * Room 3: map cell (5, 11), 1 x 1 screen. Enemies: Fleaman, Catoblepas.
 * Items: gold.
 */
struct RoomBgLayerDefinition sDanceHall03Layers[] = {
    { .layer = 6, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812F98C },  /* BG1 */
    { .layer = 22, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812FA1C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812FAAC },  /* BG3 */
};

struct RoomResourceLoad sDanceHall03Gfx[] = {
    { sRoomGfx_08119980, 16, 0, 4 },
    { sRoomGfx_08119988, 20, 0, 4 },
    { sRoomGfx_08119990, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sDanceHall03Palettes[] = {
    { sRoomPalette_0811B06C, 0, 0, 10 },
    { sRoomPalette_0811B06C, 3, 15, 1 },
    { sRoomPalette_0811B06C, 4, 30, 1 },
    { sRoomPalette_0811B06C, 8, 28, 1 },
    { NULL },
};

struct RoomTransitionPart sDanceHall03Exits[] = {
    { .destination = &sDanceHall07, .cellX = 1, .cameraY = 256 },
};

struct RoomDefinition sDanceHall03 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sDanceHall03Layers,
    .graphicsLoads = sDanceHall03Gfx,
    .paletteLoads = sDanceHall03Palettes,
    .entityRecords = sDanceHall03Entities,
    .roomParts = sDanceHall03Exits,
    .unk_1C = 0x1,
    .mapX = 5,
    .mapY = 11,
};

/*
 * Room 4: map cell (5, 12), 4 x 1 screens. Enemies: Waiter Skeleton, Zombie
 * Officer, Quezlcoatl.
 */
struct RoomBgLayerDefinition sDanceHall04Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 1024, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812FCBC },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 1024, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812FECC },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 1024, .pixelHeight = 256, .dimensions = &sRoomBgMap_081300DC },  /* BG3 */
};

struct RoomResourceLoad sDanceHall04Gfx[] = {
    { sRoomGfx_08119980, 16, 0, 4 },
    { sRoomGfx_08119988, 20, 0, 4 },
    { sRoomGfx_08119990, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sDanceHall04Palettes[] = {
    { sRoomPalette_0811B06C, 0, 0, 10 },
    { sRoomPalette_0811B06C, 4, 12, 1 },
    { NULL },
};

struct RoomTransitionPart sDanceHall04Exits[] = {
    { .destination = &sDanceHall05, .cellY = 1, .entryXOffset = 65520, .unk_8 = 0xffd0 },
    { .destination = &sDanceHall07, .cellX = 2, .cellY = -1, .unk_8 = 0x30, .cameraX = 256, .cameraY = 256 },
};

struct RoomDefinition sDanceHall04 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sDanceHall04Layers,
    .graphicsLoads = sDanceHall04Gfx,
    .paletteLoads = sDanceHall04Palettes,
    .entityRecords = sDanceHall04Entities,
    .roomParts = sDanceHall04Exits,
    .unk_1C = 0x2,
    .mapX = 5,
    .mapY = 12,
};

/* Room 5: map cell (5, 13), 1 x 1 screen. Enemies: Minotaur. */
struct RoomBgLayerDefinition sDanceHall05Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813016C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813016C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_081301FC },  /* BG3 */
};

struct RoomResourceLoad sDanceHall05Gfx[] = {
    { sRoomGfx_08119980, 16, 0, 4 },
    { sRoomGfx_08119988, 20, 0, 4 },
    { sRoomGfx_08119990, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sDanceHall05Palettes[] = {
    { sRoomPalette_0811B06C, 0, 0, 10 },
    { NULL },
};

struct RoomTransitionPart sDanceHall05Exits[] = {
    { .destination = &sDanceHall04, .cellY = -1, .cameraX = 16 },
    { .destination = &sDanceHall01, .cellX = -1, .unk_8 = 0xffd0 },
    { .destination = &sDanceHall18, .cellX = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sDanceHall05 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sDanceHall05Layers,
    .graphicsLoads = sDanceHall05Gfx,
    .paletteLoads = sDanceHall05Palettes,
    .entityRecords = sDanceHall05Entities,
    .roomParts = sDanceHall05Exits,
    .unk_1C = 0x3,
    .mapX = 5,
    .mapY = 13,
};

/*
 * Room 6: map cell (6, 14), 2 x 2 screens. Enemies: Ghost Dancer. Items:
 * Cutall.
 */
struct RoomBgLayerDefinition sDanceHall06Layers[] = {
    { .layer = 6, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 512, .dimensions = &sRoomBgMap_0813040C },  /* BG1 */
    { .layer = 22, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 512, .dimensions = &sRoomBgMap_0813061C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 512, .dimensions = &sRoomBgMap_0813082C },  /* BG3 */
};

struct RoomResourceLoad sDanceHall06Gfx[] = {
    { sRoomGfx_081199B8, 16, 0, 4 },
    { sRoomGfx_081199C0, 20, 0, 4 },
    { sRoomGfx_081199C8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sDanceHall06Palettes[] = {
    { sRoomPalette_0811B06C, 0, 32, 9 },
    { NULL },
};

struct RoomTransitionPart sDanceHall06Exits[] = {
    { .destination = &sDanceHall24, .cellX = -1 },
    { .destination = &sDanceHall25, .cellX = 2 },
    { .destination = &sDanceHall24, .cellX = -1, .cellY = 1, .cameraY = 256 },
    { .destination = &sDanceHall08, .cellY = 2, .entryXOffset = 65520 },
    { .destination = &sDanceHall25, .cellX = 2, .cellY = 1, .cameraY = 256 },
};

struct RoomDefinition sDanceHall06 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sDanceHall06Layers,
    .graphicsLoads = sDanceHall06Gfx,
    .paletteLoads = sDanceHall06Palettes,
    .entityRecords = sDanceHall06Entities,
    .roomParts = sDanceHall06Exits,
    .unk_1C = 0x5,
    .mapX = 6,
    .mapY = 14,
};

/*
 * Room 7: map cell (6, 10), 2 x 2 screens. Enemies: Waiter Skeleton, Killer
 * Doll, Catoblepas, Bone Pillar. Items: Mana Prism.
 */
struct RoomBgLayerDefinition sDanceHall07Layers[] = {
    { .layer = 6, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 512, .dimensions = &sRoomBgMap_08130A3C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 512, .dimensions = &sRoomBgMap_08130C4C },  /* BG2 */
    { .layer = 31, .scrollMode = 11, .control = 0x1f48, .pixelWidth = 288, .pixelHeight = 512, .dimensions = &sRoomBgMap_08130E5C },  /* BG3 */
};

struct RoomResourceLoad sDanceHall07Gfx[] = {
    { sRoomGfx_08119980, 16, 0, 4 },
    { sRoomGfx_08119988, 20, 0, 4 },
    { sRoomGfx_081199B0, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sDanceHall07Palettes[] = {
    { sRoomPalette_0811B06C, 0, 0, 3 },
    { sRoomPalette_0811B06C, 3, 15, 1 },
    { sRoomPalette_0811B06C, 5, 31, 1 },
    { sRoomPalette_0811B06C, 6, 30, 1 },
    { sRoomPalette_0811B06C, 7, 7, 1 },
    { NULL },
};

struct RoomTransitionPart sDanceHall07Exits[] = {
    { .destination = &sDanceHall03, .cellX = -1, .cellY = 1, .unk_8 = 0xffd0 },
    { .destination = &sDanceHall12, .cellX = 2, .cellY = 1, .unk_8 = 0xffd0 },
    { .destination = &sDanceHall04, .cellX = 1, .cellY = 2, .unk_8 = 0xffd0, .cameraX = 512 },
};

struct RoomDefinition sDanceHall07 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sDanceHall07Layers,
    .graphicsLoads = sDanceHall07Gfx,
    .paletteLoads = sDanceHall07Palettes,
    .entityRecords = sDanceHall07Entities,
    .roomParts = sDanceHall07Exits,
    .unk_1C = 0x3,
    .mapX = 6,
    .mapY = 10,
};

/*
 * Room 8: map cell (6, 16), 1 x 2 screens. Enemies: Killer Doll, Evil
 * Butcher. Items: High Potion.
 */
struct RoomBgLayerDefinition sDanceHall08Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_08130F6C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0813107C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0813118C },  /* BG3 */
};

struct RoomResourceLoad sDanceHall08Gfx[] = {
    { sRoomGfx_08119998, 16, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sDanceHall08Palettes[] = {
    { sRoomPalette_0811B06C, 0, 16, 5 },
    { NULL },
};

struct RoomTransitionPart sDanceHall08Exits[] = {
    { .destination = &sDanceHall06, .cellY = -1, .unk_8 = 0x30, .cameraX = 16, .cameraY = 256 },
    { .destination = &sDanceHall11, .cellX = 1, .unk_8 = 0xffd0 },
    { .destination = &sDanceHall09, .cellY = 2, .unk_8 = 0xffd0, .cameraX = 16 },
};

struct RoomDefinition sDanceHall08 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sDanceHall08Layers,
    .graphicsLoads = sDanceHall08Gfx,
    .paletteLoads = sDanceHall08Palettes,
    .entityRecords = sDanceHall08Entities,
    .roomParts = sDanceHall08Exits,
    .unk_1C = 0x3,
    .mapX = 6,
    .mapY = 16,
};

/*
 * Room 9: map cell (6, 18), 3 x 1 screens. Enemies: Evil Butcher, Fleaman,
 * Wooden Golem.
 */
struct RoomBgLayerDefinition sDanceHall09Layers[] = {
    { .layer = 27, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 768, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813131C },  /* BG1 */
    { .layer = 22, .scrollMode = 16, .control = 0x1e48, .pixelWidth = 768, .pixelHeight = 256, .dimensions = &sRoomBgMap_081314AC },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 768, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813163C },  /* BG3 */
};

struct RoomResourceLoad sDanceHall09Gfx[] = {
    { sRoomGfx_08119998, 16, 0, 4 },
    { sRoomGfx_081199A0, 20, 0, 4 },
    { sRoomGfx_081199A8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sDanceHall09Palettes[] = {
    { sRoomPalette_0811B06C, 0, 16, 9 },
    { NULL },
};

struct RoomTransitionPart sDanceHall09Exits[] = {
    { .destination = &sDanceHall08, .cellY = -1, .entryXOffset = 65520, .unk_8 = 0x30, .cameraY = 256 },
    { .destination = &sDanceHall15, .cellX = 3 },
};

struct RoomDefinition sDanceHall09 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sDanceHall09Layers,
    .graphicsLoads = sDanceHall09Gfx,
    .paletteLoads = sDanceHall09Palettes,
    .entityRecords = sDanceHall09Entities,
    .roomParts = sDanceHall09Exits,
    .unk_1C = 0x2,
    .blendControl = 0x1a44,
    .mapX = 6,
    .mapY = 18,
};

/*
 * Room 10: map cell (6, 19), 1 x 1 screen. Enemies: Tsuchinoko. Items:
 * Ability soul 2.
 */
struct RoomBgLayerDefinition sDanceHall10Layers[] = {
    { .layer = 27, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_081316CC },  /* BG1 */
    { .layer = 22, .scrollMode = 16, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813175C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_081317EC },  /* BG3 */
};

struct RoomResourceLoad sDanceHall10Gfx[] = {
    { sRoomGfx_08119998, 16, 0, 4 },
    { sRoomGfx_081199A0, 20, 0, 4 },
    { sRoomGfx_081199A8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sDanceHall10Palettes[] = {
    { sRoomPalette_0811B06C, 0, 16, 9 },
    { NULL },
};

struct RoomTransitionPart sDanceHall10Exits[] = {
    { .destination = &sDanceHall19, .cellX = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sDanceHall10 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sDanceHall10Layers,
    .graphicsLoads = sDanceHall10Gfx,
    .paletteLoads = sDanceHall10Palettes,
    .entityRecords = sDanceHall10Entities,
    .roomParts = sDanceHall10Exits,
    .unk_1C = 0x1,
    .blendControl = 0x1a44,
    .mapX = 6,
    .mapY = 19,
};

/*
 * Room 11: map cell (7, 16), 2 x 1 screens. Enemies: Zombie Officer,
 * Creaking Skull.
 */
struct RoomBgLayerDefinition sDanceHall11Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_081318FC },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_08131A0C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_08131B1C },  /* BG3 */
};

struct RoomResourceLoad sDanceHall11Gfx[] = {
    { sRoomGfx_08119998, 16, 0, 4 },
    { sRoomGfx_081199A0, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sDanceHall11Palettes[] = {
    { sRoomPalette_0811B06C, 0, 16, 6 },
    { NULL },
};

struct RoomTransitionPart sDanceHall11Exits[] = {
    { .destination = &sDanceHall08, .cellX = -1 },
    { .destination = &sDanceHall26, .cellX = 2, .unk_8 = 0xffd0 },
};

struct RoomDefinition sDanceHall11 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sDanceHall11Layers,
    .graphicsLoads = sDanceHall11Gfx,
    .paletteLoads = sDanceHall11Palettes,
    .entityRecords = sDanceHall11Entities,
    .roomParts = sDanceHall11Exits,
    .unk_1C = 0x2,
    .mapX = 7,
    .mapY = 16,
};

/*
 * Room 12: map cell (8, 11), 1 x 1 screen. Enemies: Zombie Officer, Waiter
 * Skeleton, Killer Doll. Items: gold.
 */
struct RoomBgLayerDefinition sDanceHall12Layers[] = {
    { .layer = 6, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08131BAC },  /* BG1 */
    { .layer = 22, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08131C3C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08131CCC },  /* BG3 */
};

struct RoomResourceLoad sDanceHall12Gfx[] = {
    { sRoomGfx_08119980, 16, 0, 4 },
    { sRoomGfx_08119988, 20, 0, 4 },
    { sRoomGfx_08119990, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sDanceHall12Palettes[] = {
    { sRoomPalette_0811B06C, 0, 0, 10 },
    { sRoomPalette_0811B06C, 3, 15, 1 },
    { sRoomPalette_0811B06C, 4, 30, 1 },
    { sRoomPalette_0811B06C, 8, 28, 1 },
    { NULL },
};

struct RoomTransitionPart sDanceHall12Exits[] = {
    { .destination = &sDanceHall07, .cellX = -1, .cameraX = 272, .cameraY = 256 },
};

struct RoomDefinition sDanceHall12 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sDanceHall12Layers,
    .graphicsLoads = sDanceHall12Gfx,
    .paletteLoads = sDanceHall12Palettes,
    .entityRecords = sDanceHall12Entities,
    .roomParts = sDanceHall12Exits,
    .unk_1C = 0x1,
    .mapX = 8,
    .mapY = 11,
};

/* Room 13: map cell (9, 14), 5 x 1 screens. Enemies: Minotaur. */
struct RoomBgLayerDefinition sDanceHall13Layers[] = {
    { .layer = 6, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 1280, .pixelHeight = 256, .dimensions = &sRoomBgMap_08131F5C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 1280, .pixelHeight = 256, .dimensions = &sRoomBgMap_081321EC },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 1280, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813247C },  /* BG3 */
};

struct RoomResourceLoad sDanceHall13Gfx[] = {
    { sRoomGfx_08119980, 16, 0, 4 },
    { sRoomGfx_08119988, 20, 0, 4 },
    { sRoomGfx_08119990, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sDanceHall13Palettes[] = {
    { sRoomPalette_0811B06C, 0, 0, 4 },
    { sRoomPalette_0811B06C, 7, 7, 3 },
    { NULL },
};

struct RoomTransitionPart sDanceHall13Exits[] = {
    { .destination = &sDanceHall25, .cellX = -1 },
    { .destination = &sDanceHall16, .cellX = 4, .cellY = -1, .cameraX = 256 },
    { .destination = &sDanceHall23, .cellX = 5, .unk_8 = 0xffd0 },
};

struct RoomDefinition sDanceHall13 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sDanceHall13Layers,
    .graphicsLoads = sDanceHall13Gfx,
    .paletteLoads = sDanceHall13Palettes,
    .entityRecords = sDanceHall13Entities,
    .roomParts = sDanceHall13Exits,
    .unk_1C = 0x3,
    .mapX = 9,
    .mapY = 14,
};

/* Room 14: map cell (9, 15), 3 x 1 screens. */
struct RoomBgLayerDefinition sDanceHall14Layers[] = {
    { .layer = 6, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 768, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813260C },  /* BG1 */
    { .layer = 22, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 768, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813279C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 768, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813292C },  /* BG3 */
};

struct RoomResourceLoad sDanceHall14Gfx[] = {
    { sRoomGfx_08119980, 16, 0, 4 },
    { sRoomGfx_08119988, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sDanceHall14Palettes[] = {
    { sRoomPalette_0811B06C, 0, 0, 7 },
    { NULL },
};

struct RoomTransitionPart sDanceHall14Exits[] = {
    { .destination = &sDanceHall25, .cellX = -1, .cameraY = 256 },
    { .destination = &sCorridor07, .cellX = 3, .unk_8 = 0xffd0 },
};

struct RoomDefinition sDanceHall14 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sDanceHall14Layers,
    .graphicsLoads = sDanceHall14Gfx,
    .paletteLoads = sDanceHall14Palettes,
    .entityRecords = sDanceHall14Entities,
    .roomParts = sDanceHall14Exits,
    .unk_1C = 0x2,
    .mapX = 9,
    .mapY = 15,
};

/*
 * Room 15: map cell (9, 18), 1 x 2 screens. Enemies: Fleaman, Evil Butcher,
 * Killer Doll.
 */
struct RoomBgLayerDefinition sDanceHall15Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_08132A3C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_08132B4C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_08132C5C },  /* BG3 */
};

struct RoomResourceLoad sDanceHall15Gfx[] = {
    { sRoomGfx_08119998, 16, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sDanceHall15Palettes[] = {
    { sRoomPalette_0811B06C, 0, 16, 5 },
    { NULL },
};

struct RoomTransitionPart sDanceHall15Exits[] = {
    { .destination = &sDanceHall09, .cellX = -1, .unk_8 = 0xffd0, .cameraX = 528 },
    { .destination = &sDanceHall19, .cellX = -1, .cellY = 1, .unk_8 = 0xffd0, .cameraX = 272 },
    { .destination = &sDanceHall22, .cellX = 1, .cellY = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sDanceHall15 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sDanceHall15Layers,
    .graphicsLoads = sDanceHall15Gfx,
    .paletteLoads = sDanceHall15Palettes,
    .entityRecords = sDanceHall15Entities,
    .roomParts = sDanceHall15Exits,
    .unk_1C = 0x3,
    .mapX = 9,
    .mapY = 18,
};

/*
 * Room 16: map cell (12, 13), 2 x 1 screens. Enemies: White Dragon, Mimic,
 * Catoblepas. Items: Sherman Ring.
 */
struct RoomBgLayerDefinition sDanceHall16Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_08132D6C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_08132E7C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_08132F8C },  /* BG3 */
};

struct RoomResourceLoad sDanceHall16Gfx[] = {
    { sRoomGfx_08119980, 16, 0, 4 },
    { sRoomGfx_08119988, 20, 0, 4 },
    { sRoomGfx_08119990, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sDanceHall16Palettes[] = {
    { sRoomPalette_0811B06C, 0, 0, 4 },
    { sRoomPalette_0811B06C, 7, 7, 3 },
    { NULL },
};

struct RoomTransitionPart sDanceHall16Exits[] = {
    { .destination = &sDanceHall13, .cellX = 1, .cellY = 1, .unk_8 = 0xffd0, .cameraX = 1024 },
};

struct RoomDefinition sDanceHall16 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sDanceHall16Layers,
    .graphicsLoads = sDanceHall16Gfx,
    .paletteLoads = sDanceHall16Palettes,
    .entityRecords = sDanceHall16Entities,
    .roomParts = sDanceHall16Exits,
    .unk_1C = 0x1,
    .mapX = 12,
    .mapY = 13,
};

/* Room 17: map cell (4, 15), 1 x 1 screen. Warp room. */
struct RoomBgLayerDefinition sDanceHall17Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D32C },  /* BG1 */
    { .layer = 27, .scrollMode = 36, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D3BC },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D44C },  /* BG3 */
};

struct RoomResourceLoad sDanceHall17Gfx[] = {
    { sRoomGfx_08119878, 16, 0, 4 },
    { sRoomGfx_08119880, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sDanceHall17Palettes[] = {
    { sWarpRoomPalette, 0, 0, 10 },
    { NULL },
};

struct RoomTransitionPart sDanceHall17Exits[] = {
    { .destination = &sDanceHall00, .cellX = -1, .cameraY = 256 },
};

struct RoomDefinition sDanceHall17 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sDanceHall17Layers,
    .graphicsLoads = sDanceHall17Gfx,
    .paletteLoads = sDanceHall17Palettes,
    .entityRecords = sCorridor01Entities,
    .roomParts = sDanceHall17Exits,
    .unk_1C = 0x1,
    .blendControl = 0x1a44,
    .mapX = 4,
    .mapY = 15,
};

/*
 * Room 18: map cell (6, 13), 2 x 1 screens. Enemies: Quezlcoatl, Zombie
 * Officer, Minotaur.
 */
struct RoomBgLayerDefinition sDanceHall18Layers[] = {
    { .layer = 6, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813309C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_081331AC },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_081332BC },  /* BG3 */
};

struct RoomResourceLoad sDanceHall18Gfx[] = {
    { sRoomGfx_08119980, 16, 0, 4 },
    { sRoomGfx_08119988, 20, 0, 4 },
    { sRoomGfx_08119990, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sDanceHall18Palettes[] = {
    { sRoomPalette_0811B06C, 0, 0, 4 },
    { sRoomPalette_0811B06C, 5, 27, 1 },
    { sRoomPalette_0811B06C, 7, 7, 1 },
    { NULL },
};

struct RoomTransitionPart sDanceHall18Exits[] = {
    { .destination = &sDanceHall05, .cellX = -1, .unk_8 = 0xffd0 },
    { .destination = &sDanceHall20, .cellX = 2, .unk_8 = 0xffd0 },
};

struct RoomDefinition sDanceHall18 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sDanceHall18Layers,
    .graphicsLoads = sDanceHall18Gfx,
    .paletteLoads = sDanceHall18Palettes,
    .entityRecords = sDanceHall18Entities,
    .roomParts = sDanceHall18Exits,
    .unk_1C = 0x2,
    .mapX = 6,
    .mapY = 13,
};

/* Room 19: map cell (7, 19), 2 x 1 screens. Enemies: Big Golem. */
struct RoomBgLayerDefinition sDanceHall19Layers[] = {
    { .layer = 27, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_081333CC },  /* BG1 */
    { .layer = 22, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_081334DC },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_081335EC },  /* BG3 */
};

struct RoomResourceLoad sDanceHall19Gfx[] = {
    { sRoomGfx_08119998, 16, 0, 4 },
    { sRoomGfx_081199A0, 20, 0, 4 },
    { sRoomGfx_081199A8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sDanceHall19Palettes[] = {
    { sRoomPalette_0811B06C, 0, 16, 10 },
    { NULL },
};

struct RoomTransitionPart sDanceHall19Exits[] = {
    { .destination = &sDanceHall10, .cellX = -1, .unk_8 = 0xffd0 },
    { .destination = &sDanceHall15, .cellX = 2, .cameraY = 256 },
};

struct RoomDefinition sDanceHall19 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sDanceHall19Layers,
    .graphicsLoads = sDanceHall19Gfx,
    .paletteLoads = sDanceHall19Palettes,
    .entityRecords = sDanceHall19Entities,
    .roomParts = sDanceHall19Exits,
    .unk_1C = 0x2,
    .blendControl = 0x1a44,
    .mapX = 7,
    .mapY = 19,
};

/* Room 20: map cell (8, 13), 1 x 1 screen. */
struct RoomBgLayerDefinition sDanceHall20Layers[] = {
    { .layer = 6, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813367C },  /* BG1 */
    { .layer = 22, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813370C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813379C },  /* BG3 */
};

struct RoomResourceLoad sDanceHall20Gfx[] = {
    { sRoomGfx_08119980, 16, 0, 4 },
    { sRoomGfx_08119988, 20, 0, 4 },
    { sRoomGfx_08119990, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sDanceHall20Palettes[] = {
    { sRoomPalette_0811B06C, 0, 0, 10 },
    { sRoomPalette_0811B06C, 5, 13, 2 },
    { NULL },
};

struct RoomTransitionPart sDanceHall20Exits[] = {
    { .destination = &sDanceHall18, .cellX = -1, .unk_8 = 0xffd0, .cameraX = 272 },
    { .destination = &sDanceHall21, .cellX = 1, .unk_8 = 0xffd0 },
    { .destination = &sDanceHall25, .cellY = 1 },
};

struct RoomDefinition sDanceHall20 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sDanceHall20Layers,
    .graphicsLoads = sDanceHall20Gfx,
    .paletteLoads = sDanceHall20Palettes,
    .entityRecords = sDanceHall20Entities,
    .roomParts = sDanceHall20Exits,
    .unk_1C = 0x3,
    .mapX = 8,
    .mapY = 13,
};

/* Room 21: map cell (9, 13), 1 x 1 screen. Save room. */
struct RoomBgLayerDefinition sDanceHall21Layers[] = {
    { .layer = 22, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D17C },  /* BG1 */
    { .layer = 27, .scrollMode = 35, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D20C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D29C },  /* BG3 */
};

struct RoomResourceLoad sDanceHall21Gfx[] = {
    { sRoomGfx_08119870, 16, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sDanceHall21Palettes[] = {
    { sRoomPalette_08119C10, 0, 0, 6 },
    { NULL },
};

struct RoomTransitionPart sDanceHall21Exits[] = {
    { .destination = &sDanceHall20, .cellX = -1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sDanceHall21 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sDanceHall21Layers,
    .graphicsLoads = sDanceHall21Gfx,
    .paletteLoads = sDanceHall21Palettes,
    .entityRecords = sCorridor14Entities,
    .roomParts = sDanceHall21Exits,
    .unk_1C = 0x1,
    .mapX = 9,
    .mapY = 13,
};

/* Room 22: map cell (10, 19), 1 x 1 screen. Save room. */
struct RoomBgLayerDefinition sDanceHall22Layers[] = {
    { .layer = 22, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D17C },  /* BG1 */
    { .layer = 27, .scrollMode = 35, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D20C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D29C },  /* BG3 */
};

struct RoomResourceLoad sDanceHall22Gfx[] = {
    { sRoomGfx_08119870, 16, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sDanceHall22Palettes[] = {
    { sRoomPalette_08119C10, 0, 0, 6 },
    { NULL },
};

struct RoomTransitionPart sDanceHall22Exits[] = {
    { .destination = &sDanceHall15, .cellX = -1, .cameraY = 256 },
};

struct RoomDefinition sDanceHall22 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sDanceHall22Layers,
    .graphicsLoads = sDanceHall22Gfx,
    .paletteLoads = sDanceHall22Palettes,
    .entityRecords = sCorridor14Entities,
    .roomParts = sDanceHall22Exits,
    .unk_1C = 0x1,
    .mapX = 10,
    .mapY = 19,
};

/* Room 23: map cell (14, 14), 1 x 1 screen. Transition room. */
struct RoomBgLayerDefinition sDanceHall23Layers[] = {
    { .layer = 6, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D4DC },  /* BG1 */
    { .layer = 22, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D56C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815D5FC },  /* BG3 */
};

struct RoomResourceLoad sDanceHall23Gfx[] = {
    { sRoomGfx_08119888, 16, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sDanceHall23Palettes[] = {
    { sRoomPalette_08119F58, 0, 0, 4 },
    { NULL },
};

struct RoomTransitionPart sDanceHall23Exits[] = {
    { .destination = &sDanceHall13, .cellX = -1, .unk_8 = 0xffd0, .cameraX = 1040 },
    { .destination = &sQuarters03, .cellX = 1, .cameraY = 256 },
};

struct RoomDefinition sDanceHall23 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sDanceHall23Layers,
    .graphicsLoads = sDanceHall23Gfx,
    .paletteLoads = sDanceHall23Palettes,
    .entityRecords = sDanceHall23Entities,
    .roomParts = sDanceHall23Exits,
    .unk_1C = 0x2,
    .mapX = 14,
    .mapY = 14,
};

/* Room 24: map cell (5, 14), 1 x 2 screens. Enemies: Durga, Zombie Officer. */
struct RoomBgLayerDefinition sDanceHall24Layers[] = {
    { .layer = 6, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_081338AC },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_081339BC },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_08133ACC },  /* BG3 */
};

struct RoomResourceLoad sDanceHall24Gfx[] = {
    { sRoomGfx_08119980, 16, 0, 4 },
    { sRoomGfx_08119988, 20, 0, 4 },
    { sRoomGfx_081199B0, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sDanceHall24Palettes[] = {
    { sRoomPalette_0811B06C, 0, 0, 3 },
    { sRoomPalette_0811B06C, 3, 15, 1 },
    { sRoomPalette_0811B06C, 6, 29, 1 },
    { NULL },
};

struct RoomTransitionPart sDanceHall24Exits[] = {
    { .destination = &sDanceHall02, .cellX = -1, .unk_8 = 0xffd0 },
    { .destination = &sDanceHall06, .cellX = 1 },
    { .destination = &sDanceHall06, .cellX = 1, .cellY = 1, .cameraY = 256 },
};

struct RoomDefinition sDanceHall24 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sDanceHall24Layers,
    .graphicsLoads = sDanceHall24Gfx,
    .paletteLoads = sDanceHall24Palettes,
    .entityRecords = sDanceHall24Entities,
    .roomParts = sDanceHall24Exits,
    .unk_1C = 0x3,
    .mapX = 5,
    .mapY = 14,
};

/* Room 25: map cell (8, 14), 1 x 2 screens. Enemies: Durga, Zombie Officer. */
struct RoomBgLayerDefinition sDanceHall25Layers[] = {
    { .layer = 6, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_08133BDC },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_08133CEC },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_08133DFC },  /* BG3 */
};

struct RoomResourceLoad sDanceHall25Gfx[] = {
    { sRoomGfx_08119980, 16, 0, 4 },
    { sRoomGfx_08119988, 20, 0, 4 },
    { sRoomGfx_081199B0, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sDanceHall25Palettes[] = {
    { sRoomPalette_0811B06C, 0, 0, 4 },
    { sRoomPalette_0811B06C, 7, 7, 1 },
    { NULL },
};

struct RoomTransitionPart sDanceHall25Exits[] = {
    { .destination = &sDanceHall20, .cellY = -1 },
    { .destination = &sDanceHall06, .cellX = -1, .cameraX = 272 },
    { .destination = &sDanceHall13, .cellX = 1, .unk_8 = 0xffd0 },
    { .destination = &sDanceHall06, .cellX = -1, .cellY = 1, .cameraX = 272, .cameraY = 256 },
    { .destination = &sDanceHall14, .cellX = 1, .cellY = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sDanceHall25 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sDanceHall25Layers,
    .graphicsLoads = sDanceHall25Gfx,
    .paletteLoads = sDanceHall25Palettes,
    .entityRecords = sDanceHall25Entities,
    .roomParts = sDanceHall25Exits,
    .unk_1C = 0x5,
    .mapX = 8,
    .mapY = 14,
};

/*
 * Room 26: map cell (9, 16), 2 x 1 screens. Enemies: Zombie Officer, Wooden
 * Golem.
 */
struct RoomBgLayerDefinition sDanceHall26Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_08133F0C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813401C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813412C },  /* BG3 */
};

struct RoomResourceLoad sDanceHall26Gfx[] = {
    { sRoomGfx_08119998, 16, 0, 4 },
    { sRoomGfx_081199A0, 20, 0, 4 },
    { sRoomGfx_081199A8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sDanceHall26Palettes[] = {
    { sRoomPalette_0811B06C, 0, 16, 6 },
    { sRoomPalette_0811B06C, 8, 24, 1 },
    { NULL },
};

struct RoomTransitionPart sDanceHall26Exits[] = {
    { .destination = &sDanceHall11, .cellX = -1, .unk_8 = 0xffd0, .cameraX = 272 },
    { .destination = &sDanceHall27, .cellX = 2 },
};

struct RoomDefinition sDanceHall26 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sDanceHall26Layers,
    .graphicsLoads = sDanceHall26Gfx,
    .paletteLoads = sDanceHall26Palettes,
    .entityRecords = sDanceHall26Entities,
    .roomParts = sDanceHall26Exits,
    .unk_1C = 0x2,
    .mapX = 9,
    .mapY = 16,
};

/*
 * Room 27: map cell (11, 16), 1 x 2 screens. Enemies: Winged Skeleton,
 * Killer Doll.
 */
struct RoomBgLayerDefinition sDanceHall27Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0813423C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0813434C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 512, .dimensions = &sRoomBgMap_0813445C },  /* BG3 */
};

struct RoomResourceLoad sDanceHall27Gfx[] = {
    { sRoomGfx_08119998, 16, 0, 4 },
    { sRoomGfx_081199A0, 20, 0, 4 },
    { sRoomGfx_081199A8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sDanceHall27Palettes[] = {
    { sRoomPalette_0811B06C, 0, 16, 6 },
    { sRoomPalette_0811B06C, 8, 24, 1 },
    { NULL },
};

struct RoomTransitionPart sDanceHall27Exits[] = {
    { .destination = &sDanceHall26, .cellX = -1, .unk_8 = 0xffd0, .cameraX = 272 },
    { .destination = &sDanceHall28, .cellX = -1, .cellY = 1, .unk_8 = 0xffd0, .cameraX = 784 },
};

struct RoomDefinition sDanceHall27 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sDanceHall27Layers,
    .graphicsLoads = sDanceHall27Gfx,
    .paletteLoads = sDanceHall27Palettes,
    .entityRecords = sDanceHall27Entities,
    .roomParts = sDanceHall27Exits,
    .unk_1C = 0x2,
    .mapX = 11,
    .mapY = 16,
};

/*
 * Room 28: map cell (7, 17), 4 x 1 screens. Enemies: Minotaur, Killer Doll,
 * Zombie Officer.
 */
struct RoomBgLayerDefinition sDanceHall28Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 1024, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813466C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 1024, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813487C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 1024, .pixelHeight = 256, .dimensions = &sRoomBgMap_08134A8C },  /* BG3 */
};

struct RoomResourceLoad sDanceHall28Gfx[] = {
    { sRoomGfx_08119998, 16, 0, 4 },
    { sRoomGfx_081199A0, 20, 0, 4 },
    { sRoomGfx_081199A8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sDanceHall28Palettes[] = {
    { sRoomPalette_0811B06C, 0, 16, 6 },
    { sRoomPalette_0811B06C, 8, 24, 1 },
    { NULL },
};

struct RoomTransitionPart sDanceHall28Exits[] = {
    { .destination = &sDanceHall27, .cellX = 4, .cameraY = 256 },
};

struct RoomDefinition sDanceHall28 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sDanceHall28Layers,
    .graphicsLoads = sDanceHall28Gfx,
    .paletteLoads = sDanceHall28Palettes,
    .entityRecords = sDanceHall28Entities,
    .roomParts = sDanceHall28Exits,
    .unk_1C = 0x1,
    .mapX = 7,
    .mapY = 17,
};

struct RoomEntityRecord sDanceHall00Entities[] = {
    { .x = 176, .y = 96, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 80, .y = 111, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_KILLER_DOLL },
    { .x = 176, .y = 136, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 72, .y = 168, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xe },
    { .x = 40, .y = 231, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SKELETON_KNIGHT },
    { .x = 200, .y = 335, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_NEMESIS },
    { .x = 176, .y = 392, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 120, .y = 447, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_SKELETON_KNIGHT },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sDanceHall01Entities[] = {
    { .x = 120, .y = 184, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_ARMOR, .spawnParam0 = 0x39, .spawnParam1 = ITEM_ID_SAMURAI_ARMOR - ITEM_ID_FIRST_ARMOR },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sDanceHall02Entities[] = {
    { .x = 48, .y = 159, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_QUEZLCOATL, .spawnParam0 = 0xa },
    { .x = 120, .y = 111, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x7 },
    { .x = 192, .y = 159, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_QUEZLCOATL, .spawnParam0 = 0xa },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sDanceHall03Entities[] = {
    { .x = 48, .y = 184, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_GOLD, .spawnParam0 = 0x92, .spawnParam1 = 3 },
    { .x = 88, .y = 191, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_FLEAMAN },
    { .x = 92, .y = 191, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_FLEAMAN },
    { .x = 96, .y = 191, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_CATOBLEPAS },
    { .x = 100, .y = 191, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_FLEAMAN },
    { .x = 104, .y = 191, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_FLEAMAN },
    { .x = 120, .y = 144, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xe },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sDanceHall04Entities[] = {
    { .x = 56, .y = 111, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x7 },
    { .x = 272, .y = 111, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x7 },
    { .x = 360, .y = 191, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_WAITER_SKELETON },
    { .x = 464, .y = 191, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ZOMBIE_OFFICER },
    { .x = 536, .y = 111, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x7 },
    { .x = 744, .y = 111, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x7 },
    { .x = 816, .y = 191, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ZOMBIE_OFFICER },
    { .x = 944, .y = 111, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x7, .spawnParam1 = 0x1 },
    { .x = 968, .y = 191, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_QUEZLCOATL },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sDanceHall05Entities[] = {
    { .x = 16, .y = 136, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_BLOCK, .flags = 0x1, .spawnParam0 = 0x9, .spawnParam1 = 0x23 },
    { .x = 96, .y = 191, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MINOTAUR, .flags = 0x1 },
    { .x = 152, .y = 191, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam1 = 0x1 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sDanceHall06Entities[] = {
    { .x = 40, .y = 344, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_WEAPON, .spawnParam0 = 0x15, .spawnParam1 = ITEM_ID_CUTALL - ITEM_ID_FIRST_WEAPON },
    { .x = 56, .y = 447, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP },
    { .x = 144, .y = 295, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam1 = 0x1 },
    { .x = 160, .y = 175, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP },
    { .x = 176, .y = 288, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GHOST_DANCER, .flags = 0x1 },
    { .x = 208, .y = 232, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GHOST_DANCER, .flags = 0x1, .spawnParam0 = 0x1 },
    { .x = 208, .y = 344, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GHOST_DANCER, .flags = 0x1, .spawnParam0 = 0x1 },
    { .x = 240, .y = 176, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GHOST_DANCER, .flags = 0x1, .spawnParam0 = 0x2 },
    { .x = 240, .y = 400, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GHOST_DANCER, .flags = 0x1, .spawnParam0 = 0x2 },
    { .x = 256, .y = 239, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP },
    { .x = 272, .y = 176, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GHOST_DANCER, .flags = 0x1, .spawnParam0 = 0x2 },
    { .x = 272, .y = 400, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GHOST_DANCER, .flags = 0x1, .spawnParam0 = 0x2 },
    { .x = 304, .y = 111, .spawnIndex = 12, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP },
    { .x = 304, .y = 232, .spawnIndex = 13, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GHOST_DANCER, .flags = 0x1, .spawnParam0 = 0x1 },
    { .x = 304, .y = 344, .spawnIndex = 14, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GHOST_DANCER, .flags = 0x1, .spawnParam0 = 0x1 },
    { .x = 336, .y = 288, .spawnIndex = 15, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GHOST_DANCER, .flags = 0x1 },
    { .x = 384, .y = 295, .spawnIndex = 16, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam1 = 0x1 },
    { .x = 400, .y = 175, .spawnIndex = 17, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP },
    { .x = 416, .y = 447, .spawnIndex = 18, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sDanceHall07Entities[] = {
    { .x = 64, .y = 287, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_WAITER_SKELETON },
    { .x = 112, .y = 392, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 120, .y = 207, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_KILLER_DOLL },
    { .x = 160, .y = 447, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_CATOBLEPAS },
    { .x = 208, .y = 168, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 208, .y = 264, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 208, .y = 360, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 224, .y = 104, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_CONSUMABLE, .spawnParam0 = 0x73, .spawnParam1 = ITEM_ID_MANA_PRISM },
    { .x = 272, .y = 111, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BONE_PILLAR, .spawnParam0 = 0x5 },
    { .x = 303, .y = 111, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_KILLER_DOLL },
    { .x = 304, .y = 168, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 304, .y = 264, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 304, .y = 360, .spawnIndex = 12, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 392, .y = 207, .spawnIndex = 13, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_KILLER_DOLL },
    { .x = 400, .y = 392, .spawnIndex = 14, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sDanceHall08Entities[] = {
    { .x = 56, .y = 111, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP },
    { .x = 48, .y = 191, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_KILLER_DOLL },
    { .x = 112, .y = 191, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP },
    { .x = 136, .y = 279, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP },
    { .x = 136, .y = 351, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_EVIL_BUTCHER, .spawnParam1 = 0x1 },
    { .x = 192, .y = 415, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_KILLER_DOLL },
    { .x = 199, .y = 447, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_CONSUMABLE, .spawnParam0 = 0x65, .spawnParam1 = ITEM_ID_HIGH_POTION },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sDanceHall09Entities[] = {
    { .x = 88, .y = 191, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x1 },
    { .x = 208, .y = 191, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x1 },
    { .x = 288, .y = 191, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_EVIL_BUTCHER },
    { .x = 304, .y = 191, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_FLEAMAN },
    { .x = 324, .y = 191, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x1 },
    { .x = 432, .y = 191, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_WOODEN_GOLEM },
    { .x = 464, .y = 191, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x1 },
    { .x = 480, .y = 191, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_FLEAMAN },
    { .x = 528, .y = 191, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_EVIL_BUTCHER },
    { .x = 608, .y = 191, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x1 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sDanceHall10Entities[] = {
    { .x = 64, .y = 191, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_TSUCHINOKO },
    { .x = 120, .y = 176, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ROOM_ITEM_SOUL_BASE + SOUL_TYPE_ABILITY, .spawnParam0 = 0x4, .spawnParam1 = 2 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sDanceHall11Entities[] = {
    { .x = 200, .y = 191, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ZOMBIE_OFFICER },
    { .x = 224, .y = 191, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x1, .spawnParam1 = 0x1 },
    { .x = 256, .y = 191, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ZOMBIE_OFFICER },
    { .x = 320, .y = 191, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_CREAKING_SKULL, .flags = 0x1 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sDanceHall12Entities[] = {
    { .x = 120, .y = 144, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xe },
    { .x = 128, .y = 191, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ZOMBIE_OFFICER },
    { .x = 144, .y = 191, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_WAITER_SKELETON },
    { .x = 191, .y = 191, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_KILLER_DOLL },
    { .x = 192, .y = 184, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_GOLD, .spawnParam0 = 0x93, .spawnParam1 = 3 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sDanceHall13Entities[] = {
    { .x = 240, .y = 191, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MINOTAUR, .flags = 0x1 },
    { .x = 256, .y = 111, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x7 },
    { .x = 400, .y = 111, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x7 },
    { .x = 624, .y = 111, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x7, .spawnParam1 = 0x1 },
    { .x = 784, .y = 191, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MINOTAUR, .flags = 0x1 },
    { .x = 872, .y = 111, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x7 },
    { .x = 944, .y = 191, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MINOTAUR, .flags = 0x1 },
    { .x = 1112, .y = 111, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x7 },
    { .x = 1152, .y = 64, .spawnIndex = 12, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_BLOCK, .flags = 0x1, .spawnParam0 = 0xa, .spawnParam1 = 0x24 },
    { .x = 1152, .y = 144, .spawnIndex = 13, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0xe },
    { .x = 1272, .y = 160, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_OBJECT },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sDanceHall14Entities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x18 },
    { .x = 144, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_EVENT_SCENE_CONTROLLER, .spawnParam0 = 0x6 },
    { .x = 248, .y = 111, .spawnIndex = 12, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x7 },
    { .x = 248, .y = 159, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_FLAG_SPAWNER, .flags = 0x1, .spawnParam0 = 0x17, .spawnParam1 = 0x23 },
    { .x = 352, .y = 159, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_FLAG_SPAWNER, .flags = 0x1, .spawnParam0 = 0x1e, .spawnParam1 = 0x23 },
    { .x = 456, .y = 111, .spawnIndex = 13, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x7 },
    { .x = 456, .y = 159, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_FLAG_SPAWNER, .flags = 0x1, .spawnParam0 = 0x17, .spawnParam1 = 0x23 },
    { .x = 760, .y = 160, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_OBJECT },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sDanceHall15Entities[] = {
    { .x = 112, .y = 111, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_FLEAMAN },
    { .x = 120, .y = 111, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x1 },
    { .x = 128, .y = 111, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_FLEAMAN },
    { .x = 120, .y = 191, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x1 },
    { .x = 48, .y = 255, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_EVIL_BUTCHER, .spawnParam1 = 0x1 },
    { .x = 120, .y = 255, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x1 },
    { .x = 104, .y = 351, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_KILLER_DOLL },
    { .x = 120, .y = 351, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x1 },
    { .x = 208, .y = 415, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x1 },
    { .x = 8, .y = 416, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BOSS_DOOR, .spawnParam1 = 0xc },
    { .x = 136, .y = 447, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_EVIL_BUTCHER, .spawnParam1 = 0x1 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sDanceHall16Entities[] = {
    { .x = 32, .y = 128, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_WHITE_DRAGON, .spawnParam0 = 0x1 },
    { .x = 48, .y = 184, .kind = ROOM_ENTITY_KIND_ITEM, .entityId = ITEM_CATEGORY_ARMOR, .spawnParam0 = 0x4a, .spawnParam1 = ITEM_ID_SHERMAN_RING - ITEM_ID_FIRST_ARMOR },
    { .x = 80, .y = 191, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MIMIC, .spawnParam0 = 0x1 },
    { .x = 208, .y = 191, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_CATOBLEPAS },
    { .x = 288, .y = 191, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP },
    { .x = 448, .y = 191, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sDanceHall18Entities[] = {
    { .x = 80, .y = 144, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x6 },
    { .x = 176, .y = 191, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_QUEZLCOATL },
    { .x = 224, .y = 191, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ZOMBIE_OFFICER },
    { .x = 256, .y = 111, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x7, .spawnParam1 = 0x1 },
    { .x = 336, .y = 191, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MINOTAUR, .flags = 0x1 },
    { .x = 432, .y = 144, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x6 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sDanceHall19Entities[] = {
    { .x = 8, .y = 160, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BOSS_DOOR, .spawnParam0 = 0x1, .spawnParam1 = 0xc },
    { .x = 128, .y = 184, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BIG_GOLEM, .flags = 0x1, .spawnParam0 = 0x1 },
    { .x = 488, .y = 160, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BOSS_DOOR, .spawnParam0 = 0x1, .spawnParam1 = 0xc },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sDanceHall20Entities[] = {
    { .x = 48, .y = 128, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x6 },
    { .x = 184, .y = 128, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x6 },
    { .x = 216, .y = 159, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x4 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sDanceHall23Entities[] = {
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sDanceHall24Entities[] = {
    { .x = 80, .y = 96, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 80, .y = 128, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 80, .y = 168, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 120, .y = 191, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_DURGA },
    { .x = 80, .y = 200, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 112, .y = 271, .spawnIndex = 9, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_DURGA },
    { .x = 96, .y = 367, .spawnIndex = 10, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_DURGA },
    { .x = 48, .y = 328, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 48, .y = 360, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 48, .y = 392, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 176, .y = 392, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 128, .y = 447, .spawnIndex = 11, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ZOMBIE_OFFICER },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sDanceHall25Entities[] = {
    { .x = 168, .y = 128, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x6 },
    { .x = 64, .y = 159, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x3 },
    { .x = 88, .y = 255, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_DURGA },
    { .x = 56, .y = 288, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_PICKUP_SOURCE, .spawnParam0 = 0x6 },
    { .x = 176, .y = 328, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 136, .y = 335, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_DURGA },
    { .x = 176, .y = 392, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_CANDLE },
    { .x = 128, .y = 447, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ZOMBIE_OFFICER },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sDanceHall26Entities[] = {
    { .x = 128, .y = 184, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ZOMBIE_OFFICER },
    { .x = 208, .y = 184, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_WOODEN_GOLEM, .flags = 0x1 },
    { .x = 416, .y = 152, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x1 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sDanceHall27Entities[] = {
    { .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_WINGED_SKELETON, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x1 },
    { .x = 160, .y = 120, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x1 },
    { .x = 192, .y = 184, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_KILLER_DOLL },
    { .x = 192, .y = 312, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_KILLER_DOLL },
    { .x = 192, .y = 376, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x1 },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sDanceHall28Entities[] = {
    { .x = 64, .y = 184, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x1, .spawnParam1 = 0x6 },
    { .x = 128, .y = 184, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MINOTAUR },
    { .x = 256, .y = 152, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_KILLER_DOLL },
    { .x = 384, .y = 152, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ZOMBIE_OFFICER },
    { .x = 512, .y = 152, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_KILLER_DOLL },
    { .x = 640, .y = 152, .spawnIndex = 5, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_ZOMBIE_OFFICER },
    { .x = 720, .y = 152, .spawnIndex = 6, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_KILLER_DOLL },
    { .x = 768, .y = 152, .spawnIndex = 7, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MINOTAUR },
    { .x = 920, .y = 184, .spawnIndex = 8, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BREAKABLE_PROP, .spawnParam0 = 0x1 },
    ROOM_ENTITY_LIST_END,
};
