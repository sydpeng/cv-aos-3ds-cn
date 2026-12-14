#include <assert.h>
#include <stddef.h>
#include "room_bg.h"

static struct EwramData world;
struct EwramData *gEwramData = &world;
static int scrollCalls, setupCalls;
static struct RoomBgDimensions dims = {3, 2};

u16 BgLayer_GetInitialScrollX(u16 camera, u8 mode, u8 cells, u16 pixels)
{
    assert(camera == 250 && mode == 8 && cells == 3 && pixels == 768);
    ++scrollCalls;
    return 123;
}

u16 BgLayer_GetInitialScrollY(u16 camera, u8 mode, u8 cells, u16 pixels)
{
    assert(camera == 70 && mode == 8 && cells == 2 && pixels == 512);
    ++scrollCalls;
    return 45;
}

void BgMap_Setup(s32 index, struct BgMapMetadata *map, u16 x, u16 y)
{
    if (index == 1) {
        assert(!map && x == 0 && y == 0);
        return;
    }
    assert(index == 3);
    if (setupCalls == 1)
        assert(map == NULL && x == 0 && y == 0);
    else
        assert((void *)map == &dims && x == 123 && y == 45);
    ++setupCalls;
}

int main(void)
{
    assert(Room_ClampCamera(0, 0) == 0);
    assert(Room_ClampCamera(512, 0) == 0);
    assert(Room_ClampCamera(255, 1) == 255);
    assert(Room_ClampCamera(768, 3) == 512);
    struct RoomBgLayerDefinition layer = {
        .scrollMode = 8, .pixelWidth = 768, .pixelHeight = 512, .dimensions = &dims
    };
    Room_SetupBgMap(3, &layer, 250, 70);
    layer.dimensions = NULL;
    Room_SetupBgMap(3, &layer, 250, 70);
    assert(scrollCalls == 2 && setupCalls == 2);
    Room_SetupBgMap(1, &layer, 0, 0);
    struct BgMapMetadata *empty = world.bgInfo[1].pBgMetadata;
    assert(empty && empty->widthCells == 1 && empty->heightCells == 1 && !empty->collisionData);
    layer.dimensions = &dims;
    Room_SetupBgMap(3, &layer, 250, 70);
    assert(scrollCalls == 4 && setupCalls == 3);
    return 0;
}
