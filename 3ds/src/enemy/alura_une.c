/*
 * Alura Une: body, thorns and root waves.
 */
#include "core.h"
#include "graphics.h"
#include "structs/ewram.h"
#include "entity_util.h"
#include "structs/entity_render_flags.h"
#include "player_core.h"
#include "sound.h"
#include "gameplay.h"
#include "enemy_common.h"
#include "entity_common.h"
#include "hitbox.h"
#include "map_flags.h"
#include "math_anim.h"
#include "music.h"
#include "obj_gfx.h"
#include "obj_palette.h"
#include "data/data_118B48.h"
#include "damage_numbers.h"
#include "entity_hit.h"
#include "constants/hit_flags.h"
#include "constants/songs.h"

u8 AluraUne_LoadGraphics(struct EwramData_EntityData *);
void AluraUne_DamagePlayerOnContact(struct EwramData_EntityData *);
void AluraUne_OnHit(struct EwramData_EntityData *entity, struct EwramData_EntityData *attacker, u16 *hit);
void AluraUne_SpawnThorn(struct EwramData_EntityData *, s32, s32, s32);
void AluraUne_SpawnRootWave(struct EwramData_EntityData *parent, s32 index, s32 facing);
void AluraUneThorn_Update(struct EwramData_EntityData *);
void AluraUneAttack_DamagePlayerOnContact(struct EwramData_EntityData *);
void AluraUneRootWave_Update(struct EwramData_EntityData *);

/* States of AluraUne (entity->state), named after the update function the dispatcher calls. */
enum {
    ALURA_UNE_STATE_IDLE = 0,
    ALURA_UNE_STATE_ATTACK = 1,
    ALURA_UNE_STATE_FRAGMENT_DEATH = 2,
    ALURA_UNE_STATE_PREVIEW = 3,
};

/* entity->subState of AluraUne_UpdateIdle */
enum {
    ALURA_UNE_IDLE_SLEEP = 0,
    ALURA_UNE_IDLE_OPEN = 1,
    ALURA_UNE_IDLE_OPENED = 2,
    ALURA_UNE_IDLE_WAIT = 3,
    ALURA_UNE_IDLE_CLOSE_START = 4,
    ALURA_UNE_IDLE_CLOSE = 5,
    ALURA_UNE_IDLE_CLOSED_WAIT = 6,
    ALURA_UNE_IDLE_ENTRANCE_THORNS = 10,
    ALURA_UNE_IDLE_ENTRANCE_START = 11,
    ALURA_UNE_IDLE_ENTRANCE_QUAKE = 12,
    ALURA_UNE_IDLE_ENTRANCE_END = 13,
};

/* entity->subState of AluraUne_UpdateAttack */
enum {
    ALURA_UNE_ATTACK_THORNS_START = 0,
    ALURA_UNE_ATTACK_THORNS_SPAWN = 1,
    ALURA_UNE_ATTACK_THORNS_RISE = 2,
    ALURA_UNE_ATTACK_THORNS_NEXT = 3,
    ALURA_UNE_ATTACK_THORNS_QUAKE = 4,
    ALURA_UNE_ATTACK_CLOSE = 5,
    ALURA_UNE_ATTACK_CLOSED_WAIT = 6,
    ALURA_UNE_ATTACK_ROOTS_START = 10,
    ALURA_UNE_ATTACK_ROOTS_OPEN = 11,
    ALURA_UNE_ATTACK_ROOTS_SPAWN = 12,
    ALURA_UNE_ATTACK_ROOTS_WAIT = 13,
};

/* States of AluraUneThorn (entity->state). */
enum {
    ALURA_UNE_THORN_STATE_DELAY = 0,
    ALURA_UNE_THORN_STATE_RISE = 1,
    ALURA_UNE_THORN_STATE_BURST = 2,
    ALURA_UNE_THORN_STATE_UP = 3,
    ALURA_UNE_THORN_STATE_SINK = 4,
};

/* States of AluraUneRootWave (entity->state). */
enum {
    ALURA_UNE_ROOT_WAVE_STATE_EMERGE = 0,
    ALURA_UNE_ROOT_WAVE_STATE_GAP = 1,
};

/* entity->subState of AluraUne_UpdatePreview */
enum {
    ALURA_UNE_PREVIEW_CLOSED = 0,
    ALURA_UNE_PREVIEW_OPEN = 1,
    ALURA_UNE_PREVIEW_CLOSE_START = 2,
    ALURA_UNE_PREVIEW_CLOSE = 3,
};

/* Initialize AluraUne's graphics, collisions and initial facing. */
void EnemyAluraUneCreate(struct EwramData_EntityData *entity)
{
    if (!AluraUne_LoadGraphics(entity))
    {
        EntityDelete(entity);
        return;
    }
    Anim_StartIndexed(entity, 0, 0, 1);
    Anim_Update(entity);
    Enemy_ResetFromTemplate(entity);
    if (gEwramData->gameState.bestiaryPreview)
    {
        entity->state = ALURA_UNE_STATE_PREVIEW;
        return;
    }
    if (Anim_GetMaxBoxCount(entity) > 1)
        Hit_EnableContact(entity, 8, AluraUne_DamagePlayerOnContact, AluraUne_OnHit);
    else
        Hit_Enable(entity, 8, AluraUne_DamagePlayerOnContact, AluraUne_OnHit);
    Entity_UpdateBoxes(entity);
    Entity_SnapToGround(entity);
    entity->state = ALURA_UNE_STATE_IDLE;
    entity->flipX = Entity_IsTargetRight(entity);
}

/**
 * @brief 7C150 | Boss AI (subState), always facing the player: wakes on the
 * player box 0xB4 x 0x60 (first time straight to the entrance, ALURA_UNE_IDLE_ENTRANCE_THORNS), then
 * picks at random between an animation 1 / 3 / 4 sequence with a random 60-119
 * frame wait (hit cuts it short), attack mode (state = 1) or the roar
 * (ALURA_UNE_IDLE_ENTRANCE_START): ALURA_UNE_IDLE_ENTRANCE_THORNS .. _END spawn eight debris pieces (AluraUne_SpawnThorn),
 * shake the screen (ScreenShake_RequestOffset) and play sound 0x105
 * (Sound_PlayTracked / Sound_PlayTrackedIfAbsent / Sound_StopTracked).
 */
void AluraUne_UpdateIdle(struct EwramData_EntityData *entity)
{
    u32 r;
    s32 i;

    entity->flipX = Entity_IsTargetRight(entity);
    switch (entity->subState)
    {
    case ALURA_UNE_IDLE_SLEEP:
        if (Target_IsInRect((s16)(entity->posX.part16.integer - 0x5A), (s16)(entity->posY.part16.integer - 0x30), 0xB4, 0x60) || Enemy_IsDamaged(entity))
        {
            if (!*(s8 *)&entity->ext.aluraUne.awake)
            {
                entity->ext.aluraUne.awake = 1;
                entity->subState = ALURA_UNE_IDLE_ENTRANCE_THORNS;
                break;
            }
            r = RandomNumberGenerator() % 3;
            if (r == 0)
            {
                entity->subState++;
                Anim_StartIndexed(entity, 1, 0, 0);
            }
            else if (r == 1)
            {
                entity->state = r;
                entity->subState = 0;
            }
            else
            {
                entity->state = ALURA_UNE_STATE_ATTACK;
                entity->subState = ALURA_UNE_ATTACK_ROOTS_START;
            }
        }
        break;
    case ALURA_UNE_IDLE_OPEN:
        if (entity->animDone)
        {
            entity->subState++;
            Anim_StartIndexed(entity, 3, 0, 0);
        }
        break;
    case ALURA_UNE_IDLE_OPENED:
        if (entity->animDone)
        {
            entity->subState++;
            entity->timer = RandomNumberGenerator() % 60 + 60;
            Anim_StartIndexed(entity, 4, 0, 1);
        }
        break;
    case ALURA_UNE_IDLE_WAIT:
        if (*(s8 *)&entity->ext.aluraUne.hit)
        {
            entity->timer = 0;
            entity->ext.aluraUne.hit = 0;
        }
        if ((s8)entity->timer-- > 0)
            break;
        r = RandomNumberGenerator() % 3;
        if (r == 0)
        {
            entity->subState++;
            Anim_StartIndexed(entity, 0xB, 0, 0);
        }
        else if (r == 1)
        {
            entity->state = r;
            entity->subState = r;
        }
        else
        {
            entity->state = ALURA_UNE_STATE_ATTACK;
            entity->subState = ALURA_UNE_ATTACK_ROOTS_OPEN;
            entity->animDone = 1;
        }
        break;
    case ALURA_UNE_IDLE_CLOSE_START:
        if (entity->animDone)
        {
            Anim_StartIndexed(entity, 10, 0, 0);
            entity->subState++;
            entity->timer = 0;
        }
        break;
    case ALURA_UNE_IDLE_CLOSE:
        if (entity->animDone)
        {
            Anim_StartIndexed(entity, 0, 0, 1);
            entity->subState++;
            entity->timer = 0;
        }
        break;
    case ALURA_UNE_IDLE_CLOSED_WAIT:
        if (entity->timer++ > 0x3B)
        {
            entity->subState = ALURA_UNE_IDLE_SLEEP;
            entity->timer = 0;
        }
        break;
    case ALURA_UNE_IDLE_ENTRANCE_THORNS:
        entity->subState++;
        entity->timer = 0;
        for (i = 0; i <= 3; i++)
        {
            AluraUne_SpawnThorn(entity, (RandomNumberGenerator() & 0xF) + i * 16, 0, 0x28);
            AluraUne_SpawnThorn(entity, -(RandomNumberGenerator() & 0xF) - i * 16, 0, 0x28);
        }
        break;
    case ALURA_UNE_IDLE_ENTRANCE_START:
        if (!(entity->timer & 7))
            ScreenShake_RequestOffset(0, 0, 1);
        else
            ScreenShake_RequestOffset(0, 0, 0);
        entity->subState++;
        entity->timer = 0;
        Anim_StartIndexed(entity, 1, 0, 0);
        Sound_PlayTracked(0x105);
        break;
    case ALURA_UNE_IDLE_ENTRANCE_QUAKE:
        entity->timer++;
        if ((entity->timer & 3) == 0)
        {
            s32 a = (RandomNumberGenerator() & 1) + 1;
            s32 b = (RandomNumberGenerator() & 1) + 1;
            ScreenShake_RequestOffset(0, a, b);
            Sound_PlayTrackedIfAbsent(0x105);
        }
        else
        {
            ScreenShake_RequestOffset(0, 0, 0);
        }
        if (entity->animDone)
        {
            entity->subState++;
            entity->timer = 0;
            Anim_StartIndexed(entity, 2, 0, 1);
        }
        break;
    case ALURA_UNE_IDLE_ENTRANCE_END:
        if ((entity->timer & 3) == 0)
        {
            s32 a = (RandomNumberGenerator() & 1) + 1;
            s32 b = (RandomNumberGenerator() & 1) + 1;
            ScreenShake_RequestOffset(0, a, b);
            Sound_PlayTrackedIfAbsent(0x105);
        }
        else
        {
            ScreenShake_RequestOffset(0, 0, 0);
        }
        if (entity->timer++ > 0x1D)
        {
            entity->state = ALURA_UNE_STATE_IDLE;
            entity->subState = 2;
            Anim_StartIndexed(entity, 3, 0, 0);
            Sound_StopTracked(0x105);
        }
        break;
    }
}

/**
 * @brief Attack state machine (ALURA_UNE_STATE_ATTACK): animation 1, then rows of thorns at
 * random gaps on both sides (AluraUne_SpawnThorn) or two root waves along
 * the floor in both directions (AluraUne_SpawnRootWave); then back to
 * state ALURA_UNE_STATE_IDLE.
 */
void AluraUne_UpdateAttack(struct EwramData_EntityData *entity)
{
    u32 r;
    s32 i;
    s32 skip1, skip2;

    entity->flipX = Entity_IsTargetRight(entity);
    switch (entity->subState)
    {
    case ALURA_UNE_ATTACK_THORNS_START:
        Anim_StartIndexed(entity, 1, 0, 0);
        entity->subState++;
        break;
    case ALURA_UNE_ATTACK_THORNS_SPAWN:
        if (entity->animDone)
        {
            skip1 = RandomNumberGenerator() % 6;
            skip2 = RandomNumberGenerator() % 6;
            for (i = 0; i <= 6; i++)
            {
                if (i != skip1 && i != skip2)
                    AluraUne_SpawnThorn(entity, i * 16 + 0x28, -1, 0x6E);
            }
            skip1 = RandomNumberGenerator() % 6;
            skip2 = RandomNumberGenerator() % 6;
            for (i = 0; i <= 6; i++)
            {
                if (i != skip1 && i != skip2)
                    AluraUne_SpawnThorn(entity, -(i * 16 + 0x28), -1, 0x6E);
            }
            entity->ext.aluraUne.hit = 0;
            entity->subState++;
            entity->timer = 0;
            if (entity->animScriptIndex != 4)
                Anim_StartIndexed(entity, 3, 0, 0);
            else
                entity->subState = entity->animScriptIndex;
            Sound_PlayTracked(0x105);
        }
        break;
    case ALURA_UNE_ATTACK_THORNS_RISE:
        entity->timer++;
        if ((entity->timer & 3) == 0)
            Sound_PlayTrackedIfAbsent(0x105);
        if (entity->animDone)
        {
            Anim_StartIndexed(entity, 4, 0, 1);
            entity->subState++;
            entity->timer = 0;
        }
        break;
    case ALURA_UNE_ATTACK_THORNS_NEXT:
        entity->subState++;
    case ALURA_UNE_ATTACK_THORNS_QUAKE:
        if ((entity->timer & 3) == 0)
            Sound_PlayTrackedIfAbsent(0x105);
        if (entity->timer > 0x1D)
        {
            if (entity->timer <= 0x5A)
            {
                if (!(entity->timer & 7))
                    ScreenShake_RequestOffset(0, 0, 1);
                else
                    ScreenShake_RequestOffset(0, 0, 0);
            }
            else
            {
                if (entity->timer == 0x6E)
                    Anim_StartIndexed(entity, 2, 0, 1);
                if ((entity->timer & 3) == 0)
                {
                    s32 a = (RandomNumberGenerator() & 1) + 1;
                    s32 b = (RandomNumberGenerator() & 1) + 1;
                    ScreenShake_RequestOffset(0, a, b);
                }
                else
                {
                    ScreenShake_RequestOffset(0, 0, 0);
                }
            }
        }
        if (entity->timer++ <= 0xFC)
            break;
        Sound_StopTracked(0x105);
        if (EntityIsOutsideScreen(entity, 4))
        {
            entity->state = ALURA_UNE_STATE_IDLE;
            entity->subState = 0;
            Anim_StartIndexed(entity, 0, 0, 1);
            break;
        }
        r = RandomNumberGenerator() % 3;
        if (r == 0)
        {
            entity->subState++;
            entity->timer = r;
            Anim_StartIndexed(entity, 10, 0, 0);
        }
        else if (r == 1)
        {
            entity->state = ALURA_UNE_STATE_IDLE;
            entity->subState = ALURA_UNE_IDLE_OPENED;
            Anim_StartIndexed(entity, 3, 0, 0);
        }
        else
        {
            entity->animDone = 1;
            entity->subState = ALURA_UNE_ATTACK_ROOTS_OPEN;
        }
        break;
    case ALURA_UNE_ATTACK_CLOSE:
        if (entity->animDone)
        {
            Anim_StartIndexed(entity, 0, 0, 1);
            entity->subState++;
            entity->timer = 0;
        }
        break;
    case ALURA_UNE_ATTACK_CLOSED_WAIT:
        if (entity->timer++ > 0x59)
        {
            entity->state = ALURA_UNE_STATE_IDLE;
            entity->subState = 0;
            entity->timer = 0;
        }
        break;
    case ALURA_UNE_ATTACK_ROOTS_START:
        Anim_StartIndexed(entity, 1, 0, 0);
        entity->subState++;
        break;
    case ALURA_UNE_ATTACK_ROOTS_OPEN:
        if (entity->animDone)
        {
            entity->ext.aluraUne.hit = 0;
            entity->subState++;
            entity->timer = 0;
            Anim_StartIndexed(entity, 5, 0, 0);
        }
        break;
    case ALURA_UNE_ATTACK_ROOTS_SPAWN:
        if (entity->animDone)
        {
            entity->subState++;
            entity->timer = 0;
            Anim_StartIndexed(entity, 6, 0, 1);
            break;
        }
        if (entity->animStep == 3 && entity->animTimer == 0)
        {
            AluraUne_SpawnRootWave(entity, 0, entity->flipX);
            AluraUne_SpawnRootWave(entity, 0, !entity->flipX);
        }
        if (entity->animStep == 4 && entity->animTimer == 0)
        {
            AluraUne_SpawnRootWave(entity, 1, entity->flipX);
            AluraUne_SpawnRootWave(entity, 1, !entity->flipX);
        }
        break;
    case ALURA_UNE_ATTACK_ROOTS_WAIT:
        if (entity->timer++ > 0xEF)
        {
            if (EntityIsOutsideScreen(entity, 4))
            {
                entity->state = ALURA_UNE_STATE_IDLE;
                entity->subState = 0;
                Anim_StartIndexed(entity, 0, 0, 1);
                break;
            }
            r = RandomNumberGenerator() % 3;
            if (r == 0)
            {
                entity->subState = ALURA_UNE_ATTACK_CLOSE;
                entity->timer = 0;
                Anim_StartIndexed(entity, 10, 0, 0);
            }
            else if (r == 1)
            {
                entity->state = ALURA_UNE_STATE_IDLE;
                entity->subState = ALURA_UNE_IDLE_OPENED;
                Anim_StartIndexed(entity, 3, 0, 0);
            }
            else
            {
                Anim_StartIndexed(entity, 0xB, 0, 0);
                entity->subState = ALURA_UNE_ATTACK_THORNS_SPAWN;
            }
        }
        break;
    }
}

/**
 * @brief Bestiary preview state (ALURA_UNE_STATE_PREVIEW): every 60 frames open (animations 1
 * and 3) and close again.
 */
void AluraUne_UpdatePreview(struct EwramData_EntityData *entity)
{
    s32 state = entity->subState;
    switch (state)
    {
    case ALURA_UNE_PREVIEW_CLOSED:
        if (entity->timer++ > 59)
        {
            entity->subState++;
            Anim_StartIndexed(entity, 1, 0, 0);
        }
        break;
    case ALURA_UNE_PREVIEW_OPEN:
        if (entity->animDone)
        {
            entity->subState = ALURA_UNE_PREVIEW_CLOSE_START;
            Anim_StartIndexed(entity, 3, 0, 0);
        }
        break;
    case ALURA_UNE_PREVIEW_CLOSE_START:
        if (entity->animDone)
        {
            entity->subState = ALURA_UNE_PREVIEW_CLOSE;
            Anim_StartIndexed(entity, 4, 0, 1);
        }
        break;
    }
}

/**
 * @brief Hit: no damage while closed (animation 0, sound 0x6A), else subtract
 * and show it; mark the hit (hit = 1, cuts the idle wait short); at HP <= 0
 * die.
 */
void AluraUne_OnHit(struct EwramData_EntityData *entity, struct EwramData_EntityData *attacker, u16 *hit)
{
    u16 damage = Hit_ResolveDamage(entity, attacker, hit, Player_CalculateAttackPower(hit[2]));
    entity->hitFlashTimer = 8;
    RandomNumberGenerator();
    if (entity->animScriptIndex == 0)
    {
        damage = 0;
        PlaySong(0x6A);
    }
    {
        s32 hp = entity->hp;
        s32 applied = (s16)damage;
        entity->hp = hp - applied;
        Entity_ShowDamage(entity, applied, 0);
    }
    entity->ext.aluraUne.hit = 1;
    if ((s16)entity->hp <= 0)
    {
        Sound_StopTracked(0x105);
        Enemy_DropRewards(entity);
        PlaySong(SE_ENEMY_DEATH);
        entity->palette = entity->basePalette;
        entity->timer = 40;
        entity->state = ALURA_UNE_STATE_FRAGMENT_DEATH;
        entity->subState = 0;
    }
}

/**
 * @brief Spawn a thorn at xOffset from parent that rises from the floor after
 * delay frames (hit box {-2, -54, 4, 54}) and sinks again.
 */
void AluraUne_SpawnThorn(struct EwramData_EntityData *parent, s32 xOffset, s32 delay, s32 type)
{
    struct EwramData_EntityData *projectile = EntityCreateInRange(ENTITY_SLOT_OBJECT_FIRST, ENTITY_SLOT_OBJECT_LAST, AluraUneThorn_Update);
    if (projectile)
    {
        s32 graphics = ObjGfx_Find(sAluraUneGfx);
        if (graphics < 0)
        {
            EntityDelete(projectile);
            return;
        }
        Sprite_Attach(projectile, sAluraUneSpriteSheet, graphics, parent->basePalette);
        Anim_StartIndexed(projectile, 12, 0, 0);
        projectile->drawFunc = Sprite_DrawEntity;
        Hit_Enable(projectile, 8, AluraUneAttack_DamagePlayerOnContact, 0);
        projectile->hit.flags |= HIT_NO_DAMAGE;
        projectile->hit.flags |= HIT_NO_ATTACK;
        projectile->scrollWithBg = 1;
        projectile->spriteLayer = parent->spriteLayer;
        projectile->hidden = 1;
        if (delay == -1)
        {
            s32 timer = RandomNumberGenerator() & 31;
            projectile->timer = timer + 32;
        }
        else projectile->timer = delay;
        projectile->ext.aluraUneThorn.time = type;
        if (delay == 0)
        {
            Anim_StartIndexed(projectile, 7, 0, 0);
            Anim_Update(projectile);
            projectile->state = ALURA_UNE_THORN_STATE_BURST;
            projectile->hidden = 0;
        }
        ENTITY_OWNER(projectile) = parent;
        projectile->posX.part16.integer = parent->posX.part16.integer + xOffset;
        projectile->posY.part16.integer = parent->posY.part16.integer;
        projectile->flipX = parent->flipX;
        projectile->attack = parent->attack;
    }
}

/* Activate a timed projectile and retain it only while its parent is alive. */
void AluraUneThorn_Update(struct EwramData_EntityData *entity)
{
    struct HitResult result;
    struct SpriteBox box = {-2, -54, 4, 54};
    struct EwramData_EntityData *parent = ENTITY_OWNER(entity);
    switch (entity->state)
    {
    case ALURA_UNE_THORN_STATE_DELAY:
        if ((s8)entity->timer-- <= 0)
        {
            Anim_StartIndexed(entity, 12, 0, 0);
            entity->hidden = 0;
            entity->state++;
        }
        break;
    case ALURA_UNE_THORN_STATE_RISE:
        if (entity->animDone)
        {
            if (parent && parent->updateFunc && parent->enemyId == ENEMY_ID_ALURA_UNE && parent->state != ALURA_UNE_STATE_FRAGMENT_DEATH)
            {
                entity->state++;
                entity->timer = 0;
                Anim_StartIndexed(entity, 7, 0, 0);
            }
            else
            {
                entity->deleteRequested = 1;
                return;
            }
        }
        break;
    case ALURA_UNE_THORN_STATE_BURST:
        if (++entity->timer == 8)
        {
            s32 vx = (RandomNumberGenerator() & 0x1FFFF) - 0x10000;
            s32 vy = -0x20000 - (RandomNumberGenerator() & 0x1FFFF);
            s32 type = RandomNumberGenerator() & 1;
            Effect_SpawnFallingPiece(entity->posX.whole, entity->posY.whole, vx, vy, entity->spriteLayer - 1, type);
        }
        if (entity->animDone)
        {
            entity->state++;
            Anim_StartIndexed(entity, 8, 0, 1);
            entity->timer = 0;
            HitBox_SetAttack(entity, &box);
            entity->hit.flags &= ~HIT_NO_ATTACK;
            entity->hit.flags |= HIT_NO_DAMAGE;
        }
        break;
    case ALURA_UNE_THORN_STATE_UP:
        Hit_CheckWithPlayer(&result, entity);
        if (entity->timer++ >= entity->ext.aluraUneThorn.time)
        {
            entity->state++;
            Anim_StartIndexed(entity, 13, 0, 0);
        }
        if (!parent || !parent->updateFunc || parent->enemyId != ENEMY_ID_ALURA_UNE || parent->state == ALURA_UNE_STATE_FRAGMENT_DEATH)
        {
            Anim_StartIndexed(entity, 13, 0, 0);
            entity->state++;
            return;
        }
        break;
    case ALURA_UNE_THORN_STATE_SINK:
        if (entity->animDone)
        {
            entity->deleteRequested = 1;
            return;
        }
        break;
    }
    Anim_Update(entity);
}

/**
 * @brief Spawn a root wave (animation 9) moving along the floor in the facing
 * direction.
 */
void AluraUne_SpawnRootWave(struct EwramData_EntityData *parent, s32 index, s32 facing)
{
    struct EwramData_EntityData *part = EntityCreateInRange(ENTITY_SLOT_OBJECT_FIRST, ENTITY_SLOT_OBJECT_LAST, AluraUneRootWave_Update);
    if (part)
    {
        s32 graphics = ObjGfx_Find(sAluraUneGfx);
        if (graphics < 0)
        {
            EntityDelete(part);
            return;
        }
        Sprite_Attach(part, sAluraUneSpriteSheet, graphics, parent->basePalette);
        Anim_StartIndexed(part, 9, 0, 0);
        Anim_Update(part);
        part->drawFunc = Sprite_DrawEntity;
        Entity_UpdateBoxes(part);
        Hit_Enable(part, 8, AluraUneAttack_DamagePlayerOnContact, 0);
        part->hit.flags &= ~HIT_NO_ATTACK;
        part->hit.flags |= HIT_NO_DAMAGE;
        part->scrollWithBg = 1;
        part->spriteLayer = parent->spriteLayer;
        ENTITY_OWNER(part) = parent;
        part->posX.part16.integer = parent->posX.part16.integer;
        part->posY.part16.integer = parent->posY.part16.integer;
        part->flipX = facing;
        part->attack = parent->attack;
        if (part->flipX) { part->posX.part16.integer -= 128; part->posX.part16.integer += index * 6; }
        else { part->posX.part16.integer += 128; part->posX.part16.integer -= index * 6; }
    }
}

/**
 * @brief Root wave update: after each animation (sound 0x80) jump 40 px
 * further, turning once after the third; delete after six.
 */
void AluraUneRootWave_Update(struct EwramData_EntityData *entity)
{
    struct HitResult result;
    struct EwramData_EntityData *parent = ENTITY_OWNER(entity);
    switch (entity->state)
    {
    case ALURA_UNE_ROOT_WAVE_STATE_EMERGE:
        if (entity->animStep == 0 && entity->animTimer == 1) PlaySong(0x80);
        if (entity->animDone)
        {
            entity->state++;
            if (++entity->ext.aluraUneRootWave.step > 5) { entity->deleteRequested = 1; return; }
            if (entity->ext.aluraUneRootWave.step == 3) entity->flipX ^= 1;
            else if (entity->flipX) entity->posX.part16.integer += 40;
            else entity->posX.part16.integer -= 40;
            entity->hidden = 1;
            entity->timer = 0;
            entity->hit.flags |= HIT_NO_ATTACK;
            if (!parent || !parent->updateFunc || parent->enemyId != ENEMY_ID_ALURA_UNE || parent->state == ALURA_UNE_STATE_FRAGMENT_DEATH)
            {
                entity->deleteRequested = 1;
                return;
            }
        }
        else
        {
            Entity_UpdateBoxes(entity);
            Hit_CheckWithPlayer(&result, entity);
        }
        break;
    case ALURA_UNE_ROOT_WAVE_STATE_GAP:
        if (entity->timer++ > 5)
        {
            Anim_StartIndexed(entity, 9, 0, 0);
            entity->hidden = 0;
            entity->state = ALURA_UNE_ROOT_WAVE_STATE_EMERGE;
            entity->hit.flags &= ~HIT_NO_ATTACK;
        }
        if (!parent || !parent->updateFunc || parent->enemyId != ENEMY_ID_ALURA_UNE || parent->state == ALURA_UNE_STATE_FRAGMENT_DEATH)
        {
            entity->deleteRequested = 1;
            return;
        }
        break;
    }
    Anim_Update(entity);
}

/**
 * @brief 7CEF0 | Same as PopUpTrapSmall_OnPlayerContact.
 */
void AluraUneAttack_DamagePlayerOnContact(struct EwramData_EntityData *entity)
{
    struct PlayerContactDamage contactDamage;

    contactDamage.attack = entity->attack;
    contactDamage.attributes = 0;
    contactDamage.unused = 0;
    contactDamage.reaction = 1;
    contactDamage.sourceX = entity->posX.whole;
    contactDamage.sourceY = entity->posY.whole;
    Player_ApplyContactDamage(&contactDamage);
}

/**
 * @brief 7CF20 | Same as LegionWalkingCorpse_LoadGraphics.
 */
u8 AluraUne_LoadGraphics(struct EwramData_EntityData *entity)
{
    s32 gfx = ObjGfx_LoadResource(sAluraUneGfx, 0);

    if (gfx < 0)
        return 0;
    entity->basePalette = ObjPalette_FindOrLoadVariant(sAluraUnePalette, 0);
    Sprite_Attach(entity, sAluraUneSpriteSheet, gfx, entity->basePalette);
    entity->drawFunc = Sprite_DrawEntity;
    return 1;
}

/**
 * @brief 7CF6C | Same as PopUpTrapSmall_OnPlayerContact.
 */
void AluraUne_DamagePlayerOnContact(struct EwramData_EntityData *entity)
{
    struct PlayerContactDamage contactDamage;

    contactDamage.attack = entity->attack;
    contactDamage.attributes = 0;
    contactDamage.unused = 0;
    contactDamage.reaction = 1;
    contactDamage.sourceX = entity->posX.whole;
    contactDamage.sourceY = entity->posY.whole;
    Player_ApplyContactDamage(&contactDamage);
}

/* Update Alura Une and clear the room event when she leaves its bounds. */
void EnemyAluraUneUpdate(struct EwramData_EntityData *entity)
{
    struct HitResult result;
    if (Enemy_PreUpdate(entity))
    {
        if (!Entity_IsInRect(entity, -128, -64, 496, 288)) Sound_StopTracked(0x105);
        return;
    }
    switch (entity->state)
    {
    case ALURA_UNE_STATE_IDLE: AluraUne_UpdateIdle(entity); break;
    case ALURA_UNE_STATE_ATTACK: AluraUne_UpdateAttack(entity); break;
    case ALURA_UNE_STATE_FRAGMENT_DEATH: Enemy_UpdateFragmentDeath(entity); break;
    case ALURA_UNE_STATE_PREVIEW:
        AluraUne_UpdatePreview(entity);
        Anim_Update(entity);
        return;
    }
    Entity_AnimateWithBoxes(entity);
    Enemy_CheckHitPlayer(entity);
}
