#ifndef DATA_ROOMS_H
#define DATA_ROOMS_H

/*
 * Room definitions (src/data/room_tables.c, rooms_*.c) used by the code.
 * sCorridor10 = room 10 of the Castle Corridor, see include/constants/areas.h.
 */

#include "types.h"
#include "structs/ewram.h"

/* Rooms whose entry plays the transition effect; NULL-terminated. */
extern struct RoomDefinition *sTransitionRooms[];
/* Room list of each area, indexed by AREA_* and room number (GetRoomPointer). */
extern struct RoomDefinition **sAreaRoomTables[];

extern struct RoomDefinition sCorridor00;
extern struct RoomDefinition sCorridor01;
extern struct RoomDefinition sCorridor03;
extern struct RoomDefinition sCorridor07;
extern struct RoomDefinition sCorridor25;
extern struct RoomDefinition sChapel14;
extern struct RoomDefinition sStudy12;
extern struct RoomDefinition sStudy14;
extern struct RoomDefinition sStudy15;
extern struct RoomDefinition sDanceHall18;
extern struct RoomDefinition sChronomageDestinationRoom;
extern struct RoomDefinition sQuarters06;
extern struct RoomDefinition sQuarters20;
extern struct RoomDefinition sGarden07;
extern struct RoomDefinition sChaoticRealmPortalDestinationRoom0;
extern struct RoomDefinition sClockTower05;
extern struct RoomDefinition sClockTower12;
extern struct RoomDefinition sClockTower31;
extern struct RoomDefinition sClockTower34;
extern struct RoomDefinition sReservoir10;
extern struct RoomDefinition sReservoir12;
extern struct RoomDefinition sReservoir36;
extern struct RoomDefinition sArena00;
extern struct RoomDefinition sArena05;
extern struct RoomDefinition sTopFloor04;
extern struct RoomDefinition sTopFloor11;
extern struct RoomDefinition sTopFloor22;
extern struct RoomDefinition sRealm13;
extern struct RoomDefinition sRealm20;
extern struct RoomDefinition sChaosDestinationRoom;
extern struct RoomDefinition sRealm30;
extern struct RoomDefinition sChaoticRealmPortalDestinationRoom1;
extern struct RoomDefinition sRealm40;
extern struct RoomDefinition sChaosFightDeathRoom;
extern struct RoomDefinition sDebugEventMenuRoom2;
extern struct RoomDefinition sDebugTestMenuRoom;
extern struct RoomDefinition sBossRushMenuRoom;
extern struct RoomDefinition sBossRushResultRoom;
extern struct RoomDefinition sEndingRoomDefinition;

#endif // DATA_ROOMS_H
