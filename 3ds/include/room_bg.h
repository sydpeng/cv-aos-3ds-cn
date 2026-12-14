#ifndef ROOM_BG_H
#define ROOM_BG_H

#include "bg_effects.h"
#include "math_anim.h"

/* 剧情空层没有地图尺寸，镜头固定在原点。 */
static inline u16 Room_ClampCamera(u16 position, u8 cells)
{
    if (!cells) return 0;
    return (position >> 8) >= cells ? (cells - 1) << 8 : position;
}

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
    /* 结局脚本稍后才装入实际背景。此前实体生成、滚动和碰撞仍查询 BG1。 */
    if (index == 1 && !dims)
    {
        static struct BgMapMetadata emptyRoom = { .widthCells = 1, .heightCells = 1 };
        gEwramData->bgInfo[1].pBgMetadata = &emptyRoom;
    }
}

#endif
