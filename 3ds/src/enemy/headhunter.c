/*
 * Headhunter (boss): body, transformation, waves, lightning, burst shots and the extending attack.
 */
#include "core.h"
#include "music.h"
#include "player_level.h"
#include "graphics.h"
#include "gameplay.h"
#include "entity_util.h"
#include "player_core.h"
#include "structs/ewram.h"
#include "sound.h"
#include "structs/main.h"
#include "syscalls.h"
#include "boss_defeat.h"
#include "enemy_common.h"
#include "entity_common.h"
#include "entity_motion.h"
#include "hitbox.h"
#include "math_anim.h"
#include "oam.h"
#include "obj_gfx.h"
#include "obj_palette.h"
#include "data/data_118B48.h"
#include "data/data_4F1444.h"
#include "damage_numbers.h"
#include "entity_hit.h"
#include "hit_shared_history.h"
#include "constants/songs.h"
#include "constants/hit_flags.h"
#include "constants/game_flags.h"

/* Headhunter (entity type 0x6A): update. */
void Headhunter_UpdateMovement(struct EwramData_EntityData *);
void Headhunter_UpdateAttack(struct EwramData_EntityData *);
void Headhunter_UpdateDeath(struct EwramData_EntityData *);
u8 Headhunter_LoadGraphics(struct EwramData_EntityData *);
void HeadhunterTransformationPart_Update(struct EwramData_EntityData *);
void Headhunter_DamagePlayerOnContact(struct EwramData_EntityData *);
void Headhunter_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit);

#define KIND(e) (*(s8 *)&e->ext.headhunterChild.kind)

void Headhunter_SpawnFallingPart(struct EwramData_EntityData *, s32, s32, s32);
void Headhunter_SpawnWaveBurst(struct EwramData_EntityData *, s32, s32, s32);
void Headhunter_SpawnLightningBurst(struct EwramData_EntityData *, s32, s32, s32);
void Headhunter_SpawnAttackFollower(struct EwramData_EntityData *, s32);
void Headhunter_SpawnBurstShot(struct EwramData_EntityData *, s32, s32, s32, s32);
void Headhunter_SpawnExtendingAttack(struct EwramData_EntityData *, s32, s32, s32);
s32 Headhunter_UpdateIntro(struct EwramData_EntityData *entity);
void HeadhunterTransformationArc_Update(struct EwramData_EntityData *entity);
void Headhunter_SpawnLightningBurstFlicker(struct EwramData_EntityData *, s32, s32);
void Headhunter_SpawnWave(struct EwramData_EntityData *, s32, s32, s32);
void Headhunter_SpawnLightningBolt(struct EwramData_EntityData *, s32, s32);
void Headhunter_SpawnOrbitingParticle(struct EwramData_EntityData *, struct EwramData_EntityData *, s32, s32, s32);
void HeadhunterFallingPart_Update(struct EwramData_EntityData *entity);
void HeadhunterWaveBurst_Update(struct EwramData_EntityData *entity);
void HeadhunterLightningBurst_Update(struct EwramData_EntityData *entity);
void HeadhunterLightningBurstFlicker_Update(struct EwramData_EntityData *);
void HeadhunterWave_DamagePlayerOnContact(struct EwramData_EntityData *);
void HeadhunterLightningImpact_DamagePlayerOnContact(struct EwramData_EntityData *);
void HeadhunterLightningImpactFlicker_Update(struct EwramData_EntityData *);
void HeadhunterWave_Update(struct EwramData_EntityData *entity);
void HeadhunterLightningBolt_Update(struct EwramData_EntityData *entity);
void Headhunter_SpawnLightningImpact(struct EwramData_EntityData *owner, struct EwramData_EntityData *source, s32 x, s32 y);
void HeadhunterLightningImpact_Update(struct EwramData_EntityData *entity);
void Headhunter_SpawnLightningImpactFlicker(struct EwramData_EntityData *owner, struct EwramData_EntityData *source, s32 x, s32 y);
void HeadhunterAttackFollower_Update(struct EwramData_EntityData *);
void HeadhunterBurstShot_DamagePlayerOnContact(struct EwramData_EntityData *);
void HeadhunterAttackTip_DamagePlayerOnContact(struct EwramData_EntityData *);
void HeadhunterAttackTip_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit);
void HeadhunterAttackSegment_DamagePlayerOnContact(struct EwramData_EntityData *);
void HeadhunterAttackSegment_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit);
void HeadhunterBurstShot_Update(struct EwramData_EntityData *entity);
void HeadhunterAttackTip_Update(struct EwramData_EntityData *head);
struct EwramData_EntityData *Headhunter_CreateAttackSegment(struct EwramData_EntityData *owner, struct EwramData_EntityData *parent, s32 index);
void HeadhunterAttackSegment_Update(struct EwramData_EntityData *segment);

/* States of Headhunter (entity->state), named after the update function the dispatcher calls. */
enum {
    HEADHUNTER_STATE_MOVEMENT = 0,
    HEADHUNTER_STATE_ATTACK = 1,
    HEADHUNTER_STATE_DEATH = 2,
    HEADHUNTER_STATE_ANIM_ONLY = 3,
};

/* entity->subState of Headhunter_UpdateMovement */
enum {
    HEADHUNTER_MOVE_INTRO = 0,
    HEADHUNTER_MOVE_FORM1_FLASH = 1,
    HEADHUNTER_MOVE_FORM1_START = 2,
    HEADHUNTER_MOVE_FORM1_WALK = 3,
    HEADHUNTER_MOVE_FORM1_LAND = 4,
    HEADHUNTER_MOVE_FORM1_PAUSE = 5,
    HEADHUNTER_MOVE_FORM2_CHANGE = 6,
    HEADHUNTER_MOVE_FORM2_FALL = 7,
    HEADHUNTER_MOVE_FORM2_WAIT = 8,
    HEADHUNTER_MOVE_FORM2_FLASH = 9,
    HEADHUNTER_MOVE_FORM2_START = 10,
    HEADHUNTER_MOVE_FORM2_RISE = 11,
    HEADHUNTER_MOVE_FORM2_HOVER = 12,
    HEADHUNTER_MOVE_FORM3_CHANGE = 20,
    HEADHUNTER_MOVE_FORM3_FALL = 21,
    HEADHUNTER_MOVE_FORM3_WAIT = 22,
    HEADHUNTER_MOVE_FORM3_FLASH = 23,
    HEADHUNTER_MOVE_FORM3_START = 24,
    HEADHUNTER_MOVE_FORM3_LAND = 25,
    HEADHUNTER_MOVE_FORM3_RUN = 26,
    HEADHUNTER_MOVE_FORM3_CROUCH = 27,
    HEADHUNTER_MOVE_JUMP_TO_CEILING = 28,
    HEADHUNTER_MOVE_CEILING_PAUSE = 29,
    HEADHUNTER_MOVE_CEILING_CHOOSE = 30,
    HEADHUNTER_MOVE_CEILING_WALK = 31,
    HEADHUNTER_MOVE_DROP_TO_FLOOR = 32,
    HEADHUNTER_MOVE_FLOOR_PAUSE = 33,
    HEADHUNTER_MOVE_FLOOR_CHOOSE = 40,
    HEADHUNTER_MOVE_FLOOR_WALK = 41,
    HEADHUNTER_MOVE_JUMP_TO_WALL = 42,
    HEADHUNTER_MOVE_WALL_PAUSE = 43,
    HEADHUNTER_MOVE_WALL_CHOOSE = 50,
    HEADHUNTER_MOVE_WALL_CLIMB = 51,
};

/* entity->subState of Headhunter_UpdateMovement */
enum {
    HEADHUNTER_ATTACK_JUMP_BACK = 0,
    HEADHUNTER_ATTACK_JUMP_BACK_AIR = 1,
    HEADHUNTER_ATTACK_HOVER = 10,
    HEADHUNTER_ATTACK_HOVER_WAVES = 11,
    HEADHUNTER_ATTACK_HOVER_WAVES_END = 12,
    HEADHUNTER_ATTACK_HOVER_LIGHTNING = 13,
    HEADHUNTER_ATTACK_HOVER_LIGHTNING_END = 14,
    HEADHUNTER_ATTACK_FLOOR = 20,
    HEADHUNTER_ATTACK_FLOOR_OPEN = 21,
    HEADHUNTER_ATTACK_FLOOR_BREATH = 22,
    HEADHUNTER_ATTACK_FLOOR_BREATH_END = 23,
    HEADHUNTER_ATTACK_FLOOR_HEAD = 24,
    HEADHUNTER_ATTACK_FLOOR_HEAD_END = 27,
    HEADHUNTER_ATTACK_CEILING = 30,
    HEADHUNTER_ATTACK_CEILING_OPEN = 31,
    HEADHUNTER_ATTACK_CEILING_BREATH = 32,
    HEADHUNTER_ATTACK_CEILING_BREATH_END = 33,
    HEADHUNTER_ATTACK_CEILING_HEAD = 34,
    HEADHUNTER_ATTACK_CEILING_HEAD_END = 37,
    HEADHUNTER_ATTACK_WALL = 40,
    HEADHUNTER_ATTACK_WALL_OPEN = 41,
    HEADHUNTER_ATTACK_WALL_BREATH = 42,
    HEADHUNTER_ATTACK_WALL_BREATH_END = 43,
    HEADHUNTER_ATTACK_WALL_HEAD = 44,
    HEADHUNTER_ATTACK_WALL_HEAD_END = 47,
};

/* entity->subState of HeadhunterAttackTip_Update */
enum {
    HEADHUNTER_TIP_WAIT = 0,
    HEADHUNTER_TIP_EXTEND = 1,
    HEADHUNTER_TIP_DECELERATE = 2,
    HEADHUNTER_TIP_RETRACT = 3,
    HEADHUNTER_TIP_END = 4,
    HEADHUNTER_TIP_DONE = 5,
};

/**
 * @brief Dispatch movement (0), attacks (1), defeat (2) and bestiary
 * animation (3). Bit 1 of flags overrides the animation frame;
 * HEADHUNTER_FLAG_NO_CONTACT disables contact checks. Defeat bypasses time-stop gating.
 */
void EnemyHeadhunterUpdate(struct EwramData_EntityData *entity)
{
    struct HitResult results[3]; /* only results[0] is written; the original reserved 48 bytes */
    struct SingleFrameAnimation animation = sHeadhunterFrameAnim;
    if (entity->state != HEADHUNTER_STATE_DEATH && Entity_IsInRect(entity, -16, 0, 272, 176))
        Player_TrackEntity(entity);
    *(s8 *)&entity->ext.headhunter.flags &= ~(HEADHUNTER_FLAG_NO_CONTACT | HEADHUNTER_FLAG_FORCED_FRAME);
    if (entity->state != HEADHUNTER_STATE_DEATH) Enemy_UpdateHitFlash(entity);
    if (Entity_IsTimeStopped(entity) && entity->state != HEADHUNTER_STATE_DEATH)
    {
        Hit_CheckWithPlayer(results, entity);
        return;
    }
    switch (entity->state)
    {
    case HEADHUNTER_STATE_MOVEMENT: Headhunter_UpdateMovement(entity); break;
    case HEADHUNTER_STATE_ATTACK: Headhunter_UpdateAttack(entity); break;
    case HEADHUNTER_STATE_DEATH: Headhunter_UpdateDeath(entity); break;
    case HEADHUNTER_STATE_ANIM_ONLY:
        Anim_Update(entity);
        return;
    }
    {
        u8 *initial = &entity->animFrame;
        u8 previous = *initial;
        s32 override = entity->ext.headhunter.flags & HEADHUNTER_FLAG_FORCED_FRAME;
        u8 *frame = initial;
        if (override)
        {
            Anim_Start(entity, (struct AnimScript *)&animation, 2, 1);
            animation.frame = entity->ext.headhunter.forcedFrame;
            Anim_Update(entity);
        }
        else Anim_Update(entity);
        if (previous != *frame) Entity_UpdateBoxes(entity);
    }
    if (entity->state != HEADHUNTER_STATE_DEATH && !(entity->ext.headhunter.flags & HEADHUNTER_FLAG_NO_CONTACT))
        Hit_CheckWithPlayer(results, entity);
}

/* Create the Headhunter (unless already defeated) with its three
 * transformation parts (HeadhunterTransformationPart_Update, kinds 2..0) at fixed room positions;
 * after the fight (bestiaryPreview) only the final defeated form is shown. */
void EnemyHeadhunterCreate(struct EwramData_EntityData *entity)
{
    struct BgLayerState *camera = &gEwramData->bgInfo[1];
    struct EwramData_EntityData *part;
    s32 kind;
    if (entity->spawnParam0 == 0 || gEwramData->gameState.bossRushMode != 0
        || !(gEwramData->gameState.bossEventFlags & BOSS_DEFEATED_HEADHUNTER))
    {
        if (Headhunter_LoadGraphics(entity))
        {
            Enemy_ResetFromTemplate(entity);
            if (gEwramData->gameState.bossRushMode) entity->attack += 20;
            if (gEwramData->gameState.bestiaryPreview)
            {
                entity->state = HEADHUNTER_STATE_ANIM_ONLY;
                Anim_StartIndexed(entity, 9, 2, 1);
                Anim_Update(entity);
                entity->basePalette = entity->ext.headhunter.palette2;
                entity->palette = entity->basePalette;
                return;
            }
            if (Anim_GetMaxBoxCount(entity) > 1)
                Hit_EnableContact(entity, 8, Headhunter_DamagePlayerOnContact, Headhunter_OnHit);
            else
                Hit_Enable(entity, 8, Headhunter_DamagePlayerOnContact, Headhunter_OnHit);
            Entity_UpdateBoxes(entity);
            Entity_SnapToGround(entity);
            for (kind = 2; kind >= 0; kind--)
            {
                s32 graphics;
                part = Entity_CreateObject(HeadhunterTransformationPart_Update);
                if (part == NULL) goto delete;
                part->spriteLayer = entity->spriteLayer + 1;
                graphics = entity->ext.headhunter.graphics;
                switch (kind)
                {
                case 0:
                    Sprite_Attach(part, sHeadhunterSpriteSheet, graphics, (s8)entity->ext.headhunter.palette0);
                    part->basePalette = entity->ext.headhunter.palette0;
                    Anim_Start(part, &sHeadhunterAnimScript0, 2, 1);
                    part->posX.part16.integer = 0xF0 - camera->xPos.part16.integer;
                    part->posY.part16.integer = 0x7C - camera->yPos.part16.integer;
                    break;
                case 1:
                    Sprite_Attach(part, sHeadhunterSpriteSheet, graphics, (s8)entity->ext.headhunter.palette1);
                    part->basePalette = entity->ext.headhunter.palette1;
                    Anim_Start(part, &sHeadhunterAnimScript1, 2, 1);
                    part->posX.part16.integer = 0x110 - camera->xPos.part16.integer;
                    part->posY.part16.integer = 0x80 - camera->yPos.part16.integer;
                    break;
                case 2:
                    Sprite_Attach(part, sHeadhunterSpriteSheet, graphics, (s8)entity->ext.headhunter.palette2);
                    part->basePalette = entity->ext.headhunter.palette2;
                    Anim_Start(part, &sHeadhunterAnimScript2, 2, 1);
                    part->posX.part16.integer = 0x100 - camera->xPos.part16.integer;
                    part->posY.part16.integer = 0x60 - camera->yPos.part16.integer;
                    break;
                }
                part->enemyId = entity->enemyId;
                part->scrollWithBg = 1;
                part->drawFunc = Sprite_DrawEntity;
                part->flipX = entity->flipX;
                ENTITY_OWNER(part) = entity;
                KIND(part) = kind;
                Anim_Update(part);
            }
            entity->state = HEADHUNTER_STATE_MOVEMENT;
            Anim_StartIndexed(entity, 0x17, 2, 1);
            Anim_Update(entity);
            Player_SetSelectedTarget(entity);
            { register u32 *flags asm("r2") = &gEwramData->gameState.stateFlags; /* FAKEMATCH: pinned register */
              u32 value = *flags;
              value |= 2;
              *flags = value; }
            Music_SetCurrent(MUS_CONFRONTATION);
            return;
        }
    }
delete:
    EntityDelete(entity);
}

/* Headhunter AI (81EBC), intro (82EA0), attack states (82FFC) and defeat
 * sequence (83860). */

#define FLAGS_S8(e) (*(s8 *)&e->ext.headhunter.flags)
#define FLASH(e)                                                          \
    if (Entity_GetVisibilityPattern((e)->timer)) (e)->palette = 4;                   \
    else (e)->palette = (e)->basePalette;
#define IN_BOX(e, dx, dy, w, h) \
    Target_IsInRect((s16)((e)->posX.part16.integer - (dx)), (s16)((e)->posY.part16.integer - (dy)), (s16)((w)), (s16)((h)))

/**
 * @brief Headhunter AI (state subState, timers stage/timer): 0-1 intro and
 * first form, 2-12 jumping first form and hovering second form, 20-25
 * transformation into the third form, 26-33 / 40-43 / 50-51 walking, leaping
 * and wall-clinging third form. Choices switch to the attack states of
 * Headhunter_UpdateAttack (state = 1). HEADHUNTER_FLAG_NO_CONTACT disables
 * contact damage, HEADHUNTER_FLAG_FORCED_FRAME shows ext.headhunter.forcedFrame,
 * HEADHUNTER_FLAG_SWAY_X / _Y are the hover directions.
 */
void Headhunter_UpdateMovement(struct EwramData_EntityData *entity)
{
    struct BgLayerState *camera = &gEwramData->bgInfo[1];
    s32 r;
    switch (entity->subState)
    {
    case HEADHUNTER_MOVE_INTRO:
        if (!Headhunter_UpdateIntro(entity)) break;
        entity->subState++;
        entity->stage = 0;
        entity->ext.headhunter.formPhase = 1;
        entity->timer = 100;
        Anim_StartIndexed(entity, 0x18, 2, 0);
        break;
    case HEADHUNTER_MOVE_FORM1_FLASH:
        if (entity->stage == 0)
        {
            if (entity->timer != 0)
            {
                entity->timer--;
                FLASH(entity);
                if (entity->timer == 0) entity->stage++;
            }
        }
        else entity->palette = 4;
        entity->ext.headhunter.flags |= HEADHUNTER_FLAG_NO_CONTACT;
        if (entity->animScriptIndex != 0x18) break;
        if (!entity->animDone) break;
        Anim_StartIndexed(entity, 0, 2, 0);
        break;
    case HEADHUNTER_MOVE_FORM1_START:
        if (entity->stage == 1)
        {
            entity->palette = entity->basePalette;
            entity->subState++;
        }
        if (entity->timer++ > 27)
        {
            entity->subState++;
            entity->timer = 60;
        }
        break;
    case HEADHUNTER_MOVE_FORM1_WALK:
        if (entity->timer++ > 59)
        {
            s32 found;
            entity->flipX = Entity_IsTargetRight(entity);
            entity->timer = 0;
            entity->stage = 0;
            entity->accelX.whole = 0;
            entity->velY.whole = Q16(1);
            entity->accelY.whole = 0x2800;
            if (entity->flipX) entity->velX.whole = Q16(0.375);
            else entity->velX.whole = -Q16(0.375);
            found = IN_BOX(entity, 8, 40, 16, 80);
            if (!found && IN_BOX(entity, 40, 40, 80, 80))
            {
                entity->state = HEADHUNTER_STATE_ATTACK;
                entity->subState = found;
                entity->stage = found;
                entity->timer = found;
                break;
            }
        }
        if (entity->animScriptIndex == 1 && IN_BOX(entity, 60, 40, 120, 80))
        {
            entity->subState++;
            entity->timer = 0;
            entity->animFlags |= ANIM_FLAG_PAUSED;
            break;
        }
        if (entity->stage == 0)
        {
            if (*(s8 *)&entity->ext.headhunter.hitReact || IN_BOX(entity, 30, 40, 60, 80))
            {
                entity->stage = 1;
                entity->ext.headhunter.hitReact = 0;
                entity->flipX = Entity_IsTargetRight(entity);
                entity->timer = 0;
                entity->accelX.whole = 0;
                entity->velY.whole = Q16(1);
                entity->accelY.whole = 0x2800;
                if (entity->flipX) entity->velX.whole = -Q16(0.5);
                else entity->velX.whole = Q16(0.5);
            }
        }
        Entity_MoveWithCollisionDefault(entity, 0x40000, -0x200000);
        break;
    case HEADHUNTER_MOVE_FORM1_LAND:
        if (entity->timer++ > 17)
        {
            Anim_StartIndexed(entity, 2, 2, 1);
            entity->timer = 0;
            entity->subState++;
        }
        break;
    case HEADHUNTER_MOVE_FORM1_PAUSE:
        if (entity->timer++ > 7)
        {
            entity->subState = HEADHUNTER_MOVE_FORM1_WALK;
            entity->timer = 60;
        }
        break;
    case HEADHUNTER_MOVE_FORM2_CHANGE:
        entity->ext.headhunter.flags |= HEADHUNTER_FLAG_NO_CONTACT;
        entity->subState++;
        break;
    case HEADHUNTER_MOVE_FORM2_FALL:
        entity->ext.headhunter.flags |= HEADHUNTER_FLAG_NO_CONTACT;
        entity->timer = 0;
        entity->stage = 0;
        break;
    case HEADHUNTER_MOVE_FORM2_WAIT:
        entity->ext.headhunter.flags |= HEADHUNTER_FLAG_NO_CONTACT;
        entity->stage = 0;
        if (entity->timer++ > 27)
        {
            entity->subState++;
            entity->timer = 0;
            Anim_StartIndexed(entity, 0x1A, 2, 0);
        }
        break;
    case HEADHUNTER_MOVE_FORM2_FLASH:
        entity->ext.headhunter.flags |= HEADHUNTER_FLAG_NO_CONTACT;
        entity->ext.headhunter.formPhase = 2;
        if (entity->stage == 0)
        {
            if (entity->timer++ > 19)
            {
                entity->stage++;
                entity->timer = 90;
                PlaySong(0x1CF);
            }
        }
        else if (entity->stage == 1)
        {
            if (entity->timer != 0)
            {
                entity->timer--;
                FLASH(entity);
                if (entity->timer == 0) entity->stage++;
            }
        }
        else entity->palette = 4;
        break;
    case HEADHUNTER_MOVE_FORM2_START:
        entity->accelX.whole = 0;
        entity->velX.whole = 0;
        entity->velY.whole = 0;
        entity->accelY.whole = -0x1000;
        entity->flipX = Entity_IsTargetRight(entity);
        if (entity->flipX) entity->ext.headhunter.flags |= HEADHUNTER_FLAG_SWAY_X;
        else FLAGS_S8(entity) &= ~HEADHUNTER_FLAG_SWAY_X;
        entity->subState++;
        entity->palette = entity->basePalette;
    case HEADHUNTER_MOVE_FORM2_RISE:
        EntityAccelerateAndMove(entity, 0x10000);
        if (entity->posY.whole + camera->yPos.whole <= 0x6FFFFF)
        {
            entity->subState++;
            Anim_StartIndexed(entity, 6, 2, 1);
        }
        break;
    case HEADHUNTER_MOVE_FORM2_HOVER:
    {
        s32 x; /* shared by both branches (register allocation) */
        entity->flipX = Entity_IsTargetRight(entity);
        if ((s8)--entity->timer <= 0)
        {
            if (!(RandomNumberGenerator() & 1))
            {
                entity->state = HEADHUNTER_STATE_ATTACK;
                entity->subState = HEADHUNTER_ATTACK_HOVER;
                break;
            }
            entity->timer = RandomNumberGenerator() % 30 + 60;
        }
        if (entity->ext.headhunter.flags & HEADHUNTER_FLAG_SWAY_Y)
        {
            if (entity->posY.whole + camera->yPos.whole <= 0x71FFFF)
                entity->accelY.whole = 0xC00;
            else
            {
                entity->accelY.whole = -0xC00;
                FLAGS_S8(entity) &= ~HEADHUNTER_FLAG_SWAY_Y;
            }
        }
        else
        {
            if (entity->posY.whole + camera->yPos.whole > 0x6E0000)
                entity->accelY.whole = -0xC00;
            else
            {
                entity->accelY.whole = 0xC00;
                entity->ext.headhunter.flags |= HEADHUNTER_FLAG_SWAY_Y;
            }
        }
        if (entity->ext.headhunter.flags & HEADHUNTER_FLAG_SWAY_X)
        {
            s32 posX = entity->posX.whole;
            x = posX + camera->xPos.whole;
            if (x <= 0xBFFFFF)
                FLAGS_S8(entity) &= ~HEADHUNTER_FLAG_SWAY_X;
            else if (gEwramData->playerState.player->posX.whole - posX > 0x300000)
            {
                if (x > 0x13FFFFF) entity->accelX.whole = -0x600;
                else entity->accelX.whole = 0x600;
            }
            else
                entity->accelX.whole = -0x600;
        }
        else
        {
            s32 posX = entity->posX.whole;
            x = posX + camera->xPos.whole;
            if (x > 0x1400000)
                entity->ext.headhunter.flags |= HEADHUNTER_FLAG_SWAY_X;
            else if (gEwramData->playerState.player->posX.whole - posX < -0x300000 && x > 0xC00000)
                entity->accelX.whole = -0x600;
            else
                entity->accelX.whole = 0x600;
        }
        EntityAccelerateAndMove(entity, 0x18000);
        break;
    }
    case HEADHUNTER_MOVE_FORM3_CHANGE:
        entity->ext.headhunter.flags |= HEADHUNTER_FLAG_NO_CONTACT;
        entity->velX.whole = 0;
        entity->accelX.whole = 0;
        entity->velY.whole = 0;
        entity->accelY.whole = Q16(0.125);
        if (entity->posX.whole + camera->xPos.whole <= 0x67FFFF) entity->velX.whole = Q16(0.25);
        if (entity->posX.whole + camera->xPos.whole > 0x1970000) entity->velX.whole = -Q16(0.25);
        entity->subState++;
        entity->stage = 0;
        break;
    case HEADHUNTER_MOVE_FORM3_FALL:
        entity->ext.headhunter.flags |= HEADHUNTER_FLAG_NO_CONTACT;
        entity->timer = 0;
        EntityAccelerateAndMove(entity, 0x60000);
        if (entity->posY.whole + camera->yPos.whole <= 0xB3FFFF) break;
        entity->velX.whole = 0;
        entity->accelX.whole = 0;
        entity->velY.whole = 0;
        entity->accelY.whole = 0;
        entity->posY.whole = 0xC00000 - camera->yPos.whole;
        if (entity->stage != 0) break;
        entity->stage++;
        Anim_StartIndexed(entity, 0x1B, 2, 0);
        Headhunter_SpawnFallingPart(entity, entity->flipX ? 0xB0000 : -0xB0000, -0x1D0000, 1);
        break;
    case HEADHUNTER_MOVE_FORM3_WAIT:
        entity->ext.headhunter.flags |= HEADHUNTER_FLAG_NO_CONTACT;
        entity->stage = 0;
        if (entity->animScriptIndex == 0x1B && entity->animDone)
            Anim_StartIndexed(entity, 0x1C, 2, 0);
        if (entity->timer++ > 27)
        {
            entity->subState++;
            entity->stage = 0;
            entity->timer = 120;
            entity->ext.headhunter.formPhase = 3;
        }
        break;
    case HEADHUNTER_MOVE_FORM3_FLASH:
        entity->ext.headhunter.flags |= HEADHUNTER_FLAG_NO_CONTACT;
        if (entity->stage == 0)
        {
            if (entity->timer != 0)
            {
                entity->timer--;
                FLASH(entity);
                if (entity->timer == 0) entity->stage++;
            }
        }
        else entity->palette = 4;
        break;
    case HEADHUNTER_MOVE_FORM3_START:
        entity->accelX.whole = 0;
        entity->velX.whole = 0;
        entity->velY.whole = Q16(1);
        entity->accelY.whole = 0x1000;
        entity->palette = entity->basePalette;
        entity->flipX = Entity_IsTargetRight(entity);
        if (entity->flipX) entity->ext.headhunter.flags |= HEADHUNTER_FLAG_SWAY_X;
        else FLAGS_S8(entity) &= ~HEADHUNTER_FLAG_SWAY_X;
        entity->subState++;
        entity->timer = 0;
        PlaySong(0x72);
    case HEADHUNTER_MOVE_FORM3_LAND:
        entity->flipX = Entity_IsTargetRight(entity);
        Entity_MoveWithCollisionDefault(entity, 0x40000, -0x200000);
        if (entity->timer++ > 19)
        {
            entity->subState++;
            Anim_StartIndexed(entity, 10, 2, 1);
            entity->timer = 0;
        }
        break;
    case HEADHUNTER_MOVE_FORM3_RUN:
        entity->flipX = Entity_IsTargetRight(entity);
        entity->velX.whole = entity->flipX ? Q16(1) : -Q16(1);
        Entity_MoveWithCollisionDefault(entity, 0x40000, -0x200000);
        if (++entity->timer > 19 && IN_BOX(entity, 60, 150, 120, 150))
        {
            entity->subState++;
            Anim_StartIndexed(entity, 11, 2, 0);
            entity->timer = 0;
            entity->velX.whole = 0;
        }
        else if (entity->timer > 119)
        {
            entity->subState++;
            Anim_StartIndexed(entity, 11, 2, 0);
            entity->timer = 0;
            entity->velX.whole = 0;
        }
        break;
    case HEADHUNTER_MOVE_FORM3_CROUCH:
        Entity_MoveWithCollisionDefault(entity, 0x40000, -0x200000);
        if (entity->timer++ > 29)
        {
            entity->subState++;
            entity->timer = 0;
            entity->ext.headhunter.flags |= HEADHUNTER_FLAG_FORCED_FRAME;
            entity->ext.headhunter.forcedFrame = 0x39;
            entity->accelX.whole = 0;
            entity->velX.whole = 0;
            entity->velY.whole = -Q16(5);
            entity->accelY.whole = 0x1000;
        }
        break;
    case HEADHUNTER_MOVE_JUMP_TO_CEILING:
        entity->ext.headhunter.flags |= HEADHUNTER_FLAG_FORCED_FRAME;
        entity->ext.headhunter.forcedFrame = 0x39;
        r = Entity_MoveWithCollisionDefault(entity, 0x40000, -0x380000);
        if (r & 8)
        {
            Anim_StartIndexed(entity, 14, 2, 0);
            FLAGS_S8(entity) &= ~HEADHUNTER_FLAG_FORCED_FRAME;
            entity->posY.whole = 0x400000 - camera->yPos.whole;
            entity->subState++;
            entity->flipY = 1;
            entity->timer = 20;
            PlaySong(0x12F);
        }
        break;
    case HEADHUNTER_MOVE_CEILING_PAUSE:
        if ((s8)--entity->timer <= 0) entity->subState = HEADHUNTER_MOVE_CEILING_CHOOSE;
        break;
    case HEADHUNTER_MOVE_CEILING_CHOOSE:
        entity->flipX = Entity_IsTargetRight(entity);
        r = RandomNumberGenerator() % 7;
        if (r <= 2)
        {
            Anim_StartIndexed(entity, 12, 2, 1);
            entity->subState = HEADHUNTER_MOVE_CEILING_WALK;
            entity->accelX.whole = 0;
            entity->velY.whole = 0;
            entity->accelY.whole = 0;
            entity->velX.whole = entity->flipX ? Q16(2) : -Q16(2);
            entity->timer = 20;
        }
        else if (r == 3)
        {
            entity->subState = HEADHUNTER_MOVE_CEILING_PAUSE;
            entity->timer = 30;
            Anim_StartIndexed(entity, 14, 2, 0);
        }
        else if (r == 4)
        {
            entity->subState = HEADHUNTER_MOVE_DROP_TO_FLOOR;
            entity->stage = 0;
            entity->accelX.whole = 0;
            entity->velX.whole = 0;
            entity->velY.whole = Q16(1);
            entity->accelY.whole = Q16(0.125);
        }
        else
        {
            entity->state = HEADHUNTER_STATE_ATTACK;
            entity->subState = HEADHUNTER_ATTACK_CEILING;
            entity->timer = 0;
        }
        break;
    case HEADHUNTER_MOVE_CEILING_WALK:
    {
        s32 x;
        EntityMoveX(entity);
        x = entity->posX.whole + camera->xPos.whole;
        if (x <= 0x66FFFF)
        {
            entity->posX.whole = 0x670000 - camera->xPos.whole;
            entity->subState = HEADHUNTER_MOVE_CEILING_CHOOSE;
        }
        else if (x > 0x1980000)
        {
            entity->posX.whole = 0x1980000 - camera->xPos.whole;
            entity->subState = HEADHUNTER_MOVE_CEILING_CHOOSE;
        }
        else if ((s8)--entity->timer <= 0)
            entity->subState = HEADHUNTER_MOVE_CEILING_CHOOSE;
        break;
    }
    case HEADHUNTER_MOVE_DROP_TO_FLOOR:
        entity->ext.headhunter.flags |= HEADHUNTER_FLAG_FORCED_FRAME;
        if (entity->posY.whole + camera->yPos.whole <= 0x600000)
            entity->ext.headhunter.forcedFrame = 0x3B;
        else
        {
            entity->ext.headhunter.forcedFrame = 0x39;
            if (entity->stage == 0)
            {
                entity->stage++;
                entity->flipY = 0;
                entity->posY.whole += 0x180000;
            }
        }
        EntityAccelerateAndMove(entity, 0x60000);
        if (entity->posY.whole + camera->yPos.whole <= 0xBEFFFF) break;
        entity->posY.whole = 0xBF0000 - camera->yPos.whole;
        entity->subState++;
        entity->stage = 0;
        entity->timer = 14;
        Effect_SpawnRisingParticleInBox(entity->posX.whole, entity->posY.whole, 0x200000, 0, entity->spriteLayer - 1, 1);
        Effect_SpawnRisingParticleInBox(entity->posX.whole, entity->posY.whole, 0x200000, 0, entity->spriteLayer - 1, 1);
        PlaySong(0x12F);
        break;
    case HEADHUNTER_MOVE_FLOOR_PAUSE:
        entity->ext.headhunter.flags |= HEADHUNTER_FLAG_FORCED_FRAME;
        entity->ext.headhunter.forcedFrame = 0x3B;
        if ((s8)--entity->timer <= 0) entity->subState = HEADHUNTER_MOVE_FLOOR_CHOOSE;
        break;
    case HEADHUNTER_MOVE_FLOOR_CHOOSE:
        entity->flipX = Entity_IsTargetRight(entity);
        r = RandomNumberGenerator() & 7;
        if (r <= 2)
        {
            s32 side = RandomNumberGenerator() % 3;
            if (side == 0)
            {
                s32 x = entity->posX.whole + camera->xPos.whole;
                if (x <= 0xC6FFFF)
                {
                    entity->subState = HEADHUNTER_MOVE_JUMP_TO_WALL;
                    entity->accelX.whole = 0;
                    entity->flipX = 0;
                    entity->velX.whole = -Q16(3);
                    entity->velY.whole = -Q16(4);
                    entity->accelY.whole = Q16(0.125);
                    entity->ext.headhunter.flags |= HEADHUNTER_FLAG_FORCED_FRAME;
                    entity->ext.headhunter.forcedFrame = 0x3A;
                    break;
                }
                if (x > 0x1380000)
                {
                    entity->subState = HEADHUNTER_MOVE_JUMP_TO_WALL;
                    entity->accelX.whole = 0;
                    entity->flipX = 1;
                    entity->velX.whole = entity->flipX ? Q16(3) : -Q16(3);
                    entity->velY.whole = -Q16(4);
                    entity->accelY.whole = Q16(0.125);
                    entity->ext.headhunter.flags |= HEADHUNTER_FLAG_FORCED_FRAME;
                    entity->ext.headhunter.forcedFrame = 0x3A;
                    break;
                }
            }
            Anim_StartIndexed(entity, 12, 2, 1);
            entity->subState = HEADHUNTER_MOVE_FLOOR_WALK;
            entity->flipX = Entity_IsTargetRight(entity);
            entity->accelX.whole = 0;
            entity->velY.whole = 0;
            entity->accelY.whole = 0;
            entity->velX.whole = entity->flipX ? Q16(2) : -Q16(2);
            entity->timer = 16;
        }
        else if (r == 3 || r == 4)
        {
            entity->subState = HEADHUNTER_MOVE_FLOOR_PAUSE;
            entity->timer = 30;
            Anim_StartIndexed(entity, 14, 2, 0);
        }
        else if (r == 5)
        {
            entity->subState = HEADHUNTER_MOVE_JUMP_TO_CEILING;
            entity->timer = 0;
            entity->accelX.whole = 0;
            entity->velX.whole = 0;
            entity->velY.whole = -Q16(5);
            entity->accelY.whole = 0x1000;
            entity->ext.headhunter.flags |= HEADHUNTER_FLAG_FORCED_FRAME;
            entity->ext.headhunter.forcedFrame = 0x39;
        }
        else
        {
            entity->state = HEADHUNTER_STATE_ATTACK;
            entity->subState = HEADHUNTER_ATTACK_FLOOR;
            entity->timer = 0;
            entity->ext.headhunter.flags |= HEADHUNTER_FLAG_FORCED_FRAME;
            entity->ext.headhunter.forcedFrame = 0x3B;
        }
        break;
    case HEADHUNTER_MOVE_FLOOR_WALK:
    {
        s32 x;
        EntityMoveX(entity);
        x = entity->posX.whole + camera->xPos.whole;
        if (x <= 0x66FFFF)
        {
            entity->posX.whole = 0x670000 - camera->xPos.whole;
            entity->subState = HEADHUNTER_MOVE_FLOOR_CHOOSE;
        }
        else if (x > 0x1980000)
        {
            entity->posX.whole = 0x1980000 - camera->xPos.whole;
            entity->subState = HEADHUNTER_MOVE_FLOOR_CHOOSE;
        }
        else if ((s8)--entity->timer <= 0)
            entity->subState = HEADHUNTER_MOVE_FLOOR_CHOOSE;
        break;
    }
    case HEADHUNTER_MOVE_JUMP_TO_WALL:
    {
        s32 y;
        entity->ext.headhunter.flags |= HEADHUNTER_FLAG_FORCED_FRAME;
        entity->ext.headhunter.forcedFrame = 0x3A;
        EntityAccelerateAndMove(entity, 0x60000);
        y = entity->posY.whole + camera->yPos.whole;
        if (y > 0xBEFFFF)
        {
            entity->posY.whole = 0xBF0000 - camera->yPos.whole;
            entity->subState = HEADHUNTER_MOVE_FLOOR_PAUSE;
            entity->stage = 0;
            entity->timer = 14;
            Effect_SpawnRisingParticleInBox(entity->posX.whole, entity->posY.whole, 0x200000, 0, entity->spriteLayer - 1, 1);
            Effect_SpawnRisingParticleInBox(entity->posX.whole, entity->posY.whole, 0x200000, 0, entity->spriteLayer - 1, 1);
            PlaySong(0x12F);
        }
        else if (y <= 0x4F0000)
        {
            entity->posY.whole = 0x400000 - camera->yPos.whole;
            Anim_StartIndexed(entity, 14, 2, 0);
            FLAGS_S8(entity) &= ~HEADHUNTER_FLAG_FORCED_FRAME;
            entity->subState = HEADHUNTER_MOVE_CEILING_PAUSE;
            entity->flipY = 1;
            entity->timer = 20;
            PlaySong(0x12F);
        }
        else
        {
            s32 x = entity->posX.whole + camera->xPos.whole;
            if (x <= 0x68FFFF)
            {
                entity->posX.whole = 0x630000 - camera->xPos.whole;
                entity->subState++;
                entity->timer = 20;
                entity->ext.headhunter.flags |= HEADHUNTER_FLAG_FORCED_FRAME;
                entity->ext.headhunter.forcedFrame = 0x45;
                PlaySong(0x12F);
            }
            else if (x > 0x1960000)
            {
                entity->posX.whole = 0x19C0000 - camera->xPos.whole;
                entity->subState++;
                entity->timer = 20;
                entity->ext.headhunter.flags |= HEADHUNTER_FLAG_FORCED_FRAME;
                entity->ext.headhunter.forcedFrame = 0x45;
                PlaySong(0x12F);
            }
        }
        break;
    }
    case HEADHUNTER_MOVE_WALL_PAUSE:
        entity->ext.headhunter.flags |= HEADHUNTER_FLAG_FORCED_FRAME;
        entity->ext.headhunter.forcedFrame = 0x45;
        if ((s8)--entity->timer <= 0) entity->subState = HEADHUNTER_MOVE_WALL_CHOOSE;
        break;
    case HEADHUNTER_MOVE_WALL_CHOOSE:
        entity->ext.headhunter.flags |= HEADHUNTER_FLAG_FORCED_FRAME;
        entity->ext.headhunter.forcedFrame = 0x45;
        r = RandomNumberGenerator() % 7;
        if (r <= 2)
        {
            Anim_StartIndexed(entity, 0x11, 2, 1);
            FLAGS_S8(entity) &= ~HEADHUNTER_FLAG_FORCED_FRAME;
            entity->subState = HEADHUNTER_MOVE_WALL_CLIMB;
            entity->accelX.whole = 0;
            entity->velX.whole = 0;
            entity->accelY.whole = 0;
            if (entity->posY.whole + camera->yPos.whole > 0x980000) entity->velY.whole = -Q16(1);
            else entity->velY.whole = Q16(1);
            entity->timer = 20;
        }
        else if (r == 3)
        {
            entity->subState = HEADHUNTER_MOVE_WALL_PAUSE;
            entity->timer = 30;
            entity->ext.headhunter.flags |= HEADHUNTER_FLAG_FORCED_FRAME;
            entity->ext.headhunter.forcedFrame = 0x45;
        }
        else if (r == 4)
        {
            if (entity->flipX) entity->posX.whole -= 0x50000;
            else entity->posX.whole += 0x50000;
            entity->flipX ^= 1;
            entity->accelX.whole = 0;
            entity->velX.whole = entity->flipX ? Q16(3) : -Q16(3);
            entity->velY.whole = -Q16(3.5);
            entity->accelY.whole = Q16(0.125);
            entity->subState = HEADHUNTER_MOVE_JUMP_TO_WALL;
            entity->ext.headhunter.flags |= HEADHUNTER_FLAG_FORCED_FRAME;
            entity->ext.headhunter.forcedFrame = 0x3A;
        }
        else
        {
            entity->state = HEADHUNTER_STATE_ATTACK;
            entity->subState = HEADHUNTER_ATTACK_WALL;
            entity->timer = 0;
            entity->ext.headhunter.flags |= HEADHUNTER_FLAG_FORCED_FRAME;
            entity->ext.headhunter.forcedFrame = 0x45;
        }
        break;
    case HEADHUNTER_MOVE_WALL_CLIMB:
    {
        s32 y;
        EntityMoveY(entity);
        y = entity->posY.whole + camera->yPos.whole;
        if (y <= 0x67FFFF)
        {
            entity->posY.whole = 0x680000 - camera->yPos.whole;
            entity->subState = HEADHUNTER_MOVE_WALL_CHOOSE;
        }
        else if (y > 0xBF0000)
        {
            entity->posY.whole = 0xBF0000 - camera->yPos.whole;
            entity->subState = HEADHUNTER_MOVE_WALL_CHOOSE;
        }
        else if ((s8)--entity->timer <= 0)
            entity->subState = HEADHUNTER_MOVE_WALL_CHOOSE;
        break;
    }
    }
}

/**
 * @brief Boss intro: after 8 frames lock the room (STATE_EVENT_RUNNING and STATE_BOSS_FIGHT, HUD
 * flag startPauseEnabled off), walk the player to within 0x30 px of x 0x100
 * (only when spawnParam0 is set), wait a second, play the intro voice and hand
 * back control. Returns 1 when the intro is over.
 */
s32 Headhunter_UpdateIntro(struct EwramData_EntityData *entity)
{
    struct BgLayerState *camera = &gEwramData->bgInfo[1];
    switch (entity->ext.headhunter.introStep)
    {
    case 0:
        if (entity->timer++ > 7)
        {
            entity->ext.headhunter.introStep++;
            entity->timer = 0;
        }
        break;
    case 1:
        if (!(gEwramData->gameState.stateFlags & STATE_EVENT_RUNNING))
        {
            entity->ext.headhunter.introStep++;
            gEwramData->gameState.stateFlags |= STATE_EVENT_RUNNING;
            gEwramData->startPauseEnabled = 0;
            gEwramData->gameState.stateFlags |= STATE_BOSS_FIGHT;
        }
        break;
    case 2:
        if (entity->spawnParam0 == 0)
            entity->ext.headhunter.introStep++;
        else
        {
            s32 x = gEwramData->playerState.player->posX.whole + camera->xPos.whole;
            s32 distance = 0x1000000 - x;
            u16 input;
            if (distance < 0) distance = -distance;
            if (distance <= 0x2FFFFF)
            {
                entity->ext.headhunter.introStep++;
                entity->timer = 0;
                input = 0;
            }
            else
                input = x <= 0xFFFFFF ? 0x10 : 0x20;
            SetPlayerInput(2, input);
        }
        break;
    case 3:
        if (entity->timer++ > 59)
        {
            entity->ext.headhunter.introStep++;
            entity->timer = 0;
            PlaySong(0x1CE);
        }
        SetPlayerInput(2, 0);
        break;
    case 4:
        gEwramData->gameState.stateFlags &= ~STATE_EVENT_RUNNING;
        gEwramData->startPauseEnabled = 1;
        return 1;
    }
    return 0;
}

#define PIXEL_DIFF(a, b) ((a) - (b) < 0 ? -(((b) - (a)) >> 16) : ((a) - (b)) >> 16)

/**
 * @brief Attacks of the Headhunter (state subState, timer): 0-1 jump
 * back, 10-14 affine bursts launching waves (Headhunter_SpawnWaveBurst) or
 * lightning (Headhunter_SpawnLightningBurst), 20-27 / 30-37 / 40-47 three
 * shooting forms: a spread of shots (Headhunter_SpawnBurstShot, aimed at the
 * player in 30s and 40s) or one big shot (Headhunter_SpawnExtendingAttack).
 * Each ends in AI state HEADHUNTER_STATE_MOVEMENT with the next step.
 */
void Headhunter_UpdateAttack(struct EwramData_EntityData *entity)
{
    s32 x, y, vx, vy;
    s32 angle;
    switch (entity->subState)
    {
    case HEADHUNTER_ATTACK_JUMP_BACK:
        entity->flipX = Entity_IsTargetRight(entity);
        Anim_StartIndexed(entity, 3, 2, 0);
        entity->subState++;
        entity->velX.whole = 0;
    case HEADHUNTER_ATTACK_JUMP_BACK_AIR:
        if (entity->animStep == 2 && entity->animTimer == 0)
        {
            entity->accelX.whole = 0;
            entity->velY.whole = Q16(1);
            entity->accelY.whole = 0x2800;
            if (entity->flipX) entity->velX.whole = Q16(1.5);
            else entity->velX.whole = -Q16(1.5);
            PlaySong(SE_SWING);
        }
        if (entity->animStep == 4 && entity->animTimer == 0)
            entity->velX.whole = 0;
        EntityDampVelocityX(entity, 16);
        Entity_MoveWithCollisionDefault(entity, 0x40000, -0x200000);
        if (entity->animDone || *(s8 *)&entity->ext.headhunter.hitReact)
        {
            entity->state = HEADHUNTER_STATE_MOVEMENT;
            entity->subState = HEADHUNTER_MOVE_FORM1_WALK;
            entity->timer = 60;
            Anim_StartIndexed(entity, 2, 2, 1);
        }
        break;
    case HEADHUNTER_ATTACK_HOVER:
        if (RandomNumberGenerator() % 100 < 50)
        {
            Anim_StartIndexed(entity, 7, 2, 0);
            entity->subState++;
            entity->accelX.whole = 0;
            entity->accelY.whole = 0;
        }
        else
        {
            Anim_StartIndexed(entity, 7, 2, 0);
            entity->subState = HEADHUNTER_ATTACK_HOVER_LIGHTNING;
            entity->accelX.whole = 0;
            entity->accelY.whole = 0;
        }
    case HEADHUNTER_ATTACK_HOVER_WAVES:
        EntityDampVelocityX(entity, 8);
        EntityDampVelocityY(entity, 8);
        EntityAccelerateAndMove(entity, 0x18000);
        if (entity->animStep > 3)
        {
            Headhunter_SpawnWaveBurst(entity, 0, 0, 0);
            Headhunter_SpawnWaveBurst(entity, 0, 0, 1);
            Headhunter_SpawnWaveBurst(entity, 0, 0, 2);
            Headhunter_SpawnWaveBurst(entity, 0, 0, 3);
            Headhunter_SpawnAttackFollower(entity, 0x65);
            entity->subState++;
            entity->timer = 0;
            PlaySong(0x1D1);
        }
        break;
    case HEADHUNTER_ATTACK_HOVER_LIGHTNING:
        EntityDampVelocityX(entity, 8);
        EntityDampVelocityY(entity, 8);
        EntityAccelerateAndMove(entity, 0x18000);
        if (entity->animStep > 3)
        {
            Headhunter_SpawnLightningBurst(entity, 0, 0, 0);
            Headhunter_SpawnLightningBurst(entity, 0, 0, 1);
            Headhunter_SpawnLightningBurst(entity, 0, 0, 2);
            Headhunter_SpawnLightningBurst(entity, 0, 0, 3);
            Headhunter_SpawnAttackFollower(entity, 0x65);
            entity->subState++;
            entity->timer = 0;
            PlaySong(0x1D0);
        }
        break;
    case HEADHUNTER_ATTACK_HOVER_WAVES_END:
    case HEADHUNTER_ATTACK_HOVER_LIGHTNING_END:
        if (entity->timer++ > 99)
        {
            entity->state = HEADHUNTER_STATE_MOVEMENT;
            entity->subState = HEADHUNTER_MOVE_FORM2_HOVER;
            entity->velX.whole = 0;
            entity->velY.whole = 0;
            entity->accelX.whole = 0;
            entity->accelY.whole = 0;
            Anim_StartIndexed(entity, 6, 2, 1);
        }
        break;
    case HEADHUNTER_ATTACK_FLOOR:
        if (RandomNumberGenerator() % 100 < 4)
        {
            entity->subState++;
            Anim_StartIndexed(entity, 13, 2, 0);
        }
        else
        {
            entity->subState = HEADHUNTER_ATTACK_FLOOR_HEAD;
            Anim_StartIndexed(entity, 13, 2, 0);
        }
        break;
    case HEADHUNTER_ATTACK_FLOOR_OPEN:
        if (entity->animStep > 1)
        {
            entity->subState++;
            entity->timer = 0;
        }
        break;
    case HEADHUNTER_ATTACK_FLOOR_BREATH:
        if (entity->timer > 19 && (entity->timer & 3) == 0)
        {
            x = entity->flipX ? 0x1D0000 : -0x1D0000;
            y = -0x120000;
            vx = entity->flipX ? 0x20000 : -0x20000;
            vx = vx + (-0x8000 + (RandomNumberGenerator() & 0xFFFF));
            vy = (RandomNumberGenerator() & 0xFFFF) - 0x8000;
            Headhunter_SpawnBurstShot(entity, x, y, vx, vy);
            PlaySong(0x67);
        }
        if (entity->timer++ > 45)
        {
            entity->subState++;
            entity->timer = 0;
        }
        break;
    case HEADHUNTER_ATTACK_FLOOR_BREATH_END:
        if (entity->timer++ > 29)
        {
            entity->state = HEADHUNTER_STATE_MOVEMENT;
            entity->subState = HEADHUNTER_MOVE_FLOOR_CHOOSE;
            entity->timer = 0;
        }
        break;
    case HEADHUNTER_ATTACK_FLOOR_HEAD:
        if (entity->animStep > 1)
        {
            entity->subState++;
            entity->timer = 0;
            x = entity->flipX ? 0x150000 : -0x150000;
            y = -0x120000;
            angle = entity->flipX ? 0x10000 : 0x18000;
            Headhunter_SpawnExtendingAttack(entity, x, y, angle);
            PlaySong(0x130);
            entity->subState++;
        }
        break;
    case HEADHUNTER_ATTACK_FLOOR_HEAD_END:
        entity->state = HEADHUNTER_STATE_MOVEMENT;
        entity->subState = HEADHUNTER_MOVE_FLOOR_CHOOSE;
        entity->timer = 0;
        break;
    case HEADHUNTER_ATTACK_CEILING:
        if (RandomNumberGenerator() % 100 < 50)
            entity->subState++;
        else
            entity->subState = HEADHUNTER_ATTACK_CEILING_HEAD;
        Anim_StartIndexed(entity, 15, 2, 0);
        entity->flipY = 0;
        break;
    case HEADHUNTER_ATTACK_CEILING_OPEN:
        if (entity->animStep > 1)
        {
            entity->subState++;
            entity->timer = 0;
        }
        break;
    case HEADHUNTER_ATTACK_CEILING_BREATH:
        if (entity->timer > 19 && (entity->timer & 3) == 0)
        {
            x = entity->flipX ? 0x100000 : -0x100000;
            y = 0x1C0000;
            {
                struct EwramData_EntityData *player = gEwramData->playerState.player;
                s32 px = player->posX.whole;
                s32 py;
                vx = px - (entity->posX.whole + x);
                py = player->posY.whole;
                vy = py - (entity->posY.whole + (y + 0x100000));
            }
            angle = ArcTan2(Q16_TO_INT(vx), Q16_TO_INT(vy));
            vx = Cos(angle);
            vy = Sin(angle);
            vx = FixedMultiply(vx, 0x28000);
            vy = FixedMultiply(vy, 0x28000);
            vx = vx + (-0x8000 + (RandomNumberGenerator() & 0xFFFF));
            vy = vy + (-0x8000 + (RandomNumberGenerator() & 0xFFFF));
            Headhunter_SpawnBurstShot(entity, x, y, vx, vy);
            PlaySong(0x67);
        }
        if (entity->timer++ > 45)
        {
            entity->subState++;
            entity->timer = 0;
        }
        break;
    case HEADHUNTER_ATTACK_CEILING_BREATH_END:
        if (entity->timer++ > 29)
        {
            entity->state = HEADHUNTER_STATE_MOVEMENT;
            entity->subState = HEADHUNTER_MOVE_CEILING_CHOOSE;
            entity->timer = 0;
            entity->flipY = 1;
            Anim_StartIndexed(entity, 14, 2, 0);
        }
        break;
    case HEADHUNTER_ATTACK_CEILING_HEAD:
        if (entity->animStep > 1)
        {
            entity->subState++;
            entity->timer = 0;
            x = entity->flipX ? 0xF0000 : -0xF0000;
            y = 0x180000;
            {
                struct EwramData_EntityData *player = gEwramData->playerState.player;
                s32 px = player->posX.whole;
                s32 py;
                vx = px - (entity->posX.whole + x);
                py = player->posY.whole;
                vy = py - (entity->posY.whole + (y + 0x100000));
            }
            angle = ArcTan2(Q16_TO_INT(vx), Q16_TO_INT(vy));
            Headhunter_SpawnExtendingAttack(entity, x, y, angle);
            PlaySong(0x130);
            entity->subState++;
        }
        break;
    case HEADHUNTER_ATTACK_CEILING_HEAD_END:
        entity->state = HEADHUNTER_STATE_MOVEMENT;
        entity->subState = HEADHUNTER_MOVE_CEILING_CHOOSE;
        entity->timer = 0;
        entity->flipY = 1;
        Anim_StartIndexed(entity, 14, 2, 0);
        break;
    case HEADHUNTER_ATTACK_WALL:
        if (RandomNumberGenerator() % 100 < 50)
            entity->subState++;
        else
            entity->subState = HEADHUNTER_ATTACK_WALL_HEAD;
        Anim_StartIndexed(entity, 18, 2, 0);
        break;
    case HEADHUNTER_ATTACK_WALL_OPEN:
        if (entity->animStep > 1)
        {
            entity->subState++;
            entity->timer = 0;
        }
        break;
    case HEADHUNTER_ATTACK_WALL_BREATH:
        if (entity->timer > 19 && (entity->timer & 3) == 0)
        {
            x = entity->flipX ? -0x180000 : 0x180000;
            y = -0x200000;
            {
                struct EwramData_EntityData *player = gEwramData->playerState.player;
                s32 px = player->posX.whole;
                s32 py;
                vx = px - (entity->posX.whole + x);
                py = player->posY.whole;
                vy = py - (entity->posY.whole + (y + 0x100000));
            }
            angle = ArcTan2(Q16_TO_INT(vx), Q16_TO_INT(vy));
            vx = Cos(angle);
            vy = Sin(angle);
            vx = FixedMultiply(vx, 0x28000);
            vy = FixedMultiply(vy, 0x28000);
            vx = vx + (-0x8000 + (RandomNumberGenerator() & 0xFFFF));
            vy = vy + (-0x8000 + (RandomNumberGenerator() & 0xFFFF));
            Headhunter_SpawnBurstShot(entity, x, y, vx, vy);
            PlaySong(0x67);
        }
        if (entity->timer++ > 45)
        {
            entity->subState++;
            entity->timer = 0;
        }
        break;
    case HEADHUNTER_ATTACK_WALL_BREATH_END:
        if (entity->timer++ > 29)
        {
            entity->state = HEADHUNTER_STATE_MOVEMENT;
            entity->subState = HEADHUNTER_MOVE_WALL_CHOOSE;
            entity->timer = 0;
        }
        break;
    case HEADHUNTER_ATTACK_WALL_HEAD:
        if (entity->animStep > 1)
        {
            entity->subState++;
            entity->timer = 0;
            x = entity->flipX ? -0x180000 : 0x180000;
            y = -0x200000;
            {
                struct EwramData_EntityData *player = gEwramData->playerState.player;
                s32 px = player->posX.whole;
                s32 py;
                vx = px - (entity->posX.whole + x);
                py = player->posY.whole;
                vy = py - (entity->posY.whole + (y + 0x100000));
            }
            angle = ArcTan2(Q16_TO_INT(vx), Q16_TO_INT(vy));
            Headhunter_SpawnExtendingAttack(entity, x, y, angle);
            PlaySong(0x130);
            entity->subState++;
        }
        break;
    case HEADHUNTER_ATTACK_WALL_HEAD_END:
        entity->state = HEADHUNTER_STATE_MOVEMENT;
        entity->subState = HEADHUNTER_MOVE_WALL_CHOOSE;
        entity->timer = 0;
        break;
    }
}

/**
 * @brief Defeat HEADHUNTER_STATE_DEATH: shed the last part, fall to room Y 0xC0, flash BG2,
 * set the boss flag and create the soul/drop event.
 */
void Headhunter_UpdateDeath(struct EwramData_EntityData *entity)
{
    struct BgLayerState *camera = &gEwramData->bgInfo[1];
    switch (entity->subState)
    {
    case 0:
        entity->flipX = Entity_IsTargetRight(entity);
        entity->ext.headhunter.flags |= HEADHUNTER_FLAG_FORCED_FRAME;
        entity->ext.headhunter.flags |= HEADHUNTER_FLAG_NO_CONTACT;
        entity->ext.headhunter.forcedFrame = 0x4C;
        if (entity->flipY)
        {
            entity->flipY = 0;
            entity->posY.whole += 0x180000;
        }
        Headhunter_SpawnFallingPart(entity, entity->flipX ? 0xE0000 : -0xE0000, -0x130000, 2);
        entity->velX.whole = 0;
        entity->accelX.whole = 0;
        entity->velY.whole = Q16(1);
        entity->accelY.whole = Q16(0.125);
        entity->subState++;
        break;
    case 1:
        entity->ext.headhunter.flags |= HEADHUNTER_FLAG_FORCED_FRAME;
        entity->ext.headhunter.flags |= HEADHUNTER_FLAG_NO_CONTACT;
        entity->ext.headhunter.forcedFrame = 0x4C;
        entity->timer = 0;
        EntityAccelerateAndMove(entity, 0x60000);
        if (entity->posY.whole + camera->yPos.whole > 0xBFFFFF)
        {
            entity->velX.whole = 0;
            entity->accelX.whole = 0;
            entity->velY.whole = 0;
            entity->accelY.whole = 0;
            entity->posY.whole = 0xC00000 - camera->yPos.whole;
        }
        break;
    case 2:
        Anim_StartIndexed(entity, 0x13, 2, 0);
        entity->timer = 90;
        entity->subState++;
        Headhunter_SpawnDefeatEffect(entity->posX.whole, entity->posY.whole);
    case 3:
        if (Entity_GetVisibilityPattern(entity->timer))
            gIwramData.dispCnt &= ~0x400;
        else
            gIwramData.dispCnt |= 0x400;
        if ((entity->timer & 7) == 0)
            PlaySong(SE_PROJECTILE_IMPACT);
        if ((s8)entity->timer-- > 0)
            break;
        gEwramData->gameState.gameFlagsTail[GAME_FLAG_WORD(FLAG_HEADHUNTER_ROOM_CLEARED) - 2] |= GAME_FLAG_BIT(FLAG_HEADHUNTER_ROOM_CLEARED);
        Player_SetSelectedTarget(0);
        entity->deleteRequested = 1;
        gIwramData.dispCnt &= ~0x400;
        entity->subState++;
        SoulPickup_SpawnFromEnemyDefinition((s16)entity->posX.part16.integer, (s16)entity->posY.part16.integer, ENEMY_ID_HEADHUNTER, 4);
        BossRecoveryPickup_SpawnWide((s16)entity->posX.part16.integer, 0x20, 4, 0x60, 1);
        break;
    case 4:
        break;
    }
}

/**
 * @brief Load the graphics and four palette variants, attach the
 * initial sprite and set its draw callback. Return 0 on graphics
 * allocation failure or 1 after successful attachment.
 */
u8 Headhunter_LoadGraphics(struct EwramData_EntityData *entity)
{
    s32 graphics = ObjGfx_LoadResource(sHeadhunterGfx, 0);
    if (graphics < 0) return 0;
    entity->ext.headhunter.palette0 = ObjPalette_FindOrLoadVariant(sHeadhunterPalette, 0);
    entity->ext.headhunter.palette1 = ObjPalette_FindOrLoadVariant(sHeadhunterPalette, 1);
    entity->ext.headhunter.palette2 = ObjPalette_FindOrLoadVariant(sHeadhunterPalette, 2);
    entity->ext.headhunter.palette3 = ObjPalette_FindOrLoadVariant(sHeadhunterPalette, 3);
    entity->ext.headhunter.graphics = graphics;
    entity->basePalette = entity->ext.headhunter.palette0;
    Sprite_Attach(entity, sHeadhunterSpriteSheet, graphics, entity->basePalette);
    entity->drawFunc = Sprite_DrawEntity;
    return 1;
}

/**
 * @brief Apply resolved damage and hit flash. HP exhaustion in phases
 * 1 and 2 resets the enemy template and starts the next transformation;
 * otherwise drop rewards and enter defeat state HEADHUNTER_STATE_DEATH.
 */
void Headhunter_ApplyResolvedDamage(struct EwramData_EntityData *entity, s32 unused1, u16 *unused2, s32 damage)
{
    entity->hitFlashTimer = 8;
    entity->ext.headhunter.hitReact = 1;
    if ((s16)(entity->hp -= damage) <= 0)
    {
        if (entity->ext.headhunter.formPhase == 1)
        {
            Enemy_ResetFromTemplate(entity);
            PlaySong(0x1C5);
            if (gEwramData->gameState.bossRushMode) entity->attack += 20;
            Anim_StartIndexed(entity, 0x19, 2, 0);
            Anim_Update(entity);
            Headhunter_SpawnFallingPart(entity, entity->flipX ? 0xE0000 : -0xE0000, -0x290000, 0);
            entity->state = HEADHUNTER_STATE_MOVEMENT;
            entity->subState = HEADHUNTER_MOVE_FORM2_CHANGE;
        }
        else if (entity->ext.headhunter.formPhase == 2)
        {
            Enemy_ResetFromTemplate(entity);
            PlaySong(0x1D3);
            if (gEwramData->gameState.bossRushMode) entity->attack += 20;
            entity->state = HEADHUNTER_STATE_MOVEMENT;
            entity->subState = HEADHUNTER_MOVE_FORM3_CHANGE;
        }
        else
        {
            Enemy_DropRewards(entity);
            PlaySong(0x1C0);
            entity->palette = entity->basePalette;
            entity->timer = 0;
            entity->state = HEADHUNTER_STATE_DEATH;
            entity->subState = 0;
        }
    }
    else
    {
        s32 phase = entity->ext.headhunter.formPhase;
        if (phase == 1)
        {
            if ((RandomNumberGenerator() & 0x7F) < 0x40)
            {
                PlaySong(0x1C4);
                entity->ext.headhunter.hitReact = phase;
            }
            else
                entity->ext.headhunter.hitReact = 0;
            entity->stage = 0;
        }
        else if (phase == 2)
        {
            if ((RandomNumberGenerator() & 0x7F) < 0x40)
                PlaySong(0x1D2);
        }
    }
}

#define ANGLE(e) ((e)->velX.whole)
#define ANGLE_SPEED(e) ((e)->velY.whole)
#define SCALE(e) ((e)->accelX.whole)

/* Create a swinging slash arc of kind 0-2 at the owner + (x, y) (mirrored
 * with the owner for kinds 1 and 2); big selects the larger sprite, dir 1
 * swings the other way. */
/**
 * @brief Create an affine arc for the transformation part and owner,
 * with kind-dependent mirroring, frame, swing and supplied timer.
 * Remove it if affine allocation fails; preserve allocation order.
 */
void Headhunter_SpawnTransformationArc(struct EwramData_EntityData *parent, struct EwramData_EntityData *owner, s32 x, s32 y,
                  s32 big, s32 timer, s32 kind, s32 dir)
{
    struct EwramData_EntityData *arc = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, HeadhunterTransformationArc_Update);
    s32 graphics;
    u16 slot;
    if (arc == NULL) return;
    arc->spriteLayer = owner->spriteLayer + 1;
    graphics = owner->ext.headhunter.graphics;
    arc->basePalette = owner->ext.headhunter.palette1;
    Sprite_Attach(arc, sHeadhunterSpriteSheet, graphics, arc->basePalette);
    if (big == 0) arc->animFrame = 0x60;
    else arc->animFrame = 0x5F;
    arc->animMode = 2;
    if (kind == 0)
    {
        arc->posX.whole = owner->posX.whole + x;
        arc->posY.whole = owner->posY.whole + y;
        if (dir == 1)
        {
            ANGLE(arc) = big == 0 ? -0x2000 : -0x2600;
            ANGLE_SPEED(arc) = -0x2AA;
            arc->flipX = 1;
        }
        else
        {
            ANGLE(arc) = big == 0 ? 0xA000 : 0xA500;
            ANGLE_SPEED(arc) = 0x2AA;
            arc->flipX = 0;
        }
    }
    else if (kind == 1)
    {
        if (owner->flipX) arc->posX.whole = owner->posX.whole - x;
        else arc->posX.whole = owner->posX.whole + x;
        arc->posY.whole = owner->posY.whole + y;
        if (owner->flipX)
        {
            if (dir == 1)
            {
                ANGLE(arc) = big == 0 ? 0xB000 : 0xB100;
                ANGLE_SPEED(arc) = 0x2AA;
                arc->flipX = 0;
            }
            else
            {
                ANGLE(arc) = big == 0 ? 0xF000 : 0xEB00;
                ANGLE_SPEED(arc) = -0x2AA;
                arc->flipX = 1;
            }
        }
        else
        {
            if (dir == 1)
            {
                ANGLE(arc) = big == 0 ? -0x3000 : -0x3100;
                ANGLE_SPEED(arc) = -0x2AA;
                arc->flipX = 1;
            }
            else
            {
                ANGLE(arc) = big == 0 ? 0x9000 : 0x9500;
                ANGLE_SPEED(arc) = 0x2AA;
                arc->flipX = 0;
            }
        }
    }
    else if (kind == 2)
    {
        if (owner->flipX) arc->posX.whole = owner->posX.whole - x;
        else arc->posX.whole = owner->posX.whole + x;
        arc->posY.whole = owner->posY.whole + y;
        if (owner->flipX)
        {
            if (dir == 1)
            {
                ANGLE(arc) = big == 0 ? 0xB000 : 0xB100;
                ANGLE_SPEED(arc) = 0x2AA;
                arc->flipX = 0;
            }
            else
            {
                ANGLE(arc) = big == 0 ? 0xF000 : 0xEB00;
                ANGLE_SPEED(arc) = -0x2AA;
                arc->flipX = 1;
            }
        }
        else
        {
            if (dir == 1)
            {
                ANGLE(arc) = big == 0 ? -0x3000 : -0x3100;
                ANGLE_SPEED(arc) = -0x2AA;
                arc->flipX = 1;
            }
            else
            {
                ANGLE(arc) = big == 0 ? 0x9000 : 0x9500;
                ANGLE_SPEED(arc) = 0x2AA;
                arc->flipX = 0;
            }
        }
    }
    slot = ObjAffine_Alloc(1);
    if ((s16)slot < 0)
    {
        EntityDelete(arc);
        return;
    }
    arc->affineIndex = slot;
    arc->affine = 1;
    ObjAffine_SetBiased(ANGLE(arc) - 0xC000, SCALE(arc), 0x10000, arc->flipX, arc->flipY, arc->affineIndex);
    arc->timer = timer;
    ENTITY_OWNER(arc) = parent;
    arc->ext.headhunterChild.owner = owner;
    KIND(arc) = kind;
    arc->scrollWithBg = 1;
    arc->drawFunc = Sprite_DrawEntity;
}

/**
 * @brief Swing and grow during the first 12 updates, then drift after
 * timer 59 and free the affine slot after timer 89. The supplied
 * initial timer also contributes to the lifetime.
 */
void HeadhunterTransformationArc_Update(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *owner = entity->ext.headhunterChild.owner;
    if (entity->subState != 0) return;
    entity->timer++;
    if (entity->stage < 12)
    {
        entity->stage++;
        ANGLE(entity) += ANGLE_SPEED(entity);
        SCALE(entity) += 0x1555;
    }
    ObjAffine_SetBiased(ANGLE(entity) - 0xC000, SCALE(entity), SCALE(entity), entity->flipX, entity->flipY, entity->affineIndex);
    if (entity->timer > 59) entity->posY.whole += 0x4000;
    if (KIND(entity) == 1)
    {
        if (entity->timer > 59)
        {
            if (owner->flipX) entity->posX.whole -= 0x2000;
            else entity->posX.whole += 0x2000;
        }
    }
    else if (KIND(entity) == 2)
    {
        if (entity->timer > 59)
        {
            if (owner->flipX) entity->posX.whole -= 0x2000;
            else entity->posX.whole += 0x2000;
        }
    }
    if (entity->timer > 89)
    {
        ObjAffine_Free(entity->affineIndex);
        EntityDelete(entity);
    }
}

/* Use palette 4 while the owner does, else our own. */
#define SYNC_PALETTE(entity, owner)                                       \
    if ((owner)->palette == 4) (entity)->palette = 4;                \
    else (entity)->palette = (entity)->basePalette;

/**
 * @brief Transformation part of the Headhunter (entity type 0x6A, the owner):
 * once the owner reaches phase KIND + 1 this part jumps around (two bounces),
 * flies next to the owner, slashes four arcs
 * (Headhunter_SpawnTransformationArc), then either ends the phase-0
 * transformation or bursts into particles and switches the owner to the next
 * form (palette1 / palette2).
 */
void HeadhunterTransformationPart_Update(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *owner = ENTITY_OWNER(entity);
    struct BgLayerState *camera = &gEwramData->bgInfo[1];
    s32 i;
    struct HitResult result;
    if (entity->state == 0)
    {
        if (owner != NULL && owner->updateFunc != NULL && owner->enemyId == ENEMY_ID_HEADHUNTER)
        {
            switch (entity->subState)
            {
            case 0:
                switch (KIND(entity))
                {
                case 0:
                    if (owner->ext.headhunter.formPhase == 1)
                    {
                        entity->subState++;
                        entity->ext.headhunterPart.count = 0;
                        entity->timer = 0;
                        entity->flipX = owner->flipX;
                        entity->spriteLayer -= 2;
                    }
                    break;
                case 1:
                    if (owner->ext.headhunter.formPhase == 2)
                    {
                        entity->subState++;
                        entity->ext.headhunterPart.count = 0;
                        entity->timer = 0;
                        entity->flipX = owner->flipX;
                        entity->spriteLayer -= 2;
                    }
                    break;
                case 2:
                    if (owner->ext.headhunter.formPhase == 3)
                    {
                        entity->subState++;
                        entity->ext.headhunterPart.count = 0;
                        entity->timer = 0;
                        entity->flipX = owner->flipX;
                        entity->spriteLayer -= 2;
                    }
                    break;
                }
                break;
            case 1:
                entity->subState++;
            case 2:
                entity->ext.headhunterPart.targetX = owner->posX.whole + camera->xPos.whole
                    + (RandomModuloAtLeast((2 - entity->ext.headhunterPart.count) << 19, (2 - entity->ext.headhunterPart.count) << 18) - ((2 - entity->ext.headhunterPart.count) << 18));
                entity->ext.headhunterPart.targetY = owner->posY.whole + camera->yPos.whole - ((2 - entity->ext.headhunterPart.count) * 0x14 + 0x28) * 0x10000;
                entity->subState++;
            case 3:
            {
                s32 velX;
                u8 changed;
                SYNC_PALETTE(entity, owner);
                Entity_AimAccelerationAtPoint(entity, entity->ext.headhunterPart.targetX, entity->ext.headhunterPart.targetY, 0x2000);
                entity->velY.whole = entity->accelY.whole << 3;
                entity->accelY.whole = 0;
                velX = entity->velX.whole;
                EntityAccelerateAndMove(entity, 0x10000);
                changed = ((entity->velX.whole & 0x80000000) ^ (velX & 0x80000000)) != 0;
                if (changed)
                {
                    if (++entity->ext.headhunterPart.count <= 1)
                        entity->subState--;
                    else
                    {
                        entity->subState++;
                        entity->stage = 0;
                    }
                }
                break;
            }
            case 4:
                SYNC_PALETTE(entity, owner);
                if (entity->stage == 0)
                {
                    s32 x;
                    entity->stage++;
                    entity->ext.headhunterPart.targetX = x = owner->posX.whole + camera->xPos.whole;
                    switch (KIND(entity))
                    {
                    case 0:
                        entity->ext.headhunterPart.targetY = owner->posY.whole + camera->yPos.whole - 0x340000;
                        if (owner->flipX) entity->ext.headhunterPart.targetX = x + 0x20000;
                        else entity->ext.headhunterPart.targetX = x - 0x20000;
                        break;
                    case 1:
                        entity->ext.headhunterPart.targetY = owner->posY.whole + camera->yPos.whole - 0x2A0000;
                        if (owner->flipX) entity->ext.headhunterPart.targetX = x + 0x120000;
                        else entity->ext.headhunterPart.targetX = x - 0x120000;
                        break;
                    case 2:
                        entity->ext.headhunterPart.targetY = owner->posY.whole + camera->yPos.whole - 0x280000;
                        if (owner->flipX) entity->ext.headhunterPart.targetX = x + 0x100000;
                        else entity->ext.headhunterPart.targetX = x - 0x100000;
                        break;
                    }
                }
                if (Entity_AimVelocityAtPointByDistance(entity, entity->ext.headhunterPart.targetX, entity->ext.headhunterPart.targetY, 0x8000))
                {
                    entity->subState++;
                    entity->timer = 0;
                    return;
                }
                EntityAccelerateAndMove(entity, 0x10000);
                break;
            case 5:
                SYNC_PALETTE(entity, owner);
                entity->timer++;
                switch (KIND(entity))
                {
                case 0:
                    if (entity->timer == 2) Headhunter_SpawnTransformationArc(entity, owner, -0x50000, -0x200000, 0, entity->timer, 0, 0);
                    else if (entity->timer == 5) Headhunter_SpawnTransformationArc(entity, owner, 0x30000, -0x220000, 0, entity->timer, 0, 1);
                    else if (entity->timer == 20) Headhunter_SpawnTransformationArc(entity, owner, -0x90000, -0x1C0000, 1, entity->timer, 0, 0);
                    else if (entity->timer == 28) Headhunter_SpawnTransformationArc(entity, owner, 0x70000, -0x1B0000, 1, entity->timer, 0, 1);
                    else if (entity->timer == 90) entity->subState++;
                    if (entity->timer > 59) entity->posY.whole += 0x4000;
                    break;
                case 1:
                    if (entity->timer == 2) Headhunter_SpawnTransformationArc(entity, owner, -0xD0000, -0x1C0000, 0, entity->timer, 1, 0);
                    else if (entity->timer == 5) Headhunter_SpawnTransformationArc(entity, owner, -0xA0000, -0x1E0000, 0, entity->timer, 1, 1);
                    else if (entity->timer == 20) Headhunter_SpawnTransformationArc(entity, owner, -0xF0000, -0x160000, 1, entity->timer, 1, 0);
                    else if (entity->timer == 28) Headhunter_SpawnTransformationArc(entity, owner, 0, -0x180000, 1, entity->timer, 1, 1);
                    else if (entity->timer == 90) entity->subState++;
                    if (entity->timer > 59)
                    {
                        entity->posY.whole += 0x4000;
                        if (entity->flipX) entity->posX.whole -= 0x2000;
                        else entity->posX.whole += 0x2000;
                    }
                    break;
                case 2:
                    if (entity->timer == 2) Headhunter_SpawnTransformationArc(entity, owner, -0xB0000, -0x140000, 0, entity->timer, 2, 0);
                    else if (entity->timer == 5) Headhunter_SpawnTransformationArc(entity, owner, -0x80000, -0x160000, 0, entity->timer, 2, 1);
                    else if (entity->timer == 20) Headhunter_SpawnTransformationArc(entity, owner, -0xF0000, -0x100000, 1, entity->timer, 2, 0);
                    else if (entity->timer == 28) Headhunter_SpawnTransformationArc(entity, owner, 0x10000, -0x110000, 1, entity->timer, 2, 1);
                    else if (entity->timer == 90) entity->subState++;
                    if (entity->timer > 59)
                    {
                        entity->posY.whole += 0x4000;
                        if (entity->flipX) entity->posX.whole -= 0x2000;
                        else entity->posX.whole += 0x2000;
                    }
                    break;
                }
                break;
            case 6:
                SYNC_PALETTE(entity, owner);
                PlaySong(0x11D);
                switch (KIND(entity))
                {
                case 0:
                    owner->subState++;
                    Anim_StartIndexed(owner, 1, 2, 1);
                    Anim_Update(owner);
                    EntityDelete(entity);
                    return;
                case 1:
                    for (i = 0; i < 10; i++)
                        Effect_SpawnRisingParticleInBox(owner->posX.whole, owner->posY.whole - 0x100000, 0x200000, 0x200000, owner->spriteLayer - 1, 1);
                    entity->timer = 5;
                    entity->subState++;
                    break;
                case 2:
                    for (i = 0; i < 10; i++)
                        Effect_SpawnRisingParticleInBox(owner->posX.whole, owner->posY.whole - 0x80000, 0x200000, 0x200000, owner->spriteLayer - 1, 1);
                    entity->timer = 5;
                    entity->subState++;
                    break;
                }
                break;
            case 7:
                SYNC_PALETTE(entity, owner);
                switch (KIND(entity))
                {
                case 0:
                    break;
                case 1:
                    if ((s8)--entity->timer > 0) break;
                    owner->basePalette = owner->ext.headhunter.palette1;
                    owner->palette = owner->basePalette;
                    Anim_StartIndexed(owner, 5, 2, 0);
                    Anim_Update(owner);
                    owner->subState++;
                    owner->posY.whole -= 0x130000;
                    EntityDelete(entity);
                    return;
                case 2:
                    if ((s8)--entity->timer > 0) break;
                    owner->basePalette = owner->ext.headhunter.palette2;
                    owner->palette = owner->basePalette;
                    Anim_StartIndexed(owner, 9, 2, 1);
                    Anim_Update(owner);
                    owner->subState++;
                    owner->posY.whole += 0xB0000;
                    EntityDelete(entity);
                    return;
                }
                break;
            }
            Anim_Update(entity);
            return;
        }
        EntityDelete(entity);
    }
    else
        entity->deleteRequested = 1;
}

/* Headhunter transformation effects: falling parts (84760/8489C) and two
 * affine bursts in four mirrored corners that launch the rolling waves
 * (84B20/84C7C) or the lightning (84DB8/84F14). */

/* The owner's HEADHUNTER_FLAG_NO_CONTACT (form change) cancels its effects. */
#define OWNER_DONE(o) (o->ext.headhunter.flags & HEADHUNTER_FLAG_NO_CONTACT)
#undef KIND
#define KIND(e) (*(s8 *)&e->ext.headhunterChild.kind) /* also the burst corner 0-3 */
#define CORNER(e) KIND(e)
#define OFFSET_X(e) ((e)->velX.whole)
#define OFFSET_Y(e) ((e)->velY.whole)
#define SCALE_X(e) ((e)->velX.whole)
#define SCALE_Y(e) ((e)->velY.whole)
#define ROTATION(e) ((e)->accelX.whole)

/**
 * @brief Create an affine falling part of kind 0..2 at an owner-relative offset
 * with its form palette and frame.
 */
void Headhunter_SpawnFallingPart(struct EwramData_EntityData *owner, s32 x, s32 y, s32 kind)
{
    struct EwramData_EntityData *part = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, HeadhunterFallingPart_Update);
    s32 graphics;
    u16 slot;
    if (part == NULL) return;
    OFFSET_X(part) = x;
    OFFSET_Y(part) = y;
    part->flipX = owner->flipX;
    part->spriteLayer = owner->spriteLayer - 1;
    graphics = owner->ext.headhunter.graphics;
    switch (kind)
    {
    case 0:
        part->basePalette = owner->ext.headhunter.palette0;
        part->ext.headhunterEffect.frame = 1;
        part->timer = 8;
        break;
    case 1:
        part->basePalette = owner->ext.headhunter.palette1;
        part->ext.headhunterEffect.frame = 0x6C;
        part->timer = 8;
        break;
    case 2:
        part->basePalette = owner->ext.headhunter.palette2;
        part->ext.headhunterEffect.frame = 0x4F;
        part->timer = 60;
        break;
    }
    Sprite_Attach(part, sHeadhunterSpriteSheet, graphics, part->basePalette);
    slot = ObjAffine_Alloc(1);
    if ((s16)slot < 0)
    {
        EntityDelete(part);
        return;
    }
    part->affineIndex = slot;
    part->affine = 1;
    ObjAffine_SetBiased(0, 0x10000, 0x10000, part->flipX, part->flipY, part->affineIndex);
    ENTITY_OWNER(part) = owner;
    KIND(part) = kind;
    part->scrollWithBg = 0;
    part->drawFunc = Sprite_DrawEntity;
}

/**
 * @brief Follow the owner while emitting sparks, then fall, rotate and
 * blink within the room bounds. Kind 2 advances the owner on release;
 * other kinds do so on expiry. Free the affine slot on removal.
 */
void HeadhunterFallingPart_Update(struct EwramData_EntityData *entity)
{
    struct SingleFrameAnimation animation = sHeadhunterFrameAnim;
    struct EwramData_EntityData *owner = ENTITY_OWNER(entity);
    struct BgLayerState *camera = &gEwramData->bgInfo[1];
    Anim_Start(entity, (struct AnimScript *)&animation, 2, 1);
    animation.frame = entity->ext.headhunterEffect.frame;
    Anim_Update(entity);
    if (entity->subState == 0)
    {
        entity->posX.whole = owner->posX.whole + OFFSET_X(entity);
        entity->posY.whole = owner->posY.whole + OFFSET_Y(entity);
        if ((entity->timer & 7) == 0)
        {
            s32 x = entity->posX.whole + (RandomNumberGenerator() & 0x7FFFF) - 0x40000;
            s32 y = entity->posY.whole + (RandomNumberGenerator() & 0x7FFFF) - 0x40000;
            s32 vx = (RandomNumberGenerator() & 0x1FFFF) - 0x10000;
            s32 vy = (RandomNumberGenerator() & 0x1FFFF) - 0x10000;
            Effect_SpawnParticleAnim13(x, y, vx, vy, entity->spriteLayer - 1, 2);
        }
        ObjAffine_SetBiased(0, 0x10000, 0x10000, entity->flipX, entity->flipY, entity->affineIndex);
        if ((s8)entity->timer-- <= 0)
        {
            entity->subState++;
            entity->timer = 60;
            entity->velX.whole = entity->flipX ? Q16(1) : -Q16(1);
            ROTATION(entity) = 0;
            entity->velY.whole = 0;
            entity->accelY.whole = 0x1800;
            entity->scrollWithBg = 1;
            if (KIND(entity) == 2) owner->subState++;
        }
    }
    else
    {
        entity->hidden = Entity_GetVisibilityPattern(entity->timer);
        EntityMoveX(entity);
        EntityAccelerateAndMoveY(entity, 0x40000);
        if (entity->posY.whole + camera->yPos.whole > 0xB70000)
        {
            entity->posY.whole = 0xB70000 - camera->yPos.whole;
            entity->velY.whole = Q16(1);
            EntityDampVelocityX(entity, 8);
        }
        if (entity->posX.whole + camera->xPos.whole < 0x670000)
            entity->posX.whole = 0x670000 - camera->xPos.whole;
        if (entity->posX.whole + camera->xPos.whole > 0x1980000)
            entity->posX.whole = 0x1980000 - camera->xPos.whole;
        if ((entity->velX.whole < 0 ? -entity->velX.whole : entity->velX.whole) > 0x2000)
        {
            if (entity->flipX) ROTATION(entity) += 0x400;
            else ROTATION(entity) -= 0x400;
        }
        ObjAffine_SetBiased(ROTATION(entity), 0x10000, 0x10000, entity->flipX, entity->flipY, entity->affineIndex);
        if ((entity->timer & 7) == 0)
            Effect_SpawnRandom(entity->posX.whole, entity->posY.whole - 0x10000, 0x80000, 0x40000, entity->spriteLayer - 1);
        if ((s8)entity->timer-- <= 0)
        {
            if (KIND(entity) != 2) owner->subState++;
            ObjAffine_Free(entity->affineIndex);
            EntityDelete(entity);
        }
    }
}

/**
 * @brief Create one mirrored corner of the affine wave-attack burst,
 * with countdown 0x6C, owner graphics and stored contact strength.
 * Remove the entity if affine allocation fails.
 */
void Headhunter_SpawnWaveBurst(struct EwramData_EntityData *owner, s32 x, s32 y, s32 corner)
{
    struct EwramData_EntityData *effect = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, HeadhunterWaveBurst_Update);
    s32 graphics;
    u16 slot;
    if (effect == NULL) return;
    effect->posX.whole = owner->posX.whole + x;
    effect->posY.whole = owner->posY.whole + y;
    switch (corner)
    {
    case 0:
        effect->flipX = 0;
        effect->flipY = 0;
        break;
    case 1:
        effect->flipX = 1;
        effect->flipY = 0;
        break;
    case 2:
        effect->flipX = 0;
        effect->flipY = 1;
        break;
    case 3:
        effect->flipX = 1;
        effect->flipY = 1;
        break;
    }
    CORNER(effect) = corner;
    effect->spriteLayer = owner->spriteLayer - 1;
    graphics = owner->ext.headhunter.graphics;
    effect->ext.headhunterEffect.graphics = graphics;
    effect->basePalette = owner->ext.headhunter.palette3;
    Sprite_Attach(effect, sHeadhunterSpriteSheet, graphics, effect->basePalette);
    effect->ext.headhunterEffect.frame = 0x59;
    slot = ObjAffine_Alloc(1);
    if ((s16)slot < 0)
    {
        EntityDelete(effect);
        return;
    }
    effect->affineIndex = slot;
    effect->affine = 1;
    effect->objMode = 1;
    SCALE_X(effect) = 0x10000;
    SCALE_Y(effect) = 0;
    ObjAffine_SetBiased(0, 0x10000, 0, effect->flipX, effect->flipY, effect->affineIndex);
    effect->timer = 0x6C;
    effect->attack = owner->attack;
    ENTITY_OWNER(effect) = owner;
    effect->scrollWithBg = 1;
    effect->drawFunc = Sprite_DrawEntity;
}

/**
 * @brief Grow and shrink the affine burst. Corner 0 creates two moving
 * waves at countdown 58 and eight orbiting particles at 70. Free
 * the affine slot on timeout or owner HEADHUNTER_FLAG_NO_CONTACT.
 */
void HeadhunterWaveBurst_Update(struct EwramData_EntityData *entity)
{
    struct SingleFrameAnimation animation = sHeadhunterFrameAnim;
    struct EwramData_EntityData *owner = ENTITY_OWNER(entity);
    s32 i;
    if (entity->timer > 67)
    {
        if (SCALE_Y(entity) <= 0xFFFF) SCALE_Y(entity) += 0xC00;
    }
    else if (entity->timer == 58)
    {
        if (CORNER(entity) == 0)
        {
            Headhunter_SpawnWave(owner, 0, -0x140000, 0);
            Headhunter_SpawnWave(owner, 0, 0x100000, 1);
            PlaySong(0x7A);
        }
    }
    else if (entity->timer <= 24)
    {
        if (SCALE_Y(entity) > 0xBFF) SCALE_Y(entity) -= 0xC00;
    }
    if (CORNER(entity) == 0 && entity->timer == 70)
    {
        for (i = 0; i < 8; i++)
            Headhunter_SpawnOrbitingParticle(entity, owner, 0, -0x20000, i << 13);
    }
    ObjAffine_SetBiased(0, SCALE_X(entity), SCALE_Y(entity), entity->flipX, entity->flipY, entity->affineIndex);
    Anim_Start(entity, (struct AnimScript *)&animation, 2, 1);
    animation.frame = entity->ext.headhunterEffect.frame;
    Anim_Update(entity);
    if ((s8)entity->timer-- <= 0)
    {
        ObjAffine_Free(entity->affineIndex);
        EntityDelete(entity);
    }
    else if (OWNER_DONE(owner))
    {
        ObjAffine_Free(entity->affineIndex);
        EntityDelete(entity);
    }
}

/**
 * @brief Create one mirrored corner of the affine lightning-attack
 * burst with initially zero scale and rotation. Preserve the comma
 * expression assigning the common zero and the corner.
 */
void Headhunter_SpawnLightningBurst(struct EwramData_EntityData *owner, s32 x, s32 y, s32 corner)
{
    struct EwramData_EntityData *effect = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, HeadhunterLightningBurst_Update);
    s32 graphics;
    s32 zero;
    u16 slot;
    if (effect == NULL) return;
    effect->posX.whole = owner->posX.whole + x;
    effect->posY.whole = owner->posY.whole + y;
    switch (corner)
    {
    case 0:
        effect->flipX = 0;
        effect->flipY = 0;
        break;
    case 1:
        effect->flipX = 1;
        effect->flipY = 0;
        break;
    case 2:
        effect->flipX = 0;
        effect->flipY = 1;
        break;
    case 3:
        effect->flipX = 1;
        effect->flipY = 1;
        break;
    }
    /* the zero for the transform fields is set together with the corner */
    CORNER(effect) = (zero = 0, corner);
    effect->spriteLayer = owner->spriteLayer - 1;
    graphics = owner->ext.headhunter.graphics;
    effect->ext.headhunterEffect.graphics = graphics;
    effect->basePalette = owner->ext.headhunter.palette3;
    Sprite_Attach(effect, sHeadhunterSpriteSheet, graphics, effect->basePalette);
    effect->ext.headhunterEffect.frame = 0x59;
    slot = ObjAffine_Alloc(1);
    if ((s16)slot < 0)
    {
        EntityDelete(effect);
        return;
    }
    effect->affineIndex = slot;
    effect->affine = 1;
    effect->objMode = 1;
    SCALE_X(effect) = zero;
    SCALE_Y(effect) = zero;
    ROTATION(effect) = zero;
    ObjAffine_SetBiased(0, 0, 0, effect->flipX, effect->flipY, effect->affineIndex);
    effect->attack = owner->attack;
    ENTITY_OWNER(effect) = owner;
    effect->scrollWithBg = 1;
    effect->drawFunc = Sprite_DrawEntity;
}

/**
 * @brief Grow and rotate the burst; corner 0 creates its flicker at
 * timer 42 and three bolts at 58. Shrink and free the affine slot
 * on signed timer expiry or owner HEADHUNTER_FLAG_NO_CONTACT.
 */
void HeadhunterLightningBurst_Update(struct EwramData_EntityData *entity)
{
    struct SingleFrameAnimation animation = sHeadhunterFrameAnim;
    struct EwramData_EntityData *owner = ENTITY_OWNER(entity);
    struct BgLayerState *camera = &gEwramData->bgInfo[1];
    if (entity->timer++ <= 32)
    {
        if (SCALE_X(entity) <= 0xFFFF) SCALE_X(entity) += 0x800;
        if (SCALE_Y(entity) <= 0xFFFF) SCALE_Y(entity) += 0x800;
        if (ROTATION(entity) <= 0xFFFF) ROTATION(entity) += 0x800;
    }
    else if (entity->timer == 42)
    {
        if (CORNER(entity) == 0) Headhunter_SpawnLightningBurstFlicker(owner, 0, 0);
    }
    else if (entity->timer == 58)
    {
        if (CORNER(entity) == 0)
        {
            s32 x, y;
            x = entity->posX.whole;
            y = 0x7A0000 - camera->yPos.whole;
            Headhunter_SpawnLightningBolt(owner, x, y);
            x = entity->posX.whole - 0x400000;
            y = 0x800000 - camera->yPos.whole;
            Headhunter_SpawnLightningBolt(owner, x, y);
            x = entity->posX.whole + 0x400000;
            y = 0x800000 - camera->yPos.whole;
            Headhunter_SpawnLightningBolt(owner, x, y);
        }
    }
    else if (entity->timer > 95)
    {
        if (SCALE_X(entity) > 0x9FF) SCALE_X(entity) -= 0xA00;
        if (SCALE_Y(entity) > 0x9FF) SCALE_Y(entity) -= 0xA00;
        ROTATION(entity) += 0x800;
    }
    ObjAffine_SetBiased(ROTATION(entity), SCALE_X(entity), SCALE_Y(entity), entity->flipX, entity->flipY, entity->affineIndex);
    Anim_Start(entity, (struct AnimScript *)&animation, 2, 1);
    animation.frame = entity->ext.headhunterEffect.frame;
    Anim_Update(entity);
    if ((s8)entity->timer < 0)
    {
        ObjAffine_Free(entity->affineIndex);
        EntityDelete(entity);
    }
    else if (OWNER_DONE(owner))
    {
        ObjAffine_Free(entity->affineIndex);
        EntityDelete(entity);
    }
}

/* Headhunter attacks: rolling wave (850A0-8524C), lightning bolt with its
 * impact (8538C-855C8) and the flicker effect (85694). */

#define ACCEL(e) ((e)->accelX.whole)

/**
 * @brief Create the lightning burst flicker at an owner-relative offset using
 * frame base 0x23 and the fourth palette.
 */
void Headhunter_SpawnLightningBurstFlicker(struct EwramData_EntityData *owner, s32 x, s32 y)
{
    struct EwramData_EntityData *effect = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, HeadhunterLightningBurstFlicker_Update);
    if (effect != NULL)
    {
        s32 graphics;
        effect->posX.whole = owner->posX.whole + x;
        effect->posY.whole = owner->posY.whole + y;
        effect->spriteLayer = owner->spriteLayer - 2;
        graphics = owner->ext.headhunter.graphics;
        effect->ext.headhunterEffect.graphics = graphics;
        effect->basePalette = owner->ext.headhunter.palette3;
        Sprite_Attach(effect, sHeadhunterSpriteSheet, graphics, effect->basePalette);
        effect->ext.headhunterEffect.frame = 0x23;
        effect->attack = owner->attack;
        ENTITY_OWNER(effect) = owner;
        effect->scrollWithBg = 1;
        effect->drawFunc = Sprite_DrawEntity;
    }
}

/**
 * @brief Create a left/right moving wave with inward horizontal
 * acceleration and vertical velocity toward room Y 0xB0 over 128
 * updates. Install contact damage at 125 percent of owner strength.
 */
void Headhunter_SpawnWave(struct EwramData_EntityData *owner, s32 x, s32 y, s32 direction)
{
    struct EwramData_EntityData *wave = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, HeadhunterWave_Update);
    struct BgLayerState *camera = &gEwramData->bgInfo[1];
    struct SpriteBox box = {-4, -4, 8, 8};
    if (wave != NULL)
    {
        s32 graphics;
        wave->posX.whole = owner->posX.whole + x;
        wave->posY.whole = owner->posY.whole + y;
        switch (direction)
        {
        case 0:
            wave->flipX = 1;
            wave->velX.whole = -Q16(3);
            ACCEL(wave) = 0x2000;
            break;
        case 1:
            wave->flipX = 0;
            wave->velX.whole = Q16(3);
            ACCEL(wave) = -0x2000;
            break;
        }
        wave->velY.whole = (0xB00000 - (wave->posY.whole + camera->yPos.whole)) / 128;
        wave->spriteLayer = owner->spriteLayer - 1;
        graphics = owner->ext.headhunter.graphics;
        wave->ext.headhunterEffect.graphics = graphics;
        wave->basePalette = owner->ext.headhunter.palette3;
        Sprite_Attach(wave, sHeadhunterSpriteSheet, graphics, wave->basePalette);
        wave->ext.headhunterEffect.frame = 0x26;
        Hit_Enable(wave, 8, HeadhunterWave_DamagePlayerOnContact, 0);
        HitBox_SetAttack(wave, &box);
        wave->hit.flags |= HIT_NO_DAMAGE;
        wave->hit.flags &= ~HIT_NO_ATTACK;
        wave->attack = owner->attack + (owner->attack >> 2);
        ENTITY_OWNER(wave) = owner;
        wave->scrollWithBg = 1;
        wave->drawFunc = Sprite_DrawEntity;
    }
}

/**
 * @brief Move the wave with frame growth and particles, reverse horizontal
 * acceleration at 65 and disable contact after 147. Preserve the
 * double horizontal damping; delete after 171 or owner cancel.
 */
void HeadhunterWave_Update(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *owner = ENTITY_OWNER(entity);
    struct HitResult result;
    struct SingleFrameAnimation animation = sHeadhunterFrameAnim;
    if ((entity->timer & 3) == 0)
    {
        s32 x = entity->posX.whole + (RandomNumberGenerator() & 0x7FFFF) - 0x40000;
        s32 y = entity->posY.whole + (RandomNumberGenerator() & 0x7FFFF) - 0x40000;
        Effect_SpawnParticleAnim0(x, y, entity->velX.whole / 2, 0, entity->spriteLayer + 1);
    }
    if (++entity->timer == 65) ACCEL(entity) = -ACCEL(entity);
    if (entity->timer == 100) entity->ext.headhunterEffect.frame++;
    if (entity->timer == 106) entity->ext.headhunterEffect.frame++;
    if (entity->timer == 148) entity->ext.headhunterEffect.frame = 0x26;
    if (entity->timer == 154) entity->ext.headhunterEffect.frame = 0x28;
    if (entity->timer == 160) entity->ext.headhunterEffect.frame = 0x2A;
    if (entity->timer == 166) entity->ext.headhunterEffect.frame = 0x32;
    if (entity->timer > 147)
    {
        /* the original damps the horizontal velocity twice */
        EntityDampVelocityX(entity, 0x10);
        EntityDampVelocityX(entity, 0x10);
    }
    if (entity->timer <= 36 && (entity->timer & 3) == 0 && (s8)entity->ext.headhunterEffect.frame <= 47)
        entity->ext.headhunterEffect.frame++;
    EntityAccelerateAndMove(entity, 0x40000);
    Anim_Start(entity, (struct AnimScript *)&animation, 2, 1);
    animation.frame = entity->ext.headhunterEffect.frame;
    Anim_Update(entity);
    if (entity->timer > 171)
        EntityDelete(entity);
    else
    {
        if (entity->timer <= 147) Hit_CheckWithPlayer(&result, entity);
        if (OWNER_DONE(owner)) EntityDelete(entity);
    }
}

/**
 * @brief Create a bolt at the supplied position, clamping room X to
 * 0x68..0x197. Copy owner graphics, damage and palette variant 3.
 */
void Headhunter_SpawnLightningBolt(struct EwramData_EntityData *owner, s32 x, s32 y)
{
    struct EwramData_EntityData *bolt = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, HeadhunterLightningBolt_Update);
    struct BgLayerState *camera = &gEwramData->bgInfo[1];
    if (bolt != NULL)
    {
        s32 graphics;
        bolt->posX.whole = x;
        bolt->posY.whole = y;
        if (x + camera->xPos.whole < 0x680000)
            bolt->posX.whole = 0x680000 - camera->xPos.whole;
        if (bolt->posX.whole + camera->xPos.whole > 0x1970000)
            bolt->posX.whole = 0x1970000 - camera->xPos.whole;
        bolt->flipX = RandomNumberGenerator() % 2;
        bolt->spriteLayer = owner->spriteLayer - 3;
        graphics = owner->ext.headhunter.graphics;
        bolt->ext.headhunterEffect.graphics = graphics;
        bolt->basePalette = owner->ext.headhunter.palette3;
        Sprite_Attach(bolt, sHeadhunterSpriteSheet, graphics, bolt->basePalette);
        bolt->ext.headhunterEffect.frame = 0x1A;
        bolt->objMode = 1;
        bolt->attack = owner->attack;
        ENTITY_OWNER(bolt) = owner;
        bolt->scrollWithBg = 1;
        bolt->drawFunc = Sprite_DrawEntity;
    }
}

/**
 * @brief Alternate bolt frames and create a ground impact at timer 20.
 * Delete on signed timer expiry or owner HEADHUNTER_FLAG_NO_CONTACT.
 */
void HeadhunterLightningBolt_Update(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *owner = ENTITY_OWNER(entity);
    struct BgLayerState *camera = &gEwramData->bgInfo[1];
    struct SingleFrameAnimation animation = sHeadhunterFrameAnim;
    if (entity->timer > 8) entity->objMode = 0;
    if (entity->timer == 20)
    {
        Headhunter_SpawnLightningImpact(entity, owner, entity->posX.whole, 0xBF0000 - camera->yPos.whole);
        PlaySong(SE_LIGHTNING);
    }
    Anim_Start(entity, (struct AnimScript *)&animation, 2, 1);
    animation.frame = RandomNumberGenerator() % 2 + entity->ext.headhunterEffect.frame;
    Anim_Update(entity);
    if ((s8)entity->timer++ > 34)
        EntityDelete(entity);
    else if (OWNER_DONE(owner))
        EntityDelete(entity);
}

/**
 * @brief Create the lightning ground impact at the supplied position,
 * with a 4-by-64 attack box, contact callback and 125 percent of
 * the bolt strength; retain both bolt and boss links.
 */
void Headhunter_SpawnLightningImpact(struct EwramData_EntityData *owner, struct EwramData_EntityData *source, s32 x, s32 y)
{
    struct EwramData_EntityData *impact = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, HeadhunterLightningImpact_Update);
    struct SpriteBox box = {-2, -64, 4, 64};
    if (impact != NULL)
    {
        s32 graphics;
        impact->posX.whole = x;
        impact->posY.whole = y;
        impact->spriteLayer = owner->spriteLayer + 1;
        graphics = owner->ext.headhunter.graphics;
        impact->ext.headhunterEffect.graphics = graphics;
        impact->basePalette = owner->basePalette;
        Sprite_Attach(impact, sHeadhunterSpriteSheet, graphics, impact->basePalette);
        impact->ext.headhunterEffect.frame = 0x1C;
        Hit_Enable(impact, 8, HeadhunterLightningImpact_DamagePlayerOnContact, 0);
        HitBox_SetAttack(impact, &box);
        impact->hit.flags |= HIT_NO_ATTACK;
        impact->hit.flags |= HIT_NO_DAMAGE;
        impact->attack = owner->attack + (owner->attack >> 2);
        ENTITY_OWNER(impact) = owner;
        impact->ext.headhunterEffect.source = source;
        impact->scrollWithBg = 1;
        impact->drawFunc = Sprite_DrawEntity;
    }
}

/**
 * @brief Change impact frames, adjust hit flags at timer 8 and create
 * the short flicker at 9. Check contact until removal after 15
 * or the boss effect-cancel bit; preserve the redundant limit check.
 */
void HeadhunterLightningImpact_Update(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *owner = entity->ext.headhunterEffect.source;
    struct HitResult result;
    struct SingleFrameAnimation animation = sHeadhunterFrameAnim;
    if (++entity->timer == 5)
    {
        entity->ext.headhunterEffect.frame++;
        PlaySong(0x131);
    }
    if (entity->timer == 8)
    {
        entity->ext.headhunterEffect.frame++;
        entity->hit.flags &= ~HIT_NO_ATTACK;
    }
    if (entity->timer == 9)
        Headhunter_SpawnLightningImpactFlicker(entity, owner, entity->posX.whole, entity->posY.whole);
    if (entity->timer > 7 && RandomNumberGenerator() % 2 == 0)
    {
        if ((s8)entity->ext.headhunterEffect.frame == 30) entity->ext.headhunterEffect.frame = 31;
        else entity->ext.headhunterEffect.frame = 30;
    }
    Anim_Start(entity, (struct AnimScript *)&animation, 2, 1);
    animation.frame = entity->ext.headhunterEffect.frame;
    Anim_Update(entity);
    if (entity->timer > 15)
        EntityDelete(entity);
    else
    {
        if (entity->timer <= 32) Hit_CheckWithPlayer(&result, entity);
        if (OWNER_DONE(owner)) EntityDelete(entity);
    }
}

/**
 * @brief Create the short impact flicker at the supplied position,
 * copying impact graphics and retaining its boss link for cancel.
 */
void Headhunter_SpawnLightningImpactFlicker(struct EwramData_EntityData *owner, struct EwramData_EntityData *source, s32 x, s32 y)
{
    struct EwramData_EntityData *effect = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, HeadhunterLightningImpactFlicker_Update);
    if (effect != NULL)
    {
        s32 graphics;
        effect->posX.whole = x;
        effect->posY.whole = y;
        effect->flipX = RandomNumberGenerator() % 2;
        effect->spriteLayer = owner->spriteLayer - 1;
        graphics = owner->ext.headhunter.graphics;
        effect->ext.headhunterEffect.graphics = graphics;
        effect->basePalette = owner->basePalette;
        Sprite_Attach(effect, sHeadhunterSpriteSheet, graphics, effect->basePalette);
        effect->ext.headhunterEffect.frame = 0x20;
        effect->attack = owner->attack;
        ENTITY_OWNER(effect) = owner;
        effect->ext.headhunterEffect.source = source;
        effect->scrollWithBg = 1;
        effect->drawFunc = Sprite_DrawEntity;
    }
}

/**
 * @brief Orbit the stored anchor with increasing angular speed, expand
 * the radius after timer 25 and compensate for camera movement.
 * Advance animation every other update; remove on completion/cancel.
 */
void HeadhunterOrbitingParticle_Update(struct EwramData_EntityData *entity)
{
    struct BgLayerState *camera = &gEwramData->bgInfo[1];
    struct EwramData_EntityData *source = entity->ext.headhunterEffect.source;
    s32 x, y, radius;
    if (entity->accelY.whole <= 0x3FF)
        entity->accelY.whole += 0x10;
    entity->accelX.whole += entity->accelY.whole;
    radius = 0x4000;
    x = Sin(entity->accelX.whole + radius);
    y = Sin(entity->accelX.whole);
    if (entity->timer <= 25)
    {
        radius = 0x200000;
        x = FixedMultiply(x, radius);
        y = FixedMultiply(y, radius);
    }
    else
    {
        s32 offset = (entity->timer - 26) << 16;
        x = FixedMultiply(x, offset + 0x200000);
        y = FixedMultiply(y, ((entity->timer - 26) << 16) + 0x200000);
    }
    entity->posX.whole = entity->velX.whole + x;
    entity->posY.whole = entity->velY.whole + y;
    entity->posX.whole += entity->ext.headhunterOrbit.cameraX - camera->xPos.whole;
    entity->posY.whole += entity->ext.headhunterOrbit.cameraY - camera->yPos.whole;
    if (entity->timer++ & 1)
        Anim_Update(entity);
    if (entity->animDone)
        EntityDelete(entity);
    else if (OWNER_DONE(source))
        EntityDelete(entity);
}

/* Headhunter attack follower, burst shots and segmented extending attack.
 * The affine tip extends and retracts along an angle with ten linked
 * segments. */

#undef OFFSET_X
#undef OFFSET_Y
#define SPEED(e) ((e)->accelX.whole)

/**
 * @brief Create the animation-0x16 effect that follows the owner for
 * the supplied signed countdown, using palette variant 3.
 */
void Headhunter_SpawnAttackFollower(struct EwramData_EntityData *owner, s32 timer)
{
    struct EwramData_EntityData *effect = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, HeadhunterAttackFollower_Update);
    if (effect != NULL)
    {
        s32 graphics;
        effect->flipX = owner->flipX;
        effect->spriteLayer = owner->spriteLayer;
        graphics = owner->ext.headhunter.graphics;
        effect->basePalette = owner->ext.headhunter.palette3;
        Sprite_Attach(effect, sHeadhunterSpriteSheet, graphics, effect->basePalette);
        Anim_StartIndexed(effect, 0x16, 2, 0);
        Anim_Update(effect);
        effect->timer = timer;
        ENTITY_OWNER(effect) = owner;
        effect->scrollWithBg = 0;
        effect->drawFunc = Sprite_DrawEntity;
    }
}

/**
 * @brief Create a burst shot at the owner-relative offset with supplied
 * velocity, an 8-by-8 attack box and its distinct contact callback.
 */
void Headhunter_SpawnBurstShot(struct EwramData_EntityData *owner, s32 x, s32 y, s32 vx, s32 vy)
{
    struct EwramData_EntityData *shot = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, HeadhunterBurstShot_Update);
    struct SpriteBox box = {-4, -4, 8, 8};
    if (shot != NULL)
    {
        s32 graphics;
        shot->posX.whole = owner->posX.whole + x;
        shot->posY.whole = owner->posY.whole + y;
        shot->velX.whole = vx;
        shot->velY.whole = vy;
        shot->spriteLayer = owner->spriteLayer - 1;
        graphics = owner->ext.headhunter.graphics;
        shot->ext.headhunterEffect.graphics = graphics;
        shot->basePalette = owner->ext.headhunter.palette3;
        Sprite_Attach(shot, sHeadhunterSpriteSheet, graphics, shot->basePalette);
        shot->ext.headhunterEffect.frame = 0x54;
        Hit_Enable(shot, 8, HeadhunterBurstShot_DamagePlayerOnContact, 0);
        HitBox_SetAttack(shot, &box);
        shot->hit.flags |= HIT_NO_DAMAGE;
        shot->hit.flags &= ~HIT_NO_ATTACK;
        shot->attack = owner->attack;
        ENTITY_OWNER(shot) = owner;
        shot->scrollWithBg = 1;
        shot->drawFunc = Sprite_DrawEntity;
    }
}

/**
 * @brief Damp and move the shot, grow the frame and attack box at
 * timers 20 and 40 and check contact until removal after timer 59.
 */
void HeadhunterBurstShot_Update(struct EwramData_EntityData *entity)
{
    struct HitResult result;
    struct SingleFrameAnimation animation = sHeadhunterFrameAnim;
    struct SpriteBox box1 = {-7, -7, 14, 14};
    struct SpriteBox box2 = {-11, -11, 22, 22};
    EntityDampVelocityX(entity, 0x20);
    EntityDampVelocityY(entity, 0x20);
    entity->flipX = RandomNumberGenerator() % 2;
    entity->flipY = RandomNumberGenerator() % 2;
    EntityAccelerateAndMove(entity, 0x40000);
    if (entity->timer == 20)
    {
        entity->ext.headhunterEffect.frame = 0x55;
        HitBox_SetAttack(entity, &box1);
    }
    if (entity->timer == 40)
    {
        entity->ext.headhunterEffect.frame = 0x56;
        HitBox_SetAttack(entity, &box2);
    }
    Anim_Start(entity, (struct AnimScript *)&animation, 2, 1);
    animation.frame = entity->ext.headhunterEffect.frame;
    Anim_Update(entity);
    if (entity->timer++ > 59)
        EntityDelete(entity);
    else
        Hit_CheckWithPlayer(&result, entity);
}

/**
 * @brief Create the affine attack tip and ten segments at the supplied offset
 * and angle.
 */
void Headhunter_SpawnExtendingAttack(struct EwramData_EntityData *owner, s32 x, s32 y, s32 angle)
{
    struct EwramData_EntityData *head = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, HeadhunterAttackTip_Update);
    struct BgLayerState *camera = &gEwramData->bgInfo[1];
    struct SpriteBox box = {-1, -1, 3, 3};
    struct SingleFrameAnimation animation = sHeadhunterAttackTipFrameAnim;
    u16 slot;
    s32 graphics;
    s32 i;
    if (head == NULL) return;
    head->posX.whole = owner->posX.whole + x;
    head->posY.whole = owner->posY.whole + y;
    head->ext.headhunterWhip.baseX = owner->posX.whole + x + camera->xPos.whole;
    head->ext.headhunterWhip.baseY = owner->posY.whole + y + camera->yPos.whole;
    head->ext.headhunterWhip.offsetX = 0;
    head->ext.headhunterWhip.offsetY = 0;
    ANGLE(head) = angle;
    SPEED(head) = 0x40000;
    head->spriteLayer = owner->spriteLayer - 1;
    graphics = owner->ext.headhunter.graphics;
    head->basePalette = owner->ext.headhunter.palette2;
    Sprite_Attach(head, sHeadhunterSpriteSheet, graphics, head->basePalette);
    Anim_Start(head, (struct AnimScript *)&animation, 2, 1);
    Anim_Update(head);
    slot = ObjAffine_Alloc(1);
    if ((s16)slot < 0)
    {
        EntityDelete(head);
        return;
    }
    head->affineIndex = slot;
    head->affine = 1;
    ObjAffine_SetBiased(0, 0x10000, 0x10000, head->flipX, head->flipY, head->affineIndex);
    Hit_Enable(head, 8, HeadhunterAttackTip_DamagePlayerOnContact, HeadhunterAttackTip_OnHit);
    HitBox_SetAttack(head, &box);
    HitBox_SetBody(head, &box);
    head->hit.flags &= ~HIT_NO_DAMAGE;
    head->hit.flags &= ~HIT_NO_ATTACK;
    head->attack = owner->attack;
    ENTITY_OWNER(head) = owner;
    head->scrollWithBg = 0;
    head->drawFunc = Sprite_DrawEntity;
    for (i = 0; i < 10; i++)
    {
        if (!Headhunter_CreateAttackSegment(owner, head, i))
        {
            ObjAffine_Free(head->affineIndex);
            EntityDelete(head);
            owner->subState++;
            return;
        }
    }
}

/**
 * @brief Wait, extend along the stored angle, decelerate through reversal
 * and retract. Advance the owner substate on return; free the affine
 * slot on finish or owner defeat. Share contact history with the boss.
 */
void HeadhunterAttackTip_Update(struct EwramData_EntityData *head)
{
    struct EwramData_EntityData *owner = ENTITY_OWNER(head);
    struct BgLayerState *camera = &gEwramData->bgInfo[1];
    struct HitResult result;
    struct SingleFrameAnimation animation = sHeadhunterAttackTipFrameAnim;
    s32 x, y;
    if (owner->state == HEADHUNTER_STATE_DEATH)
    {
        ObjAffine_Free(head->affineIndex);
        EntityDelete(head);
        return;
    }
    if (head->subState == HEADHUNTER_TIP_WAIT)
    {
        head->posX.whole = head->ext.headhunterWhip.baseX + head->ext.headhunterWhip.offsetX - camera->xPos.whole;
        head->posY.whole = head->ext.headhunterWhip.baseY + head->ext.headhunterWhip.offsetY - camera->yPos.whole;
        if (head->timer++ > 14)
        {
            head->subState++;
            head->timer = 0;
            PlaySong(SE_SWING);
        }
    }
    else if (head->subState == HEADHUNTER_TIP_EXTEND)
    {
        x = Cos(ANGLE(head));
        y = Sin(ANGLE(head));
        x = FixedMultiply(x, SPEED(head));
        y = FixedMultiply(y, SPEED(head));
        head->ext.headhunterWhip.offsetX += x;
        head->ext.headhunterWhip.offsetY += y;
        head->posX.whole = head->ext.headhunterWhip.baseX + head->ext.headhunterWhip.offsetX - camera->xPos.whole;
        head->posY.whole = head->ext.headhunterWhip.baseY + head->ext.headhunterWhip.offsetY - camera->yPos.whole;
        if (head->timer++ > 14)
        {
            head->subState++;
            head->timer = 0;
        }
    }
    else if (head->subState == HEADHUNTER_TIP_DECELERATE)
    {
        SPEED(head) -= 0x8000;
        x = Cos(ANGLE(head));
        y = Sin(ANGLE(head));
        x = FixedMultiply(x, SPEED(head));
        y = FixedMultiply(y, SPEED(head));
        head->ext.headhunterWhip.offsetX += x;
        head->ext.headhunterWhip.offsetY += y;
        head->posX.whole = head->ext.headhunterWhip.baseX + head->ext.headhunterWhip.offsetX - camera->xPos.whole;
        head->posY.whole = head->ext.headhunterWhip.baseY + head->ext.headhunterWhip.offsetY - camera->yPos.whole;
        if (SPEED(head) <= -0x40000) head->subState++;
    }
    else if (head->subState == HEADHUNTER_TIP_RETRACT)
    {
        x = Cos(ANGLE(head));
        y = Sin(ANGLE(head));
        x = FixedMultiply(x, SPEED(head));
        y = FixedMultiply(y, SPEED(head));
        head->ext.headhunterWhip.offsetX += x;
        head->ext.headhunterWhip.offsetY += y;
        head->posX.whole = head->ext.headhunterWhip.baseX + head->ext.headhunterWhip.offsetX - camera->xPos.whole;
        head->posY.whole = head->ext.headhunterWhip.baseY + head->ext.headhunterWhip.offsetY - camera->yPos.whole;
        if ((head->ext.headhunterWhip.offsetX < 0 ? -head->ext.headhunterWhip.offsetX : head->ext.headhunterWhip.offsetX) < 0x40000
            && (head->ext.headhunterWhip.offsetY < 0 ? -head->ext.headhunterWhip.offsetY : head->ext.headhunterWhip.offsetY) < 0x40000)
            head->subState++;
    }
    else if (head->subState == HEADHUNTER_TIP_END)
    {
        head->subState++;
        owner->subState++;
        head->hidden = 1;
        return;
    }
    else if (head->subState == HEADHUNTER_TIP_DONE)
    {
        ObjAffine_Free(head->affineIndex);
        EntityDelete(head);
        head->subState++;
        return;
    }
    Anim_Start(head, (struct AnimScript *)&animation, 2, 1);
    Anim_Update(head);
    ObjAffine_SetBiased(ANGLE(head), 0x10000, 0x10000, head->flipX, head->flipY, head->affineIndex);
    Hit_CheckWithPlayerSharedHistory(&result, head, owner);
}

/**
 * @brief Create one indexed affine segment linked to the attack tip
 * and boss, with both contact and forwarded-damage callbacks.
 * Return NULL on entity or affine allocation failure.
 */
struct EwramData_EntityData *Headhunter_CreateAttackSegment(struct EwramData_EntityData *owner, struct EwramData_EntityData *parent, s32 index)
{
    struct EwramData_EntityData *segment = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, HeadhunterAttackSegment_Update);
    struct SpriteBox box = {-1, -1, 3, 3};
    struct SingleFrameAnimation animation = sHeadhunterAttackSegmentFrameAnim;
    u16 slot;
    s32 graphics;
    if (segment == NULL) return NULL;
    segment->posX.whole = parent->posX.whole;
    segment->posY.whole = parent->posY.whole;
    segment->ext.headhunterWhipSegment.index = index;
    segment->spriteLayer = parent->spriteLayer + 1;
    graphics = owner->ext.headhunter.graphics;
    segment->basePalette = owner->ext.headhunter.palette2;
    Sprite_Attach(segment, sHeadhunterSpriteSheet, graphics, segment->basePalette);
    Anim_Start(segment, (struct AnimScript *)&animation, 2, 1);
    Anim_Update(segment);
    slot = ObjAffine_Alloc(1);
    if ((s16)slot < 0)
    {
        EntityDelete(segment);
        return NULL;
    }
    segment->affineIndex = slot;
    segment->affine = 1;
    ObjAffine_SetBiased(0, 0x10000, 0x10000, segment->flipX, segment->flipY, segment->affineIndex);
    Hit_Enable(segment, 8, HeadhunterAttackSegment_DamagePlayerOnContact, HeadhunterAttackSegment_OnHit);
    HitBox_SetAttack(segment, &box);
    HitBox_SetBody(segment, &box);
    segment->hit.flags &= ~HIT_NO_DAMAGE;
    segment->hit.flags &= ~HIT_NO_ATTACK;
    segment->attack = owner->attack;
    ENTITY_OWNER(segment) = owner;
    segment->ext.headhunterWhipSegment.tip = parent;
    segment->scrollWithBg = 0;
    segment->drawFunc = Sprite_DrawEntity;
    return segment;
    return NULL;
}

/**
 * @brief Place the segment at index/10 of the tip displacement from
 * its stored room-space base. Share boss contact history and free
 * the affine slot on boss defeat or tip substate 5.
 */
void HeadhunterAttackSegment_Update(struct EwramData_EntityData *segment)
{
    struct EwramData_EntityData *owner = ENTITY_OWNER(segment);
    struct EwramData_EntityData *parent = segment->ext.headhunterWhipSegment.tip;
    struct BgLayerState *camera = &gEwramData->bgInfo[1];
    struct HitResult result;
    struct SingleFrameAnimation animation = sHeadhunterAttackSegmentFrameAnim;
    if (owner->state == HEADHUNTER_STATE_DEATH || parent->subState == HEADHUNTER_TIP_DONE)
    {
        ObjAffine_Free(segment->affineIndex);
        EntityDelete(segment);
        return;
    }
    segment->posX.whole = parent->ext.headhunterWhip.baseX + parent->ext.headhunterWhip.offsetX * segment->ext.headhunterWhipSegment.index / 10 - camera->xPos.whole;
    segment->posY.whole = parent->ext.headhunterWhip.baseY + parent->ext.headhunterWhip.offsetY * segment->ext.headhunterWhipSegment.index / 10 - camera->yPos.whole;
    Anim_Start(segment, (struct AnimScript *)&animation, 2, 1);
    Anim_Update(segment);
    ObjAffine_SetBiased(parent->velX.whole, 0x10000, 0x10000, segment->flipX, segment->flipY, segment->affineIndex);
    Hit_CheckWithPlayerSharedHistory(&result, segment, owner);
}

/**
 * @brief Follow and animate at the owner position until the signed
 * countdown expires or the owner sets HEADHUNTER_FLAG_NO_CONTACT.
 */
void HeadhunterAttackFollower_Update(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *owner = ENTITY_OWNER(entity);
    entity->posX.whole = owner->posX.whole;
    entity->posY.whole = owner->posY.whole;
    Anim_Update(entity);
    if ((s8)entity->timer-- <= 0)
        EntityDelete(entity);
    else if (OWNER_DONE(owner))
        EntityDelete(entity);
}

/**
 * @brief Apply stored wave damage with effect type 0 and flags 1. Same as
 * PopUpTrapSmall_OnPlayerContact.
 */
void HeadhunterWave_DamagePlayerOnContact(struct EwramData_EntityData *entity)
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
 * @brief Randomize among three frames through signed timer 49, then remove.
 */
void HeadhunterLightningBurstFlicker_Update(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *owner = ENTITY_OWNER(entity);
    struct SingleFrameAnimation animation = sHeadhunterFrameAnim;
    Anim_Start(entity, (struct AnimScript *)&animation, 2, 1);
    animation.frame = entity->ext.headhunterEffect.frame + RandomNumberGenerator() % 3;
    Anim_Update(entity);
    if ((s8)entity->timer++ > 49)
        EntityDelete(entity);
    else if (OWNER_DONE(owner))
    {
        ObjAffine_Free(entity->affineIndex);
        EntityDelete(entity);
    }
}

/**
 * @brief Apply stored lightning impact damage with effect type 8
 * and flags 0.
 */
void HeadhunterLightningImpact_DamagePlayerOnContact(struct EwramData_EntityData *entity)
{
    struct PlayerContactDamage contactDamage;

    contactDamage.attack = entity->attack;
    contactDamage.attributes = 8;
    contactDamage.unused = 0;
    contactDamage.reaction = 0;
    contactDamage.sourceX = entity->posX.whole;
    contactDamage.sourceY = entity->posY.whole;
    Player_ApplyContactDamage(&contactDamage);
}

/**
 * @brief Randomize between two frames and remove after signed timer 7
 * or when the retained boss sets HEADHUNTER_FLAG_NO_CONTACT.
 */
void HeadhunterLightningImpactFlicker_Update(struct EwramData_EntityData *entity)
{
    struct SingleFrameAnimation animation = sHeadhunterFrameAnim;
    struct EwramData_EntityData *owner = entity->ext.headhunterEffect.source;
    Anim_Start(entity, (struct AnimScript *)&animation, 2, 1);
    animation.frame = RandomNumberGenerator() % 2 + entity->ext.headhunterEffect.frame;
    Anim_Update(entity);
    if ((s8)entity->timer++ > 7)
        EntityDelete(entity);
    else if (OWNER_DONE(owner))
        EntityDelete(entity);
}
/**
 * @brief Create an orbiting particle with the supplied initial angle, an owner-
 * relative anchor and stored camera offsets.
 */
void Headhunter_SpawnOrbitingParticle(struct EwramData_EntityData *owner, struct EwramData_EntityData *source, s32 x, s32 y, s32 speed)
{
    struct BgLayerState *camera = &gEwramData->bgInfo[1];
    struct EwramData_EntityData *effect = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, HeadhunterOrbitingParticle_Update);
    if (effect != NULL)
    {
        s32 graphics;
        effect->velX.whole = owner->posX.whole + x;
        effect->velY.whole = owner->posY.whole + y;
        effect->accelX.whole = speed;
        effect->accelY.whole = 0x100;
        effect->ext.headhunterOrbit.cameraX = camera->xPos.whole;
        effect->ext.headhunterOrbit.cameraY = camera->yPos.whole;
        effect->flipX = RandomNumberGenerator() % 2;
        effect->flipY = 1;
        effect->spriteLayer = owner->spriteLayer - 1;
        graphics = ObjGfx_Find(sCommonObjectGfx);
        Sprite_Attach(effect, sCommonObjectSpriteSheet, graphics, 7);
        Anim_StartIndexed(effect, 0, 0, 0);
        Anim_Update(effect);
        ENTITY_OWNER(effect) = owner;
        effect->ext.headhunterEffect.source = source;
        effect->scrollWithBg = 0;
        effect->drawFunc = Sprite_DrawEntity;
    }
}

/**
 * @brief Apply stored burst-shot damage with effect type 0x40
 * and flags 0. Same as PoisonWorm_DamagePlayerOnContact.
 */
void HeadhunterBurstShot_DamagePlayerOnContact(struct EwramData_EntityData *entity)
{
    struct PlayerContactDamage contactDamage;

    contactDamage.attack = entity->attack;
    contactDamage.attributes = 0x40;
    contactDamage.unused = 0;
    contactDamage.reaction = 0;
    contactDamage.sourceX = entity->posX.whole;
    contactDamage.sourceY = entity->posY.whole;
    Player_ApplyContactDamage(&contactDamage);
}

/**
 * @brief Apply stored attack-tip damage with effect type 0
 * and flags 1.
 */
void HeadhunterAttackTip_DamagePlayerOnContact(struct EwramData_EntityData *entity)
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
 * @brief Temporarily resolve boss damage at the struck tip position, restore
 * boss coordinates, display the number on the tip and forward resolved damage
 * to the boss phase handler. Same as ManticoreTail_OnHit.
 */
void HeadhunterAttackTip_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit)
{
    struct EwramData_EntityData *headhunter = ENTITY_OWNER(entity);
    s32 oldX = headhunter->posX.whole;
    s32 oldY = headhunter->posY.whole;
    s16 damage;
    s16 attackPower;

    headhunter->posX.whole = entity->posX.whole;
    headhunter->posY.whole = entity->posY.whole;
    attackPower = Player_CalculateAttackPower(hit[2]);
    damage = Hit_ResolveDamage(ENTITY_OWNER(entity), (struct EwramData_EntityData *)attacker, hit, attackPower);
    headhunter->posX.whole = oldX;
    headhunter->posY.whole = oldY;
    Entity_ShowDamage(entity, (s16)damage, 0);
    Headhunter_ApplyResolvedDamage(ENTITY_OWNER(entity), attacker, hit, damage);
}

/**
 * @brief Apply stored attack-segment damage with effect type 0
 * and flags 1. Same as PopUpTrapSmall_OnPlayerContact.
 */
void HeadhunterAttackSegment_DamagePlayerOnContact(struct EwramData_EntityData *entity)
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
 * @brief Temporarily resolve boss damage at the struck segment position,
 * restore boss coordinates, display the number on that segment and forward
 * resolved damage to the boss phase handler. Same as ManticoreTail_OnHit.
 */
void HeadhunterAttackSegment_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit)
{
    struct EwramData_EntityData *headhunter = ENTITY_OWNER(entity);
    s32 oldX = headhunter->posX.whole;
    s32 oldY = headhunter->posY.whole;
    s16 damage;
    s16 attackPower;

    headhunter->posX.whole = entity->posX.whole;
    headhunter->posY.whole = entity->posY.whole;
    attackPower = Player_CalculateAttackPower(hit[2]);
    damage = Hit_ResolveDamage(ENTITY_OWNER(entity), (struct EwramData_EntityData *)attacker, hit, attackPower);
    headhunter->posX.whole = oldX;
    headhunter->posY.whole = oldY;
    Entity_ShowDamage(entity, (s16)damage, 0);
    Headhunter_ApplyResolvedDamage(ENTITY_OWNER(entity), attacker, hit, damage);
}

/**
 * @brief Apply stored body contact damage with effect type 0 and
 * flags 1 only for phase 3; other phases use flags 0.
 */
void Headhunter_DamagePlayerOnContact(struct EwramData_EntityData *entity)
{
    struct PlayerContactDamage effect;
    effect.attack = entity->attack;
    effect.attributes = 0;
    effect.unused = 0;
    if (entity->ext.headhunter.formPhase != 3)
        effect.reaction = 0;
    else
        effect.reaction = 1;
    effect.sourceX = entity->posX.whole;
    effect.sourceY = entity->posY.whole;
    Player_ApplyContactDamage(&effect);
}

/**
 * @brief Resolve and display root body damage, then forward it to
 * the phase-aware resolved-damage helper. Same as Manticore_OnHit.
 */
void Headhunter_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit)
{
    s16 damage = Hit_ResolveDamage(entity, (struct EwramData_EntityData *)attacker, hit, Player_CalculateAttackPower(hit[2]));

    Entity_ShowDamage(entity, (s16)damage, 0);
    Headhunter_ApplyResolvedDamage(entity, attacker, hit, damage);
}
