/*
 * Player (Soma): new game / entity init, collision corrections and floor probes, ground / air / ladder / swim movement, ceiling impact, dive attack, jumps, red soul cast and weapon input, knockback, status reactions, bat flight, death and scripted animations.
 */
#include "player_soma.h"
#include "player_entity.h"
#include "core.h"
#include "bg_and_collision.h"
#include "bg_effects.h"
#include "player_core.h"
#include "soul_inventory.h"
#include "player_effects.h"
#include "player_level.h"
#include "graphics.h"
#include "gameplay.h"
#include "sound.h"
#include "gba.h"
#include "macros.h"
#include "constants/main.h"
#include "data/interrupt_table.h"
#include "data/debug_font.h"
#include "structs/agb_sram.h"
#include "structs/ewram.h"
#include "structs/main.h"
#include "map_flags.h"
#include "blue_souls.h"
#include "damage_numbers.h"
#include "effects.h"
#include "enemy_common.h"
#include "hitbox.h"
#include "item_menu.h"
#include "math_anim.h"
#include "menu_common.h"
#include "obj_gfx.h"
#include "palette.h"
#include "red_soul_skills_shared.h"
#include "system_menus.h"
#include "data/data_0E0B68.h"
#include "data/data_118B48.h"
#include "data/data_4F0B18.h"
#include "player_physics.h"
#include "constants/hit_flags.h"
#include "constants/songs.h"
#include "constants/player_states.h"

/* entity->subState of Soma_UpdateBatForm */
enum {
    BAT_FORM_START = 0,
    BAT_FORM_FLY = 1,
    BAT_FORM_END = 2,
};

/* entity->subState of Soma_UpdateTransformationDash */
enum {
    TRANSFORM_DASH_START = 0,
    TRANSFORM_DASH_CHARGE = 1,
    TRANSFORM_DASH_WIND_UP = 2,
    TRANSFORM_DASH_DASH = 3,
    TRANSFORM_DASH_BRAKE_START = 4,
    TRANSFORM_DASH_BRAKE = 5,
};

static inline s32 CeilingCorrectionAt(s16 x, s16 y, s32 dx, s32 dy)
{
    return CeilingCorrection(x + dx, y + dy);
}

static inline s32 AddOffset(s16 pos, s32 offset)
{
    return pos + offset;
}

static inline s32 TestBits(s32 value, s32 bits)
{
    return value & bits;
}

static inline void Entity_AddY(struct EwramData_EntityData *entity, s16 dy)
{
    entity->posY.part16.integer += dy;
}

#ifndef AOS_3DS
extern void (*sPlayerInitFuncs[])(struct EwramData_EntityData *);
#endif
extern const EntityFunc sPlayerUpdateFuncs[];

s32 Soma_TryAirJump(struct EwramData_EntityData *entity);
void Soma_TryStartDiveAttack(struct EwramData_EntityData *entity);
void Soma_UpdateVerticalMovement(struct EwramData_EntityData *entity);
void Soma_UpdateVerticalMovement(struct EwramData_EntityData *entity);
void Soma_UpdateVerticalMovement(struct EwramData_EntityData *entity);
void Soma_UpdateVerticalMovement(struct EwramData_EntityData *entity);

/**
 * @brief When currentLevel is zero, initialize equipment, inventory,
 * base stats, button settings, HP/MP and the starting area/room
 * coordinates. Leave an already initialized level unchanged.
 */
void Player_InitNewGameIfNeeded(void)
{
    if (gEwramData->playerStatus.currentLevel == 0)
    {
        Player_ClearEquipmentAndSoulLists();

        gEwramData->playerStatus.equippedRedSoul = 0;
        gEwramData->playerStatus.equippedBlueSoul = 0;
        gEwramData->playerStatus.equippedYellowSoul = 0;

        Player_EquipItem(2, 0);
        Player_EquipItem(0, 0);
        Player_EquipItem(1, 0xFF);
        gEwramData->playerStatus.weaponInventory[0] = 1;
        gEwramData->playerStatus.armorInventory[0] = 1;
        Player_InitBaseLevelStats();
        ButtonConfig_ResetDefaults();

        gEwramData->playerStatus.currentHP = gEwramData->playerStatus.maxHP;
        gEwramData->playerStatus.currentMP = gEwramData->playerStatus.maxMP;

        gEwramData->gameState.currentArea = 0;
        gEwramData->gameState.currentRoom = 0;

        gEwramData->gameState.savedCameraX = 0x110;
        gEwramData->gameState.savedCameraY = 0x230;
        gEwramData->gameState.savedPlayerX = 0xD0;
        gEwramData->gameState.savedPlayerY = 0x6F;
    }
}

/**
 * @brief Initialize the character-0 player entity graphics, palette, animation,
 * body box, draw callback and contact setup. Entry 0 of sPlayerInitFuncs.
 */
void Soma_InitEntity(struct EwramData_EntityData *entity)
{
    s32 gfx;
    s32 palette;
    struct PlayerBodyBox unk_0;

    gfx = ObjGfx_LoadResource(sSomaGfx, 0x10000);
    ObjPalette_LoadRange(sSomaPalette, 0, 1, 0);
    Sprite_Attach(entity, sSomaSpriteSheet, gfx, 0);
    entity->animScriptIndex = 0xFF;
    unk_0 = *sSomaStandingBodyBox;
    if (!(gEwramData->playerState.actionLockFlags & ACTION_LOCK_ANIMATION) && (entity->animScriptIndex != 0))
    {
        Anim_StartIndexed(entity, 0, 3, 1);
        HitBox_SetBody(entity, &unk_0);
        entity->ext.player.requestedAnim = 0xFF;
        entity->ext.player.actionFlags &= ~PLAYER_ACTION_ANIM_FINISHED;
        palette = sSomaAnimPalettes[0];
        if (entity->ext.player.animPalette != palette)
        {
            entity->ext.player.animPalette = palette;
            ObjPalette_LoadRange(sSomaPalette, palette, 1, 0);
        }
    }
    Anim_Update(entity);
    entity->drawFunc = Player_DrawWithOffset;
    Hit_Enable(entity, 1, Player_MarkAttackContact, 0);
    HitBox_SetBody(entity, &sSomaStandingBodyBox);
    entity->hit.flags |= HIT_NO_ATTACK;
    gEwramData->playerStatus.soulStateFlags = 0;
}

/**
 * @brief Initialize the character-1 player entity, level/equipment, graphics,
 * palettes and linked weapon setup. Entry 1 of sPlayerInitFuncs.
 */
void Julius_InitEntity(struct EwramData_EntityData *entity)
{
    s32 gfx;
    s32 i;

    ButtonConfig_ResetDefaults();
    if (gEwramData->playerStatus.currentLevel > 1)
    {
        Player_SetLevel(1);
    }

    gfx = ObjGfx_LoadResource(sJuliusFrameList, 0x10000);
    ObjPalette_LoadRange(sJuliusEntityPalette, 0, 1, 0);
    Sprite_Attach(entity, sJuliusSpriteSheet, gfx, 0);

    entity->animScriptIndex = 0xFF;
    Player_TryStartAnimation(entity, 0, 1);
    Anim_Update(entity);

    entity->drawFunc = Player_DrawMirrored;
    Hit_Enable(entity, 1, Player_MarkAttackContact, 0);
    Entity_UpdateBoxes(entity);

    gEwramData->playerStatus.soulStateFlags = SOUL_STATE_SINK_IN_WATER;
    Player_SetAbility(5, 1);

    for (i = 0; i < 8; i++)
    {
        gEwramData->playerState.activeBlueSoulEntities[i] = 0;
    }

    Hit_SetTimerOverride(0, 0x1E);
    Player_EquipItem(2, 0x32);
    Player_EquipItem(0, 0xFF);
    Player_EquipItem(1, 0xFF);
    Player_EquipSoulsAndRestore(0, 0, 0);

    ObjGfx_LoadResource(sJuliusGfx, 0x10000);
    ObjPalette_LoadRange(sJuliusPalette, 0, 1, 2);
    ObjPalette_LoadRange(sJuliusPalette, 1, 1, 3);
    EntityDelete(&gEwramData->entityData[ENTITY_SLOT_PLAYER_ICON]);

    EntityCreateInRange(ENTITY_SLOT_PLAYER_ICON, ENTITY_SLOT_PLAYER_ICON, Julius_UpdateSubweaponIcon);
    PLAYER_JULIUS_OVERLAY(entity) = Julius_CreateOverlaySprite();
    gEwramData->playerState.whipChain = Whip_CreateChain(0x01300000, 0, sJuliusGfx, PLAYER_JULIUS_OVERLAY(entity));
    Whip_DeactivateChain(gEwramData->playerState.whipChain);
}

#ifdef AOS_3DS
static const EntityFunc nativePlayerInit[] = { Soma_InitEntity, Julius_InitEntity };
#endif

/**
 * @brief 1487C | Create the player entity for the current character
 *
 * Resets the player's soul/weapon state, creates entity slot 0 with the
 * character's update function (sPlayerUpdateFuncs) and runs its init
 * function (sPlayerInitFuncs); gEwramData->playerState.player points to it.
 *
 * @param unused Unused
 */
void Player_Create(s32 unused)
{
    struct EwramData_EntityData *player;

    gEwramData->playerState.nbrActiveRedSoulEntities = 0;
    gEwramData->playerState.weaponGfx = -1;
    gEwramData->playerState.redSoulGfx = -1;
    gEwramData->playerState.blueSoulGfx = -1;
    gEwramData->playerState.weaponEntities[0] = 0;
    gEwramData->playerState.whipChain = 0;
    gEwramData->playerState.cachedWeaponGraphicsIndices[0] = -1;
    gEwramData->playerState.cachedWeaponGraphicsIndex1 = -1;

    RedSoul_CancelAll();
    BlueSoul_StopAll();

    player = EntityCreateInRange(ENTITY_SLOT_PLAYER, ENTITY_SLOT_PLAYER, sPlayerUpdateFuncs[gEwramData->playerStatus.currentCharacter]);
#ifdef AOS_3DS
    nativePlayerInit[gEwramData->playerStatus.currentCharacter](player);
#else
    sPlayerInitFuncs[gEwramData->playerStatus.currentCharacter](player);
#endif
    gEwramData->playerState.player = player;
    gEwramData->playerState.enemyTarget = player;

    Player_ClearStatusEffects(7);
    player->scrollWithBg = 1;
    player->spriteLayer = 0xE;
    player->ext.player.actionFlags = PLAYER_ACTION_ON_GROUND | PLAYER_ACTION_ANIM_FINISHED;
    /* address of the default wall probe offset list (s8 offsets) */
    player->ext.player.wallProbes = (u32)sSomaWallProbesStand;

    Player_CopyBaseStats();
    gEwramData->playerState.cameraAnchorX = 0x78;
    gEwramData->playerState.cameraAnchorY = 0x6F;
    gEwramData->playerState.collisionQueueCount = 0;
    player->ext.player.requestedAnim = 0xFF;
    player->ext.player.drawOffsetX = 0;
    player->ext.player.drawOffsetY = 0;
    player->ext.player.floorKind = 0xFF;
    player->ext.player.weaponSlot = 0;
    gEwramData->playerState.wallProbeCount = 4;
    gEwramData->playerState.wallProbeY0 = 0xF8;
    gEwramData->playerState.wallProbeY1 = 0xF4;
    gEwramData->playerState.wallProbeY2 = 0xEC;
    gEwramData->playerState.wallProbeY3 = 0xE4;
    gEwramData->playerState.actionLockFlags = 0;
    HudHPNumber_Create();
    gEwramData->gameState.timeStopTimer = 0;
}

/* Player collision with the tile map, the carrying object and moving platforms. */

static inline void PlayerCollision(struct EwramData_EntityData *entity)
{
    s32 flag = 0;
    u16 left = 0;
    u16 right = 0;
    s32 dir = 0;
    s32 useObjects = 1;
    s32 velX = entity->velX.whole + PLAYER_CONVEYOR_VELOCITY(entity);
    s16 x, y;
    u16 below;
    s16 c;
    /* One variable serves as ceiling flag, stair probe offset and step height;
       sharing it is required for the original register allocation. */
    s16 probe;
    s8 *offsets;
    s32 count;
    s32 i;
    u32 flagsA, flagsB, flagsC, flagsD, flagsE;

    gIwramData.objectFloorContact = 0;
    x = GetEntityRoomXPositionInteger(entity);
    y = GetEntityRoomYPositionInteger(entity);
    FLAGS(entity) &= ~(PLAYER_ACTION_HEAD_ABOVE_WATER | PLAYER_ACTION_SNAPPED_TO_FLOOR | PLAYER_ACTION_CEILING_ABOVE);
    if (CeilingCorrection(X, Y - 0x21) != 0)
        FLAGS(entity) |= PLAYER_ACTION_CEILING_ABOVE;
    if (gEwramData->playerStatus.soulStateFlags & SOUL_STATE_WALK_ON_WATER)
    {
        if (Collision_IsPointSolid(X - 5, Y - 7) == 0 && Collision_IsPointSolid(X + 5, Y - 7) == 0)
            flag = 1;
    }
    below = FloorProbe(X, Y + 1, 0);
    c = below;
    {
        struct EwramData_EntityData *object = gEwramData->playerState.solidObject;

        if (object != NULL || gEwramData->playerState.collisionQueueCount != 0)
        {
            s32 dx = 0;

            if (object != NULL)
            {
                s32 (*push)(struct EwramData_EntityData *, s16, s16) = FUNCS(object)->push;

                if (Player_GetSolidObjectFlags() & 1)
                    useObjects = 0;
                dx = push(gEwramData->playerState.solidObject, x, Y + 1);
                if (dx != 0)
                {
                    entity->accelX.whole = 0;
                    entity->posX.whole += dx;
                    velX += dx;
                }
            }
            if (gEwramData->playerState.collisionQueueCount != 0 && dx == 0)
            {
                if (gEwramData->playerState.standingPlatform != NULL)
                    dx = PlatformVelocityX();
                if (dx != 0)
                {
                    entity->posX.whole += dx;
                    velX += dx;
                }
            }
        }
    }
    offsets = (s8 *)entity->ext.player.wallProbes;
    count = offsets[0];
    if (velX < 0)
    {
        for (i = 0; i < count; i++)
        {
            s16 d = WallLeftCorrection(X - 8, Y + offsets[i + 1]);

            if (d != 0)
            {
                entity->posX.whole += d << 16;
                flagsA = FLAGS(entity);
                if (flagsA & PLAYER_ACTION_HURT)
                {
                    entity->accelX.whole = 0;
                    entity->velX.whole = 0;
                    FLAGS(entity) = flagsA | PLAYER_ACTION_TOUCHING_WALL;
                    break;
                }
                entity->velX.whole = -entity->velX.whole;
                entity->velX.whole /= 4;
                entity->accelX.whole = -entity->accelX.whole;
                FLAGS(entity) = flagsA | PLAYER_ACTION_TOUCHING_WALL;
                break;
            }
        }
        dir = -1;
    }
    else if (velX > 0)
    {
        for (i = 0; i < count; i++)
        {
            s16 d = WallRightCorrection(X + 8, Y + offsets[i + 1]);

            if (d != 0)
            {
                entity->posX.whole += d << 16;
                flagsB = FLAGS(entity);
                if (flagsB & PLAYER_ACTION_HURT)
                {
                    entity->accelX.whole = 0;
                    entity->velX.whole = 0;
                    FLAGS(entity) = flagsB | PLAYER_ACTION_TOUCHING_WALL;
                    break;
                }
                entity->velX.whole = -entity->velX.whole;
                entity->velX.whole /= 4;
                entity->accelX.whole = -entity->accelX.whole;
                FLAGS(entity) = flagsB | PLAYER_ACTION_TOUCHING_WALL;
                break;
            }
        }
        dir = 1;
    }
    x = GetEntityRoomXPositionInteger(entity);
    if (CeilingCorrection(X - 5, Y - 0x14) != 0 || CeilingCorrection(X + 5, Y - 0x14) != 0)
        FLAGS(entity) |= PLAYER_ACTION_LOW_CEILING | PLAYER_ACTION_CEILING_ABOVE;
    else
        FLAGS(entity) &= ~PLAYER_ACTION_LOW_CEILING;
    if (TIMER(entity) != 0)
        TIMER(entity)--;
    probe = SolidPair(X, Y - 0x19);
    if (SolidPair(X, Y - 8))
    {
        if (!(FLAGS(entity) & PLAYER_ACTION_TOUCHING_WATER))
        {
            if (entity->velY.whole > Q16(1.5))
                Player_SpawnSurfaceEffect(0);
            if (entity->velY.whole > 0 && (gEwramData->playerStatus.soulStateFlags & SOUL_STATE_SINK_IN_WATER))
            {
                entity->velY.whole >>= 2;
                entity->accelY.whole = 0;
            }
        }
        FLAGS(entity) |= PLAYER_ACTION_TOUCHING_WATER;
    }
    else
    {
        if (probe == 0 && (FLAGS(entity) & PLAYER_ACTION_TOUCHING_WATER) && entity->velY.whole < -Q16(1.5))
            Player_SpawnSurfaceEffect(2);
        FLAGS(entity) &= ~PLAYER_ACTION_TOUCHING_WATER;
    }
    if (probe != 0)
    {
        FLAGS(entity) = (FLAGS(entity) & ~(PLAYER_ACTION_AIR_JUMP_USED | PLAYER_ACTION_SWIMMING))
            | PLAYER_ACTION_SUBMERGED | PLAYER_ACTION_SWIMMING;
        if (Collision_IsPointSolid(X, Y - 0x1A) == 0)
            FLAGS(entity) |= PLAYER_ACTION_HEAD_ABOVE_WATER;
    }
    else
    {
        flagsC = FLAGS(entity);
        if (flagsC & PLAYER_ACTION_SWIMMING)
        if (!(flagsC & PLAYER_ACTION_HIGH_JUMP))
        {
            if (!(flagsC & PLAYER_ACTION_SWIM_STROKE))
                entity->velY.whole = 0;
            FLAGS(entity) &= ~PLAYER_ACTION_SWIM_STROKE;
        }
        FLAGS(entity) &= ~(PLAYER_ACTION_SUBMERGED | PLAYER_ACTION_SWIMMING);
    }
    flagsD = FLAGS(entity);
    if (flagsD & PLAYER_ACTION_SWIMMING)
    {
        if ((gEwramData->playerStatus.soulStateFlags & SOUL_STATE_SINK_IN_WATER) || (flagsD & PLAYER_ACTION_IN_CURRENT))
            FLAGS(entity) = flagsD & ~PLAYER_ACTION_SWIMMING;
        else
            FLAGS(entity) = flagsD & ~PLAYER_ACTION_CROUCHING;
    }
    entity->ext.player.onStairs = 0;
    if (dir != 0)
    {
        /* The stair search reuses the wall loop counter. */
        probe = 0;
        for (i = 4; i != 0; i--)
        {
            if (Collision_GetPushUpFiltered(X + probe, Y + 1, flag) != 0)
            {
                if (StairKind(TILE_FLAGS) == 1)
                {
                    entity->ext.player.onStairs = 1;
                    break;
                }
            }
            probe += dir;
        }
    }
    if (!(FLAGS(entity) & PLAYER_ACTION_ON_GROUND))
    {
        if (entity->velY.whole <= 0)
        {
            probe = FloorProbe(X, Y, flag);

            if (IsSoftFloor() && probe != 0 && gIwramData.objectFloorContact == 0)
                entity->posY.whole += probe << 16;
        }
    }
    if (entity->velY.whole < 0)
        return;
    if (TIMER(entity) != 0)
        return;
    dir = 0;
    FLAGS(entity) = (FLAGS(entity) & ~PLAYER_ACTION_ON_SLOPE) | PLAYER_ACTION_ON_DROP_THROUGH_FLOOR;
    entity->ext.player.slopeLevel = 0;
    c = FloorProbe(X, Y + 1, flag);
    UpdateFloorFlags(entity);
    if (c == 0)
        c = below;
    if (!useObjects)
    {
        left = TileFloorProbe(X - 5, Y + 1, flag);
        UpdateFloorFlags(entity);
        right = TileFloorProbe(X + 5, Y + 1, flag);
        UpdateFloorFlags(entity);
    }
    else
    {
        left = FloorProbe(X - 5, Y + 1, flag);
        UpdateFloorFlags(entity);
        right = FloorProbe(X + 5, Y + 1, flag);
        UpdateFloorFlags(entity);
    }
    flagsE = FLAGS(entity);
    if (flagsE & PLAYER_ACTION_SWIMMING)
    {
        FLAGS(entity) = flagsE | PLAYER_ACTION_AIRBORNE;
        if (Collision_IsPointSolid(X, Y) != 0)
        {
            if (FLAGS(entity) & PLAYER_ACTION_HEAD_ABOVE_WATER)
                return;
            if (Collision_IsPointSolid(X, Y - 0x1E) != 0)
                return;
        }
    }
    {
        s32 sc = c;

        if (sc != 0 && CanSnap(entity, sc))
        {
            s32 dy = (c << 16) + 0x10000;

            entity->posY.whole += dy;
            dir = 1;
            FLAGS(entity) |= PLAYER_ACTION_SNAPPED_TO_FLOOR;
        }
    }
    if (!(FLAGS(entity) & PLAYER_ACTION_AIRBORNE))
    {
        c = FloorProbe(X, Y + 7, flag);
        if (dir == 0)
        {
            if (c != 0)
            {
                entity->posY.whole += (c + 7) << 16;
                dir = 1;
                FLAGS(entity) |= PLAYER_ACTION_SNAPPED_TO_FLOOR;
            }
        }
    }
    if (dir == 0)
    {
        s32 sl = (s16)left;

        if (sl != 0 && CanSnap(entity, sl))
        {
            if (!(FLAGS(entity) & PLAYER_ACTION_ON_SLOPE))
            {
                s32 dy = (left << 16) + 0x10000;
                entity->posY.whole += dy;
                dir = 1;
            }
        }
        if (dir == 0)
        {
            s32 sr = (s16)right;

            if (sr != 0 && CanSnap(entity, sr))
            {
                if (!(FLAGS(entity) & PLAYER_ACTION_ON_SLOPE))
                {
                    s32 dy = (right << 16) + 0x10000;
                    entity->posY.whole += dy;
                }
            }
        }
    }
    /* The goto layout reproduces the original block order: the
       "no floor" exit sits between the two arms of the landing flag update. */
    if (c == 0 && left == 0 && right == 0)
        goto noFloor;
    {
        s32 sc = c;

        if (!CanLand(entity, sc))
            return;
        if (!IsLanding(entity, sc))
            return;
        FLAGS(entity) |= PLAYER_ACTION_ON_GROUND;
        entity->ext.player.airTime = 0;
        if (Weapon_KeepsAttackOnLanding() == 0)
            goto plainLanding;
        FLAGS(entity) &= ~(PLAYER_ACTION_ANY_AIR | PLAYER_ACTION_RED_SOUL | PLAYER_ACTION_BLUE_SOUL
            | PLAYER_ACTION_ANIM_FINISHED);
        goto landed;
    noFloor:
        FLAGS(entity) &= ~PLAYER_ACTION_ON_GROUND;
        return;
    plainLanding:
        FLAGS(entity) &= ~(PLAYER_ACTION_ANY_AIR | PLAYER_ACTION_ANY_ATTACK | PLAYER_ACTION_ANIM_FINISHED);
    landed:
        entity->timer = 0;
        PlaySong(0xBB);
        entity->posY.part16.fraction = 0;
        if ((gEwramData->playerState.actionLockFlags & ACTION_LOCK_LANDING) || (gEwramData->playerStatus.statusEffects & STATUS_EFFECT_PETRIFY))
        {
            entity->velY.whole = 0;
            entity->accelY.whole = 0;
            return;
        }
        if (entity->velY.whole > Q16(6.25) || (FLAGS(entity) & PLAYER_ACTION_HURT))
        {
            FLAGS(entity) |= PLAYER_ACTION_HEAVY_LANDING;
            if (Weapon_KeepsAttackOnLanding() != 0)
                FLAGS(entity) &= ~PLAYER_ACTION_ANY_ATTACK;
            PlaySong(0xBB);
            SetPlayerAnimBox(entity, 0x13, sSomaCrouchBodyBoxes, 0);
            entity->state = PLAYER_STATE_HEAVY_LANDING;
        }
        else if (!(FLAGS(entity) & PLAYER_ACTION_WEAPON_ATTACK) || Weapon_KeepsAttackOnLanding() == 0)
        {
            if (!(gEwramData->inputData.playerHeldInput & KEY_ALL_DIRECTIONS)
             && !((gEwramData->playerStatus.jumpButton | gEwramData->playerStatus.attackButton | gEwramData->playerStatus.abilityButton | gEwramData->playerStatus.guardianButton) & gEwramData->inputData.playerNewInput))
                SetPlayerBox(entity, 0xD, sSomaAirborneBodyBox);
            if (gEwramData->inputData.playerHeldInput & (KEY_LEFT | KEY_RIGHT))
                SetPlayerAnimBox(entity, 1, sSomaStandingBodyBox, 1);
            entity->state = PLAYER_STATE_NORMAL;
        }
    }
    entity->velY.whole = 0;
    entity->accelY.whole = 0;
}

/**
 * @brief Resolve Soma collision against the tile map, carrying-object callbacks
 * and moving platforms through the existing inline reconstruction.
 */
void Soma_ResolveWorldCollision(struct EwramData_EntityData *entity)
{
    PlayerCollision(entity);
}

/**
 * @brief Push the player out of terrain when leaving PLAYER_STATE_BAT_FORM:
 * floor probe at +7 px, ceiling probes at -15/-31 px and walls
 * at +-8 px from the sSomaOffsets offsets. A wall bounce reverses and
 * quarters velX unless HURT; sets TOUCHING_WALL.
 */
void Soma_ResolveBatExitCollision(struct EwramData_EntityData *entity)
{
    u16 x = GetEntityRoomXPositionInteger(entity);
    u16 y = GetEntityRoomYPositionInteger(entity);
    s16 c;
    s32 i;
    s8 *offsets;
    s32 count;
    u16 probe;
    s32 r;
    u32 flags;

    s16 d;

    c = FloorProbe(X, Y + 7, 0);
    if ((s16)c != 0)
    {
        r = c + 7;
        r <<= 16;
        goto adjust;
    found:
        r = d << 16;
    adjust:
        entity->posY.whole += r;
        entity->velY.whole = 0;
        y = GetEntityRoomYPositionInteger(entity);
        goto walls;
    zero_left:
        entity->accelX.whole = 0;
        entity->velX.whole = 0;
        goto hit_left;
    zero_right:
        entity->accelX.whole = 0;
        entity->velX.whole = 0;
        goto hit_right;
    }
    for (i = 15; i <= 31; i += 16)
    {
        s32 top = Y;

        d = CeilingCorrection(X, top - i);

        if (d != 0)
            goto found;
    }

walls:
    probe = 0;
    offsets = (s8 *)sSomaOffsets;
    count = offsets[0];
    for (i = 0; i < count; i++)
    {
        s16 d = WallLeftCorrection(AddOffset(X, -8), AddOffset(Y, offsets[i + 1]));

        probe = d;
        if (d != 0)
        {
            entity->posX.whole += d << 16;
            flags = FLAGS(entity);
            if (flags & PLAYER_ACTION_HURT)
                goto zero_left;
            entity->velX.whole = -entity->velX.whole;
            entity->velX.whole /= 4;
            entity->accelX.whole = -entity->accelX.whole;
        hit_left:
            FLAGS(entity) = flags | PLAYER_ACTION_TOUCHING_WALL;
            break;
        }
    }
    if (probe == 0)
    {
        for (i = 0; i < count; i++)
        {
            s16 d = WallRightCorrection(AddOffset(X, 8), AddOffset(Y, offsets[i + 1]));

            if (d != 0)
            {
                entity->posX.whole += d << 16;
                flags = FLAGS(entity);
                if (flags & PLAYER_ACTION_HURT)
                    goto zero_right;
                entity->velX.whole = -entity->velX.whole;
                entity->velX.whole /= 4;
                entity->accelX.whole = -entity->accelX.whole;
            hit_right:
                FLAGS(entity) = flags | PLAYER_ACTION_TOUCHING_WALL;
                break;
            }
        }
    }
}

/* Soma bat-form flight collision with the tile map and the carrying object. */
/* Function table of the object in solidObject (pointer at its ext.solidObject.callbacks). */

/* Always 0: the slope kind is at most 2, so combine folds "kind & 4" only after
   the (then dead) kind computation has been emitted. */
static inline s32 HardFloor(void)
{
    s32 d = TILE_FLAGS;
    s32 kind;

    if (TileBit1(d) || (kind = TileBits67(d)))
        kind = SlopeKind(d);
    return kind & 4;
}

#define WALL_HIT(d)                                  \
    {                                                \
        entity->posX.whole += (d) << 16;             \
        entity->accelX.whole = 0;              \
        entity->velX.whole = 0;                      \
        FLAGS(entity) |= PLAYER_ACTION_TOUCHING_WALL;                    \
    }

#define CEIL_HIT(c)                                  \
    {                                                \
        entity->posY.whole += (c) << 16;             \
        entity->velY.whole = 0;                      \
        hits++;                                      \
    }

#define SOFT_HIT(c)                                 \
    if ((s16)(c) != 0)                               \
    {                                                \
        if (IsSoftFloor())                           \
            CEIL_HIT((s16)(c))                       \
    }

#define SOFT_FLOOR_HIT(c)                                \
    if ((s16)(c) != 0)                               \
    {                                                \
        if (IsSoftFloor() && !HardFloor())           \
            CEIL_HIT((s16)(c))                       \
    }

/**
 * @brief Collision callback for active bat flight: wall probes at +-6 px
 * from the current offset table, ceiling probes at -15/-13 px and
 * floor probes at three columns, through the carrying-object hooks.
 * Keeps the airborne flag set and preserves unset-probe behavior.
 */
void Soma_ResolveBatFormCollision(struct EwramData_EntityData *entity)
{
    s32 hits = 0;
    s16 x;
    s32 velX = entity->velX.whole + PLAYER_CONVEYOR_VELOCITY(entity);
    s32 side = 0;
    s32 off;
    s16 y;
    s8 *offsets;
    s32 count;
    s32 i;
    s32 probe; /* last probe result (u16); may be unset if count <= 0 */

    gIwramData.objectFloorContact = side;
    FLAGS(entity) = (FLAGS(entity) & ~(PLAYER_ACTION_CROUCHING | PLAYER_ACTION_ON_GROUND | PLAYER_ACTION_TOUCHING_WATER))
        | PLAYER_ACTION_AIRBORNE;
    entity->ext.player.onStairs = side;
    x = GetEntityRoomXPositionInteger(entity);
    y = GetEntityRoomYPositionInteger(entity);
    if (Collision_IsPointSolid(X, Y - 8) != 0)
        FLAGS(entity) |= PLAYER_ACTION_TOUCHING_WATER;
    offsets = (s8 *)entity->ext.player.wallProbes;
    count = offsets[0];
    if (velX < 0)
    {
        for (i = 0; i < count; i++)
        {
            s16 d = WallLeftCorrection(x - 6, Y + offsets[i + 1]);

            probe = (u16)d;
            if (d != 0)
            {
                WALL_HIT(d)
                break;
            }
        }
    }
    else if (velX > 0)
    {
        for (i = 0; i < count; i++)
        {
            s16 d = WallRightCorrection(x + 6, Y + offsets[i + 1]);

            probe = (u16)d;
            if (d != 0)
            {
                WALL_HIT(d)
                break;
            }
        }
    }
    else
    {
        for (i = 0; i < count; i++)
        {
            s16 d = WallLeftCorrection(x - 6, Y + offsets[i + 1]);

            probe = (u16)d;
            if (d != 0)
            {
                WALL_HIT(d)
                break;
            }
        }
        if ((s16)probe == 0)
        {
            for (i = 0; i < count; i++)
            {
                s16 d = WallRightCorrection(x + 6, Y + offsets[i + 1]);

                probe = (u16)d;
                if (d != 0)
                {
                    WALL_HIT(d)
                    break;
                }
            }
        }
    }
    if ((s16)probe != 0)
        entity->velX.whole = 0;

    x = GetEntityRoomXPositionInteger(entity);
    {
        probe = (u16)CeilingCorrection(X, Y - 15);
        if ((s16)probe != 0)
        {
            CEIL_HIT((s16)probe)
            if (TILE_FLAGS & 0xC0)
            {
                if (TILE_FLAGS & 4)
                    side |= 0x4000;
                else
                    side |= 0x2000;
            }
        }
    }
    if ((s16)probe == 0)
    {
        probe = (u16)CeilingCorrection(X + 4, Y - 13);
        SOFT_HIT(probe)
        if ((s16)probe == 0)
        {
            probe = (u16)CeilingCorrection(X - 4, Y - 13);
            SOFT_HIT(probe)
        }
    }

    off = hits != 0 ? 2 : 0;
    probe = (u16)FloorProbe(X, Y + off, 0);
    SOFT_HIT(probe)
    if ((s16)probe == 0)
    {
        probe = (u16)FloorProbe(X - 4, Y + off, 0);
        SOFT_FLOOR_HIT(probe)
        if ((s16)probe == 0)
        {
            probe = (u16)FloorProbe(X + 4, Y + off, 0);
            SOFT_FLOOR_HIT(probe)
        }
    }

    if (hits > 1)
    {
        if (side & 0x4000)
        {
            if (velX < 0)
                entity->velX.whole = 0;
        }
        else if (side & 0x2000)
        {
            if (velX > 0)
                entity->velX.whole = 0;
        }
    }
}

/**
 * @brief Called after a ceiling correction while rising. When velY is at
 * least 0x4F000 upward with HIGH_JUMP but not HURT, play sound 0xB8,
 * animation 0x25, shake the screen, stop motion, enter PLAYER_STATE_CEILING_IMPACT and
 * return 1; otherwise return 0. It is not a hard-landing handler.
 */
s32 Soma_TryCeilingImpact(struct EwramData_EntityData *entity)
{
    struct PlayerBodyBox box;
    s32 pal;

    if (entity->velY.whole <= -0x4F000
        && (entity->ext.player.actionFlags & (PLAYER_ACTION_HIGH_JUMP | PLAYER_ACTION_HURT)) == PLAYER_ACTION_HIGH_JUMP)
    {
        PlaySong(SE_PLAYER_HEAD_BUMP);
        Effect_SpawnDebrisBurst(entity);
        box = sSomaStandingBodyBox[0];
        if (!(gEwramData->playerState.actionLockFlags & ACTION_LOCK_ANIMATION) && entity->animScriptIndex != 0x25)
        {
            Anim_StartIndexed(entity, 0x25, 3, 0);
            HitBox_SetBody(entity, &box);
            entity->ext.player.requestedAnim = 0xFF;
            entity->ext.player.actionFlags &= ~PLAYER_ACTION_ANIM_FINISHED;
            pal = sSomaAnimPalettes[0x25];
            if (entity->ext.player.animPalette != pal)
            {
                entity->ext.player.animPalette = pal;
                ObjPalette_LoadRange(sSomaPalette, pal, 1, 0);
            }
        }
        entity->state = PLAYER_STATE_CEILING_IMPACT;
        ScreenShake_Request(1, 0x10, 0, 7);
        entity->velX.whole = 0;
        entity->velY.whole = 0;
        entity->accelY.whole = 0;
            return 1;
    }
    return 0;
}

/* Soma_TryStartDiveAttack. */

/* Animation switch as in Soma_UpdateStatusReaction, with the sSomaAirborneBodyBox hitbox and flag 1. */
static inline void SetSlideAnim(struct EwramData_EntityData *entity, s32 anim)
{
    struct PlayerBodyBox box = sSomaAirborneBodyBox[0];
    s32 pal;

    if (!(gEwramData->playerState.actionLockFlags & ACTION_LOCK_ANIMATION) && entity->animScriptIndex != anim)
    {
        Anim_StartIndexed(entity, anim, 3, 1);
        HitBox_SetBody(entity, &box);
        entity->ext.player.requestedAnim = 0xFF;
        entity->ext.player.actionFlags &= ~PLAYER_ACTION_ANIM_FINISHED;
        pal = sSomaAnimPalettes[anim];
        if (entity->ext.player.animPalette != pal)
        {
            entity->ext.player.animPalette = pal;
            ObjPalette_LoadRange(sSomaPalette, pal, 1, 0);
        }
    }
}

/**
 * @brief When ability check 3 passes, the entity is airborne
 * with AIR_JUMP_USED but not SWIMMING, and down + new jump is pressed,
 * enter state PLAYER_STATE_DIVE_ATTACK with downward velY 0x4E000, optional +-0x40000 X,
 * animation 0x26/0x27 and attack box by speed, and sound 0xA9.
 * The old slide description was incorrect.
 */
void Soma_TryStartDiveAttack(struct EwramData_EntityData *entity)
{
    struct EwramData *ew;
    u16 key;
    s32 speed;

    if (!Player_HasAbility(3))
        return;
    if (!(entity->ext.player.actionFlags & PLAYER_ACTION_AIRBORNE))
        return;
    if ((entity->ext.player.actionFlags & (PLAYER_ACTION_AIR_JUMP_USED | PLAYER_ACTION_SWIMMING)) != PLAYER_ACTION_AIR_JUMP_USED)
        return;
    ew = gEwramData;
    if (!(ew->inputData.playerHeldInput & KEY_DOWN))
        return;
    if (!(ew->inputData.playerNewInput & ew->playerStatus.jumpButton))
        return;
    entity->hit.type = 2;
    entity->state = PLAYER_STATE_DIVE_ATTACK;
    entity->velY.whole = Q16(4.875);
    entity->accelY.whole = Q16(0.125);
    if ((key = ew->inputData.playerHeldInput & KEY_LEFT))
    {
        entity->flipX = 1;
        entity->velX.whole = -Q16(4);
        entity->accelX.whole = 0;
    }
    else if (ew->inputData.playerHeldInput & KEY_RIGHT)
    {
        entity->flipX = 0;
        entity->velX.whole = Q16(4);
        entity->accelX.whole = key;
    }
    else
        entity->accelX.whole = (entity->velX.whole < 0) ? Q16(0.25) : -Q16(0.25);
    speed = entity->velX.whole;
    if (speed < 0)
        speed = -speed;
    if (speed > 0x10000)
    {
        SetSlideAnim(entity, 0x26);
        HitBox_SetAttack(entity, sSomaDiveAttackBoxFast);
    }
    else
    {
        SetSlideAnim(entity, 0x27);
        HitBox_SetAttack(entity, sSomaDiveAttackBoxSlow);
    }
    gEwramData->playerState.actionLockFlags |= ACTION_LOCK_WALK;
    PlaySong(0xA9);
}

static inline void SetBox(struct EwramData_EntityData *entity, s16 n)
{
    struct PlayerBodyBox box = sSomaAirborneBodyBox[0];
    entity->ext.player.requestedAnim = n;
    HitBox_SetBody(entity, &box);
}

/**
 * @brief Update PLAYER_STATE_DIVE_ATTACK: end in water (SUBMERGED); on ATTACK_CONNECTED rebound
 * upward (velY -0x38000), set LAUNCHED_UP, clear AIR_JUMP_USED, play sound 0xB9 and return
 * to PLAYER_STATE_NORMAL; otherwise set ACTION_LOCK_WALK.
 */
void Soma_UpdateDiveAttack(struct EwramData_EntityData *entity)
{
    if (entity->ext.player.actionFlags & PLAYER_ACTION_SUBMERGED)
    {
        entity->state = PLAYER_STATE_NORMAL;
        return;
    }
    entity->hit.flags &= ~HIT_NO_ATTACK;
    if (entity->ext.player.actionFlags & PLAYER_ACTION_ATTACK_CONNECTED)
    {
        entity->ext.player.actionFlags = (entity->ext.player.actionFlags | PLAYER_ACTION_LAUNCHED_UP)
            & ~PLAYER_ACTION_AIR_JUMP_USED;
        entity->ext.player.requestedAnim = 0x14;
        SetBox(entity, 0x14);
        PlaySong(SE_PLAYER_JUMP);
        entity->velY.whole = -Q16(3.5);
        entity->accelY.whole = PLAYER_FALL_ACCEL_MIN;
        entity->state = PLAYER_STATE_NORMAL;
    }
    else
        gEwramData->playerState.actionLockFlags |= ACTION_LOCK_WALK;
}

/* Soma_UpdateVerticalMovement (Soma variant of the vertical physics; Julius
 * uses Julius_UpdateVerticalMovement). 0x08018B98 is only the target of a far
 * jump inside this function. */

/* Function table of the object in solidObject (pointer at its ext.solidObject.callbacks). */

#define BOX(i) ((i) ? sSomaAirborneBodyBox[0] : sSomaStandingBodyBox[0])

/* Animation switch with hitbox and palette, as in Soma_TryCeilingImpact. */
static inline void SetAnim(struct EwramData_EntityData *entity, u8 anim, s32 mode, s32 boxIndex)
{
    struct PlayerBodyBox box;

    box = BOX(boxIndex);
    if (!(gEwramData->playerState.actionLockFlags & ACTION_LOCK_ANIMATION) && entity->animScriptIndex != anim)
    {
        s32 pal;
        Anim_StartIndexed(entity, anim, 3, mode);
        HitBox_SetBody(entity, &box);
        entity->ext.player.requestedAnim = 0xFF;
        FLAGS(entity) &= ~PLAYER_ACTION_ANIM_FINISHED;
        pal = sSomaAnimPalettes[anim];
        if (entity->ext.player.animPalette != pal)
        {
            entity->ext.player.animPalette = pal;
            ObjPalette_LoadRange(sSomaPalette, pal, 1, 0);
        }
    }
}

/* Ceiling / floor probe dx, dy pixels from Soma's feet. */
#define CEILING_AT(dx, dy) CeilingCorrection(((x << 16) + Q16(dx)) >> 16, ((y << 16) + Q16(dy)) >> 16)
#define FLOOR_AT(dx) FloorProbe(((x << 16) + Q16(dx)) >> 16, ((y << 16) + 0x10000) >> 16, 0)

/**
 * @brief Update Soma grounded/airborne vertical motion, gravity,
 * ceiling/floor and moving-platform probes, landing behavior,
 * animation, body box and palette under the existing flag guards.
 */
void Soma_UpdateVerticalMovement(struct EwramData_EntityData *entity)
{
    u16 corr = 0;
    s16 cs;
    u16 y = GetEntityRoomYPositionInteger(entity);
    u16 x = GetEntityRoomXPositionInteger(entity);
    u32 flags;
    u32 f2;
    u16 c1;
    s32 landed;
    u16 c;

    if (!(FLAGS(entity) & (PLAYER_ACTION_AIRBORNE | PLAYER_ACTION_ON_GROUND)))
    {
        FLAGS(entity) |= PLAYER_ACTION_AIRBORNE;
        entity->velY.whole = corr;
        entity->accelY.whole = -0x1000;
    }
    flags = FLAGS(entity);
    if ((flags & (PLAYER_ACTION_HIGH_JUMP | PLAYER_ACTION_SWIMMING)) == PLAYER_ACTION_SWIMMING)
    {
        FLAGS(entity) = flags & ~(PLAYER_ACTION_ON_GROUND | PLAYER_ACTION_BACKDASHING);
        if (FLAGS(entity) & PLAYER_ACTION_SWIM_STROKE)
        {
            if (entity->velY.whole < -Q16(1))
            {
                entity->velY.whole += Q16(0.25);
                if (entity->velY.whole > -Q16(1))
                {
                    entity->velY.whole = -Q16(1);
                    FLAGS(entity) &= ~PLAYER_ACTION_SWIM_STROKE;
                }
            }
            else if (entity->velY.whole > -Q16(1))
            {
                entity->velY.whole -= Q16(0.5);
                if (entity->velY.whole < -Q16(1))
                {
                    entity->velY.whole = -Q16(1);
                    FLAGS(entity) &= ~PLAYER_ACTION_SWIM_STROKE;
                }
            }
        }
        {
        u32 t = FLAGS(entity);
        u32 m = t & (PLAYER_ACTION_HEAD_ABOVE_WATER | PLAYER_ACTION_SNAPPED_TO_FLOOR);
        f2 = t;
        if (!m)
        {
            if (!(f2 & PLAYER_ACTION_SWIM_STROKE))
            {
                entity->accelY.whole = 0;
                entity->velY.whole -= Q16(0.5);
                if (entity->velY.whole < -Q16(1))
                    entity->velY.whole = -Q16(1);
            }
            cs = CEILING_AT(-PLAYER_PROBE_HALF_WIDTH, PLAYER_HEAD_Y);
            corr = cs;
            if (cs != 0)
            {
                entity->posY.whole += corr << 16;
                entity->velY.whole = -Q16(1);
                f2 = FLAGS(entity);
            }
            else
            {
                cs = CEILING_AT(PLAYER_PROBE_HALF_WIDTH, PLAYER_HEAD_Y);
                corr = cs;
                f2 = FLAGS(entity);
                if (cs != 0)
                {
                    entity->posY.whole += corr << 16;
                    entity->velY.whole = -Q16(1);
                }
            }
        }
        else if (entity->velY.whole < 0 && !(f2 & PLAYER_ACTION_SWIM_STROKE))
            entity->velY.whole = 0;
        }
        if (f2 & PLAYER_ACTION_HEAD_ABOVE_WATER)
        {
            cs = CEILING_AT(-PLAYER_PROBE_HALF_WIDTH, PLAYER_HEAD_Y);
            corr = cs;
            if (cs == 0)
                cs = CEILING_AT(PLAYER_PROBE_HALF_WIDTH, PLAYER_HEAD_Y);
            corr = cs;
            if (cs != 0)
                entity->posY.whole += corr << 16;
        }
        landed = 0;
        c = FLOOR_AT(0);
        {
            s32 d = (s16)c;
            if (d != 0)
            {
                entity->posY.whole += (d + 1) << 16;
                landed = 1;
            }
        }
        if (entity->velY.whole < 0)
        {
            c1 = FLOOR_AT(-PLAYER_PROBE_HALF_WIDTH);
            c = FLOOR_AT(PLAYER_PROBE_HALF_WIDTH);
            if (!landed)
            {
                {
                    s32 d = (s16)c1;
                    if (d != 0)
                    {
                        entity->posY.whole += (d + 1) << 16;
                        landed = 1;
                    }
                }
                if (!landed)
                {
                    s32 d = (s16)c;
                    if (d != 0)
                        entity->posY.whole += (d + 1) << 16;
                }
            }
        }
        if (FLAGS(entity) & (PLAYER_ACTION_ANY_ATTACK | PLAYER_ACTION_HURT))
            return;
        if ((u16)entity->ext.player.requestedAnim == 0x29)
            return;
        SetAnim(entity, 0x28, 1, 0);
    }
    else
    {
        if (!(flags & PLAYER_ACTION_ANY_AIR))
            return;
        FLAGS(entity) = flags & ~(PLAYER_ACTION_CROUCHING | PLAYER_ACTION_ON_GROUND | PLAYER_ACTION_BACKDASHING);
        if (FLAGS(entity) & PLAYER_ACTION_IN_CURRENT)
        {
            entity->velY.whole += Q16(0.375);
            entity->accelY.whole = corr;
        }
        if (entity->ext.player.airTime <= 0xF)
            entity->ext.player.airTime++;
        if (entity->velY.whole <= 0 || entity->velX.whole != 0)
        {
            cs = CEILING_AT(-PLAYER_PROBE_HALF_WIDTH, PLAYER_HEAD_Y);
            corr = cs;
            if (cs != 0)
            {
                Entity_AddY(entity, corr);
                if (entity->velY.whole < 0)
                {
                    if (Soma_TryCeilingImpact(entity))
                        return;
                    entity->velY.whole = PLAYER_CEILING_BOUNCE_VEL;
                    entity->accelY.whole = PLAYER_FALL_ACCEL_MIN;
                }
            }
            else
            {
                cs = CEILING_AT(PLAYER_PROBE_HALF_WIDTH, PLAYER_HEAD_Y);
                corr = cs;
                if (cs != 0)
                {
                    Entity_AddY(entity, corr);
                    if (entity->velY.whole < 0)
                    {
                        if (Soma_TryCeilingImpact(entity))
                            return;
                        entity->velY.whole = PLAYER_CEILING_BOUNCE_VEL;
                        entity->accelY.whole = PLAYER_FALL_ACCEL_MIN;
                    }
                }
            }
        }
        if (entity->velY.whole <= 0x1FFF)
            entity->velY.whole += Q16(0.125);
        entity->velY.whole += 0x1A00; /* gravity (Julius: 0x1800) */
        if (entity->velY.whole > 0)
        {
            entity->velY.whole += entity->accelY.whole;
            entity->accelY.whole += 0x400;
            if (entity->accelY.whole > PLAYER_FALL_ACCEL_MAX)
                entity->accelY.whole = PLAYER_FALL_ACCEL_MAX;
        }
        if (FLAGS(entity) & PLAYER_ACTION_HIGH_JUMP)
        {
            cs = CEILING_AT(-PLAYER_PROBE_HALF_WIDTH, PLAYER_HEAD_Y_HIGH_JUMP);
            corr = cs;
            if (cs != 0)
            {
                Entity_AddY(entity, corr);
                if (entity->velY.whole < 0)
                {
                    if (Soma_TryCeilingImpact(entity))
                        return;
                    entity->velY.whole = PLAYER_CEILING_BOUNCE_VEL;
                    entity->accelY.whole = PLAYER_FALL_ACCEL_MIN;
                }
            }
            else
            {
                cs = CEILING_AT(PLAYER_PROBE_HALF_WIDTH, PLAYER_HEAD_Y_HIGH_JUMP);
                corr = cs;
                if (cs != 0)
                {
                    Entity_AddY(entity, corr);
                    if (entity->velY.whole < 0)
                    {
                        if (Soma_TryCeilingImpact(entity))
                            return;
                        entity->velY.whole = PLAYER_CEILING_BOUNCE_VEL;
                        entity->accelY.whole = PLAYER_FALL_ACCEL_MIN;
                    }
                }
            }
            flags = FLAGS(entity);
            if (!(flags & PLAYER_ACTION_SUBMERGED))
            {
                if (entity->velY.whole > Q16(1.125))
                    FLAGS(entity) = flags & ~PLAYER_ACTION_HIGH_JUMP;
            }
            else if (entity->velY.whole > Q16(0.5))
                FLAGS(entity) = flags & ~PLAYER_ACTION_HIGH_JUMP;
        }
        {
            u32 t = FLAGS(entity);
            u32 m = t & (PLAYER_ACTION_ANY_ATTACK | PLAYER_ACTION_HURT);
            f2 = t;
            if (m)
                return;
        }
        if (gEwramData->playerState.actionLockFlags & ACTION_LOCK_WALK)
            return;
        if ((gEwramData->playerStatus.soulStateFlags & SOUL_STATE_DASH) && entity->velX.whole != 0)
        {
            SetAnim(entity, 3, 1, 0);
        }
        else if (entity->velY.whole <= 0x3FFF)
        {
            if ((f2 & PLAYER_ACTION_AIR_JUMP_USED) && (u16)entity->ext.player.requestedAnim != 0xFF)
                return;
            if (!(f2 & PLAYER_ACTION_HIGH_JUMP))
            {
                if (entity->velX.whole != 0)
                    SetAnim(entity, 0xB, 0, 1);
                else
                    SetAnim(entity, 0x32, 1, 1);
            }
            else
                SetAnim(entity, 0x24, 1, 1);
        }
        else
            SetAnim(entity, 0xC, 0, 1);
    }
}

/**
 * @brief Used by Soma_HandleJumpInput: when the jump button is pressed in the
 * air state (SWIMMING, or neither AIR_JUMP_USED nor IN_CURRENT) start the extra jump with
 * its hit box, sound 0xB9 and upward velocity. Return 1 when started.
 */
s32 Soma_TryAirJump(struct EwramData_EntityData *entity)
{
    struct PlayerBodyBox box;
    u16 zero;

    if ((entity->ext.player.actionFlags & PLAYER_ACTION_SWIMMING)
        || !(entity->ext.player.actionFlags & (PLAYER_ACTION_AIR_JUMP_USED | PLAYER_ACTION_IN_CURRENT)))
    {
        if ((gEwramData->inputData.playerNewInput & gEwramData->playerStatus.jumpButton)
            && (zero = entity->ext.player.dropThroughTimer) == 0)
        {
            u16 time = 0x14;
            box = sSomaAirborneBodyBox[0];
            entity->ext.player.requestedAnim = time;
            HitBox_SetBody(entity, &box);
            PlaySong(SE_PLAYER_JUMP);
            entity->ext.player.actionFlags = (entity->ext.player.actionFlags | PLAYER_ACTION_AIR_JUMP_USED)
                & ~PLAYER_ACTION_HIGH_JUMP;
            if (!(entity->ext.player.actionFlags & PLAYER_ACTION_SUBMERGED))
            {
                entity->velY.whole = -Q16(4.125);
                entity->accelY.whole = 0x1400;
            }
            else if (entity->velY.whole >= 0)
            {
                entity->velY.whole = -Q16(4.5);
                entity->accelY.whole = zero;
            }
            return 1;
        }
    }
    return 0;
}

/**
 * @brief Process drop-through, ordinary jump, ability-gated high jump
 * and additional airborne jump input under the existing flags.
 * Retain the helper fallback, timing windows and movement variants.
 */
void Soma_HandleJumpInput(struct EwramData_EntityData *entity)
{
    u32 flags = entity->ext.player.actionFlags;
    u32 zero;

    if (flags & PLAYER_ACTION_CEILING_ABOVE)
        return;
    if (flags & PLAYER_ACTION_ANY_ATTACK)
        return;
    if (!(zero = flags & PLAYER_ACTION_AIRBORNE) && (flags & PLAYER_ACTION_ON_DROP_THROUGH_FLOOR)
        && (gEwramData->inputData.playerHeldInput & KEY_DOWN)
        && (gEwramData->inputData.playerNewInput & gEwramData->playerStatus.jumpButton))
    {
        entity->ext.player.dropThroughTimer = 0x10;
        if (flags & PLAYER_ACTION_TOUCHING_WATER)
            entity->ext.player.dropThroughTimer = 0x20;
        entity->ext.player.actionFlags = (entity->ext.player.actionFlags | PLAYER_ACTION_AIRBORNE)
            & ~(PLAYER_ACTION_ON_DROP_THROUGH_FLOOR | PLAYER_ACTION_HEAVY_LANDING);
        entity->velX.whole = zero;
        entity->velY.whole = zero;
        entity->accelY.whole = -0x1000;
    }
    if (Player_HasAbility(4) && (gEwramData->inputData.playerNewInput & gEwramData->playerStatus.abilityButton))
    {
        flags = entity->ext.player.actionFlags;
        if (((flags & PLAYER_ACTION_AIRBORNE) || (gEwramData->inputData.playerHeldInput & KEY_UP))
            && !(zero = flags & PLAYER_ACTION_HIGH_JUMP))
        {
            entity->ext.player.requestedAnim = 0xFF;
            entity->state = PLAYER_STATE_HIGH_JUMP;
            PlaySong(0xBA);
            entity->ext.player.actionFlags = (entity->ext.player.actionFlags | PLAYER_ACTION_AIRBORNE | PLAYER_ACTION_HIGH_JUMP)
                & ~(PLAYER_ACTION_AIR_JUMP_USED | PLAYER_ACTION_CROUCHING | PLAYER_ACTION_ON_GROUND);
            entity->accelY.whole = zero;
            if (!(entity->ext.player.actionFlags & PLAYER_ACTION_IN_CURRENT))
                entity->velY.whole = -Q16(10);
            else
                entity->velY.whole = -Q16(2.5);
            Afterimage_Create(entity, 0, 8, 0x1D);
            Afterimage_Create(entity, 0, 6, 0x1C);
            return;
        }
    }
    if ((u16)entity->ext.player.dropThroughTimer != 0)
        return;
    flags = entity->ext.player.actionFlags;
    if (!(zero = flags & PLAYER_ACTION_SWIMMING))
    {
        if (!(flags & PLAYER_ACTION_AIRBORNE) || entity->ext.player.airTime <= 3)
        {
            if (gEwramData->inputData.playerNewInput & gEwramData->playerStatus.jumpButton)
            {
                PlaySong(SE_PLAYER_JUMP);
                entity->ext.player.actionFlags = (entity->ext.player.actionFlags | PLAYER_ACTION_AIRBORNE)
                    & ~(PLAYER_ACTION_CROUCHING | PLAYER_ACTION_ON_GROUND);
                entity->ext.player.airTime = 0x10;
                entity->accelY.whole = zero;
                if (!(entity->ext.player.actionFlags & PLAYER_ACTION_IN_CURRENT))
                    entity->velY.whole = -0x4F400;
                else
                    entity->velY.whole = -0x13C00;
            }
        }
        else if (Player_HasAbility(2) && Soma_TryAirJump(entity))
            return;
    }
    else if (!(zero = flags & PLAYER_ACTION_SWIM_STROKE))
    {
        if (gEwramData->inputData.playerNewInput & gEwramData->playerStatus.jumpButton)
        {
            entity->accelY.whole = zero;
            entity->ext.player.actionFlags = (flags | PLAYER_ACTION_AIRBORNE | PLAYER_ACTION_SWIM_STROKE)
                & ~(PLAYER_ACTION_LAUNCHED_UP | PLAYER_ACTION_CROUCHING | PLAYER_ACTION_ON_GROUND);
            if (entity->velY.whole > Q16(1))
                entity->velY.whole -= Q16(4.875);
            else
                entity->velY.whole = -Q16(4.875);
            return;
        }
    }
    Soma_TryStartDiveAttack(entity);
}

/**
 * @brief Apply held/released-jump vertical control and existing ability
 * flag adjustments, then call Soma vertical movement. Return early
 * under HIGH_JUMP; preserve the asymmetric speed thresholds.
 */
void Soma_UpdateJumpControl(struct EwramData_EntityData *entity)
{
    struct EwramData *ew = gEwramData;

    if (ew->playerState.actionLockFlags & ACTION_LOCK_JUMP_CONTROL)
        return;
    if (entity->ext.player.actionFlags & PLAYER_ACTION_ANY_AIR)
    {
        if (!(entity->ext.player.actionFlags & (PLAYER_ACTION_LAUNCHED_UP | PLAYER_ACTION_HIGH_JUMP)))
        {
            if (entity->velY.whole < -Q16(0.25) && !(ew->inputData.playerHeldInput & ew->playerStatus.jumpButton))
            {
                entity->velY.whole = -Q16(0.25);
                entity->accelY.whole = PLAYER_FALL_ACCEL_MIN;
            }
            if (entity->velY.whole >= -0x1BFFF && entity->velY.whole <= 0x1FFF
                && (gEwramData->inputData.playerHeldInput & gEwramData->playerStatus.jumpButton))
            {
                entity->accelY.whole -= 0x800;
                if (entity->accelY.whole < PLAYER_FALL_ACCEL_MIN)
                    entity->accelY.whole = PLAYER_FALL_ACCEL_MIN;
            }
        }
        if (((gEwramData->playerStatus.soulStateFlags & SOUL_STATE_SLOW_FALL)
            || (entity->ext.player.actionFlags & PLAYER_ACTION_SUBMERGED)) && entity->velY.whole > 0x2800)
            entity->velY.whole -= 0x2800;
        if (gEwramData->playerStatus.soulStateFlags & SOUL_STATE_HOVER)
        {
            entity->velY.whole = 0;
            entity->accelY.whole = 0;
        }
    }
    Soma_UpdateVerticalMovement(entity);
}

/* Soma_CastEquippedRedSoul; soul spawn
 * as in Soma_TryCastRedSoulUnused (src/player/player_julius.c). */

/* Animation switch of the player states (as SetPlayerAnim in
 * this file) with the hitbox copied from table[0]. */
static inline void SetPlayerAnimBox2(struct EwramData_EntityData *entity, u8 anim, const struct PlayerBodyBox *table)
{
    struct PlayerBodyBox box = table[0];
    s32 pal;

    if (!(gEwramData->playerState.actionLockFlags & ACTION_LOCK_ANIMATION) && entity->animScriptIndex != anim)
    {
        Anim_StartIndexed(entity, anim, 3, 0);
        HitBox_SetBody(entity, &box);
        entity->ext.player.requestedAnim = 0xFF;
        entity->ext.player.actionFlags &= ~PLAYER_ACTION_ANIM_FINISHED;
        pal = sSomaAnimPalettes[anim];
        if (entity->ext.player.animPalette != pal)
        {
            entity->ext.player.animPalette = pal;
            ObjPalette_LoadRange(sSomaPalette, pal, 1, 0);
        }
    }
}

/**
 * @brief Validate equipped red soul, MP, active limit and entity slot,
 * create and register its entity and deduct MP. Unless noAnim,
 * apply cast animation/motion and enter casting PLAYER_STATE_SKILL_CAST.
 */
void Soma_CastEquippedRedSoul(struct EwramData_EntityData *entity, s32 noAnim)
{
    const struct RedSoulInfo *info = RedSoul_GetInfo(gEwramData->playerStatus.equippedRedSoul);
    struct EwramData_EntityData *soul;
    s8 slot;
    u8 anim;

    if (gEwramData->playerState.actionLockFlags & ACTION_LOCK_RED_SOUL)
        return;
    if (gEwramData->gameState.gameFlagsTail[0] & 0x200000)
        return;
    if (gEwramData->playerState.nbrActiveRedSoulEntities == 0)
    {
        if (gEwramData->playerState.lastUsedRedSoul != gEwramData->playerStatus.equippedRedSoul)
        {
            gEwramData->playerState.lastUsedRedSoul = gEwramData->playerStatus.equippedRedSoul;
            if (gEwramData->playerState.redSoulGfx != -1)
            {
                ObjGfx_Unload(gEwramData->playerState.redSoulGfx);
                gEwramData->playerState.redSoulGfx = -1;
            }
        }
    }
    if (gEwramData->playerState.lastUsedRedSoul != gEwramData->playerStatus.equippedRedSoul)
        return;
    if (info->updateFunc == 0)
        return;
    if (info->mpCost > gEwramData->playerStatus.currentMP)
        return;
    if (RedSoul_GetActiveLimit() <= gEwramData->playerState.nbrActiveRedSoulEntities)
        return;
    slot = RedSoul_FindFreeEntitySlot();
    if (slot < 0)
        return;
    soul = EntityCreateInRange(ENTITY_SLOT_WEAPON_FIRST, ENTITY_SLOT_WEAPON_LAST, info->updateFunc);
    if (soul == NULL)
        return;
    gEwramData->playerStatus.currentMP -= info->mpCost;
    gEwramData->playerState.activeRedSoulEntities[slot] = soul;
    soul->ext.redSoul.owner = entity;
    soul->ext.redSoul.slot = slot;
    soul->ext.redSoul.id = gEwramData->playerStatus.equippedRedSoul;
    soul->ext.redSoul.param = info->param;
    soul->roomActive = 1;
    if (noAnim)
        return;
    entity->subState = 0;
    if (!(entity->ext.player.actionFlags & PLAYER_ACTION_AIRBORNE))
    {
        anim = RedSoul_GetCastAnim(0);
        SetPlayerAnimBox2(entity, anim, sSomaStandingBodyBox);
        switch (info->castAnimKind)
        {
        case 1:
        {
            Player_SetInvulnerable(0x10);
            entity->ext.player.actionFlags = (entity->ext.player.actionFlags | PLAYER_ACTION_AIRBORNE | PLAYER_ACTION_LAUNCHED_UP)
                & ~(PLAYER_ACTION_CROUCHING | PLAYER_ACTION_ON_GROUND);
            entity->velY.whole = -Q16(3.5);
            entity->accelY.whole = -0x1000;
            break;
        }
        case 2:
        {
            Player_SetInvulnerable(0x10);
            if (!entity->flipX)
                entity->velX.whole = Q16(3);
            else
                entity->velX.whole = -Q16(3);
            break;
        }
        case 3:
        {
            Player_SetInvulnerable(0x32);
            entity->subState = 1;
            break;
        }
        }
    }
    else
    {
        anim = RedSoul_GetCastAnim(1);
        SetPlayerAnimBox2(entity, anim, sSomaAirborneBodyBox);
        if (info->castAnimKind == 3)
        Player_SetInvulnerable(0x14);
    }
    entity->ext.player.actionFlags = (entity->ext.player.actionFlags & ~(PLAYER_ACTION_ANY_WEAPON | PLAYER_ACTION_ANIM_FINISHED))
        | PLAYER_ACTION_RED_SOUL;
    entity->state = PLAYER_STATE_SKILL_CAST;
}

/**
 * @brief On a permitted attack request with no active attack entity,
 * start the weapon helper and choose standing/crouching/air animation
 * and box, then enter weapon attack PLAYER_STATE_WEAPON_ATTACK under existing guards.
 */
void Soma_HandleWeaponAttackInput(struct EwramData_EntityData *entity)
{

    if (gEwramData->playerState.actionLockFlags & ACTION_LOCK_WEAPON_ATTACK)
        return;
    if (!(gEwramData->inputData.playerNewInput & gEwramData->playerStatus.attackButton) && !(gEwramData->playerStatus.inputOverrides & INPUT_OVERRIDE_ATTACK))
        return;
    if (entity->ext.player.actionFlags & PLAYER_ACTION_ANY_ATTACK)
        return;
    if (gEwramData->playerState.weaponEntities[0] != NULL)
        return;
    if (Weapon_CreateAttackEntity(entity) == NULL)
        return;
    if (Weapon_GetEquippedInfo()->attackAnimKind == 5)
        return;
    if (entity->ext.player.actionFlags & PLAYER_ACTION_AIRBORNE)
    {
        entity->ext.player.actionFlags |= PLAYER_ACTION_AIR_ATTACK;
        SetPlayerAnimBox2(entity, Weapon_GetPlayerAttackAnim(2), sSomaAirborneBodyBox);
    }
    else if (!(entity->ext.player.actionFlags & PLAYER_ACTION_CROUCHING))
    {
        SetPlayerAnimBox2(entity, Weapon_GetPlayerAttackAnim(0), sSomaStandingBodyBox);
    }
    else
    {
        SetPlayerAnimBox2(entity, Weapon_GetPlayerAttackAnim(1), sSomaCrouchBodyBoxes);
    }
    entity->ext.player.actionFlags |= PLAYER_ACTION_WEAPON_ATTACK;
    entity->state = PLAYER_STATE_WEAPON_ATTACK;
}

/**
 * @brief Update damage-reaction PLAYER_STATE_KNOCKBACK: damp horizontal motion without
 * crossing zero, recover on landing or tile/animation completion and
 * allow the existing ability-gated jump cancel. Update vertical motion.
 */
void Soma_UpdateKnockback(struct EwramData_EntityData *entity)
{
    s32 old, new;
    s32 hit;
    u16 x;
    s16 y;

    entity->ext.player.actionFlags &= ~(PLAYER_ACTION_ANY_ATTACK | PLAYER_ACTION_BACKDASHING);
    x = GetEntityRoomXPositionInteger(entity);
    y = GetEntityRoomYPositionInteger(entity);
    hit = 0;
    if (Collision_IsPointSolid((s16)x, y))
    {
        hit = 1;
        entity->accelX.whole = (entity->velX.whole < 0) ? 0x1000 : -0x1000;
    }
    old = entity->velX.whole;
    new = old + entity->accelX.whole;
    entity->velX.whole = new;
    if ((old >= 0 && new < 0) || (old <= 0 && new > 0))
    {
        entity->velX.whole = 0;
        entity->accelX.whole = 0;
    }
    if (!(entity->ext.player.actionFlags & PLAYER_ACTION_AIRBORNE)
        || (hit && (entity->ext.player.actionFlags & PLAYER_ACTION_ANIM_FINISHED)))
    {
        entity->ext.player.actionFlags = entity->ext.player.actionFlags & ~(PLAYER_ACTION_HURT | PLAYER_ACTION_HEAVY_LANDING);
        entity->state = PLAYER_STATE_NORMAL;
    }
    else if ((gEwramData->playerStatus.soulStateFlags & SOUL_STATE_JUMP_OUT_OF_KNOCKBACK)
        && (gEwramData->inputData.playerNewInput & gEwramData->playerStatus.jumpButton))
    {
        entity->accelY.whole = 0;
        entity->ext.player.actionFlags = entity->ext.player.actionFlags & ~(PLAYER_ACTION_HURT | PLAYER_ACTION_CROUCHING
            | PLAYER_ACTION_ON_GROUND);
        PlaySong(SE_PLAYER_JUMP);
        entity->ext.player.actionFlags |= PLAYER_ACTION_AIRBORNE | PLAYER_ACTION_AIR_JUMP_USED;
        entity->velY.whole = 0;
        entity->state = PLAYER_STATE_NORMAL;
    }
    Soma_UpdateVerticalMovement(entity);
    Soma_HandleBlueSoulInput(entity);
}

/**
 * @brief Update damage-reaction PLAYER_STATE_KNOCKBACK_FROM_IMPULSE, entered with stored external
 * impulse velocities. Select animation 0x11, damp horizontal motion,
 * recover on landing/completion and update vertical motion.
 */
void Soma_UpdateKnockbackFromImpulse(struct EwramData_EntityData *entity)
{
    struct PlayerBodyBox box;
    s32 pal;
    s32 old, new;
    s32 hit;
    u16 x;
    s16 y;

    entity->ext.player.actionFlags &= ~(PLAYER_ACTION_ANY_ATTACK | PLAYER_ACTION_BACKDASHING);
    box = sSomaStandingBodyBox[0];
    if (!(gEwramData->playerState.actionLockFlags & ACTION_LOCK_ANIMATION) && entity->animScriptIndex != 0x11)
    {
        Anim_StartIndexed(entity, 0x11, 3, 0);
        HitBox_SetBody(entity, &box);
        entity->ext.player.requestedAnim = 0xFF;
        entity->ext.player.actionFlags &= ~PLAYER_ACTION_ANIM_FINISHED;
        pal = sSomaAnimPalettes[0x11];
        if (entity->ext.player.animPalette != pal)
        {
            entity->ext.player.animPalette = pal;
            ObjPalette_LoadRange(sSomaPalette, pal, 1, 0);
        }
    }
    x = GetEntityRoomXPositionInteger(entity);
    y = GetEntityRoomYPositionInteger(entity);
    hit = 0;
    if (Collision_IsPointSolid((s16)x, y))
    {
        hit = 1;
        entity->accelX.whole = (entity->velX.whole < 0) ? 0x1000 : -0x1000;
    }
    old = entity->velX.whole;
    new = old + entity->accelX.whole;
    entity->velX.whole = new;
    if ((old >= 0 && new < 0) || (old <= 0 && new > 0))
    {
        entity->velX.whole = 0;
        entity->accelX.whole = 0;
    }
    if (!(entity->ext.player.actionFlags & PLAYER_ACTION_AIRBORNE)
        || (hit && (entity->ext.player.actionFlags & PLAYER_ACTION_ANIM_FINISHED)))
    {
        entity->ext.player.actionFlags &= ~(PLAYER_ACTION_HURT | PLAYER_ACTION_HEAVY_LANDING);
        entity->state = PLAYER_STATE_NORMAL;
    }
    Soma_UpdateVerticalMovement(entity);
    Soma_HandleBlueSoulInput(entity);
}

/* Soma_UpdateStatusReaction. */

/* Switch the player animation (with hitbox and palette from the per-animation
 * tables) unless ACTION_LOCK_ANIMATION or it is already active. */
static inline void SetPlayerAnim(struct EwramData_EntityData *entity, s32 anim)
{
    struct PlayerBodyBox box = sSomaStandingBodyBox[0];
    s32 pal;

    if (!(gEwramData->playerState.actionLockFlags & ACTION_LOCK_ANIMATION) && entity->animScriptIndex != anim)
    {
        Anim_StartIndexed(entity, anim, 3, 0);
        HitBox_SetBody(entity, &box);
        entity->ext.player.requestedAnim = 0xFF;
        entity->ext.player.actionFlags &= ~PLAYER_ACTION_ANIM_FINISHED;
        pal = sSomaAnimPalettes[anim];
        if (entity->ext.player.animPalette != pal)
        {
            entity->ext.player.animPalette = pal;
            ObjPalette_LoadRange(sSomaPalette, pal, 1, 0);
        }
    }
}

/**
 * @brief Update PLAYER_STATE_STATUS_REACTION while status bit statusEffects & 4 remains set.
 * Select animation 0x49/0x4A from the existing status flag, stop
 * grounded horizontal motion and update vertical movement.
 */
void Soma_UpdateStatusReaction(struct EwramData_EntityData *entity)
{
    u16 x;
    s16 y;
    u16 flag = gEwramData->playerStatus.statusEffects & STATUS_EFFECT_PETRIFY;

    if (!flag)
    {
        entity->ext.player.actionFlags &= ~(PLAYER_ACTION_HURT | PLAYER_ACTION_HEAVY_LANDING);
        entity->ext.player.actionFlags &= ~(PLAYER_ACTION_ANY_ATTACK | PLAYER_ACTION_BACKDASHING);
        entity->state = flag;
        return;
    }
    x = GetEntityRoomXPositionInteger(entity);
    y = GetEntityRoomYPositionInteger(entity);
    Collision_IsPointSolid((s16)x, y);
    if (gEwramData->playerStatus.petrifyCounter & 2)
        SetPlayerAnim(entity, 0x49);
    else
        SetPlayerAnim(entity, 0x4A);
    if (!(entity->ext.player.actionFlags & PLAYER_ACTION_AIRBORNE))
    {
        entity->velX.whole = 0;
        entity->accelX.whole = 0;
    }
    Soma_UpdateVerticalMovement(entity);
}

/* Soma_HandleBatFlightInput. */

/* Animation switch as in Soma_UpdateStatusReaction, with the sSomaBatFormBodyBoxes hitbox, flag 1 and
 * the saved animStep restored afterwards. */
static inline void SetFlyAnim(struct EwramData_EntityData *entity, s32 anim, u8 saved)
{
    struct PlayerBodyBox box = sSomaBatFormBodyBoxes[0];
    s32 pal;

    if (!(gEwramData->playerState.actionLockFlags & ACTION_LOCK_ANIMATION) && entity->animScriptIndex != anim)
    {
        Anim_StartIndexed(entity, anim, 3, 1);
        HitBox_SetBody(entity, &box);
        entity->ext.player.requestedAnim = 0xFF;
        entity->ext.player.actionFlags &= ~PLAYER_ACTION_ANIM_FINISHED;
        pal = sSomaAnimPalettes[anim];
        if (entity->ext.player.animPalette != pal)
        {
            entity->ext.player.animPalette = pal;
            ObjPalette_LoadRange(sSomaPalette, pal, 1, 0);
        }
        entity->animStep = saved;
    }
}

/**
 * @brief Bat-form flight input: each held d-pad axis sets +-0x20000
 * velocity, otherwise decelerate by 0x4000 without crossing zero.
 * Select animation 0x1B idle or 0x1C moving, restoring animStep.
 */
void Soma_HandleBatFlightInput(struct EwramData_EntityData *entity)
{
    u8 saved = entity->animStep;
    u16 key;
    u16 key2;
    s32 old, new;

    entity->ext.player.wallProbes = (u32)sSomaWallProbesBat;
    if ((key = gEwramData->inputData.playerHeldInput & KEY_LEFT))
    {
        entity->flipX = 1;
        entity->velX.whole = -Q16(2);
        entity->accelX.whole = 0;
    }
    else if (gEwramData->inputData.playerHeldInput & KEY_RIGHT)
    {
        entity->flipX = 0;
        entity->velX.whole = Q16(2);
        entity->accelX.whole = key;
    }
    else
        entity->accelX.whole = (entity->velX.whole < 0) ? Q16(0.25) : -Q16(0.25);
    old = entity->velX.whole;
    new = old + entity->accelX.whole;
    entity->velX.whole = new;
    if ((old >= 0 && new < 0) || (old <= 0 && new > 0))
    {
        entity->velX.whole = 0;
        entity->accelX.whole = 0;
    }
    if ((key2 = gEwramData->inputData.playerHeldInput & KEY_UP))
    {
        entity->velY.whole = -Q16(2);
        entity->accelY.whole = 0;
    }
    else if (gEwramData->inputData.playerHeldInput & KEY_DOWN)
    {
        entity->velY.whole = Q16(2);
        entity->accelY.whole = key2;
    }
    else
        entity->accelY.whole = (entity->velY.whole < 0) ? Q16(0.25) : -Q16(0.25);
    old = entity->velY.whole;
    new = old + entity->accelY.whole;
    entity->velY.whole = new;
    if ((old >= 0 && new < 0) || (old <= 0 && new > 0))
    {
        entity->velY.whole = 0;
        entity->accelY.whole = 0;
    }
    if ((u16)entity->ext.player.requestedAnim == 0xFF)
    {
        if (!(gEwramData->inputData.playerHeldInput & KEY_ALL_DIRECTIONS))
            SetFlyAnim(entity, 0x1B, saved);
        else
            SetFlyAnim(entity, 0x1C, saved);
    }
}

/* Soma PLAYER_STATE_BAT_FORM and its exit path (three floor probes at x, x - 8,
 * x + 8). Helpers copied from this file. */

/* Function table of the object in solidObject (pointer at its ext.solidObject.callbacks). */

static inline void StartAnim(struct EwramData_EntityData *entity, u16 anim)
{
    struct PlayerBodyBox box2 = sSomaBatFormBodyBoxes[0];

    entity->ext.player.requestedAnim = anim;
    HitBox_SetBody(entity, &box2);
}

/**
 * @brief PLAYER_STATE_BAT_FORM, entered by SkillGiantBatUse (SOUL_STATE_BAT_FORM).
 * While the bat flag remains, process flight input, optional red-soul
 * cast and bat-form collision; once cleared, enter substate 2, resolve
 * exit collision with horizontal-only control and return to PLAYER_STATE_NORMAL.
 */
void Soma_UpdateBatForm(struct EwramData_EntityData *entity)
{
    if (entity->subState != BAT_FORM_END && !(gEwramData->playerStatus.soulStateFlags & SOUL_STATE_BAT_FORM))
    {
        struct PlayerBodyBox box;

        entity->velX.whole = 0;
        entity->accelX.whole = 0;
        entity->velY.whole = 0;
        entity->accelY.whole = 0;
        FLAGS(entity) &= ~PLAYER_ACTION_ANIM_FINISHED;
        FLAGS(entity) &= ~(PLAYER_ACTION_ANY_ATTACK | PLAYER_ACTION_BACKDASHING);
        entity->ext.player.wallProbes = (u32)sSomaWallProbesBat;
        Soma_ResolveBatExitCollision(entity);
        if (FLAGS(entity) & (PLAYER_ACTION_HURT | PLAYER_ACTION_TOUCHING_WATER))
            entity->state = PLAYER_STATE_NORMAL;
        entity->subState = 2;
        box = sSomaBatFormBodyBoxes[0];
        if (!(gEwramData->playerState.actionLockFlags & ACTION_LOCK_ANIMATION) && entity->animScriptIndex != 0x1E)
        {
            s32 pal;

            Anim_StartIndexed(entity, 0x1E, 3, 0);
            HitBox_SetBody(entity, &box);
            entity->ext.player.requestedAnim = 0xFF;
            entity->ext.player.actionFlags &= ~PLAYER_ACTION_ANIM_FINISHED;
            pal = sSomaAnimPalettes[0x1E];
            if (entity->ext.player.animPalette != pal)
            {
                entity->ext.player.animPalette = pal;
                ObjPalette_LoadRange(sSomaPalette, pal, 1, 0);
            }
        }
    }

    switch (entity->subState)
    {
    case BAT_FORM_START:
        StartAnim(entity, 0x1D);
        entity->subState = BAT_FORM_FLY;
    case BAT_FORM_FLY:
        if (gEwramData->inputData.playerNewInput & gEwramData->playerStatus.attackButton)
        {
            if (gEwramData->playerStatus.equippedRedSoul == 2
                || (*(u32 *)&gEwramData->playerStatus.equippedWeapon & 0xFF00FF00) == 0x1E000800
                || (*(u32 *)&gEwramData->playerStatus.equippedWeapon & 0xFF00FF00) == 0x07002C00)
                Soma_CastEquippedRedSoul(entity, 1);
        }
        Soma_HandleBatFlightInput(entity);
        Soma_ResolveBatFormCollision(entity);
        break;
    case BAT_FORM_END:
    {
        u16 key;
        s32 old, new;
        u16 x, y;

        gEwramData->playerState.actionLockFlags |= ACTION_LOCK_WORLD_COLLISION | ACTION_LOCK_WALL_PROBES;
        if ((key = gEwramData->inputData.playerHeldInput & KEY_LEFT))
        {
            entity->flipX = 1;
            entity->velX.whole = -Q16(2);
            entity->accelX.whole = 0;
        }
        else if (gEwramData->inputData.playerHeldInput & KEY_RIGHT)
        {
            entity->flipX = 0;
            entity->velX.whole = Q16(2);
            entity->accelX.whole = key;
        }
        else
            entity->accelX.whole = (entity->velX.whole < 0) ? Q16(0.25) : -Q16(0.25);
        old = entity->velX.whole;
        new = old + entity->accelX.whole;
        entity->velX.whole = new;
        if ((old >= 0 && new < 0) || (old <= 0 && new > 0))
        {
            entity->velX.whole = 0;
            entity->accelX.whole = 0;
        }
        entity->velY.whole = 0;
        entity->accelY.whole = 0;
        entity->ext.player.wallProbes = (u32)sSomaWallProbesBat;
        Soma_ResolveBatExitCollision(entity);
        if (!(FLAGS(entity) & PLAYER_ACTION_ANIM_FINISHED))
            return;
        x = GetEntityRoomXPositionInteger(entity);
        y = GetEntityRoomYPositionInteger(entity);
        if ((s16)FloorProbe(X, Y + 1, 0) != 0
            || (s16)FloorProbe(AddOffset(X, -8), AddOffset(Y, 1), 0) != 0
            || (s16)FloorProbe(AddOffset(X, 8), AddOffset(Y, 1), 0) != 0)
            FLAGS(entity) = (FLAGS(entity) & ~PLAYER_ACTION_ANY_AIR) | PLAYER_ACTION_ON_GROUND;
        entity->state = PLAYER_STATE_NORMAL;
        break;
    }
    }
}

/* Soma PLAYER_STATE_TRANSFORMATION_DASH (Devil/Manticore/Curly souls: charge,
 * sparks, dash with ceiling probes, stop). Helpers copied from
 * this file. */

/* Function table of the object in solidObject (pointer at its actionFlags). */


static inline void SetAnim2(struct EwramData_EntityData *entity, u8 anim, s32 flag)
{
    struct PlayerBodyBox box = sSomaStandingBodyBox[0];
    s32 pal;

    if (!(gEwramData->playerState.actionLockFlags & ACTION_LOCK_ANIMATION) && entity->animScriptIndex != anim)
    {
        Anim_StartIndexed(entity, anim, 3, flag);
        HitBox_SetBody(entity, &box);
        entity->ext.player.requestedAnim = 0xFF;
        entity->ext.player.actionFlags &= ~PLAYER_ACTION_ANIM_FINISHED;
        pal = sSomaAnimPalettes[anim];
        if (entity->ext.player.animPalette != pal)
        {
            entity->ext.player.animPalette = pal;
            ObjPalette_LoadRange(sSomaPalette, pal, 1, 0);
        }
    }
}

/**
 * @brief PLAYER_STATE_TRANSFORMATION_DASH, entered by Skill_Devil_Manticore_Curly_Use
 * (SOUL_STATE_TRANSFORMED): charge animation with sparks and flashing,
 * per-form animations from sSomaDashFormAnims, accelerating dash to
 * +-0x60000, ceiling checks that stop blue souls, then deceleration.
 */
void Soma_UpdateTransformationDash(struct EwramData_EntityData *entity)
{
    u8 *anims;

    {
        u8 **tbl = sSomaDashFormAnims;
        anims = tbl[entity->ext.player.transformForm];
    }

    if (entity->subState <= TRANSFORM_DASH_DASH && !(gEwramData->playerStatus.soulStateFlags & SOUL_STATE_TRANSFORMED))
        entity->subState = TRANSFORM_DASH_BRAKE_START;

    switch (entity->subState)
    {
    case TRANSFORM_DASH_START:
        entity->stage = 0;
        entity->velX.whole = 0;
        entity->ext.player.requestedAnim = 0xFF;
        SetAnim2(entity, 0x20, 1);
        entity->timer = 0x2D;
        entity->subState++;
        FLAGS(entity) &= ~PLAYER_ACTION_CROUCHING;
        break;
    case TRANSFORM_DASH_CHARGE:
    {
        u8 c = entity->timer;

        if (entity->timer != 0)
        {

            if (entity->timer <= 0x1D && !(c & 3))
            {
                s32 px = entity->posX.whole + (RandomSigned(8) << 16);
                s32 py = entity->posY.whole - (((RandomNumberGenerator() & 7) + 8) << 16);

                Effect_CreateFromTable(px, py, 0, ((RandomNumberGenerator() & 0x1F) << 4) - 0x3000, 0, 6);
            }
            if (entity->timer <= 0xF)
            {
                if (TestBits(entity->timer, 2))
                    entity->palette = 4;
                else
                    entity->palette = 0;
            }
            if (entity->timer == 0x23)
                PlaySong(0x1AB);
            entity->timer--;
            break;
        }
        if ((u16)entity->ext.player.requestedAnim == 0xFF)
        {
            SetAnim2(entity, anims[0], 0);
            entity->stage = 1;
            entity->subState++;
        }
    }
    case TRANSFORM_DASH_WIND_UP:
        if (FLAGS(entity) & PLAYER_ACTION_ANIM_FINISHED)
        {
            entity->subState = TRANSFORM_DASH_DASH;
            SetAnim2(entity, anims[1], 1);
        }
    case TRANSFORM_DASH_DASH:
    {
        u16 x, y;

        Player_SetInvulnerable(2);
        entity->ext.player.drawOffsetY = 0xF0;
        if (entity->subState == TRANSFORM_DASH_DASH)
        {
            s32 speed;

            entity->timer++;
            if (entity->flipX)
            {
                entity->velX.whole -= 0x1000;
                if (entity->velX.whole < -Q16(6))
                    entity->velX.whole = -Q16(6);
            }
            else
            {
                entity->velX.whole += 0x1000;
                if (entity->velX.whole > Q16(6))
                    entity->velX.whole = Q16(6);
            }
            speed = entity->velX.whole;
            if (speed < 0)
                speed = -speed;
            if ((FLAGS(entity) & (PLAYER_ACTION_SUBMERGED | PLAYER_ACTION_TOUCHING_WATER)) == PLAYER_ACTION_TOUCHING_WATER
                && speed > 0xC000 && !(entity->timer & 3))
                Player_SpawnSurfaceEffect(1);
            entity->ext.player.wallProbes = (u32)sSomaWallProbesDash;
            Soma_UpdateVerticalMovement(entity);
        }
        x = GetEntityRoomXPositionInteger(entity);
        y = GetEntityRoomYPositionInteger(entity);
        if ((s16)CeilingCorrection(X, Y - 0x37) != 0
            || (s16)CeilingCorrectionAt(X, Y, 8, -0x32) != 0
            || (s16)CeilingCorrectionAt(X, Y, -8, -0x32) != 0)
            BlueSoul_StopAll();
        break;
    }
    case TRANSFORM_DASH_BRAKE_START:
        FLAGS(entity) &= ~PLAYER_ACTION_ANIM_FINISHED;
        entity->timer = 0;
        if (entity->stage)
            SetAnim2(entity, anims[2], 0);
        else
            FLAGS(entity) |= PLAYER_ACTION_ANIM_FINISHED;
        entity->subState++;
    case TRANSFORM_DASH_BRAKE:
    {
        s32 old, new;

        entity->accelX.whole = (entity->velX.whole < 0) ? Q16(0.375) : -Q16(0.375);
        old = entity->velX.whole;
        new = old + entity->accelX.whole;
        entity->velX.whole = new;
        if ((old >= 0 && new < 0) || (old <= 0 && new > 0))
        {
            entity->velX.whole = 0;
            entity->accelX.whole = 0;
        }
        if (!(FLAGS(entity) & PLAYER_ACTION_ANIM_FINISHED))
        {
            Player_SetInvulnerable(2);
            gEwramData->playerState.actionLockFlags |= ACTION_LOCK_WALL_PROBES | ACTION_LOCK_WALK;
            entity->timer++;
            entity->palette = 4;
            entity->ext.player.drawOffsetY = 0xF0;
            break;
        }
        if (entity->timer)
            entity->ext.player.drawOffsetY = 0xF0;
        entity->velX.whole = 0;
        entity->velY.whole = 0;
        entity->accelX.whole = 0;
        entity->accelY.whole = 0;
        FLAGS(entity) &= ~(PLAYER_ACTION_ANY_ATTACK | PLAYER_ACTION_BACKDASHING);
        entity->palette = 0;
        entity->state = PLAYER_STATE_NORMAL;
        break;
    }
    }
}

/**
 * @brief Enter death PLAYER_STATE_DEATH from the main update when HP is nonpositive: set
 * the scene flags, animation 0x33, stop blue souls and apply the existing
 * recoil velocity, hit flags and sound.
 */
void Soma_StartDeath(struct EwramData_EntityData *entity)
{
    gEwramData->gameState.subMode = 2;
    gEwramData->gameState.subModeStep = 0;
    SetPlayerAnim(entity, 0x33);
    entity->hit.flags |= HIT_NO_DAMAGE;
    BlueSoul_StopAll();
    entity->ext.player.actionFlags &= ~(PLAYER_ACTION_ANY_ATTACK | PLAYER_ACTION_BACKDASHING);
    gEwramData->playerState.actionLockFlags |= ACTION_LOCK_WALL_PROBES | ACTION_LOCK_WALK | ACTION_LOCK_LANDING;
    gEwramData->playerState.pendingHitDamage = 0;
    if (!entity->flipX)
        entity->velX.whole = -Q16(1);
    else
        entity->velX.whole = Q16(1);
    entity->velY.whole = -Q16(1.5);
    entity->accelY.whole = Q16(0.125);
    entity->state = PLAYER_STATE_DEATH;
    Player_SetInvulnerable(2);
    PlaySong(0x197);
}

/**
 * @brief Shared Soma/Julius death PLAYER_STATE_DEATH: decelerate X/Y without
 * crossing zero and, while visible, emit randomized shared particles
 * every fourth update. Preserve visibility-dependent timer advance.
 */
void Player_UpdateDeath(struct EwramData_EntityData *entity)
{
    s32 old, new, x, accel;

    old = entity->velX.whole;
    accel = (old < 0) ? 0x200 : -0x200;
    entity->accelX.whole = accel;
    new = old + accel;
    entity->velX.whole = new;
    if ((old >= 0 && new < 0) || (old <= 0 && new > 0))
    {
        entity->velX.whole = 0;
        entity->accelX.whole = 0;
    }
    old = entity->velY.whole;
    new = old + entity->accelY.whole;
    entity->velY.whole = new;
    if ((old >= 0 && new < 0) || (old <= 0 && new > 0))
    {
        entity->velY.whole = 0;
        entity->accelY.whole = 0;
    }
    if (!entity->hidden)
    {
        s32 timer = entity->timer + 1;
        entity->timer = timer;
        if (timer & 3)
            return;
        x = entity->posX.whole + RandomSigned(0x80000);
        Effect_SpawnShared(x, entity->posY.whole + RandomSigned(0x80000) - 0x100000, 0xD, 8);
    }
}

/* Player (Soma) main update: damage reactions, collision, state machine. */

static inline void SetPlayerAnimBoxFlags(struct EwramData_EntityData *entity, u8 anim, const struct PlayerBodyBox *table, s32 flag, u32 *playerFlags)
{
    struct PlayerBodyBox box = table[0];
    s32 pal;

    if (!(*playerFlags & ACTION_LOCK_ANIMATION) && entity->animScriptIndex != anim)
    {
        Anim_StartIndexed(entity, anim, 3, flag);
        HitBox_SetBody(entity, &box);
        entity->ext.player.requestedAnim = 0xFF;
        entity->ext.player.actionFlags &= ~PLAYER_ACTION_ANIM_FINISHED;
        pal = sSomaAnimPalettes[anim];
        if (entity->ext.player.animPalette != pal)
        {
            entity->ext.player.animPalette = pal;
            ObjPalette_LoadRange(sSomaPalette, pal, 1, 0);
        }
    }
}

static inline s32 TryBackdash(struct EwramData_EntityData *entity)
{
    if ((NEW & gEwramData->playerStatus.abilityButton) && !(HELD & KEY_UP) && Player_HasAbility(0)
        && !(FLAGS(entity) & (PLAYER_ACTION_AIRBORNE | PLAYER_ACTION_CROUCHING | PLAYER_ACTION_LOW_CEILING
            | PLAYER_ACTION_BACKDASHING)))
    {
        entity->ext.player.requestedAnim = 0x15;
        SetPlayerBox(entity, 0x15, sSomaStandingBodyBox);
        FLAGS(entity) = (FLAGS(entity) & ~PLAYER_ACTION_ANIM_FINISHED) | PLAYER_ACTION_BACKDASHING;
        entity->timer = 0;
        if (!entity->flipX)
            entity->velX.whole = -Q16(3.75);
        else
            entity->velX.whole = Q16(3.75);
        Afterimage_Create(entity, 0, 8, 0x1D);
        Afterimage_Create(entity, 0, 6, 0x1C);
        PlaySong(0xA9);
        return 1;
    }
    return 0;
}

#define DUST_SIDE (!gEwramData->playerState.player->flipX)

/* These inline boundaries keep address temporaries separate during allocation. */
static inline u16 GetDamageType(struct EwramData *data)
{
    return data->playerState.hitReaction;
}

/* Preserve both frame addresses across animation/palette calls. The register
 * constraints reproduce agbcc allocation; the lock mask and the palette share
 * one variable (this matches the original allocation). */
static inline void RefreshPlayerAnim(struct EwramData_EntityData *entity)
{
    register u8 *framePtr asm("r5") = &entity->animStep; /* FAKEMATCH: pinned register */
    u8 frame = *framePtr;
    register u8 *timerPtr asm("r4") = &entity->animTimer; /* FAKEMATCH: pinned register */
    u8 timer = *timerPtr;
    u8 anim = Weapon_GetPlayerAttackAnim(0);

    struct PlayerBodyBox box = sSomaStandingBodyBox[0];
    s32 value = gEwramData->playerState.actionLockFlags;
    value &= ACTION_LOCK_ANIMATION;

    if (!value && entity->animScriptIndex != anim)
    {
        Anim_StartIndexed(entity, anim, 3, 0);
        HitBox_SetBody(entity, &box);
        entity->ext.player.requestedAnim = 0xFF;
        entity->ext.player.actionFlags &= ~PLAYER_ACTION_ANIM_FINISHED;
        value = sSomaAnimPalettes[anim];
        if (entity->ext.player.animPalette != value)
        {
            entity->ext.player.animPalette = value;
            ObjPalette_LoadRange(sSomaPalette, value, 1, 0);
        }
        *framePtr = frame;
        *timerPtr = timer;
    }

}
static inline s32 GetHitX(struct EwramData *data)
{
    return data->playerState.hitSourceX;
}

static inline const struct PlayerBodyBox *GetSlideBox(void)
{
    return &sSomaCrouchBodyBoxes[1];
}

/**
 * @brief Character-0 main entity update: process damage reactions,
 * world collision, input/state dispatch, animation and tracked hit
 * state. Entry 0 of sPlayerUpdateFuncs; retain all compiler constraints.
 */
void Soma_Update(struct EwramData_EntityData *entity)
{
    struct EwramData *hurtData;
    u32 *hurtFlags;
    s32 maxAir;
    s32 maxSpeed;
    s32 speed;
    s32 count;
    u16 x, y;
    /* HI mode retains the temporary -1 and copy shared with the Julius twin. */
    register s16 none asm("r5"); /* FAKEMATCH: pinned register */
    u8 kind;

    maxAir = 0x18000;
    if (gEwramData->playerState.standingPlatform != NULL)
        gEwramData->playerState.standingPlatform = NULL;
    FLAGS(entity) &= ~(PLAYER_ACTION_TOUCHING_WALL | PLAYER_ACTION_ANIM_FINISHED);
    if (entity->animFlags & ANIM_FLAG_FINISHED)
    {
        FLAGS(entity) |= PLAYER_ACTION_ANIM_FINISHED;
        FLAGS(entity) &= ~PLAYER_ACTION_BACKDASHING;
    }
    entity->hit.flags |= HIT_NO_ATTACK;
    Player_PruneTrackedEntities();
    entity->ext.player.drawOffsetY = 0;
    entity->ext.player.drawOffsetX = 0;
    entity->posX.whole += entity->velX.whole + PLAYER_CONVEYOR_VELOCITY(entity);
    if (entity->velY.whole > Q16(8))
        entity->velY.whole = Q16(8);
    entity->posY.whole += entity->velY.whole;
    count = 2;
    PLAYER_CONVEYOR_VELOCITY(entity) = 0;
    if (entity->ext.player.floorKind == 0xFF)
    {
        x = GetEntityRoomXPositionInteger(entity);
        y = GetEntityRoomYPositionInteger(entity) - 4;
        if ((FLAGS(entity) & PLAYER_ACTION_CROUCHING) || (gEwramData->playerStatus.soulStateFlags & SOUL_STATE_BAT_FORM))
            count = 1;
        if (count != 0)
        {
        probe:
            {
                s32 tx = x << 16;
                s32 ty = (s16)y;
                u8 d = Collision_GetTile(tx >> 16, ty);

                if (SlopeKind(d) == 0 && !(d & 0xC0) && (d & 4))
                    kind = (d & 0x30) >> 4;
                else
                    kind = 0xFF;
                entity->ext.player.floorKind = kind;
                if (kind == 0xFF)
                {
                    y = (u32)((y << 16) - 0x180000) >> 16;
                    count--;
                    if (count != 0)
                        goto probe;
                }
            }
        }
    }
    switch (entity->ext.player.floorKind)
    {
        case 0:
            SpikeDamage(entity, 1);
            break;
        case 1:
            SpikeDamage(entity, 0);
            break;
        case 2:
            PLAYER_CONVEYOR_VELOCITY(entity) = gEwramData->gameState.conveyorSpeed;
            break;
        case 3:
            PLAYER_CONVEYOR_VELOCITY(entity) = -gEwramData->gameState.conveyorSpeed;
            break;
    }
    none = -1;
    entity->ext.player.floorKind = 0xFF;
    if (gEwramData->playerState.pendingHitDamage != 0)
    {
        if (gEwramData->playerStatus.currentHP <= 0)
        {
            gEwramData->playerState.actionLockFlags &= ~(ACTION_LOCK_HORIZONTAL_MOVE | ACTION_LOCK_ANIMATION);
            Soma_StartDeath(entity);
        }
        else if (gEwramData->playerStatus.statusEffects & STATUS_EFFECT_PETRIFY)
        {
            if (entity->state == PLAYER_STATE_BAT_FORM)
                Soma_ResolveBatExitCollision(entity);
            entity->palette = 0;
            entity->state = PLAYER_STATE_STATUS_REACTION;
            FLAGS(entity) |= PLAYER_ACTION_HURT;
            if (FLAGS(entity) & PLAYER_ACTION_AIRBORNE)
            {
                s32 accel;

                if ((s32)gEwramData->playerState.hitSourceX > entity->posX.whole)
                {
                    entity->velX.whole = -Q16(1.5);
                    accel = 0x200;
                }
                else
                {
                    entity->velX.whole = Q16(1.5);
                    accel = -0x200;
                }
                entity->accelX.whole = accel;
                entity->velY.whole = -Q16(2);
                entity->accelY.whole = -0x1000;
                FLAGS(entity) |= PLAYER_ACTION_AIRBORNE;
            }
            FLAGS(entity) &= ~PLAYER_ACTION_ANIM_FINISHED;
        }
        else if (gEwramData->playerState.hitReaction == 3)
        {
            struct EwramData *ewram;
            struct EwramData_EntityData *player;

            if (entity->state == PLAYER_STATE_BAT_FORM)
                Soma_ResolveBatExitCollision(entity);
            ewram = gEwramData;
            ewram->playerState.actionLockFlags &= ~(ACTION_LOCK_HORIZONTAL_MOVE | ACTION_LOCK_ANIMATION);
            ewram->playerState.player->velX.whole = ewram->playerState.knockbackVelocityX;
            ewram->playerState.player->velY.whole = ewram->playerState.knockbackVelocityY;
            player = ewram->playerState.player;
            player->accelX.whole = (player->velX.whole < 0) ? 0x1000 : -0x1000;
            Player_SetHurtState(entity, PLAYER_STATE_KNOCKBACK_FROM_IMPULSE);
            FLAGS(entity) &= ~PLAYER_ACTION_ANIM_FINISHED;
            PlaySong(0x196);
            entity->palette = 0;
        }
        else if (gEwramData->playerState.hitReaction != 2)
        {
            if ((gEwramData->playerStatus.soulStateFlags & (SOUL_STATE_BAT_FORM | SOUL_STATE_STEADFAST)) == SOUL_STATE_STEADFAST)
            {
                SetHitTimer(entity, 8, 30);
            }
            else
            {
                if (entity->state == PLAYER_STATE_BAT_FORM)
                    Soma_ResolveBatExitCollision(entity);
                entity->palette = 0;
                hurtData = gEwramData;
                hurtFlags = &hurtData->playerState.actionLockFlags;
                hurtData->playerState.actionLockFlags &= ~(ACTION_LOCK_HORIZONTAL_MOVE | ACTION_LOCK_ANIMATION);
                if (GetDamageType(hurtData) == 0 && !(FLAGS(entity) & PLAYER_ACTION_AIRBORNE))
                {
                    none |= entity->animScriptIndex;
                    entity->animScriptIndex = none;
                    if (!(FLAGS(entity) & PLAYER_ACTION_CROUCHING))
                    {
                        if ((!entity->flipX && GetHitX(hurtData) > entity->posX.whole)
                            || (entity->flipX && GetHitX(hurtData) < entity->posX.whole))
                            SetPlayerAnimBox(entity, 0xE, sSomaStandingBodyBox, 0);
                        else
                            SetPlayerAnimBox(entity, 0x10, sSomaStandingBodyBox, 0);
                    }
                    else
                    {
                        SetPlayerAnimBoxFlags(entity, 0xF, sSomaCrouchBodyBoxes, 0, hurtFlags);
                    }
                    SetHitTimer(entity, 8, 50);
                    FLAGS(entity) |= PLAYER_ACTION_HURT;
                    entity->state = PLAYER_STATE_GROUND_HURT;
                    PlaySong(0x19B);
                }
                else
                {
                    s32 accel;

                    if ((s32)gEwramData->playerState.hitSourceX > entity->posX.whole)
                    {
                        if (!entity->flipX)
                            SetPlayerAnimBox(entity, 0x11, sSomaStandingBodyBox, 0);
                        else
                            SetPlayerAnimBox(entity, 0x10, sSomaStandingBodyBox, 0);
                        entity->velX.whole = -Q16(1.5);
                        accel = 0x200;
                    }
                    else
                    {
                        if (entity->flipX)
                            SetPlayerAnimBox(entity, 0x11, sSomaStandingBodyBox, 0);
                        else
                            SetPlayerAnimBox(entity, 0x10, sSomaStandingBodyBox, 0);
                        entity->velX.whole = Q16(1.5);
                        accel = -0x200;
                    }
                    entity->accelX.whole = accel;
                    entity->velY.whole = -Q16(2);
                    entity->accelY.whole = -0x1000;
                    FLAGS(entity) |= PLAYER_ACTION_AIRBORNE | PLAYER_ACTION_HURT;
                    entity->state = PLAYER_STATE_KNOCKBACK;
                    PlaySong(0x195);
                }
                FLAGS(entity) &= ~PLAYER_ACTION_ANIM_FINISHED;
            }
        }
    }
    if (!(gEwramData->playerState.actionLockFlags & ACTION_LOCK_WORLD_COLLISION))
        Soma_ResolveWorldCollision(entity);
    gEwramData->playerState.actionLockFlags &= ~ACTION_LOCK_WORLD_COLLISION;
    gEwramData->playerState.cachedPlayerX = entity->posX.whole;
    gEwramData->playerState.cachedPlayerY = entity->posY.whole;

    switch (entity->state)
    {
        case PLAYER_STATE_NORMAL:
            maxSpeed = 0x18000;
            speed = entity->velX.whole;
            if (speed < 0)
                speed = -speed;
            if (!(FLAGS(entity) & (PLAYER_ACTION_AIRBORNE | PLAYER_ACTION_BACKDASHING)))
            {
                if (!(FLAGS(entity) & PLAYER_ACTION_TOUCHING_WATER))
                {
                    if (speed > maxSpeed)
                    {
                        if (!(HELD & (KEY_RIGHT | KEY_LEFT)) || (HELD & KEY_DOWN))
                        {
                            if (!(entity->timer & 3))
                                Player_SpawnEffectSet(2, !gEwramData->playerState.player->flipX);
                        }
                        else if ((HELD & KEY_LEFT) && entity->velX.whole > maxSpeed)
                            Player_SpawnEffectSet(2, !gEwramData->playerState.player->flipX);
                        else if ((HELD & KEY_RIGHT) && entity->velX.whole < -Q16(1.5))
                            Player_SpawnEffectSet(2, !gEwramData->playerState.player->flipX);
                    }
                }
                else if (!(FLAGS(entity) & PLAYER_ACTION_SUBMERGED))
                {
                    if (speed > maxSpeed)
                    {
                        if (!(entity->timer & 3))
                            Player_SpawnSurfaceEffect(1);
                    }
                    else if (speed > 0xC000)
                    {
                        if (!(entity->timer & 7))
                            Player_SpawnSurfaceEffect(1);
                    }
                }
            }
            if (gEwramData->playerStatus.soulStateFlags & SOUL_STATE_DASH)
                maxSpeed = 0x40000;
            TryBackdash(entity);
            if (!(FLAGS(entity) & (PLAYER_ACTION_CROUCHING | PLAYER_ACTION_LOW_CEILING | PLAYER_ACTION_BACKDASHING)))
            {
                if (((HELD & KEY_RIGHT) && entity->flipX) || ((HELD & KEY_LEFT) && !entity->flipX))
                {
                    if (!(FLAGS(entity) & PLAYER_ACTION_AIRBORNE))
                        SetPlayerBox(entity, 0x18, sSomaStandingBodyBox);
                    else if ((FLAGS(entity) & (PLAYER_ACTION_HIGH_JUMP | PLAYER_ACTION_SWIMMING)) == PLAYER_ACTION_SWIMMING)
                        SetPlayerBox(entity, 0x29, sSomaStandingBodyBox);
                }
                GroundControl(entity, maxSpeed);
                if (!(FLAGS(entity) & PLAYER_ACTION_AIRBORNE))
                {
                    if ((entity->velX.whole > 0 && (FLAGS(entity) & PLAYER_ACTION_SLOPE_UP_RIGHT))
                        || (entity->velX.whole < 0 && (FLAGS(entity) & PLAYER_ACTION_SLOPE_UP_LEFT)))
                        SlopeSlowdown(entity, 0x18, 0x14, 0x12);
                }
            }
            else if (!(FLAGS(entity) & PLAYER_ACTION_BACKDASHING))
            {
                if (HELD & KEY_LEFT)
                    entity->flipX = 1;
                else if (HELD & KEY_RIGHT)
                    entity->flipX = 0;
                entity->accelX.whole = (entity->velX.whole < 0) ? Q16(0.25) : -Q16(0.25);
            }
            else
            {
                if (!(FLAGS(entity) & PLAYER_ACTION_AIRBORNE) && speed > 0x18000)
                {
                    if (!(entity->timer & 3))
                        Player_SpawnEffectSet(2, !gEwramData->playerState.player->flipX);
                    if (!(FLAGS(entity) & PLAYER_ACTION_AIRBORNE))
                    {
                        if ((entity->velX.whole > 0 && (FLAGS(entity) & PLAYER_ACTION_SLOPE_UP_RIGHT))
                            || (entity->velX.whole < 0 && (FLAGS(entity) & PLAYER_ACTION_SLOPE_UP_LEFT)))
                            SlopeSlowdown(entity, 0x17, 0x13, 0x11);
                    }
                }
                entity->accelX.whole = (entity->velX.whole < 0) ? 0x2800 : -0x2800;
            }
            ApplyAccelX(entity);
            if (FLAGS(entity) & PLAYER_ACTION_ON_GROUND)
            {
                entity->timer++;
                if (!(FLAGS(entity) & (PLAYER_ACTION_ANY_AIR | PLAYER_ACTION_BACKDASHING)))
                {
                    if ((HELD & KEY_DOWN) || (FLAGS(entity) & PLAYER_ACTION_LOW_CEILING)
                        || (gEwramData->playerStatus.inputOverrides & INPUT_OVERRIDE_DOWN))
                    {
                        if (!(FLAGS(entity) & PLAYER_ACTION_CROUCHING))
                        {
                            FLAGS(entity) = (FLAGS(entity) | PLAYER_ACTION_CROUCHING) & ~PLAYER_ACTION_BACKDASHING;
                            SetPlayerBox(entity, 9, sSomaCrouchBodyBoxes);
                        }
                        if (REQ(entity) == 0xFF)
                            SetPlayerAnimBox(entity, 2, sSomaCrouchBodyBoxes, 1);
                    }
                    else if (HELD & (KEY_RIGHT | KEY_LEFT))
                    {
                        if (!(FLAGS(entity) & PLAYER_ACTION_BACKDASHING) && REQ(entity) != 0x18)
                        {
                            if (!(gEwramData->playerStatus.soulStateFlags & SOUL_STATE_DASH))
                            {

                                if (entity->animScriptIndex != 1 && entity->animScriptIndex != 0x1A && entity->animScriptIndex != 0x18)
                                    SetPlayerAnimBox(entity, 0x1A, sSomaStandingBodyBox, 0);
                                if (FLAGS(entity) & PLAYER_ACTION_ANIM_FINISHED)
                                    SetPlayerAnimBox(entity, 1, sSomaStandingBodyBox, 1);
                            }
                            else
                                SetPlayerAnimBox(entity, 3, sSomaStandingBodyBox, 1);
                        }
                    }
                    else
                    {
                        if (!(FLAGS(entity) & PLAYER_ACTION_CROUCHING) && (HELD & KEY_UP))
                        {
                            if (entity->ext.player.upHoldTimer < 4)
                                entity->ext.player.upHoldTimer++;
                            else
                            {
                                SetPlayerAnimBox(entity, 0x17, sSomaStandingBodyBox, 0);
                                goto ground_actions;
                            }
                        }
                        else
                            entity->ext.player.upHoldTimer = 0;
                        if (!(FLAGS(entity) & PLAYER_ACTION_BACKDASHING))
                        {
                            u8 anim = entity->animScriptIndex;

                            if (anim != 0x1A && anim != 0 && anim != 0x18 && speed > 0xFFFF)
                                SetPlayerBox(entity, 0x19, sSomaStandingBodyBox);
                        }
                        if (REQ(entity) == 0xFF || entity->animScriptIndex == 0x1A)
                        {
                            FLAGS(entity) &= ~PLAYER_ACTION_BACKDASHING;
                            SetPlayerAnimBox(entity, 0, sSomaStandingBodyBox, 1);
                        }
                    }
                    if ((FLAGS(entity) & (PLAYER_ACTION_CROUCHING | PLAYER_ACTION_LOW_CEILING)) == PLAYER_ACTION_CROUCHING
                        && !(gEwramData->playerStatus.inputOverrides & INPUT_OVERRIDE_DOWN)
                        && !(HELD & KEY_DOWN))
                    {
                        FLAGS(entity) &= ~PLAYER_ACTION_CROUCHING;
                        SetPlayerBox(entity, 0xA, sSomaStandingBodyBox);
                    }
                }
            }
        ground_actions:
            if ((HELD & KEY_UP) && (NEW & gEwramData->playerStatus.attackButton)
                && !(FLAGS(entity) & (PLAYER_ACTION_AIR_ATTACK | PLAYER_ACTION_RED_SOUL | PLAYER_ACTION_CROUCHING)))
                Soma_CastEquippedRedSoul(entity, 0);
            Soma_HandleWeaponAttackInput(entity);
            TrySlide(entity);
            Soma_HandleJumpInput(entity);
            Soma_UpdateJumpControl(entity);
            Soma_HandleBlueSoulInput(entity);
            break;
        case PLAYER_STATE_WEAPON_ATTACK:
            if (gEwramData->playerStatus.soulStateFlags & SOUL_STATE_DASH)
                maxAir = 0x40000;
            AirControl(entity, FLAGS(entity), maxAir);
            ApplyAccelX(entity);
            if ((gEwramData->playerStatus.soulStateFlags & SOUL_STATE_CAST_DURING_ATTACK) && (HELD & KEY_UP)
                && (NEW & gEwramData->playerStatus.attackButton)
                    && !(FLAGS(entity) & (PLAYER_ACTION_AIR_ATTACK | PLAYER_ACTION_RED_SOUL | PLAYER_ACTION_CROUCHING)))
                Soma_CastEquippedRedSoul(entity, 0);
            if (Weapon_KeepsAttackOnLanding() && (FLAGS(entity) & PLAYER_ACTION_AIR_ATTACK))
            if (FLAGS(entity) & PLAYER_ACTION_ON_GROUND)
            {
                RefreshPlayerAnim(entity);
                FLAGS(entity) &= ~PLAYER_ACTION_AIR_ATTACK;
            }
            if (FLAGS(entity) & PLAYER_ACTION_ANIM_FINISHED)
            {
                u32 flags = FLAGS(entity) & ~(PLAYER_ACTION_ANY_WEAPON | PLAYER_ACTION_ANIM_FINISHED);

                FLAGS(entity) = flags;
                if (!(flags & PLAYER_ACTION_AIRBORNE))
                {
                    if (!(flags & PLAYER_ACTION_CROUCHING))
                        SetPlayerBoxIfFree(entity, Weapon_GetPlayerAttackAnim(3), sSomaStandingBodyBox);
                    else
                        SetPlayerBoxIfFree(entity, Weapon_GetPlayerAttackAnim(4), sSomaCrouchBodyBoxes);
                }
                entity->state = PLAYER_STATE_NORMAL;
            }
            else if (TryBackdash(entity))
            {
                FLAGS(entity) &= ~(PLAYER_ACTION_ANY_WEAPON | PLAYER_ACTION_ANIM_FINISHED);
                entity->state = PLAYER_STATE_NORMAL;
            }
            Soma_UpdateJumpControl(entity);
            Soma_HandleBlueSoulInput(entity);
            break;
        case PLAYER_STATE_SKILL_CAST:
        {
            u32 flags;

            if (gEwramData->playerStatus.soulStateFlags & SOUL_STATE_DASH)
                maxAir = 0x40000;
            if (entity->subState && entity->animStep == 3)
            {
                PlaySong(0xEB);
                entity->subState = 0;
                if (!entity->flipX)
                    entity->velX.whole = Q16(4);
                else
                    entity->velX.whole = -Q16(4);
            }
            flags = FLAGS(entity);
            AirControl(entity, FLAGS(entity), maxAir);
            ApplyAccelX(entity);
            if (FLAGS(entity) & PLAYER_ACTION_ANIM_FINISHED)
            {
                FLAGS(entity) &= ~(PLAYER_ACTION_RED_SOUL | PLAYER_ACTION_ANIM_FINISHED);
                entity->state = PLAYER_STATE_NORMAL;
            }
            Soma_UpdateJumpControl(entity);
            Soma_HandleBlueSoulInput(entity);
            break;
        }
        case PLAYER_STATE_SLIDE:
        {
            /* Keep the short-lived source addresses separate from the saved
             * pointers. The timer uses r8; leave frame unconstrained. Binding
             * frame to r7 also changes allocation in earlier states. Both
             * expanded animation branches retain their own stack box. */
            register u8 *sourceFrame asm("r3") = &entity->animStep; /* FAKEMATCH: pinned register */
            u32 frame = *sourceFrame;
            u8 *sourceTimer = &entity->animTimer;
            u32 timer = *sourceTimer;
            u32 slope = FLAGS(entity) & PLAYER_ACTION_SLOPE_UP_LEFT;
            register u8 *framePtr asm("r5") = sourceFrame; /* FAKEMATCH: pinned register */
            u8 *timerPtr = sourceTimer;
            s32 abs;
            u32 flags;
            if ((slope && (u8)entity->ext.player.slopeLevel == 1 && !entity->flipX)
                || ((FLAGS(entity) & PLAYER_ACTION_SLOPE_UP_RIGHT) && (u8)entity->ext.player.slopeLevel == 1 && entity->flipX))
            {
                struct PlayerBodyBox box = *GetSlideBox();
                s32 pal;

                if (!(gEwramData->playerState.actionLockFlags & ACTION_LOCK_ANIMATION) && entity->animScriptIndex != 0x2E)
                {
                    Anim_StartIndexed(entity, 0x2E, 3, 0);
                    HitBox_SetBody(entity, &box);
                    entity->ext.player.requestedAnim = 0xFF;
                    entity->ext.player.actionFlags &= ~PLAYER_ACTION_ANIM_FINISHED;
                    pal = sSomaAnimPalettes[0x2E];
                    if (entity->ext.player.animPalette != pal)
                    {
                        entity->ext.player.animPalette = pal;
                        ObjPalette_LoadRange(sSomaPalette, pal, 1, 0);
                    }
                    *framePtr = frame;
                    *timerPtr = timer;
                }
            }
            else
            {
                struct PlayerBodyBox box = *GetSlideBox();
                s32 pal;

                if (!(gEwramData->playerState.actionLockFlags & ACTION_LOCK_ANIMATION) && entity->animScriptIndex != 0x1F)
                {
                    Anim_StartIndexed(entity, 0x1F, 3, 0);
                    HitBox_SetBody(entity, &box);
                    entity->ext.player.requestedAnim = 0xFF;
                    entity->ext.player.actionFlags &= ~PLAYER_ACTION_ANIM_FINISHED;
                    pal = sSomaAnimPalettes[0x1F];
                    if (entity->ext.player.animPalette != pal)
                    {
                        entity->ext.player.animPalette = pal;
                        ObjPalette_LoadRange(sSomaPalette, pal, 1, 0);
                    }
                    *framePtr = frame;
                    *timerPtr = timer;
                }
            }
            entity->hit.flags &= ~HIT_NO_ATTACK;
            abs = entity->velX.whole;
            if (abs < 0)
                abs = -abs;
            if (abs > 0x18000 && !(entity->timer & 3))
                Player_SpawnEffectSet(2, DUST_SIDE);
            ApplyAccelX(entity);
            flags = FLAGS(entity);
            if (flags & PLAYER_ACTION_AIRBORNE)
                entity->timer = 0x20;
            if (++entity->timer > 0x1F)
            {
                FLAGS(entity) &= ~PLAYER_ACTION_WEAPON_ATTACK;
                entity->state = PLAYER_STATE_NORMAL;
            }
            Soma_UpdateVerticalMovement(entity);
            Soma_HandleBlueSoulInput(entity);
            break;
        }
        case PLAYER_STATE_HEAVY_LANDING:
        {
            u32 flags;
            u8 t;

            Decel(entity, 0x3000);
            t = entity->timer;
            if (t <= 7)
            {
                if ((FLAGS(entity) & PLAYER_ACTION_HURT) && t == 6)
                {
                    s32 abs = entity->velX.whole;

                    if (abs < 0)
                        abs = -abs;
                    if (abs > 0x2000 && (RandomNumberGenerator() & 3))
                        PlaySong(0x199);
                }
                if (!(entity->timer & 3))
                    Player_SpawnEffectSet(0, DUST_SIDE);
                entity->timer++;
            }
            flags = FLAGS(entity);
            if (flags & PLAYER_ACTION_HEAVY_LANDING)
            {
                u32 f2 = flags | PLAYER_ACTION_CROUCHING;

                FLAGS(entity) = f2;
                if ((f2 & (PLAYER_ACTION_ON_GROUND | PLAYER_ACTION_ANIM_FINISHED)) != PLAYER_ACTION_ON_GROUND)
                {
                    FLAGS(entity) = f2 & ~(PLAYER_ACTION_HURT | PLAYER_ACTION_HEAVY_LANDING);
                    entity->state = PLAYER_STATE_NORMAL;
                }
                else if (f2 & PLAYER_ACTION_HURT)
                {
                    Soma_HandleWeaponAttackInput(entity);
                    TrySlide(entity);
                    Soma_HandleJumpInput(entity);
                    Soma_UpdateJumpControl(entity);
                    if (FLAGS(entity) & PLAYER_ACTION_AIRBORNE)
                        entity->state = PLAYER_STATE_NORMAL;
                    if (entity->state != PLAYER_STATE_HEAVY_LANDING)
                        FLAGS(entity) &= ~(PLAYER_ACTION_HURT | PLAYER_ACTION_HEAVY_LANDING);
                }
            }
            Soma_HandleBlueSoulInput(entity);
            break;
        }
        case PLAYER_STATE_HIGH_JUMP:
            if (entity->velY.whole > 0)
                entity->state = PLAYER_STATE_NORMAL;
            Soma_UpdateJumpControl(entity);
            Soma_HandleBlueSoulInput(entity);
            break;
        case PLAYER_STATE_CEILING_IMPACT:
            if (FLAGS(entity) & PLAYER_ACTION_ANIM_FINISHED)
                entity->state = PLAYER_STATE_NORMAL;
            break;
        case PLAYER_STATE_DIVE_ATTACK:
            Soma_UpdateDiveAttack(entity);
            Soma_UpdateVerticalMovement(entity);
            break;
        case PLAYER_STATE_GROUND_HURT:
        {
            u32 flags;

            FLAGS(entity) &= ~(PLAYER_ACTION_ANY_ATTACK | PLAYER_ACTION_BACKDASHING);
            Decel(entity, 0x8000);
            flags = FLAGS(entity);
            if (flags & PLAYER_ACTION_ANIM_FINISHED)
            {
                FLAGS(entity) = flags & ~PLAYER_ACTION_HURT;
                entity->state = PLAYER_STATE_NORMAL;
            }
            Soma_UpdateVerticalMovement(entity);
            Soma_HandleBlueSoulInput(entity);
            break;
        }
        case PLAYER_STATE_KNOCKBACK:
            Soma_UpdateKnockback(entity);
            break;
        case PLAYER_STATE_KNOCKBACK_FROM_IMPULSE:
            Soma_UpdateKnockbackFromImpulse(entity);
            break;
        case PLAYER_STATE_STATUS_REACTION:
            Soma_UpdateStatusReaction(entity);
            break;
        case PLAYER_STATE_BAT_FORM:
            Soma_UpdateBatForm(entity);
            break;
        case PLAYER_STATE_TRANSFORMATION_DASH:
            Soma_UpdateTransformationDash(entity);
            break;
        case PLAYER_STATE_BLUE_SOUL:
            if (gEwramData->playerState.activeBlueSoulEntities[0] == NULL)
            {
                entity->ext.player.requestedAnim = 0xFF;
                entity->state = PLAYER_STATE_NORMAL;
            }
            break;
        case PLAYER_STATE_DEATH:
        Player_SetInvulnerable(4);
            Player_UpdateDeath(entity);
            break;
        case PLAYER_STATE_SCRIPTED_ANIMATION:
            FLAGS(gEwramData->playerState.player) &= PLAYER_ACTION_SCRIPTED_MOTION;
            entity->state = PLAYER_STATE_NORMAL;
            break;
    }

    if (entity->ext.player.invulnerableTimer != 0 && --entity->ext.player.invulnerableTimer == 0)
    {
        struct EntityHit *s = &entity->hit;

        s->hitBy[2] = 0;
        s->hitBy[1] = 0;
        s->hitBy[0] = 0;
        s->hitTimer[2] = 0;
        s->hitTimer[1] = 0;
        s->hitTimer[0] = 0;
    }
    if (gEwramData->gameState.stateFlags & STATE_EVENT_RUNNING)
    Player_SetInvulnerable(2);
    else if (!(entity->ext.player.frameCounter & 7) && gEwramData->playerStatus.equippedAccessory == 0x2A
        && gEwramData->startPauseEnabled && !(FLAGS(entity) & (PLAYER_ACTION_AIRBORNE | PLAYER_ACTION_TOUCHING_WALL))
            && (HELD & (KEY_RIGHT | KEY_LEFT)))
    {
        if (++gEwramData->playerStatus.currentExperience > 99999999)
            gEwramData->playerStatus.currentExperience = 99999999;
        if (Player_ApplyEarnedLevels(&gEwramData->playerStatus))
            Effect_CreatePlayerFlash(0);
    }
    if (PLAYER_BLINK_TIMER(entity) != 0)
    {
        PLAYER_BLINK_TIMER(entity)--;
        entity->drawSkip = 1;
        if (PLAYER_BLINK_TIMER(entity) == 0)
            entity->drawSkip = 0;
    }
    if (!(gEwramData->playerState.actionLockFlags & ACTION_LOCK_WALL_PROBES))
    {
        u32 ptr;

        if (entity->state == PLAYER_STATE_SLIDE || (FLAGS(entity) & PLAYER_ACTION_LOW_CEILING))
            ptr = (u32)sSomaWallProbesSet3;
        else if (FLAGS(entity) & PLAYER_ACTION_SWIMMING)
            ptr = (u32)sSomaWallProbesSet2;
        else if (!(FLAGS(entity) & PLAYER_ACTION_AIRBORNE))
            ptr = (u32)sSomaWallProbesStand;
        else
        {
            if (entity->ext.player.onStairs != 0)
                gEwramData->playerState.wallProbeY0 = -12;
            else
            {
                u16 vx = (entity->velX.part16.integer < 0) ? -entity->velX.part16.integer : entity->velX.part16.integer;
                u16 vy = (entity->velY.part16.integer < 0) ? -entity->velY.part16.integer : entity->velY.part16.integer;

                if ((s16)vx <= 2 || entity->velY.part16.integer > 0)
                    gEwramData->playerState.wallProbeY0 = -(s16)vy / 2 - 4;
                else
                    gEwramData->playerState.wallProbeY0 = -12;
            }
            ptr = (u32)&gEwramData->playerState.wallProbeCount;
        }
        entity->ext.player.wallProbes = ptr;
    }
    if (!(gEwramData->playerState.actionLockFlags & ACTION_LOCK_ANIMATION) && REQ(entity) != 0xFF)
    {
        if (entity->animScriptIndex != REQ(entity))
        {
            Anim_StartIndexed(entity, REQ(entity), 3, 0);
            FLAGS(entity) &= ~PLAYER_ACTION_ANIM_FINISHED;
        }
        else if (FLAGS(entity) & PLAYER_ACTION_ANIM_FINISHED)
            entity->ext.player.requestedAnim = 0xFF;
    }
    Anim_Update(entity);
    HitBox_UpdatePlayerRects();
    YellowSoul_CreateEquippedEntity(entity);
    Player_ApplyPreparedStats();
    Player_UpdateStatusAndRegen(entity);
    Player_RecalculateAttackDefense();
    gEwramData->playerState.collisionQueueCount = 0;
    if (gEwramData->playerState.actionLockFlags & ACTION_LOCK_HORIZONTAL_MOVE)
    {
        entity->velX.whole = 0;
        entity->accelX.whole = 0;
    }
    if (gEwramData->playerStatus.inputOverrides != 0)
        gEwramData->playerStatus.inputOverrides = 0;
    if (gEwramData->playerStatus.soulStateFlags != 0 && (gEwramData->playerStatus.soulStateFlags & SOUL_STATE_ABSORB_HP)
        && (FLAGS(entity) & PLAYER_ACTION_ATTACK_CONNECTED))
        Player_RestoreHP(5);
    gEwramData->playerState.pendingHitDamage = 0;
    FLAGS(entity) &= ~(PLAYER_ACTION_ATTACK_CONNECTED | PLAYER_ACTION_IN_CURRENT);
    gEwramData->playerState.actionLockFlags &= ~ACTION_LOCK_FRAME_MASK;
    Camera_ScrollWithPriority(0, ((s16)entity->posX.part16.integer - gEwramData->playerState.cameraAnchorX) << 16,
        ((s16)entity->posY.part16.integer - gEwramData->playerState.cameraAnchorY) << 16);
    entity->ext.player.frameCounter++;
}

static inline struct EwramData_EntityData *ReadPlayer(struct EwramData *ew)
{
    register s32 offset asm("r1") = OFFSET_OF(struct EwramData, playerState.player); /* FAKEMATCH: pinned register */
    u8 *address = (u8 *)ew + offset;
    return *(struct EwramData_EntityData **)address;
}
/**
 * @brief Return the y position above the player head for damage numbers and
 * status icons (lower in the small and crouching states).
 */
s16 Player_GetOverheadY(void)
{
    struct EwramData *ew = gEwramData;
    s32 y;

    if (ew->playerStatus.soulStateFlags & SOUL_STATE_BAT_FORM)
    {
        y = (s16)ReadPlayer(ew)->posY.part16.integer - 0x10;
        return y;
    }
    if ((ReadPlayer(ew))->ext.player.actionFlags & PLAYER_ACTION_CROUCHING)
    {
        y = (s16)ReadPlayer(ew)->posY.part16.integer - 0x16;
    }
    else
        y = (s16)ReadPlayer(ew)->posY.part16.integer - 0x22;
    return y;
}

/**
 * @brief Return one if the player is dead; otherwise select the character-
 * dependent animation under existing guards and set scripted state, facing
 * flags and velocity, returning zero.
 */
s32 Player_StartScriptedAnimation(u16 anim, u16 flags, s32 velX, s32 velY)
{
    u8 mode = 0;
    u16 left, right;

    if (gEwramData->playerStatus.currentHP <= 0)
        return 1;
    if (flags & 1)
        mode = 1;
    if (gEwramData->playerStatus.currentCharacter == 0)
    {
        u8 a = anim;
        struct EwramData_EntityData *player = gEwramData->playerState.player;
        struct PlayerBodyBox box = sSomaStandingBodyBox[0];
        s32 pal;

        if (!(gEwramData->playerState.actionLockFlags & ACTION_LOCK_ANIMATION) && player->animScriptIndex != a)
        {
            Anim_StartIndexed(player, a, 3, mode);
            HitBox_SetBody(player, &box);
            player->ext.player.requestedAnim = 0xFF;
            player->ext.player.actionFlags &= ~PLAYER_ACTION_ANIM_FINISHED;
            pal = sSomaAnimPalettes[a];
            if (player->ext.player.animPalette != pal)
            {
                player->ext.player.animPalette = pal;
                ObjPalette_LoadRange(sSomaPalette, pal, 1, 0);
            }
        }
    }
    else
    {
        switch (anim)
        {
        case 0xE:
        case 0xF:
        case 0x10:
        case 0x11:
            anim = 0xC;
            break;
        case 0x20:
            anim = 0xB;
            break;
        default:
            anim = 0;
            break;
        }
        Player_TryStartAnimation(gEwramData->playerState.player, anim, mode);
    }
    if ((left = flags & 2))
        gEwramData->playerState.player->flipX = 1;
    right = flags & 4;
    if (right)
        gEwramData->playerState.player->flipX = 0;
    gEwramData->playerState.player->state = PLAYER_STATE_SCRIPTED_ANIMATION;
    gEwramData->playerState.player->ext.player.actionFlags |= PLAYER_ACTION_SCRIPTED_MOTION;
    if (left)
        gEwramData->playerState.player->flipX = 1;
    else if (right)
        gEwramData->playerState.player->flipX = 0;
    gEwramData->playerState.player->velX.whole = velX;
    gEwramData->playerState.player->velY.whole = velY;
    return 0;
}
