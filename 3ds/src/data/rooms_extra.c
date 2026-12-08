/*
 * Rooms outside the castle area lists (events, ending, menus, boss rush).
 *
 * Each room: BG layers, graphics and palette loads, transitions (looked up
 * by map cell, no terminator) and then the definition itself, in ROM order.
 * Generated from the ROM (0x08523fbc-0x085250e4). Zero fields are left out.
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
extern struct RoomBgDimensions sRoomBgMap_0811F3DC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0811F4EC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0811F57C;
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
extern struct RoomBgDimensions sRoomBgMap_0812456C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812467C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812478C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812E46C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0812E57C;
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
extern struct RoomBgDimensions sRoomBgMap_081374DC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081375EC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081376FC;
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
extern struct RoomBgDimensions sRoomBgMap_0814D3BC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0814F9AC;
#endif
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
extern struct RoomBgDimensions sRoomBgMap_081532EC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_081533FC;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_08153F9C;
#endif
#ifndef AOS_PC
extern struct RoomBgDimensions sRoomBgMap_0815402C;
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
extern struct RoomDefinition sBossRushBalore;
extern struct RoomDefinition sBossRushBigGolem;
extern struct RoomDefinition sBossRushCreakingSkull;
extern struct RoomDefinition sBossRushDeath;
extern struct RoomDefinition sBossRushGraham;
extern struct RoomDefinition sBossRushGreatArmor;
extern struct RoomDefinition sBossRushHeadhunter;
extern struct RoomDefinition sBossRushLegion;
extern struct RoomDefinition sBossRushManEater;
extern struct RoomDefinition sBossRushManticore;
extern struct RoomDefinition sBossRushMenuRoom;
extern struct RoomDefinition sBossRushResultRoom;
extern struct RoomDefinition sDebugCorridor01;
extern struct RoomDefinition sDebugCorridor02;
extern struct RoomDefinition sDebugCorridor04;
extern struct RoomDefinition sDebugCorridor05;
extern struct RoomDefinition sDebugCorridor06;
extern struct RoomDefinition sDebugCorridor07;
extern struct RoomDefinition sDebugCorridor08;
extern struct RoomDefinition sDebugCorridor09;
extern struct RoomDefinition sDebugCorridor10;
extern struct RoomDefinition sDebugCorridor11;
extern struct RoomDefinition sDebugEventMenuRoom2;
extern struct RoomDefinition sDebugTestMenuRoom;
extern struct RoomEntityRecord sBossRushBaloreEntities[];
extern struct RoomEntityRecord sBossRushBigGolemEntities[];
extern struct RoomEntityRecord sBossRushCreakingSkullEntities[];
extern struct RoomEntityRecord sBossRushDeathEntities[];
extern struct RoomEntityRecord sBossRushGrahamEntities[];
extern struct RoomEntityRecord sBossRushGreatArmorEntities[];
extern struct RoomEntityRecord sBossRushHeadhunterEntities[];
extern struct RoomEntityRecord sBossRushLegionEntities[];
extern struct RoomEntityRecord sBossRushManEaterEntities[];
extern struct RoomEntityRecord sBossRushManticoreEntities[];
extern struct RoomEntityRecord sBossRushMenuRoomEntities[];
extern struct RoomEntityRecord sBossRushResultRoomEntities[];
extern struct RoomEntityRecord sDebugCorridor01Entities[];
extern struct RoomEntityRecord sDebugCorridor02Entities[];
extern struct RoomEntityRecord sDebugCorridor04Entities[];
extern struct RoomEntityRecord sDebugCorridor05Entities[];
extern struct RoomEntityRecord sDebugCorridor06Entities[];
extern struct RoomEntityRecord sDebugCorridor07Entities[];
extern struct RoomEntityRecord sDebugCorridor08Entities[];
extern struct RoomEntityRecord sDebugCorridor09Entities[];
extern struct RoomEntityRecord sDebugCorridor10Entities[];
extern struct RoomEntityRecord sDebugCorridor11Entities[];
extern struct RoomEntityRecord sDebugEventMenuRoom2Entities[];
extern struct RoomEntityRecord sDebugTestMenuRoomEntities[];
#ifndef AOS_PC
extern u32 sConveyorSwitchBgPalette[];
#endif
#ifndef AOS_PC
extern u32 sDebugBgDispTestBgPalette[];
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
extern u32 sRoomGfx_081198F8[];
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
extern u32 sRoomGfx_081199D0[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_081199D8[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_081199E0[];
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
extern u32 sRoomGfx_08119AF0[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119AF8[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119B00[];
#endif
#ifndef AOS_PC
extern u32 sRoomGfx_08119B08[];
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
extern u32 sRoomPalette_0811A320[];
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
extern u32 sRoomPalette_0811BFD8[];
#endif
#ifndef AOS_PC
extern u32 sRoomPalette_0811C4FC[];
#endif
#ifndef AOS_PC
extern u32 sRoomPalette_0811CA40[];
#endif

/* sDebugEventMenuRoom2: map cell (1, 5), 1 x 1 screen. */
struct RoomBgLayerDefinition sDebugEventMenuRoom2Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814FA3C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814FACC },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814FB5C },  /* BG3 */
};

struct RoomResourceLoad sDebugEventMenuRoom2Gfx[] = {
    { sRoomGfx_08119B40, 16, 0, 4 },
    { sRoomGfx_08119B48, 20, 0, 4 },
    { sRoomGfx_08119B50, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sDebugEventMenuRoom2Palettes[] = {
    { sConveyorSwitchBgPalette, 0, 32, 9 },
    { NULL },
};

struct RoomTransitionPart sDebugEventMenuRoom2Exits[] = {
    { .destination = &sDebugCorridor01, .cellX = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sDebugEventMenuRoom2 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sDebugEventMenuRoom2Layers,
    .graphicsLoads = sDebugEventMenuRoom2Gfx,
    .paletteLoads = sDebugEventMenuRoom2Palettes,
    .entityRecords = sDebugEventMenuRoom2Entities,
    .roomParts = sDebugEventMenuRoom2Exits,
    .unk_1C = 0x1,
    .mapX = 1,
    .mapY = 5,
};

/* sDebugCorridor01: map cell (2, 5), 2 x 1 screens. */
struct RoomBgLayerDefinition sDebugCorridor01Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812045C },  /* BG1 */
    { .layer = 27, .scrollMode = 2, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812056C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_081205FC },  /* BG3 */
};

struct RoomResourceLoad sDebugCorridor01Gfx[] = {
    { sRoomGfx_081198B8, 16, 0, 4 },
    { sRoomGfx_081198C0, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sDebugCorridor01Palettes[] = {
    { sRoomPalette_0811A320, 0, 48, 6 },
    { sRoomPalette_0811A320, 6, 37, 2 },
    { NULL },
};

struct RoomTransitionPart sDebugCorridor01Exits[] = {
    { .destination = &sDebugEventMenuRoom2, .cellX = -1, .unk_8 = 0xffd0 },
    { .destination = &sDebugCorridor02, .cellX = 2, .unk_8 = 0xffd0 },
};

struct RoomDefinition sDebugCorridor01 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sDebugCorridor01Layers,
    .graphicsLoads = sDebugCorridor01Gfx,
    .paletteLoads = sDebugCorridor01Palettes,
    .entityRecords = sDebugCorridor01Entities,
    .roomParts = sDebugCorridor01Exits,
    .unk_1C = 0x2,
    .mapX = 2,
    .mapY = 5,
};

/* sDebugCorridor02: map cell (4, 5), 2 x 1 screens. */
struct RoomBgLayerDefinition sDebugCorridor02Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_081374DC },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_081375EC },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sDebugCorridor02Gfx[] = {
    { sRoomGfx_081199D0, 16, 0, 4 },
    { sRoomGfx_081199D8, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sDebugCorridor02Palettes[] = {
    { sRoomPalette_0811B590, 0, 0, 6 },
    { NULL },
};

struct RoomTransitionPart sDebugCorridor02Exits[] = {
    { .destination = &sDebugCorridor01, .cellX = -1, .unk_8 = 0xffd0, .cameraX = 272 },
    { .destination = &sDebugTestMenuRoom, .cellX = 2, .unk_8 = 0xffd0 },
};

struct RoomDefinition sDebugCorridor02 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sDebugCorridor02Layers,
    .graphicsLoads = sDebugCorridor02Gfx,
    .paletteLoads = sDebugCorridor02Palettes,
    .entityRecords = sDebugCorridor02Entities,
    .roomParts = sDebugCorridor02Exits,
    .unk_1C = 0x2,
    .mapX = 4,
    .mapY = 5,
};

/* sDebugTestMenuRoom: map cell (6, 5), 2 x 1 screens. */
struct RoomBgLayerDefinition sDebugTestMenuRoomLayers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_081532EC },  /* BG1 */
    { .layer = 27, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 256 },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_081533FC },  /* BG3 */
};

struct RoomResourceLoad sDebugTestMenuRoomGfx[] = {
    { sRoomGfx_08119B10, 16, 0, 4 },
    { sRoomGfx_08119B18, 20, 0, 4 },
    { sRoomGfx_08119B20, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sDebugTestMenuRoomPalettes[] = {
    { sConveyorSwitchBgPalette, 0, 0, 10 },
    { NULL },
};

struct RoomTransitionPart sDebugTestMenuRoomExits[] = {
    { .destination = &sDebugCorridor02, .cellX = -1, .unk_8 = 0xffd0, .cameraX = 272 },
    { .destination = &sDebugCorridor04, .cellX = 2, .unk_8 = 0xffd0 },
};

struct RoomDefinition sDebugTestMenuRoom = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sDebugTestMenuRoomLayers,
    .graphicsLoads = sDebugTestMenuRoomGfx,
    .paletteLoads = sDebugTestMenuRoomPalettes,
    .entityRecords = sDebugTestMenuRoomEntities,
    .roomParts = sDebugTestMenuRoomExits,
    .unk_1C = 0x2,
    .mapX = 6,
    .mapY = 5,
};

/* sDebugCorridor04: map cell (8, 5), 2 x 1 screens. */
struct RoomBgLayerDefinition sDebugCorridor04Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812456C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812467C },  /* BG2 */
    { .layer = 31, .scrollMode = 13, .control = 0x1f48, .pixelWidth = 416, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812478C },  /* BG3 */
};

struct RoomResourceLoad sDebugCorridor04Gfx[] = {
    { sRoomGfx_081198D8, 16, 0, 4 },
    { sRoomGfx_081198E0, 20, 0, 4 },
    { sRoomGfx_081198F8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sDebugCorridor04Palettes[] = {
    { sRoomPalette_0811A320, 0, 16, 10 },
    { NULL },
};

struct RoomTransitionPart sDebugCorridor04Exits[] = {
    { .destination = &sDebugTestMenuRoom, .cellX = -1, .unk_8 = 0xffd0, .cameraX = 272 },
    { .destination = &sDebugCorridor05, .cellX = 2, .unk_8 = 0xffd0 },
};

struct RoomDefinition sDebugCorridor04 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sDebugCorridor04Layers,
    .graphicsLoads = sDebugCorridor04Gfx,
    .paletteLoads = sDebugCorridor04Palettes,
    .entityRecords = sDebugCorridor04Entities,
    .roomParts = sDebugCorridor04Exits,
    .unk_1C = 0x2,
    .mapX = 8,
    .mapY = 5,
};

/* sDebugCorridor05: map cell (10, 5), 2 x 1 screens. */
struct RoomBgLayerDefinition sDebugCorridor05Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814FC6C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814FD7C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814FE8C },  /* BG3 */
};

struct RoomResourceLoad sDebugCorridor05Gfx[] = {
    { sRoomGfx_08119B40, 16, 0, 4 },
    { sRoomGfx_08119B48, 20, 0, 4 },
    { sRoomGfx_08119B50, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sDebugCorridor05Palettes[] = {
    { sConveyorSwitchBgPalette, 0, 32, 9 },
    { NULL },
};

struct RoomTransitionPart sDebugCorridor05Exits[] = {
    { .destination = &sDebugCorridor04, .cellX = -1, .unk_8 = 0xffd0, .cameraX = 272 },
    { .destination = &sDebugCorridor06, .cellX = 2, .unk_8 = 0xffd0 },
};

struct RoomDefinition sDebugCorridor05 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sDebugCorridor05Layers,
    .graphicsLoads = sDebugCorridor05Gfx,
    .paletteLoads = sDebugCorridor05Palettes,
    .entityRecords = sDebugCorridor05Entities,
    .roomParts = sDebugCorridor05Exits,
    .unk_1C = 0x2,
    .mapX = 10,
    .mapY = 5,
};

/* sDebugCorridor06: map cell (12, 5), 2 x 1 screens. */
struct RoomBgLayerDefinition sDebugCorridor06Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812045C },  /* BG1 */
    { .layer = 27, .scrollMode = 2, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812056C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_081205FC },  /* BG3 */
};

struct RoomResourceLoad sDebugCorridor06Gfx[] = {
    { sRoomGfx_081198B8, 16, 0, 4 },
    { sRoomGfx_081198C0, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sDebugCorridor06Palettes[] = {
    { sRoomPalette_0811A320, 0, 48, 6 },
    { sRoomPalette_0811A320, 6, 37, 2 },
    { NULL },
};

struct RoomTransitionPart sDebugCorridor06Exits[] = {
    { .destination = &sDebugCorridor05, .cellX = -1, .unk_8 = 0xffd0, .cameraX = 272 },
    { .destination = &sDebugCorridor07, .cellX = 2, .unk_8 = 0xffd0 },
};

struct RoomDefinition sDebugCorridor06 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sDebugCorridor06Layers,
    .graphicsLoads = sDebugCorridor06Gfx,
    .paletteLoads = sDebugCorridor06Palettes,
    .entityRecords = sDebugCorridor06Entities,
    .roomParts = sDebugCorridor06Exits,
    .unk_1C = 0x2,
    .mapX = 12,
    .mapY = 5,
};

/* sDebugCorridor07: map cell (14, 5), 2 x 1 screens. */
struct RoomBgLayerDefinition sDebugCorridor07Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_081374DC },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_081375EC },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_081376FC },  /* BG3 */
};

struct RoomResourceLoad sDebugCorridor07Gfx[] = {
    { sRoomGfx_081199D0, 16, 0, 4 },
    { sRoomGfx_081199D8, 20, 0, 4 },
    { sRoomGfx_081199E0, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sDebugCorridor07Palettes[] = {
    { sRoomPalette_0811B590, 0, 0, 10 },
    { NULL },
};

struct RoomTransitionPart sDebugCorridor07Exits[] = {
    { .destination = &sDebugCorridor06, .cellX = -1, .unk_8 = 0xffd0, .cameraX = 272 },
    { .destination = &sDebugCorridor08, .cellX = 2, .unk_8 = 0xffd0 },
};

struct RoomDefinition sDebugCorridor07 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sDebugCorridor07Layers,
    .graphicsLoads = sDebugCorridor07Gfx,
    .paletteLoads = sDebugCorridor07Palettes,
    .entityRecords = sDebugCorridor07Entities,
    .roomParts = sDebugCorridor07Exits,
    .unk_1C = 0x2,
    .mapX = 14,
    .mapY = 5,
};

/* sDebugCorridor08: map cell (16, 5), 2 x 1 screens. */
struct RoomBgLayerDefinition sDebugCorridor08Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_081532EC },  /* BG1 */
    { .layer = 27, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 256 },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_081533FC },  /* BG3 */
};

struct RoomResourceLoad sDebugCorridor08Gfx[] = {
    { sRoomGfx_08119B10, 16, 0, 4 },
    { sRoomGfx_08119B18, 20, 0, 4 },
    { sRoomGfx_08119B20, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sDebugCorridor08Palettes[] = {
    { sConveyorSwitchBgPalette, 0, 0, 10 },
    { NULL },
};

struct RoomTransitionPart sDebugCorridor08Exits[] = {
    { .destination = &sDebugCorridor07, .cellX = -1, .unk_8 = 0xffd0, .cameraX = 272 },
    { .destination = &sDebugCorridor09, .cellX = 2, .unk_8 = 0xffd0 },
};

struct RoomDefinition sDebugCorridor08 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sDebugCorridor08Layers,
    .graphicsLoads = sDebugCorridor08Gfx,
    .paletteLoads = sDebugCorridor08Palettes,
    .entityRecords = sDebugCorridor08Entities,
    .roomParts = sDebugCorridor08Exits,
    .unk_1C = 0x2,
    .mapX = 16,
    .mapY = 5,
};

/* sDebugCorridor09: map cell (18, 5), 2 x 1 screens. */
struct RoomBgLayerDefinition sDebugCorridor09Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812456C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812467C },  /* BG2 */
    { .layer = 31, .scrollMode = 13, .control = 0x1f48, .pixelWidth = 416, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812478C },  /* BG3 */
};

struct RoomResourceLoad sDebugCorridor09Gfx[] = {
    { sRoomGfx_081198D8, 16, 0, 4 },
    { sRoomGfx_081198E0, 20, 0, 4 },
    { sRoomGfx_081198F8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sDebugCorridor09Palettes[] = {
    { sRoomPalette_0811A320, 0, 16, 10 },
    { NULL },
};

struct RoomTransitionPart sDebugCorridor09Exits[] = {
    { .destination = &sDebugCorridor08, .cellX = -1, .unk_8 = 0xffd0, .cameraX = 272 },
    { .destination = &sDebugCorridor10, .cellX = 2, .unk_8 = 0xffd0 },
};

struct RoomDefinition sDebugCorridor09 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sDebugCorridor09Layers,
    .graphicsLoads = sDebugCorridor09Gfx,
    .paletteLoads = sDebugCorridor09Palettes,
    .entityRecords = sDebugCorridor09Entities,
    .roomParts = sDebugCorridor09Exits,
    .unk_1C = 0x2,
    .mapX = 18,
    .mapY = 5,
};

/* sDebugCorridor10: map cell (20, 5), 2 x 1 screens. */
struct RoomBgLayerDefinition sDebugCorridor10Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814FC6C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814FD7C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814FE8C },  /* BG3 */
};

struct RoomResourceLoad sDebugCorridor10Gfx[] = {
    { sRoomGfx_08119B40, 16, 0, 4 },
    { sRoomGfx_08119B48, 20, 0, 4 },
    { sRoomGfx_08119B50, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sDebugCorridor10Palettes[] = {
    { sConveyorSwitchBgPalette, 0, 32, 9 },
    { NULL },
};

struct RoomTransitionPart sDebugCorridor10Exits[] = {
    { .destination = &sDebugCorridor09, .cellX = -1, .unk_8 = 0xffd0, .cameraX = 272 },
    { .destination = &sDebugCorridor11, .cellX = 2, .unk_8 = 0xffd0 },
};

struct RoomDefinition sDebugCorridor10 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sDebugCorridor10Layers,
    .graphicsLoads = sDebugCorridor10Gfx,
    .paletteLoads = sDebugCorridor10Palettes,
    .entityRecords = sDebugCorridor10Entities,
    .roomParts = sDebugCorridor10Exits,
    .unk_1C = 0x2,
    .mapX = 20,
    .mapY = 5,
};

/* sDebugCorridor11: map cell (22, 5), 1 x 1 screen. */
struct RoomBgLayerDefinition sDebugCorridor11Layers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08153F9C },  /* BG1 */
    { .layer = 27, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256 },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815402C },  /* BG3 */
};

struct RoomResourceLoad sDebugCorridor11Gfx[] = {
    { sRoomGfx_08119B28, 16, 0, 4 },
    { sRoomGfx_08119B30, 20, 0, 4 },
    { sRoomGfx_08119B38, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sDebugCorridor11Palettes[] = {
    { sConveyorSwitchBgPalette, 0, 16, 10 },
    { NULL },
};

struct RoomTransitionPart sDebugCorridor11Exits[] = {
    { .destination = &sDebugCorridor10, .cellX = -1, .unk_8 = 0xffd0, .cameraX = 272 },
};

struct RoomDefinition sDebugCorridor11 = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sDebugCorridor11Layers,
    .graphicsLoads = sDebugCorridor11Gfx,
    .paletteLoads = sDebugCorridor11Palettes,
    .entityRecords = sDebugCorridor11Entities,
    .roomParts = sDebugCorridor11Exits,
    .unk_1C = 0x1,
    .mapX = 22,
    .mapY = 5,
};

struct RoomEntityRecord sDebugEventMenuRoom2Entities[] = {
    { .x = 232, .y = 160, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_LINK_PLAY_DOOR },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sDebugCorridor01Entities[] = {
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sDebugCorridor02Entities[] = {
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sDebugTestMenuRoomEntities[] = {
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sDebugCorridor04Entities[] = {
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sDebugCorridor05Entities[] = {
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sDebugCorridor06Entities[] = {
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sDebugCorridor07Entities[] = {
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sDebugCorridor08Entities[] = {
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sDebugCorridor09Entities[] = {
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sDebugCorridor10Entities[] = {
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sDebugCorridor11Entities[] = {
    ROOM_ENTITY_LIST_END,
};

/* sBossRushMenuRoom: map cell (1, 3), 1 x 1 screen. */
struct RoomBgLayerDefinition sBossRushMenuRoomLayers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814FA3C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814FACC },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814FB5C },  /* BG3 */
};

struct RoomResourceLoad sBossRushMenuRoomGfx[] = {
    { sRoomGfx_08119B40, 16, 0, 4 },
    { sRoomGfx_08119B48, 20, 0, 4 },
    { sRoomGfx_08119B50, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sBossRushMenuRoomPalettes[] = {
    { sConveyorSwitchBgPalette, 0, 32, 9 },
    { NULL },
};

struct RoomTransitionPart sBossRushMenuRoomExits[] = {
    { .destination = &sBossRushCreakingSkull, .cellX = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sBossRushMenuRoom = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sBossRushMenuRoomLayers,
    .graphicsLoads = sBossRushMenuRoomGfx,
    .paletteLoads = sBossRushMenuRoomPalettes,
    .entityRecords = sBossRushMenuRoomEntities,
    .roomParts = sBossRushMenuRoomExits,
    .unk_1C = 0x1,
    .mapX = 1,
    .mapY = 3,
};

/*
 * sBossRushCreakingSkull: map cell (2, 3), 3 x 1 screens. Enemies: Creaking
 * Skull.
 */
struct RoomBgLayerDefinition sBossRushCreakingSkullLayers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 768, .pixelHeight = 256, .dimensions = &sRoomBgMap_0811F3DC },  /* BG1 */
    { .layer = 27, .scrollMode = 2, .control = 0x1e48, .pixelWidth = 768, .pixelHeight = 256, .dimensions = &sRoomBgMap_0811F4EC },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 768, .pixelHeight = 256, .dimensions = &sRoomBgMap_0811F57C },  /* BG3 */
};

struct RoomResourceLoad sBossRushCreakingSkullGfx[] = {
    { sRoomGfx_081198B8, 16, 0, 4 },
    { sRoomGfx_081198C0, 20, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sBossRushCreakingSkullPalettes[] = {
    { sRoomPalette_0811A320, 0, 48, 6 },
    { sRoomPalette_0811A320, 6, 37, 2 },
    { NULL },
};

struct RoomTransitionPart sBossRushCreakingSkullExits[] = {
    { .destination = &sBossRushMenuRoom, .cellX = -1, .unk_8 = 0xffd0 },
    { .destination = &sBossRushManticore, .cellX = 3, .unk_8 = 0xffd0 },
};

struct RoomDefinition sBossRushCreakingSkull = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sBossRushCreakingSkullLayers,
    .graphicsLoads = sBossRushCreakingSkullGfx,
    .paletteLoads = sBossRushCreakingSkullPalettes,
    .entityRecords = sBossRushCreakingSkullEntities,
    .roomParts = sBossRushCreakingSkullExits,
    .unk_1C = 0x2,
    .mapX = 2,
    .mapY = 3,
};

/* sBossRushManticore: map cell (5, 3), 2 x 1 screens. Enemies: Manticore. */
struct RoomBgLayerDefinition sBossRushManticoreLayers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_081532EC },  /* BG1 */
    { .layer = 27, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 256 },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_081533FC },  /* BG3 */
};

struct RoomResourceLoad sBossRushManticoreGfx[] = {
    { sRoomGfx_08119B10, 16, 0, 4 },
    { sRoomGfx_08119B18, 20, 0, 4 },
    { sRoomGfx_08119B20, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sBossRushManticorePalettes[] = {
    { sConveyorSwitchBgPalette, 0, 0, 10 },
    { NULL },
};

struct RoomTransitionPart sBossRushManticoreExits[] = {
    { .destination = &sBossRushCreakingSkull, .cellX = -1, .unk_8 = 0xffd0, .cameraX = 528 },
    { .destination = &sBossRushGreatArmor, .cellX = 2, .unk_8 = 0xffd0 },
};

struct RoomDefinition sBossRushManticore = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sBossRushManticoreLayers,
    .graphicsLoads = sBossRushManticoreGfx,
    .paletteLoads = sBossRushManticorePalettes,
    .entityRecords = sBossRushManticoreEntities,
    .roomParts = sBossRushManticoreExits,
    .unk_1C = 0x2,
    .mapX = 5,
    .mapY = 3,
};

/* sBossRushGreatArmor: map cell (7, 3), 2 x 1 screens. Enemies: Great Armor. */
struct RoomBgLayerDefinition sBossRushGreatArmorLayers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812E46C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0812E57C },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 256 },  /* BG3 */
};

struct RoomResourceLoad sBossRushGreatArmorGfx[] = {
    { sRoomGfx_08119950, 16, 0, 4 },
    { sRoomGfx_08119958, 20, 0, 4 },
    { sRoomGfx_08119960, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sBossRushGreatArmorPalettes[] = {
    { sRoomPalette_0811AF08, 0, 0, 7 },
    { NULL },
};

struct RoomTransitionPart sBossRushGreatArmorExits[] = {
    { .destination = &sBossRushManticore, .cellX = -1, .unk_8 = 0xffd0, .cameraX = 272 },
    { .destination = &sBossRushManEater, .cellX = 2, .unk_8 = 0xffd0 },
};

struct RoomDefinition sBossRushGreatArmor = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sBossRushGreatArmorLayers,
    .graphicsLoads = sBossRushGreatArmorGfx,
    .paletteLoads = sBossRushGreatArmorPalettes,
    .entityRecords = sBossRushGreatArmorEntities,
    .roomParts = sBossRushGreatArmorExits,
    .unk_1C = 0x2,
    .mapX = 7,
    .mapY = 3,
};

/* sBossRushManEater: map cell (9, 3), 2 x 1 screens. Enemies: Man Eater. */
struct RoomBgLayerDefinition sBossRushManEaterLayers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813309C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_081331AC },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_081332BC },  /* BG3 */
};

struct RoomResourceLoad sBossRushManEaterGfx[] = {
    { sRoomGfx_08119980, 16, 0, 4 },
    { sRoomGfx_08119988, 20, 0, 4 },
    { sRoomGfx_08119990, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sBossRushManEaterPalettes[] = {
    { sRoomPalette_0811B06C, 0, 0, 4 },
    { sRoomPalette_0811B06C, 5, 27, 1 },
    { sRoomPalette_0811B06C, 7, 7, 1 },
    { NULL },
};

struct RoomTransitionPart sBossRushManEaterExits[] = {
    { .destination = &sBossRushGreatArmor, .cellX = -1, .unk_8 = 0xffd0, .cameraX = 272 },
    { .destination = &sBossRushBigGolem, .cellX = 2, .unk_8 = 0xffd0 },
};

struct RoomDefinition sBossRushManEater = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sBossRushManEaterLayers,
    .graphicsLoads = sBossRushManEaterGfx,
    .paletteLoads = sBossRushManEaterPalettes,
    .entityRecords = sBossRushManEaterEntities,
    .roomParts = sBossRushManEaterExits,
    .unk_1C = 0x2,
    .mapX = 9,
    .mapY = 3,
};

/* sBossRushBigGolem: map cell (11, 3), 2 x 1 screens. Enemies: Big Golem. */
struct RoomBgLayerDefinition sBossRushBigGolemLayers[] = {
    { .layer = 27, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_081333CC },  /* BG1 */
    { .layer = 22, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_081334DC },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_081335EC },  /* BG3 */
};

struct RoomResourceLoad sBossRushBigGolemGfx[] = {
    { sRoomGfx_08119998, 16, 0, 4 },
    { sRoomGfx_081199A0, 20, 0, 4 },
    { sRoomGfx_081199A8, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sBossRushBigGolemPalettes[] = {
    { sRoomPalette_0811B06C, 0, 16, 10 },
    { NULL },
};

struct RoomTransitionPart sBossRushBigGolemExits[] = {
    { .destination = &sBossRushManEater, .cellX = -1, .unk_8 = 0xffd0, .cameraX = 272 },
    { .destination = &sBossRushHeadhunter, .cellX = 2, .unk_8 = 0xffd0 },
};

struct RoomDefinition sBossRushBigGolem = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sBossRushBigGolemLayers,
    .graphicsLoads = sBossRushBigGolemGfx,
    .paletteLoads = sBossRushBigGolemPalettes,
    .entityRecords = sBossRushBigGolemEntities,
    .roomParts = sBossRushBigGolemExits,
    .unk_1C = 0x2,
    .blendControl = 0x1a44,
    .mapX = 11,
    .mapY = 3,
};

/* sBossRushHeadhunter: map cell (13, 3), 2 x 1 screens. Enemies: Headhunter. */
struct RoomBgLayerDefinition sBossRushHeadhunterLayers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_081374DC },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_081375EC },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_081376FC },  /* BG3 */
};

struct RoomResourceLoad sBossRushHeadhunterGfx[] = {
    { sRoomGfx_081199D0, 16, 0, 4 },
    { sRoomGfx_081199D8, 20, 0, 4 },
    { sRoomGfx_081199E0, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sBossRushHeadhunterPalettes[] = {
    { sRoomPalette_0811B590, 0, 0, 10 },
    { NULL },
};

struct RoomTransitionPart sBossRushHeadhunterExits[] = {
    { .destination = &sBossRushBigGolem, .cellX = -1, .unk_8 = 0xffd0, .cameraX = 272 },
    { .destination = &sBossRushDeath, .cellX = 2, .unk_8 = 0xffd0 },
};

struct RoomDefinition sBossRushHeadhunter = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sBossRushHeadhunterLayers,
    .graphicsLoads = sBossRushHeadhunterGfx,
    .paletteLoads = sBossRushHeadhunterPalettes,
    .entityRecords = sBossRushHeadhunterEntities,
    .roomParts = sBossRushHeadhunterExits,
    .unk_1C = 0x2,
    .mapX = 13,
    .mapY = 3,
};

/* sBossRushDeath: map cell (15, 3), 2 x 1 screens. Enemies: Death. */
struct RoomBgLayerDefinition sBossRushDeathLayers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813F70C },  /* BG1 */
    { .layer = 27, .scrollMode = 11, .control = 0x1e48, .pixelWidth = 352, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813F81C },  /* BG2 */
    { .layer = 31, .scrollMode = 11, .control = 0x1f48, .pixelWidth = 288, .pixelHeight = 256, .dimensions = &sRoomBgMap_0813F92C },  /* BG3 */
};

struct RoomResourceLoad sBossRushDeathGfx[] = {
    { sRoomGfx_08119A68, 16, 0, 4 },
    { sRoomGfx_08119A70, 20, 0, 4 },
    { sRoomGfx_08119A78, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sBossRushDeathPalettes[] = {
    { sRoomPalette_0811BFD8, 0, 0, 8 },
    { NULL },
};

struct RoomTransitionPart sBossRushDeathExits[] = {
    { .destination = &sBossRushHeadhunter, .cellX = -1, .unk_8 = 0xffd0, .cameraX = 272 },
    { .destination = &sBossRushLegion, .cellX = 2, .cameraY = 256 },
};

struct RoomDefinition sBossRushDeath = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sBossRushDeathLayers,
    .graphicsLoads = sBossRushDeathGfx,
    .paletteLoads = sBossRushDeathPalettes,
    .entityRecords = sBossRushDeathEntities,
    .roomParts = sBossRushDeathExits,
    .unk_1C = 0x2,
    .mapX = 15,
    .mapY = 3,
};

/* sBossRushLegion: map cell (17, 2), 2 x 2 screens. Enemies: Legion. */
struct RoomBgLayerDefinition sBossRushLegionLayers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 512, .dimensions = &sRoomBgMap_0814D3BC },  /* BG1 */
    { .layer = 27, .scrollMode = 27, .control = 0x5ec0, .pixelWidth = 512, .pixelHeight = 512, .dimensions = &sRoomBgMap_0814F9AC },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 512 },  /* BG3 */
};

struct RoomResourceLoad sBossRushLegionGfx[] = {
    { sRoomGfx_08119AF0, 16, 0, 4 },
    { sRoomGfx_08119AF8, 20, 0, 4 },
    { sRoomGfx_08119B00, 24, 0, 4 },
    { sRoomGfx_08119B08, 0, 0, 8 },
    { NULL },
};

struct RoomResourceLoad sBossRushLegionPalettes[] = {
    { sRoomPalette_0811C4FC, 3, 14, 1 },
    { sRoomPalette_0811C4FC, 4, 0, 1 },
    { sRoomPalette_0811C4FC, 5, 24, 3 },
    { sRoomPalette_0811CA40, 0, 0, 1 },
    { NULL },
};

struct RoomTransitionPart sBossRushLegionExits[] = {
    { .destination = &sBossRushDeath, .cellX = -1, .cellY = 1, .unk_8 = 0xffd0, .cameraX = 272 },
    { .destination = &sBossRushBalore, .cellX = 2, .cellY = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sBossRushLegion = {
    .displayControl = 0x1f01,
    .definitionChainMarker = 0xffff,
    .bgLayers = sBossRushLegionLayers,
    .graphicsLoads = sBossRushLegionGfx,
    .paletteLoads = sBossRushLegionPalettes,
    .entityRecords = sBossRushLegionEntities,
    .roomParts = sBossRushLegionExits,
    .unk_1C = 0x2,
    .mapX = 17,
    .mapY = 2,
};

/* sBossRushBalore: map cell (19, 3), 2 x 1 screens. Enemies: Balore. */
struct RoomBgLayerDefinition sBossRushBaloreLayers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814FC6C },  /* BG1 */
    { .layer = 27, .scrollMode = 1, .control = 0x1e48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814FD7C },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 512, .pixelHeight = 256, .dimensions = &sRoomBgMap_0814FE8C },  /* BG3 */
};

struct RoomResourceLoad sBossRushBaloreGfx[] = {
    { sRoomGfx_08119B40, 16, 0, 4 },
    { sRoomGfx_08119B48, 20, 0, 4 },
    { sRoomGfx_08119B50, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sBossRushBalorePalettes[] = {
    { sConveyorSwitchBgPalette, 0, 32, 9 },
    { NULL },
};

struct RoomTransitionPart sBossRushBaloreExits[] = {
    { .destination = &sBossRushLegion, .cellX = -1, .cameraX = 272, .cameraY = 256 },
    { .destination = &sBossRushGraham, .cellX = 2, .unk_8 = 0xffd0 },
};

struct RoomDefinition sBossRushBalore = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sBossRushBaloreLayers,
    .graphicsLoads = sBossRushBaloreGfx,
    .paletteLoads = sBossRushBalorePalettes,
    .entityRecords = sBossRushBaloreEntities,
    .roomParts = sBossRushBaloreExits,
    .unk_1C = 0x2,
    .mapX = 19,
    .mapY = 3,
};

/* sBossRushGraham: map cell (21, 3), 1 x 1 screen. Enemies: Graham. */
struct RoomBgLayerDefinition sBossRushGrahamLayers[] = {
    { .layer = 27, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08155E5C },  /* BG1 */
    { .layer = 22, .scrollMode = 29, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08155DCC },  /* BG2 */
    { .layer = 31, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08155EEC },  /* BG3 */
};

struct RoomResourceLoad sBossRushGrahamGfx[] = {
    { sRoomGfx_08119B60, 16, 0, 4 },
    { sRoomGfx_08119B68, 20, 0, 4 },
    { sRoomGfx_08119B70, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sBossRushGrahamPalettes[] = {
    { sDebugBgDispTestBgPalette, 0, 0, 10 },
    { NULL },
};

struct RoomTransitionPart sBossRushGrahamExits[] = {
    { .destination = &sBossRushBalore, .cellX = -1, .unk_8 = 0xffd0, .cameraX = 272 },
    { .destination = &sBossRushResultRoom, .cellX = 1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sBossRushGraham = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sBossRushGrahamLayers,
    .graphicsLoads = sBossRushGrahamGfx,
    .paletteLoads = sBossRushGrahamPalettes,
    .entityRecords = sBossRushGrahamEntities,
    .roomParts = sBossRushGrahamExits,
    .unk_1C = 0x2,
    .mapX = 21,
    .mapY = 3,
};

/* sBossRushResultRoom: map cell (22, 3), 1 x 1 screen. */
struct RoomBgLayerDefinition sBossRushResultRoomLayers[] = {
    { .layer = 22, .scrollMode = 1, .control = 0x1d48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_08153F9C },  /* BG1 */
    { .layer = 27, .control = 0x1e48, .pixelWidth = 256, .pixelHeight = 256 },  /* BG2 */
    { .layer = 31, .scrollMode = 1, .control = 0x1f48, .pixelWidth = 256, .pixelHeight = 256, .dimensions = &sRoomBgMap_0815402C },  /* BG3 */
};

struct RoomResourceLoad sBossRushResultRoomGfx[] = {
    { sRoomGfx_08119B28, 16, 0, 4 },
    { sRoomGfx_08119B30, 20, 0, 4 },
    { sRoomGfx_08119B38, 24, 0, 4 },
    { NULL },
};

struct RoomResourceLoad sBossRushResultRoomPalettes[] = {
    { sConveyorSwitchBgPalette, 0, 16, 10 },
    { NULL },
};

struct RoomTransitionPart sBossRushResultRoomExits[] = {
    { .destination = &sBossRushGraham, .cellX = -1, .unk_8 = 0xffd0 },
};

struct RoomDefinition sBossRushResultRoom = {
    .displayControl = 0x1f00,
    .definitionChainMarker = 0xffff,
    .bgLayers = sBossRushResultRoomLayers,
    .graphicsLoads = sBossRushResultRoomGfx,
    .paletteLoads = sBossRushResultRoomPalettes,
    .entityRecords = sBossRushResultRoomEntities,
    .roomParts = sBossRushResultRoomExits,
    .unk_1C = 0x1,
    .mapX = 22,
    .mapY = 3,
};

struct RoomEntityRecord sBossRushMenuRoomEntities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BOSS_RUSH_TIMER_STARTER },
    { .x = 232, .y = 160, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_LINK_PLAY_DOOR },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sBossRushCreakingSkullEntities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam1 = 0x5 },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x1 },
    { .x = 8, .y = 160, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ONE_WAY_BOSS_DOOR, .spawnParam0 = 0x3 },
    { .x = 240, .y = 192, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_CREAKING_SKULL, .spawnParam0 = 0x1 },
    { .x = 760, .y = 160, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_LINK_PLAY_DOOR },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sBossRushManticoreEntities[] = {
    { .x = 8, .y = 160, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ONE_WAY_BOSS_DOOR, .spawnParam0 = 0x3 },
    { .x = 240, .y = 192, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MANTICORE, .spawnParam0 = 0x1 },
    { .x = 504, .y = 160, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_LINK_PLAY_DOOR },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sBossRushGreatArmorEntities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x19 },
    { .x = 8, .y = 160, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ONE_WAY_BOSS_DOOR, .spawnParam0 = 0x3 },
    { .x = 256, .y = 176, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GREAT_ARMOR, .spawnParam0 = 0x1 },
    { .x = 504, .y = 160, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_LINK_PLAY_DOOR },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sBossRushManEaterEntities[] = {
    { .x = 8, .y = 160, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ONE_WAY_BOSS_DOOR, .spawnParam0 = 0x3 },
    { .x = 256, .y = 144, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_MAN_EATER, .spawnParam0 = 0x1 },
    { .x = 504, .y = 160, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_LINK_PLAY_DOOR },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sBossRushBigGolemEntities[] = {
    { .x = 8, .y = 160, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ONE_WAY_BOSS_DOOR, .spawnParam0 = 0x3 },
    { .x = 240, .y = 176, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BIG_GOLEM, .spawnParam0 = 0x1 },
    { .x = 504, .y = 160, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_LINK_PLAY_DOOR },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sBossRushHeadhunterEntities[] = {
    { .x = 88, .y = 160, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ONE_WAY_BOSS_DOOR, .spawnParam0 = 0x3 },
    { .x = 256, .y = 128, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_HEADHUNTER },
    { .x = 424, .y = 160, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_LINK_PLAY_DOOR },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sBossRushDeathEntities[] = {
    { .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x1a },
    { .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ROOM_EFFECT, .flags = 0x1, .spawnParam0 = 0x1, .spawnParam1 = 0x1b },
    { .x = 8, .y = 160, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ONE_WAY_BOSS_DOOR, .spawnParam0 = 0x3 },
    { .x = 144, .y = 128, .spawnIndex = 3, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_DEATH },
    { .x = 504, .y = 160, .spawnIndex = 4, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_LINK_PLAY_DOOR },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sBossRushLegionEntities[] = {
    { .x = 56, .y = 416, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ONE_WAY_BOSS_DOOR, .spawnParam0 = 0x3 },
    { .x = 256, .y = 256, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_LEGION },
    { .x = 456, .y = 416, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_LINK_PLAY_DOOR },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sBossRushBaloreEntities[] = {
    { .x = 8, .y = 160, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ONE_WAY_BOSS_DOOR, .spawnParam0 = 0x3 },
    { .x = 256, .y = 128, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_BALORE },
    { .x = 504, .y = 160, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_LINK_PLAY_DOOR },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sBossRushGrahamEntities[] = {
    { .x = 8, .y = 160, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ONE_WAY_BOSS_DOOR, .spawnParam0 = 0x3 },
    { .x = 256, .y = 191, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_ENEMY, .entityId = ENEMY_ID_GRAHAM },
    { .x = 232, .y = 160, .spawnIndex = 2, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_LINK_PLAY_DOOR },
    ROOM_ENTITY_LIST_END,
};

struct RoomEntityRecord sBossRushResultRoomEntities[] = {
    { .x = 8, .y = 160, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_ONE_WAY_BOSS_DOOR, .spawnParam0 = 0x3 },
    { .x = 200, .y = 120, .spawnIndex = 1, .kind = ROOM_ENTITY_KIND_OBJECT, .entityId = OBJECT_ID_BOSS_RUSH_RESULT },
    ROOM_ENTITY_LIST_END,
};
