#include <stddef.h>
#include <assert.h>
#include "entity_common.h"
#include "sprite_slot.h"

static struct EwramData world;
struct EwramData *gEwramData = &world;

int main(void)
{
    struct EwramData_EntityData *player = world.entityData;
    size_t slots = sizeof(world.entityData) / sizeof(*player);
    assert(Target_IsValidEntity(player));
    assert(Target_IsValidEntity(player + slots - 1));
    assert(!Target_IsValidEntity(player + slots));
    assert(!Target_IsValidEntity(NULL));
    assert(!Target_IsValidEntity((void *)((char *)player + 1)));

    struct SpriteFrame frames[] = {{.boxCount = 1}, {.boxCount = 2}, {.boxCount = 0}};
    struct SpriteSheet sheet = {.frameCount = 3, .frames = frames};
    struct AnimScript script = {.stepCount = 6, .type = 1};
    player->animScript = &script;
    world.spriteSlots[player->spriteSlot].sheet = &sheet;
    assert(SpriteSlot_GetMaxBoxCount(&player->spriteSlot) == 2);
    sheet.frameCount = 0;
    assert(SpriteSlot_GetMaxBoxCount(&player->spriteSlot) == 0);
    return 0;
}
