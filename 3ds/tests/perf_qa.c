#include <stdio.h>
#include <string.h>
#include "aos_memory.h"
#include "bg_and_collision.h"
#include "constants/areas.h"
#include "constants/main.h"
#include "gba/keys.h"
#include "player_core.h"
#include "player_level.h"
#include "player_soma.h"
#include "save_store.h"
#include "soul_inventory.h"

#ifdef AOS_STEREO
#include "stereo.h"
#include "../frontend/audio_3ds.h"
#define PROFILE "35"
static unsigned stereo_frames, max_depth, max_eighths, fractional;
static float max_slider, raw_max;
static unsigned empty_start;
void PerfQA_Slider(float raw)
{
    if (raw > raw_max) raw_max = raw;
}
#else
#define PROFILE "28"
#endif
#define LOG_PATH "sdmc:/aos_profile" PROFILE ".log"

typedef struct EwramData_EntityData Entity;
extern void EnemyBelmontUpdate(Entity *);
extern int __real_lifecycle_read_keys(void);

enum { JULIUS, WATER, ROOMS, COUNT };
static const struct {
    const char *name;
    int area, room, cameraX, x, y, frames;
} routes[] = {
    {"Julius", AREA_GARDEN, 6, 256, 192, 128, 1800},
    {"Water", AREA_RESERVOIR, 1, 256, 128, 92, 1200},
    {"Rooms", AREA_CORRIDOR, 22, 0, 95, 128, 10800},
};
static int scene, frame, running, lastRoom, entered, failed, finished;
static struct {
    unsigned n, slow, long_frames, hits, changes, red, blue, dual, attacks, water, worst;
    u64 total, work, peak, maxWork;
} stats;

int SaveStore_Load(void)
{
    memset(gSram, 0, sizeof(gSram));
    return 0;
}

int SaveStore_Commit(void) { return 0; }
void BossQA_RecordHit(s32 damage) { ++stats.hits; }

s32 __wrap_GameModeResetUpdate(void)
{
    struct GameState *g = &gEwramData->gameState;
    if (scene >= COUNT) return GAME_MODE_SAME_MODE;
    memset(&stats, 0, sizeof(stats));
    frame = entered = 0;
#ifdef AOS_STEREO
    stereo_frames = max_depth = max_eighths = fractional = 0;
    max_slider = raw_max = 0;
    empty_start = audio_empty_queues();
#endif
    lastRoom = routes[scene].room;
    g->language = 1;
    g->systemFlags |= 2;
    Player_InitNewGameIfNeeded();
    Player_SetLevel(30);
    SoulInventory_AddAmountToSoulTotal(0, 43, 1);
    SoulInventory_AddAmountToSoulTotal(1, 3, 1);
    Player_EquipSoulsAndRestore(44, 4, 0);
    g->currentArea = routes[scene].area;
    g->currentRoom = lastRoom;
    g->savedCameraX = routes[scene].cameraX;
    g->savedCameraY = 0;
    g->savedPlayerX = routes[scene].x;
    g->savedPlayerY = routes[scene].y;
    g->roomData = GetRoomPointer(g->currentArea, g->currentRoom);
    printf("\x1b[8;1HPROFILE " PROFILE "  Auto %d/3  %-8s\nHP/MP protected   Game saves OFF\nB + SELECT to abort\n", scene + 1, routes[scene].name);
    running = 1;
    return GAME_MODE_IN_GAME;
}

/* 仅在采样结束后追加汇总，避免写卡时间进入下一场景。 */
void PerfQA_Frame(u64 total, u64 work, u32 scale)
{
    if (!running || !frame) return;
    ++stats.n;
#ifdef AOS_STEREO
    unsigned depth = stereo_active_depth();
    unsigned eighths = stereo_active_eighths();
    fractional += (eighths % 8) != 0;
    float slider = stereo_slider_sample();
    if (slider > max_slider) max_slider = slider;
    if (eighths > max_eighths) max_eighths = eighths;
    stereo_frames += depth != 0;
    if (depth > max_depth) max_depth = depth;
#endif
    stats.total += total;
    stats.work += work;
    if (total > stats.peak) stats.peak = total;
    if (work > stats.maxWork) {
        stats.maxWork = work;
        stats.worst = frame;
    }
    if (work * 10 > 167ULL * scale) ++stats.slow;
    if (total > 25ULL * scale) ++stats.long_frames;
    if (frame % 600 == 0)
        printf("\x1b[11;1HFrames %d / %d       ", frame, routes[scene].frames);
    if (frame < routes[scene].frames) return;
    running = 0;
    double fps = 1000.0 * scale * stats.n / stats.total;
    char row[416];
    snprintf(row, sizeof(row), "%s frames=%u fps=%.2f work=%.2f maxWork=%.2f peak=%.2f slow=%u worst=%u hits=%u changes=%u dual=%u attacks=%u water=%u room=%d red=%u blue=%u\n",
             routes[scene].name, stats.n, fps, (double)stats.work / scale / stats.n,
             (double)stats.maxWork / scale, (double)stats.peak / scale, stats.slow, stats.worst,
             stats.hits, stats.changes, stats.dual, stats.attacks, stats.water, lastRoom, stats.red, stats.blue);
#ifdef AOS_STEREO
    size_t end = strlen(row) - 1;
    snprintf(row + end, sizeof(row) - end, " stereo=%u depth=%u sliderMax=%.4f farPx=%.3f fractional=%u ndsp=%d dropped=%u audioFaults=%u rawMax=%.4f long25=%u emptyQ=%u\n",
             stereo_frames, max_depth, max_slider, max_eighths / 8.0, fractional,
             audio_ready(), audio_dropped(), audio_faults(), raw_max, stats.long_frames,
             audio_empty_queues() - empty_start);
#endif
    FILE *file = fopen(LOG_PATH, "a");
    if (file) {
        if (fputs(row, file) < 0) failed = 1;
        if (fclose(file)) failed = 1;
    } else failed = 1;
    printf("\x1b[%d;1H%-7s %.2f FPS  Work>16.7 %u/%u\n", 12 + scene, routes[scene].name, fps, stats.slow, stats.n);
    if (++scene == COUNT)
        printf("\x1b[16;1H%s\nA: Exit   Auto-exit in 10s", failed ? "Log write failed" : "Done: " LOG_PATH);
}

int __wrap_lifecycle_read_keys(void)
{
    int keys = __real_lifecycle_read_keys();
    if (keys < 0 || (keys & (KEY_B | KEY_SELECT)) == (KEY_B | KEY_SELECT)) return -1;
    if (scene == COUNT) return (keys & KEY_A) || ++finished >= 600 ? -1 : 0;
    if (!running) return scene ? KEY_START | KEY_SELECT : 0;
    struct GameState *g = &gEwramData->gameState;
    Entity *p = gEwramData->playerState.player;
    if (!p || !g->currentRoomDefinition) return 0;
    ++frame;
    int x = (s16)p->posX.part16.integer;
    gEwramData->playerStatus.currentMP = gEwramData->playerStatus.maxMP;
    int blue = 0;
    for (int i = 0; i < 8; ++i)
        blue |= gEwramData->playerState.activeBlueSoulEntities[i] != NULL;
    int dual = blue && gEwramData->playerState.nbrActiveRedSoulEntities;
    stats.red += gEwramData->playerState.nbrActiveRedSoulEntities != 0;
    stats.blue += blue;
    stats.dual += dual;
    if (scene == JULIUS) {
        int dir = KEY_LEFT;
        for (unsigned i = 0; i < sizeof(gEwramData->entityData) / sizeof(Entity); ++i) {
            Entity *e = &gEwramData->entityData[i];
            if (e->updateFunc != EnemyBelmontUpdate || e->state < 2 || e->state > 11) continue;
            int dx = (s16)e->posX.part16.integer - x;
            dir = dx < -24 ? KEY_LEFT : dx > 24 ? KEY_RIGHT : 0;
            stats.attacks += e->state >= 4 && e->state <= 7;
            return dir | (frame % 32 < 3 ? KEY_B : 0);
        }
        return dir | (frame % 10 < 3 ? KEY_A : 0);
    }
    int cast = KEY_R | (frame % 40 < 3 ? KEY_UP | KEY_B : 0);
    if (scene == WATER) {
        /* Reservoir 01 的 BG2 水面混色，排除黑屏和切换窗口。 */
        if (dual && *(volatile u16 *)(gRegBase + 0x50) == 0x1A44) ++stats.water;
        if (frame < 80) return 0;
        return cast | (frame % 100 < 20 ? KEY_A : 0) | (frame % 360 < 180 ? KEY_RIGHT : KEY_LEFT);
    }
    int room = g->currentRoomDefinition == GetRoomPointer(AREA_CORRIDOR, 22) ? 22 :
               g->currentRoomDefinition == GetRoomPointer(AREA_CORRIDOR, 20) ? 20 : -1;
    if (room != lastRoom) {
        if (room >= 0 && lastRoom >= 0) ++stats.changes;
        lastRoom = room;
        entered = frame;
    }
    int age = frame - entered;
    if (room == 20) return age < 32 ? 0 : KEY_RIGHT;
    if (age < 80) return KEY_RIGHT;
    if (age < 240) return cast;
    return KEY_LEFT;
}
