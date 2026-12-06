#ifndef CASTLE_MAP_CONSTANTS_H
#define CASTLE_MAP_CONSTANTS_H

/*
 * Castle map (src/data/castle_map.c). One cell is one screen of a room;
 * cells are stored row by row, index (y << 6) + x.
 */
#define MAP_WIDTH  64
#define MAP_HEIGHT 47

/* sMapCellRoomInfo: room of each cell (number in its area list) and flags. */
#define MAP_CELL(area, room) (((area) << 6) | (room)) /* area: AREA_* */
#define MAP_CELL_ROOM(cell)  ((cell) & 0x3F)
#define MAP_CELL_AREA(cell)  (((cell) >> 6) & 0xF)
#define MAP_CELL_WARP        0x4000 /* warp room (GetWarpRoomFlagFromMapPosition) */
#define MAP_CELL_SAVE        0x8000 /* save room (GetSaveRoomFlagFromMapPosition) */
#define MAP_CELL_EMPTY       0xFFFF /* no room */

/* sMapCellEdges: one nibble per cell (high nibble = even x), bits 2-3 the top
 * edge, bits 0-1 the left edge, drawn by MapScreen_DrawCellTopEdge/LeftEdge. */
#define MAP_EDGE_OPEN           0 /* same room on both sides */
#define MAP_EDGE_BREAKABLE_WALL 1 /* wall until broken, then a door (sBreakableWallMapEdges) */
#define MAP_EDGE_DOOR           2
#define MAP_EDGE_WALL           3
#define MAP_EDGES(top, left) (((top) << 2) | (left))

/* sBreakableWallMapEdges: entry N is the map edge of the breakable wall whose
 * game flag is N (FLAG_BROKEN_WALL_*, set by BreakableBlock / CrumblingWall):
 * the top or the left edge of a cell; GameFlag_FindMapCoordinate looks the
 * left ones up as -y. */
#define MAP_BREAKABLE_WALL_TOP(x, y)  { (x), (y) }
#define MAP_BREAKABLE_WALL_LEFT(x, y) { (x), -(y) }

/* Index of cell (x, y). */
#define MAP_CELL_INDEX(x, y) ((y) * MAP_WIDTH + (x))

#endif // CASTLE_MAP_CONSTANTS_H
