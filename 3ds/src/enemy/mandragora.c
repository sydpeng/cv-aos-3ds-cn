/*
 * Mandragora: body, linked and terminal parts, death parts.
 */
#include "core.h"
#include "graphics.h"
#include "structs/ewram.h"
#include "sound.h"
#include "entity_util.h"
#include "enemy_common.h"
#include "entity_common.h"
#include "math_anim.h"
#include "obj_gfx.h"
#include "obj_palette.h"
#include "palette.h"
#include "data/data_118B48.h"
#include "data/data_4F1444.h"
#include "hitbox.h"
#include "constants/songs.h"

void Mandragora_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit);
s32 Mandragora_CreateLinkedPart(struct EwramData_EntityData *);
void MandragoraPart_Update(struct EwramData_EntityData *);
void MandragoraPart_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit);
s32 Mandragora_CreateTerminalPart(struct EwramData_EntityData *);
void MandragoraTerminalPart_Update(struct EwramData_EntityData *);
void Mandragora_SpawnDeathParts(struct EwramData_EntityData *);
void Mandragora_RequestLinkedDeletion(struct EwramData_EntityData *);
void MandragoraDeathPart_Update(struct EwramData_EntityData *entity);
void Mandragora_UpdateBestiaryPreview(struct EwramData_EntityData *entity);

/* States of Mandragora (entity->state), named after the update function the dispatcher calls. */
enum {
    MANDRAGORA_STATE_WAIT = 1,
    MANDRAGORA_STATE_SCREAM = 2,
    MANDRAGORA_STATE_PREVIEW = 3,
    MANDRAGORA_STATE_DEATH = 240,
};

/* States of MandragoraPart (entity->state). */
enum {
    MANDRAGORA_PART_STATE_HIDDEN = 0,
    MANDRAGORA_PART_STATE_APPEAR = 1,
    MANDRAGORA_PART_STATE_SCREAM = 2,
    MANDRAGORA_PART_STATE_DEATH = 240,
    MANDRAGORA_PART_STATE_RETRACT = 241,
};

/* States of MandragoraTip (entity->state). */
enum {
    MANDRAGORA_TIP_STATE_HIDDEN = 0,
    MANDRAGORA_TIP_STATE_APPEAR = 1,
    MANDRAGORA_TIP_STATE_WAIT = 2,
    MANDRAGORA_TIP_STATE_SCREAM = 3,
    MANDRAGORA_TIP_STATE_RETRACT = 240,
};

/* entity->subState of Mandragora_UpdateWait */
enum {
    MANDRAGORA_WAIT_START = 0,
    MANDRAGORA_WAIT_WAIT_FOR_TARGET = 1,
    MANDRAGORA_WAIT_END = 2,
};

/* entity->subState of Mandragora_UpdateScream */
enum {
    MANDRAGORA_SCREAM_PULL_OUT = 0,
    MANDRAGORA_SCREAM_SCREAM = 1,
};

/* Mandragora graphics, room setup and linked part. */
void EnemyMandragoraCreate(struct EwramData_EntityData *entity)
{
    void *palette=sMandragoraPalette;
    void *sprite=sMandragoraSpriteSheet;
    u8 *graphics=sMandragoraGfx;
    if(!Entity_LoadGraphics(entity,graphics,palette,0,sprite))
    {
        EntityDelete(entity);
        return;
    }
    Anim_StartIndexed(entity,0,0,1);
    Anim_Update(entity);
    if (gEwramData->gameState.bestiaryPreview)
    {
        entity->state=MANDRAGORA_STATE_PREVIEW;
        entity->stage=0;
        entity->subState=0;
        return;
    }
    entity->spriteLayer=17;
    Enemy_ResetFromTemplate(entity);
    entity->state = MANDRAGORA_STATE_WAIT;
    entity->stage=0;
    entity->subState=0;
    Entity_EnableBoxes(entity,Enemy_OnContact, Mandragora_OnHit);
    Entity_SnapToGround(entity);
    if(!Mandragora_CreateLinkedPart(entity))
    {
        EntityDelete(entity);
        return;
    }
    entity->enemyFlags|=ENEMY_FLAG_NAME_SHOWN;
}

/**
 * @brief Create the intermediate part with copied combat properties and
 * shared graphics, link both slot indices and create its terminal part.
 * Return 1 on success; delete the intermediate part and return 0 on failure.
 */
s32 Mandragora_CreateLinkedPart(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *part=Entity_CreateObject(MandragoraPart_Update);
    if(part)
    {
        void *sprite;
        s32 graphics;
        ENTITY_PARENT_INDEX(part)=ENTITY_INDEX(entity);
        entity->ext.mandragora.linkIndex=ENTITY_INDEX(part);
        part->spriteLayer=entity->spriteLayer-1;
        part->basePalette=entity->basePalette;
        part->flipX=entity->flipX;
        part->posX.whole=entity->posX.whole;
        part->posY.whole=entity->posY.whole;
        part->scrollWithBg=1;
        part->spawnIndex=entity->spawnIndex;
        part->enemyId=entity->enemyId;
        part->hp=entity->hp;
        part->mp=entity->mp;
        part->attack=entity->attack;
        part->defense=entity->defense;
        part->drawFunc=Sprite_DrawEntity;
        sprite=sMandragoraSpriteSheet;
        graphics=Sprite_GetTileSlot(entity);
        Sprite_Attach(part,sprite,graphics,part->basePalette);
        Anim_StartIndexed(part,3,0,1);
        Anim_Update(part);
        Entity_EnableBoxes(part,Enemy_OnContact, MandragoraPart_OnHit);
        if(Mandragora_CreateTerminalPart(part))
            return 1;
        EntityDelete(part);
    }
    return 0;
}

/**
 * @brief Coordinate the root owner and terminal part through activation,
 * scream timing and recovery. A defeated intermediate part drops owner
 * rewards and marks owner flags; exact visual identity remains unresolved.
 */
void MandragoraPart_Update(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *owner=&gEwramData->entityData[ENTITY_PARENT_INDEX(entity)];
    struct EwramData_EntityData *tip=&gEwramData->entityData[entity->ext.mandragora.linkIndex];
    switch(entity->state)
    {
        case MANDRAGORA_PART_STATE_HIDDEN:
            if(entity->subState==0)
            {
                entity->posX.whole=owner->posX.whole;
                entity->posY.whole=owner->posY.whole;
                entity->subState++;
                entity->stage=0;
                entity->hidden=1;
            }
            break;
        case MANDRAGORA_PART_STATE_APPEAR:
            if(entity->subState==0)
            {
                owner->ext.mandragora.flags|=MANDRAGORA_FLAG_APPEARED;
                entity->hp=owner->hp;
                if(entity->animScriptIndex!=3)
                    Anim_StartIndexed(entity,3,0,1);
                entity->state++;
                entity->stage=0;
                entity->subState=0;
                entity->hidden=0;
                PlaySong(0x83);
            }
        case MANDRAGORA_PART_STATE_SCREAM:
            if(entity->subState==0)
            {
                tip->state=MANDRAGORA_TIP_STATE_APPEAR;
                tip->stage=0;
                tip->subState=0;
                entity->subState++;
                entity->stage=0;
                entity->timer=32;
            }
            if(--entity->timer==0xFF)
            {
                entity->state=MANDRAGORA_PART_STATE_RETRACT;
                entity->stage=0;
                entity->subState=0;
            }
            break;
        case MANDRAGORA_PART_STATE_DEATH:
            PlaySong(SE_ENEMY_DEATH_SOFT);
            Enemy_DropRewards(owner);
            entity->state=MANDRAGORA_PART_STATE_RETRACT;
            entity->stage=0;
            entity->subState=0;
            owner->ext.mandragora.flags|=MANDRAGORA_FLAG_KILLED;
        case MANDRAGORA_PART_STATE_RETRACT:
            if(entity->subState==0)
            {
                if(owner->ext.mandragora.flags&MANDRAGORA_FLAG_KILLED)
                {
                    tip->state=MANDRAGORA_TIP_STATE_HIDDEN;
                    tip->stage=0;
                    tip->subState=0;
                }
                owner->ext.mandragora.flags|=MANDRAGORA_FLAG_RETRACTING;
                entity->drawSkip=1;
                entity->subState++;
                entity->stage=0;
            }
            if((u8)((u32)entity->timer++%7)==0 && (owner->ext.mandragora.flags&MANDRAGORA_FLAG_KILLED))
            {
                s32 x=-0x80000;
                if(entity->flipX)
                    x=-x;
                Effect_SpawnRandom(entity->posX.whole+x,entity->posY.whole-0x140000,0x100000,0x100000,entity->spriteLayer+1);
            }
            if(entity->animDone)
            {
                entity->state=MANDRAGORA_PART_STATE_HIDDEN;
                entity->stage=0;
                entity->subState=0;
            }
            break;
    }
    if(entity->state!=MANDRAGORA_PART_STATE_HIDDEN)
    {
        Anim_Update(entity);
        if(entity->state<=0xEF)
            Enemy_CheckHitPlayer(entity);
    }
}

/**
 * @brief Create the terminal part with shared graphics and copied combat
 * properties, store both slot links and configure its attack box.
 * Return 1 on success or 0 on entity allocation failure.
 */
s32 Mandragora_CreateTerminalPart(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *part=Entity_CreateObject(MandragoraTerminalPart_Update);
    if(!part)
        return 0;
    {
        void *sprite;
        s32 graphics;
        ENTITY_PARENT_INDEX(part)=ENTITY_INDEX(entity);
        entity->ext.mandragora.linkIndex=ENTITY_INDEX(part);
        part->spriteLayer=entity->spriteLayer+1;
        part->basePalette=entity->basePalette;
        part->flipX=entity->flipX;
        part->posX.whole=entity->posX.whole;
        part->posY.whole=entity->posY.whole;
        part->hp=entity->hp;
        part->mp=entity->mp;
        part->attack=entity->attack;
        part->defense=entity->defense;
        part->scrollWithBg=1;
        part->drawFunc=Sprite_DrawEntity;
        part->roomActive=1;
        sprite=sMandragoraSpriteSheet;
        graphics=Sprite_GetTileSlot(entity);
        Sprite_Attach(part,sprite,graphics,part->basePalette);
        Anim_StartIndexed(part,4,0,1);
        Anim_Update(part);
        Hit_Enable(part,8,Enemy_OnContact,0);
        HitBox_SetAttackRaw(part,sMandragoraAttackBox[0]);
        part->objMode=1;
        return 1;
    }
}

/**
 * @brief Sequence the scream animation, BG/OBJ palette flashes, expanded attack
 * box and root owner MANDRAGORA_FLAG_TIP_ATTACK. Reset when the intermediate part finishes.
 */
void MandragoraTerminalPart_Update(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *part=&gEwramData->entityData[ENTITY_PARENT_INDEX(entity)];
    struct EwramData_EntityData *owner=&gEwramData->entityData[ENTITY_PARENT_INDEX(part)];
    if(!entity->roomActive)
    {
        BgPalette_StopColorFade();
        ObjPalette_StopColorFade();
        return;
    }
    if(part->updateFunc==NULL || owner->updateFunc==NULL)
        return;
    switch(entity->state)
    {
        case MANDRAGORA_TIP_STATE_HIDDEN:
        {
            s32 state=entity->subState;
            if(state==0)
            {
                BgPalette_StopColorFade();
                ObjPalette_StopColorFade();
                entity->posX.whole=part->posX.whole;
                entity->posY.whole=part->posY.whole;
                entity->subState++;
                entity->stage=state;
                entity->hidden=1;
                owner->ext.mandragora.flags&= ~MANDRAGORA_FLAG_TIP_ATTACK;
            }
            break;
        }
        case MANDRAGORA_TIP_STATE_APPEAR:
        {
            s32 state=entity->subState;
            if(state==0)
            {
                entity->hidden=0;
                if(entity->animScriptIndex!=4)
                    Anim_StartIndexed(entity,4,0,0);
                entity->subState++;
                entity->stage=state;
            }
            if(entity->animDone)
            {
                BgPalette_StartColorFade(31,31,31,0x10000,0,4);
                ObjPalette_StartColorFade(31,31,31,0x10000,0,4);
                entity->timer=4;
                entity->state++;
                entity->stage=0;
                entity->subState=0;
            }
            break;
        }
        case MANDRAGORA_TIP_STATE_WAIT:
        {
            s32 timer; s16 t = entity->timer; timer=t; if(timer) entity->timer=t-1; else
            {
                BgPalette_StartColorFade(31,31,31,0,0x10000,32);
                ObjPalette_StartColorFade(31,31,31,0,0x10000,32);
                entity->state++;
                entity->stage=timer;
                entity->subState=timer;
            }
            break;
        }
        case MANDRAGORA_TIP_STATE_SCREAM:
        {
            s32 state=entity->subState;
            if(state==0)
            {
                if(entity->animScriptIndex!=5)
                    Anim_StartIndexed(entity,5,0,1);
                HitBox_SetAttackRaw(entity,sMandragoraTerminalPartAttackBox[0]);
                entity->subState++;
                entity->stage=state;
                owner->ext.mandragora.flags|=MANDRAGORA_FLAG_TIP_ATTACK;
            }
            if(part->state>0xEF)
            {
                entity->state=MANDRAGORA_TIP_STATE_RETRACT;
                entity->stage=0;
                entity->subState=0;
            }
            break;
        }
        case MANDRAGORA_TIP_STATE_RETRACT:
            if(entity->subState==0)
            {
                if(part->state==MANDRAGORA_PART_STATE_HIDDEN)
                {
                    entity->drawSkip=2;
                    entity->timer=16;
                    entity->subState++;
                    entity->stage=0;
                }
                else
                    entity->drawSkip=1;
            }
            else if(--entity->timer==0xFF)
            {
                entity->state=MANDRAGORA_TIP_STATE_HIDDEN;
                entity->stage=0;
                entity->subState=0;
            }
            break;
    }
    if(entity->state!=MANDRAGORA_TIP_STATE_HIDDEN)
    {
        Anim_Update(entity);
        if(entity->state!=MANDRAGORA_TIP_STATE_RETRACT)
            Enemy_CheckHitPlayer(entity);
    }
}

/**
 * @brief Waiting state (MANDRAGORA_STATE_WAIT): play animation 0, then select MANDRAGORA_STATE_SCREAM
 * after the target enters the proximity box.
 */
void Mandragora_UpdateWait(struct EwramData_EntityData *entity)
{
    s32 state=entity->subState;
    switch(state)
    {
        case MANDRAGORA_WAIT_START:
            if(entity->animScriptIndex!=0)
                Anim_StartIndexed(entity,0,0,1);
            entity->subState=MANDRAGORA_WAIT_WAIT_FOR_TARGET;
            entity->stage=state;
        case MANDRAGORA_WAIT_WAIT_FOR_TARGET:
            if(Target_IsNearEntity(entity,256,128))
            {
                entity->subState=MANDRAGORA_WAIT_END;
                entity->stage=0;
            }
            break;
        case MANDRAGORA_WAIT_END:
            entity->state=state;
            entity->stage=0;
            entity->subState=0;
            break;
    }
}
/**
 * @brief Scream state (2): sequence root animations and sound, activate
 * the intermediate part and wait for its timing/owner flags before
 * entering MANDRAGORA_STATE_DEATH.
 */
void Mandragora_UpdateScream(struct EwramData_EntityData *entity)
{
    struct EwramData *ram=gEwramData;
    struct EwramData_EntityData *part=&ram->entityData[entity->ext.mandragora.linkIndex];
    switch(entity->subState)
    {
        case MANDRAGORA_SCREAM_PULL_OUT:
            switch(entity->stage)
            {
                case 0:
                    entity->timer=80;
                    if(entity->animScriptIndex!=1)
                        Anim_StartIndexed(entity,1,0,0);
                    entity->stage++;
                case 1:
                    if(entity->timer==1)
                        PlaySong(0x119);
                    if(entity->timer!=0)
                        entity->timer--;
                    if(entity->animDone)
                    {
                        entity->timer=0;
                        entity->subState=MANDRAGORA_SCREAM_SCREAM;
                        entity->stage=0;
                    }
                    break;
            }
            break;
        case MANDRAGORA_SCREAM_SCREAM:
        {
            s32 state=entity->stage;
            switch(state)
            {
                case 0:
                    if(entity->animScriptIndex!=2)
                        Anim_StartIndexed(entity,2,0,0);
                    part->state++;
                    part->stage=state;
                    part->subState=state;
                    entity->stage++;
                case 1:
                    if(entity->animDone)
                    {
                        entity->animFlags|=ANIM_FLAG_PAUSED;
                        entity->animFrame=10;
                        entity->stage++;
                    }
                    break;
                case 2:
                    if(part->state==MANDRAGORA_PART_STATE_SCREAM && part->timer<=7)
                        entity->animFrame=10;
                    if(entity->ext.mandragora.flags & (MANDRAGORA_FLAG_RETRACTING | MANDRAGORA_FLAG_TIP_ATTACK))
                    {
                        entity->state=MANDRAGORA_STATE_DEATH;
                        entity->stage=0;
                        entity->subState=0;
                    }
                    break;
            }
            break;
        }
    }
}

/**
 * @brief Death state (0xF0): hide, spawn five parts and wait for their live
 * count plus linked-part/palette state before requesting removal
 * of all three linked entities.
 */
void Mandragora_UpdateDeath(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *part=&gEwramData->entityData[entity->ext.mandragora.linkIndex];
    switch(entity->subState)
    {
        case 0:
            entity->hidden=1;
            entity->palette=entity->basePalette;
            Mandragora_SpawnDeathParts(entity);
            entity->subState++;
            if(!(entity->ext.mandragora.flags&MANDRAGORA_FLAG_APPEARED))
                PlaySong(0x6B);
        case 1:
            if(!(entity->ext.mandragora.flags&MANDRAGORA_FLAG_APPEARED))
            {
                if(entity->ext.mandragoraDeath.parts==0)
                    Mandragora_RequestLinkedDeletion(entity);
            }
            else
            {
                if(part->hidden && !(entity->ext.mandragora.flags&MANDRAGORA_FLAG_TIP_ATTACK) && entity->ext.mandragoraDeath.parts==0)
                    Mandragora_RequestLinkedDeletion(entity);
            }
            break;
    }
}

/* Mandragora_SpawnDeathParts / MandragoraDeathPart_Update /
 * Mandragora_UpdateBestiaryPreview are machine-identical copies of the Needles
 * / Blue Crow functions. */

/* Same layout as sNeedlesDeathParts in enemy/beam_skeleton.c. */
enum {
    NEEDLE_OFFSET_X,
    NEEDLE_OFFSET_Y,
    NEEDLE_UNK_2,
    NEEDLE_VEL_X,
    NEEDLE_VEL_Y,
    NEEDLE_TIMER
};

/**
 * @brief Spawn up to five table-configured sprite parts with mirrored
 * velocity and offsets; count their lifetimes in the root owner field.
 */
void Mandragora_SpawnDeathParts(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *child;
    const s8 *needle;
    s32 offsetX;
    s32 i;

    for (i = 0; i < 5; i++)
    {
        child = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, MandragoraDeathPart_Update);
        if (child == NULL)
            continue;
        needle = sMandragoraDeathParts[i];
        entity->ext.mandragoraDeath.parts++;
        ENTITY_PARENT_INDEX(child) = ENTITY_INDEX(entity);
        child->spriteLayer = entity->spriteLayer;
        child->basePalette = entity->basePalette;
        child->flipX = entity->flipX;
        Sprite_Attach(child, sMandragoraSpriteSheet, Sprite_GetTileSlot(entity), child->basePalette);
        child->scrollWithBg = 1;
        child->drawFunc = Sprite_DrawEntity;
        child->posX.whole = entity->posX.whole;
        child->posY.whole = entity->posY.whole;
        offsetX = needle[NEEDLE_OFFSET_X];
        child->posY.part16.integer += needle[NEEDLE_OFFSET_Y];
        child->animFrame = needle[NEEDLE_UNK_2];
        child->velX.whole = needle[NEEDLE_VEL_X] << 12;
        child->velY.whole = -(needle[NEEDLE_VEL_Y] << 12);
        child->timer = needle[NEEDLE_TIMER];
        if (child->flipX)
        {
            child->velX.whole = -child->velX.whole;
            offsetX = -offsetX;
        }
        child->posX.part16.integer += offsetX;
    }
}

/**
 * @brief Move under gravity; decrement the root live-part count and
 * request deletion on bounds, bottom-Y or timer-underflow completion.
 */
void MandragoraDeathPart_Update(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *parent = &gEwramData->entityData[ENTITY_PARENT_INDEX(entity)];

    if (!Entity_IsInRect(entity, -0x80, -0x40, 0x1F0, 0x120) || (u8)--entity->timer == 0xFF
        || entity->posY.part16.integer > 0xAA)
    {
        parent->ext.mandragoraDeath.parts--;
        entity->deleteRequested = 1;
    }
    else
    {
        entity->posX.whole += entity->velX.whole;
        entity->posY.whole += entity->velY.whole;
        entity->velY.whole += 0x3000;
    }
}

/**
 * @brief CF99C | Mandragora update: MANDRAGORA_STATE_PREVIEW ->
 * Mandragora_UpdateBestiaryPreview, MANDRAGORA_STATE_DEATH -> Mandragora_UpdateDeath;
 * otherwise (unless Enemy_PreUpdate intervenes while animation is not 2) run
 * state MANDRAGORA_STATE_WAIT / 2 and animate.
 */
void EnemyMandragoraUpdate(struct EwramData_EntityData *entity)
{
    if (entity->state == MANDRAGORA_STATE_PREVIEW)
    {
        Mandragora_UpdateBestiaryPreview(entity);
    }
    else if (entity->state == MANDRAGORA_STATE_DEATH)
    {
        Mandragora_UpdateDeath(entity);
    }
    else if (entity->animScriptIndex == 2 || !Enemy_PreUpdate(entity))
    {
        switch (entity->state)
        {
            case MANDRAGORA_STATE_WAIT:
                Mandragora_UpdateWait(entity);
                break;
            case MANDRAGORA_STATE_SCREAM:
                Mandragora_UpdateScream(entity);
                break;
        }
        Anim_Update(entity);
        Enemy_CheckHitPlayer(entity);
    }
}

/**
 * @brief Apply enemy damage to the intermediate part; on defeat enter
 * MANDRAGORA_PART_STATE_DEATH with substate counters reset.
 */
void MandragoraPart_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit)
{
    if (Enemy_TakeDamage(entity, attacker, hit))
    {
        entity->state = MANDRAGORA_PART_STATE_DEATH;
        entity->stage = 0;
        entity->subState = 0;
    }
}

/**
 * @brief Bestiary state (3): select animation 0 once, then update it.
 */
void Mandragora_UpdateBestiaryPreview(struct EwramData_EntityData *entity)
{
    if (entity->subState == 0)
    {
        if (entity->animScriptIndex != 0)
            Anim_StartIndexed(entity, 0, 0, 1);
        entity->subState++;
    }
    Anim_Update(entity);
}

/**
 * @brief Apply enemy damage to the root owner; on defeat enter death
 * MANDRAGORA_STATE_DEATH with substate counters reset.
 */
void Mandragora_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit)
{
    if (Enemy_TakeDamage(entity, attacker, hit))
    {
        entity->state = MANDRAGORA_STATE_DEATH;
        entity->stage = 0;
        entity->subState = 0;
    }
}

/**
 * @brief Request deletion of the root owner, intermediate part and
 * terminal part through their stored slot links.
 */
void Mandragora_RequestLinkedDeletion(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *linked = &gEwramData->entityData[entity->ext.mandragora.linkIndex];
    struct EwramData_EntityData *linked2 = &gEwramData->entityData[linked->ext.mandragora.linkIndex];

    linked2->deleteRequested = 1;
    linked->deleteRequested = 1;
    entity->deleteRequested = 1;
}
