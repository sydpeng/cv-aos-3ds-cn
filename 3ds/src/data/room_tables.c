/*
 * Room lists: rooms with a transition effect and the room list of each castle area.
 *
 * Room names use a short form of the area name (sCorridor10 = room 10 of the
 * Castle Corridor):
 *   sCorridorNN    Castle Corridor        AREA_CORRIDOR
 *   sChapelNN      Chapel                 AREA_CHAPEL
 *   sStudyNN       Study                  AREA_STUDY
 *   sDanceHallNN   Dance Hall             AREA_DANCE_HALL
 *   sQuartersNN    Inner Quarters         AREA_QUARTERS
 *   sGardenNN      Floating Garden        AREA_GARDEN
 *   sClockTowerNN  Clock Tower            AREA_CLOCK_TOWER
 *   sReservoirNN   Underground Reservoir  AREA_RESERVOIR
 *   sArenaNN       The Arena              AREA_ARENA
 *   sTopFloorNN    Top Floor              AREA_TOP_FLOOR
 *   sForbiddenNN   Forbidden Area         AREA_FORBIDDEN
 *   sRealmNN       Chaotic Realm          AREA_REALM
 *
 * Each room: BG layers, graphics and palette loads, transitions (looked up
 * by map cell, no terminator) and then the definition itself, in ROM order.
 * Generated from the ROM (0x0850e968-0x0850ef38). Zero fields are left out.
 */
#include "types.h"
#include "doors.h"
#include "structs/ewram.h"
#include "data/rooms.h"
#include "constants/enemy_ids.h"
#include "constants/areas.h"
#include "constants/item_categories.h"
#include "constants/item_ids.h"
#include "constants/room_entities.h"
#include "constants/soul_types.h"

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
extern struct RoomDefinition sChaosDestinationRoom;
extern struct RoomDefinition sChaoticRealmPortalDestinationRoom0;
extern struct RoomDefinition sChaoticRealmPortalDestinationRoom1;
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
extern struct RoomDefinition sChronomageDestinationRoom;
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
extern struct RoomDefinition sEndingRoomDefinition;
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
extern struct RoomDefinition sGarden00;
extern struct RoomDefinition sGarden01;
extern struct RoomDefinition sGarden02;
extern struct RoomDefinition sGarden03;
extern struct RoomDefinition sGarden04;
extern struct RoomDefinition sGarden05;
extern struct RoomDefinition sGarden06;
extern struct RoomDefinition sGarden07;
extern struct RoomDefinition sGarden08;
extern struct RoomDefinition sGarden09;
extern struct RoomDefinition sGarden10;
extern struct RoomDefinition sGarden11;
extern struct RoomDefinition sGarden12;
extern struct RoomDefinition sGarden13;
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
extern struct RoomDefinition sRealm00;
extern struct RoomDefinition sRealm01;
extern struct RoomDefinition sRealm02;
extern struct RoomDefinition sRealm03;
extern struct RoomDefinition sRealm04;
extern struct RoomDefinition sRealm05;
extern struct RoomDefinition sRealm06;
extern struct RoomDefinition sRealm07;
extern struct RoomDefinition sRealm08;
extern struct RoomDefinition sRealm09;
extern struct RoomDefinition sRealm10;
extern struct RoomDefinition sRealm11;
extern struct RoomDefinition sRealm12;
extern struct RoomDefinition sRealm13;
extern struct RoomDefinition sRealm14;
extern struct RoomDefinition sRealm15;
extern struct RoomDefinition sRealm16;
extern struct RoomDefinition sRealm17;
extern struct RoomDefinition sRealm18;
extern struct RoomDefinition sRealm19;
extern struct RoomDefinition sRealm20;
extern struct RoomDefinition sRealm21;
extern struct RoomDefinition sRealm24;
extern struct RoomDefinition sRealm25;
extern struct RoomDefinition sRealm26;
extern struct RoomDefinition sRealm27;
extern struct RoomDefinition sRealm28;
extern struct RoomDefinition sRealm29;
extern struct RoomDefinition sRealm30;
extern struct RoomDefinition sRealm31;
extern struct RoomDefinition sRealm33;
extern struct RoomDefinition sRealm34;
extern struct RoomDefinition sRealm35;
extern struct RoomDefinition sRealm36;
extern struct RoomDefinition sRealm37;
extern struct RoomDefinition sRealm38;
extern struct RoomDefinition sRealm39;
extern struct RoomDefinition sRealm40;
extern struct RoomDefinition sReservoir00;
extern struct RoomDefinition sReservoir01;
extern struct RoomDefinition sReservoir02;
extern struct RoomDefinition sReservoir03;
extern struct RoomDefinition sReservoir04;
extern struct RoomDefinition sReservoir05;
extern struct RoomDefinition sReservoir06;
extern struct RoomDefinition sReservoir07;
extern struct RoomDefinition sReservoir08;
extern struct RoomDefinition sReservoir09;
extern struct RoomDefinition sReservoir10;
extern struct RoomDefinition sReservoir11;
extern struct RoomDefinition sReservoir12;
extern struct RoomDefinition sReservoir13;
extern struct RoomDefinition sReservoir14;
extern struct RoomDefinition sReservoir15;
extern struct RoomDefinition sReservoir16;
extern struct RoomDefinition sReservoir17;
extern struct RoomDefinition sReservoir18;
extern struct RoomDefinition sReservoir19;
extern struct RoomDefinition sReservoir20;
extern struct RoomDefinition sReservoir21;
extern struct RoomDefinition sReservoir22;
extern struct RoomDefinition sReservoir23;
extern struct RoomDefinition sReservoir24;
extern struct RoomDefinition sReservoir25;
extern struct RoomDefinition sReservoir26;
extern struct RoomDefinition sReservoir27;
extern struct RoomDefinition sReservoir28;
extern struct RoomDefinition sReservoir29;
extern struct RoomDefinition sReservoir30;
extern struct RoomDefinition sReservoir31;
extern struct RoomDefinition sReservoir32;
extern struct RoomDefinition sReservoir33;
extern struct RoomDefinition sReservoir34;
extern struct RoomDefinition sReservoir35;
extern struct RoomDefinition sReservoir36;
extern struct RoomDefinition sReservoir37;
extern struct RoomDefinition sReservoir38;
extern struct RoomDefinition sReservoir39;
extern struct RoomDefinition sReservoir40;
extern struct RoomDefinition sReservoir41;
extern struct RoomDefinition sReservoir42;
extern struct RoomDefinition sReservoir43;
extern struct RoomDefinition sReservoir44;
extern struct RoomDefinition sReservoir45;
extern struct RoomDefinition sReservoir46;
extern struct RoomDefinition sReservoir47;
extern struct RoomDefinition sReservoir48;
extern struct RoomDefinition sReservoir49;
extern struct RoomDefinition sReservoir50;
extern struct RoomDefinition sReservoir51;
extern struct RoomDefinition sReservoir52;
extern struct RoomDefinition sReservoir53;
extern struct RoomDefinition sReservoir54;
extern struct RoomDefinition sReservoir55;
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

struct RoomDefinition *sTransitionRooms[] = {
    &sTopFloor24,
    &sClockTower34,
    &sQuarters15,
    &sCorridor29,
    &sDanceHall23,
    &sCorridor34,
    &sCorridor07,
    &sCorridor30,
    &sCorridor32,
    &sCorridor27,
    &sCorridor04,
    &sCorridor28,
    &sChapel13,
    &sStudy13,
    &sForbidden07,
    &sReservoir38,
    NULL,
};

/* Castle Corridor (AREA_CORRIDOR) */
struct RoomDefinition *sCorridorRooms[] = {
    &sCorridor00,  /* 0 */
    &sCorridor01,  /* 1 */
    &sCorridor02,  /* 2 */
    &sCorridor03,  /* 3 */
    &sCorridor04,  /* 4 */
    &sCorridor05,  /* 5 */
    &sCorridor06,  /* 6 */
    &sCorridor07,  /* 7 */
    &sCorridor08,  /* 8 */
    &sCorridor09,  /* 9 */
    &sCorridor10,  /* 10 */
    &sCorridor11,  /* 11 */
    &sCorridor12,  /* 12 */
    &sCorridor13,  /* 13 */
    &sCorridor14,  /* 14 */
    &sCorridor15,  /* 15 */
    &sCorridor16,  /* 16 */
    &sCorridor17,  /* 17 */
    &sCorridor18,  /* 18 */
    &sCorridor19,  /* 19 */
    &sCorridor20,  /* 20 */
    &sCorridor21,  /* 21 */
    &sCorridor22,  /* 22 */
    &sCorridor23,  /* 23 */
    &sCorridor24,  /* 24 */
    &sCorridor25,  /* 25 */
    &sCorridor26,  /* 26 */
    &sCorridor27,  /* 27 */
    &sCorridor28,  /* 28 */
    &sCorridor29,  /* 29 */
    &sCorridor30,  /* 30 */
    &sCorridor31,  /* 31 */
    &sCorridor32,  /* 32 */
    &sCorridor33,  /* 33 */
    &sCorridor34,  /* 34 */
    &sCorridor35,  /* 35 */
    &sCorridor36,  /* 36 */
    &sCorridor37,  /* 37 */
    &sCorridor38,  /* 38 */
    &sCorridor39,  /* 39 */
    &sCorridor40,  /* 40 */
    &sCorridor41,  /* 41 */
    &sCorridor42,  /* 42 */
    &sCorridor43,  /* 43 */
    &sCorridor44,  /* 44 */
};

/* Chapel (AREA_CHAPEL) */
struct RoomDefinition *sChapelRooms[] = {
    &sChapel00,  /* 0 */
    &sChapel01,  /* 1 */
    &sChapel02,  /* 2 */
    &sChapel03,  /* 3 */
    &sChapel04,  /* 4 */
    &sChapel05,  /* 5 */
    &sChapel06,  /* 6 */
    &sChapel07,  /* 7 */
    &sChapel08,  /* 8 */
    &sChapel09,  /* 9 */
    &sChapel10,  /* 10 */
    &sChapel11,  /* 11 */
    &sChapel12,  /* 12 */
    &sChapel13,  /* 13 */
    &sChapel14,  /* 14 */
    &sChapel15,  /* 15 */
    &sChapel16,  /* 16 */
};

/* Study (AREA_STUDY) */
struct RoomDefinition *sStudyRooms[] = {
    &sStudy00,  /* 0 */
    &sStudy01,  /* 1 */
    &sStudy02,  /* 2 */
    &sStudy03,  /* 3 */
    &sStudy04,  /* 4 */
    &sStudy05,  /* 5 */
    &sStudy06,  /* 6 */
    &sStudy07,  /* 7 */
    &sStudy08,  /* 8 */
    &sStudy09,  /* 9 */
    &sStudy10,  /* 10 */
    &sStudy11,  /* 11 */
    &sStudy12,  /* 12 */
    &sStudy13,  /* 13 */
    &sStudy14,  /* 14 */
    &sStudy15,  /* 15 */
    &sStudy16,  /* 16 */
    &sStudy17,  /* 17 */
    &sStudy18,  /* 18 */
    &sStudy19,  /* 19 */
    &sStudy20,  /* 20 */
    &sStudy21,  /* 21 */
};

/* Dance Hall (AREA_DANCE_HALL) */
struct RoomDefinition *sDanceHallRooms[] = {
    &sDanceHall00,  /* 0 */
    &sDanceHall01,  /* 1 */
    &sDanceHall02,  /* 2 */
    &sDanceHall03,  /* 3 */
    &sDanceHall04,  /* 4 */
    &sDanceHall05,  /* 5 */
    &sDanceHall06,  /* 6 */
    &sDanceHall07,  /* 7 */
    &sDanceHall08,  /* 8 */
    &sDanceHall09,  /* 9 */
    &sDanceHall10,  /* 10 */
    &sDanceHall11,  /* 11 */
    &sDanceHall12,  /* 12 */
    &sDanceHall13,  /* 13 */
    &sDanceHall14,  /* 14 */
    &sDanceHall15,  /* 15 */
    &sDanceHall16,  /* 16 */
    &sDanceHall17,  /* 17 */
    &sDanceHall18,  /* 18 */
    &sDanceHall19,  /* 19 */
    &sDanceHall20,  /* 20 */
    &sDanceHall21,  /* 21 */
    &sDanceHall22,  /* 22 */
    &sDanceHall23,  /* 23 */
    &sDanceHall24,  /* 24 */
    &sDanceHall25,  /* 25 */
    &sDanceHall26,  /* 26 */
    &sDanceHall27,  /* 27 */
    &sDanceHall28,  /* 28 */
};

/* Inner Quarters (AREA_QUARTERS) */
struct RoomDefinition *sQuartersRooms[] = {
    &sQuarters00,  /* 0 */
    &sQuarters01,  /* 1 */
    &sQuarters02,  /* 2 */
    &sQuarters03,  /* 3 */
    &sChronomageDestinationRoom,  /* 4 */
    &sQuarters05,  /* 5 */
    &sQuarters06,  /* 6 */
    &sQuarters07,  /* 7 */
    &sQuarters08,  /* 8 */
    &sQuarters09,  /* 9 */
    &sQuarters10,  /* 10 */
    &sQuarters11,  /* 11 */
    &sQuarters12,  /* 12 */
    &sQuarters13,  /* 13 */
    &sQuarters14,  /* 14 */
    &sQuarters15,  /* 15 */
    &sQuarters16,  /* 16 */
    &sQuarters17,  /* 17 */
    &sQuarters18,  /* 18 */
    &sQuarters19,  /* 19 */
    &sQuarters20,  /* 20 */
    &sQuarters21,  /* 21 */
};

/* Floating Garden (AREA_GARDEN) */
struct RoomDefinition *sGardenRooms[] = {
    &sGarden00,  /* 0 */
    &sGarden01,  /* 1 */
    &sGarden02,  /* 2 */
    &sGarden03,  /* 3 */
    &sGarden04,  /* 4 */
    &sGarden05,  /* 5 */
    &sGarden06,  /* 6 */
    &sGarden07,  /* 7 */
    &sGarden08,  /* 8 */
    &sGarden09,  /* 9 */
    &sGarden10,  /* 10 */
    &sGarden11,  /* 11 */
    &sGarden12,  /* 12 */
    &sGarden13,  /* 13 */
    &sChaoticRealmPortalDestinationRoom0,  /* 14 */
};

/* Clock Tower (AREA_CLOCK_TOWER) */
struct RoomDefinition *sClockTowerRooms[] = {
    &sClockTower00,  /* 0 */
    &sClockTower01,  /* 1 */
    &sClockTower02,  /* 2 */
    &sClockTower03,  /* 3 */
    &sClockTower04,  /* 4 */
    &sClockTower05,  /* 5 */
    &sClockTower06,  /* 6 */
    &sClockTower07,  /* 7 */
    &sClockTower08,  /* 8 */
    &sClockTower09,  /* 9 */
    &sClockTower10,  /* 10 */
    &sClockTower11,  /* 11 */
    &sClockTower12,  /* 12 */
    &sClockTower13,  /* 13 */
    &sClockTower14,  /* 14 */
    &sClockTower15,  /* 15 */
    &sClockTower16,  /* 16 */
    &sClockTower17,  /* 17 */
    &sClockTower18,  /* 18 */
    &sClockTower19,  /* 19 */
    &sClockTower20,  /* 20 */
    &sClockTower21,  /* 21 */
    &sClockTower22,  /* 22 */
    &sClockTower23,  /* 23 */
    &sClockTower24,  /* 24 */
    &sClockTower25,  /* 25 */
    &sClockTower26,  /* 26 */
    &sClockTower27,  /* 27 */
    &sClockTower28,  /* 28 */
    &sClockTower29,  /* 29 */
    &sClockTower30,  /* 30 */
    &sClockTower31,  /* 31 */
    &sClockTower32,  /* 32 */
    &sClockTower33,  /* 33 */
    &sClockTower34,  /* 34 */
};

/* Underground Reservoir (AREA_RESERVOIR) */
struct RoomDefinition *sReservoirRooms[] = {
    &sReservoir00,  /* 0 */
    &sReservoir01,  /* 1 */
    &sReservoir02,  /* 2 */
    &sReservoir03,  /* 3 */
    &sReservoir04,  /* 4 */
    &sReservoir05,  /* 5 */
    &sReservoir06,  /* 6 */
    &sReservoir07,  /* 7 */
    &sReservoir08,  /* 8 */
    &sReservoir09,  /* 9 */
    &sReservoir10,  /* 10 */
    &sReservoir11,  /* 11 */
    &sReservoir12,  /* 12 */
    &sReservoir13,  /* 13 */
    &sReservoir14,  /* 14 */
    &sReservoir15,  /* 15 */
    &sReservoir16,  /* 16 */
    &sReservoir17,  /* 17 */
    &sReservoir18,  /* 18 */
    &sReservoir19,  /* 19 */
    &sReservoir20,  /* 20 */
    &sReservoir21,  /* 21 */
    &sReservoir22,  /* 22 */
    &sReservoir23,  /* 23 */
    &sReservoir24,  /* 24 */
    &sReservoir25,  /* 25 */
    &sReservoir26,  /* 26 */
    &sReservoir27,  /* 27 */
    &sReservoir28,  /* 28 */
    &sReservoir29,  /* 29 */
    &sReservoir30,  /* 30 */
    &sReservoir31,  /* 31 */
    &sReservoir32,  /* 32 */
    &sReservoir33,  /* 33 */
    &sReservoir34,  /* 34 */
    &sReservoir35,  /* 35 */
    &sReservoir36,  /* 36 */
    &sReservoir37,  /* 37 */
    &sReservoir38,  /* 38 */
    &sReservoir39,  /* 39 */
    &sReservoir40,  /* 40 */
    &sReservoir41,  /* 41 */
    &sReservoir42,  /* 42 */
    &sReservoir43,  /* 43 */
    &sReservoir44,  /* 44 */
    &sReservoir45,  /* 45 */
    &sReservoir46,  /* 46 */
    &sReservoir47,  /* 47 */
    &sReservoir48,  /* 48 */
    &sReservoir49,  /* 49 */
    &sReservoir50,  /* 50 */
    &sReservoir51,  /* 51 */
    &sReservoir52,  /* 52 */
    &sReservoir53,  /* 53 */
    &sReservoir54,  /* 54 */
    &sReservoir55,  /* 55 */
};

/* The Arena (AREA_ARENA) */
struct RoomDefinition *sArenaRooms[] = {
    &sArena00,  /* 0 */
    &sArena01,  /* 1 */
    &sArena02,  /* 2 */
    &sArena03,  /* 3 */
    &sArena04,  /* 4 */
    &sArena05,  /* 5 */
    &sArena06,  /* 6 */
    &sArena07,  /* 7 */
    &sArena08,  /* 8 */
    &sArena09,  /* 9 */
    &sArena10,  /* 10 */
    &sArena11,  /* 11 */
    &sArena12,  /* 12 */
    &sArena13,  /* 13 */
    &sArena14,  /* 14 */
    &sArena15,  /* 15 */
    &sArena16,  /* 16 */
    &sArena17,  /* 17 */
    &sArena18,  /* 18 */
    &sArena19,  /* 19 */
    &sArena20,  /* 20 */
    &sArena21,  /* 21 */
    &sArena22,  /* 22 */
};

/* Top Floor (AREA_TOP_FLOOR) */
struct RoomDefinition *sTopFloorRooms[] = {
    &sTopFloor00,  /* 0 */
    &sTopFloor01,  /* 1 */
    &sTopFloor02,  /* 2 */
    &sTopFloor03,  /* 3 */
    &sTopFloor04,  /* 4 */
    &sTopFloor05,  /* 5 */
    &sTopFloor06,  /* 6 */
    &sTopFloor07,  /* 7 */
    &sTopFloor08,  /* 8 */
    &sTopFloor09,  /* 9 */
    &sTopFloor10,  /* 10 */
    &sTopFloor11,  /* 11 */
    &sTopFloor12,  /* 12 */
    &sTopFloor13,  /* 13 */
    &sTopFloor14,  /* 14 */
    &sTopFloor15,  /* 15 */
    &sTopFloor16,  /* 16 */
    &sTopFloor17,  /* 17 */
    &sTopFloor18,  /* 18 */
    &sTopFloor19,  /* 19 */
    &sTopFloor20,  /* 20 */
    &sTopFloor21,  /* 21 */
    &sTopFloor22,  /* 22 */
    &sTopFloor23,  /* 23 */
    &sTopFloor24,  /* 24 */
    &sTopFloor25,  /* 25 */
};

/* Forbidden Area (AREA_FORBIDDEN) */
struct RoomDefinition *sForbiddenRooms[] = {
    &sForbidden00,  /* 0 */
    &sForbidden01,  /* 1 */
    &sForbidden02,  /* 2 */
    &sForbidden03,  /* 3 */
    &sForbidden04,  /* 4 */
    &sForbidden05,  /* 5 */
    &sForbidden06,  /* 6 */
    &sForbidden07,  /* 7 */
    &sForbidden08,  /* 8 */
    &sForbidden09,  /* 9 */
    &sForbidden10,  /* 10 */
    &sForbidden11,  /* 11 */
};

/* Chaotic Realm (AREA_REALM) */
struct RoomDefinition *sRealmRooms[] = {
    &sRealm00,  /* 0 */
    &sRealm01,  /* 1 */
    &sRealm02,  /* 2 */
    &sRealm03,  /* 3 */
    &sRealm04,  /* 4 */
    &sRealm05,  /* 5 */
    &sRealm06,  /* 6 */
    &sRealm07,  /* 7 */
    &sRealm08,  /* 8 */
    &sRealm09,  /* 9 */
    &sRealm10,  /* 10 */
    &sRealm11,  /* 11 */
    &sRealm12,  /* 12 */
    &sRealm13,  /* 13 */
    &sRealm14,  /* 14 */
    &sRealm15,  /* 15 */
    &sRealm16,  /* 16 */
    &sRealm17,  /* 17 */
    &sRealm18,  /* 18 */
    &sRealm19,  /* 19 */
    &sRealm20,  /* 20 */
    &sRealm21,  /* 21 */
    &sChaosDestinationRoom,  /* 22 */
    &sEndingRoomDefinition,  /* 23 */
    &sRealm24,  /* 24 */
    &sRealm25,  /* 25 */
    &sRealm26,  /* 26 */
    &sRealm27,  /* 27 */
    &sRealm28,  /* 28 */
    &sRealm29,  /* 29 */
    &sRealm30,  /* 30 */
    &sRealm31,  /* 31 */
    &sChaoticRealmPortalDestinationRoom1,  /* 32 */
    &sRealm33,  /* 33 */
    &sRealm34,  /* 34 */
    &sRealm35,  /* 35 */
    &sRealm36,  /* 36 */
    &sRealm37,  /* 37 */
    &sRealm38,  /* 38 */
    &sRealm39,  /* 39 */
    &sRealm40,  /* 40 */
};

struct RoomDefinition **sAreaRoomTables[] = {
    [AREA_CORRIDOR] = sCorridorRooms,
    [AREA_CHAPEL] = sChapelRooms,
    [AREA_STUDY] = sStudyRooms,
    [AREA_DANCE_HALL] = sDanceHallRooms,
    [AREA_QUARTERS] = sQuartersRooms,
    [AREA_GARDEN] = sGardenRooms,
    [AREA_CLOCK_TOWER] = sClockTowerRooms,
    [AREA_RESERVOIR] = sReservoirRooms,
    [AREA_ARENA] = sArenaRooms,
    [AREA_TOP_FLOOR] = sTopFloorRooms,
    [AREA_FORBIDDEN] = sForbiddenRooms,
    [AREA_REALM] = sRealmRooms,
};

/* Preserve the saved warp bit order. Room_Load needs native pointers throughout. */
struct WarpRoomEntry sWarpRoomEntries[] = {
    { 2, 20, &sCorridor01 },
    { 4, 15, &sDanceHall17 },
    { 17, 12, &sQuarters21 },
    { 31, 11, &sTopFloor25 },
    { 39, 15, &sClockTower16 },
    { 42, 18, &sChapel12 },
    { 24, 29, &sReservoir40 },
    { 11, 28, &sArena22 },
    { 0, 0, NULL },
};
