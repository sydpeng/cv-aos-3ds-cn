/*
 * Player (Julius mode): collision corrections, movement, whip attack, dive attack, jumps, death, knockback, ability dash, Grand Cross and the shared player update.
 */
#include "core.h"
#include "player_entity.h"
#include "bg_and_collision.h"
#include "player_effects.h"
#include "sound.h"
#include "player_core.h"
#include "map_flags.h"
#include "soul_inventory.h"
#include "player_level.h"
#include "bg_effects.h"
#include "blue_souls.h"
#include "effects.h"
#include "enemy_common.h"
#include "hitbox.h"
#include "math_anim.h"
#include "obj_gfx.h"
#include "palette.h"
#include "player_soma.h"
#include "red_soul_skills_shared.h"
#include "data/data_0E0B68.h"
#include "data/data_118B48.h"
/* from graphics.h (not included: see the module notes) */
#include "player_physics.h"
static inline void Hit_SetType(struct EwramData_EntityData *entity, u8 type)
{
    entity->hit.type = type;
}
#include "constants/hit_flags.h"
#include "constants/songs.h"
#include "constants/player_states.h"

void Julius_TryStartDiveAttack(struct EwramData_EntityData *entity);
void Julius_UpdateVerticalMovement(struct EwramData_EntityData *entity);
void Julius_UpdateVerticalMovement(struct EwramData_EntityData *entity);
void Julius_UpdateVerticalMovement(struct EwramData_EntityData *entity);

/* entity->subState of Julius_Update */
enum {
    JULIUS_WHIP_STRIKE = 0,
    JULIUS_WHIP_HOLD_END = 1,
    JULIUS_WHIP_START_HOLD = 2,
    JULIUS_WHIP_HOLD = 3,
};

/* Julius collision with the tile map, the carrying object and moving platforms.
 * Twin of the Soma version in player/player_soma.c. */

static inline void SetJuliusAnimF(struct EwramData_EntityData *entity, u8 anim, s32 flag)
{
    if (!(gEwramData->playerState.actionLockFlags & ACTION_LOCK_ANIMATION) && entity->animScriptIndex != anim)
    {
        Anim_StartIndexed(entity, anim, 1, flag);
        entity->ext.player.requestedAnim = 0xFF;
        FLAGS(entity) &= ~PLAYER_ACTION_ANIM_FINISHED;
    }
}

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
        if (Collision_IsPointSolid(X - PLAYER_PROBE_HALF_WIDTH, Y - 7) == 0 && Collision_IsPointSolid(X + PLAYER_PROBE_HALF_WIDTH, Y - 7) == 0)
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
    if (CeilingCorrection(X - PLAYER_PROBE_HALF_WIDTH, Y - 0x14) != 0 || CeilingCorrection(X + PLAYER_PROBE_HALF_WIDTH, Y - 0x14) != 0)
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
        left = TileFloorProbe(X - PLAYER_PROBE_HALF_WIDTH, Y + 1, flag);
        UpdateFloorFlags(entity);
        right = TileFloorProbe(X + PLAYER_PROBE_HALF_WIDTH, Y + 1, flag);
        UpdateFloorFlags(entity);
    }
    else
    {
        left = FloorProbe(X - PLAYER_PROBE_HALF_WIDTH, Y + 1, flag);
        UpdateFloorFlags(entity);
        right = FloorProbe(X + PLAYER_PROBE_HALF_WIDTH, Y + 1, flag);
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
    /* Landing tail: the ROM has "bne zero; b next; <no-floor block>; next:" although the code
     * around it was optimized as one straight run (shared zero / EWRAM registers,
     * reload scratch r1 then r2). The only form found that reproduces it lets the
     * final cross-jump pass create the "b next":
     *  - "(s32)entity > N" are opaque tests that never fire; they only keep the
     *    duplicated code reachable until the last jump pass and then disappear;
     *  - the first "if (statusEffects & 4)" is a copy that is merged into the one at
     *    "next", leaving just the jump;
     *  - "dup" is a copy of the actionLockFlags test placed between them so that the
     *    reload scratch registers (which rotate r1, r2 in insn order) come out the
     *    same in both copies; it is merged back into the real test;
     *  - z / ew / g / b are explicit variables because CSE cannot carry the values
     *    across the extra labels. */
    {
    s32 z;
    struct EwramData **ew;
    struct EwramData *g;

    if (c != 0 || left != 0 || right != 0)
    {
        s32 sc = c;

        if (!CanLand(entity, sc))
            return;
        if (!IsLanding(entity, sc))
            return;
        FLAGS(entity) |= PLAYER_ACTION_ON_GROUND;
        {
        register u8 b asm("r1"); /* FAKEMATCH: pinned register */

        b = 0;
        z = 0;
        entity->ext.player.airTime = 0;
        FLAGS(entity) &= ~(PLAYER_ACTION_ANY_AIR | PLAYER_ACTION_ANIM_FINISHED);
        entity->timer = b;
        }
        PlaySong(0xBB);
        entity->posY.part16.fraction = 0;
        ew = &gEwramData;
        g = *ew;
        if ((s32)entity <= 1)
        {
            if (g->playerState.actionLockFlags & ACTION_LOCK_LANDING)
                goto zero;
            if ((s32)entity > 0)
                goto next;
            if (g->playerStatus.statusEffects & STATUS_EFFECT_PETRIFY)
            {
                entity->velY.whole = z;
                entity->accelY.whole = z;
                return;
            }
            goto cont;
        }
        if (g->playerState.actionLockFlags & ACTION_LOCK_LANDING)
            goto zero;
        goto next;
    }
    else
    {
        FLAGS(entity) &= ~PLAYER_ACTION_ON_GROUND;
        return;
    }
next:
    if (g->playerStatus.statusEffects & STATUS_EFFECT_PETRIFY)
        {
zero:
            entity->velY.whole = z;
            entity->accelY.whole = z;
            return;
        }
cont:
        if (entity->velY.whole > Q16(6.25) || (FLAGS(entity) & PLAYER_ACTION_HURT))
        {
            FLAGS(entity) |= PLAYER_ACTION_HEAVY_LANDING;
            FLAGS(entity) &= ~PLAYER_ACTION_ANY_ATTACK;
            PlaySong(0xBB);
            if (!((*ew)->playerState.actionLockFlags & ACTION_LOCK_ANIMATION) && entity->animScriptIndex != 0x13)
            {
                Anim_StartIndexed(entity, 0x13, 1, 0);
                entity->ext.player.requestedAnim = 0xFF;
                FLAGS(entity) &= ~PLAYER_ACTION_ANIM_FINISHED;
            }
            entity->state = PLAYER_STATE_HEAVY_LANDING;
        }
        else if (!(FLAGS(entity) & PLAYER_ACTION_ANY_ATTACK))
        {
            if (!(g->inputData.playerHeldInput & KEY_ALL_DIRECTIONS)
             && !((g->playerStatus.jumpButton | g->playerStatus.attackButton | g->playerStatus.abilityButton | g->playerStatus.guardianButton) & g->inputData.playerNewInput))
                entity->ext.player.requestedAnim = 0x12;
            if (gEwramData->inputData.playerHeldInput & (KEY_LEFT | KEY_RIGHT))
                SetJuliusAnimF(entity, 1, 1);
            entity->state = PLAYER_STATE_NORMAL;
        }
    entity->velY.whole = 0;
    entity->accelY.whole = 0;
    }
}

/**
 * @brief Resolve Julius collision against the tile map, carrying-object
 * callbacks and moving platforms through the existing inline reconstruction.
 */
void Julius_ResolveWorldCollision(struct EwramData_EntityData *entity)
{
    PlayerCollision(entity);
}

/* Julius_HandleWhipAttackInput. */

/* Same block as written out in Julius_UpdateKnockbackFromImpulse / Julius_TryStartAbilityDash / Julius_StartDeath. */
static inline void SetPlayerAnim(struct EwramData_EntityData *entity, s32 anim)
{
    if (!(gEwramData->playerState.actionLockFlags & ACTION_LOCK_ANIMATION) && entity->animScriptIndex != anim)
    {
        Anim_StartIndexed(entity, anim, 1, 0);
        entity->ext.player.requestedAnim = 0xFF;
        entity->ext.player.actionFlags &= ~PLAYER_ACTION_ANIM_FINISHED;
    }
}

/**
 * @brief On a new attack press (or INPUT_OVERRIDE_ATTACK in playerStatus.inputOverrides), unless
 * ACTION_LOCK_WEAPON_ATTACK or PLAYER_ACTION_ANY_ATTACK block it, select animation 0x18 (0x1A
 * when crouching), play sound 0x122, set PLAYER_ACTION_WEAPON_ATTACK, enter
 * PLAYER_STATE_WEAPON_ATTACK and start the whip helper.
 */
void Julius_HandleWhipAttackInput(struct EwramData_EntityData *entity)
{
    if (gEwramData->playerState.actionLockFlags & ACTION_LOCK_WEAPON_ATTACK)
        return;
    if (!(gEwramData->inputData.playerNewInput & gEwramData->playerStatus.attackButton)
        && !(gEwramData->playerStatus.inputOverrides & INPUT_OVERRIDE_ATTACK))
        return;
    if (entity->ext.player.actionFlags & PLAYER_ACTION_ANY_ATTACK)
        return;
    if (!(entity->ext.player.actionFlags & PLAYER_ACTION_CROUCHING))
        SetPlayerAnim(entity, 0x18);
    else
        SetPlayerAnim(entity, 0x1A);
    PlaySong(0x122);
    entity->ext.player.actionFlags |= PLAYER_ACTION_WEAPON_ATTACK;
    entity->state = PLAYER_STATE_WEAPON_ATTACK;
    entity->subState = 0;
    Julius_CreateWhipAttackEntity(entity);
}

/* Julius_TryStartDiveAttack
 * (dive attack as in Soma_TryStartDiveAttack without hitboxes). */

static inline void SetPlayerAnim2(struct EwramData_EntityData *entity, s32 anim)
{
    if (!(gEwramData->playerState.actionLockFlags & ACTION_LOCK_ANIMATION) && entity->animScriptIndex != anim)
    {
        Anim_StartIndexed(entity, anim, 1, 1);
        entity->ext.player.requestedAnim = 0xFF;
        entity->ext.player.actionFlags &= ~PLAYER_ACTION_ANIM_FINISHED;
    }
}

/**
 * @brief When the entity is AIRBORNE and neither SUBMERGED nor
 * SWIMMING, and down + new jump is pressed, enter state PLAYER_STATE_DIVE_ATTACK with downward
 * velY 0x4E000, optional +-0x40000 X, animation 9/0x1E by speed,
 * sounds 0x1EC/0xA9 and two afterimages. Julius counterpart of
 * Soma_TryStartDiveAttack, without attack-box setup.
 */
void Julius_TryStartDiveAttack(struct EwramData_EntityData *entity)
{
    struct EwramData *ew;
    u16 key;
    s32 speed;

    if ((entity->ext.player.actionFlags & (PLAYER_ACTION_AIRBORNE | PLAYER_ACTION_SUBMERGED
        | PLAYER_ACTION_SWIMMING)) != PLAYER_ACTION_AIRBORNE)
        return;
    ew = gEwramData;
    if (!(ew->inputData.playerHeldInput & KEY_DOWN))
        return;
    if (!(ew->inputData.playerNewInput & ew->playerStatus.jumpButton))
        return;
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
        SetPlayerAnim2(entity, 9);
    else
        SetPlayerAnim2(entity, 0x1E);
    gEwramData->playerState.actionLockFlags |= ACTION_LOCK_WALK;
    PlaySong(0x1EC);
    PlaySong(0xA9);
    Afterimage_Create(entity, 0, 6, 0xD5);
    Afterimage_Create(entity, 0, 3, 0xD4);
}

/**
 * @brief Update PLAYER_STATE_DIVE_ATTACK: end in water (SUBMERGED); on ATTACK_CONNECTED
 * rebound upward (velY -0x3C000), set LAUNCHED_UP, clear AIR_JUMP_USED, play
 * sound 0xB9 and return to PLAYER_STATE_NORMAL; otherwise set ACTION_LOCK_WALK.
 */
void Julius_UpdateDiveAttack(struct EwramData_EntityData *entity)
{
    if (entity->ext.player.actionFlags & PLAYER_ACTION_SUBMERGED)
    {
        entity->state = PLAYER_STATE_NORMAL;
        return;
    }
    Hit_SetType(entity, 2);
    entity->hit.flags &= ~HIT_NO_ATTACK;
    if (entity->ext.player.actionFlags & PLAYER_ACTION_ATTACK_CONNECTED)
    {
        entity->ext.player.actionFlags = (entity->ext.player.actionFlags | PLAYER_ACTION_LAUNCHED_UP)
            & ~PLAYER_ACTION_AIR_JUMP_USED;
        entity->ext.player.requestedAnim = 3;
        PlaySong(SE_PLAYER_JUMP);
        entity->velY.whole = -Q16(3.75);
        entity->accelY.whole = PLAYER_FALL_ACCEL_MIN;
        entity->state = PLAYER_STATE_NORMAL;
    }
    else
        gEwramData->playerState.actionLockFlags |= ACTION_LOCK_WALK;
}

/**
 * @brief 1F2C8 | Cast the equipped red soul on up + attack: switching soul
 * frees the old graphics (redSoulGfx); checks MP, the soul limit and a free
 * slot, spawns the soul entity, pays MP and plays animation 0x17 (PLAYER_STATE_SKILL_CAST).
 */
void Soma_TryCastRedSoulUnused(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *child;
    s8 slot;
    const struct RedSoulInfo *info;

    if (entity->ext.player.actionFlags & (PLAYER_ACTION_AIR_ATTACK | PLAYER_ACTION_RED_SOUL | PLAYER_ACTION_CROUCHING))
        return;
    if (!(gEwramData->inputData.playerHeldInput & KEY_UP))
        return;
    if (!(gEwramData->inputData.playerNewInput & gEwramData->playerStatus.attackButton))
        return;
    info = RedSoul_GetInfo(gEwramData->playerStatus.equippedRedSoul);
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
    if (info->mpCost >= gEwramData->playerStatus.currentMP)
        return;
    if (RedSoul_GetActiveLimit() <= gEwramData->playerState.nbrActiveRedSoulEntities)
        return;
    slot = RedSoul_FindFreeEntitySlot();
    if (slot < 0)
        return;
    child = EntityCreateInRange(ENTITY_SLOT_WEAPON_FIRST, ENTITY_SLOT_WEAPON_LAST, info->updateFunc);
    if (child == NULL)
        return;
    gEwramData->playerStatus.currentMP -= info->mpCost;
    gEwramData->playerState.activeRedSoulEntities[slot] = child;
    if (!(gEwramData->playerState.actionLockFlags & ACTION_LOCK_ANIMATION) && entity->animScriptIndex != 0x17)
    {
        Anim_StartIndexed(entity, 0x17, 1, 0);
        entity->ext.player.requestedAnim = 0xFF;
        entity->ext.player.actionFlags &= ~PLAYER_ACTION_ANIM_FINISHED;
    }
    entity->ext.player.actionFlags |= PLAYER_ACTION_RED_SOUL;
    entity->state = PLAYER_STATE_SKILL_CAST;
    child->ext.redSoul.owner = entity;
    child->ext.redSoul.slot = slot;
    child->ext.redSoul.id = gEwramData->playerStatus.equippedRedSoul;
    child->ext.redSoul.param = info->param;
    child->roomActive = 1;
    entity->ext.player.actionFlags &= ~(PLAYER_ACTION_ANY_WEAPON | PLAYER_ACTION_ANIM_FINISHED);
}

/**
 * @brief Process the ability-button high jump (PLAYER_STATE_HIGH_JUMP, requires AIRBORNE),
 * the ordinary jump and both additional-jump variants (AIR_JUMP_USED or
 * SWIM_STROKE marks use), then fall through to the dive-attack
 * start check unless the 0x800000 variant was taken.
 */
void Julius_HandleJumpInput(struct EwramData_EntityData *entity)
{
    u32 flags = entity->ext.player.actionFlags;

    if (flags & PLAYER_ACTION_CEILING_ABOVE)
        return;
    if (flags & PLAYER_ACTION_ANY_ATTACK)
        return;
    if (gEwramData->inputData.playerNewInput & gEwramData->playerStatus.abilityButton)
    if (flags & PLAYER_ACTION_AIRBORNE)
    if (!(flags & PLAYER_ACTION_HIGH_JUMP))
    {
        entity->ext.player.requestedAnim = 0xFF;
        entity->state = PLAYER_STATE_HIGH_JUMP;
        PlaySong(0xBA);
        entity->ext.player.actionFlags = (entity->ext.player.actionFlags | PLAYER_ACTION_AIRBORNE | PLAYER_ACTION_HIGH_JUMP)
            & ~(PLAYER_ACTION_AIR_JUMP_USED | PLAYER_ACTION_CROUCHING | PLAYER_ACTION_ON_GROUND);
        entity->accelY.whole = Q16(0.125);
        if (!(entity->ext.player.actionFlags & PLAYER_ACTION_IN_CURRENT))
            entity->velY.whole = -Q16(9);
        else
            entity->velY.whole = -Q16(2.25);
        Afterimage_Create(entity, 0, 8, 0xD5);
        Afterimage_Create(entity, 0, 4, 0xD4);
    }
    if ((u16)entity->ext.player.dropThroughTimer != 0)
        return;
    flags = entity->ext.player.actionFlags;
    if (flags & PLAYER_ACTION_HIGH_JUMP)
        return;
    if (!(flags & PLAYER_ACTION_SWIMMING))
    {
        if (!(flags & PLAYER_ACTION_AIR_JUMP_USED)
            && (gEwramData->inputData.playerNewInput & gEwramData->playerStatus.jumpButton))
        {
            PlaySong(SE_PLAYER_JUMP);
            if (entity->ext.player.actionFlags & PLAYER_ACTION_AIRBORNE)
                entity->ext.player.actionFlags |= PLAYER_ACTION_AIR_JUMP_USED;
            entity->ext.player.actionFlags = (entity->ext.player.actionFlags | PLAYER_ACTION_AIRBORNE)
                & ~(PLAYER_ACTION_CROUCHING | PLAYER_ACTION_ON_GROUND);
            entity->ext.player.airTime = 0x10;
            entity->accelY.whole = 0;
            if (!(entity->ext.player.actionFlags & PLAYER_ACTION_IN_CURRENT))
                entity->velY.whole = -Q16(5);
            else
                entity->velY.whole = -0x13C00;
        }
    }
    else if (!(flags & PLAYER_ACTION_SWIM_STROKE) && (gEwramData->inputData.playerNewInput & gEwramData->playerStatus.jumpButton))
    {
        entity->accelY.whole = 0;
        entity->ext.player.actionFlags = (flags | PLAYER_ACTION_AIRBORNE | PLAYER_ACTION_SWIM_STROKE)
            & ~(PLAYER_ACTION_LAUNCHED_UP | PLAYER_ACTION_CROUCHING | PLAYER_ACTION_ON_GROUND);
        if (entity->velY.whole > Q16(1))
            entity->velY.whole -= Q16(4.875);
        else
            entity->velY.whole = -Q16(4.875);
        return;
    }
    Julius_TryStartDiveAttack(entity);
}

/* Julius_UpdateVerticalMovement. */

/* Function table of the object in solidObject (pointer at its ext.solidObject.callbacks). */
/* Animation switch without hitbox (flags 1, 1). */

/**
 * @brief Update Julius airborne gravity, floor correction, landing feedback and
 * air animation through the existing flag guards.
 */
void Julius_UpdateVerticalMovement(struct EwramData_EntityData *entity)
{
    s16 corr = 0;
    u16 y = GetEntityRoomYPositionInteger(entity);
    u16 x = GetEntityRoomXPositionInteger(entity);
    u32 flags;

    if (!(entity->ext.player.actionFlags & (PLAYER_ACTION_AIRBORNE | PLAYER_ACTION_ON_GROUND)))
    {
        entity->ext.player.actionFlags |= PLAYER_ACTION_AIRBORNE;
        entity->velY.whole = corr;
        entity->accelY.whole = PLAYER_FALL_ACCEL_MIN;
    }
    if (!(entity->ext.player.actionFlags & PLAYER_ACTION_ANY_AIR))
        return;
    entity->ext.player.actionFlags &= ~(PLAYER_ACTION_CROUCHING | PLAYER_ACTION_ON_GROUND | PLAYER_ACTION_BACKDASHING);
    if (entity->ext.player.actionFlags & PLAYER_ACTION_IN_CURRENT)
    {
        entity->velY.whole += Q16(0.375);
        entity->accelY.whole = corr;
    }
    if (entity->ext.player.airTime <= 0xF)
        entity->ext.player.airTime++;
    if (entity->velY.whole <= 0 || entity->velX.whole != 0)
    {
        /* Left and right corner of the head, in 16.16 as in the original arithmetic. */
        corr = CeilingCorrection(((x << 16) - Q16(PLAYER_PROBE_HALF_WIDTH)) >> 16, ((y << 16) + Q16(PLAYER_HEAD_Y)) >> 16);
        if (corr == 0)
            corr = CeilingCorrection(((x << 16) + Q16(PLAYER_PROBE_HALF_WIDTH)) >> 16, ((y << 16) + Q16(PLAYER_HEAD_Y)) >> 16);
        if (corr != 0)
        {
            entity->posY.part16.integer += corr;
            if (entity->velY.whole <= -0x4F000 && (entity->ext.player.actionFlags & PLAYER_ACTION_HIGH_JUMP))
            {
                PlaySong(SE_PLAYER_HEAD_BUMP);
                entity->state = PLAYER_STATE_NORMAL;
                ScreenShake_Request(1, 0x10, 0, 7);
            }
            if (entity->velY.whole < 0)
            {
                entity->velY.whole = PLAYER_CEILING_BOUNCE_VEL;
                entity->accelY.whole = PLAYER_FALL_ACCEL_MIN;
            }
        }
    }
    if (entity->velY.whole <= 0x1FFF)
        entity->velY.whole += Q16(0.125);
    entity->velY.whole += 0x1800; /* gravity (Soma: 0x1A00) */
    if (entity->velY.whole > 0)
    {
        entity->velY.whole += entity->accelY.whole;
        entity->accelY.whole += 0x400;
        if (entity->accelY.whole > PLAYER_FALL_ACCEL_MAX)
            entity->accelY.whole = PLAYER_FALL_ACCEL_MAX;
    }
    flags = entity->ext.player.actionFlags;
    if (flags & PLAYER_ACTION_HIGH_JUMP)
    {
        if (!(flags & PLAYER_ACTION_SUBMERGED))
        {
            if (entity->velY.whole > Q16(1.125))
                entity->ext.player.actionFlags = flags & ~PLAYER_ACTION_HIGH_JUMP;
        }
        else if (entity->velY.whole > Q16(0.125))
            entity->ext.player.actionFlags = flags & ~PLAYER_ACTION_HIGH_JUMP;
    }
    flags = entity->ext.player.actionFlags;
    if (flags & (PLAYER_ACTION_ANY_ATTACK | PLAYER_ACTION_HURT))
        return;
    if (gEwramData->playerState.actionLockFlags & ACTION_LOCK_WALK)
        return;
    if (flags & PLAYER_ACTION_HIGH_JUMP)
        SetPlayerAnim2(entity, 0x16);
    else if (entity->velY.whole < -Q16(0.5))
        SetPlayerAnim2(entity, 3);
    else if (entity->velY.whole <= 0x7FFF)
        SetPlayerAnim2(entity, 0x10);
    else
        SetPlayerAnim2(entity, 0x11);
}

/**
 * @brief Unless ACTION_LOCK_JUMP_CONTROL is set, cut rising speed when jump is
 * released, add held-jump lift near the apex and slow falling under flag
 * 0x400000, then update Julius vertical movement.
 */
void Julius_UpdateJumpControl(struct EwramData_EntityData *entity)
{
    struct EwramData *ew = gEwramData;

    if (ew->playerState.actionLockFlags & ACTION_LOCK_JUMP_CONTROL)
        return;
    if ((entity->ext.player.actionFlags & PLAYER_ACTION_ANY_AIR)
        && !(entity->ext.player.actionFlags & (PLAYER_ACTION_LAUNCHED_UP | PLAYER_ACTION_HIGH_JUMP)))
    {
        if (entity->velY.whole < -Q16(0.25) && !(ew->inputData.playerHeldInput & ew->playerStatus.jumpButton))
        {
            entity->velY.whole = -Q16(0.25);
            entity->accelY.whole = PLAYER_FALL_ACCEL_MIN;
        }
        if (entity->velY.whole > -Q16(2) && entity->velY.whole < Q16(0.125) && (gEwramData->inputData.playerHeldInput & gEwramData->playerStatus.jumpButton))
        {
            entity->accelY.whole -= 0x800;
            if (entity->accelY.whole < PLAYER_FALL_ACCEL_MIN)
                entity->accelY.whole = PLAYER_FALL_ACCEL_MIN;
        }
        if ((entity->ext.player.actionFlags & PLAYER_ACTION_SUBMERGED) && entity->velY.whole > 0x1800)
            entity->velY.whole -= 0x1800;
    }
    Julius_UpdateVerticalMovement(entity);
}

/**
 * @brief Enter death PLAYER_STATE_DEATH from the Julius main update at nonpositive
 * HP: set scene flags, animation 0xC, stop blue souls and apply
 * the existing recoil velocity, player flags and sound.
 */
void Julius_StartDeath(struct EwramData_EntityData *entity)
{
    gEwramData->gameState.subMode = 2;
    gEwramData->gameState.subModeStep = 0;
    if (!(gEwramData->playerState.actionLockFlags & ACTION_LOCK_ANIMATION) && entity->animScriptIndex != 0xC)
    {
        Anim_StartIndexed(entity, 0xC, 1, 0);
        entity->ext.player.requestedAnim = 0xFF;
        entity->ext.player.actionFlags &= ~PLAYER_ACTION_ANIM_FINISHED;
    }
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
    PlaySong(0x1E9);
}

/**
 * @brief Update damage-reaction PLAYER_STATE_KNOCKBACK: damp horizontal motion by
 * +-0x1000 on the tile check without crossing zero, return to PLAYER_STATE_NORMAL
 * when the airborne flag clears, then update vertical movement.
 */
void Julius_UpdateKnockback(struct EwramData_EntityData *entity)
{
    s32 old, new;
    u16 x;
    s16 y;

    entity->ext.player.actionFlags &= ~(PLAYER_ACTION_ANY_ATTACK | PLAYER_ACTION_BACKDASHING);
    x = GetEntityRoomXPositionInteger(entity);
    y = GetEntityRoomYPositionInteger(entity);
    if (Collision_IsPointSolid((s16)x, y))
        entity->accelX.whole = (entity->velX.whole < 0) ? 0x1000 : -0x1000;
    old = entity->velX.whole;
    new = old + entity->accelX.whole;
    entity->velX.whole = new;
    if ((old >= 0 && new < 0) || (old <= 0 && new > 0))
    {
        entity->velX.whole = 0;
        entity->accelX.whole = 0;
    }
    if (!(entity->ext.player.actionFlags & PLAYER_ACTION_AIRBORNE))
    {
        entity->ext.player.actionFlags &= ~PLAYER_ACTION_HURT;
        entity->state = PLAYER_STATE_NORMAL;
    }
    Julius_UpdateVerticalMovement(entity);
}

/**
 * @brief Update damage-reaction PLAYER_STATE_KNOCKBACK_FROM_IMPULSE, entered with stored external
 * impulse velocities: select animation 0xC, then damp and recover as
 * Julius_UpdateKnockback and update vertical movement.
 */
void Julius_UpdateKnockbackFromImpulse(struct EwramData_EntityData *entity)
{
    s32 old, new;
    u16 x;
    s16 y;

    entity->ext.player.actionFlags &= ~(PLAYER_ACTION_ANY_ATTACK | PLAYER_ACTION_BACKDASHING);
    if (!(gEwramData->playerState.actionLockFlags & ACTION_LOCK_ANIMATION) && entity->animScriptIndex != 0xC)
    {
        Anim_StartIndexed(entity, 0xC, 1, 0);
        entity->ext.player.requestedAnim = 0xFF;
        entity->ext.player.actionFlags &= ~PLAYER_ACTION_ANIM_FINISHED;
    }
    x = GetEntityRoomXPositionInteger(entity);
    y = GetEntityRoomYPositionInteger(entity);
    if (Collision_IsPointSolid((s16)x, y))
        entity->accelX.whole = (entity->velX.whole < 0) ? 0x1000 : -0x1000;
    old = entity->velX.whole;
    new = old + entity->accelX.whole;
    entity->velX.whole = new;
    if ((old >= 0 && new < 0) || (old <= 0 && new > 0))
    {
        entity->velX.whole = 0;
        entity->accelX.whole = 0;
    }
    if (!(entity->ext.player.actionFlags & PLAYER_ACTION_AIRBORNE))
    {
        entity->ext.player.actionFlags &= ~PLAYER_ACTION_HURT;
        entity->state = PLAYER_STATE_NORMAL;
    }
    Julius_UpdateVerticalMovement(entity);
}

/**
 * @brief When AIRBORNE, WEAPON_ATTACK and RED_SOUL are clear and the ability button is
 * held, enter state JULIUS_STATE_ABILITY_DASH with animation 3, facing velocity +-0x28000
 * and opposing deceleration 0x800, two afterimages and sound 0x12B.
 */
void Julius_TryStartAbilityDash(struct EwramData_EntityData *entity)
{
    s32 bits = entity->ext.player.actionFlags & (PLAYER_ACTION_AIRBORNE | PLAYER_ACTION_WEAPON_ATTACK | PLAYER_ACTION_RED_SOUL);

    if (bits == 0 && (gEwramData->inputData.playerHeldInput & gEwramData->playerStatus.abilityButton))
    {
        entity->state = JULIUS_STATE_ABILITY_DASH;
        entity->subState = bits;
        entity->ext.player.requestedAnim = 0xFF;
        if (!(gEwramData->playerState.actionLockFlags & ACTION_LOCK_ANIMATION) && entity->animScriptIndex != 3)
        {
            Anim_StartIndexed(entity, 3, 1, 0);
            entity->ext.player.requestedAnim = 0xFF;
            entity->ext.player.actionFlags &= ~PLAYER_ACTION_ANIM_FINISHED;
        }
        if (!entity->flipX)
            entity->velX.whole = Q16(2.5);
        else
            entity->velX.whole = -Q16(2.5);
        entity->accelX.whole = (entity->velX.whole < 0) ? 0x800 : -0x800;
        entity->timer = 0;
        Afterimage_Create(entity, 0, 0xC, 0xD5);
        Afterimage_Create(entity, 0, 6, 0xD4);
        PlaySong(0x12B);
    }
}

/**
 * @brief Update JULIUS_STATE_ABILITY_DASH: set drawSkip, decelerate X without crossing zero,
 * stop vertical motion, flip facing at timer 8 and return to PLAYER_STATE_NORMAL
 * after 0x40 updates.
 */
void Julius_UpdateAbilityDash(struct EwramData_EntityData *entity)
{
    s32 old, new;

    Player_SetInvulnerable(2);
    entity->drawSkip = 1;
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
    if (entity->timer == 8)
        entity->flipX ^= 1;
    if (++entity->timer > 0x3F)
        entity->state = PLAYER_STATE_NORMAL;
}

/**
 * @brief Julius JULIUS_STATE_GRAND_CROSS_CAST, entered for the sub-weapon entry with castAnimKind set
 * (entry 3, Grand Cross): converging particles and animation 0xA,
 * then animation 0xB for 0x10 updates, then 0xA until return to
 * PLAYER_STATE_NORMAL. Vertical motion is held at zero.
 */
void Julius_UpdateGrandCrossCast(struct EwramData_EntityData *entity)
{
    Player_SetInvulnerable(4);
    gEwramData->playerState.actionLockFlags |= ACTION_LOCK_HORIZONTAL_MOVE;
    entity->velY.whole = 0;
    entity->accelY.whole = 0;
    switch (entity->subState)
    {
    case 0:
        if (!(entity->timer & 1))
        {
            s16 angle = RandomNumberGenerator();
            s32 radius = (RandomNumberGenerator() & 0x3F) + 0x40;
            s32 dx = radius * Cos(angle);
            s32 dy = radius * Sin(angle);
            s32 x = entity->posX.whole + dx;
            s32 y = dy - 0x100000;
            struct EwramData_EntityData *effect = Effect_CreateSharedFrame(x, entity->posY.whole + y, 0x40, 6);

            if (effect != NULL)
            {
                s32 vx, vy;

                effect->timer = 0x20;
                effect->velX.whole = vx = -dx / 64;
                effect->velY.whole = vy = -dy / 64;
                effect->accelX.whole = vx / 32;
                effect->accelY.whole = vy / 32;
            }
        }
        SetPlayerAnim2(entity, 0xA);
        if (entity->timer == 0)
        {
            entity->timer = 0x60;
            entity->subState++;
        }
        else
            entity->timer--;
        break;
    case 1:
        SetPlayerAnim2(entity, 0xB);
        if (entity->timer == 0)
        {
            entity->timer = 0x10;
            entity->subState++;
        }
        else
            entity->timer--;
        break;
    case 2:
        SetPlayerAnim2(entity, 0xA);
        if (entity->timer != 0)
            entity->timer--;
        else
        {
            entity->state = PLAYER_STATE_NORMAL;
            entity->ext.player.actionFlags &= ~(PLAYER_ACTION_RED_SOUL | PLAYER_ACTION_ANIM_FINISHED);
        }
        break;
    }
}

/* Julius main update: damage reactions, collision, whip input and state machine.
 * The helper boundaries and narrow temporaries preserve the original ROM. */

static inline s32 TryBackdash(struct EwramData_EntityData *entity)
{
    if ((NEW & gEwramData->playerStatus.abilityButton) && !(HELD & KEY_UP) && Player_HasAbility(0)
        && !(FLAGS(entity) & (PLAYER_ACTION_AIRBORNE | PLAYER_ACTION_CROUCHING | PLAYER_ACTION_LOW_CEILING
            | PLAYER_ACTION_BACKDASHING)))
    {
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

#define SetJuliusAnim(e, a) SetJuliusAnimF(e, a, 0)

/* Keep the inline boundary: it changes the offset pseudo's lifetime and the
 * subsequent reload allocation in agbcc. */
static inline struct EwramData_EntityData *GetWhip(void)
{
    return gEwramData->playerState.whipChain;
}

/**
 * @brief Character-1 main entity update: process damage reactions,
 * world collision, movement and whip/state input, animation and
 * hit state. Entry 1 of sPlayerUpdateFuncs.
 */
void Julius_Update(struct EwramData_EntityData *entity)
{
    s32 count;
    register s32 x asm("r8"); /* FAKEMATCH: pinned register */
    u16 y;
    /* HI mode creates the -1 temporary and copy seen in both player updates. */
    register s16 none asm("r5"); /* FAKEMATCH: pinned register */
    u8 kind;

    entity->drawSkip = 0;
    Whip_DeactivateChain(gEwramData->playerState.whipChain);
    Hit_SetType(entity, 1);
    entity->hit.flags |= HIT_NO_ATTACK;
    gEwramData->playerState.standingPlatform = NULL;
    FLAGS(entity) &= ~(PLAYER_ACTION_TOUCHING_WALL | PLAYER_ACTION_ANIM_FINISHED);
    if (entity->animFlags & ANIM_FLAG_FINISHED)
    {
        FLAGS(entity) |= PLAYER_ACTION_ANIM_FINISHED;
        FLAGS(entity) &= ~PLAYER_ACTION_BACKDASHING;
    }
    Player_PruneTrackedEntities();
    entity->posX.whole += entity->velX.whole + PLAYER_CONVEYOR_VELOCITY(entity);
    if (entity->velY.whole > Q16(8))
        entity->velY.whole = Q16(8);
    entity->posY.whole += entity->velY.whole;
    count = 2;
    PLAYER_CONVEYOR_VELOCITY(entity) = 0;
    if (entity->ext.player.floorKind == 0xFF)
    {
        x = (u16)GetEntityRoomXPositionInteger(entity);
        y = GetEntityRoomYPositionInteger(entity) - 4;
        if ((FLAGS(entity) & PLAYER_ACTION_CROUCHING) || (gEwramData->playerStatus.soulStateFlags & SOUL_STATE_BAT_FORM))
            count = 1;
        while (count != 0)
        {
            {
                s32 tx = x << 16;
                s32 ty = (s16)y;
                u8 d = Collision_GetTile(tx >> 16, ty);

                if (SlopeKind(d) == 0 && !(d & 0xC0) && (d & 4))
                    kind = (d & 0x30) >> 4;
                else
                    kind = 0xFF;
                entity->ext.player.floorKind = kind;
                if (kind != 0xFF)
                    break;
                y = (u32)((y << 16) - 0x180000) >> 16;
                count--;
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
            Julius_StartDeath(entity);
        }
        else if (gEwramData->playerState.hitReaction == 3)
        {
            struct EwramData *ewram = gEwramData;
            struct EwramData_EntityData *player;

            ewram->playerState.actionLockFlags &= ~(ACTION_LOCK_HORIZONTAL_MOVE | ACTION_LOCK_ANIMATION);
            ewram->playerState.player->velX.whole = ewram->playerState.knockbackVelocityX;
            ewram->playerState.player->velY.whole = ewram->playerState.knockbackVelocityY;
            player = ewram->playerState.player;
            player->accelX.whole = (player->velX.whole < 0) ? 0x1000 : -0x1000;
            Player_SetHurtState(entity, PLAYER_STATE_KNOCKBACK_FROM_IMPULSE);
            FLAGS(entity) &= ~PLAYER_ACTION_ANIM_FINISHED;
            PlaySong(0x1E9);
        }
        else
        {
            if (gEwramData->playerState.hitReaction != 2)
            {
                entity->palette = 0;
                gEwramData->playerState.actionLockFlags &= ~(ACTION_LOCK_HORIZONTAL_MOVE | ACTION_LOCK_ANIMATION);
                if (gEwramData->playerState.hitReaction == 0 && !(FLAGS(entity) & PLAYER_ACTION_AIRBORNE))
                {
                    entity->animScriptIndex |= none;
                    if (!(gEwramData->playerState.actionLockFlags & ACTION_LOCK_ANIMATION) && entity->animScriptIndex != 0xC)
                    {
                        Anim_StartIndexed(entity, 0xC, 1, 0);
                        entity->ext.player.requestedAnim = 0xFF;
                        FLAGS(entity) &= ~PLAYER_ACTION_ANIM_FINISHED;
                    }
                    SetHitTimer(entity, 8, 50);
                    FLAGS(entity) |= PLAYER_ACTION_HURT;
                    entity->state = PLAYER_STATE_GROUND_HURT;
                    PlaySong(0x1EA);
                }
                else
                {
                    s32 accel;

                    if ((s32)gEwramData->playerState.hitSourceX > entity->posX.whole)
                    {
                        SetJuliusAnim(entity, 0xC);
                        entity->velX.whole = -Q16(1.5);
                        accel = 0x200;
                    }
                    else
                    {
                        SetJuliusAnim(entity, 0xC);
                        entity->velX.whole = Q16(1.5);
                        accel = -0x200;
                    }
                    entity->accelX.whole = accel;
                    entity->velY.whole = -Q16(2.5);
                    entity->accelY.whole = -0x1000;
                    FLAGS(entity) |= PLAYER_ACTION_AIRBORNE | PLAYER_ACTION_HURT;
                    entity->state = PLAYER_STATE_KNOCKBACK;
                    PlaySong(0x1EA);
                }
                FLAGS(entity) &= ~PLAYER_ACTION_ANIM_FINISHED;
            }
        }
    }
    Julius_ResolveWorldCollision(entity);
    gEwramData->playerState.cachedPlayerX = entity->posX.whole;
    gEwramData->playerState.cachedPlayerY = entity->posY.whole;
    switch (entity->state)
    {
        case PLAYER_STATE_NORMAL:
        {
            s32 speed = entity->velX.whole;
            u32 mask = 0;

            if (speed < 0)
                speed = -speed;
            if (!(FLAGS(entity) & (PLAYER_ACTION_AIRBORNE | PLAYER_ACTION_BACKDASHING))
                && ((FLAGS(entity) & PLAYER_ACTION_TOUCHING_WATER) != mask) && !(FLAGS(entity) & PLAYER_ACTION_SUBMERGED))
            {
                if (speed > 0x18000)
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
            if (!(FLAGS(entity) & (PLAYER_ACTION_CROUCHING | PLAYER_ACTION_LOW_CEILING | PLAYER_ACTION_BACKDASHING)))
            {
                u32 left = HELD & KEY_LEFT;

                if (left)
                {
                    entity->flipX = 1;
                    entity->velX.whole = -Q16(2);
                    entity->accelX.whole = 0;
                }
                else if (HELD & KEY_RIGHT)
                {
                    entity->flipX = 0;
                    entity->velX.whole = Q16(2);
                    entity->accelX.whole = left;
                }
                else
                    entity->accelX.whole = (entity->velX.whole < 0) ? Q16(0.25) : -Q16(0.25);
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
            ApplyAccelX(entity);
            if (FLAGS(entity) & PLAYER_ACTION_ON_GROUND)
            {
                entity->timer++;
                if ((FLAGS(entity) & PLAYER_ACTION_ON_DROP_THROUGH_FLOOR) && (HELD & KEY_DOWN)
                    && (NEW & gEwramData->playerStatus.jumpButton))
                {
                    entity->ext.player.dropThroughTimer = 0x10;
                    if (FLAGS(entity) & PLAYER_ACTION_TOUCHING_WATER)
                        entity->ext.player.dropThroughTimer = 0x20;
                    FLAGS(entity) = (FLAGS(entity) | PLAYER_ACTION_AIRBORNE) & ~PLAYER_ACTION_ON_DROP_THROUGH_FLOOR;
                    entity->velX.whole = 0;
                    entity->velY.whole = 0;
                    entity->accelY.whole = -0x1000;
                }
                if (!(FLAGS(entity) & (PLAYER_ACTION_ANY_AIR | PLAYER_ACTION_BACKDASHING)))
                {
                    if ((HELD & KEY_DOWN) || (FLAGS(entity) & PLAYER_ACTION_LOW_CEILING)
                        || (gEwramData->playerStatus.inputOverrides & INPUT_OVERRIDE_DOWN))
                    {
                        if (!(FLAGS(entity) & PLAYER_ACTION_CROUCHING))
                        {
                            FLAGS(entity) = (FLAGS(entity) | PLAYER_ACTION_CROUCHING) & ~PLAYER_ACTION_BACKDASHING;
                            entity->ext.player.requestedAnim = 0xE;
                        }
                        if (REQ(entity) == 0xFF)
                            SetJuliusAnimF(entity, 4, 1);
                    }
                    else if (HELD & (KEY_RIGHT | KEY_LEFT))
                        SetJuliusAnimF(entity, 1, 1);
                    else
                    {
                        if (!(FLAGS(entity) & PLAYER_ACTION_BACKDASHING) && entity->animScriptIndex != 0 && speed > 0xFFFF)
                            entity->ext.player.requestedAnim = 2;
                        if (REQ(entity) == 0xFF)
                        {
                            FLAGS(entity) &= ~PLAYER_ACTION_BACKDASHING;
                            SetJuliusAnimF(entity, 0, 1);
                        }
                    }
                    if ((FLAGS(entity) & (PLAYER_ACTION_CROUCHING | PLAYER_ACTION_LOW_CEILING)) == PLAYER_ACTION_CROUCHING
                        && !(gEwramData->playerStatus.inputOverrides & INPUT_OVERRIDE_DOWN)
                        && !(HELD & KEY_DOWN))
                    {
                        FLAGS(entity) &= ~PLAYER_ACTION_CROUCHING;
                        entity->ext.player.requestedAnim = 0xF;
                    }
                }
            }
            Julius_HandleSubweaponInput(entity);
            Julius_HandleWhipAttackInput(entity);
            if (!(FLAGS(entity) & (PLAYER_ACTION_AIRBORNE | PLAYER_ACTION_WEAPON_ATTACK | PLAYER_ACTION_RED_SOUL
                | PLAYER_ACTION_ON_DROP_THROUGH_FLOOR)) && (HELD & KEY_DOWN) && (NEW & gEwramData->playerStatus.jumpButton))
            {
                entity->state = PLAYER_STATE_SLIDE;
                entity->subState = 0;
                entity->ext.player.requestedAnim = 0xFF;
                SetJuliusAnim(entity, 8);
                if (!entity->flipX)
                    entity->velX.whole = Q16(3.5);
                else
                    entity->velX.whole = -Q16(3.5);
                entity->accelX.whole = (entity->velX.whole < 0) ? 0x1800 : -0x1800;
                entity->timer = 0;
                FLAGS(entity) = (FLAGS(entity) | PLAYER_ACTION_WEAPON_ATTACK | PLAYER_ACTION_CROUCHING | PLAYER_ACTION_CEILING_ABOVE)
                    & ~PLAYER_ACTION_BACKDASHING;
                PlaySong(0xBD);
            }
            Julius_HandleJumpInput(entity);
            Julius_TryStartAbilityDash(entity);
            Julius_UpdateJumpControl(entity);
            break;
        }
        case PLAYER_STATE_WEAPON_ATTACK:
            if (FLAGS(entity) & PLAYER_ACTION_AIRBORNE)
            {
                if (entity->subState <= JULIUS_WHIP_HOLD_END)
                    AirControl(entity, 2, 0x20000);
                else
                    AirControl(entity, 2, 0x10000);
            }
            else
                entity->accelX.whole = (entity->velX.whole < 0) ? Q16(0.25) : -Q16(0.25);
            ApplyAccelX(entity);
            switch (entity->subState)
            {
                case JULIUS_WHIP_STRIKE:
                {
                    u32 attackFlags = FLAGS(entity);

                    if (attackFlags & PLAYER_ACTION_ANIM_FINISHED)
                    {
                        if (HELD & gEwramData->playerStatus.attackButton)
                        {
                            if (entity->flipX)
                                Whip_LayChainStraight(gEwramData->playerState.whipChain, 1);
                            else
                                Whip_LayChainStraight(gEwramData->playerState.whipChain, 0);
                            entity->subState = JULIUS_WHIP_START_HOLD;
                        }
                        else
                        {
                            attackFlags &= PLAYER_ACTION_CROUCHING;
                            if (!attackFlags)
                                SetJuliusAnim(entity, 0x19);
                            else
                                SetJuliusAnim(entity, 0x1B);
                            FLAGS(entity) &= ~PLAYER_ACTION_WEAPON_ATTACK;
                            entity->subState = JULIUS_WHIP_HOLD_END;
                        }
                    }
                    break;
                }
                case JULIUS_WHIP_HOLD_END:
                    Julius_HandleWhipAttackInput(entity);
                    if (FLAGS(entity) & PLAYER_ACTION_ANIM_FINISHED)
                    {
                        FLAGS(entity) &= ~(PLAYER_ACTION_ANY_WEAPON | PLAYER_ACTION_ANIM_FINISHED);
                        entity->state = PLAYER_STATE_NORMAL;
                    }
                    break;
                case JULIUS_WHIP_START_HOLD:
                    if (!(FLAGS(entity) & PLAYER_ACTION_CROUCHING))
                        SetJuliusAnim(entity, 0x1C);
                    else
                        SetJuliusAnim(entity, 0x1D);
                    entity->timer = 8;
                    Whip_ActivateChain(gEwramData->playerState.whipChain);
                    entity->subState = JULIUS_WHIP_HOLD;
                    PlaySong(0x123);
                    break;
                case JULIUS_WHIP_HOLD:
                    Whip_ActivateChain(gEwramData->playerState.whipChain);
                    if (!(HELD & gEwramData->playerStatus.attackButton))
                    {
                        FLAGS(entity) &= ~(PLAYER_ACTION_ANY_WEAPON | PLAYER_ACTION_ANIM_FINISHED);
                        entity->state = PLAYER_STATE_NORMAL;
                    }
                    if (entity->timer != 0)
                        entity->timer--;
                    else
                    {
                        struct EwramData_EntityData *whip = GetWhip();

                        if (NEW & (KEY_RIGHT | KEY_LEFT | KEY_UP | KEY_DOWN))
                        {
                            PlaySong(0x123);
                            if (NEW & KEY_LEFT)
                                Whip_SwingChainLeft(whip);
                            if (NEW & KEY_RIGHT)
                                Whip_SwingChainRight(whip);
                            if (NEW & KEY_UP)
                                Whip_SwingChainUp(whip);
                            if (NEW & KEY_DOWN)
                                Whip_SwingChainDown(whip);
                        }
                    }
                    break;
            }
            {
                struct EwramData_EntityData *whip = gEwramData->playerState.whipChain;

                if (!(FLAGS(entity) & PLAYER_ACTION_CROUCHING))
                    whip->posY.whole = entity->posY.whole - 0x130000;
                else
                    whip->posY.whole = entity->posY.whole - 0xB0000;
                if (entity->flipX)
                    whip->posX.whole = entity->posX.whole - 0x170000;
                else
                    whip->posX.whole = entity->posX.whole + 0x180000;
            }
            Julius_UpdateJumpControl(entity);
            break;
        case PLAYER_STATE_SKILL_CAST:
        {
            AirControl(entity, FLAGS(entity), 0x20000);
            ApplyAccelX(entity);
            if (FLAGS(entity) & PLAYER_ACTION_ANIM_FINISHED)
            {
                FLAGS(entity) &= ~(PLAYER_ACTION_RED_SOUL | PLAYER_ACTION_ANIM_FINISHED);
                entity->state = PLAYER_STATE_NORMAL;
            }
            Julius_UpdateJumpControl(entity);
            break;
        }
        case PLAYER_STATE_SLIDE:
        {
            s32 abs;
            u32 flags;

            Hit_SetType(entity, 4);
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
            Julius_UpdateVerticalMovement(entity);
            break;
        }
        case JULIUS_STATE_GRAND_CROSS_CAST:
            Julius_UpdateGrandCrossCast(entity);
            break;
        case JULIUS_STATE_ABILITY_DASH:
            Julius_UpdateAbilityDash(entity);
            Julius_HandleWhipAttackInput(entity);
            break;
        case PLAYER_STATE_HEAVY_LANDING:
        {
            u32 flags;

            Decel(entity, 0x3000);
            if (entity->timer <= 7)
            {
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
                    Julius_HandleWhipAttackInput(entity);
                    Julius_HandleJumpInput(entity);
                    Julius_UpdateJumpControl(entity);
                    if (FLAGS(entity) & PLAYER_ACTION_AIRBORNE)
                    {
                        entity->state = PLAYER_STATE_NORMAL;
                        FLAGS(entity) &= ~(PLAYER_ACTION_HURT | PLAYER_ACTION_HEAVY_LANDING);
                    }
                    if (entity->state == PLAYER_STATE_WEAPON_ATTACK)
                        FLAGS(entity) &= ~(PLAYER_ACTION_HURT | PLAYER_ACTION_HEAVY_LANDING);
                }
            }
            break;
        }
        case PLAYER_STATE_HIGH_JUMP:
            if (entity->velY.whole > 0)
                entity->state = PLAYER_STATE_NORMAL;
            Hit_SetType(entity, 4);
            entity->hit.flags &= ~HIT_NO_ATTACK;
            Julius_UpdateJumpControl(entity);
            break;
        case PLAYER_STATE_DIVE_ATTACK:
            Julius_UpdateDiveAttack(entity);
            Julius_UpdateVerticalMovement(entity);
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
            Julius_UpdateVerticalMovement(entity);
            break;
        }
        case PLAYER_STATE_KNOCKBACK:
            Julius_UpdateKnockback(entity);
            break;
        case PLAYER_STATE_KNOCKBACK_FROM_IMPULSE:
            Julius_UpdateKnockbackFromImpulse(entity);
            break;
        case PLAYER_STATE_DEATH:
        {
            Player_SetInvulnerable(4);
            Player_UpdateDeath(entity);
            break;
        }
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
    if (PLAYER_BLINK_TIMER(entity) != 0)
    {
        entity->drawSkip = 1;
        if (--PLAYER_BLINK_TIMER(entity) == 0)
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
            Anim_StartIndexed(entity, (u16)(REQ(entity)), 1, 0);
            FLAGS(entity) &= ~PLAYER_ACTION_ANIM_FINISHED;
        }
        else if (FLAGS(entity) & PLAYER_ACTION_ANIM_FINISHED)
            entity->ext.player.requestedAnim = 0xFF;
    }
    Anim_Update(entity);
    Entity_UpdateBoxes(entity);
    entity->flipX ^= 1;
    HitBox_UpdatePlayerRects();
    entity->flipX ^= 1;
    Player_ApplyPreparedStats();
    Player_RecalculateAttackDefense();
    gEwramData->playerState.collisionQueueCount = 0;
    if (gEwramData->playerState.actionLockFlags & ACTION_LOCK_HORIZONTAL_MOVE)
    {
        entity->velX.whole = 0;
        entity->accelX.whole = 0;
    }
    gEwramData->playerState.pendingHitDamage = 0;
    FLAGS(entity) &= ~(PLAYER_ACTION_ATTACK_CONNECTED | PLAYER_ACTION_IN_CURRENT);
    gEwramData->playerState.actionLockFlags &= ~ACTION_LOCK_FRAME_MASK;
    gEwramData->playerStatus.inputOverrides = 0;
    Camera_ScrollWithPriority(0, ((s16)entity->posX.part16.integer - gEwramData->playerState.cameraAnchorX) << 16,
        ((s16)entity->posY.part16.integer - gEwramData->playerState.cameraAnchorY) << 16);
    entity->ext.player.frameCounter++;
    if (NEW & gEwramData->playerStatus.guardianButton)
    {
        gEwramData->playerStatus.equippedRedSoul++;
        if (gEwramData->playerStatus.equippedRedSoul > 3)
            gEwramData->playerStatus.equippedRedSoul = 0;
    }
}
