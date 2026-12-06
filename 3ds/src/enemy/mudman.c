/*
 * Mudman: body, thrown shots and pieces.
 */
#include "player_core.h"
#include "graphics.h"
#include "entity_util.h"
#include "core.h"
#include "sound.h"
#include "structs/ewram.h"
#include "gameplay.h"
#include "enemy_common.h"
#include "entity_common.h"
#include "hitbox.h"
#include "math_anim.h"
#include "obj_gfx.h"
#include "obj_palette.h"
#include "data/data_118B48.h"
#include "damage_numbers.h"
#include "entity_motion.h"
#include "entity_hit.h"
#include "constants/hit_flags.h"
#include "constants/songs.h"

void Mudman_UpdateWalk(struct EwramData_EntityData *);
void Mudman_UpdateAttack(struct EwramData_EntityData *);
void Mudman_UpdateDeath(struct EwramData_EntityData *);
void Mudman_UpdateHurt(struct EwramData_EntityData *);
void Mudman_ThrowShot(struct EwramData_EntityData *);
void Mudman_SpawnPiece(struct EwramData_EntityData *, s32, s32, s32, s32);
void MudmanShot_Update(struct EwramData_EntityData *);
u8 MudmanShot_LoadGraphics(struct EwramData_EntityData *, struct EwramData_EntityData *);
void MudmanShot_EnableHitBoxes(struct EwramData_EntityData *);
void MudmanPiece_Update(struct EwramData_EntityData *);
void MudmanShot_DamagePlayerOnContact(struct EwramData_EntityData *entity, struct EwramData_EntityData *attacker, u16 *hit);
void MudmanShot_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit);
u8 Mudman_LoadGraphics(struct EwramData_EntityData *);
void Mudman_DamagePlayerOnContact(struct EwramData_EntityData *entity);

/* States of Mudman (entity->state), named after the update function the dispatcher calls. */
enum {
    MUDMAN_STATE_WALK = 0,
    MUDMAN_STATE_ATTACK = 1,
    MUDMAN_STATE_DEATH = 2,
    MUDMAN_STATE_HURT = 3,
    MUDMAN_STATE_ANIM_ONLY = 4,
};

/* entity->subState of Mudman_UpdateWalk */
enum {
    MUDMAN_WALK_HIDDEN = 0,
    MUDMAN_WALK_EMERGE = 1,
    MUDMAN_WALK_WALK = 2,
};

/* States of MudmanShot (entity->state). */
enum {
    MUDMAN_SHOT_STATE_FLY = 0,
    MUDMAN_SHOT_STATE_SPLASH = 1,
    MUDMAN_SHOT_STATE_STUCK = 2,
};

/* Dispatch Mudman states while preserving hit-flash and freeze update gates. */
void EnemyMudmanUpdate(struct EwramData_EntityData *entity)
{
    struct HitResult result;
    if (entity->state != MUDMAN_STATE_DEATH && Entity_IsInRect(entity, -16, 0, 272, 176))
        Player_TrackEntity(entity);
    if (EntityIsOutsideScreen(entity, 4)) entity->hidden = 1;
    else entity->hidden = 0;
    if (entity->state != MUDMAN_STATE_DEATH) Enemy_UpdateHitFlash(entity);
    if (Entity_IsTimeStopped(entity) && entity->state != MUDMAN_STATE_DEATH)
    {
        Hit_CheckWithPlayer(&result, entity);
        return;
    }
    if (entity->hitFlashTimer && entity->state != MUDMAN_STATE_HURT && entity->state != MUDMAN_STATE_DEATH)
    {
        Hit_CheckWithPlayer(&result, entity);
        return;
    }
    switch (entity->state)
    {
    case MUDMAN_STATE_WALK: Mudman_UpdateWalk(entity); break;
    case MUDMAN_STATE_ATTACK: Mudman_UpdateAttack(entity); break;
    case MUDMAN_STATE_DEATH: Mudman_UpdateDeath(entity); break;
    case MUDMAN_STATE_HURT: Mudman_UpdateHurt(entity); break;
    case MUDMAN_STATE_ANIM_ONLY: Anim_Update(entity); return;
    }
    Entity_AnimateWithBoxes(entity);
    Enemy_CheckHitPlayer(entity);
}

/* Detect a nearby target, emerge and alternate movement with attacks. */
static inline void Emerge(struct EwramData_EntityData *entity)
{
    entity->subState++;
    entity->animFlags &= ~ANIM_FLAG_PAUSED;
    entity->animDone = 0;
}
/**
 * @brief Walk state machine (MUDMAN_STATE_WALK): wait under the ground until the target
 * is in the 120 x 80 box (or as configured by spawnParam1), emerge, then
 * alternate walking toward the target with the mud-throw attack (state MUDMAN_STATE_ATTACK).
 */
void Mudman_UpdateWalk(struct EwramData_EntityData *entity)
{
    s32 substate = entity->subState;
    switch (substate)
    {
    case MUDMAN_WALK_HIDDEN:
        {
            s32 mode;
            entity->flipX = Entity_IsTargetRight(entity);
            mode = entity->spawnParam1;
            if (mode == 0)
            {
                if (Target_IsInRect((s16)(entity->posX.part16.integer - 60),
                                  (s16)(entity->posY.part16.integer - 40), 120, 80))
                    Emerge(entity);
            }
            else
            {
                s32 x;
                if (mode == 1) x = entity->posX.part16.integer + 16;
                else if (mode == 2) x = entity->posX.part16.integer - 76;
                else return;
                if (Target_IsInRect((s16)x, (s16)(entity->posY.part16.integer - 40), 60, 80))
                {
                    Emerge(entity);
                    entity->spawnParam1 = substate;
                }
            }
        }
        break;
    case MUDMAN_WALK_EMERGE:
        if (entity->animDone)
        {
            entity->subState = MUDMAN_WALK_WALK;
            entity->animDone = 0;
            Anim_StartIndexed(entity, 2, 0, 1);
            entity->timer = 100;
            entity->velY.whole = Q16(2);
        }
        break;
    case MUDMAN_WALK_WALK:
        if ((Entity_MoveWithCollision(entity, 0x20000, -0x200000, 0x80000, 8) & 4) && entity->timer++ > 59)
        {
            entity->timer = 0;
            entity->flipX = Entity_IsTargetRight(entity);
            if ((RandomNumberGenerator() & 3) == 0)
            {
                entity->state = MUDMAN_STATE_ATTACK;
                entity->subState = 0;
                return;
            }
            if (entity->flipX) entity->velX.whole = Q16(0.25);
            else entity->velX.whole = -Q16(0.25);
        }
        if (EntityIsOutsideScreen(entity, 4))
        {
            Anim_StartIndexed(entity, 0, 0, 2);
            entity->subState = MUDMAN_WALK_HIDDEN;
        }
        break;
    }
}

/**
 * @brief Attack state machine (MUDMAN_STATE_ATTACK): animation 3, from its second step
 * Mudman_ThrowShot with sound 0x85; then back to state MUDMAN_STATE_WALK.
 */
void Mudman_UpdateAttack(struct EwramData_EntityData *entity)
{
    s32 substate = entity->subState;
    switch (substate)
    {
    case 0:
        Anim_StartIndexed(entity, 3, 0, 0);
        entity->subState++;
        break;
    case 1:
        if (entity->animStep > 1)
        {
            entity->subState = substate + 1;
            entity->timer = 0;
            Mudman_ThrowShot(entity);
            PlaySong(SE_SWING);
        }
        break;
    case 2:
        if (entity->timer++ > 59)
        {
            entity->state = MUDMAN_STATE_WALK;
            Anim_StartIndexed(entity, 2, 0, 1);
            entity->animDone = 0;
            entity->timer = 100;
            entity->subState = substate;
            entity->velY.whole = Q16(2);
        }
        break;
    }
}

/* Hit reaction: emit two pieces in the facing direction and recover on landing. */

/* Fixed-point position moved by whole pixels. */
static inline s32 OffsetPixels(s32 position, s16 pixels)
{
    return position + (pixels << 16);
}

static inline s32 AddSpeed(s32 speed, s16 amount)
{
    return speed + amount;
}

static inline void EmitLeft(struct EwramData_EntityData *entity)
{
    {
        s32 vx = -0x1000 - (RandomNumberGenerator() & 0xFFFF);
        s32 vy = -0x10000 - (RandomNumberGenerator() & 0x7FFF);
        Mudman_SpawnPiece(entity, OffsetPixels(entity->posX.whole, -6), OffsetPixels(entity->posY.whole, -18), vx, vy);
    }
    {
        s32 vx = -0x1000 - (RandomNumberGenerator() & 0x7FFF);
        s32 vy = -0x18000 - (RandomNumberGenerator() & 0x7FFF);
        Mudman_SpawnPiece(entity, OffsetPixels(entity->posX.whole, -6), OffsetPixels(entity->posY.whole, -18), vx, vy);
    }
}

static inline void EmitRight(struct EwramData_EntityData *entity)
{
    {
        s32 vx = AddSpeed(RandomNumberGenerator() & 0xFFFF, 0x1000);
        s32 vy = -0x10000 - (RandomNumberGenerator() & 0x7FFF);
        Mudman_SpawnPiece(entity, OffsetPixels(entity->posX.whole, 6), OffsetPixels(entity->posY.whole, -18), vx, vy);
    }
    {
        s32 vx = AddSpeed(RandomNumberGenerator() & 0x7FFF, 0x1000);
        s32 vy = -0x18000 - (RandomNumberGenerator() & 0x7FFF);
        Mudman_SpawnPiece(entity, OffsetPixels(entity->posX.whole, 6), OffsetPixels(entity->posY.whole, -18), vx, vy);
    }
}

/**
 * @brief Hurt state machine (MUDMAN_STATE_HURT): face the target, hop with two mud pieces
 * thrown backwards and return to state MUDMAN_STATE_WALK on landing.
 */
void Mudman_UpdateHurt(struct EwramData_EntityData *entity)
{
    s32 substate = entity->subState;
    switch (substate)
    {
        case 0:
            entity->flipX = Entity_IsTargetRight(entity);
            entity->velX.whole = substate;
            entity->accelX.whole = substate;
            entity->velY.whole = Q16(2);
            entity->accelY.whole = 0x2800;
            entity->subState++;
            if (entity->flipX)
                EmitLeft(entity);
            else
                EmitRight(entity);
            /* Fall through. */
        case 1:
            if ((Entity_MoveWithCollision(entity, 0x40000, -0x200000, 0x80000, 8) & 4) && entity->animDone)
            {
                entity->state = MUDMAN_STATE_WALK;
                entity->subState = 0;
                Anim_StartIndexed(entity, 0, 0, 2);
            }
            break;
    }
}

/**
 * @brief Death state machine (MUDMAN_STATE_DEATH): fall apart with splashing mud pieces,
 * then request deletion.
 */
void Mudman_UpdateDeath(struct EwramData_EntityData *entity)
{
    s32 substate = entity->subState;
    switch (substate)
    {
        case 0:
            entity->flipX = Entity_IsTargetRight(entity);
            entity->velX.whole = substate;
            entity->accelX.whole = substate;
            entity->velY.whole = Q16(2);
            entity->accelY.whole = 0x2800;
            entity->subState++;
            entity->timer = substate;
            {
                s32 vx = -0x1000 - (RandomNumberGenerator() & 0xFFFF);
                s32 vy = -0x10000 - (RandomNumberGenerator() & 0x7FFF);
                Mudman_SpawnPiece(entity, entity->posX.whole - 0x60000, entity->posY.whole - 0x100000, vx, vy);
            }
            {
                s32 vx = (RandomNumberGenerator() & 0xFFFF) + 0x1000;
                s32 vy = -0x10000 - (RandomNumberGenerator() & 0x7FFF);
                Mudman_SpawnPiece(entity, entity->posX.whole + 0x60000, entity->posY.whole - 0x100000, vx, vy);
            }
            {
                s32 vx = -0x1000 - (RandomNumberGenerator() & 0xFFFF);
                s32 vy = -0x18000 - (RandomNumberGenerator() & 0x7FFF);
                Mudman_SpawnPiece(entity, entity->posX.whole - 0x60000, entity->posY.whole - 0x100000, vx, vy);
            }
            {
                s32 vx = (RandomNumberGenerator() & 0xFFFF) + 0x1000;
                s32 vy = -0x18000 - (RandomNumberGenerator() & 0x7FFF);
                Mudman_SpawnPiece(entity, entity->posX.whole + 0x60000, entity->posY.whole - 0x100000, vx, vy);
            }
            /* Fall through. */
        case 1:
            if ((Entity_MoveWithCollision(entity, 0x40000, -0x200000, 0x80000, 8) & 4) && entity->animDone)
            {
                entity->subState++;
                entity->timer = 0x28;
            }
            break;
        case 2:
            entity->hidden = Entity_GetVisibilityPattern(entity->timer);
            if ((s8)--entity->timer <= 0)
                entity->deleteRequested = 1;
            break;
    }
}

/**
 * @brief Hit: resolve, flash, subtract and show the damage; at HP <= 0 drop the
 * rewards and die (song 0x70, animation 4, state MUDMAN_STATE_DEATH); a hit of type 3 or 4
 * starts the hurt state MUDMAN_STATE_HURT.
 */
void Mudman_OnHit(struct EwramData_EntityData *entity, struct EwramData_EntityData *attacker, u16 *hit)
{
    s32 power = Player_CalculateAttackPower(hit[2]);
    struct EntityHit *attackerHit = &attacker->hit;
    s16 damage = Hit_ResolveDamage(entity, attacker, hit, power);
    entity->hitFlashTimer = 8;
    {
        s32 hp = entity->hp;

        entity->hp = hp - damage;
    }
    Entity_ShowDamage(entity, damage, 0);
    if ((s16)entity->hp <= 0)
    {
        Enemy_DropRewards(entity);
        PlaySong(SE_ENEMY_DEATH_SOFT);
        Anim_StartIndexed(entity, 4, 0, 0);
        entity->animDone = 0;
        entity->palette = entity->basePalette;
        entity->timer = 40;
        entity->state = MUDMAN_STATE_DEATH;
        entity->subState = 0;
    }
    else if ((attackerHit->type == 3 || attackerHit->type == 4))
    {
        Anim_StartIndexed(entity, 1, 0, 0);
        entity->animDone = 0;
        entity->state = MUDMAN_STATE_HURT;
        entity->subState = 0;
    }
}

/**
 * @brief Spawn the mud shot 16 px in front of parent at 2 px per frame in its
 * facing direction.
 */
void Mudman_ThrowShot(struct EwramData_EntityData *parent)
{
    struct EwramData_EntityData *projectile = EntityCreateInRange(ENTITY_SLOT_OBJECT_FIRST, ENTITY_SLOT_OBJECT_LAST, MudmanShot_Update);
    if (projectile)
    {
        if (!MudmanShot_LoadGraphics(parent, projectile)) EntityDelete(projectile);
        projectile->scrollWithBg = 1;
        MudmanShot_EnableHitBoxes(projectile);
        projectile->spriteLayer = parent->spriteLayer + 1;
        ENTITY_CREATOR(projectile) = parent;
        projectile->flipX = parent->flipX;
        if (parent->flipX)
        {
            projectile->posX.part16.integer = parent->posX.part16.integer + 16;
            projectile->velX.whole = Q16(2);
        }
        else
        {
            projectile->posX.part16.integer = parent->posX.part16.integer - 16;
            projectile->velX.whole = -Q16(2);
        }
        projectile->posY.part16.integer = parent->posY.part16.integer - 24;
        projectile->velY.whole = -Q16(1);
        projectile->accelX.whole = 0;
        projectile->accelY.whole = 0x1800;
        projectile->spawnIndex = parent->spawnIndex;
        projectile->basePalette = parent->basePalette;
        projectile->attack = parent->attack;
    }
}

/* Handle projectile impacts, debris and attachment to a moving entity. */
static inline void EmitDebris(struct EwramData_EntityData *parent, s32 x, s32 y, s32 vx, s32 vy, s32 zero)
{
    struct EwramData_EntityData *part = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, MudmanPiece_Update);
    if (part)
    {
        s32 graphics;
        part->posX.whole = x;
        part->posY.whole = y;
        part->velX.whole = vx;
        part->velY.whole = vy;
        part->accelY.whole = 0x2800;
        part->spriteLayer = parent->spriteLayer - 1;
        graphics = ObjGfx_Find(sMudmanGfx);
        Sprite_Attach(part, sMudmanSpriteSheet, graphics, parent->basePalette);
        if (vx > 0) part->animFrame = 21;
        else part->animFrame = 18;
        if (vy > 0) part->flipY = 1;
        else part->flipY = 0;
        part->scrollWithBg = 1;
        part->drawFunc = Sprite_DrawEntity;
        part->timer = zero;
    }
}
/**
 * @brief Mud shot update: fly with gravity and collision; on a wall or the
 * floor splash into a piece and vanish; MUDMAN_SHOT_STATE_SPLASH (struck) splashes; MUDMAN_SHOT_STATE_STUCK
 * sticks to the entity it hit until the splat animation ends.
 */
void MudmanShot_Update(struct EwramData_EntityData *entity)
{
    struct BgLayerState *background = &gEwramData->bgInfo[1];
    struct HitResult result;
    s32 state = entity->state;
    switch (state)
    {
    case MUDMAN_SHOT_STATE_FLY:
    {
        s32 impact = Entity_MoveWithCollisionDefault(entity, 0x10000, -0x40000);
        if (EntityIsOutsideScreen(entity, 1))
        {
            EntityDelete(entity);
            return;
        }
        if (impact & 12)
        {
            s32 vx = entity->velX.whole / 2;
            EmitDebris(entity, entity->posX.whole, entity->posY.whole, vx, -entity->velY.whole, 0);
            EntityDelete(entity);
            return;
        }
        if (impact & 3)
        {
            entity->state = MUDMAN_SHOT_STATE_STUCK;
            entity->subState = state;
            Anim_StartIndexed(entity, 6, 0, 0);
            entity->animDone = 0;
        }
        break;
    }
    case MUDMAN_SHOT_STATE_SPLASH:
        EmitDebris(entity, entity->posX.whole, entity->posY.whole, -entity->velX.whole / 2, 1, 0);
        EntityDelete(entity);
        return;
    case MUDMAN_SHOT_STATE_STUCK:
        switch (entity->subState)
        {
        case 0:
            entity->subState = 1;
            EmitDebris(entity, entity->posX.whole, entity->posY.whole, -entity->velX.whole / 2, 1, 0);
            /* fall through */
        case 1:
        {
            struct EwramData_EntityData *parent = ENTITY_OWNER(entity);
            if (parent && parent->updateFunc)
            {
                entity->posX.whole += parent->posX.whole + background->xPos.whole - entity->ext.mudmanShot.ownerX;
                entity->posY.whole += parent->posY.whole + background->yPos.whole - entity->ext.mudmanShot.ownerY;
                entity->ext.mudmanShot.ownerX = parent->posX.whole + background->xPos.whole;
                entity->ext.mudmanShot.ownerY = parent->posY.whole + background->yPos.whole;
            }
            if (entity->animDone)
            {
                EntityDelete(entity);
                return;
            }
            break;
        }
        }
        break;
    }
    if (entity->state == MUDMAN_SHOT_STATE_FLY) Hit_CheckWithPlayer(&result, entity);
    Anim_Update(entity);
}

/**
 * @brief 72434 | Activate box slot 0xA with MudmanShot_DamagePlayerOnContact /
 * MudmanShot_OnHit and set both boxes to the bytes of 0x0808FCFC (x -4, y -4, w
 * 8, h 8 - not a ROM address); clear HIT_NO_ATTACK and HIT_NO_DAMAGE.
 */
void MudmanShot_EnableHitBoxes(struct EwramData_EntityData *entity)
{
    u32 box = HITBOX(-4, -4, 8, 8);

    Hit_Enable(entity, 0xA, MudmanShot_DamagePlayerOnContact, MudmanShot_OnHit);
    HitBox_SetBody(entity, &box);
    HitBox_SetAttack(entity, &box);
    entity->hit.flags &= ~HIT_NO_ATTACK;
    entity->hit.flags &= ~HIT_NO_DAMAGE;
}

/**
 * @brief Contact: Player_ApplyContactDamage(attack, 0, 0, 0), remember the
 * entity hit and its room position (ENTITY_OWNER / ext.mudmanShot.ownerX / _Y)
 * and stick to it (MUDMAN_SHOT_STATE_STUCK).
 */
void MudmanShot_DamagePlayerOnContact(struct EwramData_EntityData *entity, struct EwramData_EntityData *attacker, u16 *hit)
{
    struct BgLayerState *background = &gEwramData->bgInfo[1];
    struct PlayerContactDamage effect;
    effect.attack = entity->attack;
    effect.attributes = 0;
    effect.unused = 0;
    effect.reaction = 0;
    effect.sourceX = entity->posX.whole;
    effect.sourceY = entity->posY.whole;
    Player_ApplyContactDamage(&effect);
    ENTITY_OWNER(entity) = attacker;
    entity->ext.mudmanShot.ownerX = attacker->posX.whole + background->xPos.whole;
    entity->ext.mudmanShot.ownerY = attacker->posY.whole + background->yPos.whole;
    entity->state = MUDMAN_SHOT_STATE_STUCK;
    entity->subState = 0;
    Anim_StartIndexed(entity, 6, 0, 0);
    Anim_Update(entity);
    entity->animDone = 0;
}

/**
 * @brief Spawn a mud piece at (x, y) moving with (vx, vy) under gravity, frame
 * 21 or 18 by direction, flipped vertically when moving down.
 */
void Mudman_SpawnPiece(struct EwramData_EntityData *parent, s32 x, s32 y, s32 vx, s32 vy)
{
    struct EwramData_EntityData *part = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, MudmanPiece_Update);
    if (part)
    {
        s32 graphics;
        part->posX.whole = x;
        part->posY.whole = y;
        part->velX.whole = vx;
        part->velY.whole = vy;
        part->accelY.whole = 0x2800;
        part->spriteLayer = parent->spriteLayer - 1;
        graphics = ObjGfx_Find(sMudmanGfx);
        Sprite_Attach(part, sMudmanSpriteSheet, graphics, parent->basePalette);
        if (vx > 0) part->animFrame = 21;
        else part->animFrame = 18;
        if (vy > 0) part->flipY = 1;
        else part->flipY = 0;
        part->scrollWithBg = 1;
        part->drawFunc = Sprite_DrawEntity;
        part->timer = 0;
    }
}

/**
 * @brief Mud piece update: fall and step the frame at 6 and 12 frames; delete
 * after 18 frames.
 */
void MudmanPiece_Update(struct EwramData_EntityData *entity)
{
    entity->timer++;
    EntityAccelerateAndMove(entity, 0x80000);
    if (entity->timer == 6) entity->animFrame++;
    if (entity->timer == 12) entity->animFrame++;
    if (entity->timer > 17) EntityDelete(entity);
}

/**
 * @brief 72608 | Give projectile the already loaded Mudman graphics (palette
 * of entity), animation 5; 0 when they are not loaded.
 */
u8 MudmanShot_LoadGraphics(struct EwramData_EntityData *entity, struct EwramData_EntityData *projectile)
{
    s32 gfx = ObjGfx_Find(sMudmanGfx);

    if (gfx < 0)
        return 0;
    Sprite_Attach(projectile, sMudmanSpriteSheet, gfx, entity->basePalette);
    Anim_StartIndexed(projectile, 5, 0, 1);
    Anim_Update(projectile);
    projectile->drawFunc = Sprite_DrawEntity;
    return 1;
}

/**
 * @brief 72658 | Hit: call Player_CalculateAttackPower on the damage value
 * (result unused) and go to MUDMAN_SHOT_STATE_SPLASH.
 */
void MudmanShot_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit)
{
    Player_CalculateAttackPower(hit[2]);
    entity->state = MUDMAN_SHOT_STATE_SPLASH;
    entity->subState = 0;
}

/* Mudman begins its spawn animation or the display-mode idle animation. */
void EnemyMudmanCreate(struct EwramData_EntityData *entity)
{
    if(!Mudman_LoadGraphics(entity))
    {
        EntityDelete(entity);
        return;
    }
    Anim_StartIndexed(entity,0,0,2);
    Anim_Update(entity);
    Enemy_ResetFromTemplate(entity);
    if (gEwramData->gameState.bestiaryPreview)
    {
        entity->state = MUDMAN_STATE_ANIM_ONLY;
        Anim_StartIndexed(entity,2,0,1);
        Anim_Update(entity);
    }
    else
    {
        Entity_EnableBoxes(entity,Mudman_DamagePlayerOnContact,Mudman_OnHit);
        Entity_SnapToGround(entity);
        entity->state=0;
    }
}

/**
 * @brief 726F0 | Same as LegionWalkingCorpse_LoadGraphics.
 */
u8 Mudman_LoadGraphics(struct EwramData_EntityData *entity)
{
    s32 gfx = ObjGfx_LoadResource(sMudmanGfx, 0);

    if (gfx < 0)
        return 0;
    entity->basePalette = ObjPalette_FindOrLoadVariant(sMudmanPalette, 0);
    Sprite_Attach(entity, sMudmanSpriteSheet, gfx, entity->basePalette);
    entity->drawFunc = Sprite_DrawEntity;
    return 1;
}

/**
 * @brief 7273C | Same as Enemy_DamagePlayerOnContact.
 */
void Mudman_DamagePlayerOnContact(struct EwramData_EntityData *entity)
{
    Entity_DamagePlayerOnContact(entity, 0, 0, 0);
}
