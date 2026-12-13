/*
 * Item lookup by global id, MP restore, the mana / gold / item pickups and collecting them.
 */
#include "structs/ewram.h"
#include "core.h"
#include "constants/item_categories.h"
#include "graphics.h"
#include "gameplay.h"
#include "hitbox.h"
#include "bg_and_collision.h"
#include "entity_hit.h"
#include "map_flags.h"
#include "bg_effects.h"
#include "sound.h"
#include "soul_inventory.h"
#include "effects.h"
#include "equipment_menu.h"
#include "math_anim.h"
#include "obj_gfx.h"
#include "pickup.h"
#include "soul_menu.h"
#include "data/data_118B48.h"
#include "data/data_4F1444.h"
#include "entity_inline.h"
#include "constants/hit_flags.h"
#include "constants/songs.h"

extern u8 sConsumableInfo[], sWeaponInfo[], sArmorInfo[];

void Pickup_UpdateDriftingMana(struct EwramData_EntityData *);
void Pickup_Update(struct EwramData_EntityData *);

/* States of DriftingMana (entity->state). */
enum {
    DRIFTING_MANA_STATE_RISE = 0,
    DRIFTING_MANA_STATE_DRIFT = 1,
    DRIFTING_MANA_STATE_REST = 2,
    DRIFTING_MANA_STATE_BLINK = 3,
};

/* States of Pickup (entity->state). */
enum {
    PICKUP_STATE_FALL = 0,
    PICKUP_STATE_REST = 1,
    PICKUP_STATE_BLINK = 2,
    PICKUP_STATE_GLOW_START = 99,
    PICKUP_STATE_GLOW_WAIT = 100,
    PICKUP_STATE_GLOW_FLASH = 101,
};

static inline s32 Item_GetTypeByGlobalId(s32 globalId)
{
    s32 type = 0;

    if (globalId == 0)
        return 0;
    globalId--;
    if (globalId <= 0x1F)
        type = ITEM_CATEGORY_CONSUMABLE;
    else if (globalId <= 0x5A)
        type = ITEM_CATEGORY_WEAPON;
    else if (globalId <= 0x87)
        type = ITEM_CATEGORY_ARMOR;
    return type;
}

static inline s32 Item_GetIndexByGlobalId(s32 globalId)
{
    s32 index = 0;

    if (globalId == 0)
        return 0;
    globalId--;
    if (globalId <= 0x1F)
        index = globalId;
    else if (globalId <= 0x5A)
        index = globalId - 0x20;
    else if (globalId <= 0x87)
        index = globalId - 0x5B;
    return index;
}

static inline u8 *ItemInventory_GetCountPtr2(s32 type, s32 index)
{
    struct PlayerStatus *playerStatus = &gEwramData->playerStatus;

    switch (type)
    {
        case 2:
            return &playerStatus->itemInventory[index];
        case 3:
            return &playerStatus->weaponInventory[index];
        case 4:
            return &playerStatus->armorInventory[index];
    }
    return playerStatus->itemInventory;
}

/**
 * @brief Resolve the one-based item identifier and increment its inventory
 * count below nine; preserve the invalid-type fallback.
 */
void ItemInventory_AddOneByGlobalId(s32 item)
{
    s32 type = Item_GetTypeByGlobalId(item);
    s32 index = Item_GetIndexByGlobalId(item);
    u8 *count = ItemInventory_GetCountPtr2(type, index);
    if (*count < 9) (*count)++;
}

/**
 * @brief Apply the original signed fixed-point percentage of maximum MP,
 * substitute one for a zero amount and cap only at maximum MP.
 */
void Player_RestoreMPPercent(s32 percent)
{
    s32 v = (gEwramData->playerStatus.maxMP << 16) / 100 * percent;
    s32 amount = (v < 0) ? -(-v >> 16) : v >> 16;

    if (amount == 0)
        amount = 1;
    gEwramData->playerStatus.currentMP += amount;
    if (gEwramData->playerStatus.currentMP > gEwramData->playerStatus.maxMP)
        gEwramData->playerStatus.currentMP = gEwramData->playerStatus.maxMP;
}

/**
 * @brief Create a small or large MP pickup with the existing hit callback,
 * frame, percentage and optional upward velocity; return NULL on allocation
 * failure.
 */
struct EwramData_EntityData *Pickup_CreateMana(s32 x, s32 y, s32 large, s32 jump)
{
    struct EwramData_EntityData *entity = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, Pickup_UpdateDriftingMana);
    s32 graphics;

    if (entity != NULL)
    {
        entity->spriteLayer = 0x13;
        graphics = ObjGfx_Find(sCommonObjectGfx);
        Sprite_Attach(entity, sCommonObjectSpriteSheet, graphics, 7);
        entity->drawFunc = Sprite_DrawEntity;
        Hit_Enable(entity, 0xB, Pickup_Collect, 0);
        entity->hit.flags |= HIT_NO_DAMAGE;
        HitBox_SetAttackRaw(entity, HITBOX(-4, -4, 8, 8));
        entity->posX.part16.integer = x;
        entity->posY.part16.integer = y;
        entity->scrollWithBg = 1;
        entity->enemyId = 0;
        if (large)
        {
            entity->animFrame = 0x27;
            entity->spawnParam1 = 0xF;
            entity->updateFunc = Pickup_Update;
        }
        else
        {
            entity->animFrame = 0x28;
            entity->spawnParam1 = 3;
        }
        if (jump)
            entity->velY.whole = -Q16(2);
    }
    return entity;
}

/**
 * @brief Falling/settling pickup update (set by Pickup_CreateMana): rise until
 * velY >= 0, then sway down (sine of timer) until the ground
 * (Collision_GetPushUp) is hit, wait 200 frames, blink 64 frames and disappear.
 */
void Pickup_UpdateDriftingMana(struct EwramData_EntityData *entity)
{
    struct HitResult res;
    s16 dy;

    Hit_CheckWithPlayer(&res, entity);
    switch (entity->state)
    {
    case DRIFTING_MANA_STATE_RISE:
        if (entity->velY.whole >= 0)
            entity->state = DRIFTING_MANA_STATE_DRIFT;
        else
        {
            entity->velY.whole += Q16(0.125);
            entity->posY.whole += entity->velY.whole;
        }
        break;
    case DRIFTING_MANA_STATE_DRIFT:
    {
        entity->velY.whole = Q16(0.25);
        entity->velX.whole = Cos((entity->timer << 9)) >> 1;
        entity->posX.whole += entity->velX.whole;
        entity->posY.whole += entity->velY.whole;
        entity->timer++;
        dy = Collision_GetPushUp(ToRoomX((s16)entity->posX.part16.integer), ToRoomY((s16)entity->posY.part16.integer) + 4);
        if (dy != 0)
        {
            entity->posY.whole -= dy;
            entity->timer = 200;
            entity->state++;
        }
        break;
    }
    case DRIFTING_MANA_STATE_REST:
        if (--entity->timer == 0)
        {
            entity->timer = 64;
            entity->state++;
        }
        break;
    case DRIFTING_MANA_STATE_BLINK:
        entity->timer--;
        entity->drawSkip = 1;
        if (entity->timer == 0)
            entity->deleteRequested = 1;
        break;
    }
}

/**
 * @brief Update of item/pickup objects (Pickup_CreateMana large,
 * Pickup_CreateGold): fall with gravity until the ground (Collision_GetPushUp,
 * probe +8 px for enemyId <= 1), or bob on a sine for enemyId > 4; then wait
 * 300 frames, blink 64 and disappear; states 0x63-0x65 flash the palette.
 */
void Pickup_Update(struct EwramData_EntityData *entity)
{
    struct HitResult res;
    s32 dy;

    Hit_CheckWithPlayer(&res, entity);
    if (entity->enemyId <= 4)
    {
        s32 x, y, h;
        entity->posY.whole += entity->velY.whole;
        x = ToRoomX((s16)entity->posX.part16.integer);
        y = ToRoomY((s16)entity->posY.part16.integer);
        h = entity->accelY.part16.integer;
        dy = (s16)Collision_GetPushUp(x, entity->enemyId <= 1 ? y + 8 + h : y + h);
        entity->velY.whole += Q16(0.125);
        if ((u32)entity->velY.whole > Q16(4))
            entity->velY.whole = Q16(4);
        if (entity->ext.pickup.delay != 0)
            entity->ext.pickup.delay--;
        if (dy != 0)
        {
            entity->posY.part16.integer += dy;
            entity->velY.whole = 0;
            if (entity->state == PICKUP_STATE_FALL)
            {
                entity->ext.pickup.lifetime = 300;
                entity->state++;
            }
        }
    }
    else
    {
        s32 v = Sin((u8)entity->ext.pickup.bob.low << 9) / 4;
        entity->velY.whole = v;
        entity->ext.pickup.bob.frame++;
        entity->posY.whole += v;
    }
    switch (entity->state)
    {
    case PICKUP_STATE_REST:
        if (--entity->ext.pickup.lifetime == 0)
        {
            entity->timer = 64;
            entity->state++;
        }
        break;
    case PICKUP_STATE_BLINK:
        entity->timer--;
        entity->drawSkip = 1;
        if (entity->timer == 0)
            entity->deleteRequested = 1;
        break;
    case PICKUP_STATE_GLOW_START:
        entity->basePalette = entity->palette;
        entity->state = PICKUP_STATE_GLOW_WAIT;
        entity->timer = 0x80;
        break;
    case PICKUP_STATE_GLOW_WAIT:
        if (entity->timer != 0)
            entity->timer--;
        else
        {
            entity->palette = 4;
            entity->state = PICKUP_STATE_GLOW_FLASH;
            entity->timer = 4;
        }
        break;
    case PICKUP_STATE_GLOW_FLASH:
        if (entity->timer != 0)
            entity->timer--;
        else
        {
            entity->palette = entity->basePalette;
            entity->state = PICKUP_STATE_GLOW_WAIT;
            entity->timer = 0x80;
        }
        break;
    }
    if (entity->stage != 0)
        Anim_Update(entity);
}

/**
 * @brief Create a table-selected gold pickup with its frame or animation,
 * palette and collection callback; return NULL on entity allocation failure.
 */
struct EwramData_EntityData *Pickup_CreateGold(s32 x, s32 y, s32 index)
{
    struct EwramData_EntityData *entity = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, Pickup_Update);
    if (entity != NULL)
    {
        const struct GoldDrop *info = &sGoldDrops[index];
        s32 graphics;
        entity->spriteLayer = 9;
        graphics = ObjGfx_Find(sCommonObjectGfx);
        Sprite_Attach(entity, sCommonObjectSpriteSheet, graphics, info->palette);
        entity->drawFunc = Sprite_DrawEntity;
        if (info->animated)
        {
            entity->accelY.part16.integer = -8;
            entity->stage = 1;
            Anim_StartIndexed(entity, info->frame, 0, 1);
            Anim_Update(entity);
        }
        else
            entity->animFrame = info->frame;
        Hit_Enable(entity, 0xB, Pickup_Collect, 0);
        entity->hit.flags |= HIT_NO_DAMAGE;
        HitBox_SetAttackRaw(entity, HITBOX(-8, -8, 16, 16));
        entity->posX.part16.integer = x;
        entity->posY.part16.integer = y;
        entity->scrollWithBg = 1;
        entity->enemyId = 1;
        entity->spawnParam1 = index;
    }
    return entity;
}

struct ItemRecord { u16 name; u8 icon; s8 palette; };

static inline void *LocalInfo(s32 type, s32 id)
{
    void *record = NULL;
    switch(type)
    {
    case 2: record = sConsumableInfo + id * 16; break;
    case 3: record = sWeaponInfo + id * 28; break;
    case 4: record = sArmorInfo + id * 20; break;
    }
    return record;
}

static inline void *GlobalInfo(s32 id)
{
    void *record = NULL;
    if (id == 0) return NULL;
    else
    {
        id--;
        if (id <= 31) record = sConsumableInfo + id * 16;
        else if (id <= 90) record = sWeaponInfoByGlobalId + id * 28;
        else if (id <= 135) record = sArmorInfoByGlobalId + id * 20;
    }
    return record;
}

static inline s32 GlobalType(s32 id)
{
    s32 result = 0;
    if (id == 0) return 0;
    else
    {
        id--;
        if (id <= 31) result = 2;
        else if (id <= 90) result = 3;
        else if (id <= 135) result = 4;
    }
    return result;
}

static inline s32 LocalId(s32 id)
{
    s32 result = 0;
    if (id == 0) return 0;
    else
    {
        s32 index = id - 1;
        if (index <= 31) result = index;
        else if (index <= 90) result = id - 0x21;
        else if (index <= 135) result = id - 0x5C;
    }
    return result;
}

/**
 * @brief Create gold or an item pickup, resolving type 0xFF through the global
 * item identifier and optionally selecting PICKUP_STATE_GLOW_START.
 */
struct EwramData_EntityData *Pickup_CreateItem(s32 x, s32 y, s32 type, s32 id, s32 hidden)
{
    struct EwramData_EntityData *entity;
    struct ItemRecord *info;
    if (type == 1)
    {
        entity = Pickup_CreateGold(x, y, id);
        if (entity && hidden)
            entity->state = PICKUP_STATE_GLOW_START;
        return entity;
    }
    entity = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, Pickup_Update);
    if (entity)
    {
        if (type != 0xFF)
            info = LocalInfo(type, id);
        else
        {
            info = GlobalInfo(id);
            type = GlobalType(id);
            id = LocalId(id);
        }
        entity->spriteLayer = 0x13;
        ItemIcon_AttachSprite(entity, ItemIconCache_Load(info->icon), info->palette);
        entity->drawFunc = Sprite_DrawEntity;
        Hit_Enable(entity, 0xB, Pickup_Collect, 0);
        entity->hit.flags |= HIT_NO_DAMAGE;
        HitBox_SetAttackRaw(entity, HITBOX(-8, -8, 16, 16));
        entity->posX.part16.integer = x;
        entity->posY.part16.integer = y;
        entity->scrollWithBg = 1;
        entity->enemyId = type;
        entity->spawnParam1 = id;
        if (hidden)
            entity->state = PICKUP_STATE_GLOW_START;
    }
    return entity;
}

/**
 * @brief Apply the pickup type reward, inventory limits, messages, effects and
 * persistence flags; retain the full-inventory path that cancels deletion.
 */
void Pickup_Collect(struct EwramData_EntityData *e)
{
    struct PlayerStatus *inv = &gEwramData->playerStatus;
    s32 isNew = 0;
    u8 *slot;

    e->deleteRequested = 1;
    switch (e->enemyId)
    {
    case 0:
        Player_RestoreMPPercent(e->spawnParam1);
        PlaySong(0xB4);
        break;
    case 1:
    {
        u32 *gold;
        u16 amount = sGoldDrops[e->spawnParam1].amount;
        gold = &gEwramData->playerStatus.currentGold;
        *gold += amount;
        if (*gold > 999999)
            *gold = 999999;
        Hud_RequestPickupMessage(sGoldDrops[e->spawnParam1].message);
        PlaySong(0xB6);
        break;
    }
    case 2:
    {
        u16 *info;
        s32 id;
        u8 *items;
        s32 c;

        info = LocalInfo(e->enemyId, e->spawnParam1);
        id = e->spawnParam1;
        c = inv->itemInventory[id];
        items = inv->itemInventory;
        if (c > 8 && !(e->subState & 2))
        {
            if (e->ext.pickup.delay == 0)
                PlaySong(0x13B);
            e->ext.pickup.delay = 0x20;
            e->deleteRequested = 0;
            return;
        }
        if (items[id] < 9)
            items[id] += 1;
        Hud_RequestPickupMessage(sItemNameTextIds[*info]);
        PlaySong(0xB5);
        break;
    }
    case 3:
    {
        u16 *info;
        s32 id;
        u8 *items;
        s32 c;

        info = LocalInfo(e->enemyId, e->spawnParam1);
        id = e->spawnParam1;
        c = inv->weaponInventory[id];
        items = inv->weaponInventory;
        if (c > 8 && !(e->subState & 2))
        {
            if (e->ext.pickup.delay == 0)
                PlaySong(0x13B);
            e->ext.pickup.delay = 0x20;
            e->deleteRequested = 0;
            return;
        }
        if (items[id] < 9)
            items[id] += 1;
        Hud_RequestPickupMessage(sItemNameTextIds[*info]);
        EquipmentList_Insert(3, id);
        PlaySong(0xB7);
        break;
    }
    case 4:
    {
        u16 *info;
        s32 id;
        u8 *items;
        s32 c;

        info = LocalInfo(e->enemyId, e->spawnParam1);
        id = e->spawnParam1;
        c = inv->armorInventory[id];
        items = inv->armorInventory;
        if (c > 8 && !(e->subState & 2))
        {
            if (e->ext.pickup.delay == 0)
                PlaySong(0x13B);
            e->ext.pickup.delay = 0x20;
            e->deleteRequested = 0;
            return;
        }
        if (items[id] < 9)
            items[id] += 1;
        Hud_RequestPickupMessage(sItemNameTextIds[*info]);
        EquipmentList_Insert(4, id);
        PlaySong(0xB7);
        break;
    }
    case 5:
    case 6:
    case 7:
    case 8:
    {
        s32 soul = e->spawnParam1;
        s32 kind = e->enemyId - 5;
        if (SoulInventory_GetSoulTotal(kind, soul) == 0)
        {
            SoulAcquisition_CreateEffect(kind);
            isNew = 1;
            if (e->enemyId == 8)
                Player_SetAbility(soul, 1);
        }
        else
            Effect_SpawnAttachedAnimation(gEwramData->playerState.player, 12, 6, 0, 0xFFF00000);
        SoulInventory_AddAmountToSoulTotal(kind, soul, 1);
        SoulInventory_AddCollectedTotal(1);
        Hud_ShowSoulAcquiredMessage(soul, kind, isNew);
        SoulList_Insert(kind, soul);
        PlaySong(SE_SOUL_ACQUIRED);
        break;
    }
    }

    if (e->spawnParam0)
    {
        if (!(e->subState & 2))
            gEwramData->gameState.collectedPickupFlags[e->spawnParam0 >> 5] |= 1u << (e->spawnParam0 & 0x1F);
        else
        {
            gEwramData->gameState.bossEventFlags |= 1 << e->spawnParam0;
            gEwramData->gameState.stateFlags &= ~STATE_BOSS_FIGHT;
        }
    }
    if (e->subState & 1)
        gEwramData->gameState.stateFlags |= STATE_BOSS_RUSH_CLEARED;
}
