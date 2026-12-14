#include <assert.h>
#include "player_soma.h"
#include "player_entity.h"
#include "core.h"
#include "bg_and_collision.h"
#include "player_core.h"
#include "hitbox.h"
#include "math_anim.h"
#include "soul_inventory.h"
#include "palette.h"
#include "sound.h"
#include "data/data_0E0B68.h"
#include "data/data_118B48.h"
#include "player_physics.h"

static struct EwramData world;
struct EwramData *gEwramData = &world;
struct IwramData gIwramData;

s16 GetEntityRoomXPositionInteger(struct EwramData_EntityData *e)
{
    return e->posX.part16.integer;
}

s16 GetEntityRoomYPositionInteger(struct EwramData_EntityData *e)
{
    return e->posY.part16.integer;
}

s32 HitBox_GetBoxes(struct SpriteBox *attack, struct SpriteBox *body, struct EwramData_EntityData *e)
{
    (void)attack;
    (void)e;
    *body = (struct SpriteBox){ .x = -24, .width = 48, .height = 16 };
    return 1;
}

int main(void)
{
    struct PlayerState *p = &world.playerState;
    for (int i = 0; i < 8; ++i) {
        struct EwramData_EntityData *boat = &world.entityData[i];
        boat->posX.part16.integer = 1056 + 240 * i;
        boat->posY.part16.integer = 144;
        boat->velX.whole = (i + 1) * 1024;
        Player_QueueEntity(boat, 3);
    }
    assert(p->collisionQueueCount == 7);
    assert(PlatformFloor(1296, 144, 99) == -1);
    assert(p->standingPlatform == &world.entityData[1]);
    assert(PlatformVelocityX() == 2048);
    assert(p->collisionQueueFlags[0] == 3);
    assert(PlatformFloor(2496, 144, 99) == -1);
    assert(p->standingPlatform == &world.entityData[6]);
    assert(PlatformFloor(2736, 144, 99) == 99);
    return 0;
}
