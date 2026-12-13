#include "soul_menu.h"
#include "constants/soul_types.h"

/* 能力魂使用 abilitySoulInventory 和 abilityFlags，没有装备历史列表。 */
static u8 *SoulList_Get(s32 kind)
{
    struct PlayerStatus *player = &gEwramData->playerStatus;
    switch (kind)
    {
        case SOUL_TYPE_RED: return player->redSoulList;
        case SOUL_TYPE_BLUE: return player->blueSoulList;
        case SOUL_TYPE_YELLOW: return player->yellowSoulList;
        default: return NULL;
    }
}

void SoulList_Insert(s32 kind, s32 soul)
{
    u8 *list = SoulList_Get(kind);
    if (list == NULL)
        return;

    /* 列表从 1 编号，0xFF 表示空位。已满时替换末项。 */
    soul++;
    for (s32 i = 0; i < 4; i++)
        if (list[i] == soul)
            return;
    for (s32 i = 0; i < 3; i++)
    {
        if (list[i] == 0xFF)
        {
            list[i] = soul;
            return;
        }
    }
    list[3] = soul;
}

void SoulList_WriteValue(s32 kind, s32 value)
{
    u8 *list = SoulList_Get(kind);
    if (list == NULL)
        return;
    list[0] = value;
    if ((u8)value == 0)
        list[1] = list[2] = list[3] = 0;
}
