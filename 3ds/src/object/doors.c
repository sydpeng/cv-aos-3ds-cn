/*
 * Room objects 0x00-0x07: gates and doors, background particles, parallax sprites, palette animation and the warp room lookups.
 */
#include "core.h"
#include "graphics.h"
#include "structs/entity_render_flags.h"
#include "structs/ewram.h"
#include "in_game.h"
#include "entity_util.h"
#include "sound.h"
#include "gba.h"
#include "structs/main.h"
#include "player_core.h"
#include "music.h"
#include "syscalls.h"
#include "effects.h"
#include "math_anim.h"
#include "oam.h"
#include "obj_gfx.h"
#include "doors.h"
#include "palette.h"
#include "data/data_118B48.h"
#include "data/data_4F1444.h"
#include "entity_common.h"
#include "bg_and_collision.h"
#include "constants/songs.h"

/* Draw the entity twice with mirrored affine matrices (rotation from openAngle), restoring position, frame and flip. */

void Door_Draw(struct EwramData_EntityData *entity);

/* States of Gate (entity->state). */
enum {
    GATE_STATE_CLOSED = 0,
    GATE_STATE_OPEN = 1,
    GATE_STATE_WALK_THROUGH = 2,
    GATE_STATE_ENTER = 10,
    GATE_STATE_CLOSE = 11,
    GATE_STATE_DELETE = 99,
};

/* States of BossDoor (entity->state). */
enum {
    BOSS_DOOR_STATE_CLOSED = 0,
    BOSS_DOOR_STATE_WALK_THROUGH = 2,
    BOSS_DOOR_STATE_ENTER = 10,
    BOSS_DOOR_STATE_CLOSE = 11,
    BOSS_DOOR_STATE_LOCKED = 20,
    BOSS_DOOR_STATE_OPEN = 21,
    BOSS_DOOR_STATE_DELETE = 99,
};

/* States of BarrierDoor (entity->state). */
enum {
    BARRIER_DOOR_STATE_WAIT = 0,
    BARRIER_DOOR_STATE_WALK_TO_DOOR = 1,
    BARRIER_DOOR_STATE_OPEN = 2,
    BARRIER_DOOR_STATE_WALK_THROUGH = 3,
    BARRIER_DOOR_STATE_LOCKED = 20,
    BARRIER_DOOR_STATE_DELETE = 99,
};

/**
 * @brief Draw the gate entity twice with mirrored affine matrices from its
 * opening angle openAngle (0x4000 = fully open draws it flipped without
 * affine), restoring position, frame and flip.
 */
void Gate_Draw(struct EwramData_EntityData *e)
{
    s32 savedX;
    u8 *p549;
    u8 saved549;
    u32 savedFlip;
    s32 d;

    savedX = e->posX.whole;
    p549 = &e->animFrame;
    saved549 = *p549;
    savedFlip = e->flipX;
    if (e->ext.gate.openAngle == ANGLE_90)
    {
        e->affine = 0;
        e->flipX ^= 1;
    }
    else
    {
        if (e->ext.gate.openAngle != 0)
        {
            e->affine = 1;
            ObjAffine_Set(0, Sin(e->ext.gate.openAngle), 0x10000, e->flipX ^ 1, 0, e->ext.gateDraw.affine[0]);
            e->affineIndex = e->ext.gateDraw.affine[0];
            Sprite_Draw(e);
            ObjAffine_Set(0, Cos(e->ext.gate.openAngle), 0x10000, e->flipX, 0, e->ext.gateDraw.affine[1]);
            e->affineIndex = e->ext.gateDraw.affine[1];
            d = (Sin(e->ext.gate.openAngle) << 5) - 0x10000;
            {
                s32 v;
                s32 x = e->posX.whole;
                if (e->flipX)
                    v = x - d;
                else
                    v = x + d;
                e->posX.whole = v;
            }
            *p549 = saved549 + 1;
        }
        else
        {
            e->affine = 0;
            *p549 = saved549 + 2;
            Sprite_DrawEntity(e);
            *p549 = saved549 + 1;
        }
    }
    Sprite_Draw(e);
    e->posX.whole = savedX;
    e->animFrame = saved549;
    e->flipX = savedFlip;
}

/**
 * @brief 4D8F0 | Graphics setup of object 0: layer 0x11, facing left when right
 * of x 0x78, sprite sGateGfx / palette sGatePalette / sGateSpriteSheet
 * (Entity_LoadGraphics; palette slot 5 in basePalette when it fails), palette
 * slot kept in palette; frame 0 with palette data sGatePaletteAnim0 when opened
 * is 0, otherwise frame 5 with sGatePaletteAnim1 (PaletteAnim_Start); two
 * affine slots (ObjAffine_Alloc(1)) in affine0 / affine1, drawn by Gate_Draw.
 */
void Gate_SetupGraphics(struct EwramData_EntityData *entity, s32 opened)
{
    u8 pal;

    entity->spriteLayer = 0x11;
    entity->flipX = (s16)entity->posX.part16.integer > 0x78 ? 1 : 0;
    if (!Entity_LoadGraphicsWide(entity, sGateGfx, sGatePalette, 0, sGateSpriteSheet))
        entity->basePalette = 5;
    entity->ext.gate.palette = entity->basePalette;
    pal = entity->ext.gate.palette;
    entity->roomActive = 1;
    if (opened == 0)
    {
        entity->animFrame = opened;
        PaletteAnim_Start(sGatePalette, sGatePaletteAnim0, (s8)pal);
    }
    else
    {
        entity->animFrame = 5;
        PaletteAnim_Start(sGatePalette, sGatePaletteAnim1, (s8)pal);
    }
    entity->ext.gate.affine0 = ObjAffine_Alloc(1);
    entity->ext.gate.affine1 = ObjAffine_Alloc(1);
    entity->affineIndex = entity->ext.gate.affine0;
    entity->affine = 1;
    entity->drawFunc = Gate_Draw;
}

/**
 * @brief 4D9DC | Object 0 init: Gate_SetupGraphics with spawnParam0; when the
 * player is inside the 0x28 x 0x28 area 0x14 px to its left (Entity_IsInRect),
 * set bits 0 and 8 of stateFlags, call Game_SetMenusEnabled(0), set openAngle to
 * 0x4000, GATE_STATE_ENTER and force player input 0x10 (0x20 when flipped); otherwise
 * mark three tiles (Collision_SetBlock) 8 / 0x18 / 0x28 px above its room
 * position and reset openAngle and the state.
 */
void GateCreate(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *player;
    s32 x, y;
    struct BgLayerState *bg;

    Gate_SetupGraphics(entity, entity->spawnParam0);
    player = gEwramData->playerState.player;
    if (Entity_IsInRect(entity, (s16)(player->posX.part16.integer - 0x14), player->posY.part16.integer, 0x28, 0x28))
    {
        gEwramData->gameState.stateFlags |= (STATE_EVENT_RUNNING | STATE_DOOR_ACTIVE);
        Game_SetMenusEnabled(0);
        entity->ext.gate.openAngle = ANGLE_90;
        entity->state = GATE_STATE_ENTER;
        SetPlayerInput(1, entity->flipX ? 0x20 : 0x10);
        return;
    }
    x = (s16)entity->posX.part16.integer;
    bg = &gEwramData->bgInfo[1];
    x += (s16)bg->xPos.part16.integer;
    y = (s16)entity->posY.part16.integer + (s16)bg->yPos.part16.integer;
    Collision_SetBlock(x, y - 8);
    Collision_SetBlock(x, y - 0x18);
    Collision_SetBlock(x, y - 0x28);
    entity->ext.gate.openAngle = 0;
    entity->state = 0;
}

/**
 * @brief 4DAB4 | Gate object (object 0x00): hidden off screen, GATE_STATE_DELETE
 * once roomActive is clear (releases the player input, frees the two affine
 * slots affine0 / affine1). State 0 waits for the player to stand in the
 * 0x28 x 2 box facing it (not in bat form (SOUL_STATE_BAT_FORM) or while
 * PLAYER_ACTION_BACKDASHING), takes the input (stateFlags |= (STATE_EVENT_RUNNING | STATE_DOOR_ACTIVE), sound 0x115);
 * GATE_STATE_OPEN counts openAngle up to 0x4000 and clears the gate tiles
 * (Collision_ClearBlock at three heights); GATE_STATE_WALK_THROUGH walks the player through.
 * States 10/11 close it again behind the player (sound 0x114,
 * Collision_SetBlock) and return to GATE_STATE_CLOSED.
 */
void GateUpdate(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *player;
    struct BgLayerState *bg;
    s32 near;
    struct EwramData_EntityData *unused = gEwramData->playerState.player;

    entity->hidden = Entity_IsInRect(entity, -0x20, 0, 0x130, 0xD0) ? 0 : 1;
    if (!entity->roomActive)
        entity->state = GATE_STATE_DELETE;
    if (entity->state <= 9)
    {
        player = gEwramData->playerState.player;
        near = Entity_IsInRect(entity, (s16)(player->posX.part16.integer - 0x14), (s16)player->posY.part16.integer, 0x28, 2);
    }
    else
    {
        player = gEwramData->playerState.player;
        near = Entity_IsInRect(entity, (s16)(player->posX.part16.integer - 0x14), (s16)player->posY.part16.integer, 0x28, 0x28);
    }
    switch (entity->state)
    {
    case GATE_STATE_CLOSED:
        if (!near)
            break;
        if (entity->flipX == gEwramData->playerState.player->flipX)
            break;
        if (gEwramData->playerStatus.soulStateFlags & SOUL_STATE_BAT_FORM)
            break;
        if (gEwramData->playerState.player->ext.player.actionFlags & PLAYER_ACTION_BACKDASHING)
            break;
        SetPlayerInput(1, 0);
        gEwramData->gameState.stateFlags |= (STATE_EVENT_RUNNING | STATE_DOOR_ACTIVE);
        Game_SetMenusEnabled(0);
        PlaySong(0x115);
        entity->state++;
        break;
    case GATE_STATE_OPEN:
    {
        s32 x1, y1;
        SetPlayerInput(1, 0);
        if ((entity->ext.gate.openAngle += 0x100) <= 0x3FFF)
            break;
        x1 = (s16)entity->posX.part16.integer;
        /* &gEwramData->bgInfo[1], loaded straight into the bg register */
        bg = (struct BgLayerState *)gEwramData;
        bg = &((struct EwramData *)bg)->bgInfo[1];
        x1 += (s16)bg->xPos.part16.integer;
        y1 = (s16)entity->posY.part16.integer;
        y1 += (s16)bg->yPos.part16.integer;
        Collision_ClearBlock(x1, y1 - 8);
        Collision_ClearBlock(x1, y1 - 0x18);
        y1 -= 0x28;
        Collision_ClearBlock(x1, y1);
        entity->state++;
        break;
    }
    case GATE_STATE_WALK_THROUGH:
        SetPlayerInput(1, entity->flipX ? 0x10 : 0x20);
        break;
    case GATE_STATE_ENTER:
        Game_SetMenusEnabled(0);
        SetPlayerInput(1, entity->flipX ? 0x20 : 0x10);
        if (near)
            break;
        PlaySong(0x114);
        entity->state++;
        break;
    case GATE_STATE_CLOSE:
    {
        s32 x2, y2;
        SetPlayerInput(1, 0);
        if ((entity->ext.gate.openAngle -= 0x1A0) > 0)
            break;
        entity->ext.gate.openAngle = 0;
        gEwramData->gameState.stateFlags &= ~(STATE_EVENT_RUNNING | STATE_DOOR_ACTIVE);
        Game_SetMenusEnabled(1);
        x2 = (s16)entity->posX.part16.integer;
        bg = (struct BgLayerState *)gEwramData;
        bg = &((struct EwramData *)bg)->bgInfo[1];
        x2 += (s16)bg->xPos.part16.integer;
        y2 = (s16)entity->posY.part16.integer;
        y2 += (s16)bg->yPos.part16.integer;
        Collision_SetBlock(x2, y2 - 8);
        Collision_SetBlock(x2, y2 - 0x18);
        y2 -= 0x28;
        Collision_SetBlock(x2, y2);
        entity->ext.gate.openAngle = 0;
        entity->state = GATE_STATE_CLOSED;
        break;
    }
    case GATE_STATE_DELETE:
        SetPlayerInput(1, 0);
        gEwramData->gameState.stateFlags &= ~(STATE_EVENT_RUNNING | STATE_DOOR_ACTIVE);
        entity->deleteRequested = 1;
        ObjAffine_Free((u8)entity->ext.gate.affine0);
        ObjAffine_Free(entity->ext.gate.affine1);
        break;
    }
}

/**
 * @brief 4DD84 | Door step: once roomActive is clear, set deleteRequested and
 * free both affine slots (affine0 / affine1). Otherwise while flag spawnParam0
 * of the flag words at gameFlagsTail is set open (openAngle += 0x400 up to
 * 0x4000, Collision_ClearBlock on the three tiles above it), else close
 * (openAngle -= 0x400 down to 0, Collision_SetBlock on the tiles).
 */
void Gate_UpdateFlagControlled(struct EwramData_EntityData *entity)
{
    struct BgLayerState *bg;
    s32 x, y, px, py;

    px = (s16)entity->posX.part16.integer;
    bg = &gEwramData->bgInfo[1];
    x = px + (s16)bg->xPos.part16.integer;
    py = (s16)entity->posY.part16.integer;
    y = py + (s16)bg->yPos.part16.integer;
    if (!entity->roomActive)
    {
        entity->deleteRequested = 1;
        ObjAffine_Free((u8)entity->ext.gate.affine0);
        ObjAffine_Free(entity->ext.gate.affine1);
        return;
    }
    if (gEwramData->gameState.gameFlagsTail[entity->spawnParam0 >> 5] & (1 << (entity->spawnParam0 & 0x1F)))
    {
        entity->ext.gate.openAngle += 0x400;
        if (entity->ext.gate.openAngle > ANGLE_90)
            entity->ext.gate.openAngle = ANGLE_90;
        Collision_ClearBlock(x, y - 8);
        Collision_ClearBlock(x, y - 0x18);
        Collision_ClearBlock(x, y - 0x28);
    }
    else
    {
        entity->ext.gate.openAngle -= 0x400;
        if (entity->ext.gate.openAngle < 0)
            entity->ext.gate.openAngle = 0;
        Collision_SetBlock(x, y - 8);
        Collision_SetBlock(x, y - 0x18);
        Collision_SetBlock(x, y - 0x28);
    }
}

/* Event flag param_1 of the bit array gameFlagsTail (as in FloorSwitchGateCreate). */
#define OBJECT_FLAG(ewram, flag) ((ewram)->gameState.gameFlagsTail[(flag) >> 5] & (1 << ((flag) & 0x1F)))

/**
 * @brief (Unused, no pointer in the ROM) Set up the gate graphics; start fully
 * open (openAngle = ANGLE_90) when the object flag spawnParam0 is set.
 */
void Gate_CreateFlagControlled(struct EwramData_EntityData *entity)
{
    Gate_SetupGraphics(entity, 0);
    if (OBJECT_FLAG(gEwramData, entity->spawnParam0))
        entity->ext.gate.openAngle = ANGLE_90;
}

/**
 * @brief 4DEA0 | Draw; while openHeight (1..0x2F) is set also draw a copy as
 * OBJ window 0x30 px higher and lower the entity by openHeight; above 0x2F
 * only switch the OBJ window off.
 */
void Door_Draw(struct EwramData_EntityData *entity)
{
    u32 savedFrame = entity->animFrame;
    u32 savedY = (u16)entity->posY.part16.integer;

    if (entity->ext.door.openHeight > 0x2F)
    {
        gIwramData.dispCnt &= ~DCNT_WINOBJ;
        return;
    }
    if (entity->ext.door.openHeight != 0)
    {
        entity->objMode = 2;
        gIwramData.dispCnt |= DCNT_WINOBJ;
        entity->posY.part16.integer -= 0x30;
        Sprite_Draw(entity);
        entity->objMode = 0;
        entity->posY.part16.integer = savedY - entity->ext.door.openHeight;
    }
    entity->animFrame = savedFrame;
    Sprite_Draw(entity);
    entity->posY.part16.integer = savedY;
}

/**
 * @brief 4DF3C | Set up the drawing: layer 0x16, facing right, onRight =
 * whether it is in the right half of the screen, animation set
 * sCommonObjectSpriteSheet with palette 6, frame 0x3F, OBJ window on, drawFunc
 * Door_Draw.
 */
void Door_SetupGraphics(struct EwramData_EntityData *entity)
{
    s32 gfx;

    entity->spriteLayer = 0x16;
    entity->flipX = 0;
    entity->ext.door.onRight = (s16)entity->posX.part16.integer > 0x78;
    gfx = ObjGfx_Find(sCommonObjectGfx);
    entity->ext.door.palette = 6;
    Sprite_Attach(entity, sCommonObjectSpriteSheet, gfx, 6);
    entity->animFrame = 0x3F;
    gIwramData.dispCnt |= DCNT_WINOBJ;
    entity->drawFunc = Door_Draw;
}

/**
 * @brief 4DFAC | Object 2 init (door, as BarrierDoorCreate): deleted when
 * spawnParam0 <= 1 and bit spawnParam1 of bossEventFlags is set;
 * Door_SetupGraphics, window outside 0x3F / 0x2F, variant 7 uses palette 9
 * (palette, palette). When the player is inside the 0x38 x 0x22 area 0x1C px to
 * its left: openHeight = 0x30, BOSS_DOOR_STATE_ENTER, clear player input, RedSoul_CancelAll,
 * and stop the player (velX, accelX) when moving towards the room centre (x
 * 0x78); otherwise mark three tiles above it and pick the state from
 * spawnParam0.
 */
void BossDoorCreate(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *player;
    struct EwramData_EntityData **pp;
    struct BgLayerState *bg;
    s32 found;
    s32 x, y;

    if (entity->spawnParam0 <= 1
        && ((gEwramData->gameState.bossEventFlags >> entity->spawnParam1) & 1))
    {
        EntityDelete(entity);
        return;
    }
    Door_SetupGraphics(entity);
    gDisplayRegisters.winOut_L = 0x3F;
    gDisplayRegisters.winOut_H = 0x2F;
    if (entity->spawnParam1 == 7)
    {
        entity->ext.door.palette = 9;
        entity->palette = entity->ext.door.palette;
    }
    found = Entity_IsInRect(entity, (s16)(gEwramData->playerState.player->posX.part16.integer - 0x1C),
                         gEwramData->playerState.player->posY.part16.integer, 0x38, 0x22);
    if (found)
    {
        entity->ext.door.openHeight = 0x30;
        entity->state = BOSS_DOOR_STATE_ENTER;
        SetPlayerInput(1, 0);
        RedSoul_CancelAll();
        pp = &gEwramData->playerState.player;
        player = *pp;
        if ((s16)player->posX.part16.integer <= 0x77)
        {
            if (player->velX.whole < 0)
            {
                player->velX.whole = 0;
                (*pp)->accelX.whole = 0;
            }
        }
        else
        {
            if (player->velX.whole > 0)
            {
                player->velX.whole = 0;
                (*pp)->accelX.whole = 0;
            }
        }
        return;
    }
    x = (s16)entity->posX.part16.integer;
    bg = &gEwramData->bgInfo[1];
    x += (s16)bg->xPos.part16.integer;
    y = (s16)entity->posY.part16.integer + (s16)bg->yPos.part16.integer;
    Collision_SetBlock(x, y - 8);
    Collision_SetBlock(x, y - 0x18);
    Collision_SetBlock(x, y - 0x28);
    entity->ext.door.openHeight = found;
    switch (entity->spawnParam0)
    {
    case 1:
        entity->state = BOSS_DOOR_STATE_LOCKED;
        break;
    case 3:
        entity->state = BOSS_DOOR_STATE_DELETE;
        break;
    default:
        entity->state = found;
        break;
    }
}

#define BG &gEwramData->bgInfo[1]

/**
 * @brief 4E0F8 | Shutter door (object 0x02): like OneWayBossDoorUpdate, but
 * variant 7 throws sparks (Effect_SpawnShared) every fourth frame while closed,
 * BOSS_DOOR_STATE_ENTER closes once the player is out of the 0x38 x 0x22 box and BOSS_DOOR_STATE_CLOSE
 * also clears bit 15 of DISPCNT.
 */
void BossDoorUpdate(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *player = gEwramData->playerState.player;

    entity->hidden = Entity_IsInRect(entity, -0x20, 0, 0x130, 0xD0) ? 0 : 1;
    switch (entity->state)
    {
    case BOSS_DOOR_STATE_CLOSED:
    {
        s32 ex, x, y, t;

        if (entity->spawnParam1 == 7 && entity->ext.door.openHeight == 0)
        {
            entity->timer++;
            if (!(entity->timer & 3))
            {
                s32 sx = entity->posX.whole + RandomSigned(0x80000);
                Effect_SpawnShared(sx, entity->posY.whole + ((RandomNumberGenerator() % 0x30 - 0x30) << 16), 0x10, 9);
            }
        }
        ex = (s16)entity->posX.part16.integer;
        if ((u32)(ex - (s16)player->posX.part16.integer + 0x28) <= 0x4F)
        {
            struct BgLayerState *bg = BG;
            x = (s16)bg->xPos.part16.integer;
            x = ex - -x; /* "ex + x" with ex as the first operand */
            y = (s16)entity->posY.part16.integer;
            y += (s16)bg->yPos.part16.integer;
            Collision_ClearBlock(x, y - 8);
            Collision_ClearBlock(x, y - 0x18);
            y -= 0x28;
            Collision_ClearBlock(x, y);
            if (entity->ext.door.openHeight == 0 && Entity_IsInRect(entity, -0x10, 0, 0x110, 0xC0))
                PlaySong(SE_DOOR);
            if ((entity->ext.door.openHeight += 2) > 0x2F)
                entity->ext.door.openHeight = 0x30;
            break;
        }
        t = entity->ext.door.openHeight;
        if (t <= 2)
        {
            struct BgLayerState *bg2 = BG;
            x = ex + (s16)bg2->xPos.part16.integer;
            y = (s16)entity->posY.part16.integer + (s16)bg2->yPos.part16.integer;
            if (t != 0)
            {
                Collision_SetBlock(x, y - 8);
                Collision_SetBlock(x, y - 0x18);
                Collision_SetBlock(x, y - 0x28);
            }
            entity->ext.door.openHeight = 0;
            break;
        }
        if (t == 0x30 && Entity_IsInRect(entity, -0x10, 0, 0x110, 0xC0))
            PlaySong(SE_DOOR);
        entity->ext.door.openHeight -= 2;
        break;
    }
    case BOSS_DOOR_STATE_OPEN:
    {
        struct BgLayerState *bg;
        s32 x, y;

        if (++entity->ext.door.openHeight <= 0x2F)
            break;
        x = (s16)entity->posX.part16.integer;
        bg = BG;
        x += (s16)bg->xPos.part16.integer;
        y = (s16)entity->posY.part16.integer;
        y += (s16)bg->yPos.part16.integer;
        Collision_ClearBlock(x, y - 8);
        Collision_ClearBlock(x, y - 0x18);
        y -= 0x28;
        Collision_ClearBlock(x, y);
        entity->state++;
        break;
    }
    case BOSS_DOOR_STATE_WALK_THROUGH:
        SetPlayerInput(1, entity->ext.door.onRight ? 0x10 : 0x20);
        break;
    case BOSS_DOOR_STATE_ENTER:
    {
        struct BgLayerState *bg;
        s32 x, y;

        SetPlayerInput(1, entity->ext.door.onRight ? 0x20 : 0x10);
        {
            struct EwramData_EntityData *player = gEwramData->playerState.player;
            if (Entity_IsInRect(entity, (s16)(player->posX.part16.integer - 0x1C), (s16)player->posY.part16.integer, 0x38, 0x22))
                break;
        }
        x = (s16)entity->posX.part16.integer;
        bg = BG;
        x += (s16)bg->xPos.part16.integer;
        y = (s16)entity->posY.part16.integer;
        y += (s16)bg->yPos.part16.integer;
        Collision_SetBlock(x, y - 8);
        Collision_SetBlock(x, y - 0x18);
        y -= 0x28;
        Collision_SetBlock(x, y);
        PlaySong(SE_DOOR);
        entity->state++;
        break;
    }
    case BOSS_DOOR_STATE_CLOSE:
        SetPlayerInput(1, 0);
        if (--entity->ext.door.openHeight != 0)
            break;
        gEwramData->gameState.stateFlags &= ~(STATE_EVENT_RUNNING | STATE_DOOR_ACTIVE);
        gIwramData.dispCnt &= 0x7FFF;
        if (entity->spawnParam0 > 1)
            entity->state = BOSS_DOOR_STATE_DELETE;
        else
            entity->state = BOSS_DOOR_STATE_LOCKED;
        break;
    case BOSS_DOOR_STATE_LOCKED:
        if ((gEwramData->gameState.bossEventFlags >> entity->spawnParam1) & 1)
        {
            if (!(gEwramData->gameState.stateFlags & STATE_BOSS_DOOR_KEEPS_MUSIC))
                Music_SubmitCommandOnce(MUSIC_PLAYER_MUTE(0));
            PlaySong(SE_DOOR);
            entity->state++;
        }
        break;
    }
}

/* Initialize object 0x03's window mask, three vertical tile positions and
 * variant state. */
void LinkPlayDoorCreate(struct EwramData_EntityData *entity)
{
    s32 x, y;
    struct BgLayerState *bg;
    Door_SetupGraphics(entity);
    gDisplayRegisters.winOut_L = 0x3F;
    gDisplayRegisters.winOut_H = 0x2F;
    x = (s16)entity->posX.part16.integer;
    bg = &gEwramData->bgInfo[1];
    x += (s16)bg->xPos.part16.integer;
    y = (s16)entity->posY.part16.integer;
    y += (s16)bg->yPos.part16.integer;
    Collision_SetBlock(x, y - 8);
    Collision_SetBlock(x, y - 24);
    Collision_SetBlock(x, y - 40);
    entity->ext.door.openHeight = 0;
    switch (entity->spawnParam0)
    {
    case 1: entity->state = BARRIER_DOOR_STATE_LOCKED; break;
    case 3: entity->state = BARRIER_DOOR_STATE_DELETE; break;
    default: entity->state = BARRIER_DOOR_STATE_WAIT; break;
    }
}

/**
 * @brief 4E52C | Door object (object 0x03): hidden off screen; in BARRIER_DOOR_STATE_WAIT it
 * walks the player towards it (SetPlayerInput) when the event flag linkPlay is
 * set and the player (and both followers linkPartner / linkTargetProxy) stand
 * within 0x13 px, then waits 4 frames (BARRIER_DOOR_STATE_WALK_TO_DOOR) and opens (BARRIER_DOOR_STATE_OPEN): clears the
 * door tiles (Collision_ClearBlock at three heights, sound 0x113), clears
 * STATE_EVENT_RUNNING and STATE_DOOR_ACTIVE after 48 frames and keeps the player walking (state
 * 3).
 */
void LinkPlayDoorUpdate(struct EwramData_EntityData *entity)
{
    struct EwramData *ew;
    struct EwramData_EntityData *p2;
    struct BgLayerState *bg;
    s32 x;
    s32 y;

    entity->hidden = Entity_IsInRect(entity, -0x20, 0, 0x130, 0xD0) ? 0 : 1;
    switch (entity->state)
    {
    case BARRIER_DOOR_STATE_WAIT:
        if (gEwramData->playerState.selectedTarget)
            break;
        if (!gEwramData->gameState.linkPlay)
        {
            entity->state = BARRIER_DOOR_STATE_OPEN;
            break;
        }
        if ((u32)((s16)entity->posX.part16.integer - (s16)gEwramData->playerState.player->posX.part16.integer + 0x18) <= 0x2F)
            SetPlayerInput(1, entity->flipX ? 0x20 : 0x10);
        if ((u32)((s16)entity->posX.part16.integer - (s16)gEwramData->playerState.player->posX.part16.integer + 0x13) > 0x26)
        {
            entity->timer = 0;
            break;
        }
        ew = gEwramData;
        if (!ew->gameState.linkPlay)
            break;
        p2 = ew->playerState.linkPartner;
        if ((u32)((s16)entity->posX.part16.integer - (s16)p2->posX.part16.integer + 0x13) > 0x26)
            break;
        if ((s16)ew->playerState.linkTargetProxy->posX.part16.integer != (s16)p2->posX.part16.integer)
            break;
        entity->timer = 4;
        SetPlayerInput(1, entity->flipX ? 0x20 : 0x10);
        entity->state = BARRIER_DOOR_STATE_WALK_TO_DOOR;
        break;
    case BARRIER_DOOR_STATE_WALK_TO_DOOR:
        SetPlayerInput(1, entity->flipX ? 0x20 : 0x10);
        if (entity->timer)
        {
            entity->timer--;
            break;
        }
        entity->state = BARRIER_DOOR_STATE_OPEN;
        break;
    case BARRIER_DOOR_STATE_OPEN:
        if (gEwramData->gameState.linkPlay)
            SetPlayerInput(1, entity->flipX ? 0x20 : 0x10);
        if (entity->ext.door.openHeight == 0)
        {
            x = (s16)entity->posX.part16.integer;
            bg = &gEwramData->bgInfo[1];
            x += (s16)bg->xPos.part16.integer;
            y = (s16)entity->posY.part16.integer + (s16)bg->yPos.part16.integer;
            Collision_ClearBlock(x, y - 8);
            Collision_ClearBlock(x, y - 0x18);
            Collision_ClearBlock(x, y - 0x28);
            PlaySong(SE_DOOR);
        }
        if (++entity->ext.door.openHeight > 0x2F)
        {
            gEwramData->gameState.stateFlags &= ~(STATE_EVENT_RUNNING | STATE_DOOR_ACTIVE);
            if (gEwramData->gameState.linkPlay)
                entity->state++;
        }
        break;
    case BARRIER_DOOR_STATE_WALK_THROUGH:
        SetPlayerInput(1, entity->flipX ? 0x20 : 0x10);
        break;
    }
}

/**
 * @brief 4E770 | Object 4 init (one-way door, as BossDoorCreate): deleted when
 * spawnParam0 <= 1 and bit spawnParam1 of bossEventFlags is set;
 * Door_SetupGraphics, window outside 0x3F / 0x2F. The player counts as passing
 * when at most 0x18 px right of it (onRight == 0) or at most 0x18 px left of it
 * (otherwise): then openHeight = 0x30, BOSS_DOOR_STATE_ENTER, clear player input,
 * RedSoul_CancelAll and stop the player when moving towards the room centre;
 * otherwise mark three tiles above it and pick the state from spawnParam0.
 */
void OneWayBossDoorCreate(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *player;
    struct EwramData_EntityData **pp;
    struct BgLayerState *bg;
    s32 found;
    s32 x, y;

    if (entity->spawnParam0 <= 1
        && ((gEwramData->gameState.bossEventFlags >> entity->spawnParam1) & 1))
    {
        EntityDelete(entity);
        return;
    }
    Door_SetupGraphics(entity);
    gDisplayRegisters.winOut_L = 0x3F;
    gDisplayRegisters.winOut_H = 0x2F;
    if (entity->ext.door.onRight == 0)
    {
        if ((s16)gEwramData->playerState.player->posX.part16.integer <= (s16)entity->posX.part16.integer + 0x18)
            goto passed;
        goto blocked;
    }
    else
    {
        s32 px = (s16)gEwramData->playerState.player->posX.part16.integer;
        s32 ex = (s16)entity->posX.part16.integer - 0x18;
        found = 0;
        if (px >= ex)
        {
        passed:
            found = 1;
        }
    }
    if (found)
    {
        entity->ext.door.openHeight = 0x30;
        found = 0;
        entity->state = BOSS_DOOR_STATE_ENTER;
        SetPlayerInput(1, 0);
        RedSoul_CancelAll();
        pp = &gEwramData->playerState.player;
        player = *pp;
        if ((s16)player->posX.part16.integer <= 0x77)
        {
            if (player->velX.whole >= 0)
                return;
        }
        else if (player->velX.whole <= 0)
            return;
        player->velX.whole = found;
        (*pp)->accelX.whole = found;
        return;
    }
blocked:
    x = (s16)entity->posX.part16.integer;
    bg = &gEwramData->bgInfo[1];
    x += (s16)bg->xPos.part16.integer;
    y = (s16)entity->posY.part16.integer + (s16)bg->yPos.part16.integer;
    Collision_SetBlock(x, y - 8);
    Collision_SetBlock(x, y - 0x18);
    Collision_SetBlock(x, y - 0x28);
    entity->ext.door.openHeight = 0;
    switch (entity->spawnParam0)
    {
    case 1:
        entity->state = BOSS_DOOR_STATE_LOCKED;
        break;
    case 3:
        entity->state = BOSS_DOOR_STATE_DELETE;
        break;
    default:
        entity->state = BOSS_DOOR_STATE_CLOSED;
        break;
    }
}

static inline s32 IsBeside(struct EwramData_EntityData *entity)
{
    if (!entity->ext.door.onRight)
    {
        if ((s16)gEwramData->playerState.player->posX.part16.integer > (s16)entity->posX.part16.integer + 0x18)
            return 0;
    }
    else if ((s16)gEwramData->playerState.player->posX.part16.integer < (s16)entity->posX.part16.integer - 0x18)
        return 0;
    return 1;
}

/**
 * @brief 4E8C4 | Shutter door (object 0x04): hidden off screen. State 0 opens
 * it while the player is within 0x28 px (tiles cleared with
 * Collision_ClearBlock, sound 0x113, counter openHeight up to 0x30) and closes it
 * again (Collision_SetBlock) when the player has left; states 10/11 close it
 * behind the player and go to 0x63 / 0x14 (spawnParam0); BOSS_DOOR_STATE_LOCKED waits for its
 * boss flag (bit spawnParam1 of bossEventFlags, map reveal 0x1040) and BOSS_DOOR_STATE_OPEN
 * opens it for good.
 */
void OneWayBossDoorUpdate(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *player = gEwramData->playerState.player;

    entity->hidden = Entity_IsInRect(entity, -0x20, 0, 0x130, 0xD0) ? 0 : 1;
    switch (entity->state)
    {
    case BOSS_DOOR_STATE_CLOSED:
    {
        s32 ex, x, y, t;

        ex = (s16)entity->posX.part16.integer;
        if ((u32)(ex - (s16)player->posX.part16.integer + 0x28) <= 0x4F)
        {
            struct BgLayerState *bg = BG;
            x = (s16)bg->xPos.part16.integer;
            x = ex - -x; /* "ex + x" with ex as the first operand */
            y = (s16)entity->posY.part16.integer;
            y += (s16)bg->yPos.part16.integer;
            Collision_ClearBlock(x, y - 8);
            Collision_ClearBlock(x, y - 0x18);
            y -= 0x28;
            Collision_ClearBlock(x, y);
            if (entity->ext.door.openHeight == 0 && Entity_IsInRect(entity, -0x10, 0, 0x110, 0xC0))
                PlaySong(SE_DOOR);
            if ((entity->ext.door.openHeight += 2) > 0x2F)
                entity->ext.door.openHeight = 0x30;
            break;
        }
        t = entity->ext.door.openHeight;
        if (t <= 2)
        {
            struct BgLayerState *bg2 = BG;
            x = ex + (s16)bg2->xPos.part16.integer;
            y = (s16)entity->posY.part16.integer + (s16)bg2->yPos.part16.integer;
            if (t != 0)
            {
                Collision_SetBlock(x, y - 8);
                Collision_SetBlock(x, y - 0x18);
                Collision_SetBlock(x, y - 0x28);
            }
            entity->ext.door.openHeight = 0;
            break;
        }
        if (t == 0x30 && Entity_IsInRect(entity, -0x10, 0, 0x110, 0xC0))
            PlaySong(SE_DOOR);
        entity->ext.door.openHeight -= 2;
        break;
    }
    case BOSS_DOOR_STATE_OPEN:
    {
        struct BgLayerState *bg;
        s32 x, y;

        if (++entity->ext.door.openHeight <= 0x2F)
            break;
        x = (s16)entity->posX.part16.integer;
        bg = BG;
        x += (s16)bg->xPos.part16.integer;
        y = (s16)entity->posY.part16.integer;
        y += (s16)bg->yPos.part16.integer;
        Collision_ClearBlock(x, y - 8);
        Collision_ClearBlock(x, y - 0x18);
        y -= 0x28;
        Collision_ClearBlock(x, y);
        entity->state++;
        break;
    }
    case BOSS_DOOR_STATE_WALK_THROUGH:
        SetPlayerInput(1, entity->ext.door.onRight ? 0x10 : 0x20);
        break;
    case BOSS_DOOR_STATE_ENTER:
    {
        struct BgLayerState *bg;
        s32 x, y;

        SetPlayerInput(1, entity->ext.door.onRight ? 0x20 : 0x10);
        if (IsBeside(entity))
            break;
        x = (s16)entity->posX.part16.integer;
        bg = BG;
        x += (s16)bg->xPos.part16.integer;
        y = (s16)entity->posY.part16.integer;
        y += (s16)bg->yPos.part16.integer;
        Collision_SetBlock(x, y - 8);
        Collision_SetBlock(x, y - 0x18);
        y -= 0x28;
        Collision_SetBlock(x, y);
        PlaySong(SE_DOOR);
        entity->state++;
        break;
    }
    case BOSS_DOOR_STATE_CLOSE:
        SetPlayerInput(1, 0);
        if (--entity->ext.door.openHeight != 0)
            break;
        gEwramData->gameState.stateFlags &= ~(STATE_EVENT_RUNNING | STATE_DOOR_ACTIVE);
        if (entity->spawnParam0 > 1)
            entity->state = BOSS_DOOR_STATE_DELETE;
        else
            entity->state = BOSS_DOOR_STATE_LOCKED;
        break;
    case BOSS_DOOR_STATE_LOCKED:
        if ((gEwramData->gameState.bossEventFlags >> entity->spawnParam1) & 1)
        {
            if (!(gEwramData->gameState.stateFlags & STATE_BOSS_DOOR_KEEPS_MUSIC))
                Music_SubmitCommandOnce(MUSIC_PLAYER_MUTE(0));
            PlaySong(SE_DOOR);
            entity->state++;
        }
        break;
    }
}

/**
 * @brief 4EC3C | Object 6 init (as GateCreate): Door_SetupGraphics, palette
 * palette = 5, window outside 0x3F / 0x2F; when the player is inside the 0x38 x
 * 0x22 area 0x1C px to its left or BOSS_DEFEATED_JULIUS is set, set openHeight to
 * 0x30, BOSS_DOOR_STATE_ENTER and clear player input; otherwise mark three tiles above it
 * (Collision_SetBlock), reset openHeight and pick the state from spawnParam0 (1:
 * 0x14, 3: 0x63, else 0).
 */
void BarrierDoorCreate(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *player;
    struct BgLayerState *bg;
    u16 flag;
    s32 x, y;

    Door_SetupGraphics(entity);
    entity->palette = 5;
    gDisplayRegisters.winOut_L = 0x3F;
    gDisplayRegisters.winOut_H = 0x2F;
    player = gEwramData->playerState.player;
    if (Entity_IsInRect(entity, (s16)(player->posX.part16.integer - 0x1C), player->posY.part16.integer, 0x38, 0x22)
        || (flag = gEwramData->gameState.bossEventFlags & BOSS_DEFEATED_JULIUS) != 0)
    {
        entity->ext.door.openHeight = 0x30;
        entity->state = BOSS_DOOR_STATE_ENTER;
        SetPlayerInput(1, 0);
        return;
    }
    x = (s16)entity->posX.part16.integer;
    bg = &gEwramData->bgInfo[1];
    x += (s16)bg->xPos.part16.integer;
    y = (s16)entity->posY.part16.integer + (s16)bg->yPos.part16.integer;
    Collision_SetBlock(x, y - 8);
    Collision_SetBlock(x, y - 0x18);
    Collision_SetBlock(x, y - 0x28);
    entity->ext.door.openHeight = flag;
    switch (entity->spawnParam0)
    {
    case 1:
        entity->state = BOSS_DOOR_STATE_LOCKED;
        break;
    case 3:
        entity->state = BOSS_DOOR_STATE_DELETE;
        break;
    default:
        entity->state = flag;
        break;
    }
}

/* Door transition and effects. */
void BarrierDoorUpdate(struct EwramData_EntityData *entity)
{
    struct EwramData *ew;
    struct EwramData_EntityData *p2;
    struct BgLayerState *bg;
    s32 x;
    s32 y;
    struct EwramData_EntityData *fx;

    entity->hidden = Entity_IsInRect(entity, -0x20, 0, 0x130, 0xD0) ? 0 : 1;
    switch (entity->state)
    {
    case BARRIER_DOOR_STATE_WAIT: {
        if (gEwramData->gameState.bossEventFlags & 1)
        {
            entity->state = BARRIER_DOOR_STATE_OPEN;
            break;
        }
        if (!BgPalette_GetPendingFades())
        {
            BgPalette_StopColorFade();
            ObjPalette_StopColorFade();
        }
        entity->timer++;
        if (entity->timer & 1)
        {
            Effect_SpawnShared(entity->posX.whole + RandomSigned(0x80000), entity->posY.whole + ((RandomNumberGenerator() % 0x30 - 0x30) << 16), 0x10, 5);
        }
        fx = Effect_CreateFromTable(entity->posX.whole + RandomSigned(0x40000) + 0x40000, entity->posY.whole + ((RandomNumberGenerator() % 0x30 - 0x30) << 16), RandomSigned(0x400) + 0x1000, RandomSigned(0x400), 7, 5);
        if (fx != NULL)
            fx->spriteLayer = 0xE;
        p2 = gEwramData->playerState.player;
        if (p2->ext.player.actionFlags & PLAYER_ACTION_HURT)
            break;
        if (!Entity_IsInRect(entity, (s16)(p2->posX.part16.integer - 0x1C), (s16)p2->posY.part16.integer, 0x38, 0x22))
            break;
        PlaySong(0x111);
        BgPalette_StartColorFade(1, 1, 1, 0x4000, 0x10000, 0x10);
        ObjPalette_StartColorFade(1, 1, 1, 0x4000, 0x10000, 0x10);
        ew = gEwramData;
        ew->playerState.pendingHitDamage = 1;
        ew->playerState.hitReaction = 3;
        ew->playerState.hitSourceX = ew->playerState.player->posX.whole + 0x80000;
        ew->playerState.hitSourceY = ew->playerState.player->posY.whole;
        Player_SetKnockbackVelocity(0x40000, -0x10000);
        break;
    }
    case BARRIER_DOOR_STATE_WALK_TO_DOOR:
        SetPlayerInput(1, entity->flipX ? 0x20 : 0x10);
        if (entity->timer)
        {
            entity->timer--;
            break;
        }
        entity->state = BARRIER_DOOR_STATE_OPEN;
        break;
    case BARRIER_DOOR_STATE_OPEN:
        if (gEwramData->gameState.linkPlay)
            SetPlayerInput(1, entity->flipX ? 0x20 : 0x10);
        if (entity->ext.door.openHeight == 0)
        {
            x = (s16)entity->posX.part16.integer;
            bg = &gEwramData->bgInfo[1];
            x += (s16)bg->xPos.part16.integer;
            y = (s16)entity->posY.part16.integer + (s16)bg->yPos.part16.integer;
            Collision_ClearBlock(x, y - 8);
            Collision_ClearBlock(x, y - 0x18);
            Collision_ClearBlock(x, y - 0x28);
        }
        if (++entity->ext.door.openHeight > 0x2F)
        {
            gEwramData->gameState.stateFlags &= ~(STATE_EVENT_RUNNING | STATE_DOOR_ACTIVE);
            if (gEwramData->gameState.linkPlay)
                entity->state++;
        }
        break;
    case BARRIER_DOOR_STATE_WALK_THROUGH:
        SetPlayerInput(1, entity->flipX ? 0x20 : 0x10);
        break;
    }
}

/**
 * @brief 4F00C | Object 0x05 create: drawing set up by Door_SetupGraphics,
 * frame 0x7D, palette 7, window outside 0x3F / 0x2F; start open (openHeight =
 * 0x30) when the player is already in front of it.
 */
void ProximityDoorCreate(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *player;

    Door_SetupGraphics(entity);
    entity->animFrame = 0x7D;
    entity->palette = 7;
    gDisplayRegisters.winOut_L = 0x3F;
    gDisplayRegisters.winOut_H = 0x2F;
    player = gEwramData->playerState.player;
    if (Entity_IsInRect(entity, (s16)(player->posX.part16.integer - 0x1C), player->posY.part16.integer, 0x38, 0x22))
        entity->ext.door.openHeight = 0x30;
}

/**
 * @brief 4F084 | Object 0x05 update: hidden off screen; opens (openHeight up
 * to 0x30 in steps of 2) while the player is within 0x28 px horizontally,
 * closes otherwise, with sound 0x113 when it starts moving on screen.
 */
void ProximityDoorUpdate(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *player = gEwramData->playerState.player;

    entity->hidden = Entity_IsInRect(entity, -0x20, 0, 0x130, 0xD0) ? 0 : 1;
    if (entity->state != 0)
        return;

    if ((u32)((s16)entity->posX.part16.integer - (s16)player->posX.part16.integer + 0x28) <= 0x4F)
    {
        if (entity->ext.door.openHeight == 0 && Entity_IsInRect(entity, -0x10, 0, 0x110, 0xC0))
            PlaySong(SE_DOOR);
        entity->ext.door.openHeight += 2;
        if (entity->ext.door.openHeight > 0x2F)
            entity->ext.door.openHeight = 0x30;
    }
    else
    {
        if (entity->ext.door.openHeight == 0x30 && Entity_IsInRect(entity, -0x10, 0, 0x110, 0xC0))
            PlaySong(SE_DOOR);
        if (entity->ext.door.openHeight <= 2)
            entity->ext.door.openHeight = 0;
        else
            entity->ext.door.openHeight -= 2;
    }
}

/**
 * @brief 4F160 | Floating background particle: state 0 loads graphics and
 * palette for kind spawnParam0 (0 or 2; deleteRequested on failure) and starts
 * animation kind at a random frame; state 1 drifts on a sine path
 * (kind 3 uses a second angle angleY), scrolls against the camera
 * velocity scaled by sBgParticleScrollScale[kind] and wraps around the screen
 * edges at a random position. Movement pauses while timeStopTimer is set.
 */
void BgParticle_Update(struct EwramData_EntityData *entity)
{
    s32 gfx;
    s32 pal;
    s32 vy;
    const s32 *k;
    struct BgLayerState *bg;

    switch (entity->state)
    {
    case 0:
        if (entity->spawnParam0 == 0)
        {
            gfx = ObjGfx_LoadResource((u8 *)sRoomEffectParallaxSpriteGfx, 0);
            if (gfx < 0)
            {
                entity->deleteRequested = 1;
                return;
            }
            pal = ObjPalette_FindOrLoad((void *)sRoomEffectParallaxSpritePalette);
            if (pal < 0)
            {
                entity->deleteRequested = 1;
                return;
            }
            Sprite_Attach(entity, (void *)sRoomEffectParallaxSpriteSpriteSheet, gfx, pal);
        }
        else if (entity->spawnParam0 == 2)
        {
            gfx = ObjGfx_LoadResource((u8 *)sBgParticleGfx, 0);
            if (gfx < 0 || (pal = ObjPalette_FindOrLoad((void *)sTopFloorPropPalette)) < 0)
            {
                entity->deleteRequested = 1;
                return;
            }
            Sprite_Attach(entity, (void *)sBgParticleSpriteSheet, gfx, pal);
        }
        Anim_StartIndexed(entity, entity->ext.bgParticle.kind, 0, 1);
        entity->animStep = RandomNumberGenerator() & 1;
        Anim_Update(entity);
        entity->drawFunc = Sprite_DrawEntity;
        entity->state++;
        break;
    case 1:
        if (!gEwramData->gameState.timeStopTimer)
        {
            entity->ext.bgParticle.angleX += 0x800;
            if (entity->ext.bgParticle.kind != 3)
            {
                entity->velX.whole = entity->accelX.whole;
                vy = entity->accelY.whole * Sin(entity->ext.bgParticle.angleX) / 0x10000;
            }
            else
            {
                entity->ext.bgParticle.angleY += 0xA00;
                entity->velX.whole = Cos(entity->ext.bgParticle.angleX) * entity->accelX.whole / 0x1000;
                vy = entity->accelY.whole * Sin(entity->ext.bgParticle.angleY) / 0x1000;
            }
            entity->velY.whole = vy;
            entity->posX.whole += entity->velX.whole;
            entity->posY.whole += vy;
            Anim_Update(entity);
        }
        {
            const s32 *tbl = sBgParticleScrollScale;
            k = &tbl[entity->ext.bgParticle.kind];
        }
        bg = &gEwramData->bgInfo[1];
        entity->posX.whole -= *k * bg->xVel.whole / 256;
        entity->posY.whole -= *k * bg->yVel.whole / 256;
        if ((s16)entity->posX.part16.integer > 0x110)
        {
            entity->posY.part16.integer = (RandomNumberGenerator() & 0x7F) + 1;
            entity->posX.part16.integer = -0x20;
        }
        else if ((s16)entity->posX.part16.integer < -0x20)
        {
            entity->posY.part16.integer = (RandomNumberGenerator() & 0x7F) + 1;
            entity->posX.part16.integer = 0x110;
        }
        else if ((s16)entity->posY.part16.integer > 0xC0)
        {
            entity->posY.part16.integer = -0x10;
            entity->posX.part16.integer = RandomNumberGenerator() & 0xBF;
        }
        else if ((s16)entity->posY.part16.integer < -0x20)
        {
            entity->posY.part16.integer = 0xB0;
            entity->posX.part16.integer = RandomNumberGenerator() & 0xBF;
        }
        break;
    }
}

/**
 * @brief 4F374 | Spawn sBgParticleCounts[spawnParam1] particles of four sizes
 * with random positions and velocities (size 3 is placed relative to the
 * scroll). Returns no value; r0 is left as the original leaves it.
 */
s32 BgParticle_SpawnAll(struct EwramData_EntityData *owner)
{
    s32 i;
    struct EwramData_EntityData *entity;

    for (i = 0; i < sBgParticleCounts[owner->spawnParam1]; i++)
    {
                entity = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, BgParticle_Update);
        if (!entity)
            continue;
        entity->ext.bgParticle.ownerIndex = ENTITY_INDEX(owner);
        entity->ext.bgParticle.kind = RandomNumberGenerator() & 0xF;
        if (entity->ext.bgParticle.kind > 8)
        {
            entity->ext.bgParticle.kind = 2;
            entity->spriteLayer = 0x1D;
        }
        else if (entity->ext.bgParticle.kind > 5)
        {
            entity->ext.bgParticle.kind = 1;
            entity->spriteLayer = 0x1A;
        }
        else if (entity->ext.bgParticle.kind > 1)
        {
            entity->ext.bgParticle.kind = 0;
            entity->spriteLayer = 0x19;
        }
        else
        {
            entity->ext.bgParticle.kind = 3;
            entity->spriteLayer = 0x1D;
        }
        if (entity->ext.bgParticle.kind != 3)
        {
            entity->posX.part16.integer = (RandomNumberGenerator() & 0x3F) * 4 + 0xFFE0;
            entity->posY.part16.integer = (RandomNumberGenerator() & 0x7F) + 1;
            entity->accelX.whole = ((RandomNumberGenerator() & 0x3FFF) + 0xC000) >> entity->ext.bgParticle.kind;
            entity->accelY.whole = ((RandomNumberGenerator() & 0x1FFF) + 0x8000) >> entity->ext.bgParticle.kind;
        }
        else
        {
            entity->posX.part16.integer = 0x8C - ((s16)(gEwramData->bgInfo + 1)->xPos.part16.integer >> 2) + (RandomNumberGenerator() & 0x3F);
            entity->posY.part16.integer = (RandomNumberGenerator() & 0x3F) + 0x21;
            entity->accelX.whole = ((RandomNumberGenerator() & 0x7F) << 4) + 0x800;
            entity->accelY.whole = ((RandomNumberGenerator() & 0x7F) << 4) + 0x800;
            entity->ext.bgParticle.angleY = (RandomNumberGenerator() & 0x1F) << 12;
        }
        if (entity->flipX)
            entity->accelX.whole = -entity->accelX.whole;
        entity->ext.bgParticle.angleX = (RandomNumberGenerator() & 0x1F) << 12;
    }
}

/**
 * @brief Load the semi-transparent background sprite, then drift with its
 * velocity and 1/12 of the camera motion (parallax).
 */
void RoomEffectParallaxSprite_Update(struct EwramData_EntityData *entity)
{
    switch (entity->state)
    {
    case 0:
    {
        s32 graphics = ObjGfx_LoadResource(sRoomEffectParallaxSpriteGfx, 0);
        s32 palette;
        if (graphics < 0 || (palette = (s8)ObjPalette_FindOrLoad(sRoomEffectParallaxSpritePalette)) < 0)
        {
            entity->deleteRequested = 1;
            break;
        }
        Sprite_Attach(entity, sRoomEffectParallaxSpriteSpriteSheet, graphics, palette);
        entity->animFrame = entity->ext.roomEffect.spriteFrame;
        entity->spriteLayer = 0x1E;
        entity->drawFunc = Sprite_DrawEntity;
        entity->objMode = 1;
        entity->state++;
    }
    /* fall through */
    case 1:
    {
        s32 x, y;
        struct BgLayerState *camera;
        entity->velX.whole = entity->accelX.whole;
        x = entity->posX.whole += entity->velX.whole;
        y = entity->posY.whole += entity->velY.whole;
        camera = &gEwramData->bgInfo[1];
        entity->posX.whole = x - camera->xVel.whole / 12;
        entity->posY.whole = y - camera->yVel.whole / 12;
        break;
    }
    }
}

/* RoomEffect_SpawnParallaxSprites. */
struct Offset16 { u16 x, y; };

/**
 * @brief Object 0x07 type 0: create four background sprites from
 * sParallaxSpriteEntries, placed by the camera position scaled with the room
 * size plus the variant offset.
 */
void RoomEffect_SpawnParallaxSprites(struct EwramData_EntityData *entity)
{
    struct BgMapMetadata *meta = gEwramData->bgInfo[1].pBgMetadata;
    s32 i;

    for (i = 0; i <= 3; i++)
    {
        struct EwramData_EntityData *e = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, RoomEffectParallaxSprite_Update);
        if (e != NULL)
        {
            const u8 *entry;
            struct BgLayerState *cam;
            { const u8 *tbl = sParallaxSpriteEntries; entry = tbl + i * 4; }
            e->ext.roomEffect.spriteFrame = entry[2];
            {
                s32 x = entry[0] + 0x50;
                cam = &gEwramData->bgInfo[1];
                e->posX.part16.integer = x - ((s16)cam->xPos.part16.integer * meta->widthCells) / 64
                    + sParallaxSpriteVariantOffsets[entity->spawnParam1 * 2];
            }
            e->posY.part16.integer = entry[1] - ((s16)cam->yPos.part16.integer * meta->heightCells) / 64
                + (sParallaxSpriteVariantOffsets + 1)[entity->spawnParam1 * 2];
            e->accelX.whole = 0x80;
        }
    }
}

/**
 * @brief 4F690 | Step the palette animation of variant spawnParam1: frame
 * frame, timer tick. (Non-void in the original, which returns nothing
 * explicitly: `pop {r1}` epilogue.)
 */
s32 BgPaletteAnim_Step(struct EwramData_EntityData *entity)
{
    struct BgPaletteCycle *anim = &sBgPaletteCycles[entity->spawnParam1];
    struct BgPaletteCycleFrame *frame = &anim->frames[(u16)entity->ext.bgPaletteAnim.frame];

    entity->ext.bgPaletteAnim.tick = Mod((u16)entity->ext.bgPaletteAnim.tick + 1, frame->duration);
    if (entity->ext.bgPaletteAnim.tick == 0)
    {
        entity->ext.bgPaletteAnim.frame = Mod((u16)entity->ext.bgPaletteAnim.frame + 1, anim->frameCount);
        frame = &anim->frames[(u16)entity->ext.bgPaletteAnim.frame];
        BgPalette_LoadRange(frame->paletteResource, frame->sourcePalette, 1, anim->destinationPalette);
    }
}

/**
 * @brief 4F6E4 | Object 0x07 create, by type spawnParam0.
 */
void RoomEffectCreate(struct EwramData_EntityData *entity)
{
    switch (entity->spawnParam0)
    {
        case 0:
            BgParticle_SpawnAll(entity);
            RoomEffect_SpawnParallaxSprites(entity);
            break;
        case 1:
            entity->ext.roomEffect.paletteAnim = 0;
            break;
        case 2:
            BgParticle_SpawnAll(entity);
            break;
        case 3:
            gEwramData->gameState.conveyorSpeed = 0;
            gEwramData->gameState.stateFlags |= STATE_ROOM_EFFECT;
            BgPalette_ApplyTintedGrayscale();
            break;
        case 4:
            if (entity->spawnParam1 != 0)
                Music_StartOverride(entity->spawnParam1);
            break;
    }
}

/**
 * @brief 4F770 | Object 0x07 update: type 1 palette animation, types 0 and
 * 2 keep bldCnt at 0xE40.
 */
void RoomEffectUpdate(struct EwramData_EntityData *entity)
{
    switch (entity->spawnParam0)
    {
        case 1:
            BgPaletteAnim_Step(entity);
            break;
        case 0:
        case 2:
            gDisplayRegisters.bldCnt = 0xE40;
            break;
    }
}

/* Index of the room (x, y) in sWarpRoomEntries, -1 when not listed. */
static inline s8 FindRoom(u16 x, u16 y)
{
    struct WarpRoomEntry *entry = sWarpRoomEntries;
    s8 i = 0;

    for (; entry->roomDefinition != NULL; i++, entry++)
    {
        if ((u16)entry->mapX == x && (u16)entry->mapY == y)
            return i;
    }
    return -1;
}

/**
 * @brief If the map cell under the player is listed in the warp-room table, set
 * its bit in activatedWarpFlags (activated warp rooms). Called by Room_Load.
 */
void Warp_ActivateCurrentRoom(void)
{
    u32 x;
    u32 y;
    s8 warp;

    x = (u16)(gEwramData->gameState.roomMapXPos + (GetEntityRoomXPositionIntegerWide(gEwramData->playerState.player) >> 8));
    y = (u16)(gEwramData->gameState.roomMapYPos + (GetEntityRoomYPositionIntegerWide(gEwramData->playerState.player) >> 8));
    warp = FindRoom(x, y);
    if (warp >= 0)
        gEwramData->gameState.activatedWarpFlags[warp >> 5] |= 1 << (warp & 0x1F);
}

/**
 * @brief Return entry n of the warp-room table sWarpRoomEntries.
 */
struct WarpRoomEntry *Warp_GetRoomEntry(u8 index)
{
    return &sWarpRoomEntries[index];
}

/**
 * @brief Return the index of map cell (x, y) in the warp-room table, or -1.
 */
s32 Warp_FindRoomIndex(u16 x, u16 y)
{
    struct WarpRoomEntry *entry = sWarpRoomEntries;
    s8 i = 0;

    for (; entry->roomDefinition != NULL; i++, entry++)
    {
        if ((u16)entry->mapX == x && (u16)entry->mapY == y)
            return i;
    }
    return -1;
}
