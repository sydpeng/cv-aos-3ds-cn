/*
 * Warp room: update, gate parts, side lights and room objects 0x1F and 0x21.
 */
#include "warp_room.h"
#include "core.h"
#include "in_game.h"
#include "bg_effects.h"
#include "room_entities.h"
#include "map_screen.h"
#include "map_flags.h"
#include "music.h"
#include "sound.h"
#include "player_core.h"
#include "graphics.h"
#include "entity_util.h"
#include "gba/dma.h"
#include "structs/main.h"
#include "structs/ewram.h"
#include "gameplay.h"
#include "entity_common.h"
#include "hitbox.h"
#include "math_anim.h"
#include "oam.h"
#include "obj_gfx.h"
#include "palette.h"
#include "data/data_118B48.h"
#include "obj_palette.h"
#include "player_soma.h"
#include "entity_hit.h"
#include "constants/game_flags.h"
#include "constants/hit_flags.h"
#include "constants/songs.h"

void WarpRoom_UpdateGatePart(struct EwramData_EntityData *);
void WarpRoom_ResetGatePart(struct EwramData_EntityData *);
void WarpRoom_UpdateSideLight(struct EwramData_EntityData *);
u8 Crusher_LoadGraphics(struct EwramData_EntityData *entity);
void Crusher_OnPlayerContact(struct EwramData_EntityData *entity);
s32 WarpRoom_LoadGraphics(struct EwramData_EntityData *entity);

struct WarpLightPaletteStep
{
    u16 sourcePalette;
    u16 unk_2;
};

#ifndef AOS_PC
extern const struct WarpLightPaletteStep sWarpLightPaletteSteps[12];
#endif

/* States of WarpRoom (entity->state). */
enum {
    WARP_ROOM_STATE_INIT = 0,
    WARP_ROOM_STATE_WAIT_FOR_PLAYER = 1,
    WARP_ROOM_STATE_CHECK_DESTINATION = 2,
    WARP_ROOM_STATE_FADE_OUT = 3,
    WARP_ROOM_STATE_JUMP_ROOM = 4,
    WARP_ROOM_STATE_START_FADE_IN = 5,
    WARP_ROOM_STATE_FADE_IN = 6,
    WARP_ROOM_STATE_CLOSE_WINDOW = 8,
};

/* States of WarpGate (entity->state). */
enum {
    WARP_GATE_STATE_RESET = 0,
    WARP_GATE_STATE_CLOSED = 1,
    WARP_GATE_STATE_DELAY = 2,
    WARP_GATE_STATE_SHAKE = 3,
    WARP_GATE_STATE_OPEN = 4,
    WARP_GATE_STATE_HIDDEN = 5,
    WARP_GATE_STATE_ARRIVAL_WAIT = 6,
    WARP_GATE_STATE_ARRIVAL_DELAY = 7,
    WARP_GATE_STATE_CLOSE = 8,
};

/**
 * @brief Warp room (object 0x1F): on Up at the warp spot open the warp menu;
 * a different destination starts the warp sequence. With
 * STATE_WARP_ACTIVE start in the arrival state.
 */
void WarpRoom_Update(struct EwramData_EntityData *e)
{
    u16 input = gEwramData->inputData.newInput;
    struct GameState *gameState = &gEwramData->gameState;

    switch (e->state)
    {
    case WARP_ROOM_STATE_INIT:
        if (gEwramData->gameState.stateFlags & STATE_WARP_ACTIVE)
        {
            gIwramData.dispCnt |= 0x2000;
            e->ext.warpRoom.windowBottom = 0x74;
            gDisplayRegisters.winIn_L = 0x1B;
            gDisplayRegisters.winOut_L = 0x3F;
            gDisplayRegisters.winOut_H = 0x1E;
            gEwramData->playerState.player->posY.part16.integer = 0x60;
            e->state = WARP_ROOM_STATE_START_FADE_IN;
            gEwramData->startPauseEnabled = 0;
        }
        else
        {
            gIwramData.dispCnt &= 0xDFFF;
            gEwramData->gameState.stateFlags &= ~STATE_EVENT_RUNNING;
            e->state = WARP_ROOM_STATE_WAIT_FOR_PLAYER;
            gEwramData->startPauseEnabled = 1;
        }
        e->timer = 0;
        break;
    case WARP_ROOM_STATE_WAIT_FOR_PLAYER:
        switch (e->subState)
        {
        case 0:
            if (!(input & KEY_UP))
                break;
            if (!Entity_IsInRect(gEwramData->playerState.player, 0x55, 0x7F, 0x49, 2))
                break;
            Game_SetMenusEnabled(0);
            e->subState++;
            e->timer = 3;
            break;
        case 1:
        {
            s32 r = Player_IsBusy();
            if (r == 0)
            {
                PlaySong(SE_MENU_SELECT);
                BgPalette_StopColorFade();
                ObjPalette_StopColorFade();
                RedSoul_CancelAll();
                gEwramData->gameState.stateFlags |= STATE_WARP_PENDING;
                gEwramData->startPauseEnabled = 0;
                e->timer = r;
                e->subState = r;
                e->state++;
                WarpMenu_Open(gameState);
            }
            else if (--e->timer == 0xFF)
            {
                Game_SetMenusEnabled(1);
                e->subState--;
            }
            break;
        }
        }
        break;
    case WARP_ROOM_STATE_CHECK_DESTINATION:
        if (gEwramData->gameState.selectedWarpIndex == -1)
        {
            e->state = WARP_ROOM_STATE_INIT;
            e->subState = 0;
            break;
        }
        if (gEwramData->gameState.currentRoomDefinition != gEwramData->gameState.roomJumpDestination)
        {
            PlaySong(SONG_MUTE);
            PlaySong(0xF9);
            e->subState = 0;
            e->state++;
            break;
        }
        e->subState = 0;
        e->state = WARP_ROOM_STATE_INIT;
        break;
    case WARP_ROOM_STATE_FADE_OUT:
        if (e->timer & 3)
            gEwramData->playerState.player->palette = 4;
        else
            gEwramData->playerState.player->palette = 0;
        if (e->timer++ > 0x80)
        {
            BgPalette_StartColorFade(0x1F, 0x1F, 0x1F, 0x10000, 0, 0x40);
            ObjPalette_StartColorFade(0x1F, 0x1F, 0x1F, 0x10000, 0, 0x40);
            e->timer = 0;
            e->state++;
        }
        break;
    case WARP_ROOM_STATE_JUMP_ROOM:
        if (e->timer++ > 0x3E)
        {
            gEwramData->gameState.stateFlags |= STATE_WARP_ACTIVE;
            GameFlag_Set(FLAG_WARP_ROOM_USED);
            Room_ClearForTransition(gameState);
            DMA_FILL_32(3, 0, BG_SCREEN_ADDR(29), 0x800);
            DMA_FILL_32(3, 0, BG_SCREEN_ADDR(30), 0x800);
            DMA_FILL_32(3, 0, BG_SCREEN_ADDR(31), 0x800);
            gEwramData->playerState.player->posX.part16.integer = gEwramData->gameState.roomJumpPlayerX;
            gEwramData->playerState.player->posY.part16.integer = gEwramData->gameState.roomJumpPlayerY;
            gEwramData->playerState.player->velX.whole = 0;
            gEwramData->playerState.player->velY.whole = 0;
            gEwramData->gameState.currentRoomDefinition = gEwramData->gameState.roomJumpDestination;
            Room_LoadAtCamera(gEwramData->gameState.roomJumpCameraX, gEwramData->gameState.roomJumpCameraY);
            Room_StoreEntryPosition(gameState);
        }
        break;
    case WARP_ROOM_STATE_START_FADE_IN:
        BgPalette_StopColorFade();
        ObjPalette_StopColorFade();
        BgPalette_StartColorFade(0x1F, 0x1F, 0x1F, 0, 0x10000, 0x40);
        ObjPalette_StartColorFade(0x1F, 0x1F, 0x1F, 0, 0x10000, 0x40);
        e->timer = 0;
        e->state++;
        gEwramData->playerState.player->palette = 0;
        break;
    case WARP_ROOM_STATE_FADE_IN:
        if (e->timer++ > 0x3F)
        {
            BgPalette_StopColorFade();
            ObjPalette_StopColorFade();
            e->state++;
            e->timer = 0;
            gEwramData->gameState.stateFlags &= ~STATE_WARP_ACTIVE;
            Music_PlayAreaQuiet();
        }
        break;
    case WARP_ROOM_STATE_CLOSE_WINDOW:
        gEwramData->startPauseEnabled = 1;
        if ((u8)(e->timer++ % 3) == 0)
        {
            if ((s16)--e->ext.warpRoom.windowBottom < 0x24)
            {
                e->ext.warpRoom.windowBottom = 0x24;
                e->timer = 0;
                e->state = WARP_ROOM_STATE_INIT;
            }
        }
        break;
    }

    if (e->state >= WARP_ROOM_STATE_FADE_OUT && e->state <= WARP_ROOM_STATE_START_FADE_IN)
    {
        gEwramData->startPauseEnabled = 0;
        Player_StartScriptedAnimation(0x20, 1, 0, 0xFFFFE000);
    }
    if (e->state >= WARP_ROOM_STATE_CHECK_DESTINATION && e->state <= 7)
        SetPlayerInput(1, 0);
    if (e->state > WARP_ROOM_STATE_JUMP_ROOM)
    {
        s32 h = (s16)e->ext.warpRoom.windowBottom;
        gDisplayRegisters.win0H = 0x5898;
        h |= 0x2400;
        gDisplayRegisters.win0V = h;
    }
}

/**
 * @brief Create the nine gate part sprites (update WarpRoom_UpdateGatePart)
 * and reset each. Return 1 when any was created.
 */
s32 WarpRoom_CreateGateParts(struct EwramData_EntityData *owner)
{
    s32 created = 0;
    s32 graphics = ObjGfx_Find(sWarpRoomGfx);
    s32 i;
    ObjPalette_LoadRange(sWarpRoomPalette, 2, 1, 0xA);
    for (i = 0, i = created; i <= 8; i++)
    {
        struct EwramData_EntityData *entity = EntityCreateInRange(ENTITY_SLOT_OBJECT_FIRST, ENTITY_SLOT_OBJECT_LAST, EntityUpdateNothing);
        if (entity != NULL)
        {
            created = 1;
            Sprite_Attach(entity, sWarpRoomSpriteSheet, graphics, 0xA);
            entity->scrollWithBg = 1;
            entity->animFrame = i;
            ENTITY_PARENT_INDEX(entity) = ENTITY_INDEX(owner);
            if (i == 0)
            {
                register u8 *layer asm("r0") = &entity->spriteLayer; /* FAKEMATCH: pinned register */
                *layer = 0x1C;
            }
            if (i >= 1 && i <= 4)
                entity->spriteLayer = 0x1D;
            if (i >= 5 && i <= 8)
                entity->spriteLayer = 0x1E;
            entity->updateFunc = WarpRoom_UpdateGatePart;
            entity->affineIndex = ObjAffine_Alloc(1);
            entity->drawFunc = Sprite_DrawEntity;
            WarpRoom_ResetGatePart(entity);
        }
    }
    return created;
}

/**
 * @brief Reset a gate part to its closed animation; on arrival (stateFlags bit
 * 0x40) fast-forward it to the open WARP_GATE_STATE_ARRIVAL_WAIT.
 */
void WarpRoom_ResetGatePart(struct EwramData_EntityData *entity)
{
    s32 limit;

    entity->posX.part16.integer = 0x78;
    entity->posY.part16.integer = 0x48;
    entity->state = WARP_GATE_STATE_CLOSED;
    if (entity->animFrame == 0)
        entity->timer = entity->animFrame * 5;
    else
        entity->timer = entity->animFrame * 5 + 15;
    entity->ext.warpGate.dist = 0xFFFF;
    entity->ext.warpGate.speed = 10;
    entity->ext.warpGate.accel = 0x3C;
    entity->ext.warpGate.pos = 0;
    entity->ext.warpGate.step = 0x800;
    ObjAffine_Set(0, 0x10000, 0x10000, 0, 0, entity->affineIndex);
    entity->shrinkPartOffsets = 0;
    if (!(gEwramData->gameState.stateFlags & STATE_WARP_ACTIVE))
        return;
    entity->timer = 0;
    do
    {
        entity->ext.warpGate.dist -= entity->ext.warpGate.speed;
        entity->ext.warpGate.speed += entity->ext.warpGate.accel;
        if (entity->animFrame > 3)
        {
            limit = 20;
            if (entity->animFrame > 5)
                limit = 10;
        }
        else
            limit = 30;
        if (entity->timer++ > limit)
            entity->ext.warpGate.pos += entity->ext.warpGate.step;
    } while (entity->ext.warpGate.dist > 0);
    entity->state = WARP_GATE_STATE_ARRIVAL_WAIT;
    entity->ext.warpGate.step *= -1;
    entity->ext.warpGate.speed *= -1;
    entity->ext.warpGate.accel *= -1;
    if (entity->animFrame == 0)
        entity->timer = (9 - entity->animFrame) * 5 + 15;
    else
        entity->timer = (9 - entity->animFrame) * 5;
    ObjAffine_Set(entity->ext.warpGate.pos, entity->ext.warpGate.dist + 0x1800, entity->ext.warpGate.dist + 0x1800, 0, 0, entity->affineIndex);
    entity->affine = 1;
}

/**
 * @brief Animate a gate part through its opening and closing states, driven
 * by the warp room states 3 and 5.
 */
void WarpRoom_UpdateGatePart(struct EwramData_EntityData *entity)
{
    struct EwramData *ew = gEwramData;
    struct EwramData_EntityData *parent = &ew->entityData[ENTITY_PARENT_INDEX(entity)];
    s32 limit;

    switch (entity->state)
    {
    case WARP_GATE_STATE_RESET:
        WarpRoom_ResetGatePart(entity);
        break;
    case WARP_GATE_STATE_CLOSED:
        if (parent->state == WARP_ROOM_STATE_FADE_OUT)
            entity->state++;
        break;
    case WARP_GATE_STATE_DELAY:
        if (--entity->timer == 0xFF)
        {
            entity->affine = 1;
            entity->ext.warpGate.homeX = entity->posX.part16.integer;
            entity->ext.warpGate.homeY = entity->posY.part16.integer;
            entity->state++;
            entity->timer = 0;
        }
        break;
    case WARP_GATE_STATE_SHAKE:
        if (entity->animFrame == 0)
        {
            if (entity->timer & 1)
            {
                u32 r = RandomNumberGenerator();
                s16 *p = (s16 *)&entity->posX.part16.integer;
                *p -= r % 3 - 1;
                r = RandomNumberGenerator();
                p = (s16 *)&entity->posY.part16.integer;
                *p -= r % 3 - 1;
            }
            else
            {
                entity->posX.part16.integer = entity->ext.warpGate.homeX;
                entity->posY.part16.integer = entity->ext.warpGate.homeY;
            }
        }
        if (entity->timer++ > 0x50)
        {
            entity->posX.part16.integer = entity->ext.warpGate.homeX;
            entity->posY.part16.integer = entity->ext.warpGate.homeY;
            entity->timer = 0;
            entity->state++;
        }
        break;
    case WARP_GATE_STATE_OPEN:
        entity->shrinkPartOffsets = 1;
        entity->ext.warpGate.dist -= entity->ext.warpGate.speed;
        entity->ext.warpGate.speed += entity->ext.warpGate.accel;
        if (entity->animFrame > 3)
        {
            limit = 20;
            if (entity->animFrame > 5)
                limit = 10;
        }
        else
            limit = 30;
        if (entity->timer++ > limit)
            entity->ext.warpGate.pos += entity->ext.warpGate.step;
        ObjAffine_Set(entity->ext.warpGate.pos, entity->ext.warpGate.dist + 0x1800, entity->ext.warpGate.dist + 0x1800, 0, 0, entity->affineIndex);
        if (entity->ext.warpGate.dist <= 0)
            entity->state++;
        break;
    case WARP_GATE_STATE_HIDDEN:
        entity->hidden = 1;
        break;
    case WARP_GATE_STATE_ARRIVAL_WAIT:
        if (parent->state == WARP_ROOM_STATE_START_FADE_IN)
            entity->state++;
        break;
    case WARP_GATE_STATE_ARRIVAL_DELAY:
        if (--entity->timer == 0xFF)
        {
            entity->affine = 1;
            entity->hidden = 0;
            entity->timer = 0;
            entity->state++;
        }
        break;
    case WARP_GATE_STATE_CLOSE:
        entity->shrinkPartOffsets = 1;
        entity->ext.warpGate.dist -= entity->ext.warpGate.speed;
        entity->ext.warpGate.speed += entity->ext.warpGate.accel;
        if (entity->animFrame > 3)
        {
            limit = 0;
            if (entity->animFrame > 5)
                limit = 5;
        }
        else
            limit = 0;
        if (entity->timer++ > limit)
            entity->ext.warpGate.pos += entity->ext.warpGate.step;
        ObjAffine_Set(entity->ext.warpGate.pos, entity->ext.warpGate.dist + 0x1800, entity->ext.warpGate.dist + 0x1800, 0, 0, entity->affineIndex);
        if (entity->ext.warpGate.pos == 0)
        {
            if (entity->animFrame != 0)
            {
                entity->state = WARP_GATE_STATE_RESET;
            }
            else
            {
                entity->state = WARP_GATE_STATE_RESET;
                parent->state++;
            }
            gEwramData->gameState.stateFlags &= ~STATE_WARP_ACTIVE;
        }
        break;
    }
}

/**
 * @brief Create the two side light sprites (update WarpRoom_UpdateSideLight)
 * at x 0x54 and 0x9C. Return 1 when any was created.
 */
s32 WarpRoom_CreateSideLights(struct EwramData_EntityData *owner)
{
    s32 created = 0;
    s32 graphics = ObjGfx_Find(sWarpRoomGfx);
    s32 i;
    ObjPalette_LoadRange(sWarpRoomPalette, 4, 1, 0xB);
    for (i = 0, i = created; i <= 1; i++)
    {
        struct EwramData_EntityData *entity = EntityCreateInRange(ENTITY_SLOT_OBJECT_FIRST, ENTITY_SLOT_OBJECT_LAST, EntityUpdateNothing);
        if (entity != NULL)
        {
            created = 1;
            Sprite_Attach(entity, sWarpRoomSpriteSheet, graphics, 0xB);
            if (i == 0)
                entity->posX.part16.integer = 0x54;
            else
                entity->posX.part16.integer = 0x9C;
            entity->posY.part16.integer = 0x80;
            entity->scrollWithBg = 1;
            entity->animFrame = 9;
            entity->spriteLayer = 0x15;
            entity->updateFunc = WarpRoom_UpdateSideLight;
            ENTITY_PARENT_INDEX(entity) = ENTITY_INDEX(owner);
            entity->ext.warpRoomSideLight.frame = 0;
            entity->state = 0;
            entity->drawFunc = Sprite_DrawEntity;
        }
    }
    return created;
}

static inline s32 Rem(s32 a, s32 b) { return a % b; }

/**
 * @brief While the idle player stands on the warp spot, cycle the light
 * palette through sWarpLightPaletteSteps; restore it when the player leaves.
 */
void WarpRoom_UpdateSideLight(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *other = &gEwramData->entityData[ENTITY_PARENT_INDEX(entity)];
    struct WarpLightPaletteStep frames[12];
    s32 found;
    s32 m;

    memcpy(frames, sWarpLightPaletteSteps, sizeof(frames));
    switch (entity->state)
    {
    case 0:
        if (Entity_IsInRect(gEwramData->playerState.player, 0x55, 0x7F, 0x49, 2) == 0)
            break;
        if (Player_IsBusy() != 0)
            break;
        entity->ext.warpRoomSideLight.frame = 0;
        entity->state++;
        break;
    case 1:
        found = Entity_IsInRect(gEwramData->playerState.player, 0x55, 0x7F, 0x49, 2);
        if (found == 0 && other->state <= WARP_ROOM_STATE_CHECK_DESTINATION)
        {
            ObjPalette_LoadRange(sWarpRoomPalette, 4, 1, 0xB);
            entity->state = found;
            break;
        }
        ObjPalette_LoadRange(sWarpRoomPalette, frames[entity->ext.warpRoomSideLight.frame].sourcePalette, 1, 0xB);
        m = entity->timer++;
        if ((m = Rem(m, 8)) == 0)
        {
            if (++entity->ext.warpRoomSideLight.frame > 11)
                entity->ext.warpRoomSideLight.frame = m;
        }
        break;
    }
}

void WarpRoom_UpdateFadeExit(struct EwramData_EntityData *entity)
{
    struct GameState *g = &gEwramData->gameState;
    struct EwramData_EntityData *player = gEwramData->playerState.player;
    u8 t;

    switch (entity->state)
    {
    case 0:
        if (!(gEwramData->inputData.heldInput & KEY_UP))
            return;
        if (g->subMode != 1)
            return;
        if (Entity_IsInRect(player, 0x55, 0x7F, 0x49, 2) == 0)
            return;
        Game_SetMenusEnabled(0);
        player->objMode = 1;
        gDisplayRegisters.bldAlpha = 0x10;
        entity->ext.warpRoomFadeExit.fadeTimer = 0x80;
        break;
    case 1:
        gEwramData->gameState.stateFlags |= STATE_EVENT_RUNNING;
        SetPlayerInput(1, 0);
        t = entity->timer;
        if ((s8)entity->timer >= 0)
        {
            entity->timer = t + 1;
        }
        else
        {
            player->hidden = 1;
            player->objMode = 0;
            gDisplayRegisters.bldAlpha = 0x808;
        }
        gDisplayRegisters.bldAlpha = (0x10 - (entity->timer >> 3)) | ((entity->timer >> 3) << 8);
        if (--entity->ext.warpRoomFadeExit.fadeTimer != 0xFFFF)
            return;
        RoomFadeTransition_Begin(g);
        break;
    default:
        return;
    }
    entity->state++;
}

/**
 * @brief Unreferenced part next to the warp room code: once its parent leaves
 * state 0 it rises, spins and converges on the screen centre while
 * shrinking; states 10/11 drop it back to y 0x84 and re-enable the
 * menus.
 */
void WarpRoomUnusedPart_Update(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *parent = entity->ext.warpRoomUnusedPart.parent;
    s32 limit;

    entity->drawFunc = Sprite_DrawEntity;
    switch (entity->state)
    {
    case 0:
        if (parent->state == 0)
            break;
        entity->timer = (RandomNumberGenerator() & 0xF) + 8;
        entity->state++;
        break;
    case 1:
        if (entity->timer != 0)
        {
            entity->timer--;
            entity->posY.whole -= 0x10000;
            break;
        }
        entity->timer = (RandomNumberGenerator() & 0xF) + 0x10;
        entity->state++;
        break;
    case 2:
        entity->ext.warpRoomUnusedPart.angle += 0x400;
        if (--entity->timer != 0)
            break;
        entity->velX.whole = -(entity->posX.whole >> 6);
        entity->velY.whole = (entity->posX.whole - 0xA00000) >> 7;
        entity->state++;
        break;
    case 3:
        limit = 0x30000 - (entity->ext.warpRoomUnusedPart.riseFrame << 9);
        if (limit < 0)
            limit = 0;
        if (entity->posX.part16.integer < 0x80)
        {
            entity->velX.whole += Q16(0.25);
            if (entity->velX.whole > limit)
                entity->velX.whole = limit;
        }
        else
        {
            entity->velX.whole -= Q16(0.25);
            if (entity->velX.whole < -limit)
                entity->velX.whole = -limit;
        }
        if ((u16)entity->posY.part16.integer < 0x50)
        {
            entity->velY.whole += 0x3000;
            if (entity->velY.whole > limit)
                entity->velY.whole = limit;
        }
        else
        {
            entity->velY.whole -= 0x3000;
            if (entity->velY.whole < -limit)
                entity->velY.whole = -limit;
        }
        entity->ext.warpRoomUnusedPart.riseFrame++;
        entity->posX.whole += entity->velX.whole;
        entity->posY.whole += entity->velY.whole;
        entity->ext.warpRoomUnusedPart.scale -= 0x200;
        if (entity->ext.warpRoomUnusedPart.scale == 0)
            entity->state = 0x63;
        break;
    case 10:
        entity->ext.warpRoomUnusedPart.angle += 0x400;
        if (++entity->timer > 0x2F)
            entity->state++;
        break;
    case 11:
        entity->velY.whole += Q16(0.375);
        entity->posY.whole += entity->velY.whole;
        if ((u16)entity->posY.part16.integer > 0x83)
        {
            if (entity->spawnIndex == 0)
                Game_SetMenusEnabled(1);
            entity->posY.part16.integer = 0x84;
            entity->state = 0;
        }
        break;
    case 0x63:
        entity->deleteRequested = 1;
        ObjAffine_Free(entity->ext.warpRoomUnusedPart.affine);
        return;
    }
    ObjAffine_Set(entity->ext.warpRoomUnusedPart.angle, entity->ext.warpRoomUnusedPart.scale, entity->ext.warpRoomUnusedPart.scale, 0, 0, entity->ext.warpRoomUnusedPart.affine);
}

/**
 * @brief 564F8 | Object 0x1F create.
 */
void WarpRoomCreate(struct EwramData_EntityData *entity)
{
    WarpRoom_LoadGraphics(entity);
    WarpRoom_CreateGateParts(entity);
    WarpRoom_CreateSideLights(entity);
}

/**
 * @brief Get (or load) the graphics set sWarpRoomGfx into unusedGfx and switch
 * the update to WarpRoom_Update; delete the entity when that fails
 * (no return value then).
 */
s32 WarpRoom_LoadGraphics(struct EwramData_EntityData *entity)
{
    s32 gfx = ObjGfx_Find(sWarpRoomGfx);

    if (gfx < 0)
    {
        gfx = ObjGfx_LoadResource(sWarpRoomGfx, 0);
        if (gfx < 0)
        {
            EntityDelete(entity);
            return 0;
        }
    }
    entity->ext.warpRoom.unusedGfx = gfx;
    entity->updateFunc = WarpRoom_Update;
    return 1;
}

/**
 * @brief 56550 | Object 0x21 create: hitbox with callback
 * Crusher_OnPlayerContact, strength attack from the player stats
 * (equipmentDefenseBonus * 3 / 4 + maxHP / 16), fixed room position (0x40,
 * 0x18).
 */
void CrusherCreate(struct EwramData_EntityData *entity)
{
    struct BgLayerState *bg = &gEwramData->bgInfo[1];
    struct SpriteBox box = { -30, 41, 0x3C, 0x14 };

    if (!Crusher_LoadGraphics(entity))
    {
        EntityDelete(entity);
        return;
    }
    Hit_Enable(entity, 8, Crusher_OnPlayerContact, 0);
    HitBox_SetAttack(entity, &box);
    entity->hit.flags |= HIT_NO_DAMAGE;
    entity->hit.flags &= ~HIT_NO_ATTACK;
    Anim_StartIndexed(entity, 0, 0, 1);
    Anim_Update(entity);
    {
        s32 power = (gEwramData->playerState.equipmentDefenseBonus >> 1) + (gEwramData->playerState.equipmentDefenseBonus >> 2);

        power += gEwramData->playerStatus.maxHP >> 4;
        entity->attack = power;
    }
    entity->spriteLayer = 0x12;
    entity->state = 0;
    entity->posX.part16.integer = 0x40 - bg->xPos.part16.integer;
    entity->posY.part16.integer = 0x18 - bg->yPos.part16.integer;
    entity->accelY.whole = 0x2800;
}

/**
 * @brief Main behaviour of object 0x21, called by CrusherUpdate.
 */
void Crusher_UpdateState(struct EwramData_EntityData *entity)
{
    struct BgLayerState *bg = &gEwramData->bgInfo[1];
    switch (entity->subState)
    {
    case 0:
        EntityAccelerateAndMoveY(entity, 0x70000);
        if (entity->animScriptIndex == 0 && (s16)entity->posY.part16.integer >= 0x24 - (s16)bg->yPos.part16.integer)
            Anim_StartIndexed(entity, 3, 0, 1);
        if ((s16)entity->posY.part16.integer >= 0x7F - (s16)bg->yPos.part16.integer)
        {
            entity->posY.part16.integer = 0x7F - bg->yPos.part16.integer;
            entity->velY.whole = -Q16(1.25);
            entity->subState++;
            entity->timer = 0;
            PlaySong(0x7F);
        }
        break;
    case 1:
        EntityAccelerateAndMoveY(entity, 0x70000);
        if ((s16)entity->posY.part16.integer >= 0x7F - (s16)bg->yPos.part16.integer)
        {
            entity->posY.part16.integer = 0x7F - bg->yPos.part16.integer;
            entity->velY.whole = 0;
            entity->subState++;
            entity->timer = 0;
        }
        break;
    case 2:
        if (entity->timer++ > 0x3B)
        {
            entity->subState++;
            entity->timer = 0;
        }
        break;
    case 3:
        entity->velY.whole = -Q16(1);
        entity->posY.whole += entity->velY.whole;
        if (entity->animScriptIndex == 3 && (s16)entity->posY.part16.integer <= 0x24 - (s16)bg->yPos.part16.integer)
            Anim_StartIndexed(entity, 0, 0, 1);
        if ((s16)entity->posY.part16.integer <= 0x18 - (s16)bg->yPos.part16.integer)
        {
            entity->posY.part16.integer = 0x18 - bg->yPos.part16.integer;
            entity->subState++;
            entity->timer = 0;
        }
        break;
    case 4:
        if (entity->timer++ > 0x3B)
        {
            entity->subState = 0;
            entity->timer = 0;
            entity->velY.whole = 0;
        }
        break;
    }
}

/**
 * @brief 56784 | Same as PopUpTrapSmallUpdate.
 */
void CrusherUpdate(struct EwramData_EntityData *entity)
{
    struct HitResult result;

    if (entity->state == 0)
        Crusher_UpdateState(entity);
    Anim_Update(entity);
    Hit_CheckWithPlayer(&result, entity);
}

/**
 * @brief 567AC | Same as CrumblingPlatform_LoadGraphics.
 */
u8 Crusher_LoadGraphics(struct EwramData_EntityData *entity)
{
    s32 gfx = ObjGfx_LoadResource(sCrusherArenaPropGfx, 0);

    if (gfx < 0)
        return 0;
    entity->basePalette = ObjPalette_FindOrLoadVariant(sAreaPropsPalette, 1);
    Sprite_Attach(entity, sCrusherArenaPropSpriteSheet, gfx, entity->basePalette);
    entity->drawFunc = Sprite_DrawEntity;
    return 1;
}

/**
 * @brief 567F8 | Same as DevilPart_DamagePlayerOnContact.
 */
void Crusher_OnPlayerContact(struct EwramData_EntityData *entity)
{
    struct PlayerContactDamage contactDamage;

    contactDamage.attack = entity->attack;
    contactDamage.attributes = 1;
    contactDamage.unused = 0;
    contactDamage.reaction = 1;
    contactDamage.sourceX = entity->posX.whole;
    contactDamage.sourceY = entity->posY.whole;
    Player_ApplyContactDamage(&contactDamage);
}
