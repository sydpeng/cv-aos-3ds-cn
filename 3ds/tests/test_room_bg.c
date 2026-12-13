#include <assert.h>
#include <stddef.h>
#include "room_bg.h"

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
    assert(index == 3);
    if (setupCalls == 1)
        assert(map == NULL && x == 0 && y == 0);
    else
        assert((void *)map == &dims && x == 123 && y == 45);
    ++setupCalls;
}

int main(void)
{
    struct RoomBgLayerDefinition layer = {
        .scrollMode = 8, .pixelWidth = 768, .pixelHeight = 512, .dimensions = &dims
    };
    Room_SetupBgMap(3, &layer, 250, 70);
    layer.dimensions = NULL;
    Room_SetupBgMap(3, &layer, 250, 70);
    assert(scrollCalls == 2 && setupCalls == 2);
    layer.dimensions = &dims;
    Room_SetupBgMap(3, &layer, 250, 70);
    assert(scrollCalls == 4 && setupCalls == 3);
    return 0;
}
