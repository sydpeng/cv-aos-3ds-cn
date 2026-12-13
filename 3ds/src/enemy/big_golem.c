/*
 * Big Golem (boss): body, parts and thrown rocks.
 */
#include "core.h"
#include "player_core.h"
#include "graphics.h"
#include "gameplay.h"
#include "entity_util.h"
#include "structs/ewram.h"
#include "sound.h"
#include "syscalls.h"
#include "player_level.h"
#include "boss_defeat.h"
#include "enemy_common.h"
#include "entity_common.h"
#include "hitbox.h"
#include "map_flags.h"
#include "math_anim.h"
#include "oam.h"
#include "obj_gfx.h"
#include "obj_palette.h"
#include "data/data_118B48.h"
#include "data/data_4F1444.h"
#include "math_inline.h"
#include "damage_numbers.h"
#include "music.h"
#include "entity_hit.h"
#include "hit_shared_history.h"
#include "constants/songs.h"
#include "constants/hit_flags.h"
#include "constants/entity_states.h"


void BigGolem_UpdateWalk(struct EwramData_EntityData *entity);
void BigGolem_UpdateAttack(struct EwramData_EntityData *entity);
u8 BigGolem_LoadGraphics(struct EwramData_EntityData *entity);
void BigGolemPart_Update(struct EwramData_EntityData *entity);
void BigGolemPart_OnContact(struct EwramData_EntityData *entity);
void BigGolemPart_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit);
void BigGolem_DamagePlayerOnContact(struct EwramData_EntityData *entity);
void BigGolem_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit);
void BigGolem_AttachPart(struct EwramData_EntityData *entity, s32 partIndex, s32 anchorIndex, s32 angleSpec, s32 length, s32 duration);
void BigGolem_UpdateParts(struct EwramData_EntityData *entity, s8 *order);
void BigGolem_ResetPartAngles(struct EwramData_EntityData *entity, s32 partIndex);
void BigGolem_FaceTarget(struct EwramData_EntityData *entity);
void BigGolem_AttachPartEased(struct EwramData_EntityData *entity, s32 partIndex, s32 anchorIndex, s32 angleSpec, s32 length, s32 duration);
void BigGolem_RecenterOnParts(struct EwramData_EntityData *entity, s32 partIndex0, s32 partIndex1);
void BigGolem_SetPartYOffset(struct EwramData_EntityData *entity, s32 partIndex, s32 offsetY);
void BigGolem_SaveParts(struct EwramData_EntityData *entity);
void BigGolem_RestoreParts(struct EwramData_EntityData *entity);
void BigGolem_SpawnRock(struct EwramData_EntityData *parent, s32 x, s32 y, s32 vx, s32 vy);
void BigGolemRock_Update(struct EwramData_EntityData *);
void BigGolemRock_DamagePlayerOnContact(struct EwramData_EntityData *);
void BigGolemRock_OnKilled(struct EwramData_EntityData *, s32, u16 *);

/* Big Golem update (like EnemyGolemUpdate): screen/hit checks unless dying;
 * BIG_GOLEM_STATE_WALK / _ATTACK (BigGolem_UpdateWalk / BigGolem_UpdateAttack), BIG_GOLEM_STATE_DEATH: dust every 4th frame
 * while timer is in 0x79..0xD6, then frees the parts; otherwise
 * Entity_ClampXToRoom and a 1-in-4 chance to clear hit. */

/* States of BigGolem (entity->state), named after the update function the dispatcher calls. */
enum {
    BIG_GOLEM_STATE_WALK = 0,
    BIG_GOLEM_STATE_ATTACK = 1,
    BIG_GOLEM_STATE_DEATH = 2,
    BIG_GOLEM_STATE_PREVIEW = 3,
};

/* entity->subState of BigGolem_UpdateWalk */
enum {
    BIG_GOLEM_WALK_WAIT_FOR_TARGET = 0,
    BIG_GOLEM_WALK_LEAN_RIGHT = 1,
    BIG_GOLEM_WALK_STOMP_RIGHT = 2,
    BIG_GOLEM_WALK_SHAKE_RIGHT = 3,
    BIG_GOLEM_WALK_LEAN_LEFT = 4,
    BIG_GOLEM_WALK_STOMP_LEFT = 5,
    BIG_GOLEM_WALK_SHAKE_LEFT = 6,
    BIG_GOLEM_WALK_STRIDE_RIGHT = 7,
    BIG_GOLEM_WALK_STEP_RIGHT = 8,
    BIG_GOLEM_WALK_STEP_SHAKE_RIGHT = 9,
    BIG_GOLEM_WALK_STRIDE_LEFT = 10,
    BIG_GOLEM_WALK_STEP_LEFT = 11,
    BIG_GOLEM_WALK_STEP_SHAKE_LEFT = 12,
};

/* entity->subState of BigGolem_UpdateAttack */
enum {
    BIG_GOLEM_ATTACK_CHOOSE = 0,
    BIG_GOLEM_ATTACK_PUNCH_A_LIFT = 1,
    BIG_GOLEM_ATTACK_PUNCH_A_WIND_UP = 2,
    BIG_GOLEM_ATTACK_PUNCH_A_STRIKE = 3,
    BIG_GOLEM_ATTACK_PUNCH_A_EXTEND = 4,
    BIG_GOLEM_ATTACK_PUNCH_A_PULL_BACK = 5,
    BIG_GOLEM_ATTACK_PUNCH_A_HOLD = 6,
    BIG_GOLEM_ATTACK_PUNCH_A_LEAN = 7,
    BIG_GOLEM_ATTACK_PUNCH_A_SETTLE = 8,
    BIG_GOLEM_ATTACK_PUNCH_A_FINISH = 9,
    BIG_GOLEM_ATTACK_PUNCH_B_LIFT = 11,
    BIG_GOLEM_ATTACK_PUNCH_B_WIND_UP = 12,
    BIG_GOLEM_ATTACK_PUNCH_B_STRIKE = 13,
    BIG_GOLEM_ATTACK_PUNCH_B_EXTEND = 14,
    BIG_GOLEM_ATTACK_PUNCH_B_PULL_BACK = 15,
    BIG_GOLEM_ATTACK_PUNCH_B_HOLD = 16,
    BIG_GOLEM_ATTACK_PUNCH_B_LEAN = 17,
    BIG_GOLEM_ATTACK_PUNCH_B_SETTLE = 18,
    BIG_GOLEM_ATTACK_PUNCH_B_FINISH = 19,
    BIG_GOLEM_ATTACK_THROW = 20,
    BIG_GOLEM_ATTACK_THROW_A_LIFT = 21,
    BIG_GOLEM_ATTACK_THROW_A_SHAKE = 22,
    BIG_GOLEM_ATTACK_THROW_A_PREPARE = 23,
    BIG_GOLEM_ATTACK_THROW_A_SWING = 24,
    BIG_GOLEM_ATTACK_THROW_A_ROCKS = 25,
    BIG_GOLEM_ATTACK_THROW_A_HOLD = 26,
    BIG_GOLEM_ATTACK_THROW_A_LEAN = 27,
    BIG_GOLEM_ATTACK_THROW_A_SETTLE = 28,
    BIG_GOLEM_ATTACK_THROW_A_FINISH = 29,
    BIG_GOLEM_ATTACK_THROW_B_LIFT = 31,
    BIG_GOLEM_ATTACK_THROW_B_SHAKE = 32,
    BIG_GOLEM_ATTACK_THROW_B_PREPARE = 33,
    BIG_GOLEM_ATTACK_THROW_B_SWING = 34,
    BIG_GOLEM_ATTACK_THROW_B_ROCKS = 35,
    BIG_GOLEM_ATTACK_THROW_B_HOLD = 36,
    BIG_GOLEM_ATTACK_THROW_B_LEAN = 37,
    BIG_GOLEM_ATTACK_THROW_B_SETTLE = 38,
    BIG_GOLEM_ATTACK_THROW_B_FINISH = 39,
};

/* States of BigGolemPart (entity->state). */
enum {
    BIG_GOLEM_PART_STATE_ACTIVE = 0,
    BIG_GOLEM_PART_STATE_DEATH = 1,
};

void EnemyBigGolemUpdate(struct EwramData_EntityData *entity)
{
    struct HitResult results[3];

    if (entity->state != BIG_GOLEM_STATE_DEATH)
    {
        if (Entity_IsInRect(entity, -16, 0, 272, 176))
            Player_TrackEntity(entity);
        if (entity->state != BIG_GOLEM_STATE_DEATH)
            Enemy_UpdateHitFlash(entity);
    }
    if (!Entity_IsTimeStopped(entity) || entity->state == BIG_GOLEM_STATE_DEATH)
    {
        switch (entity->state)
        {
        case BIG_GOLEM_STATE_WALK:
            BigGolem_UpdateWalk(entity);
            break;
        case BIG_GOLEM_STATE_ATTACK:
            BigGolem_UpdateAttack(entity);
            break;
        case BIG_GOLEM_STATE_DEATH:
            if (entity->timer > 0x78 && entity->timer < 0xD7 && (entity->timer & 3) == 0)
            {
                s32 x = RandomNumberGenerator() % 0x280000 - 0x140000;
                RandomNumberGenerator();
                Effect_SpawnRisingParticle(entity->posX.whole + x, entity->posY.whole, entity->spriteLayer - 1, 1);
            }
            if ((u8)--entity->timer <= 1)
                entity->deleteRequested = 1;
            if (entity->deleteRequested && entity->ext.golem.parts != NULL)
                Heap_Free(entity->ext.golem.parts);
            return;
        case BIG_GOLEM_STATE_PREVIEW:
            return;
        }
    }
    Entity_ClampXToRoom(entity, 1);
    if ((RandomNumberGenerator() & 0x7F) < 0x20)
        entity->ext.bigGolem.hit = 0;
}

/* Big Golem create: allocates the 14-joint skeleton and one part entity per joint. */

static inline s32 Angle(s32 angle)
{
    return angle;
}

void EnemyBigGolemCreate(struct EwramData_EntityData *entity)
{
    u8 frames[14];
    u8 anchors[14];
    s8 order[14];
    s8 chain[14];
    s8 altGraphics[14];
    s8 altPalette[14];
    s32 i;
    s32 index;
    struct EwramData_EntityData *part;
    s32 *parts; /* struct BigGolemPart viewed as 14 words */
    const s16 *pose;
    const s32 *angles;
    struct EwramData *ew = gEwramData;

    memcpy(frames, sBigGolemFrames, sizeof(frames));
    memcpy(anchors, sBigGolemAnchors, sizeof(anchors));
    memcpy(order, sBigGolemOrder, sizeof(order));
    memcpy(chain, sBigGolemChain, sizeof(chain));
    memset(altGraphics, 0, sizeof(altGraphics));
    altGraphics[2] = 1;
    altGraphics[8] = 1;
    altGraphics[13] = 1;
    memset(altPalette, 0, sizeof(altPalette));
    altPalette[0] = 1;
    altPalette[1] = 1;
    altPalette[2] = 1;

    if (entity->spawnParam0 != 0 && !gEwramData->gameState.bossRushMode && (gEwramData->gameState.bossEventFlags & BOSS_DEFEATED_BIG_GOLEM))
    {
        EntityDelete(entity);
        return;
    }
    if (!BigGolem_LoadGraphics(entity))
    {
        EntityDelete(entity);
        return;
    }
    entity->ext.bigGolem.parts = Heap_Alloc(0xC4);
    if (entity->ext.bigGolem.parts == NULL)
    {
        EntityDelete(entity);
        return;
    }
    entity->flipX = 0;
    entity->ext.joint.pose = 0;
    Enemy_ResetFromTemplate(entity);
    if (entity->spawnParam0 != 0 && !gEwramData->gameState.bossRushMode)
        entity->attack = entity->attack - (entity->attack >> 2) - (entity->attack >> 3);
    if (gEwramData->gameState.bossRushMode)
        entity->hp += 1000;
    for (i = 0; i <= 13; i++)
    {
        index = order[i];
        part = Entity_CreateObject(BigGolemPart_Update);
        if (part != NULL)
        {
            part->spriteLayer = entity->spriteLayer;
            if (altGraphics[index])
                Sprite_Attach(part, sBigGolemSpriteSheet2, ObjGfx_LoadResource(sBigGolemGfx2, 0), entity->basePalette);
            else
                Sprite_Attach(part, sBigGolemSpriteSheet, ObjGfx_LoadResource(sBigGolemGfx, 0), entity->basePalette);
            if (altPalette[index])
                part->basePalette = entity->ext.bigGolem.palette1;
            else
                part->basePalette = entity->ext.bigGolem.palette0;
            part->enemyId = entity->enemyId;
            part->scrollWithBg = 0;
            part->hidden = 0;
            part->attack = entity->attack;
            part->drawFunc = Sprite_DrawEntity;
            part->ext.jointPart.owner = entity;
            part->ext.jointPart.index = index;
            part->ext.jointPart.anchor = anchors[index];
            part->posX.whole = entity->posX.whole;
            part->posY.whole = entity->posY.whole;
            part->animFrame = frames[index];
            if (index == 2 || index == 4 || index == 5 || index == 8 || index == 12 || index == 13)
            {
                u16 palette = ObjAffine_Alloc(1);
                if ((s16)palette < 0)
                {
                    EntityDelete(part);
                    EntityDelete(entity);
                    return;
                }
                part->affineIndex = palette;
                part->affine = 1;
                ObjAffine_Set(0, 0x10000, 0x10000, part->flipX, part->flipY, part->affineIndex);
            }
            if (!gEwramData->gameState.bestiaryPreview)
                Hit_Enable(part, 8, BigGolemPart_OnContact, BigGolemPart_OnHit);
        }
        else
        {
            Heap_Free(entity->ext.bigGolem.parts);
            EntityDelete(entity);
            return;
        }
    }
    parts = (s32 *)entity->ext.bigGolem.parts;
    pose = sBigGolemPartPoses[(s8)entity->ext.joint.pose];
    angles = sBigGolemPartAngles[(s8)entity->ext.joint.pose];
    for (index = 0; index <= 13; index++)
    {
        parts[index * 14] = pose[index * 2] << 16;
        parts[index * 14 + 1] = pose[index * 2 + 1] << 16;
        if (index == 5)
            parts[5 * 14 + 2] = angles[0];
        else if (index == 12)
            parts[12 * 14 + 2] = angles[1];
    }
    entity->hidden = 1;
    entity->animFrame = 0;
    if ((u8)(gEwramData->gameState.bestiaryPreview))
    {
        /* same joint set-up as below; the ROM has it twice */
        entity->timer = 1;
        BigGolem_AttachPart(entity, 1, 3, Angle(0x14000), 0x50000, entity->timer);
        BigGolem_AttachPart(entity, 2, 1, Angle(0x16000), 0x110000, entity->timer);
        BigGolem_AttachPart(entity, 0, 2, Angle(0x13000), 0x300000, entity->timer);
        BigGolem_AttachPart(entity, 7, 3, Angle(0x14000), 0x50000, entity->timer);
        BigGolem_AttachPart(entity, 8, 7, Angle(0x16000), 0x110000, entity->timer);
        BigGolem_AttachPart(entity, 6, 8, Angle(0x13000), 0x300000, entity->timer);
        BigGolem_AttachPart(entity, 10, 9, Angle(0x14000), 0x160000, entity->timer);
        BigGolem_AttachPart(entity, 11, 10, Angle(0x14000), 0xE0000, entity->timer);
        BigGolem_AttachPart(entity, 13, 11, Angle(0x14000), 0x80000, entity->timer);
        BigGolem_AttachPart(entity, 12, 13, Angle(0x15000), 0x2C0000, entity->timer);
        BigGolem_UpdateParts(entity, chain);
        BigGolem_ResetPartAngles(entity, 0);
        BigGolem_ResetPartAngles(entity, 1);
        BigGolem_ResetPartAngles(entity, 2);
        BigGolem_ResetPartAngles(entity, 3);
        BigGolem_ResetPartAngles(entity, 4);
        BigGolem_ResetPartAngles(entity, 5);
        BigGolem_ResetPartAngles(entity, 6);
        BigGolem_ResetPartAngles(entity, 7);
        BigGolem_ResetPartAngles(entity, 8);
        BigGolem_ResetPartAngles(entity, 9);
        BigGolem_ResetPartAngles(entity, 10);
        BigGolem_ResetPartAngles(entity, 11);
        BigGolem_ResetPartAngles(entity, 12);
        BigGolem_ResetPartAngles(entity, 13);
        entity->state = BIG_GOLEM_STATE_PREVIEW;
        entity->subState = 0;
        entity->timer = 0;
        return;
    }
    entity->timer = 1;
    BigGolem_AttachPart(entity, 1, 3, Angle(0x14000), 0x50000, entity->timer);
    BigGolem_AttachPart(entity, 2, 1, Angle(0x16000), 0x110000, entity->timer);
    BigGolem_AttachPart(entity, 0, 2, Angle(0x13000), 0x300000, entity->timer);
    BigGolem_AttachPart(entity, 7, 3, Angle(0x14000), 0x50000, entity->timer);
    BigGolem_AttachPart(entity, 8, 7, Angle(0x16000), 0x110000, entity->timer);
    BigGolem_AttachPart(entity, 6, 8, Angle(0x13000), 0x300000, entity->timer);
    BigGolem_AttachPart(entity, 10, 9, Angle(0x14000), 0x160000, entity->timer);
    BigGolem_AttachPart(entity, 11, 10, Angle(0x14000), 0xE0000, entity->timer);
    BigGolem_AttachPart(entity, 13, 11, Angle(0x14000), 0x80000, entity->timer);
    BigGolem_AttachPart(entity, 12, 13, Angle(0x15000), 0x2C0000, entity->timer);
    BigGolem_UpdateParts(entity, chain);
    BigGolem_ResetPartAngles(entity, 0);
    BigGolem_ResetPartAngles(entity, 1);
    BigGolem_ResetPartAngles(entity, 2);
    BigGolem_ResetPartAngles(entity, 3);
    BigGolem_ResetPartAngles(entity, 4);
    BigGolem_ResetPartAngles(entity, 5);
    BigGolem_ResetPartAngles(entity, 6);
    BigGolem_ResetPartAngles(entity, 7);
    BigGolem_ResetPartAngles(entity, 8);
    BigGolem_ResetPartAngles(entity, 9);
    BigGolem_ResetPartAngles(entity, 10);
    BigGolem_ResetPartAngles(entity, 11);
    BigGolem_ResetPartAngles(entity, 12);
    BigGolem_ResetPartAngles(entity, 13);
    Hit_Enable(entity, 8, BigGolem_DamagePlayerOnContact, BigGolem_OnHit);
    BigGolem_FaceTarget(entity);
    entity->ext.bigGolem.heading = entity->flipX;
    Entity_SnapToGround(entity);
    entity->state = 0;
    entity->subState = 0;
    entity->ext.joint.hurtMask = 0x312C;
    if (entity->spawnParam0 != 0)
    {
        Music_SetCurrent(MUS_CONFRONTATION);
        Player_SetSelectedTarget(entity);
        gEwramData->gameState.stateFlags |= STATE_BOSS_FIGHT;
    }
}

/* Big Golem walk state machine (state == 0): shifts weight from foot to foot, stomps (dust, shake), turns at walls. */

/* Joint A hangs off joint B at ANGLE and distance LEN, reached in timer frames. */
#define J(A, B, ANGLE, LEN) BigGolem_AttachPart(entity, A, B, ANGLE, LEN, entity->timer)
#define JT(A, B, ANGLE, LEN, T) BigGolem_AttachPart(entity, A, B, ANGLE, LEN, T)
#define ARM(A, B, ANGLE, LEN) BigGolem_AttachPartEased(entity, A, B, ANGLE, LEN, 0x96)

/* Standing pose on foot F (knee K, hip H); the other leg is OH, OK, OF. */
#define STAND(F, K, H, OH, OK, OF)\
    J(F, F, 0, 0);\
    J(K, F, 0x1B800, 0x300000);\
    J(H, K, 0x1D800, 0x110000);\
    J(3, H, 0x1B000, 0x50000);\
    J(OH, 3, 0x15000, 0x50000);\
    J(OK, OH, 0x16800, 0x110000);\
    J(OF, OK, 0x14000, 0x300000);\
    J(4, 3, 0x1A000, 0x80000);\
    J(5, 3, 0x1AC00, 0x3A0000);\
    J(9, 3, 0x1B800, 0x260000);

#define ARMS_A()\
    ARM(10, 9, 0x15000, 0x160000);\
    ARM(11, 10, 0x15000, 0xE0000);\
    ARM(13, 11, 0x15000, 0x80000);\
    ARM(12, 13, 0x18000, 0x2C0000);

#define ARMS_B()\
    ARM(10, 9, 0x12000, 0x160000);\
    ARM(11, 10, 0x12000, 0xE0000);\
    ARM(13, 11, 0x12000, 0x80000);\
    ARM(12, 13, 0x13000, 0x2C0000);

#define LEAN(F, K, H, OH, OK, OF, A5, A9)\
    J(F, F, 0, 0);\
    J(K, F, 0x1A800, 0x300000);\
    J(H, K, 0x1D000, 0x110000);\
    J(3, H, 0x1A800, 0x50000);\
    J(OH, 3, 0x15800, 0x50000);\
    J(OK, OH, 0x16400, 0x110000);\
    J(OF, OK, 0x15000, 0x300000);\
    J(4, 3, 0x1A000, 0x80000);\
    J(5, 3, A5, 0x3A0000);\
    J(9, 3, A9, 0x260000);

#define STRIDE(F, K, H, OH, OK, OF, A5, A9)\
    J(F, F, 0, 0);\
    J(K, F, 0x1D000, 0x300000);\
    J(H, K, 0x1E400, 0x110000);\
    J(3, H, 0x1D800, 0x50000);\
    J(OH, 3, 0x12800, 0x50000);\
    J(OK, OH, 0x15000, 0x110000);\
    J(OF, OK, 0x12800, 0x300000);\
    J(4, 3, 0x1A000, 0x80000);\
    J(5, 3, A5, 0x3A0000);\
    J(9, 3, A9, 0x260000);

#define DUST(DX)\
    Effect_SpawnFadingParticleCopy(entity->posX.whole + (DX), entity->posY.whole, (RandomNumberGenerator() & 0x7FFF) + 0x8000,\
                 -0x2000 - (RandomNumberGenerator() & 0x3FFF), entity->spriteLayer - 1, 1);\
    Effect_SpawnFadingParticleCopy(entity->posX.whole + (DX), entity->posY.whole, -0x8000 - (RandomNumberGenerator() & 0x7FFF),\
                 -0x2000 - (RandomNumberGenerator() & 0x3FFF), entity->spriteLayer - 1, 1);

#define WAIT(ORDER)\
    BigGolem_UpdateParts(entity, ORDER);\
    if ((s8)--entity->timer > 0)\
        break;

#define STOMP(ORDER, ANIM)\
    WAIT(ORDER)\
    entity->timer = 0x14;\
    entity->subState++;\
    entity->stage = 0;\
    BigGolem_RecenterOnParts(entity, 0, 6);\
    BigGolem_SetPartYOffset(entity, 0, -0xD0000);\
    BigGolem_SetPartYOffset(entity, 6, -0xD0000);\
    entity->ext.joint.pose = ANIM;

#define STOMP_FX()\
    ScreenShake_RequestOffset(0, 1, 4);\
    PlaySong(SE_HEAVY_STEP);

#define SHAKE(ORDER)\
    BigGolem_UpdateParts(entity, ORDER);\
    if (entity->timer > 3 && !(entity->timer & 3))\
        ScreenShake_RequestOffset(0, 0, 2);

#define ATTACK()\
    {\
        entity->state = 1;\
        entity->subState = 0;\
        break;\
    }

#define NEAR() (Abs((s16)Target_GetPixelX(entity) - (s16)entity->posX.part16.integer) <= 0x8B)

/* res = 0: walk on, res = 1: turn around. */
#define WALL_CHECK()\
    if ((s8)entity->ext.bigGolem.heading == entity->flipX)\
    {\
        dx = entity->flipX ? 0x6E : -0x6E;\
        if (Tile_Classify(bg->xPos.part16.integer + entity->posX.part16.integer + dx,\
                         bg->yPos.part16.integer + entity->posY.part16.integer)\
            || (!entity->flipX && Entity_GetHorizontalRoomEdge(entity, 0x18) == 1)\
            || (entity->flipX && Entity_GetHorizontalRoomEdge(entity, 0x18) == 2))\
        {\
            res = 1;\
            entity->ext.bigGolem.heading = entity->flipX ^ 1;\
        }\
        else\
            res = 0;\
    }\
    else\
    {\
        s32 hit;\
        dx = entity->flipX ? -0x6E : 0x6E;\
        hit = Tile_Classify(bg->xPos.part16.integer + entity->posX.part16.integer + dx,\
                           bg->yPos.part16.integer + entity->posY.part16.integer);\
        res = 1;\
        if (hit)\
        {\
            res = 0;\
            entity->ext.bigGolem.heading = entity->flipX;\
        }\
    }

#define RANDOM_TURN(CHANCE)\
    if (NEAR())\
    {\
        if ((RandomNumberGenerator2() & 0x7F) < 0x30)\
            ATTACK()\
        if ((RandomNumberGenerator2() & 0x7F) < CHANCE)\
            entity->ext.bigGolem.heading = entity->flipX ^ 1;\
    }\
    if (*(s8 *)&entity->ext.bigGolem.hit && (s8)entity->ext.bigGolem.hitCount > 3)\
    {\
        entity->ext.bigGolem.hit = 0;\
        entity->ext.bigGolem.hitCount = 0;\
        entity->ext.bigGolem.heading = entity->flipX ^ 1;\
    }

/**
 * @brief Walk state machine (BIG_GOLEM_STATE_WALK): wake when the target is near or the
 * golem is damaged, shift weight from foot to foot, stomp (dust, shake) and
 * turn at walls.
 */
void BigGolem_UpdateWalk(struct EwramData_EntityData *entity)
{
    s32 dx, dx2; /* dust offsets; dx is also the wall probe offset. Declared before bg: dx2 gets the lower spill slot. */
    struct BgLayerState *bg = &gEwramData->bgInfo[1];
    s8 orderA[14];
    s8 orderB[14];
    s32 res;

    memcpy(orderA, sBigGolemOrderA, sizeof(orderA));
    memcpy(orderB, sBigGolemOrderB, sizeof(orderB));

    switch (entity->subState)
    {
    case BIG_GOLEM_WALK_WAIT_FOR_TARGET:
        if (!Target_IsNearEntity(entity, 0xF0, 0xA0) && !Enemy_IsDamaged(entity))
            break;
        entity->subState = BIG_GOLEM_WALK_LEAN_RIGHT;
        entity->stage = 0;
        entity->timer = 0x28;
        entity->ext.joint.pose = 2;
        STAND(6, 8, 7, 1, 2, 0)
        ARMS_A()
        break;
    case BIG_GOLEM_WALK_LEAN_RIGHT:
        WAIT(orderA)
        entity->timer = 0x32;
        entity->subState++;
        entity->ext.joint.pose = 3;
        LEAN(6, 8, 7, 1, 2, 0, 0x1A400, 0x1B000)
        /* fallthrough */
    case BIG_GOLEM_WALK_STOMP_RIGHT:
        STOMP(orderA, 3)
        {
            dx = entity->flipX ? 0x180000 : -0x180000;
            DUST(dx)
            DUST(dx * 2)
        }
        STOMP_FX()
        JT(7, 8, 0x1D400, 0x110000, 10);
        JT(1, 3, 0x15C00, 0x50000, 10);
        JT(8, 6, 0x1A600, 0x300000, 10);
        JT(2, 1, 0x16A00, 0x110000, 10);
        JT(0, 2, 0x14D00, 0x300000, 10);
        break;
    case BIG_GOLEM_WALK_SHAKE_RIGHT:
        SHAKE(orderA)
        if (entity->timer == 10)
        {
            JT(7, 8, 0x1D000, 0x110000, 10);
            JT(1, 3, 0x15800, 0x50000, 10);
            JT(8, 6, 0x1A800, 0x300000, 10);
            JT(2, 1, 0x16400, 0x110000, 10);
            JT(0, 2, 0x15000, 0x300000, 10);
        }
        if ((s8)--entity->timer > 0)
            break;
        RANDOM_TURN(0x20)
        WALL_CHECK()
        if (res == 0)
        {
            entity->timer = 0x50;
            entity->subState++;
            entity->stage = 0;
            entity->ext.joint.pose = 4;
            STAND(0, 2, 1, 7, 8, 6)
            ARMS_B()
        }
        else if (res == 1)
        {
            entity->subState = BIG_GOLEM_WALK_STRIDE_LEFT;
            entity->ext.joint.pose = 4;
            entity->timer = 0x32;
            STAND(6, 8, 7, 1, 2, 0)
            ARMS_B()
        }
        break;
    case BIG_GOLEM_WALK_LEAN_LEFT:
        WAIT(orderB)
        entity->timer = 0x32;
        entity->subState++;
        entity->ext.joint.pose = 5;
        LEAN(0, 2, 1, 7, 8, 6, 0x1B400, 0x1C000)
        /* fallthrough */
    case BIG_GOLEM_WALK_STOMP_LEFT:
        STOMP(orderB, 5)
        {
            dx = entity->flipX ? 0x180000 : -0x180000;
            DUST(dx)
            DUST(dx * 2)
        }
        STOMP_FX()
        JT(1, 2, 0x1D400, 0x110000, 10);
        JT(7, 3, 0x15C00, 0x50000, 10);
        JT(2, 0, 0x1A600, 0x300000, 10);
        JT(8, 7, 0x16A00, 0x110000, 10);
        JT(6, 8, 0x14D00, 0x300000, 10);
        break;
    case BIG_GOLEM_WALK_SHAKE_LEFT:
        SHAKE(orderB)
        if (entity->timer == 10)
        {
            JT(1, 2, 0x1D000, 0x110000, 10);
            JT(7, 3, 0x15800, 0x50000, 10);
            JT(2, 0, 0x1A800, 0x300000, 10);
            JT(8, 7, 0x16400, 0x110000, 10);
            JT(6, 8, 0x15000, 0x300000, 10);
        }
        if ((s8)--entity->timer > 0)
            break;
        RANDOM_TURN(0x40)
        WALL_CHECK()
        if (res == 0)
        {
            entity->timer = 0x50;
            entity->subState = BIG_GOLEM_WALK_LEAN_RIGHT;
            entity->stage = 0;
            entity->ext.joint.pose = 2;
            STAND(6, 8, 7, 1, 2, 0)
            ARMS_A()
        }
        else if (res == 1)
        {
            entity->subState = BIG_GOLEM_WALK_STRIDE_RIGHT;
            entity->timer = 0x32;
            entity->ext.joint.pose = 2;
            STAND(0, 2, 1, 7, 8, 6)
            ARMS_A()
        }
        break;
    case BIG_GOLEM_WALK_STRIDE_RIGHT:
        WAIT(orderB)
        entity->timer = 0x50;
        entity->subState++;
        entity->ext.joint.pose = 3;
        STRIDE(0, 2, 1, 7, 8, 6, 0x1A400, 0x1B000)
        break;
    case BIG_GOLEM_WALK_STEP_RIGHT:
        STOMP(orderB, 3)
        {
            if (entity->flipX)
            {
                dx = -0x60000;
                dx2 = -0x1E0000;
            }
            else
            {
                dx = 0x60000;
                dx2 = 0x1E0000;
            }
            DUST(dx)
            DUST(dx2)
        }
        STOMP_FX()
        JT(1, 2, 0x1E800, 0x110000, 10);
        JT(8, 7, 0x15400, 0x110000, 10);
        break;
    case BIG_GOLEM_WALK_STEP_SHAKE_RIGHT:
        SHAKE(orderB)
        if (entity->timer == 10)
        {
            JT(2, 0, 0x1D000, 0x300000, 10);
            JT(1, 2, 0x1E400, 0x110000, 10);
            JT(7, 3, 0x12800, 0x50000, 10);
            JT(8, 7, 0x15000, 0x110000, 10);
            JT(6, 8, 0x12800, 0x300000, 10);
        }
        if ((s8)--entity->timer > 0)
            break;
        if (NEAR() && (RandomNumberGenerator2() & 0x7F) < 0x30)
            ATTACK()
        WALL_CHECK()
        if (res == 0)
        {
            entity->timer = 0x50;
            entity->subState = BIG_GOLEM_WALK_LEAN_LEFT;
            entity->ext.joint.pose = 4;
            STAND(0, 2, 1, 7, 8, 6)
            ARMS_B()
        }
        else if (res == 1)
        {
            entity->subState = BIG_GOLEM_WALK_STRIDE_LEFT;
            entity->timer = 0x32;
            entity->ext.joint.pose = 4;
            STAND(6, 8, 7, 1, 2, 0)
            ARMS_B()
        }
        break;
    case BIG_GOLEM_WALK_STRIDE_LEFT:
        WAIT(orderA)
        entity->timer = 0x50;
        entity->subState++;
        entity->ext.joint.pose = 5;
        STRIDE(6, 8, 7, 1, 2, 0, 0x1B400, 0x1C000)
        break;
    case BIG_GOLEM_WALK_STEP_LEFT:
        STOMP(orderA, 5)
        {
            if (entity->flipX)
            {
                dx = -0x60000;
                dx2 = -0x1E0000;
            }
            else
            {
                dx = 0x60000;
                dx2 = 0x1E0000;
            }
            DUST(dx)
            DUST(dx2)
        }
        STOMP_FX()
        JT(7, 8, 0x1E800, 0x110000, 10);
        JT(2, 1, 0x15400, 0x110000, 10);
        break;
    case BIG_GOLEM_WALK_STEP_SHAKE_LEFT:
        SHAKE(orderA)
        if (entity->timer == 10)
        {
            JT(8, 6, 0x1D000, 0x300000, 10);
            JT(7, 8, 0x1E400, 0x110000, 10);
            JT(1, 3, 0x12800, 0x50000, 10);
            JT(2, 1, 0x15000, 0x110000, 10);
            JT(0, 2, 0x12800, 0x300000, 10);
        }
        if ((s8)--entity->timer > 0)
            break;
        if (NEAR() && (RandomNumberGenerator2() & 0x7F) < 0x30)
            ATTACK()
        WALL_CHECK()
        if (res == 0)
        {
            entity->timer = 0x50;
            entity->subState = BIG_GOLEM_WALK_LEAN_RIGHT;
            entity->ext.joint.pose = 2;
            STAND(6, 8, 7, 1, 2, 0)
            ARMS_A()
        }
        else if (res == 1)
        {
            entity->subState = BIG_GOLEM_WALK_STRIDE_RIGHT;
            entity->timer = 0x32;
            entity->ext.joint.pose = 2;
            STAND(0, 2, 1, 7, 8, 6)
            ARMS_A()
        }
        break;
    }
}

/* Big Golem attack state machine (BIG_GOLEM_STATE_ATTACK): punch (substates 0-19, two variants) and rock throw (20-39). */

/* Joint A hangs off joint B at ANGLE and distance LEN, reached in T frames (A*: eased). */
#define A(A, B, ANGLE, LEN) BigGolem_AttachPartEased(entity, A, B, ANGLE, LEN, entity->timer)
#define AT(A, B, ANGLE, LEN, T) BigGolem_AttachPartEased(entity, A, B, ANGLE, LEN, T)

#define VARIANT (*(s8 *)&entity->ext.bigGolemAttack.variant)
#define ANIM entity->ext.joint.pose

/* Legs for a wind-up on foot F (knee K, hip H); the other leg is OH, OK. */
#define WINDUP_LEGS(F, K, H, OH, OK)\
    A(6, 6, 0, 0);\
    A(K, F, 0x19800, 0x300000);\
    A(H, K, 0x1E000, 0x110000);\
    A(3, H, 0x1A800, 0x50000);\
    A(OH, 3, 0x16000, 0x50000);\
    A(OK, OH, 0x18000, 0x110000);\
    A(0, 0, 0, 0);

#define ARMS(ANGLE)\
    A(10, 9, ANGLE, 0x160000);\
    A(11, 10, ANGLE, 0xE0000);\
    A(13, 11, ANGLE, 0x80000);

#undef LEAN
#define LEAN(F, K, H, OH, OK, OF, A5, A9, ARM)\
    A(F, F, 0, 0);\
    A(K, F, 0x1A800, 0x300000);\
    A(H, K, 0x1D000, 0x110000);\
    A(3, H, 0x1A800, 0x50000);\
    A(OH, 3, 0x15800, 0x50000);\
    A(OK, OH, 0x16400, 0x110000);\
    A(OF, OF, 0, 0);\
    A(4, 3, 0x1A000, 0x80000);\
    A(5, 3, A5, 0x3A0000);\
    A(9, 3, A9, 0x260000);\
    ARMS(ARM)

#define PUNCH_START()\
    J(9, 3, 0x19800, 0x260000);\
    AT(5, 3, 0x18800, 0x3A0000, 0x32);\
    J(10, 9, 0x16000, 0x160000);\
    J(11, 10, 0x16000, 0xE0000);\
    J(13, 11, 0x16000, 0x80000);\
    J(12, 13, 0x16E00, 0x2C0000);

#define PUNCH_START_LOW()\
    J(9, 3, 0x19C00, 0x260000);\
    AT(5, 3, 0x18C00, 0x3A0000, 0x32);\
    J(10, 9, 0x18000, 0x160000);\
    J(11, 10, 0x18000, 0xE0000);\
    J(13, 11, 0x18000, 0x80000);\
    J(12, 13, 0, 0x2C0000);

#define PUNCH_BACK(A9)\
    A(9, 3, A9, 0x260000);\
    ARMS(0x13000)\
    A(12, 13, -0x200, 0x2C0000);

#define PUNCH_BACK_HIGH()\
    A(9, 3, 0x19C00, 0x260000);\
    ARMS(0x12000)\
    A(12, 13, 0x17000, 0x2C0000);

#define ROCK(STEP, CALL)\
    if (entity->flipX)\
    {\
        x = 0x200000;\
        vx = (RandomNumberGenerator() & 0xFFFF) + STEP;\
    }\
    else\
    {\
        x = -0x200000;\
        vx = (RandomNumberGenerator() & 0xFFFF) - 0x10000 - STEP;\
    }\
    CALL;

#define THROW_PREPARE(K, F, H, OH, OK, AOH)\
    J(9, 3, 0x1B000, 0x260000);\
    AT(5, 3, 0x1A000, 0x3A0000, 0x28);\
    AT(10, 9, 0x13000, 0x160000, 0x28);\
    J(11, 10, 0x13000, 0xE0000);\
    J(13, 11, 0x13000, 0x80000);\
    AT(12, 13, -0x3400, 0x2C0000, 0x28);\
    A(6, 6, 0, 0);\
    A(K, F, 0x19C00, 0x300000);\
    A(H, K, 0x1DC00, 0x110000);\
    A(3, H, 0x1AC00, 0x50000);\
    A(OH, 3, AOH, 0x50000);\
    A(OK, OH, 0x17C00, 0x110000);\
    A(0, 0, 0, 0);

#define SETTLE(ORDER)\
    BigGolem_UpdateParts(entity, ORDER);\
    if ((s8)--entity->timer > 4)\
        break;\
    entity->timer = 1;\
    entity->subState++;

#define FINISH(NEXT)\
    entity->timer = 1;\
    entity->subState = NEXT;\
    entity->state = 0;\
    BigGolem_RestoreParts(entity);

/**
 * @brief Attack state machine (BIG_GOLEM_STATE_ATTACK): punch (substates 0-19, two variants
 * chosen at random) and rock throw (substates 20-39).
 */
void BigGolem_UpdateAttack(struct EwramData_EntityData *entity)
{
    s8 orderA[14];
    s8 orderB[14];
    s8 orderC[14];
    s32 x;
    s32 vx;

    memcpy(orderA, sBigGolemOrderA, sizeof(orderA));
    memcpy(orderB, sBigGolemOrderB, sizeof(orderB));
    memcpy(orderC, sBigGolemOrderC, sizeof(orderC));

    switch (entity->subState)
    {
    case BIG_GOLEM_ATTACK_CHOOSE:
        BigGolem_SaveParts(entity);
        if ((RandomNumberGenerator() & 0x7F) < 0x2A)
            entity->ext.bigGolemAttack.variant = 0;
        else if ((RandomNumberGenerator() & 0x7F) < 0x2A)
            entity->ext.bigGolemAttack.variant = 1;
        else
        {
            entity->subState = BIG_GOLEM_ATTACK_THROW;
            break;
        }
        if ((s8)ANIM == 3)
        {
            entity->subState = BIG_GOLEM_ATTACK_PUNCH_A_LIFT;
            entity->ext.jointAttack.phase = 0;
            entity->timer = 0x78;
            WINDUP_LEGS(6, 8, 7, 1, 2)
            A(4, 3, 0x19000, 0x80000);
            A(5, 3, 0x19400, 0x3A0000);
            A(9, 3, 0x1A000, 0x260000);
            if (!VARIANT)
            {
                ANIM = 6;
                ARMS(0x12000)
                A(12, 13, 0x17000, 0x2C0000);
            }
            else
            {
                ANIM = 0xE;
                ARMS(0x13000)
                A(12, 13, 0x1000, 0x2C0000);
            }
            entity->timer = 0x28;
        }
        else
        {
            entity->subState = BIG_GOLEM_ATTACK_PUNCH_B_LIFT;
            entity->ext.jointAttack.phase = 0;
            entity->timer = 0x78;
            WINDUP_LEGS(0, 2, 1, 7, 8)
            A(4, 3, 0x19000, 0x80000);
            A(5, 3, 0x19400, 0x3A0000);
            A(9, 3, 0x1A000, 0x260000);
            if (!VARIANT)
            {
                ANIM = 0xA;
                ARMS(0x12000)
                A(12, 13, 0x17000, 0x2C0000);
            }
            else
            {
                ANIM = 0x12;
                ARMS(0x13000)
                A(12, 13, 0x6000, 0x2C0000);
            }
            entity->timer = 0x28;
        }
        break;
    case BIG_GOLEM_ATTACK_PUNCH_A_LIFT:
        WAIT(orderA)
        entity->subState++;
        entity->timer = 0x28;
        AT(5, 3, 0x19400, 0x3A0000, 0x50);
        if (!VARIANT)
            ANIM = 7;
        else
            ANIM = 0xF;
        break;
    case BIG_GOLEM_ATTACK_PUNCH_A_WIND_UP:
        WAIT(orderA)
        entity->timer = 0x28;
        entity->subState++;
        AT(5, 3, 0x19400, 0x3A0000, 0x3C);
        if (!VARIANT)
            ANIM = 6;
        else
            ANIM = 0xE;
        break;
    case BIG_GOLEM_ATTACK_PUNCH_A_STRIKE:
        WAIT(orderA)
        entity->timer = 0x18;
        entity->subState++;
        PlaySong(0x86);
        if (!VARIANT)
        {
            ANIM = 8;
            PUNCH_START()
        }
        else
        {
            ANIM = 8;
            PUNCH_START_LOW()
        }
        entity->timer = 0xF;
        break;
    case BIG_GOLEM_ATTACK_PUNCH_A_EXTEND:
        WAIT(orderA)
        entity->timer = 6;
        entity->subState++;
        if (!VARIANT)
        {
            ANIM = 9;
            J(12, 13, 0x17000, 0x2C0000);
        }
        else
        {
            ANIM = 0x11;
            J(12, 13, 0x200, 0x2C0000);
        }
        break;
    case BIG_GOLEM_ATTACK_PUNCH_A_PULL_BACK:
        WAIT(orderA)
        entity->timer = 0x20;
        entity->subState++;
        if (!VARIANT)
        {
            PUNCH_BACK_HIGH()
        }
        else
        {
            PUNCH_BACK(0x19E00)
        }
        entity->timer = 0x18;
        break;
    case BIG_GOLEM_ATTACK_PUNCH_A_HOLD:
        WAIT(orderA)
        entity->timer = 8;
        entity->subState++;
        if (!VARIANT)
            ANIM = 9;
        else
            ANIM = 0x11;
        break;
    case BIG_GOLEM_ATTACK_PUNCH_A_LEAN:
        WAIT(orderA)
        entity->timer = 0x3C;
        entity->subState++;
        ANIM = 3;
        LEAN(6, 8, 7, 1, 2, 0, 0x1A400, 0x1B000, 0x15000)
        if (!VARIANT)
            A(12, 13, 0x18000, 0x2C0000);
        else
            A(12, 13, -0x1000, 0x2C0000);
        break;
    case BIG_GOLEM_ATTACK_PUNCH_A_SETTLE:
        SETTLE(orderA)
        break;
    case BIG_GOLEM_ATTACK_PUNCH_B_LIFT:
        WAIT(orderB)
        entity->subState++;
        entity->timer = 0x28;
        AT(5, 3, 0x19400, 0x3A0000, 0x50);
        if (!VARIANT)
            ANIM = 0xB;
        else
            ANIM = 0x13;
        break;
    case BIG_GOLEM_ATTACK_PUNCH_B_WIND_UP:
        WAIT(orderB)
        entity->timer = 0x28;
        AT(5, 3, 0x19400, 0x3A0000, 0x3C);
        entity->subState++;
        if (!VARIANT)
            ANIM = 0xA;
        else
            ANIM = 0x12;
        break;
    case BIG_GOLEM_ATTACK_PUNCH_B_STRIKE:
        WAIT(orderB)
        entity->timer = 0x18;
        entity->subState++;
        PlaySong(0x86);
        if (!VARIANT)
        {
            ANIM = 0xC;
            PUNCH_START()
        }
        else
        {
            ANIM = 0x14;
            PUNCH_START_LOW()
        }
        entity->timer = 0xF;
        break;
    case BIG_GOLEM_ATTACK_PUNCH_B_EXTEND:
        WAIT(orderB)
        entity->timer = 6;
        entity->subState++;
        if (!VARIANT)
        {
            ANIM = 0xD;
            J(12, 13, 0x17000, 0x2C0000);
        }
        else
        {
            ANIM = 0x15;
            J(12, 13, 0x200, 0x2C0000);
        }
        break;
    case BIG_GOLEM_ATTACK_PUNCH_B_PULL_BACK:
        WAIT(orderB)
        entity->timer = 0x20;
        entity->subState++;
        if (!VARIANT)
        {
            PUNCH_BACK_HIGH()
        }
        else
        {
            PUNCH_BACK(0x19C00)
        }
        entity->timer = 0x18;
        break;
    case BIG_GOLEM_ATTACK_PUNCH_B_HOLD:
        WAIT(orderB)
        entity->timer = 8;
        entity->subState++;
        if (!VARIANT)
            ANIM = 0xD;
        else
            ANIM = 0x15;
        break;
    case BIG_GOLEM_ATTACK_PUNCH_B_LEAN:
        WAIT(orderB)
        entity->timer = 0x64;
        entity->subState++;
        ANIM = 5;
        LEAN(0, 2, 1, 7, 8, 6, 0x1B400, 0x1C000, 0x12000)
        if (!VARIANT)
            A(12, 13, 0x13000, 0x2C0000);
        else
            A(12, 13, -0x6000, 0x2C0000);
        break;
    case BIG_GOLEM_ATTACK_PUNCH_B_FINISH:
        WAIT(orderB)
        FINISH(6)
        break;
    case BIG_GOLEM_ATTACK_THROW:
        BigGolem_SaveParts(entity);
        if ((s8)ANIM == 3)
        {
            entity->subState = BIG_GOLEM_ATTACK_THROW_A_LIFT;
            entity->ext.jointAttack.phase = 0;
            entity->timer = 0x78;
            WINDUP_LEGS(6, 8, 7, 1, 2)
            A(4, 3, 0x1B000, 0x80000);
            AT(5, 3, 0x1B400, 0x3A0000, 0x78);
            A(9, 3, 0x1C000, 0x260000);
            ANIM = 0x16;
            ARMS(0x15000)
            A(12, 13, 0x2800, 0x2C0000);
            entity->timer = 0x1E;
        }
        else
        {
            entity->subState = BIG_GOLEM_ATTACK_THROW_B_LIFT;
            entity->ext.jointAttack.phase = 0;
            entity->timer = 0x78;
            WINDUP_LEGS(0, 2, 1, 7, 8)
            A(4, 3, 0x1B000, 0x80000);
            A(5, 3, 0x1B400, 0x3A0000);
            A(9, 3, 0x1C000, 0x260000);
            ANIM = 0x1A;
            ARMS(0x15000)
            A(12, 13, 0x7800, 0x2C0000);
            entity->timer = 0x50;
        }
        break;
    case BIG_GOLEM_ATTACK_THROW_A_LIFT:
        WAIT(orderA)
        entity->subState++;
        entity->timer = 0x5A;
        A(5, 3, 0x1B400, 0x3A0000);
        ANIM = 0x17;
        break;
    case BIG_GOLEM_ATTACK_THROW_A_SHAKE:
        BigGolem_UpdateParts(entity, orderA);
        if (entity->timer <= 0x2C && !(entity->timer & 0xF))
        {
            ROCK(0, Effect_SpawnFallingPiece(entity->posX.whole + x, entity->posY.whole - 0x680000, vx, 0x1000, entity->spriteLayer + 1, 1))
        }
        if ((s8)--entity->timer > 0)
            break;
        entity->timer = 0x14;
        entity->subState++;
        break;
    case BIG_GOLEM_ATTACK_THROW_A_PREPARE:
        WAIT(orderA)
        entity->timer = 0x14;
        entity->subState++;
        ANIM = 0x18;
        THROW_PREPARE(8, 6, 7, 1, 2, 0x16000)
        entity->timer = 0xC;
        break;
    case BIG_GOLEM_ATTACK_THROW_A_SWING:
        WAIT(orderA)
        entity->timer = 0x28;
        entity->subState++;
        ANIM = 0x19;
        PlaySong(0x71);
        break;
    case BIG_GOLEM_ATTACK_THROW_A_ROCKS:
        BigGolem_UpdateParts(entity, orderA);
        if (!(entity->timer & 7))
        {
            ROCK(0x18000, BigGolem_SpawnRock(entity, entity->posX.whole + x, entity->posY.whole - 0x680000, vx, 0x1000))
        }
        if ((s8)--entity->timer > 0)
            break;
        entity->timer = 8;
        entity->subState++;
        break;
    case BIG_GOLEM_ATTACK_THROW_A_HOLD:
        WAIT(orderA)
        entity->timer = 8;
        entity->subState++;
        ANIM = 0x19;
        break;
    case BIG_GOLEM_ATTACK_THROW_A_LEAN:
        WAIT(orderA)
        entity->timer = 0x3C;
        entity->subState++;
        ANIM = 3;
        LEAN(6, 8, 7, 1, 2, 0, 0x1A400, 0x1B000, 0x15000)
        A(12, 13, 0x18000, 0x2C0000);
        break;
    case BIG_GOLEM_ATTACK_THROW_A_SETTLE:
        SETTLE(orderA)
        break;
    case BIG_GOLEM_ATTACK_PUNCH_A_FINISH:
    case BIG_GOLEM_ATTACK_THROW_A_FINISH:
        WAIT(orderA)
        FINISH(3)
        break;
    case BIG_GOLEM_ATTACK_THROW_B_LIFT:
        WAIT(orderB)
        entity->subState++;
        entity->timer = 0x5A;
        A(5, 3, 0x1B400, 0x3A0000);
        ANIM = 0x1B;
        break;
    case BIG_GOLEM_ATTACK_THROW_B_SHAKE:
        BigGolem_UpdateParts(entity, orderB);
        if (entity->timer <= 0x2C && !(entity->timer & 0xF))
        {
            ROCK(0, Effect_SpawnFallingPiece(entity->posX.whole + x, entity->posY.whole - 0x680000, vx, 0x1000, entity->spriteLayer + 1, 1))
        }
        if ((s8)--entity->timer > 0)
            break;
        entity->timer = 0x14;
        entity->subState++;
        break;
    case BIG_GOLEM_ATTACK_THROW_B_PREPARE:
        WAIT(orderB)
        entity->timer = 0x14;
        entity->subState++;
        ANIM = 0x1C;
        THROW_PREPARE(2, 0, 1, 7, 8, 0x15C00)
        entity->timer = 0xC;
        break;
    case BIG_GOLEM_ATTACK_THROW_B_SWING:
        WAIT(orderB)
        entity->timer = 0x28;
        entity->subState++;
        ANIM = 0x1D;
        PlaySong(0x71);
        break;
    case BIG_GOLEM_ATTACK_THROW_B_ROCKS:
        BigGolem_UpdateParts(entity, orderB);
        if (!(entity->timer & 7))
        {
            ROCK(0x18000, BigGolem_SpawnRock(entity, entity->posX.whole + x, entity->posY.whole - 0x680000, vx, 0x1000))
        }
        if ((s8)--entity->timer > 0)
            break;
        entity->timer = 8;
        entity->subState++;
        break;
    case BIG_GOLEM_ATTACK_THROW_B_HOLD:
        WAIT(orderB)
        entity->timer = 8;
        entity->subState++;
        ANIM = 0x1D;
        break;
    case BIG_GOLEM_ATTACK_THROW_B_LEAN:
        WAIT(orderB)
        entity->timer = 0x3C;
        entity->subState++;
        ANIM = 5;
        LEAN(0, 2, 1, 7, 8, 6, 0x1B400, 0x1C000, 0x12000)
        A(12, 13, 0x13000, 0x2C0000);
        break;
    case BIG_GOLEM_ATTACK_PUNCH_B_SETTLE:
    case BIG_GOLEM_ATTACK_THROW_B_SETTLE:
        SETTLE(orderB)
        break;
    case BIG_GOLEM_ATTACK_THROW_B_FINISH:
        WAIT(orderB)
        FINISH(6)
        break;
    }
}

/* Big Golem joint step: like the golem Golem_UpdatePart, but every part has
 * its own countdown interpolationTimer as divisor and a swing state
 * easingState (1: wait for half of interpolationDuration, 2: slow down until
 * interpolationDuration reaches interpolationDurationLimit). Parts 5 and 12
 * also turn toward their resting angle. */
void BigGolem_UpdatePart(struct EwramData_EntityData *entity, s32 index)
{
    struct BigGolemPart *parts = entity->ext.bigGolem.parts;
    /* All 22 position entries share one layout. Attack poses 22–29
     * only have angle entries, so never index positions with those IDs. */
    const s16 *pose = sBigGolemPartPoses[0];
    const s32 *angles = sBigGolemPartAngles[(s8)entity->ext.joint.pose];
    s32 x, y, dx, dy, timer;
    struct BigGolemPart *p = (struct BigGolemPart *)(index * sizeof(struct BigGolemPart) + (u32)parts);
    timer = p->interpolationTimer;
    if (timer == 0) timer = 1;
    p->interpolationTimer--;
    if (p->targetSwingAngle == 0 && p->swingAngle == 0)
    {
        struct BigGolemPart *part;
        if (entity->flipX) x = -(pose[index * 2] * 0x10000);
        else x = pose[index * 2] * 0x10000;
        y = pose[index * 2 + 1] * 0x10000;
        part = (struct BigGolemPart *)(index * sizeof(struct BigGolemPart) + (u32)parts);
        dx = part->offsetX;
        x -= dx;
        dy = part->offsetY;
        y -= dy;
        dx += x / timer;
        part->offsetX = dx;
        dy += y / timer;
        part->offsetY = dy;
        if (index == 5 || index == 12)
        {
            s32 angle;
            if (index == 5) x = angles[0];
            else if (index == 12) x = angles[1];
            if (entity->flipX) x = 0x20000 - x;
            angle = parts[index].rotationAngle;
            x -= angle;
            angle += x / timer;
            parts[index].rotationAngle = angle;
        }
    }
    else
    {
        struct BigGolemPart *part = (struct BigGolemPart *)(index * sizeof(struct BigGolemPart) + (u32)parts);
        s32 swing;
        if (part->easingState == 0)
        {
            x = part->targetSwingAngle;
            swing = part->swingAngle;
            x -= swing;
            swing += x / timer;
            part->swingAngle = swing;
            swing += 0x4000;
            x = Sin(swing);
            y = Sin(part->swingAngle);
            x = FixedMultiply(x, part->linkLength);
            y = FixedMultiply(y, part->linkLength);
            if (part->anchorXOrSentinel == (s32)0x80000000)
            {
                part->offsetX = parts[part->anchorYOrPartIndex].offsetX + x;
                part->offsetY = parts[part->anchorYOrPartIndex].offsetY + y;
            }
            else
            {
                part->offsetX = part->anchorXOrSentinel + x;
                part->offsetY = part->anchorYOrPartIndex + y;
            }
            if (index == 5 || index == 12)
            {
                s32 angle;
                if (index == 5) x = angles[0];
                else if (index == 12) x = angles[1];
                if (entity->flipX) x = 0x20000 - x;
                angle = parts[index].rotationAngle;
                x -= angle;
                angle += x / timer;
                parts[index].rotationAngle = angle;
            }
        }
        else
        {
            if (part->easingState == 1)
            {
                if (part->interpolationTimer <= part->interpolationDuration / 2)
                    part->easingState = 2;
            }
            else if (part->easingState == 2)
            {
                part->interpolationTimer++;
                part->interpolationDuration++;
                timer = part->interpolationTimer;
                if (part->interpolationDuration >= part->interpolationDurationLimit)
                    part->easingState = 3;
            }
            part = (struct BigGolemPart *)(index * sizeof(struct BigGolemPart) + (u32)parts);
            x = part->targetSwingAngle;
            swing = part->swingAngle;
            x -= swing;
            swing += x / timer;
            part->swingAngle = swing;
            swing += 0x4000;
            x = Sin(swing);
            y = Sin(part->swingAngle);
            x = FixedMultiply(x, part->linkLength);
            y = FixedMultiply(y, part->linkLength);
            if (part->anchorXOrSentinel == (s32)0x80000000)
            {
                part->offsetX = parts[part->anchorYOrPartIndex].offsetX + x;
                part->offsetY = parts[part->anchorYOrPartIndex].offsetY + y;
            }
            else
            {
                part->offsetX = part->anchorXOrSentinel + x;
                part->offsetY = part->anchorYOrPartIndex + y;
            }
            if (index == 5 || index == 12)
            {
                s32 angle;
                if (index == 5) x = angles[0];
                else if (index == 12) x = angles[1];
                if (entity->flipX) x = 0x20000 - x;
                angle = parts[index].rotationAngle;
                x -= angle;
                angle += x / timer;
                parts[index].rotationAngle = angle;
            }
        }
    }
}

/**
 * @brief AC298 | Face the direction given by Entity_IsTargetRight; when turning
 * around mirror the x offsets of all 14 parts and the angle rotationAngle of parts
 * 2, 4, 5, 8, 12 and 13.
 */
void BigGolem_FaceTarget(struct EwramData_EntityData *entity)
{
    u32 flipX = entity->flipX;
    struct BigGolemPart *parts;
    s32 i;

    if (flipX != Entity_IsTargetRight(entity))
    {
        entity->flipX ^= 1;
        parts = entity->ext.bigGolem.parts;
        for (i = 0; i < 14; i++)
        {
            parts[i].offsetX = -parts[i].offsetX;
            if (i == 2 || i == 4 || i == 5 || i == 8 || i == 12 || i == 13)
                parts[i].rotationAngle = 0x20000 - parts[i].rotationAngle;
        }
    }
}

/**
 * @brief AC314 | Hang part partIndex from part anchorIndex: store the parent,
 * the distance (length, or measured when 0), interpolationTimer =
 * interpolationDuration = duration, easingState = 0, the angle to the parent +
 * 0x10000 (swingAngle) and the swing base targetSwingAngle from angleSpec
 * (mirrored when facing right); a angleSpec with |angleSpec| > 0xFFFF is an
 * absolute angle, also copied to swingAngle.
 */
void BigGolem_AttachPartAbsolute(struct EwramData_EntityData *entity, s32 partIndex, s32 anchorIndex, s32 angleSpec, s32 length, s32 duration)
{
    struct BigGolemPart *parts = entity->ext.bigGolem.parts;
    // &parts[partIndex], written as integer arithmetic (offset + base) as in
    // the original
    struct BigGolemPart *part = (struct BigGolemPart *)(partIndex * sizeof(struct BigGolemPart) + (u32)parts);
    s32 dx;
    s32 dy;
    s32 baseAngle;
    s32 angle;
    struct BigGolemPart *anglePart;

    part->easingState = 0;
    part->interpolationTimer = duration;
    part->interpolationDuration = duration;
    part->anchorXOrSentinel = 0x80000000;
    part->anchorYOrPartIndex = anchorIndex;
    if (length != 0)
    {
        part->linkLength = length;
    }
    else
    {
        dx = parts[anchorIndex].offsetX - part->offsetX;
        dy = parts[anchorIndex].offsetY - part->offsetY;
        dx = FixedMultiply(dx, dx);
        dy = FixedMultiply(dy, dy);
        part->linkLength = (u32)(Sqrt(dx + dy) << 16) >> 8;
    }
    dx = parts[partIndex].offsetX - parts[anchorIndex].offsetX;
    dy = parts[partIndex].offsetY - parts[anchorIndex].offsetY;
    angle = ArcTan2(Q16_TO_INT(dx), Q16_TO_INT(dy));
    anglePart = (struct BigGolemPart *)(partIndex * sizeof(struct BigGolemPart) + (u32)parts);
    anglePart->swingAngle = baseAngle = (u16)angle + ANGLE_360;
    if ((angleSpec < 0 ? -angleSpec : angleSpec) > 0xFFFF)
    {
        if (entity->flipX)
        {
            if (angleSpec > 0x18000)
                anglePart->targetSwingAngle = 0x38000 - angleSpec;
            else
                anglePart->targetSwingAngle = 0x28000 - angleSpec;
        }
        else
        {
            anglePart->targetSwingAngle = angleSpec;
        }
        {
            struct BigGolemPart *absolutePart = (struct BigGolemPart *)(partIndex * sizeof(struct BigGolemPart) + (u32)parts);

            absolutePart->swingAngle = absolutePart->targetSwingAngle;
        }
    }
    else if (entity->flipX)
    {
        anglePart->targetSwingAngle = baseAngle - angleSpec;
    }
    else
    {
        anglePart->targetSwingAngle = baseAngle + angleSpec;
    }
}

/**
 * @brief AC468 | Hang part partIndex from part anchorIndex: store the parent,
 * the distance (length, or measured when 0), interpolationTimer =
 * interpolationDuration = duration, easingState = 0, the angle to the parent +
 * 0x10000 (swingAngle) and the swing base targetSwingAngle from angleSpec
 * (mirrored when facing right).
 */
void BigGolem_AttachPart(struct EwramData_EntityData *entity, s32 partIndex, s32 anchorIndex, s32 angleSpec, s32 length, s32 duration)
{
    struct BigGolemPart *parts = entity->ext.bigGolem.parts;
    // &parts[partIndex], written as integer arithmetic (offset + base) as in
    // the original
    struct BigGolemPart *part = (struct BigGolemPart *)(partIndex * sizeof(struct BigGolemPart) + (u32)parts);
    s32 dx;
    s32 dy;
    s32 baseAngle;
    s32 angle;
    struct BigGolemPart *anglePart;

    part->easingState = 0;
    part->interpolationTimer = duration;
    part->interpolationDuration = duration;
    part->anchorXOrSentinel = 0x80000000;
    part->anchorYOrPartIndex = anchorIndex;
    if (length != 0)
    {
        part->linkLength = length;
    }
    else
    {
        dx = parts[anchorIndex].offsetX - part->offsetX;
        dy = parts[anchorIndex].offsetY - part->offsetY;
        dx = FixedMultiply(dx, dx);
        dy = FixedMultiply(dy, dy);
        part->linkLength = (u32)(Sqrt(dx + dy) << 16) >> 8;
    }
    dx = parts[partIndex].offsetX - parts[anchorIndex].offsetX;
    dy = parts[partIndex].offsetY - parts[anchorIndex].offsetY;
    angle = ArcTan2(Q16_TO_INT(dx), Q16_TO_INT(dy));
    anglePart = (struct BigGolemPart *)(partIndex * sizeof(struct BigGolemPart) + (u32)parts);
    anglePart->swingAngle = baseAngle = (u16)angle + ANGLE_360;
    if ((angleSpec < 0 ? -angleSpec : angleSpec) > 0xFFFF)
    {
        if (entity->flipX)
        {
            if (angleSpec > 0x18000)
                anglePart->targetSwingAngle = 0x38000 - angleSpec;
            else
                anglePart->targetSwingAngle = 0x28000 - angleSpec;
        }
        else
        {
            anglePart->targetSwingAngle = angleSpec;
        }
    }
    else if (entity->flipX)
    {
        anglePart->targetSwingAngle = baseAngle - angleSpec;
    }
    else
    {
        anglePart->targetSwingAngle = baseAngle + angleSpec;
    }
}

/* Flash and reduce the shared HP; end the boss encounter at zero HP. */
void BigGolem_OnDamaged(struct EwramData_EntityData *entity, s32 attacker, u16 *hit, s32 damage)
{
    entity->hitFlashTimer = 8;
    entity->hp -= damage;
    if ((s8)entity->ext.bigGolem.hitCount < 10)
        entity->ext.bigGolem.hitCount++;
    entity->ext.bigGolem.hit = 1;
    if ((s16)entity->hp <= 0)
    {
        Enemy_DropRewards(entity);
        Anim_StartIndexed(entity, 3, 0, 1);
        PlaySong(SE_ENEMY_DEATH);
        entity->palette = entity->basePalette;
        entity->timer = 60;
        entity->state = BIG_GOLEM_STATE_DEATH;
        entity->subState = 0;
        if (entity->spawnParam0 != 0)
        {
            BossDefeatEffect_Spawn(entity->posX.whole, entity->posY.whole - 0x200000);
            BossRecoveryPickup_SpawnWide((s16)entity->posX.part16.integer, 32, 12, 96, 0);
            Player_SetSelectedTarget(NULL);
        }
    }
}

/* Contact from parts 12/13 during the parent's early attack substates
 * also pushes the player horizontally away and upwards. */
void BigGolemPart_OnContact(struct EwramData_EntityData *entity)
{
    struct PlayerContactDamage contact;
    struct EwramData_EntityData *parent = entity->ext.jointPart.owner;
    contact.attack = entity->attack;
    contact.attributes = 0;
    contact.unused = 0;
    if (parent->state == BIG_GOLEM_STATE_ATTACK && parent->subState <= BIG_GOLEM_ATTACK_PUNCH_B_FINISH && (entity->ext.jointPart.index == 12 || entity->ext.jointPart.index == 13))
    {
        s32 vx;
        contact.reaction = 3;
        /* Original call occurs before the contact coordinates are assigned
         * below. Preserve this order; revisit when making a portable runtime. */
        Player_ApplyContactDamage(&contact);
        vx = -0x40000;
        if (gEwramData->playerState.player->posX.whole > entity->posX.whole)
            vx = -vx;
        Player_SetKnockbackVelocity(vx, -0x24000);
    }
    else
        contact.reaction = 0;
    contact.sourceX = entity->posX.whole;
    contact.sourceY = entity->posY.whole;
    Player_ApplyContactDamage(&contact);
}

/* Big Golem part update: joint following, weapon collision and death motion. */
#define HAS_SPRITE(e) (e->ext.jointPart.index == 2 || e->ext.jointPart.index == 4 || e->ext.jointPart.index == 5 || e->ext.jointPart.index == 8 || e->ext.jointPart.index == 12 || e->ext.jointPart.index == 13)
#define HAD_SPRITE(e) (e->ext.jointPart.index == 2 || e->ext.jointPart.index == 5 || e->ext.jointPart.index == 8 || e->ext.jointPart.index == 11 || e->ext.jointPart.index == 12 || e->ext.jointPart.index == 13)

/**
 * @brief Part entity update: follow its joint of the parent golem (palette,
 * flip, position), handle the weapon/contact boxes and the death motion.
 */
void BigGolemPart_Update(struct EwramData_EntityData *entity)
{
    struct HitResult result;
    u8 timers[14];
    s16 offsets[14];
    struct HitBoxBytes box;
    struct EwramData_EntityData *parent = entity->ext.bigGolemPart.owner;
    struct BgLayerState *camera = &gEwramData->bgInfo[1];
    struct BigGolemPart *parts;
    s32 x, y, size;

    memcpy(timers, sBigGolemPartTimers, sizeof(timers));
    memcpy(offsets, sBigGolemPartOffsets, sizeof(offsets));
    if (entity->state == BIG_GOLEM_PART_STATE_ACTIVE)
    {
        if (parent != NULL && parent->updateFunc != NULL
            && parent->enemyId == entity->enemyId)
        {
            parts = parent->ext.bigGolem.parts;
            if (parent->palette == 4)
                entity->palette = 4;
            else
                entity->palette = entity->basePalette;
            entity->flipX = parent->flipX;
            entity->timer++;
            entity->posX.whole = parent->posX.whole + parts[entity->ext.jointPart.index].offsetX;
            entity->posY.whole = parent->posY.whole + parts[entity->ext.jointPart.index].offsetY;
            if (entity->ext.jointPart.index == 2 || entity->ext.jointPart.index == 4 || entity->ext.jointPart.index == 8 || entity->ext.jointPart.index == 13)
            {
                u16 angle;

                x = parts[entity->ext.jointPart.anchor].offsetX;
                x -= parts[entity->ext.jointPart.index].offsetX;
                y = parts[entity->ext.jointPart.anchor].offsetY;
                y -= parts[entity->ext.jointPart.index].offsetY;
                angle = ArcTan2(Q16_TO_INT(x), Q16_TO_INT(y));
                if (entity->ext.jointPart.index == 4)
                {
                    if (entity->flipX)
                        entity->velX.whole = angle + 0x2700;
                    else
                        entity->velX.whole = angle + 0x5900;
                }
                else
                    entity->velX.whole = angle - ANGLE_90;
                parts[entity->ext.jointPart.index].rotationAngle = entity->velX.whole;
            }
            else if (entity->ext.jointPart.index == 5 || entity->ext.jointPart.index == 12)
                entity->velX.whole = parts[entity->ext.jointPart.index].rotationAngle;
            if (parent->state == BIG_GOLEM_STATE_DEATH)
            {
                entity->state = BIG_GOLEM_PART_STATE_DEATH;
                entity->subState = 0;
                entity->ext.bigGolemPart.angle = entity->velX.whole;
                entity->ext.bigGolemPart.spin = (RandomNumberGenerator() & 0xFF) - 0x80;
                entity->ext.bigGolemPart.floorY = parent->posY.part16.integer + (s16)camera->yPos.part16.integer + offsets[entity->ext.jointPart.index];
                entity->accelY.whole = 0x1800;
                entity->accelX.whole = 0;
                entity->velX.whole = (RandomNumberGenerator() & 0x3FFF) - 0x2000;
                entity->velY.whole = 0;
                entity->timer = timers[entity->ext.jointPart.index];
                return;
            }
            if ((parent->ext.joint.hurtMask >> entity->ext.jointPart.index) & 1)
            {
                if (entity->ext.jointPart.index == 2 || entity->ext.jointPart.index == 8 || entity->ext.jointPart.index == 13)
                {
                    size = ((entity->timer & 1) + 1) * 21;
                    if (entity->flipX)
                    {
                        x = Sin(ANGLE_180 - parts[entity->ext.jointPart.index].rotationAngle);
                        y = Sin(ANGLE_90 - parts[entity->ext.jointPart.index].rotationAngle);
                    }
                    else
                    {
                        x = Sin(parts[entity->ext.jointPart.index].rotationAngle + ANGLE_180);
                        y = Cos(parts[entity->ext.jointPart.index].rotationAngle);
                    }
                    box.x = Q16_TO_INT(size * x) - 10;
                    box.y = Q16_TO_INT(size * y) - 10;
                    box.w = 20;
                    box.h = 20;
                    HitBox_SetAttack(entity, &box);
                    HitBox_SetBody(entity, &box);
                    HitBox_SetBody(parent, &box);
                    entity->hit.flags &= (u8)~HIT_NO_DAMAGE;
                    entity->hit.flags &= (u8)~HIT_NO_ATTACK;
                    Hit_CheckWithPlayerSharedHistory(&result, entity, parent);
                }
                else if (entity->ext.jointPart.index == 3)
                {
                    box.x = -16;
                    box.y = -64;
                    box.w = 32;
                    box.h = 90;
                    HitBox_SetAttack(entity, &box);
                    HitBox_SetBody(entity, &box);
                    HitBox_SetBody(parent, &box);
                    entity->hit.flags &= (u8)~HIT_NO_DAMAGE;
                    entity->hit.flags &= (u8)~HIT_NO_ATTACK;
                    Hit_CheckWithPlayerSharedHistory(&result, entity, parent);
                }
                else if (entity->ext.jointPart.index == 5)
                {
                    box.x = -12;
                    box.y = -10;
                    box.w = 24;
                    box.h = 48;
                    HitBox_SetAttack(entity, &box);
                    HitBox_SetBody(entity, &box);
                    HitBox_SetBody(parent, &box);
                    entity->hit.flags &= (u8)~HIT_NO_DAMAGE;
                    entity->hit.flags &= (u8)~HIT_NO_ATTACK;
                    Hit_CheckWithPlayerSharedHistory(&result, entity, parent);
                }
                else if (entity->ext.jointPart.index == 12)
                {
                    size = 21;
                    if (entity->flipX)
                    {
                        x = Sin(ANGLE_180 - parts[entity->ext.jointPart.index].rotationAngle);
                        y = Sin(ANGLE_90 - parts[entity->ext.jointPart.index].rotationAngle);
                    }
                    else
                    {
                        x = Sin(parts[entity->ext.jointPart.index].rotationAngle + ANGLE_180);
                        y = Cos(parts[entity->ext.jointPart.index].rotationAngle);
                    }
                    box.x = Q16_TO_INT(size * x) - 9;
                    box.y = Q16_TO_INT(size * y) - 9;
                    box.w = 18;
                    box.h = 18;
                    HitBox_SetAttack(entity, &box);
                    HitBox_SetBody(entity, &box);
                    HitBox_SetBody(parent, &box);
                    entity->hit.flags &= (u8)~HIT_NO_ATTACK;
                    Hit_CheckWithPlayerSharedHistory(&result, entity, parent);
                }
            }
            else
            {
                entity->hit.flags |= HIT_NO_DAMAGE;
                entity->hit.flags |= HIT_NO_ATTACK;
            }
            if (HAS_SPRITE(entity))
                ObjAffine_Set(entity->velX.whole, 0x10000, 0x10000, entity->flipX, entity->flipY, entity->affineIndex);
            return;
        }
        if (HAD_SPRITE(entity)) ObjAffine_Free(entity->affineIndex);
        EntityDelete(entity);
    }
    else
    {
        if (entity->subState == 0)
        {
            entity->subState++;
            entity->scrollWithBg = 1;
            if (entity->ext.jointPart.index == 13) entity->subState = 10;
        }
        entity->hidden = Entity_GetVisibilityPattern(entity->timer);
        if (entity->timer <= 60)
        {
            EntityAccelerateAndMove(entity, 0x60000);
            entity->ext.bigGolemPart.angle += entity->ext.bigGolemPart.spin;
            if (entity->subState == 1
                && entity->posY.part16.integer + (s16)camera->yPos.part16.integer >= entity->ext.bigGolemPart.floorY)
            {
                entity->velX.whole = 0;
                entity->accelX.whole = 0;
                entity->velY.whole = 0;
                entity->accelY.whole = 0;
                entity->ext.bigGolemPart.spin = 0;
                entity->subState++;
                if ((entity->ext.jointPart.index < 1 || entity->ext.jointPart.index > 3)
                    && entity->ext.jointPart.index != 7)
                    PlaySong(0x71);
            }
        }
        if (entity->subState == 2 && parent->spawnParam0 == 0 && (entity->timer & 7) == 0)
            Effect_SpawnRandom(entity->posX.whole, entity->posY.whole - 0x40000, 0x100000, 0x100000, entity->spriteLayer - 1);
        if (HAS_SPRITE(entity))
            ObjAffine_Set(entity->ext.bigGolemPart.angle, 0x10000, 0x10000, entity->flipX, entity->flipY, entity->affineIndex);
        if (--entity->timer <= 1)
        {
            if (HAS_SPRITE(entity)) ObjAffine_Free(entity->affineIndex);
            if (entity->ext.jointPart.index == 5) PlaySong(SE_ENEMY_DEATH);
            EntityDelete(entity);
        }
        else if (!entity->hidden)
        {
            if (entity->posY.part16.integer < -24) entity->hidden = 1;
            else if (entity->posY.part16.integer > 240) entity->hidden = 1;
        }
    }
}

/**
 * @brief Spawn a thrown rock at (x, y) with velocity (vx, vy): BigGolemRock_Update,
 * shared object graphics and a contact box (BigGolemRock_DamagePlayerOnContact);
 * deleted again when the graphics are missing.
 */
void BigGolem_SpawnRock(struct EwramData_EntityData *parent, s32 x, s32 y, s32 vx, s32 vy)
{
    u32 collision = 0x0808FCFC;
    struct EwramData_EntityData *shot = EntityCreateInRange(ENTITY_SLOT_OBJECT_FIRST, ENTITY_SLOT_OBJECT_LAST, BigGolemRock_Update);
    if (shot != NULL)
    {
        s32 tiles = ObjGfx_Find(sCommonObjectGfx);
        if (tiles < 0)
        {
            EntityDelete(shot);
            return;
        }
        Sprite_Attach(shot, sCommonObjectSpriteSheet, tiles, 6);
        shot->animFrame = 0x42;
        shot->drawFunc = Sprite_DrawEntity;
        Hit_Enable(shot, 10, BigGolemRock_DamagePlayerOnContact, BigGolemRock_OnKilled);
        HitBox_SetAttack(shot, &collision);
        HitBox_SetBody(shot, &collision);
        shot->hit.flags &= ~HIT_NO_DAMAGE;
        shot->hit.flags &= ~HIT_NO_ATTACK;
        shot->scrollWithBg = 1;
        shot->spriteLayer = parent->spriteLayer + 1;
        ENTITY_OWNER(shot) = parent;
        shot->posX.whole = x;
        shot->posY.whole = y;
        shot->velX.whole = vx;
        shot->velY.whole = vy;
        shot->accelY.whole = Q16(0.125);
        shot->flipX = parent->flipX;
        shot->attack = parent->attack;
    }
}

/* Big Golem body-part helpers. */
#define BIG_GOLEM_PART_COUNT 14

/**
 * @brief ACEC4 | Move the entity by the mean x of parts partIndex0 and
 * partIndex1 and shift all parts back by the same amount.
 */
void BigGolem_RecenterOnParts(struct EwramData_EntityData *entity, s32 partIndex0, s32 partIndex1)
{
    struct BigGolemPart *parts = entity->ext.bigGolem.parts;
    s32 shift = (parts[partIndex0].offsetX + parts[partIndex1].offsetX) / 2;
    s32 i;

    entity->posX.whole += shift;
    for (i = BIG_GOLEM_PART_COUNT - 1; i >= 0; parts++, i--)
        parts->offsetX -= shift;
}

/**
 * @brief ACF00 | Set the y offset of part partIndex.
 */
void BigGolem_SetPartYOffset(struct EwramData_EntityData *entity, s32 partIndex, s32 offsetY)
{
    entity->ext.bigGolem.parts[partIndex].offsetY = offsetY;
}

/**
 * @brief ACF10 | Unless timer is 0, run BigGolem_UpdatePart on parts 0..13.
 */
void BigGolem_UpdateAllParts(struct EwramData_EntityData *entity)
{
    s32 i;

    if (entity->timer != 0)
    {
        for (i = 0; i < BIG_GOLEM_PART_COUNT; i++)
            BigGolem_UpdatePart(entity, i);
    }
}

/**
 * @brief ACF30 | Unless timer is 0, run BigGolem_UpdatePart on the 14 parts
 * listed in order.
 */
void BigGolem_UpdateParts(struct EwramData_EntityData *entity, s8 *order)
{
    s32 i;

    if (entity->timer != 0)
    {
        for (i = 0; i < BIG_GOLEM_PART_COUNT; i++)
            BigGolem_UpdatePart(entity, order[i]);
    }
}

/**
 * @brief Clear the swing base targetSwingAngle and angle swingAngle of part
 * index.
 */
void BigGolem_ResetPartAngles(struct EwramData_EntityData *entity, s32 partIndex)
{
    struct BigGolemPart *parts = entity->ext.bigGolem.parts;

    parts[partIndex].targetSwingAngle = 0;
    parts[partIndex].swingAngle = 0;
}

/**
 * @brief ACF6C | BigGolem_AttachPartAbsolute with half of duration, then set
 * easingState = 1 and interpolationDurationLimit = duration of part partIndex.
 */
void BigGolem_AttachPartAbsoluteEased(struct EwramData_EntityData *entity, s32 partIndex, s32 anchorIndex, s32 angleSpec, s32 length, s32 duration)
{
    struct BigGolemPart *parts;

    BigGolem_AttachPartAbsolute(entity, partIndex, anchorIndex, angleSpec, length, duration / 2);
    parts = entity->ext.bigGolem.parts;
    parts[partIndex].easingState = 1;
    parts[partIndex].interpolationDurationLimit = duration;
}

/**
 * @brief ACFA0 | Same as BigGolem_AttachPartAbsoluteEased with
 * BigGolem_AttachPart.
 */
void BigGolem_AttachPartEased(struct EwramData_EntityData *entity, s32 partIndex, s32 anchorIndex, s32 angleSpec, s32 length, s32 duration)
{
    struct BigGolemPart *parts;

    BigGolem_AttachPart(entity, partIndex, anchorIndex, angleSpec, length, duration / 2);
    parts = entity->ext.bigGolem.parts;
    parts[partIndex].easingState = 1;
    parts[partIndex].interpolationDurationLimit = duration;
}

/**
 * @brief ACFD4 | Save the offsets of all parts (offsetX/offsetY ->
 * savedOffsetX/savedOffsetY).
 */
void BigGolem_SaveParts(struct EwramData_EntityData *entity)
{
    struct BigGolemPart *parts = entity->ext.bigGolem.parts;
    s32 i;

    for (i = BIG_GOLEM_PART_COUNT - 1; i >= 0; parts++, i--)
    {
        parts->savedOffsetX = parts->offsetX;
        parts->savedOffsetY = parts->offsetY;
    }
}

/**
 * @brief ACFF0 | Restore the offsets saved by BigGolem_SaveParts.
 */
void BigGolem_RestoreParts(struct EwramData_EntityData *entity)
{
    struct BigGolemPart *parts = entity->ext.bigGolem.parts;
    s32 i;

    for (i = BIG_GOLEM_PART_COUNT - 1; i >= 0; parts++, i--)
    {
        parts->offsetX = parts->savedOffsetX;
        parts->offsetY = parts->savedOffsetY;
    }
}

/* Route damage through the parent at this part's position, restoring its
 * coordinates afterwards. Parts 12/13 play a guarded-hit sound. */
void BigGolemPart_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit)
{
    struct EwramData_EntityData *parent = entity->ext.jointPart.owner;
    s32 x, y, damage;
    if (entity->ext.jointPart.index == 12 || entity->ext.jointPart.index == 13)
    {
        x = parent->posX.whole;
        y = parent->posY.whole;
        parent->posX.whole = entity->posX.whole;
        parent->posY.whole = entity->posY.whole;
        Player_CalculateAttackPower(hit[2]);
        Hit_ResolveDamage(parent, (struct EwramData_EntityData *)attacker, hit, 0);
        parent->posX.whole = x;
        parent->posY.whole = y;
        PlaySong(SE_METAL_HIT);
    }
    else
    {
        x = parent->posX.whole;
        y = parent->posY.whole;
        parent->posX.whole = entity->posX.whole;
        parent->posY.whole = entity->posY.whole;
        damage = Player_CalculateAttackPower(hit[2]);
        damage = Hit_ResolveDamage(parent, (struct EwramData_EntityData *)attacker, hit, damage);
        parent->posX.whole = x;
        parent->posY.whole = y;
        damage = (s16)damage;
        Entity_ShowDamage(entity, damage, 0);
        BigGolem_OnDamaged(entity->ext.jointPart.owner, attacker, hit, damage);
    }
}

/**
 * @brief AD0B8 | State 0: fall (max 0x40000) with a hitbox owned by
 * ENTITY_OWNER; delete when off screen.
 */
void BigGolemRock_Update(struct EwramData_EntityData *entity)
{
    struct HitResult result;
    struct EwramData_EntityData *golem = ENTITY_OWNER(entity);

    if (entity->state == OBJ_STATE_INIT)
    {
        EntityAccelerateAndMove(entity, 0x40000);
        if (EntityIsOutsideScreen(entity, 1))
            EntityDelete(entity);
        else
            Hit_CheckWithPlayerSharedHistory(&result, entity, golem);
    }
}

/**
 * @brief AD0F8 | Same as Enemy_DamagePlayerOnContact.
 */
void BigGolemRock_DamagePlayerOnContact(struct EwramData_EntityData *entity)
{
    Entity_DamagePlayerOnContact(entity, 0, 0, 0);
}

/**
 * @brief Same as GolemDebris_OnKilled: hit effect, two falling pieces, delete.
 */
void BigGolemRock_OnKilled(struct EwramData_EntityData *entity, s32 attacker, u16 *hit)
{
    s32 jitterX;
    s32 jitterY;

    Player_CalculateAttackPower(hit[2]);
    HitEffect_Spawn((s16)entity->posX.part16.integer, (s16)entity->posY.part16.integer, 0);
    jitterX = (RandomNumberGenerator() & 0x1FFFF) - 0x10000;
    jitterY = (RandomNumberGenerator() & 0x1FFFF) - 0x10000;
    Effect_SpawnFallingPiece(entity->posX.whole, entity->posY.whole, entity->velX.whole + jitterX,
                 entity->velY.whole + jitterY, entity->spriteLayer, 0);
    jitterX = (RandomNumberGenerator() & 0x1FFFF) - 0x10000;
    jitterY = (RandomNumberGenerator() & 0x1FFFF) - 0x10000;
    Effect_SpawnFallingPiece(entity->posX.whole, entity->posY.whole, entity->velX.whole + jitterX,
                 entity->velY.whole + jitterY, entity->spriteLayer, 0);
    EntityDelete(entity);
}

/* Big Golem graphics: allocate tiles and two palette variants. */
u8 BigGolem_LoadGraphics(struct EwramData_EntityData *entity)
{
    s32 tiles = ObjGfx_LoadResource(sBigGolemGfx, 0);
    if (tiles < 0)
        return 0;
    entity->ext.bigGolem.palette0 = ObjPalette_FindOrLoadVariant(sBigGolemPalette, 0);
    entity->ext.bigGolem.palette1 = ObjPalette_FindOrLoadVariant(sBigGolemPalette, 1);
    entity->basePalette = entity->ext.bigGolem.palette0;
    Sprite_Attach(entity, sBigGolemSpriteSheet, tiles, entity->basePalette);
    entity->drawFunc = Sprite_DrawEntity;
    return 1;
}

/**
 * @brief AD234 | Same as Enemy_DamagePlayerOnContact.
 */
void BigGolem_DamagePlayerOnContact(struct EwramData_EntityData *entity)
{
    Entity_DamagePlayerOnContact(entity, 0, 0, 0);
}

/**
 * @brief AD260 | Same as Manticore_OnHit.
 */
void BigGolem_OnHit(struct EwramData_EntityData *entity, s32 attacker, u16 *hit)
{
    s16 damage = Hit_ResolveDamage(entity, (struct EwramData_EntityData *)attacker, hit, Player_CalculateAttackPower(hit[2]));

    Entity_ShowDamage(entity, damage, 0);
    BigGolem_OnDamaged(entity, attacker, hit, damage);
}
