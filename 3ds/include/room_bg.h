#ifndef ROOM_BG_H
#define ROOM_BG_H

#include "bg_effects.h"
#include "math_anim.h"

static inline void Room_SetupBgMap(s32 index, const struct RoomBgLayerDefinition *layer,
                                   u16 cameraX, u16 cameraY)
{
    struct RoomBgDimensions *dims = layer->dimensions;
    u16 x = 0, y = 0;

    /* 空层没有尺寸。仍调用 BgMap_Setup 清除上一房间的地图指针、位置和速度。 */
    if (dims != NULL)
    {
        x = BgLayer_GetInitialScrollX(cameraX, layer->scrollMode, dims->widthCells, layer->pixelWidth);
        y = BgLayer_GetInitialScrollY(cameraY, layer->scrollMode, dims->heightCells, layer->pixelHeight);
    }
    BgMap_Setup(index, (struct BgMapMetadata *)dims, x, y);
}

#endif
