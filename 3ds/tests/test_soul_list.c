#include <assert.h>
#include <string.h>
#include "soul_menu.h"
#include "soul_inventory.h"
#include "constants/soul_types.h"

static struct EwramData world;
struct EwramData *gEwramData = &world;

int main(void)
{
    struct PlayerStatus *p = &world.playerStatus;
    u8 *lists[] = {p->redSoulList, p->blueSoulList, p->yellowSoulList};
    for (int k = 0; k < 3; ++k)
        memset(lists[k], 0xFF, 4);
    /* Creaking Skull 的蓝魂编号为 14，库存和拾取使用从 0 开始的索引。 */
    const int skull = 14;
    SoulInventory_AddAmountToSoulTotal(SOUL_TYPE_BLUE, skull - 1, 1);
    SoulList_Insert(SOUL_TYPE_BLUE, skull - 1);
    assert(SoulInventory_GetSoulTotal(SOUL_TYPE_BLUE, skull - 1) == 1);
    assert(SoulInventory_GetSoulTotal(SOUL_TYPE_BLUE, skull - 2) == 0);
    assert(p->blueSoulList[0] == skull && p->blueSoulList[1] == 0xFF);
    assert(p->redSoulList[0] == 0xFF && p->yellowSoulList[0] == 0xFF);
    memset(p->blueSoulList, 0xFF, 4);

    for (int k = 0; k < 3; ++k)
    {
        u8 *list = lists[k];
        SoulList_Insert(k, 0);
        SoulList_Insert(k, 0);
        assert(list[0] == 1 && list[1] == 0xFF);
        for (int i = 1; i <= 4; ++i)
            SoulList_Insert(k, i);
        assert(memcmp(list, (u8[]){1, 2, 3, 5}, 4) == 0);
        SoulList_WriteValue(k, 8);
        assert(memcmp(list, (u8[]){8, 2, 3, 5}, 4) == 0);
        SoulList_WriteValue(k, 0);
        assert(memcmp(list, (u8[]){0, 0, 0, 0}, 4) == 0);
    }
    /* 模拟能力魂入库后调用列表函数，玩家状态必须保持不变。 */
    p->abilitySoulInventory[0] = 1;
    p->abilityFlags[0] = 1;
    struct PlayerStatus before;
    memcpy(&before, p, sizeof(before));
    for (int k = -1; k <= 8; ++k)
    {
        if (k >= SOUL_TYPE_RED && k < SOUL_TYPE_ABILITY)
            continue;
        SoulList_Insert(k, 0);
        SoulList_WriteValue(k, 9);
        assert(memcmp(&before, p, sizeof(before)) == 0);
    }
    memset(p, 0, sizeof(*p));
    p->armorInventory[44] = 0x50;
    world.gameState.collectedPickupFlags[157 >> 5] = 1u << (157 & 31);
    assert(sizeof(p->armorInventory) == 45);
    assert(sizeof(world.gameState.collectedPickupFlags) == 24);
    const int counts[] = {55, 24, 35, 6};
    for (int k = 0; k < 4; ++k)
    {
        assert(SoulInventory_GetSoulTotal(k, -1) == 0);
        for (int i = 0; i < counts[k]; ++i)
        {
            assert(SoulInventory_GetSoulTotal(k, i) == 0);
            SoulInventory_AddAmountToSoulTotal(k, i, 1);
            assert(SoulInventory_GetSoulTotal(k, i) == 1);
        }
        SoulInventory_AddAmountToSoulTotal(k, counts[k], 1);
        assert(SoulInventory_GetSoulTotal(k, counts[k]) == 0);
    }
    assert(p->armorInventory[44] == 0x50);
    return 0;
}
