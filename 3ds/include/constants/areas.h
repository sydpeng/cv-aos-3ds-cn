#ifndef AREAS_CONSTANTS_H
#define AREAS_CONSTANTS_H

/*
 * Castle areas: index into sAreaRoomTables (GetRoomPointer), the map area of
 * a cell (GetAreaFromMapPosition) and the name banner (sAreaNameGfx). The
 * full names are the ones on the banners; the room data uses the short form
 * (sCorridor10 = room 10 of the Castle Corridor, file rooms_corridor.c).
 */
#define AREA_CORRIDOR    0  /* Castle Corridor */
#define AREA_CHAPEL      1  /* Chapel */
#define AREA_STUDY       2  /* Study */
#define AREA_DANCE_HALL  3  /* Dance Hall */
#define AREA_QUARTERS    4  /* Inner Quarters */
#define AREA_GARDEN      5  /* Floating Garden */
#define AREA_CLOCK_TOWER 6  /* Clock Tower */
#define AREA_RESERVOIR   7  /* Underground Reservoir */
#define AREA_ARENA       8  /* The Arena */
#define AREA_TOP_FLOOR   9  /* Top Floor */
#define AREA_FORBIDDEN   10 /* Forbidden Area */
#define AREA_REALM       11 /* Chaotic Realm */
#define AREA_COUNT       12
/* Name banner only: shown for room 13 of AREA_RESERVOIR, no room list. */
#define AREA_CEMETERY    12 /* Underground Cemetery */

#endif // AREAS_CONSTANTS_H
