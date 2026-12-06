/*
 * Event scene 30 extras (unused zoom, frame upload, effects), the ending room background, BG2 effects, scene 24 init, scenes 27 and 28 and the conversation helpers.
 */
#include "core.h"
#include "event_scene_ending.h"
#include "bg_and_collision.h"
#include "graphics.h"
#include "structs/ewram.h"
#include "gba.h"
#include "syscalls.h"
#include "bg_effects.h"
#include "room_entities.h"
#include "structs/main.h"
#include "map_flags.h"
#include "player_core.h"
#include "gameplay.h"
#include "entity_util.h"
#include "sound.h"
#include "constants/main.h"
#include "constants/songs.h"
#include "data/interrupt_table.h"
#include "data/debug_font.h"
#include "structs/agb_sram.h"
#include "music.h"
#include "math_anim.h"
#include "oam.h"
#include "obj_gfx.h"
#include "switch_doors.h"
#include "palette.h"
#include "scene_ending.h"
#include "scenes_talk_ending.h"
#include "shop_update.h"
#include "text12.h"
#include "text_window.h"
#include "data/data_0E5364.h"
#include "data/data_118B48.h"
#include "data/data_4F1444.h"
#include "constants/game_flags.h"
#include "constants/entity_states.h"
#include "constants/player_states.h"

/* Per-scanline affine transition driven by the owner's event phase. */


void EventSceneMinaTalk_PickConversation(struct EwramData_EntityData *entity);
void EventSceneMinaTalk_SelectScript36(struct EwramData_EntityData *entity);
void Conversation_Setup(s32 script, s32 group, s32 entry);
void EventSceneUnconsciousYoko_PickScript(struct EwramData_EntityData *entity);

/* States of HammerTalk (entity->state). */
enum {
    HAMMER_TALK_STATE_START = 0,
    HAMMER_TALK_STATE_WAIT_FOR_PLAYER = 1,
    HAMMER_TALK_STATE_TALK = 2,
    HAMMER_TALK_STATE_RETURN_FROM_SHOP = 3,
};

/* States of MinaTalk (entity->state). */
enum {
    MINA_TALK_STATE_START = 0,
    MINA_TALK_STATE_WAIT_FOR_PLAYER = 1,
    MINA_TALK_STATE_TALK = 2,
    MINA_TALK_STATE_RETURN = 3,
};

/* States of UnconsciousYoko (entity->state). */
enum {
    UNCONSCIOUS_YOKO_STATE_START = 0,
    UNCONSCIOUS_YOKO_STATE_WAIT_FOR_PLAYER = 1,
    UNCONSCIOUS_YOKO_STATE_TALK = 2,
};

/**
 * @brief Unreferenced: H-blank BG2 affine zoom sequence in phases that also
 * spawns EventSceneEnding floating fragments.
 */
void EventSceneEnding_UpdateUnusedZoom(struct EwramData_EntityData *entity)
{
    struct BgAffineDstData *out=(struct BgAffineDstData *)&gEwramData->hBlankEffect.hBlankBuffer[1-gEwramData->hBlankEffect.currentBuffer];
    s32 dx=0;
    s32 dy;
    s32 line;
    struct BgAffineSrcData src;
    HBlankEffectSetup(0,160,16,REG_BG2PA);
    switch(entity->ext.event30.phase)
    {
    case 0:
        entity->ext.event30.phase++;
        entity->ext.event30.centerX=152;
        entity->ext.event30.centerY=96;
        entity->ext.event30.scale=208;
        entity->ext.event30.scaleY=208;
        entity->ext.event30.zoomTexX=0;
        entity->ext.event30.zoomTexY=128;
        break;
    case 1:
        entity->timer=32;
        entity->ext.event30.phase++;
        entity->ext.event30.sweep=0;
        break;
    case 2:
        for(line=0;line<160;line++)
        {
            src.texX=0x8000;src.texY=0x8000;
            src.scrX=entity->ext.event30.centerX;src.scrY=entity->ext.event30.centerY-line;
            src.sx=208;src.sy=208;src.alpha=0;
            BgAffineSet(&src,out,1);
            out++;
        }
        if(--entity->timer==255)
        {entity->ext.event30.sweep=0;entity->ext.event30.phase++;entity->timer=0;}
        break;
    case 3:
        BgPalette_LoadRange(sEventSceneEndingTransformationPalette,0,1,0);
        if((u8)(entity->timer%24)==0)
        {
            s32 x=(s16)((u16)(entity->ext.event30.centerX+24)-RandomNumberGenerator()%48-16);
            u32 randY=RandomNumberGenerator(); s32 y=(u16)entity->ext.event30.centerY; y=(s16)(y-(randY%128)+48);
            EventSceneEnding_SpawnFloatingFragment(entity,x,y,0);
        }
        dx=2-(RandomNumberGenerator()&3);
        dy=2-(RandomNumberGenerator()&3);
        for(line=0;line<160;line++)
        {
            src.texX=0x8000;src.texY=0x8000;
            src.scrX=entity->ext.event30.centerX;src.scrY=entity->ext.event30.centerY-line;
            if(entity->timer&1){src.scrX+=dx;src.scrY+=dy;}
            src.sx=208;src.sy=208;src.alpha=0;
            BgAffineSet(&src,out,1);
            out++;
        }
        if(++entity->timer==129)
        {entity->ext.event30.sweep=0;entity->timer=0;entity->ext.event30.phase++;}
        break;
    case 4:
        for(line=0;line<160;line++)
        {
            if(line<80)
            {
                src.texX=0;src.texY=(s16)entity->ext.event30.zoomTexY<<8;
                src.scrX=0;src.scrY=entity->ext.event30.centerY-line;
                dx=0;
                if(line<(u16)entity->ext.event30.sweep)dx=(u16)entity->ext.event30.sweep-line;
                src.sx=entity->ext.event30.scale-dx;src.sy=entity->ext.event30.scaleY;src.alpha=0;
            }
            else
            {
                src.texX=0xA000;src.texY=(s16)entity->ext.event30.zoomTexY<<8;
                src.scrX=200;src.scrY=entity->ext.event30.centerY-line;
                dx=0;
                if(160-line<(u16)entity->ext.event30.sweep){ s32 amount=(u16)entity->ext.event30.sweep-160; dx=amount+line; }
                src.sx=entity->ext.event30.scale-dx;src.sy=entity->ext.event30.scaleY;src.alpha=0;
            }
            BgAffineSet(&src,out,1);
            out++;
        }
        entity->ext.event30.sweep++;
        if((entity->timer%16)==0)entity->ext.event30.scaleY++;
        entity->timer++;
        entity->ext.event30.timer++;
        break;
    case 5:
        BgPalette_LoadRange(sEventSceneEndingTransformationPalette,8,1,0);
        for(line=0;line<160;line++)
        {
            src.texX=0x8000;src.texY=0x8000;
            src.scrX=entity->ext.event30.centerX;src.scrY=entity->ext.event30.centerY-line;
            src.sx=entity->ext.event30.scale;src.sy=entity->ext.event30.scaleY;
            src.alpha=(u8)entity->ext.event30.angle<<8;
            BgAffineSet(&src,out,1);
            out++;
        }
        if(entity->timer++>128)
        {entity->ext.event30.sweep=0;entity->timer=0;entity->ext.event30.phase=8;}
        break;
    case 8:
        BgPalette_LoadRange(sEventSceneEndingTransformationPalette,9,1,0);
        ObjPalette_LoadRange(sEventSceneEndingPalette,1,1,entity->basePalette);
        for(line=0;line<160;line++)
        {
            src.texX=0x8000;src.texY=0x8000;
            src.scrX=entity->ext.event30.centerX+dx;src.scrY=entity->ext.event30.centerY-line;
            src.sx=entity->ext.event30.scale;src.sy=entity->ext.event30.scaleY;
            src.alpha=(u8)entity->ext.event30.angle<<8;
            BgAffineSet(&src,out,1);
            out++;
        }
        if((u16)entity->ext.event30.scaleY<=65534)entity->ext.event30.scaleY+=64;
        break;
    }
    gEwramData->hBlankEffect.requestStart=1;
}

/**
 * @brief Unreferenced: load the graphics, palettes and BG layers (with their
 * initial scroll) of room sEndingRoomDefinition, the room the debug menu uses
 * for the ending events, without its entities.
 */
void Room_LoadEndingRoomBackground(void)
{
    struct RoomDefinition *room=&sEndingRoomDefinition;
    struct GameState *world=&gEwramData->gameState;
    struct RoomBgLayerDefinition *layer;
    s32 index;
    u16 *bgControl;
    gIwramData.dispCnt=room->displayControl;
    Room_LoadGraphics(room);Room_LoadPalettes(room);
    layer=room->bgLayers;
    bgControl=gDisplayRegisters.bgCnt;
    for(index=1;index<4;index++)
    {
        struct RoomBgDimensions *metadata;
        u16 x,y;
        bgControl[index]=layer->control;
        gEwramData->bgInfo[index].scrollMode=layer->scrollMode;
        gEwramData->bgInfo[index].pixelWidth=layer->pixelWidth;
        gEwramData->bgInfo[index].pixelHeight=layer->pixelHeight;
        Obj_SetBgLayer(layer->layer,index);
        metadata=layer->dimensions;
        x=BgLayer_GetInitialScrollX(0,layer->scrollMode,metadata->widthCells,layer->pixelWidth);
        y=BgLayer_GetInitialScrollY(0,layer->scrollMode,layer->dimensions->heightCells,layer->pixelHeight);
        BgMap_Setup(index,(struct BgMapMetadata *)metadata,x,y);
        layer++;
    }
    Obj_SetBgLayer(0,0);Bg_SyncPriorities();
    world->roomMapXPos=room->mapX;
    world->roomMapYPos=room->mapY;
    world->unk_8E_0=room->unk_23_0;
    gEwramData->collisionBlocksActive=room->collisionBlocksEnabled;
    Collision_ClearAllBlocks();
    BgPalette_LoadRange(sTextBgPalette,0,1,14);
    Text_SetTileBuffer((void *)(VRAM_BASE + 0x4000));
    Text_SetForegroundColor(8);Text_SetBackgroundColor(0);
}

/**
 * @brief 65600 | Same as BgEffect_Bg2InterlacedWave.
 */
void BgEffect_Bg2InterlacedWaveCopy(void)
{
    s32 angle;
    s16 *hBlankBuf;
    s32 y;
    s32 scanline;
    s32 zeroIndex;
    u16 vOfs;

    hBlankBuf = gEwramData->hBlankEffect.hBlankBuffer[1 - gEwramData->hBlankEffect.currentBuffer];
    angle = gEwramData->frameCounter;
    angle <<= 0xA;
    vOfs = gDisplayRegisters.bgOfs[2].vOfs;
    HBlankEffectSetup(0, SCREEN_SIZE_Y, 2, REG_BG2HOFS);

    for (scanline = 0, zeroIndex = 2; scanline < SCREEN_SIZE_Y; scanline++, zeroIndex += 3)
    {
        y = scanline + vOfs;
        if (y > 0x120 || (y & 1) == (gEwramData->frameCounter & 0x10) / 0x10)
            hBlankBuf[zeroIndex] = 0;
        else
            *hBlankBuf = Sin(angle) >> 0xF;

        hBlankBuf++;
        angle -= ANGLE_45;
    }

    gEwramData->hBlankEffect.requestStart = 1;
}

/**
 * @brief 656BC | Same as BgEffect_Bg2Perspective.
 */
void BgEffect_Bg2PerspectiveCopy(void)
{
    s32 sx;
    s32 dist;
    s32 scanline;
    s32 texY;
    struct BgAffineDstData *hBlankBuf;
    u32 scroll;
    struct BgAffineSrcData src;

    scroll = gEwramData->gameState.bgEffectFrameCounter;
    hBlankBuf = (struct BgAffineDstData *)&gEwramData->hBlankEffect.hBlankBuffer[1 - gEwramData->hBlankEffect.currentBuffer];
    texY = 0;
    HBlankEffectSetup(0, SCREEN_SIZE_Y, 0x10, REG_BG2PA);

    for (scanline = 0; scanline < SCREEN_SIZE_Y; scanline++)
    {
        src.texX = 0x8000 - (0x100 * scroll);
        src.scrX = 0x78;
        src.scrY = 0;
        if (scanline < 0x80)
        {
            dist = (0x80 - scanline) << 5;
            sx = Div(0x80000, dist + 0x400);
            src.sx = sx;
            texY -= sx;
            src.texY = texY - (scroll << 7);
        }
        else
        {
            dist = scanline << 7;
            sx = Div(0x80000, dist - 0x3C00);
            src.sx = sx;
            texY -= sx * 2;
            src.texY = texY + (scroll << 7);
        }
        src.sy = 0x100;
        src.alpha = 0;
        BgAffineSet(&src, hBlankBuf, 1);
        hBlankBuf++;
    }

    gEwramData->hBlankEffect.requestStart = 1;
}

/**
 * @brief Init of event scene variant 24 (Object 0x20 spawnParam0 = 24,
 * sEventSceneCreateFuncs[24]).
 */
void EventSceneEndingWakeUp_Init(struct EwramData_EntityData *entity)
{
    if (!(gEwramData->gameState.stateFlags & STATE_ENDING_CHAOS))
        entity->deleteRequested = 1;
    else
    {
        gEwramData->gameState.stateFlags |= STATE_HUD_HIDDEN;
        gEwramData->gameState.stateFlags |= STATE_ENDING_SEQUENCE;
        Hud_ClearGraphics();
        PlaySong(AUDIO_STOP);
    }
}

/* Upload a frame selected by gameModeCounter, advancing once every two counts. */
void EventSceneEnding_UploadFrame(void)
{
    struct ParticleFrames *frames = &sEventSceneEndingParticleFrames;
    s32 index = (gEwramData->gameModeCounter >> 1) % frames->count;
    struct ParticleFrame *frame = &frames->frames[index];
    BgPalette_LoadRange(frame->data, frame->size,
                1, frames->destination);
}

/**
 * @brief Delete the flash at the end of its animation.
 */
void EventSceneEndingFlash_Update(struct EwramData_EntityData *entity)
{
    if (entity->animDone)
        entity->deleteRequested = 1;
    else
        Anim_Update(entity);
}

/**
 * @brief Integrate velocity and acceleration, then discard outside the box.
 */
void EventSceneEndingEffect_UpdateBallistic(struct EwramData_EntityData *entity)
{
    entity->posX.whole += entity->velX.whole;
    entity->posY.whole += entity->velY.whole;
    entity->velX.whole += entity->accelX.whole;
    entity->velY.whole += entity->accelY.whole;
    if (!Entity_IsInRect(entity, -128, -64, 496, 288))
        entity->deleteRequested = 1;
}

/**
 * @brief Integrate velocity and acceleration, spin the affine transform and
 * free the affine slot when leaving the box.
 */
void EventSceneEndingEffect_UpdateSpinning(struct EwramData_EntityData *entity)
{
    entity->posX.whole += entity->velX.whole;
    entity->posY.whole += entity->velY.whole;
    entity->velX.whole += entity->accelX.whole;
    entity->velY.whole += entity->accelY.whole;
    EVENT30_EFFECT_ANGLE(entity) += entity->ext.event30Effect.spin;
    ObjAffine_Set(EVENT30_EFFECT_ANGLE(entity), entity->ext.event30Effect.scale,
                entity->ext.event30Effect.scale, 0, 0, entity->affineIndex);
    if (!Entity_IsInRect(entity, -128, -64, 496, 288))
    {
        ObjAffine_Free(entity->affineIndex);
        entity->deleteRequested = 1;
    }
}

/**
 * @brief Same transform update, with the affine slot retained on exit.
 */
void EventSceneEndingEffect_UpdateSpinningKeepSlot(struct EwramData_EntityData *entity)
{
    entity->posX.whole += entity->velX.whole;
    entity->posY.whole += entity->velY.whole;
    entity->velX.whole += entity->accelX.whole;
    entity->velY.whole += entity->accelY.whole;
    EVENT30_EFFECT_ANGLE(entity) += entity->ext.event30Effect.spin;
    ObjAffine_Set(EVENT30_EFFECT_ANGLE(entity), entity->ext.event30Effect.scale,
                entity->ext.event30Effect.scale, 0, 0, entity->affineIndex);
    if (!Entity_IsInRect(entity, -128, -64, 496, 288))
        entity->deleteRequested = 1;
}

/**
 * @brief Event actor: skip when FLAG_MET_HAMMER is already set. Otherwise load
 * its graphics and position it relative to the background and player.
 */
void EventSceneMeetHammer_Init(struct EwramData_EntityData *entity)
{
    struct EwramData *ewram;
    struct BgLayerState *background;
    struct PlayerState *actors;
    s32 facing;

    if (GameFlag_GetMask(FLAG_MET_HAMMER))
        entity->deleteRequested = 1;
    else if (!Entity_SetupFromObjectTable(entity, 3))
        EntityDelete(entity);
    else
    {
        Anim_StartIndexed(entity, 1, 0, 1);
        Anim_Update(entity);
        ewram = gEwramData;
        background = &ewram->bgInfo[1];
        entity->posX.part16.integer = 96 - background->xPos.part16.integer;
        entity->posY.part16.integer = 160 - background->yPos.part16.integer;
        facing = 0;
        actors = &ewram->playerState;
        if (entity->posX.whole < actors->player->posX.whole)
            facing = 1;
        entity->flipX = facing;
        entity->spriteLayer = actors->player->spriteLayer - 1;
        ewram->gameState.stateFlags |= STATE_EVENT_RUNNING;
    }
}

/**
 * @brief Event 0x28: pause, move the player to x=160, then send this actor off
 * the right edge. Return simulated input while moving the player.
 */
s32 EventSceneMeetHammer_Update(struct EwramData_EntityData *entity)
{
    s32 input = 0;
    struct EwramData *ewram = gEwramData;
    struct GameState *event = &ewram->gameState;

    switch (entity->state)
    {
        case EVENT_SCENE_START:
            Music_SetCurrent(MUS_HAMMER_COMPANY);
            TextWindow_Begin(0x28);
            ewram->gameState.textWindowPause = 1;
            entity->state++;
            /* fall through */
        case EVENT_SCENE_TALK:
            if (TextWindow_Update())
                entity->state = EVENT_SCENE_END;
            switch (entity->subState)
            {
                case 0:
                    switch (entity->stage)
                    {
                        case 0:
                            event->textWindowPause = 1;
                            entity->stage++;
                            entity->timer = 0x30;
                            /* fall through */
                        case 1:
                            if (--entity->timer == 0xFF)
                                entity->stage++;
                            break;
                        case 2:
                        {
                            struct EwramData_EntityData *player = gEwramData->playerState.player;
                            if ((s16)player->posX.part16.integer <= 160)
                            {
                                player->posX.part16.integer = 160;
                                entity->stage++;
                            }
                            else
                                input |= 0x20;
                            break;
                        }
                        case 3:
                            event->textWindowPause = 0;
                            break;
                    }
                    break;
                case 1:
                    switch (entity->stage)
                    {
                        case 0:
                            event->textWindowPause = 1;
                            entity->velX.whole = Q16(0.5);
                            entity->flipX = gEwramData->playerState.player->flipX;
                            if (entity->animScriptIndex != 0)
                                Anim_StartIndexed(entity, 0, 0, 1);
                            entity->stage++;
                            /* fall through */
                        case 1:
                            if ((s16)entity->posX.part16.integer > 255)
                            {
                                Sound_Play(MUSIC_PLAYER_MUTE(0));
                                event->textWindowPause = 0;
                                entity->stage++;
                            }
                            else
                            {
                                struct EwramData_EntityData *player;
                                entity->posX.whole += entity->velX.whole;
                                player = gEwramData->playerState.player;
                                if (entity->posX.whole > player->posX.whole)
                                    player->flipX = 0;
                                else
                                    player->flipX = 1;
                            }
                            break;
                        case 2:
                            break;
                    }
                    break;
            }
            break;
        case EVENT_SCENE_END:
            Music_UpdateRoom(event);
            GameFlag_Set(FLAG_MET_HAMMER);
            Interaction_End(entity, 1);
            break;
    }
    if (entity->state != EVENT_SCENE_END)
        Anim_Update(entity);
    return input;
}

/* Draw horizontally offset copies, restoring the original position. */
void EventSceneHammerTalk_DrawOffsetCopies(struct EwramData_EntityData *entity)
{
    s16 x = entity->posX.part16.integer;
    s32 count = 1;
    s32 i;

    if (gEwramData->gameState.bossEventFlags & BOSS_DEFEATED_HEADHUNTER)
        count = 2;
    if (gEwramData->gameState.bossEventFlags & BOSS_DEFEATED_DEATH)
        count++;
    for (i = 0; i < count; i++)
    {
        if (i == 0)
            entity->posX.part16.integer = (s16)x - 16;
        else if (i == 1)
            entity->posX.part16.integer = (s16)x + 16;
        else if (i == 2)
            entity->posX.part16.integer = (s16)x - 8;
        else
            entity->posX.part16.integer = (s16)x + 8;
        Sprite_Draw(entity);
    }
    entity->posX.part16.integer = x;
}

/**
 * @brief Init of event scene variant 26 (Object 0x20 spawnParam0 = 26,
 * sEventSceneCreateFuncs[26]).
 */
void EventSceneHammerTalk_Init(struct EwramData_EntityData *entity)
{
    if (!GameFlag_GetMask(FLAG_PROLOGUE_DONE) || !GameFlag_GetMask(FLAG_MET_HAMMER) || !Entity_SetupFromObjectTable(entity, 3))
        entity->deleteRequested = 1;
    else
    {
        if ((RandomNumberGenerator() & 1) == 0)
            Anim_StartIndexed(entity, 1, 0, 1);
        else
            Anim_StartIndexed(entity, 2, 0, 1);
        Anim_Update(entity);
        entity->flipX = 1;
        entity->spriteLayer = gEwramData->playerState.player->spriteLayer + 1;
        entity->ext.event26.actor = Entity_CreateFromObjectTable(3);
        if (entity->ext.event26.actor != NULL)
        {
            Anim_StartIndexed(entity->ext.event26.actor, 4, 0, 0);
            Anim_Update(entity->ext.event26.actor);
            entity->ext.event26.actor->posX.part16.integer = entity->posX.part16.integer;
            entity->ext.event26.actor->posY.part16.integer = entity->posY.part16.integer;
            entity->ext.event26.actor->spriteLayer = entity->spriteLayer + 1;
            entity->ext.event26.actor->drawFunc = EventSceneHammerTalk_DrawOffsetCopies;
            entity->ext.event26.actor->updateFunc = EntityUpdateNothing;
        }
    }
}

/**
 * @brief Update of event scene variant 26 (sEventSceneUpdateFuncs[26]); returns
 * the player input mask.
 */
s32 EventSceneHammerTalk_Update(struct EwramData_EntityData *entity)
{
    s32 result = 0;
    struct EwramData *ewram = gEwramData;
    u16 input = ewram->inputData.newInput;

    switch (entity->state)
    {
        case HAMMER_TALK_STATE_START:
            ewram->gameState.stateFlags &= ~STATE_HUD_MESSAGES_BLOCKED;
            entity->state++;
            entity->stage = 0;
            entity->subState = 0;
            /* fall through */
        case HAMMER_TALK_STATE_WAIT_FOR_PLAYER:
            if (Entity_IsInRect(gEwramData->playerState.player,
                            (s16)(entity->posX.part16.integer - 32),
                            (s16)(entity->posY.part16.integer - 32), 64, 64)
                && (input & (KEY_UP | KEY_B)) && gEwramData->gameState.timeStopTimer == 0)
            {
                s32 facing;
                struct PlayerState *actors = &gEwramData->playerState;
                actors->player->velX.whole = 0;
                actors->player->accelX.whole = 0;
                if (actors->player->velY.whole < 0)
                    actors->player->velY.whole = 0;
                entity->ext.event26.textId = 0x2D;
                if (GameFlag_IsSomaAwakened())
                {
                    if (!GameFlag_GetMask(FLAG_HAMMER_TALK_AWAKENED))
                    {
                        entity->ext.event26.textId = 0x2C;
                        GameFlag_Set(FLAG_HAMMER_TALK_AWAKENED);
                    }
                }
                else if (GameFlag_GetMask(FLAG_YOKO_RESCUED))
                {
                    if (!GameFlag_GetMask(FLAG_HAMMER_TALK_RESCUE))
                    {
                        entity->ext.event26.textId = 0x2B;
                        GameFlag_Set(FLAG_HAMMER_TALK_RESCUE);
                    }
                }
                else if (GameFlag_GetMask(FLAG_YOKO_PLANS_TRAP))
                {
                    if (!GameFlag_GetMask(FLAG_HAMMER_TALK_TRAP))
                    {
                        entity->ext.event26.textId = 0x2A;
                        GameFlag_Set(FLAG_HAMMER_TALK_TRAP);
                    }
                }
                else if (GameFlag_GetMask(FLAG_MET_HAMMER))
                {
                    if (!GameFlag_GetMask(FLAG_HAMMER_TALK_MET))
                    {
                        entity->ext.event26.textId = 0x29;
                        GameFlag_Set(FLAG_HAMMER_TALK_MET);
                    }
                }
                gEwramData->gameState.stateFlags |= STATE_EVENT_RUNNING;
                TextWindow_Begin(entity->ext.event26.textId);
                facing = 0;
                if (entity->posX.whole < gEwramData->playerState.player->posX.whole)
                    facing = 1;
                entity->flipX = facing;
                entity->state++;
                entity->stage = 0;
                entity->subState = 0;
                Sound_StopTracked(0x26);
                Music_SetCurrent(MUS_HAMMER_COMPANY_2);
                if (entity->animScriptIndex == 2)
                    Anim_StartIndexed(entity, 3, 0, 1);
            }
            break;
        case HAMMER_TALK_STATE_TALK:
            if (TextWindow_Update())
            {
                if (entity->animScriptIndex == 3)
                    Anim_StartIndexed(entity, 2, 0, 1);
                TextWindow_Close();
                entity->state = HAMMER_TALK_STATE_RETURN_FROM_SHOP;
                Shop_Open();
            }
            break;
        case HAMMER_TALK_STATE_RETURN_FROM_SHOP:
        {
            u16 *song;
            struct EwramData *data;
            Interaction_End(entity, 0);
            Sound_Play(MUSIC_PLAYER_MUTE(1));
            data = gEwramData;
            song = &data->musicOverrideSong;
            *song = 0x26;
            data->gameState.currentSong = 0;
            PlaySong(0x26);
            entity->ext.event26.textId = 0x2D;
            entity->state = HAMMER_TALK_STATE_WAIT_FOR_PLAYER;
            break;
        }
    }
    Anim_Update(entity);
    return result;
}

/* Nonzero while the player is in a state that prevents interaction. */
s32 Player_IsInteractionBlocked(void)
{
    struct EwramData_EntityData *player = gEwramData->playerState.player;
    if (player->state == PLAYER_STATE_NORMAL)
    {
        s32 speed = player->velX.whole;
        if (speed < 0)
            speed = -speed;
        if (speed <= 0x8000)
            return player->ext.player.actionFlags & (PLAYER_ACTION_HEAVY_LANDING | PLAYER_ACTION_BACKDASHING
                | PLAYER_ACTION_CEILING_ABOVE);
    }
    return 1;
}

/**
 * @brief Init of event scene variant 27 (Object 0x20 spawnParam0 = 27,
 * sEventSceneCreateFuncs[27]).
 */
void EventSceneMinaTalk_Init(struct EwramData_EntityData *entity)
{
    if (!GameFlag_GetMask(FLAG_PROLOGUE_DONE) || !Entity_SetupFromObjectTable(entity, 0))
        entity->deleteRequested = 1;
    else
    {
        Anim_StartIndexed(entity, 0, 0, 1);
        Anim_Update(entity);
        entity->flipX = 0;
        entity->spriteLayer = gEwramData->playerState.player->spriteLayer + 1;
        entity->ext.event27.heal = 1;
    }
}

/**
 * @brief Update of event scene variant 27 (sEventSceneUpdateFuncs[27]); returns
 * the player input mask. Town character update (returns 0x10 while it walks
 * away): waits for the player to press up/talk inside its 0x30 x 0x40 box,
 * stops the player, picks the conversation
 * (EventSceneMinaTalk_PickConversation, the Hammer branch with heal set, or
 * 0x44 / EventSceneMinaTalk_SelectScript36), faces away from the player and
 * runs it (TextWindow_Begin); after the text (TextWindow_Update) restores the
 * area music 0x26 and either returns to waiting or (MINA_TALK_STATE_RETURN) walks off until it
 * is 0x30 px past the player.
 */
s32 EventSceneMinaTalk_Update(struct EwramData_EntityData *entity)
{
    s32 result = 0;
    struct EwramData *ewram = gEwramData;
    u16 input = ewram->inputData.newInput;

    switch (entity->state)
    {
    case MINA_TALK_STATE_START:
        ewram->gameState.stateFlags &= ~STATE_HUD_MESSAGES_BLOCKED;
        Music_StartOverride(0x26);
        entity->state++;
        entity->stage = result;
        entity->subState = result;
    case MINA_TALK_STATE_WAIT_FOR_PLAYER:
        if (Entity_IsInRect(gEwramData->playerState.player, (s16)(entity->posX.part16.integer - 0x10),
                         (s16)(entity->posY.part16.integer - 0x20), 0x30, 0x40)
            && (input & (KEY_UP | KEY_B)) && gEwramData->gameState.timeStopTimer == 0)
        {
            s32 facing;
            struct EwramData *data;
            struct PlayerState *actors;
            gEwramData->gameState.stateFlags |= STATE_HUD_MESSAGES_BLOCKED;
            actors = &gEwramData->playerState;
            actors->player->velX.whole = 0;
            actors->player->accelX.whole = 0;
            if (actors->player->velY.whole < 0)
                actors->player->velY.whole = 0;
            if (entity->ext.event27.heal)
            {
                Player_RestoreHPAndMP();
                PlaySong(0x1B6);
                EventSceneMinaTalk_PickConversation(entity);
            }
            else if (GameFlag_IsSomaAwakened())
            {
                Conversation_Reset();
                entity->ext.event27.textId = 0x44;
            }
            else
                EventSceneMinaTalk_SelectScript36(entity);
            facing = 0;
            data = gEwramData;
            if (entity->posX.whole < data->playerState.player->posX.whole)
                facing = 1;
            entity->flipX = facing;
            entity->flipX = 1 - entity->flipX;
            data->gameState.stateFlags |= STATE_EVENT_RUNNING;
            TextWindow_Begin(entity->ext.event27.textId);
            entity->state++;
            entity->stage = 0;
            entity->subState = 0;
            Music_SetCurrent(MUS_PROLOGUE_2);
            Sound_Play(MUSIC_PLAYER_MUTE(0));
        }
        break;
    case MINA_TALK_STATE_TALK:
        if (TextWindow_Update())
        {
            struct EwramData *data;
            if (entity->ext.event27.heal)
                entity->ext.event27.heal = result;
            PlaySong(0x1B5);
            data = gEwramData;
            data->musicOverrideSong = 0x26;
            data->gameState.currentSong = result;
            PlaySong(0x26);
            Sound_Play(MUSIC_PLAYER_MUTE(1));
            if (GameFlag_IsSomaAwakened())
            {
                entity->state++;
                entity->stage = 0;
                entity->subState = 0;
            }
            else
            {
                Interaction_End(entity, 0);
                entity->state = MINA_TALK_STATE_WAIT_FOR_PLAYER;
                entity->stage = 0;
                entity->subState = 0;
            }
        }
        break;
    case MINA_TALK_STATE_RETURN:
    {
        u32 step = entity->subState;
        if ((u8)step == 0)
        {
            entity->timer = 0x10;
            entity->subState = step + 1;
            entity->stage = result;
        }
        else if ((u8)step == 1)
        {
            s32 facing = 0;
            struct PlayerState *actors = &ewram->playerState;
            if (entity->posX.whole < actors->player->posX.whole)
                facing = 1;
            entity->flipX = facing;
            entity->flipX = 1 - entity->flipX;
            result = 0x10;
            if (entity->posX.whole + 0x300000 < actors->player->posX.whole)
            {
                entity->timer = 0;
                entity->subState++;
                entity->stage = 0;
            }
        }
        else
        {
            Interaction_End(entity, 0);
            entity->state = MINA_TALK_STATE_WAIT_FOR_PLAYER;
            entity->stage = result;
            entity->subState = result;
        }
        break;
    }
    }
    return result;
}

struct ConversationState {
    u16 script;
    u16 step;
    u16 group;
    u16 entry;
};

static inline void NextEntry(struct ConversationState *state, u8 *index, struct TalkTable *table, s32 group)
{
    state->entry = table->entry[group][*index & 0xF];
    if ((++*index & 0xF) == 8)
        *index = group << 4;
}

/**
 * @brief 66308 | Pick the conversation of a town character into textId: story
 * scripts first (flags FLAG_MINA_TALK_AWAKENED/FLAG_MINA_TALK_ITEMS with three
 * inventory items, FLAG_YOKO_RESCUED, 0x2E, 0x21, 0x20 via GameFlag_GetMask /
 * GameFlag_TestAndSet). Otherwise small talk 0x45: group 0..6 by progress,
 * entry from the 7 x 8 table sEventSceneMinaTalkTalkTable cycling through the
 * low nibble of pad_133E8[0] (restarted when the group changes), skipping
 * entries 7 / 9 while flags FLAG_WARP_ROOM_USED / FLAG_FLOATING_GARDEN_ROOM5
 * are set.
 */
void EventSceneMinaTalk_PickConversation(struct EwramData_EntityData *entity)
{
    entity->ext.event27.textId = 0;
    if (GameFlag_IsSomaAwakened())
    {
        if (!GameFlag_TestAndSet(FLAG_MINA_TALK_AWAKENED))
            entity->ext.event27.textId = 0x43;
    }
    else
    {
        struct EwramData *ew = gEwramData;
        s32 done = 0;

        if (!GameFlag_GetMask(FLAG_MINA_TALK_ITEMS) && ew->playerStatus.itemInventory[0x1A] && ew->playerStatus.itemInventory[0x1B]
            && ew->playerStatus.itemInventory[0x1C])
        {
            GameFlag_Set(FLAG_MINA_TALK_ITEMS);
            done = 1;
        }
        if (done)
        {
            struct ConversationState *state = (struct ConversationState *)&gEwramData->sharedScratchBuffer[0x500];
            entity->ext.event27.textId = 0x45;
            state->script = 0x45;
            state->step = 0;
            state->group = 4;
            state->entry = 8;
        }
        else if (GameFlag_GetMask(FLAG_YOKO_RESCUED))
        {
            if (!GameFlag_TestAndSet(FLAG_MINA_TALK_RESCUE))
                entity->ext.event27.textId = 0x30;
            else if (!(RandomNumberGenerator() & 1))
            {
                entity->ext.event27.textId = 0x31;
                Conversation_Setup(0x31, 0, 0);
            }
        }
        else if (GameFlag_GetMask(FLAG_MET_HAMMER))
        {
            if (!GameFlag_TestAndSet(FLAG_MINA_TALK_HAMMER))
                entity->ext.event27.textId = 0x2F;
            else if (!GameFlag_TestAndSet(FLAG_MINA_TALK_GRAHAM))
                entity->ext.event27.textId = 0x53;
        }
        else if (GameFlag_GetMask(FLAG_MET_GRAHAM))
        {
            if (!GameFlag_TestAndSet(FLAG_MINA_TALK_GRAHAM))
                entity->ext.event27.textId = 0x53;
        }
        else if (GameFlag_GetMask(FLAG_PROLOGUE_DONE))
        {
            if (!GameFlag_TestAndSet(FLAG_MINA_TALK_PROLOGUE))
                entity->ext.event27.textId = 0x2E;
        }
    }
    if (entity->ext.event27.textId == 0)
    {
        struct PlayerStatus *save = &gEwramData->playerStatus;
        s32 group = 0;
        struct TalkTable table = sEventSceneMinaTalkTalkTable;
        s32 last = save->pad_133E8[0] >> 4;
        struct ConversationState *state = (struct ConversationState *)&gEwramData->sharedScratchBuffer[0x500];

        entity->ext.event27.textId = 0x45;
        state->script = 0x45;
        state->step = group;
        state->group = 4;
        state->entry = RandomNumberGenerator() % 9;
        if (GameFlag_IsSomaAwakened())
        {
            group = 5;
            state->group = 6;
        }
        else if (GameFlag_GetMask(FLAG_MET_GRAHAM))
        {
            if (!(gEwramData->gameState.bossEventFlags & BOSS_DEFEATED_HEADHUNTER))
                group = 1;
            else if (!GameFlag_GetMask(FLAG_GRAHAM_CLAIMS_DRACULA))
            {
                if (GameFlag_GetMask(FLAG_FLOATING_GARDEN_ROOM1))
                {
                    s32 r = GameFlag_GetMask(FLAG_FLOATING_GARDEN_ROOM5);
                    group = 3;
                    if (!r)
                        group = 6;
                }
                else
                    group = 2;
            }
            else
            {
                u16 flags = gEwramData->gameState.bossEventFlags;
                if (flags & BOSS_DEFEATED_DEATH)
                {
                    s32 m = BOSS_DEFEATED_BALORE;
                    m &= flags;
                    group = 4;
                    if (m)
                        goto chosen;
                }
                group = 3;
            }
        }
    chosen:
        if (group != last)
            save->pad_133E8[0] = group << 4;
        NextEntry(state, &save->pad_133E8[0], &table, group);
        if (GameFlag_GetMask(FLAG_WARP_ROOM_USED) && state->entry == 7)
        {
            do
            {
                NextEntry(state, &save->pad_133E8[0], &table, group);
            } while (state->entry == 7);
        }
        if (GameFlag_GetMask(FLAG_FLOATING_GARDEN_ROOM5) && state->entry == 9)
        {
            do
            {
                NextEntry(state, &save->pad_133E8[0], &table, group);
            } while (state->entry == 9);
        }
    }
}

/**
 * @brief For steps 0/1 load a selected entry or closing text and advance the
 * step; groups 4/6 use the supplied entry, others randomize; return one when
 * loaded.
 */
s32 Conversation_LoadNextText(void)
{
    s32 result = 0;
    struct EwramData *ewram = gEwramData;
    struct GameState *event = &ewram->gameState;
    struct ConversationState *state = (struct ConversationState *)&ewram->sharedScratchBuffer[0x500];
    u16 *step = &state->step;
    u16 group = state->group;
    u16 entry = state->entry;

    if (*step <= 1)
    {
        struct ConversationTextTable *table = &sConversationTextTable;
        /* Separate base and index bindings preserve the original table addressing. */
        u32 address = (u32)table;
        u32 offset = group * 4;
        struct ConversationTextList *list;
        address += 4;
        offset += address;
        list = *(struct ConversationTextList **)offset;
        if (*step == 0)
        {
            u16 index;
            u16 *entries;
            u32 offset;
            if (group == 4 || group == 6)
                index = entry;
            else
                index = RandomNumberGenerator() % list->count;
            offset = index * 2;
            entries = list->entries;
            event->conversationText = Text_GetLocalizedEntry(*(u16 *)((u32)entries + offset));
        }
        else
            ewram->gameState.conversationText = Text_GetLocalizedEntry(list->closingText);
        (*step)++;
        result = 1;
    }
    return result;
}

/**
 * @brief Store script, zero step, group and entry in the four-halfword
 * conversation state in the shared buffer.
 */
void Conversation_Setup(s32 script, s32 group, s32 entry)
{
    u16 *state = (u16 *)&gEwramData->sharedScratchBuffer[0x500];
    state[0] = script;
    state[1] = 0;
    state[2] = group;
    state[3] = entry;
}

/**
 * @brief Clear conversation script/group/entry and set step to 0xFF.
 */
void Conversation_Reset(void)
{
    struct ConversationState *state = (struct ConversationState *)&gEwramData->sharedScratchBuffer[0x500];
    state->script = 0;
    state->step = 0xFF;
    state->group = 0;
    state->entry = 0;
}

/**
 * @brief Select conversation script 0x36 with group 1, 2 or 3 depending on
 * event flags FLAG_MET_HAMMER and FLAG_YOKO_RESCUED.
 */
void EventSceneMinaTalk_SelectScript36(struct EwramData_EntityData *entity)
{
    struct ConversationState *state = (struct ConversationState *)&gEwramData->sharedScratchBuffer[0x500];
    entity->ext.event27.textId = 0x36;
    state->script = 0x36;
    state->step = 0;
    state->entry = 0;
    if (GameFlag_GetMask(FLAG_MET_HAMMER))
    {
        if (GameFlag_GetMask(FLAG_YOKO_RESCUED))
            state->group = 3;
        else
            state->group = 2;
    }
    else
        state->group = 1;
}

/**
 * @brief Update of event scene variant 28 (sEventSceneUpdateFuncs[28]); returns
 * the player input mask.
 */
s32 EventSceneUnconsciousYoko_Update(struct EwramData_EntityData *entity)
{
    s32 result = 0;
    struct EwramData *ewram = gEwramData;
    u16 input = ewram->inputData.newInput;

    switch (entity->state)
    {
        case UNCONSCIOUS_YOKO_STATE_START:
            ewram->gameState.stateFlags &= ~STATE_HUD_MESSAGES_BLOCKED;
            entity->state++;
            entity->stage = 0;
            entity->subState = 0;
            /* fall through */
        case UNCONSCIOUS_YOKO_STATE_WAIT_FOR_PLAYER:
            if (Entity_IsInRect(gEwramData->playerState.player,
                            (s16)(entity->posX.part16.integer - 24),
                            (s16)(entity->posY.part16.integer - 32), 36, 64)
                && (input & (KEY_UP | KEY_B)) && gEwramData->gameState.timeStopTimer == 0)
            {
                struct PlayerState *actors = &gEwramData->playerState;
                actors->player->velX.whole = 0;
                actors->player->accelX.whole = 0;
                if (actors->player->velY.whole < 0)
                    actors->player->velY.whole = 0;
                EventSceneUnconsciousYoko_PickScript(entity);
                gEwramData->gameState.stateFlags |= STATE_EVENT_RUNNING;
                TextWindow_Begin(entity->ext.event28.textId);
                entity->state++;
                entity->stage = 0;
                entity->subState = 0;
            }
            break;
        case UNCONSCIOUS_YOKO_STATE_TALK:
            if (TextWindow_Update())
            {
                GameFlag_Set(FLAG_UNCONSCIOUS_YOKO);
                Interaction_End(entity, 0);
                entity->state = UNCONSCIOUS_YOKO_STATE_START;
                entity->stage = 0;
                entity->subState = 0;
            }
            break;
    }
    return result;
}

/* Occasionally select script 0x59, otherwise initialize script 0x54. */
void EventSceneUnconsciousYoko_PickScript(struct EwramData_EntityData *entity)
{
    entity->ext.event28.textId = 0;
    if (GameFlag_IsSomaAwakened() && (RandomNumberGenerator() & 15) <= 3)
        entity->ext.event28.textId = 0x59;
    if (entity->ext.event28.textId == 0)
    {
        struct ConversationState *state = (struct ConversationState *)&gEwramData->sharedScratchBuffer[0x500];
        entity->ext.event28.textId = 0x54;
        state->script = 0x54;
        state->step = 0;
        state->group = 5;
        state->entry = 0;
    }
}

/**
 * @brief Init of event scene variant 28 (Object 0x20 spawnParam0 = 28,
 * sEventSceneCreateFuncs[28]).
 */
void EventSceneUnconsciousYoko_Init(struct EwramData_EntityData *entity)
{
    if (!GameFlag_GetMask(FLAG_PROLOGUE_DONE))
        entity->deleteRequested = 1;
    else if (!GameFlag_GetMask(FLAG_YOKO_RESCUED))
        entity->deleteRequested = 1;
    else if (!Entity_SetupFromObjectTable(entity, 2))
        EntityDelete(entity);
    else
    {
        Anim_StartIndexed(entity, 6, 0, 1);
        Anim_Update(entity);
        entity->flipX = 1;
    }
}
