/*
 * Room objects 0x19-0x1C and the save point prompt (HBlank fade, markers).
 */
#include "save_point_prompt.h"
#include "core.h"
#include "graphics.h"
#include "entity_util.h"
#include "structs/ewram.h"
#include "sound.h"
#include "player_core.h"
#include "bg_and_collision.h"
#include "gameplay.h"
#include "save_point_entity.h"
#include "bg_effects.h"
#include "structs/entity_render_flags.h"
#include "map_flags.h"
#include "save_data.h"
#include "enemy_common.h"
#include "hitbox.h"
#include "math_anim.h"
#include "oam.h"
#include "obj_gfx.h"
#include "palette.h"
#include "save_point.h"
#include "text12.h"
#include "data/data_0E5364.h"
#include "data/data_118B48.h"
#include "elevator_portal.h"
#include "gba/memory.h"
#include "entity_hit.h"
#include "entity_common.h"
#include "constants/hit_flags.h"
#include "constants/songs.h"

/* Object 19: move along a timed path of steps, then despawn. */
struct SpinningBladeStep
{
    s32 time;
    s32 velX;
    s32 velY;
};

#ifndef AOS_PC
extern const struct SpinningBladeStep sSpinningBladeSteps[4];
#endif

/* States of ConveyorSwitch (entity->state). */
enum {
    CONVEYOR_SWITCH_STATE_WAIT = 0,
    CONVEYOR_SWITCH_STATE_PRESSED = 1,
};

/* States of SavePoint (entity->state). */
enum {
    SAVE_POINT_STATE_WAIT_FOR_PLAYER = 0,
    SAVE_POINT_STATE_SHOW_PROMPT = 1,
    SAVE_POINT_STATE_PROMPT = 2,
    SAVE_POINT_STATE_CLOSE_PROMPT = 3,
    SAVE_POINT_STATE_START_LOAD_EFFECT = 10,
    SAVE_POINT_STATE_LOAD_LIGHTS = 11,
    SAVE_POINT_STATE_LOAD_FADE_OUT = 12,
    SAVE_POINT_STATE_LOAD_FADE_IN = 13,
    SAVE_POINT_STATE_START_SAVE_EFFECT = 20,
    SAVE_POINT_STATE_SAVE_LIGHTS = 21,
    SAVE_POINT_STATE_DELETE = 99,
};

static inline s32 SpinningBladeNextStep(struct EwramData_EntityData *entity, s32 step)
{
    const struct SpinningBladeStep *next;
    s32 time;

    entity->state = step;
    next = &sSpinningBladeSteps[step];
    entity->velX.whole = next->velX;
    entity->velY.whole = next->velY;
    if (entity->spawnParam1 != 0)
        entity->velX.whole = -entity->velX.whole;
    time = sSpinningBladeSteps[step].time;
    if (time == 0)
        time = entity->spawnParam0 << 16;
    return time;
}

/** Init: graphics, affine slot, hitboxes, spin direction and the first step. */
void SpinningBladeCreate(struct EwramData_EntityData *entity)
{
    u16 slot;
    const struct SpinningBladeStep *motion;
    if (!Entity_LoadGraphics(entity, sSpinningBladeGfx, sSpinningBladePalette, 0, sSpinningBladeSpriteSheet))
    {
        EntityDelete(entity);
        return;
    }
    slot = ObjAffine_Alloc(1);
    if ((s16)slot < 0)
    {
        EntityDelete(entity);
        return;
    }
    entity->drawFunc = SpinningBlade_Draw;
    entity->affineIndex = slot;
    entity->affine = 1;
    entity->spriteLayer = 10;
    Hit_Enable(entity, 8, SpinningBlade_OnPlayerContact, SpinningBlade_OnHit);
    HitBox_SetAttackRaw(entity, HITBOX(-6, -6, 12, 12));
    HitBox_SetBodyRaw(entity, HITBOX(-6, -6, 12, 12));
    entity->ext.spinningBlade.spin = 0x400;
    entity->flipX = entity->spawnParam1;
    entity->spawnParam1 = entity->flipX;
    if (entity->spawnParam1 != 0) entity->ext.spinningBlade.spin = -entity->ext.spinningBlade.spin;
    entity->spawnParam0 += 14;
    motion = &sSpinningBladeSteps[entity->state];
    entity->velX.whole = motion->velX;
    entity->velY.whole = motion->velY;
    if (entity->spawnParam1 != 0) entity->velX.whole = -entity->velX.whole;
    if (motion->time == 0)
        entity->ext.spinningBlade.stepTime = entity->spawnParam0 << 16;
    else
        entity->ext.spinningBlade.stepTime = motion->time;
    entity->ext.spinningBlade.stepTime >>= 1;
    entity->scrollWithBg = 1;
}

#define OBJ19_STEP(entity, step)                                         \
    {                                                                      \
        s32 time_;                                                         \
        entity->posX.whole += entity->velX.whole;                          \
        entity->posY.whole += entity->velY.whole;                          \
        if (entity->ext.spinningBlade.stepTime > 0)                           \
            { time_ = entity->ext.spinningBlade.stepTime - 0x10000; asm(""); } /* FAKEMATCH: empty asm keeps jump2 from cross-jumping the copies */ \
        else                                                               \
            time_ = SpinningBladeNextStep(entity, step);                        \
        entity->ext.spinningBlade.stepTime = time_;                           \
    }

void SpinningBladeUpdate(struct EwramData_EntityData *entity)
{
    struct HitResult result;

    if (Entity_IsInRect(entity, -0x10, 0, 0x110, 0xB0) == 0)
    {
        entity->hidden = 1;
        return;
    }
    entity->hidden = 0;
    entity->ext.spinningBlade.angle += entity->ext.spinningBlade.spin;
    switch (entity->state)
    {
    case 0:
        OBJ19_STEP(entity, 1);
        break;
    case 1:
        OBJ19_STEP(entity, 2);
        break;
    case 2:
        OBJ19_STEP(entity, 3);
        break;
    case 3:
        OBJ19_STEP(entity, 0);
        break;
    }
    Hit_CheckWithPlayer(&result, entity);
    ObjAffine_Set((s16)entity->ext.spinningBlade.angle, 0x10000, 0x10000, entity->flipX, 0, entity->affineIndex);
}

/**
 * @brief Hit callback of object 0x19: sound 0x69 and a hit effect at a random
 * spot (0..15 px) from the entity.
 */
void SpinningBlade_OnHit(struct EwramData_EntityData *entity)
{
    s32 x;

    PlaySong(SE_METAL_HIT);
    x = (s16)entity->posX.part16.integer + RandomSigned(0x10);
    HitEffect_Spawn(x, (s16)entity->posY.part16.integer + RandomSigned(0x10), 0);
}

/**
 * @brief Draw frame 0 without and frame 1 with affine.
 */
void SpinningBlade_Draw(struct EwramData_EntityData *entity)
{
    entity->affine = 0;
    entity->animFrame = 0;
    Sprite_Draw(entity);
    entity->affine = 1;
    entity->animFrame = 1;
    Sprite_Draw(entity);
}

void ConveyorSwitchCreate(struct EwramData_EntityData *entity)
{
    if (!Entity_LoadGraphicsWide(entity, sConveyorSwitchGfx, sAreaPropsPalette, 1, sConveyorSwitchSpriteSheet))
    {
        EntityDelete(entity);
        return;
    }
    Anim_StartIndexed(entity, 2, 0, 0);
    Anim_Update(entity);
    entity->spriteLayer = 3;
    Hit_Enable(entity, 11, NULL, 0);
    HitBox_SetBodyRaw(entity, HITBOX(-8, -16, 16, 16));
    entity->hit.flags |= HIT_NO_ATTACK;
    entity->hit.flags |= HIT_NO_DAMAGE;
    gEwramData->gameState.conveyorSpeed = -0x14000;
}

void ConveyorSwitchUpdate(struct EwramData_EntityData *entity)
{
    s32 index;
    u16 color;
    const u16 *colors;
    Player_QueueEntity(entity, 0);
    switch (entity->state)
    {
    case CONVEYOR_SWITCH_STATE_WAIT:
        if (gEwramData->playerState.standingPlatform == entity)
        {
            entity->subState ^= 1;
            HitBox_SetBodyRaw(entity, HITBOX(-8, -12, 16, 12));
            Anim_StartIndexed(entity, entity->subState + 2, 0, 0);
            PlaySong(0x133);
            entity->state = CONVEYOR_SWITCH_STATE_PRESSED;
        }
        break;
    case CONVEYOR_SWITCH_STATE_PRESSED:
        if (gEwramData->gameState.conveyorSpeed < 0x14000) gEwramData->gameState.conveyorSpeed += 0x1000;
        break;
    }
    entity->ext.conveyorSwitch.scroll += gEwramData->gameState.conveyorSpeed;
    colors = sConveyorSwitchColors;
    index = ((entity->ext.conveyorSwitch.scroll / 8) >> 16) % 3;
    if (index < 0) index = -index;
    color = colors[index];
    if ((u8)entity->ext.conveyorSwitch.color != color)
    {
        entity->ext.conveyorSwitch.color = color;
        BgPalette_LoadRange(sConveyorSwitchBgPalette, color, 1, 8);
    }
    Anim_Update(entity);
}

/* Object 0x1A has no create or update behavior. */
void EmptyObject1ACreate(struct EwramData_EntityData *entity)
{
}

void EmptyObject1AUpdate(struct EwramData_EntityData *entity)
{
}

/**
 * @brief Unreferenced variant of SavePoint_ShowSavePrompt drawing at row 0x15
 * with a highlighted second text.
 */
void SavePoint_ShowSavePromptLow(void)
{
    s32 y = 0x15;
    s32 i;
    s16 *buf;

    BgPalette_LoadRange(sSavePromptBgPalette, 0, 2, 0xD);
    Text_SetBackgroundColor(3);
    Text12_SetRegion(0, 0, 0x29, 2);
    Text12_ClearRegion();
    Text12_SetCursor(0, 1);
    Text12_Print(Text_GetLocalizedEntry(0x34A), 0);
    Text_SetBackgroundColor(0xD);
    Text12_SetCursor(0x10, 1);
    Text12_Print(Text_GetLocalizedEntry(0x34B), 0);
    Text_SetBackgroundColor(3);
    Text12_SetCursor(0x18, 1);
    Text12_Print(Text_GetLocalizedEntry(0x34D), 0);
    Text_SetBackgroundColor(3);
    {
        s16 *first = (s16 *)gEwramData->sharedScratchBuffer;
        s32 j;
        for (j = 0; j <= 4; j++)
            *first++ = (j + 0xAC) | (s16)0xE200;
        DmaQueue_DirectCopy(10, (u32 *)gEwramData->sharedScratchBuffer,
                           (u32 *)(BG_SCREEN_ADDR(28) + 0xE + ((y + 2) << 6)));
    }
    {
        buf = (s16 *)gEwramData->sharedScratchBuffer;
        for (i = 0; i <= 4; i++)
            *buf++ = (i + 0xCC) | (s16)0xE200;
        DmaQueue_DirectCopy(10, (u32 *)gEwramData->sharedScratchBuffer,
                           (u32 *)(BG_SCREEN_ADDR(28) + 0xE + ((y + 3) << 6)));
    }
    {
        buf = (s16 *)gEwramData->sharedScratchBuffer;
        for (i = 0; i <= 4; i++)
            *buf++ = (i + 0xB2) | (s16)0xE200;
        DmaQueue_DirectCopy(10, (u32 *)gEwramData->sharedScratchBuffer,
                           (u32 *)(BG_SCREEN_ADDR(28) + 0x28 + ((y + 2) << 6)));
    }
    {
        buf = (s16 *)gEwramData->sharedScratchBuffer;
        for (i = 0; i <= 4; i++)
            *buf++ = (i + 0xD2) | (s16)0xE200;
        DmaQueue_DirectCopy(10, (u32 *)gEwramData->sharedScratchBuffer,
                           (u32 *)(BG_SCREEN_ADDR(28) + 0x28 + ((y + 3) << 6)));
    }
    {
        buf = (s16 *)gEwramData->sharedScratchBuffer;
        for (i = 0; i <= 23; i++)
            *buf++ = (i + 0xA0) | (s16)0xE200;
        DmaQueue_DirectCopy(24, (u32 *)gEwramData->sharedScratchBuffer,
                           (u32 *)(BG_SCREEN_ADDR(28) + 0x14 + (y << 6)));
    }
    {
        buf = (s16 *)gEwramData->sharedScratchBuffer;
        for (i = 0; i <= 23; i++)
            *buf++ = (i + 0xC0) | (s16)0xE200;
        DmaQueue_DirectCopy(24, (u32 *)gEwramData->sharedScratchBuffer,
                           (u32 *)(BG_SCREEN_ADDR(28) + 0x14 + ((y + 1) << 6)));
    }
}

/**
 * @brief Print the save prompt texts 0x34A/0x34B/0x34D on BG0 and draw the
 * prompt frame tiles (row 5).
 */
void SavePoint_ShowSavePrompt(void)
{
    s32 y = 5;
    u32 base = BG_SCREEN_ADDR_INT(28);
    s32 i;
    s16 *buf;

    BgPalette_LoadRange(sSavePromptBgPalette, 0, 2, 0xD);
    Text_SetBackgroundColor(0);
    Text12_SetRegion(0, 0, 0x29, 2);
    Text12_ClearRegion();
    Text12_SetCursor(0, 1);
    Text12_Print(Text_GetLocalizedEntry(0x34A), 0);
    Text12_SetCursor(0x10, 1);
    Text12_Print(Text_GetLocalizedEntry(0x34B), 0);
    Text12_SetCursor(0x18, 1);
    Text12_Print(Text_GetLocalizedEntry(0x34D), 0);
    {
        buf = (s16 *)gEwramData->sharedScratchBuffer;
        for (i = 0; i <= 4; i++)
            *buf++ = (i + 0xAC) | (s16)0xE200;
        DmaQueue_DirectCopy(10, (u32 *)gEwramData->sharedScratchBuffer,
                           (u32 *)(BG_SCREEN_ADDR(28) + 0x10 + ((y + 3) << 6)));
    }
    {
        buf = (s16 *)gEwramData->sharedScratchBuffer;
        for (i = 0; i <= 4; i++)
            *buf++ = (i + 0xCC) | (s16)0xE200;
        DmaQueue_DirectCopy(10, (u32 *)gEwramData->sharedScratchBuffer,
                           (u32 *)(BG_SCREEN_ADDR(28) + 0x10 + ((y + 4) << 6)));
    }
    {
        buf = (s16 *)gEwramData->sharedScratchBuffer;
        for (i = 0; i <= 4; i++)
            *buf++ = (i + 0xB2) | (s16)0xE200;
        DmaQueue_DirectCopy(10, (u32 *)gEwramData->sharedScratchBuffer,
                           (u32 *)(BG_SCREEN_ADDR(28) + 0x28 + ((y + 3) << 6)));
    }
    {
        buf = (s16 *)gEwramData->sharedScratchBuffer;
        for (i = 0; i <= 4; i++)
            *buf++ = (i + 0xD2) | (s16)0xE200;
        DmaQueue_DirectCopy(10, (u32 *)gEwramData->sharedScratchBuffer,
                           (u32 *)(BG_SCREEN_ADDR(28) + 0x28 + ((y + 4) << 6)));
    }
    {
        buf = (s16 *)gEwramData->sharedScratchBuffer;
        for (i = 0; i <= 23; i++)
            *buf++ = (i + 0xA0) | (s16)0xE200;
        DmaQueue_DirectCopy(24, (u32 *)gEwramData->sharedScratchBuffer,
                           (u32 *)(BG_SCREEN_ADDR(28) + 0x14 + (y << 6)));
    }
    {
        buf = (s16 *)gEwramData->sharedScratchBuffer;
        for (i = 0; i <= 23; i++)
            *buf++ = (i + 0xC0) | (s16)0xE200;
        DmaQueue_DirectCopy(24, (u32 *)gEwramData->sharedScratchBuffer,
                           (u32 *)(((y + 1) << 6) + ({ register u32 b_ asm("r0") = base; b_ - -0x14; }))); /* FAKEMATCH: pinned register */
    }
}

/**
 * @brief Unreferenced: fill the back H-blank buffer: lines 0..0x23 with 6,
 * 0x24..0x2F with 0x7C + offset, 0x30..0x4F - offset with 0, the rest up to
 * 0x4F with 0x6C + offset, then a 0 terminator, and request the start.
 */
void SavePoint_FillPromptHBlankBuffer(s32 offset)
{
    s32 base = 0xAC;
    s16 *dst = gEwramData->hBlankEffect.hBlankBuffer[1 - gEwramData->hBlankEffect.currentBuffer];
    s32 i;
    s32 gapEnd;

    for (i = 0; i <= 0x23; i++)
        *dst++ = 6;
    for (i = 0; i <= 0xB; i++)
        *dst++ = (s16)(base - 0x30) + offset;
    i = 0x30;
    gapEnd = 0x50 - offset;
    for (; i < gapEnd; i++)
        *dst++ = 0;
    for (; i <= 0x4F; i++)
        *dst++ = (s16)(base - 0x40) + offset;
    *dst = 0;
    gEwramData->hBlankEffect.requestStart = 1;
}

/**
 * @brief Draw the prompt sprite parts at fixed screen positions; frames
 * 0x16/0x17 and 0x19/0x18 follow the yes/no choice yesSelected of the save
 * point in slot ENTITY_PARENT_INDEX.
 */
void SavePoint_DrawPromptMarkers(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *prompt = &gEwramData->entityData[ENTITY_PARENT_INDEX(entity)];

    if (prompt != NULL)
    {
        entity->posX.part16.integer = 0x48;
        entity->posY.part16.integer = 0x26;
        entity->animFrame = 0x15;
        Sprite_Draw(entity);
        entity->posX.part16.integer = 0x39;
        entity->posY.part16.integer = 0x3E;
        if (prompt->ext.savePoint.yesSelected)
            entity->animFrame = 0x16;
        else
            entity->animFrame = 0x17;
        Sprite_Draw(entity);
        entity->posX.part16.integer = 0x99;
        if (prompt->ext.savePoint.yesSelected)
            entity->animFrame = 0x19;
        else
            entity->animFrame = 0x18;
        Sprite_Draw(entity);
    }
}

/**
 * @brief Unreferenced fade step next to the save point code: fade the sprite in
 * (SAVE_POINT_STATE_WAIT_FOR_PLAYER, loading save point palette row 5) or out (SAVE_POINT_STATE_SHOW_PROMPT, restoring
 * the shared row) in 0x2000 steps of fade; return 1 when finished.
 */
s32 SavePoint_StepPromptFade(struct EwramData_EntityData *entity)
{
    s32 done = 0;
    switch (entity->state)
    {
    case 0:
        switch (entity->subState)
        {
        case 0:
            entity->hidden = 0;
            entity->ext.savePointPrompt.fade = 0;
            ObjPalette_LoadRange(sSaveWarpRoomPalette, 5, 1, 14);
            entity->subState++;
            break;
        case 1:
            entity->ext.savePointPrompt.fade += 0x2000;
            if ((s32)entity->ext.savePointPrompt.fade > 0xFFFF)
            {
                entity->ext.savePointPrompt.fade = 0x10000;
                entity->subState++;
            }
            break;
        case 2:
            done = 1;
            break;
        }
        break;
    case 1:
        switch (entity->subState)
        {
        case 0:
            entity->hidden = 0;
            entity->ext.savePointPrompt.fade = 0x10000;
            entity->subState++;
            break;
        case 1:
            entity->ext.savePointPrompt.fade -= 0x2000;
            if ((s32)entity->ext.savePointPrompt.fade <= 0)
            {
                entity->ext.savePointPrompt.fade = 0;
                entity->subState++;
                ObjPalette_LoadRange(sSavePointPalette, 14, 1, 14);
            }
            break;
        case 2:
            entity->hidden = 1;
            done = 1;
            break;
        }
        break;
    }
    return done;
}

/**
 * @brief 5464C | Object 0x1C init: Hud_CloseMessageWindow,
 * Text_SetTileBuffer(VRAM 0x06005000), graphics sSaveWarpRoomGfx (ObjGfx_Find
 * or newly loaded, deleted when neither works) in graphics, palette
 * sSaveWarpRoomPalette to slot 10 (frameBase), affine slot in affine with scale
 * scale, screen position (0x78, 0x50), layer 0x11, Entity_SnapToGround /
 * SavePoint_SpawnAnimParts; plus a helper entity (layer 3, hidden, drawn by
 * SavePoint_DrawPromptMarkers with sprite sSaveWarpRoomSpriteSheet) whose
 * ENTITY_INDEX is kept in byte 1 of hp (SAVE_POINT_MARKERS_INDEX).
 */
void SavePointCreate(struct EwramData_EntityData *entity)
{
    u8 *gfx = sSaveWarpRoomGfx;
    u8 *pal = sSaveWarpRoomPalette;
    s32 graphics;
    struct EwramData_EntityData *child;

    Hud_CloseMessageWindow();
    Text_SetTileBuffer((void *)(VRAM_BASE + 0x5000));
    graphics = ObjGfx_Find(gfx);
    if (graphics < 0 && (graphics = ObjGfx_LoadResource(gfx, 0)) < 0)
    {
        EntityDelete(entity);
        return;
    }
    entity->ext.savePoint.graphics = graphics;
    ObjPalette_LoadRange(pal, 0, 4, 10);
    entity->ext.savePoint.frameBase = 10;
    entity->ext.savePoint.affine = ObjAffine_Alloc(1);
    entity->affineIndex = entity->ext.savePoint.affine;
    ObjAffine_Set(0, entity->ext.savePoint.scale, entity->ext.savePoint.scale, 0, 0, entity->ext.savePoint.affine);
    entity->posX.part16.integer = 0x78;
    entity->posY.part16.integer = 0x50;
    entity->spriteLayer = 0x11;
    Entity_SnapToGround(entity);
    SavePoint_SpawnAnimParts(entity);
    child = EntityCreateInRange(ENTITY_SLOT_OBJECT_FIRST, ENTITY_SLOT_OBJECT_LAST, EntityUpdateNothing);
    if (child != NULL)
    {
        child->hidden = 1;
        child->spriteLayer = 3;
        SAVE_POINT_MARKERS_INDEX(entity) = ENTITY_INDEX(child);
        ENTITY_PARENT_INDEX(child) = ENTITY_INDEX(entity);
        child->drawFunc = SavePoint_DrawPromptMarkers;
        child->updateFunc = EntityUpdateNothing;
        Sprite_Attach(child, sSaveWarpRoomSpriteSheet, entity->ext.savePoint.graphics, 0xE);
    }
}

#define OWNER(e) (&(*ew)->entityData[ENTITY_BYTE_519((e))])

/* Save point / save room object 0x1C. Bg_SetControlIfLevelAllows is declared
 * here with an s32 third parameter: the original caller passes 0x10 - x
 * without narrowing it to u16. */
void SavePointUpdate(struct EwramData_EntityData *entity)
{
    struct EwramData **ew;
    u8 state;
    u16 held = gEwramData->inputData.heldInput;
    u16 pressed = gEwramData->inputData.newInput;
    state = entity->state;
    ew = &gEwramData;

    switch (state)
    {
    case SAVE_POINT_STATE_WAIT_FOR_PLAYER:
    {
        u8 sub = entity->subState;
        if (sub == 0)
        {
            if ((pressed & KEY_UP) && Entity_IsInRect((*ew)->playerState.player, 0x68, 0x80, 0x20, 0x37))
            {
                entity->subState++;
                entity->timer = sub;
                break;
            }
            gEwramData->gameState.stateFlags &= ~STATE_EVENT_RUNNING;
            break;
        }
        {
            s32 r = Player_IsBusy();
            if (r == 0)
            {
                PlaySong(SE_MENU_SELECT);
                BgPalette_StopColorFade();
                ObjPalette_StopColorFade();
                RedSoul_CancelAll();
                gEwramData->gameState.stateFlags |= STATE_EVENT_RUNNING;
                SavePoint_ShowSavePrompt();
                Player_RestoreHPAndMP();
                gEwramData->startPauseEnabled = 0;
                entity->ext.savePoint.yesSelected = 1;
                entity->subState = r;
                entity->state++;
                break;
            }
            if (entity->timer == 3)
                entity->subState = 0;
        }
        break;
    }
    case SAVE_POINT_STATE_SHOW_PROMPT:
    {
        struct EwramData_EntityData *owner = OWNER(entity);
        ObjPalette_LoadRange(sSaveWarpRoomPalette, 4, 1, 0xE);
        owner->hidden = 0;
        entity->state++;
        break;
    }
    case SAVE_POINT_STATE_PROMPT:
    {
        s32 ab = pressed & 3;
        if (ab)
        {
            if ((held & 1) && entity->ext.savePoint.yesSelected)
            {
                struct EwramData *base = *ew;
                SaveData_StorePlayerPosition(&base->gameState);
                SaveData_UpdateSlotSummary(&base->gameState);
                if (!SaveData_SaveSlotToSram(base->gameState.currentSaveSlot))
                {
                    struct EwramData_EntityData *owner;
                    Text_SetDefaultColors();
                    entity->timer = 0;
                    entity->state = SAVE_POINT_STATE_START_SAVE_EFFECT;
                    entity->ext.savePoint.flags |= SAVE_POINT_FLAG_SAVED;
                    PlaySong(SE_MENU_SELECT);
                    owner = OWNER(entity);
                    ObjPalette_LoadRange(sSavePointPalette, 5, 1, 0xE);
                    owner->hidden = 1;
                    Text12_ClearRegion();
                    break;
                }
                else
                {
                    struct EwramData_EntityData *owner;
                    PlaySong(SE_MENU_DENIED);
                    owner = OWNER(entity);
                    ObjPalette_LoadRange(sSavePointPalette, 5, 1, 0xE);
                    owner->hidden = 1;
                    Text12_ClearRegion();
                    BgPalette_LoadRange(sSavePromptBgPalette, 0, 2, 0xD);
                    Text_SetBackgroundColor(2);
                    (*ew)->startPauseEnabled = 1;
                    entity->timer = 0;
                    entity->state = SAVE_POINT_STATE_WAIT_FOR_PLAYER;
                    break;
                }
            }
            PlaySong(SE_MENU_BACK);
            entity->state++;
            break;
        }
        if ((held & KEY_RIGHT) && entity->ext.savePoint.yesSelected)
        {
            PlaySong(SE_MENU_CURSOR);
            entity->ext.savePoint.yesSelected = ab;
            break;
        }
        if (!(held & KEY_LEFT))
            break;
        if (entity->ext.savePoint.yesSelected)
            break;
        PlaySong(SE_MENU_CURSOR);
        entity->ext.savePoint.yesSelected = 1;
        break;
    }
    case SAVE_POINT_STATE_CLOSE_PROMPT:
    {
        struct EwramData_EntityData *owner = OWNER(entity);
        ObjPalette_LoadRange(sSavePointPalette, 5, 1, 0xE);
        owner->hidden = 1;
        Text12_ClearRegion();
    }
        (*ew)->startPauseEnabled = 1;
        entity->timer = 0;
        entity->state = SAVE_POINT_STATE_WAIT_FOR_PLAYER;
        break;
    case SAVE_POINT_STATE_LOAD_LIGHTS:
    {
        if (SAVE_POINT_LIGHTS_IN_DONE(entity) == 0)
        {
            if (SAVE_POINT_LIGHTS_OUT_DONE(entity) == 0)
            {
                entity->ext.savePoint.scale += 0x800;
                if (entity->ext.savePoint.scale > 0xFFFF)
                    entity->ext.savePoint.scale = 0x10000;
                break;
            }
            entity->ext.savePoint.scale -= 0xCC;
            if (entity->ext.savePoint.scale <= 0)
                entity->ext.savePoint.scale = 0;
            break;
        }
        Bg_SetControlIfLevelAllows(3, 0x50, 0x3FBF);
        Bg_SetControlIfLevelAllows(3, 0x54, 0);
        entity->timer = 0;
        entity->state++;
        break;
    }
    case SAVE_POINT_STATE_LOAD_FADE_OUT:
        Bg_SetControlIfLevelAllows(3, 0x54, entity->timer >> 2);
        if (entity->timer > 0x3F)
        {
            entity->hidden = 1;
            entity->timer = 0;
            entity->state++;
        }
        break;
        entity->timer = 0;
        entity->state++;
        break;
    case SAVE_POINT_STATE_LOAD_FADE_IN:
        Bg_SetControlIfLevelAllows(3, 0x54, 0x10 - entity->timer);
        if (entity->timer <= 0xF)
            break;
        gEwramData->gameState.stateFlags &= ~STATE_EVENT_RUNNING;
        entity->state = SAVE_POINT_STATE_DELETE;
        break;
    case SAVE_POINT_STATE_START_LOAD_EFFECT:
    case SAVE_POINT_STATE_START_SAVE_EFFECT:
        if (SAVE_POINT_SAVE_DONE(entity) != 1)
            break;
        SavePoint_SpawnOrbitLights(entity);
        BgPalette_LoadRange(sSavePointBgResource + 0x378, 0xC, 2, 2);
        entity->state++;
        PlaySong(0xF6);
        break;
    case SAVE_POINT_STATE_SAVE_LIGHTS:
    {
        if (SAVE_POINT_LIGHTS_IN_DONE(entity) == 0)
        {
            if (SAVE_POINT_LIGHTS_OUT_DONE(entity) == 0)
            {
                entity->ext.savePoint.scale += 0x800;
                if (entity->ext.savePoint.scale > 0xFFFF)
                    entity->ext.savePoint.scale = 0x10000;
                if (entity->subState == 0)
                {
                    entity->subState = 1;
                    entity->timer = 0;
                }
            }
            else
            {
                entity->ext.savePoint.scale -= 0xCC;
                if (entity->ext.savePoint.scale <= 0)
                    entity->ext.savePoint.scale = 0;
            }
        }
        switch (entity->subState)
        {
        case 0:
            break;
        case 1:
            if (entity->timer == 0xE)
            {
                Bg_SetControlIfLevelAllows(3, 0x50, 0x3FBF);
                Bg_SetControlIfLevelAllows(3, 0x54, 0);
                entity->timer = 0;
                entity->subState++;
            }
        case 2:
            Bg_SetControlIfLevelAllows(3, 0x54, entity->timer >> 1);
            if (entity->timer > 0x1F)
            {
                Bg_SetControlIfLevelAllows(3, 0x54, 0x10);
                entity->subState++;
                entity->timer = 0;
            }
            break;
        case 3:
            Bg_SetControlIfLevelAllows(3, 0x54, 0x10 - (entity->timer >> 3));
            if (entity->timer > 0x3F)
                entity->subState++;
            break;
        case 4:
            if (SAVE_POINT_LIGHTS_IN_DONE(entity) == 1)
            {
                (*ew)->gameState.stateFlags &= ~STATE_EVENT_RUNNING;
                Bg_SetControlIfLevelAllows(3, 0x54, 0);
                entity->timer = 0;
                entity->subState = 0;
                entity->state = SAVE_POINT_STATE_DELETE;
            }
            break;
        }
        break;
    }
    case SAVE_POINT_STATE_DELETE:
    {
        struct EwramData_EntityData *owner = OWNER(entity);
        ObjPalette_LoadRange(sSavePointPalette, 5, 1, 0xE);
        owner->hidden = 1;
        Text12_ClearRegion();
        entity->deleteRequested = 1;
        (*ew)->startPauseEnabled = 1;
        break;
    }
    }

    if (entity->state != SAVE_POINT_STATE_WAIT_FOR_PLAYER)
        SetPlayerInput(1, 0x40);
    ObjAffine_Set(0, entity->ext.savePoint.scale, entity->ext.savePoint.scale, 0, 0, entity->ext.savePoint.affine);
    entity->timer++;
    if ((u8)(entity->timer % 3) == 0 && SAVE_POINT_SAVE_DONE(entity) != 1)
    {
        u8 *blink = &SAVE_POINT_BLINK(entity);
        *blink = 1 - *blink;
        if (*blink)
            BgPalette_LoadRange(sSavePointBgResource + 0x378, 0xA, 2, 2);
        else
            BgPalette_LoadRange(sSavePointBgResource + 0x378, 2, 2, 2);
    }
}
