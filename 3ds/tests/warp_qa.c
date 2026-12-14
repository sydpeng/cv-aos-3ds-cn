#include <stdio.h>
#include <string.h>
#include "aos_memory.h"
#include "save_store.h"
#include "bg_and_collision.h"
#include "constants/areas.h"
#include "constants/main.h"
#include "doors.h"
#include "player_soma.h"

/* Keep display order identical to sWarpRoomEntries and the activation bits. */
static const char *const rooms[] = {
    "1 Castle Corridor", "2 Dance Hall", "3 Inner Quarters", "4 Top Floor",
    "5 Clock Tower", "6 Chapel", "7 Underground Reservoir", "8 The Arena"
};
enum { ROOM_COUNT = sizeof(rooms) / sizeof(rooms[0]) };
static int lastRoom, lastTarget;

int SaveStore_Load(void)
{
    memset(gSram, 0, sizeof(gSram));
    return 0;
}

int SaveStore_Commit(void)
{
    return 0;
}

s32 __wrap_GameModeResetUpdate(void)
{
    struct GameState *g = &gEwramData->gameState;
    g->language = 1;
    g->systemFlags |= 2;
    Player_InitNewGameIfNeeded();
    g->currentArea = AREA_CORRIDOR;
    g->currentRoom = 1;
    g->savedCameraX = g->savedCameraY = 0;
    g->savedPlayerX = 120;
    g->savedPlayerY = 128;
    g->roomData = GetRoomPointer(g->currentArea, g->currentRoom);
    g->activatedWarpFlags[0] = (1u << ROOM_COUNT) - 1;
    for (int i = 0; i < ROOM_COUNT; ++i) {
        const struct WarpRoomEntry *warp = Warp_GetRoomEntry(i);
        struct MapCellBits *cell = &g->mapCells[warp->mapX >> 5][warp->mapY];
        u32 bit = 1u << (warp->mapX & 31);
        cell->visited |= bit;
        cell->visitedThisRun |= bit;
    }
    lastRoom = lastTarget = -2;
    printf("\x1b[2J\x1b[8;1H  PROFILE 26  /  WARP TEST\n"
           "  All 8 active  |  Saves disabled\n"
           "\x1b[14;1H  UP         Open at gate\n"
           "  D-Pad      Select destination\n"
           "  A          Warp\n"
           "  B          Cancel\n");
    return GAME_MODE_IN_GAME;
}

extern s32 __real_GameModeInGameUpdate(void);

s32 __wrap_GameModeInGameUpdate(void)
{
    s32 result = __real_GameModeInGameUpdate();
    struct GameState *g = &gEwramData->gameState;
    int room = Warp_FindRoomIndex(g->roomMapXPos, g->roomMapYPos);
    int target = g->subMode == 7 && g->subModeStep == 2 ? g->selectedWarpIndex : -1;
    if (room != lastRoom || target != lastTarget) {
        printf("\x1b[11;1H  Room    %-26s\n  Target  %-26s",
               (unsigned)room < ROOM_COUNT ? rooms[room] : "-",
               (unsigned)target < ROOM_COUNT ? rooms[target] : "-");
        lastRoom = room;
        lastTarget = target;
    }
    return result;
}
