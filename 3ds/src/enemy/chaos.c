/*
 * Chaos (final boss): first form, orbs, rings, shots and marks, second form, its parts, snake and effects.
 */
#include "core.h"
#include "music.h"
#include "player_level.h"
#include "graphics.h"
#include "structs/ewram.h"
#include "player_core.h"
#include "sound.h"
#include "syscalls.h"
#include "structs/main.h"
#include "gameplay.h"
#include "entity_util.h"
#include "map_screen.h"
#include "map_flags.h"
#include "boss_defeat.h"
#include "damage_numbers.h"
#include "effects.h"
#include "enemy_common.h"
#include "entity_common.h"
#include "entity_motion.h"
#include "hitbox.h"
#include "math_anim.h"
#include "oam.h"
#include "obj_gfx.h"
#include "obj_palette.h"
#include "palette.h"
#include "data/data_118B48.h"
#include "data/data_4F1444.h"
#include "player_soma.h"
#include "soul_pickup.h"
#include "entity_hit.h"
#include "constants/songs.h"
#include "constants/hit_flags.h"
#include "constants/entity_states.h"

/* Chaos core creation. */
/* allocation of 10 words in the Chaos core's ext.chaos.data */
struct ChaosData {
    s32 graphics;
    s32 palette;
    s32 palette2;
    s32 bgRotation;
    s32 bgAngle;
    s32 bgScale;
    s32 bgRadius;
    struct EwramData_EntityData *orbs[3];
};


s32 Chaos_StartSecondForm(struct EwramData_EntityData *);
u8 Chaos_LoadGraphics(struct EwramData_EntityData *);
struct EwramData_EntityData *Chaos_CreateBackground(struct EwramData_EntityData *);
struct EwramData_EntityData *Chaos_CreateOuterRing(struct EwramData_EntityData *, u16, u16, u16);
struct EwramData_EntityData *Chaos_CreateInnerRing(struct EwramData_EntityData *, u16, u16, u16);
struct EwramData_EntityData *Chaos_CreateOrb(struct EwramData_EntityData *, u16, s32, s32);
void Chaos_CreateMark(struct EwramData_EntityData *, s32);
void ChaosOuterRing_Update(struct EwramData_EntityData *entity);
void ChaosInnerRing_Update(struct EwramData_EntityData *entity);
void ChaosOrb_Update(struct EwramData_EntityData *entity);
void ChaosOrb_OnHit(struct EwramData_EntityData *entity, struct EwramData_EntityData *attacker, u16 *hit);
void ChaosOrb_CreateHalo(struct EwramData_EntityData *, s32);
struct EwramData_EntityData *ChaosOrb_CreateAura(struct EwramData_EntityData *orb, s32 pal, s32 kind, s32 timer);
void ChaosOrb_CreateShellPiece(struct EwramData_EntityData *orb, s32 frame, s32 timer);
void ChaosOrb_SpawnSeedShot(struct EwramData_EntityData *orb, s32 x, s32 y, s32 delay);
void ChaosOrb_SpawnSpark(struct EwramData_EntityData *orb, s32 x, s32 y);
void ChaosOrb_SpawnSoulShot(struct EwramData_EntityData *orb, s32 x, s32 y);
void ChaosShellPiece_Update(struct EwramData_EntityData *entity);
void ChaosSeedShot_Update(struct EwramData_EntityData *);
void ChaosSeedShot_OnHit(struct EwramData_EntityData *, struct EwramData_EntityData *, u16 *);
void ChaosSeedShot_DamagePlayerOnContact(struct EwramData_EntityData *);
void ChaosSeedShot_Update(struct EwramData_EntityData *entity);
void ChaosSeedShot_OnHit(struct EwramData_EntityData *entity, struct EwramData_EntityData *attacker, u16 *hit);
void ChaosSpark_Update(struct EwramData_EntityData *);
void ChaosSpark_Draw(struct EwramData_EntityData *);
void ChaosSpark_OnContact(struct EwramData_EntityData *);
void ChaosShellPiece_Update(struct EwramData_EntityData *entity);
void ChaosSeedShot_Update(struct EwramData_EntityData *entity);
void ChaosSeedShot_OnHit(struct EwramData_EntityData *entity, struct EwramData_EntityData *attacker, u16 *hit);
void ChaosSoulShot_DamagePlayerOnContact(struct EwramData_EntityData *);
void ChaosSoulShot_Update(struct EwramData_EntityData *);
void ChaosMark_Update(struct EwramData_EntityData *);
void ChaosHalo_Update(struct EwramData_EntityData *entity);
void ChaosAura_Update(struct EwramData_EntityData *);
void ChaosMark_Update(struct EwramData_EntityData *entity);
void ChaosHalo_Update(struct EwramData_EntityData *entity);
void ChaosAura_Update(struct EwramData_EntityData *entity);
void Chaos_UpdateIdle(struct EwramData_EntityData *);
u8 EnemyChaos2Create(struct EwramData_EntityData *);
void EnemyChaos2Update(struct EwramData_EntityData *);
void Chaos2_OnHit(struct EwramData_EntityData *entity, struct EwramData_EntityData *attacker, u16 *hit);
void Chaos2_CreateAffineEffect(struct EwramData_EntityData *);
void Chaos2_StepPaletteSequence(struct EwramData_EntityData *);
void Chaos2_SpawnShot(struct EwramData_EntityData *, s32, s32, s32);
void Chaos2_SummonPart(struct EwramData_EntityData *, s32, s32, s32, s32);
void Chaos2_SpawnEffectAbove(struct EwramData_EntityData *, s32);
void Chaos_StartPaletteSequence(struct EwramData_EntityData *entity, u8 *sequence);
void Chaos2_CreatePart(struct EwramData_EntityData *core, s32 x, s32 y, s32 mirror);
void Chaos2_CreateSnake(struct EwramData_EntityData *core, s32 x, s32 y, s32 unused);
void Chaos2_SpawnSpinningDebris(struct EwramData_EntityData *, s32, s32);
void Chaos2_SpawnShard(struct EwramData_EntityData *, s32, s32);
void Chaos2Part_Update(struct EwramData_EntityData *);
void Chaos2Part_OnHit(struct EwramData_EntityData *entity, struct EwramData_EntityData *attacker, u16 *hit);
void Chaos2Part_DamagePlayerOnContact(struct EwramData_EntityData *);
void Chaos2Shot_Update(struct EwramData_EntityData *);
void Chaos2Shot_DamagePlayerOnContact(struct EwramData_EntityData *);
void Chaos2SummonedPart_Update(struct EwramData_EntityData *);
void Chaos2SummonedPart_OnHit(struct EwramData_EntityData *entity, struct EwramData_EntityData *attacker, u16 *hit);
void Chaos2SummonedPart_OnContact(struct EwramData_EntityData *);
void Chaos2_SpawnSpark(struct EwramData_EntityData *);
void Chaos2Spark_Update(struct EwramData_EntityData *);
void Chaos2SnakeHead_Update(struct EwramData_EntityData *);
void Chaos2SnakeSegment_Update(struct EwramData_EntityData *);
void Chaos2SnakeSegment_EnableHitBoxes(struct EwramData_EntityData *);
void Chaos2SnakeHead_DamagePlayerOnContact(struct EwramData_EntityData *);
void Chaos2SnakeHead_FireShot(struct EwramData_EntityData *, s32);
void Chaos2SnakeSegment_DamagePlayerOnContact(struct EwramData_EntityData *entity);
void Chaos2SnakeShot_Update(struct EwramData_EntityData *);
void Chaos2SnakeShot_DamagePlayerOnContact(struct EwramData_EntityData *);
void Chaos2_SpawnEffect(struct EwramData_EntityData *, s32);
void Chaos2AffineEffect_Update(struct EwramData_EntityData *);
void Chaos2Effect_Update(struct EwramData_EntityData *entity);
void Chaos2SpinningDebris_Update(struct EwramData_EntityData *entity);
void Chaos2_UpdateIdle(struct EwramData_EntityData *entity);
void Chaos2Shard_Update(struct EwramData_EntityData *entity);

/* States of Chaos (entity->state), named after the update function the dispatcher calls. */
enum {
    CHAOS_STATE_INTRO = 0,
    CHAOS_STATE_FIGHT = 1,
    CHAOS_STATE_IDLE = 2,
    CHAOS_STATE_DEFEAT = 3,
    CHAOS_STATE_ANIM_ONLY = 4,
};

/* States of Chaos2 (entity->state), named after the update function the dispatcher calls. */
enum {
    CHAOS2_STATE_INTRO = 0,
    CHAOS2_STATE_ATTACK = 1,
    CHAOS2_STATE_IDLE = 2,
    CHAOS2_STATE_DEFEAT = 3,
};

/* entity->subState of Chaos_UpdateIntro */
enum {
    CHAOS_INTRO_START = 0,
    CHAOS_INTRO_FADE_IN = 1,
    CHAOS_INTRO_PUSH_PLAYER = 2,
};

/* States of ChaosOrb (entity->state). */
enum {
    CHAOS_ORB_STATE_INIT = 0,
    CHAOS_ORB_STATE_ACTIVE = 1,
    CHAOS_ORB_STATE_DESTROYED = 10,
};

/* entity->subState of ChaosOrb_Update */
enum {
    CHAOS_ORB_IDLE = 0,
    CHAOS_ORB_SEED_SHOTS = 10,
    CHAOS_ORB_SPARK = 20,
    CHAOS_ORB_SOUL_SHOT = 30,
    CHAOS_ORB_RECOVER = 40,
};

/* entity->subState of Chaos2_UpdateAttack */
enum {
    CHAOS2_ATTACK_WAIT = 0,
    CHAOS2_ATTACK_CHARGE_SHOTS = 1,
    CHAOS2_ATTACK_FIRE_SHOTS = 2,
    CHAOS2_ATTACK_CHARGE_SUMMON = 10,
    CHAOS2_ATTACK_SUMMON = 11,
};

/* entity->subState of Chaos2_UpdateIntro */
enum {
    CHAOS2_INTRO_START = 0,
    CHAOS2_INTRO_DARK = 1,
    CHAOS2_INTRO_PALETTE = 2,
    CHAOS2_INTRO_HOLD = 3,
    CHAOS2_INTRO_END = 4,
    CHAOS2_INTRO_SKIP = 10,
};

/* States of Chaos2Part (entity->state). */
enum {
    CHAOS2_PART_STATE_INIT = 0,
    CHAOS2_PART_STATE_CONTACT = 9,
    CHAOS2_PART_STATE_DESTROYED = 10,
};

/* States of Chaos2Snake (entity->state). */
enum {
    CHAOS2_SNAKE_STATE_ACTIVE = 0,
    CHAOS2_SNAKE_STATE_DESTROYED = 10,
};

/* entity->subState of Chaos2SnakeHead_Update */
enum {
    CHAOS2_SNAKE_HEAD_START = 0,
    CHAOS2_SNAKE_HEAD_NEXT_POINT = 1,
    CHAOS2_SNAKE_HEAD_MOVE = 2,
    CHAOS2_SNAKE_HEAD_FIRE = 3,
};

/* States of ChaosSeedShot (entity->state). */
enum {
    CHAOS_SEED_SHOT_STATE_INIT = 0,
    CHAOS_SEED_SHOT_STATE_ACTIVE = 1,
};

/* States of ChaosMark (entity->state). */
enum {
    CHAOS_MARK_STATE_APPEAR = 0,
    CHAOS_MARK_STATE_HOLD = 1,
    CHAOS_MARK_STATE_BLINK_OUT = 2,
};

/* States of Chaos2Shot (entity->state). */
enum {
    CHAOS2_SHOT_STATE_INIT = 0,
    CHAOS2_SHOT_STATE_ACTIVE = 1,
};

/* Create the Chaos core with its background, two rings and three orbs
 * (spawnParam1 set: the other form Chaos_StartSecondForm); after the fight
 * only the frozen CHAOS_STATE_ANIM_ONLY. */
void EnemyChaosCreate(struct EwramData_EntityData *core)
{
    struct ChaosData *data;

    if (core->spawnParam1 != 0)
    {
        if (Chaos_StartSecondForm(core) == 0)
            return;
        EntityDelete(core);
        return;
    }
    if (core->spawnParam0 != 0 && gEwramData->gameState.bossRushMode == 0
        && (gEwramData->gameState.bossEventFlags & BOSS_DEFEATED_CHAOS))
    {
        EntityDelete(core);
        return;
    }
    data = Heap_Alloc(10);
    core->ext.chaos.data.value = (s32)data;
    if (data == NULL)
    {
        EntityDelete(core);
        return;
    }
    if (!Chaos_LoadGraphics(core))
    {
        EntityDelete(core);
        return;
    }
    {
        if (gEwramData->gameState.bestiaryPreview)
        {
            core->state = CHAOS_STATE_ANIM_ONLY;
            return;
        }
        if (Chaos_CreateBackground(core) == NULL)
        {
            EntityDelete(core);
            return;
        }
        if (Chaos_CreateInnerRing(core, 0x4000, 0x8000, 2) == NULL)
        {
            EntityDelete(core);
            return;
        }
        if (Chaos_CreateOuterRing(core, 0, 0x4000, 3) == NULL)
        {
            EntityDelete(core);
            return;
        }
        if ((data->orbs[0] = Chaos_CreateOrb(core, 0x4000, 0, 0)) == NULL)
        {
            EntityDelete(core);
            return;
        }
        if ((data->orbs[1] = Chaos_CreateOrb(core, 0x8500, 0, 1)) == NULL)
        {
            EntityDelete(core);
            return;
        }
        if ((data->orbs[2] = Chaos_CreateOrb(core, 0xFB00, 0, 2)) == NULL)
        {
            EntityDelete(core);
            return;
        }
        Anim_StartIndexed(core, 0, 0, 1);
        Anim_Update(core);
        core->hidden = 1;
        Enemy_ResetFromTemplate(core);
        core->hit.flags |= HIT_NO_DAMAGE;
        core->hit.flags |= HIT_NO_ATTACK;
        core->state = CHAOS_STATE_INTRO;
        Player_SetSelectedTarget(core);
        gEwramData->gameState.stateFlags |= STATE_BOSS_FIGHT;
        gEwramData->gameState.stateFlags |= STATE_EVENT_RUNNING;
        gEwramData->gameState.stateFlags |= STATE_CHAOS_FIGHT;
        gEwramData->gameState.stateFlags |= STATE_ROOM_JUMP_NO_PAUSE;
        gEwramData->startPauseEnabled = 0;
        core->timer = 0;
        core->ext.chaos.unusedRandom = RandomNumberGenerator() % 64;
        core->ext.chaos.attackTimer0 = (RandomNumberGenerator() & 0x7F) + 60;
        core->ext.chaos.attackTimer1 = (RandomNumberGenerator() & 0x7F) + 120;
        core->ext.chaos.attackTimer2 = (RandomNumberGenerator() & 0x7F) + 60;
        Music_SetCurrent(MUS_BATTLE_AGAINST_CHAOS);
        data->bgScale = 0xC0;
        data->bgRadius = 0x40000;
    }
}

/* Fight: turn the background, let each living orb attack after a random
 * pause; when all three orbs are broken switch to CHAOS_STATE_DEFEAT. */
void Chaos_UpdateFight(struct EwramData_EntityData *core)
{
    struct ChaosData *data = (struct ChaosData *)core->ext.chaos.data.value;

    if (core->subState != 0)
        return;
    data->bgRotation += 0x80;
    data->bgAngle += 0x200;
    if (!(core->ext.chaos.brokenOrbs & 1) && !(core->ext.chaos.activeOrbs & 1))
    {
        if (core->ext.chaos.attackTimer0 != 0)
            core->ext.chaos.attackTimer0--;
        else
        {
            core->ext.chaos.attackTimer0 = RandomNumberGenerator() % 128 + 60;
            core->ext.chaos.activeOrbs |= 1;
            core->ext.chaos.busy = 0;
        }
    }
    if (!(core->ext.chaos.brokenOrbs & 2) && !(core->ext.chaos.activeOrbs & 2))
    {
        if (core->ext.chaos.attackTimer1 != 0)
            core->ext.chaos.attackTimer1--;
        else
        {
            core->ext.chaos.attackTimer1 = RandomNumberGenerator() % 128 + 120;
            core->ext.chaos.activeOrbs |= 2;
            core->ext.chaos.busy = 0;
        }
    }
    if (!(core->ext.chaos.brokenOrbs & 4) && !(core->ext.chaos.activeOrbs & 4))
    {
        if (core->ext.chaos.attackTimer2 != 0)
            core->ext.chaos.attackTimer2--;
        else
        {
            core->ext.chaos.attackTimer2 = RandomNumberGenerator() % 128 + 60;
            core->ext.chaos.activeOrbs |= 4;
            core->ext.chaos.busy = 0;
        }
    }
    if ((core->ext.chaos.brokenOrbs & 7) == 7)
    {
        core->state = CHAOS_STATE_DEFEAT;
        core->subState = 0;
        core->stage = 0;
    }
}

/* Intro: hold the player, fade from white, shake the screen, show the
 * marks and let the three orbs fire at the player, then start the fight. */
void Chaos_UpdateIntro(struct EwramData_EntityData *core)
{
    struct ChaosData *data = (struct ChaosData *)core->ext.chaos.data.value;

    SetPlayerInput(2, 0);
    switch (core->subState)
    {
    case CHAOS_INTRO_START:
        core->subState = CHAOS_INTRO_FADE_IN;
        BgPalette_StartColorFade(0x1F, 0x1F, 0x1F, 0, 0x10000, 0x78);
        ObjPalette_StartColorFade(0x1F, 0x1F, 0x1F, 0, 0x10000, 0x78);
        core->timer = 0x78;
        core->stage = 0;
        Player_StartScriptedAnimation(0x32, 1, 0, 0);
        gEwramData->startPauseEnabled = 0;
        break;
    case CHAOS_INTRO_FADE_IN:
        Player_StartScriptedAnimation(0x32, 1, 0, 0);
        if (--core->timer == 0)
        {
            ObjPalette_StopColorFade();
            BgPalette_StopColorFade();
            core->subState++;
            core->timer = 0;
        }
        break;
    case CHAOS_INTRO_PUSH_PLAYER:
        if (!(core->timer & 4))
            Player_StartScriptedAnimation(0x52, 0, 0, 0x8000);
        else
            Player_StartScriptedAnimation(0x52, 0, 0, -0x8000);
        if (core->timer == 0x51)
        {
            Chaos_CreateMark(core, 0);
            Chaos_CreateMark(core, 1);
            Chaos_CreateMark(core, 2);
        }
        if (core->timer >= 0x29 && core->timer <= 0x95 && (core->timer & 7) == 0)
        {
            s32 v = core->timer >> 3;
            s32 n = v % 3;

            switch (n)
            {
            case 0:
                Effect_CreateHomingOrb(data->orbs[0], (s16)gEwramData->playerState.player->posX.part16.integer,
                             (s16)gEwramData->playerState.player->posY.part16.integer - 0x10, 0, n);
                break;
            case 1:
                Effect_CreateHomingOrb(data->orbs[1], (s16)gEwramData->playerState.player->posX.part16.integer,
                             (s16)gEwramData->playerState.player->posY.part16.integer - 0x10, 0, n);
                break;
            case 2:
                Effect_CreateHomingOrb(data->orbs[2], (s16)gEwramData->playerState.player->posX.part16.integer,
                             (s16)gEwramData->playerState.player->posY.part16.integer - 0x10, 0, n);
                break;
            }
        }
        if (core->timer++ > 0xF9)
        {
            gEwramData->gameState.stateFlags &= ~STATE_EVENT_RUNNING;
            gEwramData->startPauseEnabled = 1;
            core->state = CHAOS_STATE_FIGHT;
            core->subState = 0;
            core->stage = 0;
            Player_LockAndCancelAllSouls();
        }
        break;
    }
}

/* Chaos core defeat (22A0). */

#define ROT_SPEED(e) ((e)->velX.whole)
#define ANGLE_SPEED(e) ((e)->velY.whole)
#define SCALE_SPEED(e) ((e)->accelX.whole)

/* Defeat: the background spins faster, closes in and grows, the screen
 * fades to black and the ending sequence sChaosDestinationRoom starts. */
void Chaos_UpdateDefeat(struct EwramData_EntityData *core)
{
    struct ChaosData *data = (struct ChaosData *)core->ext.chaos.data.value;

    SetPlayerInput(2, 0);
    switch (core->subState)
    {
    case 0:
        Chaos_SpawnDefeatEffect(core->posX.whole, core->posY.whole);
        core->subState++;
        core->timer = 120;
        ROT_SPEED(core) = 0x80;
        ANGLE_SPEED(core) = 0x200;
        SCALE_SPEED(core) = 0;
        gEwramData->gameState.stateFlags |= STATE_EVENT_RUNNING;
        gEwramData->startPauseEnabled = 0;
        break;
    case 1:
        if ((s8)--core->timer <= 0)
        {
            core->subState++;
            core->stage = 0;
            SCALE_SPEED(core) = 1;
            core->timer = 0;
            PlaySong(0x149);
        }
        break;
    case 2:
        if (ROT_SPEED(core) <= 0x7FF)
            ROT_SPEED(core) += 4;
        if (ANGLE_SPEED(core) <= 0x3FF)
            ANGLE_SPEED(core) = 0x100;
        ANGLE_SPEED(core) += 0x20;
        if (data->bgRadius > 0)
        {
            data->bgRadius -= 0x800;
            if (data->bgRadius < 0)
                data->bgRadius = 0;
        }
        if (core->timer <= 59)
            core->timer++;
        else if (core->timer <= 89)
        {
            core->timer++;
            SCALE_SPEED(core) = 2;
        }
        else if (core->timer <= 119)
        {
            core->timer++;
            SCALE_SPEED(core) = 3;
        }
        if (data->bgScale > 0x200 && core->stage == 0)
        {
            BgPalette_StartColorFade(0, 0, 0, 0x10000, 0, 0xC0);
            ObjPalette_StartColorFade(0, 0, 0, 0x10000, 0, 0xD0);
            PlaySong(SONG_MUTE);
            core->stage++;
        }
        if (core->stage == 1 && !ObjPalette_GetPendingFades())
        {
            BgPalette_StopColorFade();
            ObjPalette_StopColorFade();
            RoomJump_SetDestination(&sChaosDestinationRoom, 0, 0, 0x50, 0xA0);
            RoomJump_Begin(&gEwramData->gameState);
            gEwramData->gameState.stateFlags &= ~STATE_EVENT_RUNNING;
        }
        break;
    }
    data->bgRotation += ROT_SPEED(core);
    data->bgAngle += ANGLE_SPEED(core);
    data->bgScale += SCALE_SPEED(core);
}

/* Chaos core damage (2454) and its rotating background (24D4). */


/* Core hit: lose HP; at 0 start dying (state CHAOS_STATE_DEFEAT, BossDefeatEffect_Spawn at
 * the core). */
void Chaos_OnHit(struct EwramData_EntityData *entity, struct EwramData_EntityData *attacker, u16 *hit)
{
    s32 damage = Hit_ResolveDamage(entity, attacker, hit, Player_CalculateAttackPower(hit[2]));

    entity->hitFlashTimer = 8;
    {
        u16 hp = entity->hp;

        damage = (s16)damage;
        entity->hp = hp - damage;
    }
    Entity_ShowDamage(entity, damage, 0);
    if ((s16)entity->hp <= 0)
    {
        Enemy_DropRewards(entity);
        entity->palette = entity->basePalette;
        entity->timer = 60;
        entity->state = CHAOS_STATE_DEFEAT;
        entity->subState = 0;
        BossDefeatEffect_Spawn(entity->posX.whole, entity->posY.whole);
    }
}

/* Background entity of the core: set the BG2 affine transform (centre
 * (0x78, 0x50) moved on a circle, scale and rotation from ChaosData). */
void ChaosBackground_Update(struct EwramData_EntityData *entity)
{
    struct BgAffineSrcData src;
    struct EwramData_EntityData *core = entity->ext.chaosChild.link;
    struct ChaosData *data = (struct ChaosData *)core->ext.chaos.data.value;

    if (core == NULL || core->updateFunc == NULL
        || core->enemyId != entity->enemyId)
        return;
    src.texX = 0x8000;
    src.texY = 0x8000;
    src.scrX = Q16_TO_INT(FixedMultiply(Cos(data->bgAngle), data->bgRadius)) + 0x78;
    src.scrY = Q16_TO_INT(FixedMultiply(Sin(data->bgAngle), data->bgRadius)) + 0x50;
    src.sx = data->bgScale;
    src.sy = src.sx;
    src.alpha = data->bgRotation;
    BgAffineSet(&src, (struct BgAffineDstData *)&gDisplayRegisters.bg2PA, 1);
}

/* Create the outer ring (frame 0) around (0x78, 0x50). */
struct EwramData_EntityData *Chaos_CreateOuterRing(struct EwramData_EntityData *owner, u16 spin, u16 orbit, u16 radius)
{
    struct EwramData_EntityData *ring = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, ChaosOuterRing_Update);
    struct ChaosData *data = (struct ChaosData *)owner->ext.chaos.data.value;
    s32 graphics;
    u16 slot;

    if (ring == NULL)
        return NULL;
    ring->posX.part16.integer = 0xFF80;
    ring->posY.part16.integer = 0xFF80;
    ring->ext.chaosRing.centerX = 0x78;
    ring->ext.chaosRing.centerY = 0x50;
    ring->spriteLayer = 0x1A;
    graphics = data->graphics;
    ring->basePalette = data->palette;
    Sprite_Attach(ring, sChaosSpriteSheet, graphics, ring->basePalette);
    ring->animFrame = 0;
    slot = ObjAffine_Alloc(1);
    if ((s16)slot < 0)
    {
        EntityDelete(ring);
        return NULL;
    }
    ring->affineIndex = slot;
    ring->affine = 1;
    ObjAffine_Set(0, 0x10000, 0x10000, ring->flipX, ring->flipY, ring->affineIndex);
    ring->ext.chaosRing.radius = radius;
    ring->ext.chaosRing.spinOffset = spin;
    ring->ext.chaosRing.orbitOffset = orbit;
    ring->enemyId = owner->enemyId;
    ring->ext.chaosChild.link = owner;
    ring->scrollWithBg = 0;
    ring->hit.flags |= HIT_NO_DAMAGE;
    ring->hit.flags |= HIT_NO_ATTACK;
    ring->drawFunc = Sprite_DrawEntity;
    return ring;
}

/* Outer ring: spin and orbit (unless the game is paused by STATE_EVENT_RUNNING),
 * blink out for 60 frames once the owner enters CHAOS_STATE_DEFEAT. */
void ChaosOuterRing_Update(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *owner = entity->ext.chaosChild.link;
    struct EwramData *ewram = gEwramData;
    s32 x, y;

    if (owner != NULL && owner->updateFunc != NULL && owner->enemyId == entity->enemyId)
    {
        if (entity->state == OBJ_STATE_INIT)
        {
            if (!(ewram->gameState.stateFlags & STATE_EVENT_RUNNING))
            {
                entity->ext.chaosRing.spin += 0x70;
                entity->ext.chaosRing.orbit += 0x1E0;
            }
            if (owner->state == CHAOS_STATE_DEFEAT)
            {
                entity->state++;
                entity->timer = 60;
            }
        }
        else if (entity->state == OBJ_STATE_ACTIVE)
        {
            entity->ext.chaosRing.spin += 0x70;
            entity->ext.chaosRing.orbit += 0x1E0;
            entity->hidden = Entity_GetVisibilityPattern(entity->timer);
            if ((s8)--entity->timer <= 0)
            {
                ObjAffine_Free(entity->affineIndex);
                EntityDelete(entity);
                return;
            }
        }
        x = Cos(entity->ext.chaosRing.orbit + entity->ext.chaosRing.orbitOffset) * entity->ext.chaosRing.radius;
        y = Sin(entity->ext.chaosRing.orbit + entity->ext.chaosRing.orbitOffset) * entity->ext.chaosRing.radius;
        entity->posX.whole = (entity->ext.chaosRing.centerX << 16) + x;
        entity->posY.whole = (entity->ext.chaosRing.centerY << 16) + y;
        ObjAffine_Set(entity->ext.chaosRing.spin + entity->ext.chaosRing.spinOffset, 0x10000, 0x10000, entity->flipX, entity->flipY, entity->affineIndex);
        return;
    }
    ObjAffine_Free(entity->affineIndex);
    EntityDelete(entity);
}

/* Create the inner ring (frame 1). */
struct EwramData_EntityData *Chaos_CreateInnerRing(struct EwramData_EntityData *owner, u16 spin, u16 orbit, u16 radius)
{
    struct EwramData_EntityData *ring = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, ChaosInnerRing_Update);
    struct ChaosData *data = (struct ChaosData *)owner->ext.chaos.data.value;
    s32 graphics;
    u16 slot;

    if (ring == NULL)
        return NULL;
    ring->posX.part16.integer = 0xFF80;
    ring->posY.part16.integer = 0xFF80;
    ring->ext.chaosRing.centerX = 0x78;
    ring->ext.chaosRing.centerY = 0x50;
    ring->spriteLayer = 0x1A;
    graphics = data->graphics;
    ring->basePalette = data->palette;
    Sprite_Attach(ring, sChaosSpriteSheet, graphics, ring->basePalette);
    ring->animFrame = 1;
    slot = ObjAffine_Alloc(1);
    if ((s16)slot < 0)
    {
        EntityDelete(ring);
        return NULL;
    }
    ring->affineIndex = slot;
    ring->affine = 1;
    ObjAffine_Set(0, 0x10000, 0x10000, ring->flipX, ring->flipY, ring->affineIndex);
    ring->ext.chaosRing.radius = radius;
    ring->ext.chaosRing.spinOffset = spin;
    ring->ext.chaosRing.orbitOffset = orbit;
    ring->enemyId = owner->enemyId;
    ring->ext.chaosChild.link = owner;
    ring->scrollWithBg = 0;
    ring->hit.flags |= HIT_NO_DAMAGE;
    ring->hit.flags |= HIT_NO_ATTACK;
    ring->drawFunc = Sprite_DrawEntity;
    return ring;
}

/* Inner ring: like ChaosOuterRing_Update, slower and spinning the other way. */
void ChaosInnerRing_Update(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *owner = entity->ext.chaosChild.link;
    struct EwramData *ewram = gEwramData;
    s32 x, y;

    if (owner != NULL && owner->updateFunc != NULL && owner->enemyId == entity->enemyId)
    {
        if (entity->state == OBJ_STATE_INIT)
        {
            if (!(ewram->gameState.stateFlags & STATE_EVENT_RUNNING))
            {
                entity->ext.chaosRing.spin += 0x60;
                entity->ext.chaosRing.orbit += 0x1C0;
            }
            if (owner->state == CHAOS_STATE_DEFEAT)
            {
                entity->state++;
                entity->timer = 60;
            }
        }
        else if (entity->state == OBJ_STATE_ACTIVE)
        {
            entity->ext.chaosRing.spin += 0x60;
            entity->ext.chaosRing.orbit += 0x1C0;
            entity->hidden = Entity_GetVisibilityPattern(entity->timer);
            if ((s8)--entity->timer <= 0)
            {
                ObjAffine_Free(entity->affineIndex);
                EntityDelete(entity);
                return;
            }
        }
        x = Cos(entity->ext.chaosRing.orbit + entity->ext.chaosRing.orbitOffset) * entity->ext.chaosRing.radius;
        y = Sin(entity->ext.chaosRing.orbit + entity->ext.chaosRing.orbitOffset) * entity->ext.chaosRing.radius;
        entity->posX.whole = (entity->ext.chaosRing.centerX << 16) + x;
        entity->posY.whole = (entity->ext.chaosRing.centerY << 16) + y;
        ObjAffine_Set(-(entity->ext.chaosRing.spin + entity->ext.chaosRing.spinOffset), 0x10000, 0x10000, entity->flipX, entity->flipY, entity->affineIndex);
        return;
    }
    ObjAffine_Free(entity->affineIndex);
    EntityDelete(entity);
}

/* Create one of the three orbs (kind 0-2, 3000 HP, hit by ChaosOrb_OnHit,
 * box 0x350ADFFB = x -5, y -33, w 10, h 53) on the core's circle. */
struct EwramData_EntityData *Chaos_CreateOrb(struct EwramData_EntityData *owner, u16 spin, s32 anim, s32 kind)
{
    u32 box;
    struct EwramData_EntityData *orb = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, ChaosOrb_Update);
    struct ChaosData *data;
    s32 graphics;

    box = 0x350ADFFB;
    data = (struct ChaosData *)owner->ext.chaos.data.value;
    if (orb != NULL)
    {
        orb->posX.part16.integer = 0xFF80;
        orb->posY.part16.integer = 0xFF80;
        orb->ext.chaosRing.centerX = 0x78;
        orb->ext.chaosRing.centerY = 0x50;
        orb->spriteLayer = 0x12;
        graphics = data->graphics;
        orb->basePalette = data->palette;
        Sprite_Attach(orb, sChaosSpriteSheet, graphics, orb->basePalette);
        Anim_StartIndexed(orb, anim, 2, 0);
        Anim_Update(orb);
        orb->ext.chaosRing.spinOffset = spin;
        orb->enemyId = owner->enemyId;
        orb->ext.chaosChild.link = owner;
        orb->scrollWithBg = 0;
        orb->ext.chaosOrb.kind = kind;
        orb->attack = 0x50;
        orb->hp = 3000;
        Hit_Enable(orb, 8, NULL, ChaosOrb_OnHit);
        HitBox_SetBody(orb, &box);
        HitBox_SetAttack(orb, &box);
        orb->hit.flags &= ~HIT_NO_DAMAGE;
        orb->hit.flags |= HIT_NO_ATTACK;
        orb->drawFunc = Sprite_DrawEntity;
        switch (kind)
        {
        case 0:
            ChaosOrb_CreateAura(orb, 1, 0, 0xDC);
            break;
        case 1:
            ChaosOrb_CreateAura(orb, 0, 1, 0xDC);
            break;
        case 2:
            ChaosOrb_CreateAura(orb, 2, 2, 0xDC);
            break;
        }
        ChaosOrb_CreateHalo(orb, 0xDC);
        return orb;
    }
    return NULL;
}

/**
 * @brief Orb update: ride on the core's circle with its halo and aura, attack
 * when the core allows it (seed shots, sparks or soul shots by kind) and
 * break apart when its HP is gone (CHAOS_ORB_STATE_DESTROYED, shell pieces); delete with
 * the core.
 */
void ChaosOrb_Update(struct EwramData_EntityData *entity)
{
    struct HitResult result;
    struct EwramData_EntityData *core = entity->ext.chaosChild.link;
    struct BgLayerState *bg = &gEwramData->bgInfo[1];
    struct ChaosData *data = (struct ChaosData *)core->ext.chaos.data.value;
    s32 x, y, limit;

    if (core != NULL && core->updateFunc != NULL && core->enemyId == entity->enemyId)
    {
        if (entity->state == CHAOS_ORB_STATE_INIT)
        {
            x = (Cos(data->bgAngle) >> 14) + entity->ext.chaosOrb.offsetX + 2;
            y = (Sin(data->bgAngle) >> 14) + entity->ext.chaosOrb.offsetY - 12;
            entity->posX.whole = Cos(-(data->bgRotation + (u16)entity->ext.chaosOrb.angle)) * 60;
            entity->posY.whole = Sin(-(data->bgRotation + (u16)entity->ext.chaosOrb.angle)) * 60;
            entity->posX.part16.integer += x;
            entity->posY.part16.integer += y;
            x = entity->posX.whole + bg->xPos.whole;
            y = entity->posY.whole + bg->yPos.whole;
            switch (entity->subState)
            {
            case CHAOS_ORB_IDLE:
                if (entity->ext.chaosOrb.kind == 0)
                {
                    if (!(core->ext.chaos.activeOrbs & 1))
                        break;
                    if (x > 0x7FFFFF ? y <= 0xA00000 : y <= 0x700000)
                    {
                        core->ext.chaos.busy = 1;
                        break;
                    }
                    entity->subState = CHAOS_ORB_SEED_SHOTS;
                    entity->stage = 0;
                }
                else if (entity->ext.chaosOrb.kind == 1)
                {
                    if (!(core->ext.chaos.activeOrbs & 2))
                        break;
                    if (x > 0x7FFFFF ? (y < 0x800001 || y > 0x8FFFFF) : y > 0x8FFFFF)
                    {
                        core->ext.chaos.busy = 1;
                        break;
                    }
                    entity->subState = CHAOS_ORB_SOUL_SHOT;
                    entity->stage = 0;
                }
                else if (entity->ext.chaosOrb.kind == 2)
                {
                    if (!(core->ext.chaos.activeOrbs & 4))
                        break;
                    entity->subState = CHAOS_ORB_SPARK;
                    entity->stage = 0;
                }
                break;
            case CHAOS_ORB_SEED_SHOTS:
                switch (entity->stage)
                {
                case 0:
                    entity->stage = 1;
                    ChaosOrb_SpawnSeedShot(entity, 0, -0x300000, 20);
                    ChaosOrb_SpawnSeedShot(entity, -0x200000, -0x140000, 50);
                    ChaosOrb_SpawnSeedShot(entity, 0x200000, -0x140000, 80);
                    entity->timer = 100;
                    break;
                case 1:
                    if ((s8)--entity->timer <= 0)
                    {
                        entity->subState = CHAOS_ORB_IDLE;
                        core->ext.chaos.busy = 1;
                        core->ext.chaos.activeOrbs &= ~1;
                    }
                    break;
                }
                break;
            case CHAOS_ORB_SPARK:
                switch (entity->stage)
                {
                case 0:
                    entity->stage = 1;
                    ChaosOrb_SpawnSpark(entity, 0, 0);
                    entity->timer = 250;
                    break;
                case 1:
                    if (--entity->timer <= 1)
                    {
                        entity->subState = CHAOS_ORB_IDLE;
                        core->ext.chaos.busy = 1;
                        core->ext.chaos.activeOrbs &= ~4;
                    }
                    break;
                }
                break;
            case CHAOS_ORB_SOUL_SHOT:
                switch (entity->stage)
                {
                case 0:
                    entity->stage = 1;
                    ChaosOrb_SpawnSoulShot(entity, 0, 0);
                    entity->timer = 250;
                    entity->hidden = 1;
                    entity->hit.flags |= HIT_NO_DAMAGE;
                    entity->ext.chaosOrb.shotDone = 0;
                    break;
                case 1:
                    if (entity->ext.chaosOrb.shotDone)
                    {
                        entity->subState = CHAOS_ORB_IDLE;
                        core->ext.chaos.busy = 1;
                        entity->hidden = 0;
                        entity->hit.flags &= ~HIT_NO_DAMAGE;
                        core->ext.chaos.activeOrbs &= ~2;
                    }
                    break;
                }
                break;
            case CHAOS_ORB_RECOVER:
                if (Entity_GetVisibilityPattern(entity->timer--) == 1)
                    entity->palette = 4;
                else
                    entity->palette = entity->basePalette;
                if (entity->timer == 0)
                {
                    entity->subState = CHAOS_ORB_IDLE;
                    entity->palette = entity->basePalette;
                    core->ext.chaos.busy = 1;
                }
                break;
            }
            Anim_Update(entity);
            Hit_CheckWithPlayer(&result, entity);
            Enemy_UpdateHitFlash(entity);
        }
        else if (entity->state == CHAOS_ORB_STATE_DESTROYED)
        {
            x = (Cos(data->bgAngle) >> 14) + entity->ext.chaosOrb.offsetX + 2;
            y = (Sin(data->bgAngle) >> 14) + entity->ext.chaosOrb.offsetY - 12;
            entity->posX.whole = Cos(-(data->bgRotation + (u16)entity->ext.chaosOrb.angle)) * 60;
            entity->posY.whole = Sin(-(data->bgRotation + (u16)entity->ext.chaosOrb.angle)) * 60;
            entity->posX.part16.integer += x;
            entity->posY.part16.integer += y;
            if (entity->subState == 0)
            {
                entity->subState++;
                entity->hidden = 1;
                entity->timer = 120;
                ChaosOrb_CreateShellPiece(entity, 0, 20);
                ChaosOrb_CreateShellPiece(entity, 1, 32);
                ChaosOrb_CreateShellPiece(entity, 2, 44);
                PlaySong(0x71);
                switch (entity->ext.chaosOrb.kind)
                {
                case 0:
                    core->ext.chaos.brokenOrbs |= 1;
                    break;
                case 1:
                    core->ext.chaos.brokenOrbs |= 2;
                    break;
                case 2:
                    core->ext.chaos.brokenOrbs |= 4;
                    break;
                }
            }
            else if (entity->subState == 1)
            {
                if (entity->timer > 0x50 && !(entity->timer & 7))
                    Effect_CreateHomingOrb(gEwramData->playerState.player, (s16)entity->posX.part16.integer,
                                 (s16)entity->posY.part16.integer, -0x100000, entity->ext.chaosOrb.kind);
                if ((s8)--entity->timer <= 0)
                    entity->subState++;
            }
            else if (entity->subState == 2)
            {
                switch (entity->ext.chaosOrb.kind)
                {
                case 0:
                    entity->deleteRequested = 1;
                    gEwramData->playerState.actionLockFlags &= ~ACTION_LOCK_RED_SOUL;
                    break;
                case 1:
                    entity->deleteRequested = 1;
                    gEwramData->playerState.actionLockFlags &= ~ACTION_LOCK_BLUE_SOUL;
                    break;
                case 2:
                    entity->deleteRequested = 1;
                    gEwramData->playerState.actionLockFlags &= ~ACTION_LOCK_YELLOW_SOUL;
                    break;
                }
            }
        }
        return;
    }
    entity->state = CHAOS_ORB_STATE_DESTROYED;
    entity->subState = 2;
}

/* Chaos orb damage (3104) and the shell pieces (3178/3210). */

struct HitBox {
    s8 x;
    s8 y;
    u8 w;
    u8 h;
};

/* Orb hit: lose HP; at 0 switch to the breaking CHAOS_ORB_STATE_DESTROYED. */
void ChaosOrb_OnHit(struct EwramData_EntityData *entity, struct EwramData_EntityData *attacker, u16 *hit)
{
    s32 damage = Hit_ResolveDamage(entity, attacker, hit, Player_CalculateAttackPower(hit[2]));

    entity->hitFlashTimer = 8;
    damage = (s16)damage;
    Entity_ShowDamage(entity, damage, 0);
    if ((s16)(entity->hp -= damage) <= 0)
    {
        entity->palette = entity->basePalette;
        entity->timer = 40;
        entity->hitFlashTimer = 0;
        entity->state = CHAOS_ORB_STATE_DESTROYED;
        entity->subState = 0;
        entity->stage = 0;
    }
}

/* Create a shell piece (frame 3 + frame) over the orb for `timer` frames. */
void ChaosOrb_CreateShellPiece(struct EwramData_EntityData *orb, s32 frame, s32 timer)
{
    struct EwramData_EntityData *owner = orb->ext.chaosChild.link;
    struct EwramData_EntityData *piece = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, ChaosShellPiece_Update);
    struct ChaosData *data = (struct ChaosData *)owner->ext.chaos.data.value;

    if (piece != NULL)
    {
        s32 graphics;

        piece->posX.part16.integer = 0xFF80;
        piece->posY.part16.integer = 0xFF80;
        piece->spriteLayer = orb->spriteLayer;
        graphics = data->graphics;
        piece->basePalette = data->palette;
        Sprite_Attach(piece, sChaosSpriteSheet, graphics, piece->basePalette);
        piece->animMode = 2;
        piece->animFrame = frame + 3;
        piece->enemyId = orb->enemyId;
        piece->ext.chaosChild.link = orb;
        piece->scrollWithBg = 0;
        piece->timer = timer;
        piece->drawFunc = Sprite_DrawEntity;
    }
}

/* Shell piece: stick to the orb, then fall blinking for 60 frames. */
void ChaosShellPiece_Update(struct EwramData_EntityData *entity)
{
    struct HitResult result;
    struct EwramData_EntityData *orb = entity->ext.chaosChild.link;

    if (entity->state == OBJ_STATE_INIT)
    {
        if (orb == NULL || orb->updateFunc == NULL
            || orb->enemyId != entity->enemyId)
            return;
        entity->posX.whole = orb->posX.whole;
        entity->posY.whole = orb->posY.whole;
        if ((s8)--entity->timer <= 0)
        {
            entity->state++;
            entity->accelY.whole = Q16(0.125);
            entity->timer = 60;
        }
    }
    else if (entity->state == OBJ_STATE_ACTIVE)
    {
        entity->scrollWithBg = 1;
        EntityAccelerateAndMove(entity, 0x40000);
        entity->hidden = Entity_GetVisibilityPattern(entity->timer);
        if ((s8)--entity->timer <= 0)
            EntityDelete(entity);
    }
}

/* Create a seed shot at the orb + (x, y) that waits `delay` frames (box
 * 0x0A06FDFD = x -3, y -3, w 6, h 10, harmed by
 * ChaosSeedShot_DamagePlayerOnContact, bounced by ChaosSeedShot_OnHit). */
void ChaosOrb_SpawnSeedShot(struct EwramData_EntityData *orb, s32 x, s32 y, s32 delay)
{
    struct EwramData_EntityData *owner = orb->ext.chaosChild.link;
    struct EwramData_EntityData *shot = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, ChaosSeedShot_Update);
    struct HitBox box = { -3, -3, 6, 10 };
    struct ChaosData *data = (struct ChaosData *)owner->ext.chaos.data.value;
    if (shot != NULL)
    {
        s32 graphics;

        shot->posX.part16.integer = 0xFF80;
        shot->posY.part16.integer = 0xFF80;
        shot->ext.chaosShot.offsetX = x;
        shot->ext.chaosShot.offsetY = y;
        shot->spriteLayer = orb->spriteLayer - 1;
        graphics = data->graphics;
        shot->basePalette = data->palette2;
        Sprite_Attach(shot, sChaosSpriteSheet, graphics, shot->basePalette);
        Anim_StartIndexed(shot, 4, 2, 0);
        Anim_Update(shot);
        Hit_Enable(shot, 8, ChaosSeedShot_DamagePlayerOnContact, ChaosSeedShot_OnHit);
        HitBox_SetBody(shot, &box);
        HitBox_SetAttack(shot, &box);
        shot->hit.flags &= ~HIT_NO_DAMAGE;
        shot->hit.flags &= ~HIT_NO_ATTACK;
        shot->enemyId = orb->enemyId;
        shot->ext.chaosChild.link = orb;
        shot->scrollWithBg = 0;
        shot->timer = delay;
        shot->hidden = 1;
        shot->attack = 100;
        shot->enemyFlags |= ENEMY_FLAG_NAME_SHOWN;
        shot->drawFunc = Sprite_DrawEntity;
    }
}

/* Seed shot: follow the orb, appear after the delay, then fly at the
 * target (enemyTarget) when its animation ends; it dies with the orb. */
void ChaosSeedShot_Update(struct EwramData_EntityData *entity)
{
    struct HitResult result;
    struct EwramData_EntityData *orb = entity->ext.chaosChild.link;
    struct EwramData *ewram = gEwramData;
    struct BgLayerState *camera = &ewram->bgInfo[1];

    if (entity->state == CHAOS_SEED_SHOT_STATE_INIT)
    {
        if (orb != NULL && orb->updateFunc != NULL && orb->enemyId == entity->enemyId)
        {
            if (entity->stage == 0)
            {
                if ((s8)--entity->timer <= 0)
                {
                    entity->hidden = 0;
                    entity->stage++;
                    Anim_StartIndexed(entity, 4, 2, 0);
                    PlaySong(0x144);
                }
            }
            else if (entity->stage == 1 && entity->animDone)
            {
                struct EwramData_EntityData *target;
                entity->state++;
                target = ewram->playerState.enemyTarget;
                Entity_AimVelocityAtPoint(entity, target->posX.whole + camera->xPos.whole,
                             target->posY.whole + camera->yPos.whole - 0x100000, 0x20000);
                Anim_StartIndexed(entity, 5, 2, 1);
                entity->ext.chaosShot.reflected = 0;
                PlaySong(0x143);
            }
            entity->posX.whole = orb->posX.whole + entity->ext.chaosShot.offsetX;
            entity->posY.whole = orb->posY.whole + entity->ext.chaosShot.offsetY;
            Anim_Update(entity);
        }
    }
    else if (entity->state == CHAOS_SEED_SHOT_STATE_ACTIVE)
    {
        entity->scrollWithBg = 1;
        EntityAccelerateAndMove(entity, 0x40000);
        Anim_Update(entity);
        if (EntityIsOutsideScreen(entity, 4))
        {
            EntityDelete(entity);
            return;
        }
        if (entity->ext.chaosShot.reflected == 0)
            Hit_CheckWithPlayer(&result, entity);
        Enemy_UpdateHitFlash(entity);
    }
    if (orb->state == CHAOS_ORB_STATE_DESTROYED)
        EntityDelete(entity);
}

/* Seed shot hit by the player: bounce away from the attacker. */
void ChaosSeedShot_OnHit(struct EwramData_EntityData *entity, struct EwramData_EntityData *attacker, u16 *hit)
{
    s32 dx, dy;
    u16 angle;

    Hit_ResolveDamage(entity, attacker, hit, Player_CalculateAttackPower(hit[2]));
    entity->hitFlashTimer = 8;
    entity->ext.chaosShot.reflected = 1;
    dx = entity->posX.whole - attacker->posX.whole;
    dy = entity->posY.whole - attacker->posY.whole;
    angle = ArcTan2(Q16_TO_INT(dx), Q16_TO_INT(dy));
    dx = Cos(angle);
    dy = Sin(angle);
    entity->velX.whole = FixedMultiply(dx, 0x30000);
    entity->velY.whole = FixedMultiply(dy, 0x30000);
}

/* Create a spark at the orb + (x, y) (box 0x0404FEFE = x -2, y -2, w 4,
 * h 4, harmless to the player, drawn by ChaosSpark_Draw). */
void ChaosOrb_SpawnSpark(struct EwramData_EntityData *orb, s32 x, s32 y)
{
    u32 box;
    struct EwramData_EntityData *owner = orb->ext.chaosChild.link;
    struct EwramData_EntityData *spark = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, ChaosSpark_Update);
    struct ChaosData *data;

    box = 0x0404FEFE;
    data = (struct ChaosData *)owner->ext.chaos.data.value;
    if (spark != NULL)
    {
        s32 graphics;

        spark->posX.part16.integer = 0xFF80;
        spark->posY.part16.integer = 0xFF80;
        spark->ext.chaosShot.offsetX = x;
        spark->ext.chaosShot.offsetY = y;
        spark->spriteLayer = orb->spriteLayer - 1;
        graphics = data->graphics;
        spark->basePalette = data->palette2;
        Sprite_Attach(spark, sChaosSpriteSheet, graphics, spark->basePalette);
        Anim_StartIndexed(spark, 6, 2, 0);
        Anim_Update(spark);
        Hit_Enable(spark, 8, ChaosSpark_OnContact, 0);
        HitBox_SetAttack(spark, &box);
        spark->hit.flags |= HIT_NO_DAMAGE;
        spark->hit.flags &= ~HIT_NO_ATTACK;
        spark->enemyId = orb->enemyId;
        spark->ext.chaosChild.link = orb;
        spark->scrollWithBg = 0;
        spark->ext.chaosSoulShot.spread = 0x1000000;
        spark->drawFunc = ChaosSpark_Draw;
    }
}

/* Chaos soul grab: holds the player, who can mash buttons to break free. */
void ChaosSpark_Update(struct EwramData_EntityData *entity)
{
    struct HitResult result;
    struct EwramData_EntityData *orb = entity->ext.chaosChild.link;
    struct EwramData *ewram = gEwramData;
    struct BgLayerState *camera = &ewram->bgInfo[1];
    struct EwramData_EntityData *target;
    s32 x, y;
    s32 state = entity->state;

    if (state == 0)
    {
        if (orb != NULL && orb->updateFunc != NULL && orb->enemyId == entity->enemyId)
        {
            if (entity->stage == 0)
            {
                if (entity->ext.chaosSoulShot.spread != 0)
                {
                    entity->ext.chaosSoulShot.spread -= 0x40000;
                    if (entity->ext.chaosSoulShot.spread <= 0)
                    {
                        entity->ext.chaosSoulShot.spread = state;
                        entity->stage++;
                        entity->timer = 30;
                        PlaySong(0x141);
                    }
                }
            }
            else if (entity->stage == 1)
            {
                if ((s8)entity->timer-- <= 0)
                {
                    entity->stage = state;
                    entity->state = 1;
                    entity->timer = 0x78;
                    target = ewram->playerState.enemyTarget;
                    x = target->posX.whole + camera->xPos.whole;
                    y = target->posY.whole + camera->yPos.whole - 0x100000;
                    Entity_AimVelocityAtPoint(entity, x, y, 0x4000);
                    entity->ext.chaosShot.grabbed = state;
                    return;
                }
            }
            entity->posX.whole = orb->posX.whole + entity->ext.chaosShot.offsetX;
            entity->posY.whole = orb->posY.whole + entity->ext.chaosShot.offsetY;
            Anim_Update(entity);
        }
    }
    else if (state == 1)
    {
        entity->scrollWithBg = 1;
        if (entity->timer != 0)
        {
            entity->timer--;
            target = ewram->playerState.enemyTarget;
            x = target->posX.whole + camera->xPos.whole;
            y = target->posY.whole + camera->yPos.whole - 0x100000;
            Entity_AimAccelerationAtPoint(entity, x, y, 0x2000);
        }
        EntityAccelerateAndMove(entity, 0x30000);
        Anim_Update(entity);
        if (EntityIsOutsideScreen(entity, 4))
        {
            EntityDelete(entity);
            return;
        }
        if (entity->ext.chaosShot.grabbed == 1)
        {
            entity->state = 2;
            entity->subState = 0;
            entity->timer = 0x90;
            entity->ext.chaosSoulShot.mash = 0;
            entity->ext.chaosShot.offsetX = gEwramData->playerState.enemyTarget->posX.whole - entity->posX.whole;
            entity->ext.chaosShot.offsetY = gEwramData->playerState.enemyTarget->posY.whole - entity->posY.whole;
            entity->spriteLayer = 9;
        }
        Hit_CheckWithPlayer(&result, entity);
    }
    else if (state == 2)
    {
        if ((entity->timer & 7) == 0)
        {
            struct EwramData_EntityData *child;
            s32 x2 = entity->posX.whole + RandomNumberGenerator() % 0x60000 - 0x30000;
            child = Effect_CreateFromTable(x2, entity->posY.whole + RandomNumberGenerator() % 0x60000 - 0x30000,
                                 0, -0x2000, 7, 6);
            if (child != NULL)
            {
                x = orb->posX.whole + camera->xPos.whole;
                y = orb->posY.whole + camera->yPos.whole;
                Entity_AimAccelerationAtPoint(child, x, y, 0x1000);
            }
        }
        Player_ConsumeMP(1);
        if ((u8)(entity->timer % 0x24) == 0)
            PlaySong(0x142);
        ewram = gEwramData;
        entity->posX.whole = ewram->playerState.enemyTarget->posX.whole - entity->ext.chaosShot.offsetX;
        entity->posY.whole = ewram->playerState.enemyTarget->posY.whole - entity->ext.chaosShot.offsetY;
        if ((ewram->inputData.playerNewInput & KEY_MASK) && entity->ext.chaosSoulShot.mash <= 99)
            entity->ext.chaosSoulShot.mash++;
        if (entity->ext.chaosSoulShot.spread <= 0x40000)
            entity->ext.chaosSoulShot.spread += 0x10000;
        /* Released when time runs out or after 20 mashed inputs. */
        if ((u8)--entity->timer <= 1 || entity->ext.chaosSoulShot.mash > 19)
        {
            entity->state = 3;
            return;
        }
    }
    else if (state == 3)
    {
        if (entity->ext.chaosSoulShot.spread > 0x1000000)
        {
            EntityDelete(entity);
            return;
        }
        entity->ext.chaosSoulShot.spread += 0x60000;
    }
    if (orb->state == CHAOS_ORB_STATE_DESTROYED)
        entity->state = 3;
}

/* Draw the spark four times, mirrored around its position by
 * ext.chaosSoulShot.spread. */
void ChaosSpark_Draw(struct EwramData_EntityData *entity)
{
    s32 x = entity->posX.whole;
    s32 y = entity->posY.whole;

    entity->posX.whole = x - entity->ext.chaosSoulShot.spread;
    entity->posY.whole = y - entity->ext.chaosSoulShot.spread;
    entity->flipX = 0;
    entity->flipY = 0;
    Sprite_DrawEntity(entity);
    entity->posX.whole = x + entity->ext.chaosSoulShot.spread;
    entity->posY.whole = y - entity->ext.chaosSoulShot.spread;
    entity->flipX = 1;
    entity->flipY = 0;
    Sprite_DrawEntity(entity);
    entity->posX.whole = x - entity->ext.chaosSoulShot.spread;
    entity->posY.whole = y + entity->ext.chaosSoulShot.spread;
    entity->flipX = 0;
    entity->flipY = 1;
    Sprite_DrawEntity(entity);
    entity->posX.whole = x + entity->ext.chaosSoulShot.spread;
    entity->posY.whole = y + entity->ext.chaosSoulShot.spread;
    entity->flipX = 1;
    entity->flipY = 1;
    Sprite_DrawEntity(entity);
    entity->posX.whole = x;
    entity->posY.whole = y;
}

/* Create a soul shot at the orb + (x, y) facing the target (10 HP, box
 * 0x1A30F0E8 = x -24, y -16, w 48, h 26, harmed by
 * ChaosSoulShot_DamagePlayerOnContact). */
void ChaosOrb_SpawnSoulShot(struct EwramData_EntityData *orb, s32 x, s32 y)
{
    u32 box;
    struct EwramData_EntityData *owner = orb->ext.chaosChild.link;
    struct EwramData *ew = gEwramData;
    struct EwramData_EntityData *shot = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, ChaosSoulShot_Update);
    struct ChaosData *data;

    box = 0x1A30F0E8;
    data = (struct ChaosData *)owner->ext.chaos.data.value;
    if (shot != NULL)
    {
        s32 graphics;

        shot->posX.part16.integer = 0xFF80;
        shot->posY.part16.integer = 0xFF80;
        shot->ext.chaosShot.offsetX = x;
        shot->ext.chaosShot.offsetY = y;
        shot->spriteLayer = orb->spriteLayer - 1;
        graphics = data->graphics;
        shot->basePalette = data->palette;
        Sprite_Attach(shot, sChaosSpriteSheet, graphics, shot->basePalette);
        shot->animMode = 2;
        Anim_StartIndexed(shot, 1, 2, 0);
        Anim_Update(shot);
        Hit_Enable(shot, 8, ChaosSoulShot_DamagePlayerOnContact, 0);
        HitBox_SetAttack(shot, &box);
        shot->hit.flags |= HIT_NO_DAMAGE;
        shot->hit.flags &= ~HIT_NO_ATTACK;
        shot->enemyId = orb->enemyId;
        shot->ext.chaosChild.link = orb;
        shot->scrollWithBg = 0;
        shot->attack = 0x78;
        shot->hp = 10;
        {
            s32 targetX = gEwramData->playerState.enemyTarget->posX.whole;
            if (orb->posX.whole >= targetX)
                shot->flipX = 0;
            else
                shot->flipX = 1;
        }
        shot->drawFunc = Sprite_DrawEntity;
        PlaySong(0x78);
    }
}

/**
 * @brief Soul shot update: fly toward the target (sounds 0x148 / 0x78), animate
 * and delete off screen or when its sequence ends.
 */
void ChaosSoulShot_Update(struct EwramData_EntityData *entity)
{
    struct HitResult result;
    struct EwramData_EntityData *orb = entity->ext.chaosChild.link;
    struct EwramData *ewram = gEwramData;
    struct BgLayerState *camera = &ewram->bgInfo[1];
    s32 x, y;
    s32 state = entity->state;

    if (state == 0)
    {
        if (orb == NULL || orb->updateFunc == NULL
            || orb->enemyId != entity->enemyId)
            return;
        if (entity->stage == 0)
        {
            if (entity->animDone)
            {
                entity->stage++;
                entity->timer = 30;
                Anim_StartIndexed(entity, 3, 2, 1);
            }
        }
        else if (entity->stage == 1)
        {
            if ((s8)entity->timer-- <= 0)
            {
                struct EwramData_EntityData *target;

                entity->stage = state;
                entity->state = 1;
                target = ewram->playerState.enemyTarget;
                x = target->posX.whole + camera->xPos.whole;
                y = target->posY.whole + camera->yPos.whole - 0x100000;
                Entity_AimVelocityAtPoint(entity, x, y, 0x30000);
                if (entity->flipX)
                {
                    if (entity->velX.whole < 0)
                    {
                        entity->velX.whole = state;
                        if (entity->velY.whole <= 0x2FFFF)
                            entity->velY.whole = Q16(3);
                    }
                }
                else if (entity->velX.whole > 0)
                {
                    entity->velX.whole = state;
                    if (entity->velY.whole <= 0x2FFFF)
                        entity->velY.whole = Q16(3);
                }
                PlaySong(0x148);
                return;
            }
        }
        entity->posX.whole = orb->posX.whole + entity->ext.chaosShot.offsetX;
        entity->posY.whole = orb->posY.whole + entity->ext.chaosShot.offsetY;
        Anim_Update(entity);
    }
    else if (state == 1)
    {
        if (entity->stage == 0)
        {
            entity->stage++;
            entity->scrollWithBg = 1;
            Afterimage_Create(entity, 0, 12, 0x24);
            Afterimage_Create(entity, 0, 6, 0x24);
        }
        EntityAccelerateAndMove(entity, 0x60000);
        Anim_Update(entity);
        if (EntityIsOutsideScreen(entity, 4))
        {
            entity->state++;
            entity->subState = 0;
            entity->posX.whole = 0x800000 - camera->xPos.whole;
            entity->posY.whole = -0x300000;
            entity->timer = 30;
            entity->hp = 0;
        }
        else
            Hit_CheckWithPlayer(&result, entity);
    }
    else if (entity->state == 2)
    {
        if (entity->subState == 0)
        {
            s32 posX;
            s32 posY;
            s32 vx, vy;

            x = orb->posX.whole - entity->posX.whole;
            posX = entity->posX.whole;
            y = orb->posY.whole - entity->posY.whole;
            posY = entity->posY.whole;
            vx = x / entity->timer;
            entity->velX.whole = vx;
            vy = y / entity->timer;
            entity->velY.whole = vy;
            entity->posX.whole = posX + vx;
            entity->posY.whole = posY + vy;
            if (vx >= 0) entity->flipX = 1;
            else entity->flipX = 0;
            if (--entity->timer == 0)
            {
                entity->subState++;
                Anim_StartIndexed(entity, 2, 2, 0);
                PlaySong(0x78);
            }
        }
        else if (entity->subState == 1)
        {
            entity->posX.whole = orb->posX.whole;
            entity->posY.whole = orb->posY.whole;
            if (entity->animDone)
            {
                orb->ext.chaosOrb.shotDone = 1;
                EntityDelete(entity);
                return;
            }
        }
        Anim_Update(entity);
    }
}

/* Create the mark of orb kind `kind` next to the player. */
void Chaos_CreateMark(struct EwramData_EntityData *core, s32 kind)
{
    struct EwramData *ew = gEwramData;
    struct EwramData_EntityData *mark = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, ChaosMark_Update);
    struct MarkFrames frames;
    struct ChaosData *data;

    frames = sChaosMarkFrames;
    data = (struct ChaosData *)core->ext.chaos.data.value;
    if (mark != NULL)
    {
        s32 graphics;

        mark->posX.part16.integer = 0xFF80;
        mark->posY.part16.integer = 0xFF80;
        mark->spriteLayer = gEwramData->playerState.player->spriteLayer - 1;
        graphics = data->graphics;
        mark->basePalette = data->palette2;
        Sprite_Attach(mark, sChaosSpriteSheet, graphics, mark->basePalette);
        mark->animMode = 2;
        mark->animFrame = frames.v[kind] + 0x14;
        mark->enemyId = core->enemyId;
        mark->ext.chaosChild.link = core;
        mark->scrollWithBg = 0;
        mark->ext.chaosOrb.kind = kind;
        mark->timer = 40;
        mark->drawFunc = Sprite_DrawEntity;
    }
}

/**
 * @brief Mark update: stay next to the player at the offset of its orb kind,
 * step through its show sequence (CHAOS_MARK_STATE_APPEAR / _HOLD) and blink out (CHAOS_MARK_STATE_BLINK_OUT).
 */
void ChaosMark_Update(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *parent = entity->ext.chaosChild.link;
    struct EwramData *ew = gEwramData;
    struct HaloOffsets offs = sChaosMarkOffsets;

    if (entity->state == CHAOS_MARK_STATE_APPEAR)
    {
        entity->posX.whole = ew->playerState.player->posX.whole + offs.o[entity->ext.chaosOrb.kind].x;
        entity->posY.whole = ew->playerState.player->posY.whole + offs.o[entity->ext.chaosOrb.kind].y;
        if (Entity_GetVisibilityPattern(entity->timer))
            entity->hidden = 0;
        else
            entity->hidden = 1;
        if ((s8)--entity->timer <= 0)
            entity->state++;
    }
    else if (entity->state == CHAOS_MARK_STATE_HOLD)
    {
        entity->posX.whole = ew->playerState.player->posX.whole + offs.o[entity->ext.chaosOrb.kind].x;
        entity->posY.whole = ew->playerState.player->posY.whole + offs.o[entity->ext.chaosOrb.kind].y;
        if (entity->ext.chaosOrb.kind == 0)
        {
            if (parent->ext.chaos.brokenOrbs & 1)
            {
                entity->state++;
                entity->timer = 0x28;
            }
        }
        else if (entity->ext.chaosOrb.kind == 1)
        {
            if (parent->ext.chaos.brokenOrbs & 2)
            {
                entity->state++;
                entity->timer = 0x28;
            }
        }
        else if (entity->ext.chaosOrb.kind == 2)
        {
            if (parent->ext.chaos.brokenOrbs & 4)
            {
                entity->state++;
                entity->timer = 0x28;
            }
        }
    }
    else if (entity->state == CHAOS_MARK_STATE_BLINK_OUT)
    {
        entity->posX.whole = ew->playerState.player->posX.whole + offs.o[entity->ext.chaosOrb.kind].x;
        entity->posY.whole = ew->playerState.player->posY.whole + offs.o[entity->ext.chaosOrb.kind].y;
        entity->hidden = Entity_GetVisibilityPattern(entity->timer);
        if ((s8)--entity->timer <= 0)
            entity->deleteRequested = 1;
    }
}

/* Create the orb's halo (frame 0x13) for `timer` frames. */
void ChaosOrb_CreateHalo(struct EwramData_EntityData *orb, s32 timer)
{
    struct EwramData_EntityData *halo = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, ChaosHalo_Update);
    struct ChaosData *data = (struct ChaosData *)orb->ext.chaosChild.link->ext.chaos.data.value;

    if (halo != NULL)
    {
        s32 graphics;

        halo->posX.part16.integer = 0xFF80;
        halo->posY.part16.integer = 0xFF80;
        halo->spriteLayer = orb->spriteLayer - 1;
        graphics = data->graphics;
        halo->basePalette = data->palette2;
        Sprite_Attach(halo, sChaosSpriteSheet, graphics, halo->basePalette);
        halo->animMode = 2;
        halo->animFrame = 0x13;
        halo->enemyId = orb->enemyId;
        halo->ext.chaosChild.link = orb;
        halo->scrollWithBg = 0;
        halo->timer = timer;
        halo->drawFunc = Sprite_DrawEntity;
    }
}

/* Halo: blink in under the orb, then show with it until it breaks. */
void ChaosHalo_Update(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *orb = entity->ext.chaosChild.link;

    if (orb == NULL || orb->updateFunc == NULL
        || orb->enemyId != entity->enemyId)
    {
        entity->deleteRequested = 1;
        return;
    }
    entity->posX.whole = orb->posX.whole;
    entity->posY.whole = orb->posY.whole + 0x40000;
    if (entity->state == OBJ_STATE_INIT)
    {
        if (Entity_GetVisibilityPattern(entity->timer))
            entity->hidden = 0;
        else
            entity->hidden = 1;
        if (--entity->timer <= 1)
            entity->state++;
        return;
    }
    entity->hidden = orb->hidden;
    if (orb->state != CHAOS_ORB_STATE_DESTROYED)
        return;
    entity->deleteRequested = 1;
}

/* Create the aura of an orb (palette 6 + pal, random start frame). */
struct EwramData_EntityData *ChaosOrb_CreateAura(struct EwramData_EntityData *orb, s32 pal, s32 kind, s32 timer)
{
    struct EwramData_EntityData *aura = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, ChaosAura_Update);

    if (aura != NULL)
    {
        s32 graphics;

        aura->posX.part16.integer = 0xFF80;
        aura->posY.part16.integer = 0xFF80;
        aura->spriteLayer = orb->spriteLayer - 2;
        graphics = ObjGfx_Find(sCommonObjectGfx);
        aura->basePalette = pal + 6;
        Sprite_Attach(aura, sCommonObjectSpriteSheet, graphics, aura->basePalette);
        Anim_StartIndexed(aura, 6, 0, 1);
        Anim_Update(aura);
        aura->animTimer = RandomNumberGenerator() % 8;
        aura->enemyId = orb->enemyId;
        aura->ext.chaosChild.link = orb;
        aura->scrollWithBg = 0;
        aura->ext.chaosOrb.kind = kind;
        aura->timer = timer;
        aura->hit.flags |= HIT_NO_DAMAGE;
        aura->hit.flags |= HIT_NO_ATTACK;
        aura->drawFunc = Sprite_DrawEntity;
        return aura;
    }
    return NULL;
}

/* Aura: blink in at the orb, then flicker with it until it breaks. */
void ChaosAura_Update(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *orb = entity->ext.chaosChild.link;

    if (orb == NULL || orb->updateFunc == NULL
        || orb->enemyId != entity->enemyId)
    {
        entity->deleteRequested = 1;
        return;
    }
    entity->posX.whole = orb->posX.whole;
    entity->posY.whole = orb->posY.whole + 0x40000;
    if (entity->state == OBJ_STATE_INIT)
    {
        if (Entity_GetVisibilityPattern(entity->timer))
            entity->hidden = 0;
        else
            entity->hidden = 1;
        if (--entity->timer <= 1)
            entity->state++;
        return;
    }
    entity->hidden = orb->hidden;
    if (RandomNumberGenerator() & 0x1F)
        Anim_Update(entity);
    if (orb->state != CHAOS_ORB_STATE_DESTROYED)
        return;
    entity->deleteRequested = 1;
}

/* Create the helper entity ChaosBackground_Update at the core. */
struct EwramData_EntityData *Chaos_CreateBackground(struct EwramData_EntityData *core)
{
    struct EwramData_EntityData *helper = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, ChaosBackground_Update);

    if (helper != NULL)
    {
        helper->posX.whole = core->posX.whole;
        helper->posY.whole = core->posY.whole;
        helper->enemyId = core->enemyId;
        helper->ext.chaosChild.link = core;
        return helper;
    }
    return NULL;
}

/**
 * @brief A4274 | Same as Enemy_DamagePlayerOnContact.
 */
void ChaosSeedShot_DamagePlayerOnContact(struct EwramData_EntityData *entity)
{
    Entity_DamagePlayerOnContact(entity, 0, 0, 0);
}

/* A42A0 | Contact callback of the sparks: mark the grab (ext.chaosShot.grabbed);
 * ChaosSpark_Update then holds the player until they break free. */
void ChaosSpark_OnContact(struct EwramData_EntityData *entity)
{
    entity->ext.chaosShot.grabbed = 1;
}

/**
 * @brief A42A8 | Same as Enemy_DamagePlayerOnContact.
 */
void ChaosSoulShot_DamagePlayerOnContact(struct EwramData_EntityData *entity)
{
    Entity_DamagePlayerOnContact(entity, 0, 0, 0);
}

/* A42D4 | Load the Chaos graphics and its two palettes into the core and
 * its ChaosData (data). */
u8 Chaos_LoadGraphics(struct EwramData_EntityData *core)
{
    s32 graphics;
    struct ChaosData *data = (struct ChaosData *)core->ext.chaos.data.value;

    graphics = ObjGfx_LoadResource(sChaosGfx, 0);

    if (graphics < 0)
        return 0;
    core->basePalette = ObjPalette_FindOrLoadVariant(sChaosPalette, 0);
    data->graphics = graphics;
    data->palette = core->basePalette;
    data->palette2 = ObjPalette_FindOrLoadVariant(sChaosPalette, 1);
    Sprite_Attach(core, sChaosSpriteSheet, graphics, core->basePalette);
    core->drawFunc = Sprite_DrawEntity;
    return 1;
}

/* Chaos core: dispatch the states (0 Chaos_UpdateIntro, 1 Chaos_UpdateFight, 2
 * Chaos_UpdateIdle, 3 Chaos_UpdateDefeat dying, 4 frozen). */
void EnemyChaosUpdate(struct EwramData_EntityData *entity)
{
    struct HitResult results[3]; /* only results[0] is written; the original reserved 48 bytes */

    if (entity->state != CHAOS_STATE_DEFEAT && Entity_IsInRect(entity, -16, 0, 272, 176))
        Player_TrackEntity(entity);
    if (Enemy_IsStunned(entity))
    {
        if (entity->state != CHAOS_STATE_DEFEAT)
            Hit_CheckWithPlayer(results, entity);
        return;
    }
    switch (entity->state)
    {
    case CHAOS_STATE_INTRO:
        Chaos_UpdateIntro(entity);
        break;
    case CHAOS_STATE_FIGHT:
        Chaos_UpdateFight(entity);
        break;
    case CHAOS_STATE_IDLE:
        Chaos_UpdateIdle(entity);
        break;
    case CHAOS_STATE_DEFEAT:
        Chaos_UpdateDefeat(entity);
        break;
    case CHAOS_STATE_ANIM_ONLY:
        Anim_Update(entity);
        return;
    }
    Enemy_CheckHitPlayer(entity);
}

/**
 * @brief A43E4 | Sub-state 0: start the animation (Anim_StartIndexed with
 * 0, 0, 0) and advance the sub-state.
 */
void Chaos_UpdateIdle(struct EwramData_EntityData *entity)
{
    if (entity->subState == 0)
    {
        Anim_StartIndexed(entity, 0, 0, 0);
        entity->subState++;
    }
}

/* allocation of 10 words in the core's ext.chaos.data (second form) */
struct Chaos2Data {
    s32 graphics;
    s32 palette;
    s32 palette2;
    s32 timer;    /* 0x0C */
    s32 count;    /* 0x10 */
    s32 summoned; /* 0x14 */
    s32 paletteStep;
    s32 paletteFrameTime;
    s32 paletteSequenceDone;
    u8 *paletteSequence;  /* 0x24: count, then (colour, frames) pairs */
};

/**
 * @brief A4408 | Turn the core into the second form of Chaos (3000 HP,
 * box 0x1010F8F8 = x -8, y -8, w 16, h 16, hit by Chaos2_OnHit). Returns
 * 1 when the core must be deleted.
 */
s32 Chaos_StartSecondForm(struct EwramData_EntityData *core)
{
    u32 box = HITBOX(-8, -8, 16, 16);
    struct Chaos2Data *data;

    core->updateFunc = EnemyChaos2Update;
    data = Heap_Alloc(10);
    core->ext.chaos.data.value = (s32)data;
    if (data != NULL)
    {
        if (EnemyChaos2Create(core))
        {
            Anim_StartIndexed(core, 8, 2, 0);
            Anim_Update(core);
            Enemy_ResetFromTemplate(core);
            Hit_Enable(core, 8, NULL, Chaos2_OnHit);
            HitBox_SetBody(core, &box);
            core->hit.flags &= ~HIT_NO_DAMAGE;
            core->hit.flags |= HIT_NO_ATTACK;
            core->spriteLayer = 0x1A;
            core->hp = 3000;
            core->state = CHAOS_STATE_INTRO;
            Player_SetSelectedTarget(core);
            gEwramData->gameState.stateFlags |= STATE_BOSS_FIGHT;
            gEwramData->gameState.stateFlags |= STATE_EVENT_RUNNING;
            gEwramData->gameState.stateFlags |= STATE_CHAOS_FIGHT;
            gEwramData->gameState.stateFlags |= STATE_ROOM_JUMP_NO_PAUSE;
            gEwramData->startPauseEnabled = 0;
            core->timer = 0;
            data->timer = RandomNumberGenerator() % 128 + 60;
            core->ext.chaos2.partCount = 4;
            core->ext.chaos2.baseDefense = core->defense;
            Chaos2_CreateAffineEffect(core);
            Music_SetCurrent(MUS_FINAL_DECISIVE_BATTLE);
            return 0;
        }
        EntityDelete(core);
    }
    return 1;
}

#define ANGLE(e) ((e)->velX.whole)
#define SPIN_SPEED(e) ((e)->accelX.whole)

/**
 * @brief A4508 | Second form AI: after a random pause either fire a ring of
 * 12 shots (Chaos2_SpawnShot) while turning, or once summon the four
 * Chaos2_SummonPart parts after the sequence sChaos2PaletteSequence3.
 */
void Chaos2_UpdateAttack(struct EwramData_EntityData *core)
{
    struct Chaos2Data *data = (struct Chaos2Data *)core->ext.chaos.data.value;

    switch (core->subState)
    {
    case CHAOS2_ATTACK_WAIT:
        if (data->timer != 0)
        {
            data->timer--;
            break;
        }
        data->timer = (RandomNumberGenerator() & 0x7F) + 180;
        if (RandomNumberGenerator() & 1)
        {
            core->subState = CHAOS2_ATTACK_CHARGE_SHOTS;
            data->count = 0;
            Chaos_StartPaletteSequence(core, sChaos2PaletteSequence2);
            core->timer = 0x38;
            if (!(RandomNumberGenerator() & 1))
                SPIN_SPEED(core) = 0x1556;
            else
                SPIN_SPEED(core) = -0x1555;
            ANGLE(core) = 0x4000;
        }
        else if (data->summoned == 0)
        {
            core->subState = CHAOS2_ATTACK_CHARGE_SUMMON;
            Chaos_StartPaletteSequence(core, sChaos2PaletteSequence3);
            core->timer = 0;
        }
        else
            data->timer = (RandomNumberGenerator() & 0x7F) + 180;
        break;
    case CHAOS2_ATTACK_CHARGE_SHOTS:
        Chaos2_StepPaletteSequence(core);
        if ((s8)--core->timer <= 0)
        {
            core->subState++;
            core->timer = 10;
        }
        break;
    case CHAOS2_ATTACK_FIRE_SHOTS:
        if (core->timer++ > 5)
        {
            s32 x, y;

            core->timer = 0;
            x = Cos(ANGLE(core));
            x = FixedMultiply(x, 0x180000);
            y = Sin(ANGLE(core));
            y = FixedMultiply(y, 0x180000);
            Chaos2_SpawnShot(core, x, y, ANGLE(core));
            PlaySong(0x145);
            ANGLE(core) += SPIN_SPEED(core);
            if (++data->count > 11)
            {
                core->subState = CHAOS2_ATTACK_WAIT;
                data->timer = RandomNumberGenerator() % 128 + 180;
            }
        }
        break;
    case CHAOS2_ATTACK_CHARGE_SUMMON:
        Chaos2_StepPaletteSequence(core);
        if (core->timer <= 59)
        {
            core->timer++;
            if ((core->timer & 3) == 0)
                Chaos2_SpawnEffectAbove(core, ((core->timer >> 2) & 7) + 9);
        }
        if (data->paletteSequenceDone != 0)
            core->subState++;
        break;
    case CHAOS2_ATTACK_SUMMON:
        Chaos2_SummonPart(core, 0, 0, -0x60000, -0x30000);
        Chaos2_SummonPart(core, 0, 0, 0x60000, -0x30000);
        Chaos2_SummonPart(core, 0, 0, -0x60000, 0x30000);
        Chaos2_SummonPart(core, 0, 0, 0x60000, 0x30000);
        data->summoned = 1;
        core->subState = CHAOS2_ATTACK_WAIT;
        core->timer = 0;
        data->timer = RandomNumberGenerator() % 128 + 180;
        PlaySong(SE_SWING);
        break;
    }
}

/**
 * @brief A4728 | Chaos intro sequence (subState, player input frozen): fades
 * the screen (BgPalette_StartColorFade / ObjPalette_StartColorFade), plays the
 * sequence sChaos2PaletteSequence1 while Chaos2_StepPaletteSequence animates
 * the core for 60 + 120 frames, then fades back in, places the four parts
 * (Chaos2_CreatePart) and after 40 frames ends the fades, releases the input
 * (STATE_EVENT_RUNNING), sets startPauseEnabled and starts the fight (CHAOS2_STATE_ATTACK,
 * Chaos2_CreateSnake). Step 10 does the same once the fade
 * ObjPalette_GetPendingFades has finished.
 */
void Chaos2_UpdateIntro(struct EwramData_EntityData *core)
{
    SetPlayerInput(2, 0);
    switch (core->subState)
    {
    case CHAOS2_INTRO_START:
        core->subState++;
        BgPalette_StartColorFade(0, 0, 0, 0x10000, 0, 1);
        ObjPalette_StartColorFade(0, 0, 0, 0, 0x10000, 0x3C);
        core->stage = 0;
        gEwramData->startPauseEnabled = 0;
        core->timer = 0;
        Chaos_StartPaletteSequence(core, sChaos2PaletteSequence1);
        gEwramData->gameState.stateFlags |= STATE_HUD_HIDDEN;
        break;
    case CHAOS2_INTRO_DARK:
        gEwramData->startPauseEnabled = 0;
        BgPalette_StartColorFade(0, 0, 0, 0x10000, 0, 1);
        Chaos2_StepPaletteSequence(core);
        if (core->timer++ > 0x3B)
        {
            core->subState++;
            core->timer = 0;
        }
        break;
    case CHAOS2_INTRO_PALETTE:
        BgPalette_StartColorFade(0, 0, 0, 0x10000, 0, 1);
        Chaos2_StepPaletteSequence(core);
        if (core->timer++ > 0x77)
        {
            core->subState++;
            core->timer = 0;
            ObjPalette_StartColorFade(0, 0, 0, 0x10000, 0, 0x28);
        }
        break;
    case CHAOS2_INTRO_HOLD:
        BgPalette_StartColorFade(0, 0, 0, 0x10000, 0, 1);
        if (core->timer++ > 0x27)
        {
            core->subState++;
            core->timer = 0;
            BgPalette_StartColorFade(0, 0, 0, 0, 0x10000, 0x28);
            ObjPalette_StartColorFade(0, 0, 0, 0, 0x10000, 0x28);
            Chaos2_CreatePart(core, 0x180000, 0x280000, 0);
            Chaos2_CreatePart(core, 0xD80000, 0x280000, 1);
            Chaos2_CreatePart(core, 0x180000, 0x780000, 2);
            Chaos2_CreatePart(core, 0xD80000, 0x780000, 3);
            gEwramData->gameState.stateFlags &= ~STATE_HUD_HIDDEN;
        }
        break;
    case CHAOS2_INTRO_END:
        if (core->timer++ > 0x27)
        {
            BgPalette_StopColorFade();
            ObjPalette_StopColorFade();
            core->timer = 0;
            core->state = CHAOS2_STATE_ATTACK;
            core->subState = 0;
            core->stage = 0;
            gEwramData->gameState.stateFlags &= ~STATE_EVENT_RUNNING;
            gEwramData->startPauseEnabled = 1;
            Chaos2_CreateSnake(core, 0, 0, 0);
        }
        break;
    case CHAOS2_INTRO_SKIP:
        if (ObjPalette_GetPendingFades() == 0)
        {
            BgPalette_StopColorFade();
            ObjPalette_StopColorFade();
            core->state = CHAOS2_STATE_ATTACK;
            core->subState = 0;
            core->stage = 0;
            gEwramData->gameState.stateFlags &= ~STATE_EVENT_RUNNING;
            gEwramData->startPauseEnabled = 1;
            Chaos2_CreateSnake(core, 0, 0, 0);
        }
        break;
    }
}

/* Spawn one piece with a random angle and a random speed 0x10000..0x2FFFF;
 * speed is a variable of the whole function, shared by all expansions. */
#define SPAWN_RANDOM(spawn)                                     \
    {                                                           \
        s32 angle = RandomNumberGenerator() & 0xFFFF;           \
        speed = (RandomNumberGenerator() & 0x1FFFF) + 0x10000;  \
        spawn(entity, angle, speed);                            \
    }

/**
 * @brief Defeat state (CHAOS2_STATE_DEFEAT): hold the player, run the palette sequence and
 * scatter spinning debris and shards (Chaos2_SpawnSpinningDebris /
 * Chaos2_SpawnShard) before the ending.
 */
void Chaos2_UpdateDefeat(struct EwramData_EntityData *entity)
{
    s32 i;
    u8 anim;
    s32 speed;

    SetPlayerInput(2, 0);
    switch (entity->subState)
    {
    case 0:
        Chaos2_StepPaletteSequence(entity);
        if (!entity->ext.chaos2.defeatReady)
            break;
        entity->subState++;
        Anim_StartIndexed(entity, 0x11, 2, 0);
        break;
    case 1:
        if (!entity->animTimer)
        {
            anim = entity->animStep;
            if (anim == 1 || anim == 3 || anim == 4 || anim == 5)
                PlaySong(0x167);
        }
        if (!entity->animDone)
            break;
        entity->subState++;
        entity->timer = 0x3C;
        PlaySong(0x168);
        for (i = 0; i < 4; i++)
            SPAWN_RANDOM(Chaos2_SpawnSpinningDebris)
        for (i = 0; i < 6; i++)
            SPAWN_RANDOM(Chaos2_SpawnShard)
        entity->hidden = 1;
        break;
    case 2:
        if (entity->timer > 0x38)
        {
            SPAWN_RANDOM(Chaos2_SpawnSpinningDebris)
            for (i = 0; i < 4; i++)
                SPAWN_RANDOM(Chaos2_SpawnShard)
        }
        if ((s8)--entity->timer > 0)
            break;
        BgPalette_StartColorFade(0, 0, 0, 0x10000, 0, 0x3C);
        ObjPalette_StartColorFade(0, 0, 0, 0x10000, 0, 0x3C);
        PlaySong(SONG_MUTE);
        entity->subState++;
        entity->timer = 0x3A;
        break;
    case 3:
        if (--entity->timer > 1)
            break;
        gEwramData->gameState.bossEventFlags |= BOSS_DEFEATED_CHAOS;
        Player_SetSelectedTarget(NULL);
        gEwramData->gameState.stateFlags = (gEwramData->gameState.stateFlags & ~STATE_BOSS_FIGHT) | STATE_ENDING_CHAOS;
        RoomJump_SetDestination(&sRealm40, 0, 0, 0x80, 0x70);
        RoomJump_Begin(&gEwramData->gameState);
        gEwramData->gameState.stateFlags = (gEwramData->gameState.stateFlags & ~STATE_EVENT_RUNNING) | STATE_ROOM_JUMP_NO_PAUSE;
        gEwramData->startPauseEnabled = 0;
        break;
    }
}

/* Hit callback: compute damage and perform the boss's death transition. */
static inline s32 SubtractDamage(u16 health, s16 damage) { return health - damage; }
void Chaos2_OnHit(struct EwramData_EntityData *entity, struct EwramData_EntityData *attacker, u16 *hit)
{
    u16 *savedHit = (u16 *)hit;
    s32 timer = (s8)entity->ext.chaos2.partCount * 20 + (u8)entity->ext.chaos2.baseDefense;
    s32 damage;
    if (timer <= 255) entity->defense = timer;
    else entity->defense = 255;
    damage = Hit_ResolveDamage(entity, attacker, savedHit, Player_CalculateAttackPower(hit[2]));
    entity->hitFlashTimer = 8;
    entity->hp = SubtractDamage(entity->hp, damage);
    Entity_ShowDamage(entity, (s16)damage, 0);
    if ((s16)entity->hp <= 0)
    {
        Enemy_DropRewards(entity);
        entity->palette = entity->basePalette;
        entity->timer = 120;
        entity->ext.chaos2.defeatReady = 0;
        entity->state = CHAOS2_STATE_DEFEAT;
        entity->subState = 0;
        BossDefeatEffect_Spawn(entity->posX.whole, entity->posY.whole);
        gEwramData->gameState.stateFlags &= ~STATE_EVENT_RUNNING;
        PlaySong(SONG_MUTE);
        gEwramData->startPauseEnabled = 0;
    }
}

/* Step the palette sequence: hold each colour for its frame count and
 * load it into the core's palette slot when it changes. */
void Chaos2_StepPaletteSequence(struct EwramData_EntityData *core)
{
    struct Chaos2Data *data = (struct Chaos2Data *)core->ext.chaos.data.value;
    u8 *sequence = data->paletteSequence;
    u8 palette, colour, slot;

    if (data->paletteSequenceDone != 0)
        return;
    if (++data->paletteFrameTime >= sequence[data->paletteStep * 2 + 2])
    {
        data->paletteFrameTime = 0;
        if (++data->paletteStep >= sequence[0])
        {
            data->paletteSequenceDone = 1;
            return;
        }
    }
    palette = core->basePalette;
    colour = sequence[data->paletteStep * 2 + 1];
    slot = palette - 10;
    if (gEwramData->gameState.sharedObjPaletteVariants[slot] != colour)
    {
        gEwramData->gameState.sharedObjPaletteVariants[slot] = colour;
        ObjPalette_LoadRange((u8 *)gEwramData->gameState.sharedObjPaletteSources[slot], colour, 1, palette);
    }
}

/* Create a 3000 HP part (graphics sChaos2SpriteSheet, random start frame,
 * box 0x1010F8F8, hit by Chaos2Part_DamagePlayerOnContact /
 * Chaos2Part_OnHit) at (x, y), mirrored by bits 0/1 of mirror. */
void Chaos2_CreatePart(struct EwramData_EntityData *core, s32 x, s32 y, s32 mirror)
{
    struct EwramData_EntityData *part = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, Chaos2Part_Update);
    struct HitBox box = { -8, -8, 16, 16 };
    struct Chaos2Data *data = (struct Chaos2Data *)core->ext.chaos.data.value;
    if (part != NULL)
    {
        s32 graphics;

        part->posX.whole = x;
        part->posY.whole = y;
        part->spriteLayer = 0x14;
        graphics = data->graphics;
        part->basePalette = data->palette;
        Sprite_Attach(part, sChaos2SpriteSheet, graphics, part->basePalette);
        Anim_StartIndexed(part, 0, 2, 1);
        part->animMode = 2;
        part->animTimer = RandomNumberGenerator() % 6;
        part->enemyId = core->enemyId;
        part->ext.chaosChild.link = core;
        part->scrollWithBg = 0;
        part->attack = 0x55;
        part->hp = 3000;
        part->enemyFlags |= ENEMY_FLAG_NAME_SHOWN;
        Hit_Enable(part, 8, Chaos2Part_DamagePlayerOnContact, Chaos2Part_OnHit);
        HitBox_SetBody(part, &box);
        HitBox_SetAttack(part, &box);
        part->hit.flags &= ~HIT_NO_DAMAGE;
        part->hit.flags &= ~HIT_NO_ATTACK;
        if (mirror & 1)
            part->flipX = 1;
        if (mirror & 2)
            part->flipY = 1;
        part->drawFunc = Sprite_DrawEntity;
    }
}

/* Part: hurt the player, restore the frame after a hit flash, break when
 * the core is gone or dying; broken parts smoke and blink out. */
void Chaos2Part_Update(struct EwramData_EntityData *part)
{
    struct HitResult result;
    struct EwramData_EntityData *core = part->ext.chaosChild.link;

    if (part->state == CHAOS2_PART_STATE_INIT)
    {
        if (part->hitFlashTimer != 0)
            Enemy_UpdateHitFlash(part);
        if (part->animScriptIndex == 1 && (s16)part->ext.chaos2Part.flash-- <= 0)
            Anim_StartIndexed(part, 0, 2, 1);
        Hit_CheckWithPlayer(&result, part);
        if (core != NULL && core->updateFunc != NULL
            && core->enemyId == part->enemyId
            && core->state != CHAOS2_STATE_DEFEAT)
        {
            if (RandomNumberGenerator() % 16)
                Anim_Update(part);
            return;
        }
        part->state = CHAOS2_PART_STATE_DESTROYED;
        part->subState = 0;
        part->hp = 0;
        part->palette = part->basePalette;
        part->timer = 40;
        part->hitFlashTimer = 0;
    }
    else if (part->state == CHAOS2_PART_STATE_DESTROYED)
    {
        if ((part->timer & 3) == 0)
            Effect_SpawnRandom(part->posX.whole, part->posY.whole - 0x60000, 0x100000, 0xC0000, part->spriteLayer - 1);
        part->hidden = Entity_GetVisibilityPattern(part->timer);
        if ((s8)--part->timer <= 0)
        {
            EntityDelete(part);
            return;
        }
    }
    Anim_Update(part);
}

/* Part hit: flash (ext.chaos2Part.flash = 30), lose HP; at 0 break (CHAOS2_PART_STATE_DESTROYED)
 * and lower the core's ext.chaos2.partCount. */
void Chaos2Part_OnHit(struct EwramData_EntityData *part, struct EwramData_EntityData *attacker, u16 *hit)
{
    struct EwramData_EntityData *core = part->ext.chaosChild.link;
    s32 damage = Hit_ResolveDamage(part, attacker, hit, Player_CalculateAttackPower(hit[2]));

    part->hitFlashTimer = 8;
    part->ext.chaos2Part.flash = 30;
    damage = (s16)damage;
    Entity_ShowDamage(part, damage, 0);
    part->hp -= damage;
    Anim_StartIndexed(part, 1, 2, 0);
    if ((s16)part->hp <= 0)
    {
        PlaySong(SE_ENEMY_DEATH);
        part->palette = part->basePalette;
        part->timer = 40;
        part->hitFlashTimer = 0;
        part->state = CHAOS2_PART_STATE_DESTROYED;
        part->subState = 0;
        if ((s8)core->ext.chaos2.partCount != 0)
            core->ext.chaos2.partCount--;
    }
}

struct ChaosShotGfx { s32 tiles; s32 unused; s32 palette; };
/* Create a shot, selecting its frame and flips from 13 angle sectors. */
void Chaos2_SpawnShot(struct EwramData_EntityData *parent, s32 dx, s32 dy, s32 angle)
{
    u32 collision = 0x0808FCFC;
    struct EwramData_EntityData *child = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, Chaos2Shot_Update);
    struct ChaosAngleFrames frames = sChaos2ShotAngleFrames;
    struct ChaosShotGfx *gfx = (struct ChaosShotGfx *)parent->ext.chaos.data.ptr;
    if (child != NULL)
    {
        s32 vx, vy, tiles, index;
        child->posX.whole = parent->posX.whole + dx;
        child->posY.whole = parent->posY.whole + dy;
        vx = FixedMultiply(Cos(angle), 0x30000);
        vy = FixedMultiply(Sin(angle), 0x30000);
        child->velX.whole = vx;
        child->velY.whole = vy;
        child->spriteLayer = 0x11;
        tiles = gfx->tiles;
        child->basePalette = gfx->palette;
        child->palette = (u8)gfx->palette;
        Sprite_Attach(child, sChaos2SpriteSheet, tiles, child->basePalette);
        index = (angle & 0xFFFF) / 0x1555;
        child->animFrame = frames.entries[index][0];
        child->animMode = 2;
        if (frames.entries[index][1] & 1)
            child->flipX = 1;
        if (frames.entries[index][1] & 2)
            child->flipY = 1;
        child->enemyId = parent->enemyId;
        child->ext.chaosChild.link = parent;
        child->scrollWithBg = 0;
        child->attack = 0x64;
        Hit_Enable(child, 8, Chaos2Shot_DamagePlayerOnContact, 0);
        HitBox_SetAttack(child, &collision);
        Hit_SetAttackOnly(child, 0);
        child->drawFunc = Sprite_DrawEntity;
        child->timer = 78;
    }
}

/* Chaos second form: ring shot update (51C0). */
/* frame and mirror bits of a shot per twelfth of a turn */
struct ShotFrame {
    u16 frame;
    u16 mirror;
};

/* Shot: wait with the core, then fly; vanish off screen, after 240
 * frames or when the core is gone or dying. */
void Chaos2Shot_Update(struct EwramData_EntityData *entity)
{
    struct HitResult result;
    struct EwramData_EntityData *core = entity->ext.chaosChild.link;

    if (entity->state == CHAOS2_SHOT_STATE_INIT)
    {
        if (--entity->timer <= 1)
        {
            entity->state++;
            PlaySong(0x146);
        }
        if (core != NULL && core->updateFunc != NULL
            && core->enemyId == entity->enemyId
            && core->state != CHAOS2_STATE_DEFEAT)
            return;
        EntityDelete(entity);
        return;
    }
    else if (entity->state == CHAOS2_SHOT_STATE_ACTIVE)
    {
        EntityMove(entity);
        Hit_CheckWithPlayer(&result, entity);
        if (EntityIsOutsideScreen(entity, 1) || entity->timer++ > 0xEF)
        {
            EntityDelete(entity);
            return;
        }
        if (core == NULL || core->updateFunc == NULL
            || core->enemyId != entity->enemyId
            || core->state == CHAOS2_STATE_DEFEAT)
            EntityDelete(entity);
    }
}

/* Create a summoned part at the core + (x, y) moving with (vx, vy) (600 HP,
 * box x -3, y -3, w 6, h 6, hit by Chaos2SummonedPart_OnContact /
 * Chaos2SummonedPart_OnHit). */
void Chaos2_SummonPart(struct EwramData_EntityData *core, s32 x, s32 y, s32 vx, s32 vy)
{
    struct EwramData_EntityData *part = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, Chaos2SummonedPart_Update);
    struct HitBox box = { -3, -3, 6, 6 };
    struct Chaos2Data *data = (struct Chaos2Data *)core->ext.chaos.data.value;

    if (part != NULL)
    {
        s32 graphics;

        part->posX.whole = core->posX.whole + x;
        part->posY.whole = core->posY.whole + y;
        part->velX.whole = vx;
        part->velY.whole = vy;
        part->spriteLayer = 0x11;
        graphics = data->graphics;
        part->basePalette = data->palette2;
        Sprite_Attach(part, sChaos2SpriteSheet, graphics, part->basePalette);
        Anim_StartIndexed(part, 6, 2, 1);
        part->animMode = 2;
        part->animTimer = RandomNumberGenerator() % 6;
        part->enemyId = core->enemyId;
        part->ext.chaosChild.link = core;
        part->scrollWithBg = 0;
        part->attack = 0x6E;
        part->hp = 600;
        part->enemyFlags |= ENEMY_FLAG_NAME_SHOWN;
        Hit_Enable(part, 9, Chaos2SummonedPart_OnContact, Chaos2SummonedPart_OnHit);
        Hit_SetTimerOverride(3, 2);
        HitBox_SetBody(part, &box);
        HitBox_SetAttack(part, &box);
        part->hit.flags |= HIT_NO_DAMAGE;
        part->hit.flags |= HIT_NO_ATTACK;
        part->drawFunc = Sprite_DrawEntity;
    }
}

/* Summoned part: home in on the target (enemyTarget), become harmless once
 * slow, break after 1500 frames or when the core is gone; CHAOS2_PART_STATE_CONTACT bursts
 * into sparks, CHAOS2_PART_STATE_DESTROYED blinks out. */
void Chaos2SummonedPart_Update(struct EwramData_EntityData *part)
{
    struct HitResult result;
    struct PlayerContactDamage fx;
    struct EwramData_EntityData *core = part->ext.chaosChild.link;
    struct EwramData *ew = gEwramData;
    struct Chaos2Data *data = (struct Chaos2Data *)core->ext.chaos.data.value;

    data->summoned = 1;
    if (part->state == CHAOS2_PART_STATE_INIT)
    {
        Hit_CheckWithPlayer(&result, part);
        if (core != NULL && core->updateFunc != NULL
            && core->enemyId == part->enemyId
            && core->state != CHAOS2_STATE_DEFEAT)
        {
            struct EwramData_EntityData *target = gEwramData->playerState.enemyTarget;
            s32 dx = target->posX.whole - part->posX.whole;
            s32 ty = target->posY.whole;
            s32 py = part->posY.whole + 0x100000;
            s32 dy = ty - py;
            u16 angle = ArcTan2(Q16_TO_INT(dx), Q16_TO_INT(dy));

            dx = Cos(angle);
            dy = Sin(angle);
            dx = FixedMultiply(dx, 0x3000);
            dy = FixedMultiply(dy, 0x3000);
            part->posX.whole += dx;
            part->posY.whole += dy;
            EntityDampVelocityX(part, 0x18);
            EntityDampVelocityY(part, 0x18);
            EntityMove(part);
            if (part->stage == 0
                && (part->velX.whole < 0 ? -part->velX.whole : part->velX.whole) <= 0x1FF)
            {
                part->stage++;
                part->hit.flags &= ~HIT_NO_DAMAGE;
                part->hit.flags &= ~HIT_NO_ATTACK;
            }
            if (RandomNumberGenerator() % 16)
                Anim_Update(part);
            if (part->ext.chaosChild.lifetime++ > 0x5DB)
            {
                part->state = CHAOS2_PART_STATE_DESTROYED;
                part->subState = 0;
                part->hp = 0;
                part->palette = part->basePalette;
                part->timer = 40;
                part->hitFlashTimer = 0;
            }
            return;
        }
        part->state = CHAOS2_PART_STATE_DESTROYED;
        part->subState = 0;
        part->hp = 0;
        part->palette = part->basePalette;
        part->timer = 40;
        part->hitFlashTimer = 0;
    }
    else if (part->state == CHAOS2_PART_STATE_CONTACT)
    {
        if ((part->timer & 3) == 0)
            Chaos2_SpawnSpark(part);
        if ((s8)--part->timer <= 0)
        {
            part->deleteRequested = 1;
            fx.attack = part->attack;
            fx.attributes = 0;
            fx.unused = 0;
            fx.reaction = 0;
            fx.sourceX = part->posX.whole;
            fx.sourceY = part->posY.whole;
            Player_ApplyContactDamage(&fx);
            if (core != NULL && core->updateFunc != NULL
                && core->enemyId == part->enemyId)
                data->summoned = 0;
        }
    }
    else if (part->state == CHAOS2_PART_STATE_DESTROYED)
    {
        part->hidden = Entity_GetVisibilityPattern(part->timer);
        if ((s8)--part->timer <= 0)
        {
            part->deleteRequested = 1;
            if (core != NULL && core->updateFunc != NULL
                && core->enemyId == part->enemyId)
                data->summoned = 0;
        }
        return;
    }
    Anim_Update(part);
}

/* Summoned part hit: bounce away from the attacker (speed 2 px), lose HP;
 * at 0 break (CHAOS2_PART_STATE_DESTROYED). */
void Chaos2SummonedPart_OnHit(struct EwramData_EntityData *part, struct EwramData_EntityData *attacker, u16 *hit)
{
    u16 damage = Hit_ResolveDamage(part, attacker, hit, Player_CalculateAttackPower(hit[2]));
    s32 dx, dy;
    u16 angle;

    dx = part->posX.whole - attacker->posX.whole;
    dy = part->posY.whole - attacker->posY.whole;
    angle = ArcTan2(Q16_TO_INT(dx), Q16_TO_INT(dy));
    dx = Cos(angle);
    dy = Sin(angle);
    part->velX.whole = FixedMultiply(dx, 0x20000);
    part->velY.whole = FixedMultiply(dy, 0x20000);
    {
        s32 hp = part->hp;
        s32 d = (s16)damage;

        hp -= d;
        part->hp = hp;
        if ((s16)hp > 0)
            return;
    }
    part->palette = part->basePalette;
    part->timer = 40;
    part->hitFlashTimer = 0;
    part->state = CHAOS2_PART_STATE_DESTROYED;
    part->subState = 0;
}

/* Create a spark (animation sChaos2SparkAnimScript) at a random angle on a
 * circle of radius 48 around the core, flying inwards and slowing down. */
void Chaos2_SpawnSpark(struct EwramData_EntityData *core)
{
    struct EwramData_EntityData *spark = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, Chaos2Spark_Update);

    if (spark != NULL)
    {
        s32 angle, c, s, vx, vy, graphics;

        spark->posX.whole = -0x800000;
        spark->posY.whole = -0x800000;
        spark->spriteLayer = core->spriteLayer - 1;
        graphics = ObjGfx_Find(sCommonObjectGfx);
        Sprite_Attach(spark, sCommonObjectSpriteSheet, graphics, 7);
        Anim_Start(spark, &sChaos2SparkAnimScript, 0, 0);
        spark->hit.flags |= HIT_NO_DAMAGE;
        spark->hit.flags |= HIT_NO_ATTACK;
        spark->drawFunc = Sprite_DrawEntity;
        spark->timer = 20;
        angle = (RandomNumberGenerator() % 256) << 8;
        c = Cos(angle);
        s = Sin(angle);
        spark->ext.chaosShot.offsetX = c * 48;
        spark->ext.chaosShot.offsetY = s * 48 - 0x100000;
        vx = -(c * 20) / 16;
        spark->velX.whole = vx;
        vy = -(s * 20) / 16;
        spark->velY.whole = vy;
        spark->accelX.whole = vx / 16;
        spark->accelY.whole = vy / 16;
    }
}

/* Chaos second form: body creation (57BC). */

#undef ANGLE

/* Create the snake-like body at the core + (x, y): the head
 * (Chaos2SnakeHead_Update) with a 120-entry position history and 8 segments
 * (Chaos2SnakeSegment_Update). */
void Chaos2_CreateSnake(struct EwramData_EntityData *core, s32 x, s32 y, s32 unused)
{
    u8 *trail;
    struct EwramData_EntityData *seg;
    s32 i;
    u16 slot;
    s32 graphics;
    struct BgLayerState *bg = &gEwramData->bgInfo[1];
    struct EwramData_EntityData *head = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, Chaos2SnakeHead_Update);
    struct HitBox box = { -8, -8, 16, 16 };
    struct Chaos2Data *data = (struct Chaos2Data *)core->ext.chaos.data.value;

    if (head != NULL)
    {
        if ((head->ext.chaosSnake.trail = (s32)Heap_Alloc(0xB4)) == 0)
        {
            EntityDelete(head);
            return;
        }
        head->posX.whole = core->posX.whole + x;
        head->posY.whole = core->posY.whole + y;
        head->spriteLayer = 0x1E;
        graphics = data->graphics;
        head->basePalette = data->palette2;
        Sprite_Attach(head, sChaos2SpriteSheet, graphics, head->basePalette);
        head->animFrame = 0xB;
        head->animMode = 2;
        head->enemyId = core->enemyId;
        head->ext.chaosChild.link = core;
        head->scrollWithBg = 0;
        head->attack = 0x55;
        head->ext.chaosSnake.cameraX = bg->xPos.part16.integer;
        head->ext.chaosSnake.cameraY = bg->yPos.part16.integer;
        head->ext.chaosSnake.mode = 0;
        head->ext.chaosSnake.point = 4;
        Hit_Enable(head, 8, Chaos2SnakeHead_DamagePlayerOnContact, 0);
        HitBox_SetAttack(head, &box);
        head->hit.flags |= HIT_NO_DAMAGE;
        head->hit.flags &= ~HIT_NO_ATTACK;
        head->drawFunc = Sprite_DrawEntity;
        head->flipX = 0;
        head->ext.chaosSnake.angle = ANGLE_90;
        slot = ObjAffine_Alloc(1);
        if ((s16)slot < 0)
        {
            EntityDelete(head);
            return;
        }
        head->affineIndex = slot;
        head->affine = 1;
        ObjAffine_Set(0, 0x10000, 0x10000, head->flipX, head->flipY, head->affineIndex);
        trail = (u8 *)head->ext.chaosSnake.trail;
        for (i = 119; i >= 0; i--)
        {
            trail[i * 6] = 0;
            trail[i * 6 + 1] = 0;
            trail[i * 6 + 2] = head->animFrame;
            trail[i * 6 + 3] = head->spriteLayer;
            trail[i * 6 + 4] = head->ext.chaosSnake.angle >> 8;
            trail[i * 6 + 5] = head->ext.chaosSnake.angle;
        }
        i = 7;
        do
        {
            seg = Entity_CreateObject(Chaos2SnakeSegment_Update);
            if (seg != NULL)
            {
                seg->spriteLayer = head->spriteLayer + 1;
                Sprite_Attach(seg, sChaos2SpriteSheet, data->graphics, head->basePalette);
                Chaos2SnakeSegment_EnableHitBoxes(seg);
                seg->enemyId = head->enemyId;
                seg->basePalette = head->basePalette;
                seg->scrollWithBg = 0;
                seg->spriteLayer = head->spriteLayer + 1;
                seg->drawFunc = Sprite_DrawEntity;
                seg->ext.chaosChild.link = head;
                seg->ext.chaosSnake.index = i;
                seg->timer = i;
                seg->attack = head->attack;
                seg->ext.chaosSnake.cameraX = head->ext.chaosSnake.cameraX;
                seg->ext.chaosSnake.cameraY = head->ext.chaosSnake.cameraY;
                seg->posX.whole = head->posX.whole;
                seg->posY.whole = head->posY.whole;
                seg->animFrame = 0xE;
                seg->animMode = 2;
                if (i == 7)
                {
                    seg->animFrame = 5;
                    slot = ObjAffine_Alloc(1);
                    if ((s16)slot < 0)
                    {
                        /* loop.c moves this block before the loop */
                        EntityDelete(seg);
                        return;
                    }
                    seg->affineIndex = slot;
                    seg->affine = 1;
                    ObjAffine_Set(seg->ext.chaosSnake.angle - ANGLE_180, 0xC000, 0xC000, seg->flipX, seg->flipY, seg->affineIndex);
                }
                continue;
            }
            /* the two earlier failures are separate copies; jump2
               cross-jumps them into this block */
            EntityDelete(head);
            return;
        } while (--i >= 0);
    }
}

/* Chaos second form: head update (5A7C). */

/* Shift the 120-entry history (6 bytes each) by one entry. */
#define SHIFT_TRAIL(trail)                                  \
    {                                                       \
        s32 i_;                                             \
        for (i_ = 119; i_ > 0; i_--)                        \
        {                                                   \
            (trail)[i_ * 6 + 0] = (trail)[i_ * 6 - 6];      \
            (trail)[i_ * 6 + 1] = (trail)[i_ * 6 - 5];      \
            (trail)[i_ * 6 + 2] = (trail)[i_ * 6 - 4];      \
            (trail)[i_ * 6 + 3] = (trail)[i_ * 6 - 3];      \
            (trail)[i_ * 6 + 4] = (trail)[i_ * 6 - 2];      \
            (trail)[i_ * 6 + 5] = (trail)[i_ * 6 - 1];      \
        }                                                   \
    }

/* Pick a new waypoint 0-7 different from the current one: with probability
 * 1/3 per try one of the outer points 4-7, otherwise one of 0-3. */
#define PICK(e, r, L)                                               \
    do                                                              \
    {                                                               \
        while (RandomNumberGenerator() % 3 == 0)                    \
        {                                                           \
            r = (RandomNumberGenerator() & 3) + 4;                  \
            if (e->ext.chaosSnake.point != r) { e->ext.chaosSnake.point = r; goto L; }            \
        }                                                           \
        r = RandomNumberGenerator() & 3;                            \
    } while (e->ext.chaosSnake.point == r);                                        \
    e->ext.chaosSnake.point = r;                                                   \
    L:;

/**
 * @brief Snake head update: move along its path, record the 120-entry position
 * history for the segments and fire shots (Chaos2SnakeHead_FireShot); break
 * apart with the core.
 */
void Chaos2SnakeHead_Update(struct EwramData_EntityData *e)
{
    struct EwramData_EntityData *core = e->ext.chaosChild.link;
    struct HitResult results[2];
    struct HitResult result;
    u8 t8[8];
    u16 t0[5][2];
    u16 t1[8][2];
    u16 t1b[16];
    u16 t2[8][3];
    u16 t3[8][3];
    u8 *trail;

    memcpy(t8, sChaos2SnakeUnusedBytes, 8);
    memcpy(t0, sChaos2SnakePath0, 0x14);
    memcpy(t1, sChaos2SnakePath1, 0x20);
    memcpy(t1b, sChaos2SnakeUnusedPath, 0x20);
    memcpy(t2, sChaos2SnakePath2, 0x30);
    memcpy(t3, sChaos2SnakePath2, 0x30);
    trail = (u8 *)e->ext.chaosSnake.trail;

    if (e->state == CHAOS2_SNAKE_STATE_ACTIVE)
    {
        if (core != NULL && core->updateFunc != NULL
            && core->enemyId == e->enemyId)
        {
            switch (e->subState)
            {
            case CHAOS2_SNAKE_HEAD_START:
                e->subState = CHAOS2_SNAKE_HEAD_NEXT_POINT;
                e->accelY.whole = 0x800;
            case CHAOS2_SNAKE_HEAD_NEXT_POINT:
                if (e->ext.chaosSnake.mode == 0)
                {
                    e->ext.chaosSnake.targetX = t0[e->ext.chaosSnake.point][0];
                    e->ext.chaosSnake.targetY = t0[e->ext.chaosSnake.point][1];
                }
                else if (e->ext.chaosSnake.mode == 1)
                {
                    e->ext.chaosSnake.targetX = t1[e->ext.chaosSnake.point][0];
                    e->ext.chaosSnake.targetY = t1[e->ext.chaosSnake.point][1];
                }
                else if (e->ext.chaosSnake.mode == 2)
                {
                    e->ext.chaosSnake.targetX = t2[e->ext.chaosSnake.point][0];
                    e->ext.chaosSnake.targetY = t2[e->ext.chaosSnake.point][1];
                }
                else if (e->ext.chaosSnake.mode == 3)
                {
                    e->ext.chaosSnake.targetX = t3[e->ext.chaosSnake.point][0];
                    e->ext.chaosSnake.targetY = t3[e->ext.chaosSnake.point][1];
                }
                e->subState++;
                e->timer = 0;
                e->ext.chaosSnake.timer = 0;
                SHIFT_TRAIL(trail);
                trail[0] = 0;
                trail[1] = 0;
                trail[2] = e->animFrame;
                trail[3] = e->spriteLayer;
                trail[4] = (u16)e->ext.chaosSnake.angle >> 8;
                trail[5] = e->ext.chaosSnake.angle;
                break;
            case CHAOS2_SNAKE_HEAD_MOVE:
            {
                s8 ox, oy;
                s32 dx, dy, dist;
                u16 diff;
                s32 r;

                dx = e->ext.chaosSnake.targetX - (s16)e->posX.part16.integer;
                dy = e->ext.chaosSnake.targetY - e->posY.part16.integer;
                dx = dx * dx;
                dy = dy * dy;
                dist = Sqrt(dx + dy);
                if (dist <= 0)
                {
                    e->posX.part16.integer = e->ext.chaosSnake.targetX;
                    e->posX.part16.fraction = 0;
                    e->posY.part16.integer = e->ext.chaosSnake.targetY;
                    e->posY.part16.fraction = 0;
                    e->accelX.whole = 0;
                }
                ox = e->posX.part16.integer;
                oy = e->posY.part16.integer;
                dx = e->ext.chaosSnake.targetX - (s16)e->posX.part16.integer;
                dy = e->ext.chaosSnake.targetY - e->posY.part16.integer;
                { s32 a_ = ArcTan2(dx, dy); diff = (u16)(a_ - e->ext.chaosSnake.angle); }
                if (dist <= 5)
                {
                    /* FAKEMATCH: the target keeps two register copies of diff
                     * (cmp in r0, add in r1). */
                    s32 c_ = diff;
                    asm("" : "+r"(c_)); /* FAKEMATCH */
                    if (c_ > 0x20)
                        e->ext.chaosSnake.turn += 0x20;
                    else
                    {
                        s32 d_ = diff;
                        asm("" : "+r"(d_)); /* FAKEMATCH */
                        e->ext.chaosSnake.turn += d_;
                    }
                }
                else
                {
                    if (e->ext.chaosSnake.turn <= 0x27F)
                        e->ext.chaosSnake.turn += 8;
                    else
                        e->ext.chaosSnake.turn = 0x280;
                }
                if ((s16)diff >= 0)
                {
                    if (diff > e->ext.chaosSnake.turn)
                        e->ext.chaosSnake.angle += e->ext.chaosSnake.turn;
                    else if (diff > e->ext.chaosSnake.turn / 2)
                        e->ext.chaosSnake.angle = diff + e->ext.chaosSnake.angle;
                }
                else
                {
                    if ((s32)diff < 0x10000 - e->ext.chaosSnake.turn)
                        e->ext.chaosSnake.angle -= e->ext.chaosSnake.turn;
                    else if ((s32)diff < 0x10000 - (e->ext.chaosSnake.turn >> 1))
                    {

                        e->ext.chaosSnake.angle = diff + e->ext.chaosSnake.angle;
                    }
                }
                if (e->ext.chaosSnake.mode == 0)
                {
                    if (e->spriteLayer > 0x11)
                        e->spriteLayer--;
                    if (e->timer > 5)
                    {
                        if (e->animFrame == 10)
                            e->animFrame = 11;
                    }
                    else if (e->animFrame == 5)
                        e->animFrame = 10;
                }
                else if (e->ext.chaosSnake.mode == 1)
                {
                    if (e->timer > 9)
                    {
                        if (e->animFrame == 10)
                            e->animFrame = 5;
                    }
                    else if (e->animFrame == 5)
                        e->animFrame = 10;
                }
                else if (e->ext.chaosSnake.mode == 2)
                {
                    if (e->timer > 9)
                    {
                        if (e->animFrame == 10)
                            e->animFrame = 5;
                    }
                    else if (e->animFrame == 5)
                        e->animFrame = 10;
                }
                else if (e->ext.chaosSnake.mode == 3)
                {
                    if (e->timer > 9 && e->animFrame == 6)
                        e->animFrame = 5;
                }
                dx = Cos(e->ext.chaosSnake.angle);
                dy = Sin(e->ext.chaosSnake.angle);
                if (e->animFrame != 11)
                    ObjAffine_Set(e->ext.chaosSnake.angle - ANGLE_180, 0x10000, 0x10000, e->flipX, e->flipY, e->affineIndex);
                else
                    ObjAffine_Set(0, 0x10000, 0x10000, e->flipX, e->flipY, e->affineIndex);
                if (dist > 0x28)
                {
                    if (e->accelX.whole <= 0x27FFF)
                        e->accelX.whole += e->accelY.whole * 2;
                }
                else if (dist > 0x20)
                {
                    if (e->accelX.whole > Q16(2))
                        e->accelX.whole -= e->accelY.whole * 3;
                }
                else if (dist > 0x18)
                {
                    if (e->accelX.whole > Q16(1.5))
                        e->accelX.whole -= e->accelY.whole * 2;
                }
                else if (dist > 0xC)
                {
                    if (e->accelX.whole > Q16(1))
                        e->accelX.whole -= e->accelY.whole * 2;
                }
                else if (dist > 4)
                {
                    if (e->accelX.whole > Q16(0.5))
                        e->accelX.whole -= e->accelY.whole * 2;
                }
                else if (e->accelX.whole > Q16(0.25))
                    e->accelX.whole -= e->accelY.whole * 2;
                else if (e->accelX.whole > 0x1000)
                    e->accelX.whole -= e->accelY.whole;
                else if (e->accelX.whole <= 0xFFF)
                    e->accelX.whole = 0x1000;
                dx = FixedMultiply(dx, e->accelX.whole);
                dy = FixedMultiply(dy, e->accelX.whole);
                e->velX.whole = dx;
                e->velY.whole = dy;
                EntityMove(e);
                e->timer++;
                e->ext.chaosSnake.timer++;
                ox = (s8)e->posX.part16.integer - (s8)ox;
                oy = (s8)e->posY.part16.integer - (s8)oy;
                SHIFT_TRAIL(trail);
                trail[0] = ox;
                trail[1] = oy;
                trail[2] = e->animFrame;
                trail[3] = e->spriteLayer;
                trail[4] = (u16)e->ext.chaosSnake.angle >> 8;
                trail[5] = e->ext.chaosSnake.angle;
                if (dist <= 2)
                {

                    if (e->ext.chaosSnake.mode == 0)
                    {
                        e->subState = CHAOS2_SNAKE_HEAD_NEXT_POINT;
                        e->ext.chaosSnake.mode = 2;
                        do
                            r = RandomNumberGenerator() & 7;
                        while (e->ext.chaosSnake.point == r);
                        e->ext.chaosSnake.point = r;
                        e->animFrame = 5;
                    }
                    else if (e->ext.chaosSnake.mode == 1)
                    {
                        e->subState = CHAOS2_SNAKE_HEAD_FIRE;
                        e->timer = 0;
                        e->stage = 0;
                    }
                    else if (e->ext.chaosSnake.mode == 2)
                    {
                        e->subState = CHAOS2_SNAKE_HEAD_NEXT_POINT;
                        e->spriteLayer = 0x19;
                        e->hit.flags |= HIT_NO_ATTACK;
                        e->hit.flags |= HIT_NO_DAMAGE;
                        e->ext.chaosSnake.mode = 3;
                        PICK(e, r, pk1);
                    }
                    else if (e->ext.chaosSnake.mode == 3)
                    {
                        e->subState = CHAOS2_SNAKE_HEAD_NEXT_POINT;
                        if (e->ext.chaosSnake.point <= 3 && (RandomNumberGenerator() & 0x7F) <= 0x20)
                        {
                            e->spriteLayer = 0x11;
                            e->hit.flags &= ~HIT_NO_ATTACK;
                            e->hit.flags &= ~HIT_NO_DAMAGE;
                            e->ext.chaosSnake.mode = 0;
                        }
                        else if ((RandomNumberGenerator() & 0x7F) <= 0x40)
                        {
                            e->spriteLayer = 0x11;
                            e->hit.flags &= ~HIT_NO_ATTACK;
                            e->hit.flags &= ~HIT_NO_DAMAGE;
                            e->ext.chaosSnake.mode = 1;
                            PICK(e, r, pk2);
                        }
                        else
                        {
                            e->spriteLayer = 0x11;
                            e->hit.flags &= ~HIT_NO_ATTACK;
                            e->hit.flags &= ~HIT_NO_DAMAGE;
                            e->ext.chaosSnake.mode = 2;
                            /* Same as PICK, written with gotos: the outer
                             * retry must jump straight to the inner test so
                             * that cross-jumping keeps the outer compare. */
                            {
                                s32 m_ = 3;

                                goto t3;
                            b3:
                                r = (RandomNumberGenerator() & m_) + 4;
                                if (e->ext.chaosSnake.point != r)
                                    goto pk3;
                            t3:
                                if (RandomNumberGenerator() % 3 == 0)
                                    goto b3;
                                r = RandomNumberGenerator() & m_;
                                if (e->ext.chaosSnake.point == r)
                                    goto t3;
                            }
                        pk3:
                            e->ext.chaosSnake.point = r;
                        }
                    }
                    e->ext.chaosSnake.turn = 0;
                }
                else if (e->ext.chaosSnake.timer > 0x12B)
                {

                    e->subState = CHAOS2_SNAKE_HEAD_NEXT_POINT;
                    do
                        r = RandomNumberGenerator() & 3;
                    while (e->ext.chaosSnake.point == r);
                    e->ext.chaosSnake.point = r;
                }
                if (core->state == CHAOS2_STATE_DEFEAT)
                {
                    e->state = CHAOS2_SNAKE_STATE_DESTROYED;
                    e->subState = 0;
                    e->velX.whole = 0;
                    e->velY.whole = 0;
                    e->accelX.whole = 0;
                    e->accelY.whole = Q16(0.125);
                    e->timer = 0x28;
                }
                break;
            }
            case CHAOS2_SNAKE_HEAD_FIRE:
                switch (e->stage)
                {
                case 0:
                    Anim_Start(e, (struct AnimScript *)((u8 *)&sChaos2SparkAnimScript + 0x14), 2, 0);
                    e->stage++;
                    PlaySong(0x77);
                case 1:
                    if (e->animStep == 9 && e->animTimer == 0)
                    {
                        Chaos2SnakeHead_FireShot(e, e->ext.chaosSnake.angle);
                        PlaySong(0x147);
                    }
                    if (e->animDone)
                    {
                        e->ext.chaosSnake.mode = 2;
                        e->subState = CHAOS2_SNAKE_HEAD_NEXT_POINT;
                        e->stage = 0;
                        e->ext.chaosSnake.point = (RandomNumberGenerator() % 4) + 4;
                    }
                    break;
                }
                Anim_Update(e);
                SHIFT_TRAIL(trail);
                trail[0] = 0;
                trail[1] = 0;
                trail[2] = 5;
                trail[3] = e->spriteLayer;
                trail[4] = (u16)e->ext.chaosSnake.angle >> 8;
                trail[5] = e->ext.chaosSnake.angle;
                break;
            }
            Hit_CheckWithPlayer(&result, e);
        }
        else
        {
            e->state = CHAOS2_SNAKE_STATE_DESTROYED;
            e->subState = 0;
            e->hp = 0;
            e->palette = e->basePalette;
            e->timer = 0x28;
            e->hitFlashTimer = 0;
            e->accelX.whole = 0;
            e->accelY.whole = Q16(0.125);
        }
    }
    else if (e->state == CHAOS2_SNAKE_STATE_DESTROYED)
    {
        if ((e->timer & 3) == 0)
            Effect_SpawnRandom(e->posX.whole, e->posY.whole - 0x60000, 0x100000, 0xC0000, e->spriteLayer - 1);
        EntityAccelerateAndMove(e, 0x70000);
        e->hidden = Entity_GetVisibilityPattern(e->timer);
        if ((s8)--e->timer <= 0)
        {
            if (e->ext.chaosSnake.trail != 0)
                Heap_Free((void *)e->ext.chaosSnake.trail);
            ObjAffine_Free(e->affineIndex);
            EntityDelete(e);
        }
    }
}

/* Chaos second form: body segment update (62B8). */
/* The head's position history (trail): 120 entries of 6 bytes
 * (dx, dy, animation, priority, angle high, angle low). */
#define TRAIL_DX 0
#define TRAIL_DY 1
#define TRAIL_ANIM 2
#define TRAIL_PRIORITY 3
#define TRAIL_ANGLE_HI 4
#define TRAIL_ANGLE_LO 5

#define TRAIL(t, e, f) ((t)[e->ext.chaosSnake.index * 48 + 48 + (f)])

/* Segment index of the body: follow the head's trail 8 entries per
 * segment, compensating camera movement; the last segment (7) also takes
 * the rotation. When the head breaks (CHAOS2_SNAKE_STATE_DESTROYED) fall and blink out. */
void Chaos2SnakeSegment_Update(struct EwramData_EntityData *seg)
{
    struct HitResult result;
    struct EwramData_EntityData *head = seg->ext.chaosChild.link;
    struct BgLayerState *bg = &gEwramData->bgInfo[1];

    if (seg->state == 0)
    {
        u8 *trail;

        if (head != NULL && head->updateFunc != NULL
            && head->enemyId == seg->enemyId)
        {
        trail = (u8 *)head->ext.chaosSnake.trail;
        seg->hidden = head->hidden;
        seg->palette = head->palette;
        seg->timer++;
        seg->velX.part16.integer = (s8)TRAIL(trail, seg, TRAIL_DX)
            + ((u8)seg->ext.chaosSnake.cameraX - bg->xPos.part16.integer);
        seg->velY.part16.integer = (s8)TRAIL(trail, seg, TRAIL_DY)
            + (seg->ext.chaosSnake.cameraY - bg->yPos.part16.integer);
        seg->posX.part16.integer += seg->velX.part16.integer;
        seg->posY.part16.integer += seg->velY.part16.integer;
        if ((seg->spriteLayer = TRAIL(trail, seg, TRAIL_PRIORITY) + 1) != 0x12)
        {
            seg->hit.flags |= HIT_NO_ATTACK;
            seg->hit.flags |= HIT_NO_DAMAGE;
        }
        else
        {
            seg->hit.flags &= ~HIT_NO_ATTACK;
            seg->hit.flags &= ~HIT_NO_DAMAGE;
        }
        seg->ext.chaosSnake.cameraX = bg->xPos.part16.integer;
        seg->ext.chaosSnake.cameraY = bg->yPos.part16.integer;
        if (seg->ext.chaosSnake.index != 7)
        {
            s8 dx = (s8)TRAIL(trail, seg, TRAIL_DX);

            if (dx > 0)
                seg->flipX = 1;
            else if (dx < 0)
                seg->flipX = 0;
        }
        if (seg->ext.chaosSnake.index == 7)
        {
            ObjAffine_Set((((s8)TRAIL(trail, seg, TRAIL_ANGLE_HI) << 8) & 0xFF00) | TRAIL(trail, seg, TRAIL_ANGLE_LO),
                         0xC000, 0xC000, seg->flipX, seg->flipY, seg->affineIndex);
            {
                s8 anim = TRAIL(trail, seg, TRAIL_ANIM);

                if (anim == 5)
                    seg->animFrame = 5;
                else if (anim == 6)
                    seg->animFrame = 10;
                else if (anim == 10)
                    seg->animFrame = 6;
                else if (anim == 11)
                    seg->animFrame = 6;
            }
        }
        else
        {
            s8 anim = TRAIL(trail, seg, TRAIL_ANIM);

            if (anim == 5)
                seg->animFrame = 14;
            else if (anim == 11)
                seg->animFrame = 15;
        }
        if ((seg->timer & 7) == 0)
            Hit_CheckWithPlayer(&result, seg);
        if (head->state == CHAOS2_SNAKE_STATE_DESTROYED)
        {
            seg->state = 1;
            seg->subState = 0;
            seg->accelX.whole = 0;
            seg->accelY.whole = Q16(0.125);
            seg->timer = RandomNumberGenerator() % 4 + 60;
        }
        }
        else
            EntityDelete(seg);
        return;
    }
    if (seg->subState == 0)
    {
        seg->subState++;
        seg->scrollWithBg = 1;
    }
    EntityAccelerateAndMove(seg, 0x70000);
    seg->hidden = Entity_GetVisibilityPattern(seg->timer);
    if ((s8)--seg->timer <= 0)
    {
        seg->deleteRequested = 1;
        if (seg->ext.chaosSnake.index == 7)
            ObjAffine_Free(seg->affineIndex);
    }
}

/**
 * @brief A657C | Activate box slot 8 with Chaos2SnakeSegment_DamagePlayerOnContact and set both boxes to
 * the bytes of 0x0808FCFC (x -4, y -4, w 8, h 8 - not a ROM address);
 * clear HIT_NO_ATTACK, set HIT_NO_DAMAGE.
 */
void Chaos2SnakeSegment_EnableHitBoxes(struct EwramData_EntityData *entity)
{
    u32 box = HITBOX(-4, -4, 8, 8);

    Hit_Enable(entity, 8, Chaos2SnakeSegment_DamagePlayerOnContact, 0);
    HitBox_SetBody(entity, &box);
    HitBox_SetAttack(entity, &box);
    entity->hit.flags &= ~HIT_NO_ATTACK;
    entity->hit.flags |= HIT_NO_DAMAGE;
}

/* Chaos second form: create a moving child from angle and shared graphics. */
struct ChaosChildGfx { s32 tiles; s32 unused; s32 palette; };

/**
 * @brief Fire a shot from the snake head at angle (minus 0x1300) that bounces
 * inside the screen (Chaos2SnakeShot_Update).
 */
void Chaos2SnakeHead_FireShot(struct EwramData_EntityData *parent, s32 angle)
{
    /* Packed box: x=-4, y=-4, width=8, height=8. */
    u32 collision = 0x0808FCFC;
    struct EwramData_EntityData *child = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, Chaos2SnakeShot_Update);
    struct ChaosChildGfx *gfx = (struct ChaosChildGfx *)parent->ext.chaosChild.link->ext.chaos.data.ptr;
    angle -= 0x1300;
    if (child != NULL)
    {
        s32 x, y, tiles;
        x = Cos(angle);
        x = FixedMultiply(x, 0x1C0000);
        y = Sin(angle);
        y = FixedMultiply(y, 0x1C0000);
        child->posX.whole = parent->posX.whole + x;
        child->posY.whole = parent->posY.whole + y;
        x = Cos(angle);
        x = FixedMultiply(x, 0x30000);
        y = Sin(angle);
        y = FixedMultiply(y, 0x30000);
        child->velX.whole = x;
        child->velY.whole = y;
        child->spriteLayer = parent->spriteLayer + 1;
        tiles = gfx->tiles;
        child->basePalette = gfx->palette;
        child->palette = (u8)gfx->palette;
        Sprite_Attach(child, sChaos2SpriteSheet, tiles, child->basePalette);
        Anim_StartIndexed(child, 7, 2, 1);
        Anim_Update(child);
        child->animFrame = 0x1E;
        child->animMode = 2;
        child->enemyId = parent->enemyId;
        child->ext.chaosChild.link = parent;
        child->scrollWithBg = 1;
        child->attack = 0x82;
        Hit_Enable(child, 8, Chaos2SnakeShot_DamagePlayerOnContact, 0);
        HitBox_SetAttack(child, &collision);
        child->hit.flags |= HIT_NO_DAMAGE;
        child->hit.flags &= ~HIT_NO_ATTACK;
        child->drawFunc = Sprite_DrawEntity;
    }
}

/* Chaos effect updates and creation. */
struct ChaosEffectGfx { s32 tiles; s32 palette; };

/* Move, bounce within the screen during the first 100 frames, and expire. */
void Chaos2SnakeShot_Update(struct EwramData_EntityData *entity)
{
    struct HitResult result;
    struct EwramData_EntityData *owner = entity->ext.chaosChild.link->ext.chaosChild.link;
    EntityMove(entity);
    Hit_CheckWithPlayer(&result, entity);
    if (entity->timer < 100)
    {
        if (entity->posX.whole < 0x80000 || entity->posX.whole > 0xE80000)
            entity->velX.whole = -entity->velX.whole;
        if (entity->posY.whole < 0x80000 || entity->posY.whole > 0x980000)
            entity->velY.whole = -entity->velY.whole;
    }
    if (EntityIsOutsideScreen(entity, 1) || entity->timer++ > 0xEF)
    {
        EntityDelete(entity);
    }
    else if (owner != NULL && owner->updateFunc != NULL && owner->enemyId == entity->enemyId && owner->state != CHAOS2_STATE_DEFEAT)
    {
        Anim_Update(entity);
    }
    else
    {
        EntityDelete(entity);
    }
}

/* Create an affine effect with initial transform parameters and a 60-frame
 * timer. */
void Chaos2_CreateAffineEffect(struct EwramData_EntityData *parent)
{
    struct EwramData_EntityData *effect = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, Chaos2AffineEffect_Update);
    struct ChaosEffectGfx *gfx = (struct ChaosEffectGfx *)parent->ext.chaos.data.ptr;
    if (effect != NULL)
    {
        s32 tiles;
        u16 matrix;
        effect->posX.part16.integer = parent->posX.part16.integer;
        effect->posY.part16.integer = parent->posY.part16.integer;
        effect->spriteLayer = parent->spriteLayer + 1;
        tiles = gfx->tiles;
        effect->basePalette = gfx->palette;
        Sprite_Attach(effect, sChaos2SpriteSheet, tiles, effect->basePalette);
        effect->animFrame = 0x24;
        matrix = ObjAffine_Alloc(1);
        if ((s16)matrix < 0)
        {
            EntityDelete(effect);
        }
        else
        {
            effect->affineIndex = matrix;
            effect->affine = 1;
            ObjAffine_Set(0, 0x10000, 0x10000, effect->flipX, effect->flipY, effect->affineIndex);
            effect->enemyId = parent->enemyId;
            effect->ext.chaosChild.link = parent;
            effect->scrollWithBg = 0;
            effect->velY.whole = 0xB000;
            effect->ext.chaos2Effect.timer = 0x20;
            effect->timer = 0x3C;
            effect->drawFunc = Sprite_DrawEntity;
        }
    }
}

/* The velocity slots hold affine angle, scale, and angular step here.
 * The parent's lifetime and identity guard the allocated affine matrix. */
void Chaos2AffineEffect_Update(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData *parent = entity->ext.chaosChild.link;
    if (parent != NULL && parent->updateFunc != NULL && parent->enemyId == entity->enemyId)
    {
        if (entity->state == 0)
        {
            if (entity->stage == 0)
            {
                if (--entity->timer < 2)
                    entity->stage++;
            }
            else if (entity->stage == 1)
            {
                entity->velY.whole += 0x100;
                if (entity->velY.whole > 0xFFFF)
                {
                    entity->velY.whole = Q16(1);
                    entity->stage++;
                }
            }
            else
            {
                entity->velY.whole -= 0x100;
                if (entity->velY.whole <= 0xB000)
                {
                    entity->velY.whole = 0xB000;
                    entity->stage = 0;
                    entity->timer = (RandomNumberGenerator() % 0x80) + 100;
                }
            }
            entity->velX.whole += 0x80;
            if (entity->ext.chaos2Effect.timer != 0)
                entity->ext.chaos2Effect.timer--;
            else
            {
                entity->ext.chaos2Effect.timer = (RandomNumberGenerator() % 0x40) + 0x10;
                Chaos2_SpawnEffect(entity, (RandomNumberGenerator() & 7) + 9);
            }
            if (parent->state == CHAOS2_STATE_DEFEAT)
            {
                entity->state = 1;
                entity->accelX.whole = 0x180;
                entity->subState = 0;
                entity->ext.chaos2Effect.timer = 1;
                entity->timer = 16;
            }
        }
        else if (entity->state == 1)
        {
            if (entity->stage == 0)
            {
                if (--entity->timer < 2)
                {
                    entity->stage++;
                    PlaySong(0x14A);
                }
            }
            else if (entity->stage == 1)
            {
                entity->velY.whole += 0x400;
                if (entity->velY.whole > 0xFFFF)
                {
                    entity->velY.whole = Q16(1);
                    entity->stage++;
                }
            }
            else
            {
                entity->velY.whole -= 0x400;
                if (entity->velY.whole <= 0xB000)
                {
                    entity->velY.whole = 0xB000;
                    entity->stage = 0;
                    entity->timer = 16;
                }
            }
            entity->velX.whole += entity->accelX.whole;
            if (entity->accelX.whole < 0x300)
                entity->accelX.whole += 2;
            else
                entity->state = 2;
            if (entity->ext.chaos2Effect.timer != 0)
                entity->ext.chaos2Effect.timer--;
            else
            {
                entity->ext.chaos2Effect.timer = RandomNumberGenerator() % 0x10;
                Chaos2_SpawnEffect(entity, (RandomNumberGenerator() & 7) + 9);
            }
        }
        else if (entity->state == 2)
        {
            if (entity->stage == 0)
            {
                if (--entity->timer < 2)
                {
                    entity->stage++;
                    PlaySong(0x14A);
                }
            }
            else if (entity->stage == 1)
            {
                entity->velY.whole += 0x200;
                if (entity->velY.whole > 0xFFFF)
                {
                    entity->velY.whole = Q16(1);
                    entity->stage++;
                }
            }
            else
            {
                entity->velY.whole -= 0x200;
                if (entity->velY.whole <= 0xB000)
                {
                    entity->velY.whole = 0xB000;
                    entity->stage = 0;
                    entity->timer = 16;
                    if (entity->accelX.whole <= 0x40)
                        entity->state = 3;
                }
            }
            entity->velX.whole += entity->accelX.whole;
            if (entity->accelX.whole > 0x40)
                entity->accelX.whole -= 4;
            if (entity->ext.chaos2Effect.timer != 0)
                entity->ext.chaos2Effect.timer--;
            else
            {
                entity->ext.chaos2Effect.timer = (RandomNumberGenerator() % 0x20) + 0x20;
                Chaos2_SpawnEffect(entity, (RandomNumberGenerator() & 7) + 9);
            }
        }
        else if (entity->state == 3)
        {
            entity->velY.whole -= 0x200;
            if (entity->velY.whole <= Q16(0.5))
            {
                entity->velY.whole = Q16(0.5);
                parent->ext.chaos2.defeatReady = 1;
                entity->hidden = 1;
            }
            entity->velX.whole += entity->accelX.whole;
        }
        ObjAffine_Set(entity->velX.whole, entity->velY.whole, entity->velY.whole, entity->flipX, entity->flipY, entity->affineIndex);
    }
    else
    {
        ObjAffine_Free(entity->affineIndex);
        EntityDelete(entity);
    }
}

/* Copy graphics from the parent's owner and attach an animated effect. */
void Chaos2_SpawnEffect(struct EwramData_EntityData *parent, s32 frame)
{
    struct EwramData_EntityData *effect = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, Chaos2Effect_Update);
    struct ChaosEffectGfx *gfx = (struct ChaosEffectGfx *)parent->ext.chaosChild.link->ext.chaos.data.ptr;
    if (effect != NULL)
    {
        s32 tiles;
        effect->posX.part16.integer = parent->posX.part16.integer;
        effect->posY.part16.integer = parent->posY.part16.integer;
        effect->spriteLayer = parent->spriteLayer;
        tiles = gfx->tiles;
        effect->basePalette = gfx->palette;
        Sprite_Attach(effect, sChaos2SpriteSheet, tiles, effect->basePalette);
        Anim_StartIndexed(effect, (u16)frame, 2, 0);
        Anim_Update(effect);
        effect->enemyId = parent->enemyId;
        effect->ext.chaosChild.link = parent;
        effect->scrollWithBg = 0;
        effect->drawFunc = Sprite_DrawEntity;
    }
}

/* Attach an animated effect one layer above the parent. */
void Chaos2_SpawnEffectAbove(struct EwramData_EntityData *parent, s32 frame)
{
    struct EwramData_EntityData *effect = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, Chaos2Effect_Update);
    struct ChaosEffectGfx *gfx = (struct ChaosEffectGfx *)parent->ext.chaos.data.ptr;
    if (effect != NULL)
    {
        s32 tiles;
        effect->posX.part16.integer = parent->posX.part16.integer;
        effect->posY.part16.integer = parent->posY.part16.integer;
        effect->spriteLayer = parent->spriteLayer + 1;
        tiles = gfx->tiles;
        effect->basePalette = gfx->palette;
        Sprite_Attach(effect, sChaos2SpriteSheet, tiles, effect->basePalette);
        Anim_StartIndexed(effect, (u16)frame, 2, 0);
        Anim_Update(effect);
        effect->enemyId = parent->enemyId;
        effect->ext.chaosChild.link = parent;
        effect->scrollWithBg = 0;
        effect->drawFunc = Sprite_DrawEntity;
    }
}

/* Create a spinning projectile; delete it if no affine matrix is free. */
void Chaos2_SpawnSpinningDebris(struct EwramData_EntityData *parent, s32 angle, s32 speed)
{
    struct EwramData_EntityData *effect = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, Chaos2SpinningDebris_Update);
    struct ChaosEffectGfx *gfx = (struct ChaosEffectGfx *)parent->ext.chaos.data.ptr;
    if (effect != NULL)
    {
        s32 tiles;
        u16 matrix;
        effect->posX.part16.integer = parent->posX.part16.integer;
        effect->posY.part16.integer = parent->posY.part16.integer;
        effect->spriteLayer = parent->spriteLayer;
        tiles = gfx->tiles;
        effect->basePalette = gfx->palette;
        Sprite_Attach(effect, sChaos2SpriteSheet, tiles, effect->basePalette);
        effect->animFrame = 0x4A;
        matrix = ObjAffine_Alloc(1);
        if ((s16)matrix < 0)
        {
            EntityDelete(effect);
        }
        else
        {
            effect->affineIndex = matrix;
            effect->affine = 1;
            ObjAffine_Set(0, 0x10000, 0x10000, effect->flipX, effect->flipY, effect->affineIndex);
            effect->enemyId = parent->enemyId;
            effect->ext.chaosChild.link = parent;
            effect->scrollWithBg = 0;
            effect->accelX.whole = (RandomNumberGenerator() & 0x3FF) - 0x200;
            EntitySetVelocityFromAngle(effect, angle, speed);
            effect->drawFunc = Sprite_DrawEntity;
        }
    }
}

/* Chaos2SpinningDebris_Update, Chaos2_SpawnShard, EnemyChaos2Update. */

/* Graphics of the parent (its ext.chaos.data points at it) used by its shards. */
struct ShardGfx {
    s32 gfx;
    s32 palette;
};

/**
 * @brief A6D88 | Update of a spinning projectile: angle += accelX,
 * move, rotate with its affine matrix affineIndex; once off screen release
 * the matrix (ObjAffine_Free) and delete.
 */
void Chaos2SpinningDebris_Update(struct EwramData_EntityData *entity)
{
    entity->ext.chaosDebris.angle += entity->accelX.whole;
    entity->posX.whole += entity->velX.whole;
    entity->posY.whole += entity->velY.whole;
    ObjAffine_Set((u16)entity->ext.chaosDebris.angle, 0x10000, 0x10000, entity->flipX, entity->flipY,
                 entity->affineIndex);
    if (EntityIsOutsideScreen(entity, 2))
    {
        ObjAffine_Free(entity->affineIndex);
        EntityDelete(entity);
    }
}

/**
 * @brief A6DEC | Spawn a shard of parent (slots 0x49..0xCF, update
 * Chaos2Shard_Update) at its position and layer with the parent's graphics
 * (data), a random frame 0x4B..0x4D, random spin accelX and flips,
 * moving at angle/speed; link = parent.
 */
void Chaos2_SpawnShard(struct EwramData_EntityData *parent, s32 angle, s32 speed)
{
    struct EwramData_EntityData *shard = EntityCreateInRange(ENTITY_SLOT_EFFECT_FIRST, ENTITY_SLOT_EFFECT_LAST, Chaos2Shard_Update);
    struct ShardGfx *gfx = (struct ShardGfx *)parent->ext.chaos.data.ptr;

    if (shard != NULL)
    {
        shard->posX.part16.integer = parent->posX.part16.integer;
        shard->posY.part16.integer = parent->posY.part16.integer;
        shard->spriteLayer = parent->spriteLayer;
        {
            s32 tiles = gfx->gfx;

            shard->basePalette = gfx->palette;
            Sprite_Attach(shard, sChaos2SpriteSheet, tiles, shard->basePalette);
        }
        shard->animFrame = RandomNumberGenerator() % 3 + 0x4B;
        shard->enemyId = parent->enemyId;
        shard->ext.chaosChild.link = parent;
        shard->scrollWithBg = 0;
        shard->accelX.whole = (RandomNumberGenerator() & 0x3FF) - 0x200;
        shard->flipX = RandomNumberGenerator() % 2;
        shard->flipY = RandomNumberGenerator() % 2;
        EntitySetVelocityFromAngle(shard, angle, speed);
        shard->drawFunc = Sprite_DrawEntity;
    }
}

/**
 * @brief A6ED4 | Chaos (second form) update: outside state CHAOS2_STATE_DEFEAT react to the
 * player in range (Entity_IsInRect -> Player_TrackEntity) and
 * Enemy_UpdateHitFlash; then CHAOS2_STATE_INTRO .. _DEFEAT (Chaos2_UpdateIntro /
 * Chaos2_UpdateAttack / Chaos2_UpdateIdle / Chaos2_UpdateDefeat), animation and
 * Enemy_CheckHitPlayer.
 */
void EnemyChaos2Update(struct EwramData_EntityData *entity)
{
    struct HitResult results[3];

    if (entity->state != CHAOS2_STATE_DEFEAT)
    {
        if (Entity_IsInRect(entity, -0x10, 0, 0x110, 0xB0))
            Player_TrackEntity(entity);
        if (entity->state != CHAOS2_STATE_DEFEAT)
            Enemy_UpdateHitFlash(entity);
    }
    switch (entity->state)
    {
        case CHAOS2_STATE_INTRO:
            Chaos2_UpdateIntro(entity);
            break;
        case CHAOS2_STATE_ATTACK:
            Chaos2_UpdateAttack(entity);
            break;
        case CHAOS2_STATE_IDLE:
            Chaos2_UpdateIdle(entity);
            break;
        case CHAOS2_STATE_DEFEAT:
            Chaos2_UpdateDefeat(entity);
            break;
    }
    Anim_Update(entity);
    Enemy_CheckHitPlayer(entity);
}

/**
 * @brief A6F58 | Start a palette sequence of the second form: reset the step,
 * frame time and done flag in its data block and store the sequence.
 */
void Chaos_StartPaletteSequence(struct EwramData_EntityData *entity, u8 *sequence)
{
    struct Chaos2Data *data = (struct Chaos2Data *)entity->ext.chaos.data.value;

    data->paletteStep = 0;
    data->paletteFrameTime = 0;
    data->paletteSequenceDone = 0;
    data->paletteSequence = sequence;
}

/**
 * @brief A6F68 | Player_ApplyContactDamage with (attack, 0, 0, 0) at the entity
 * position.
 */
void Chaos2Part_DamagePlayerOnContact(struct EwramData_EntityData *entity)
{
    Entity_DamagePlayerOnContact(entity, 0, 0, 0);
}

/**
 * @brief A6F94 | Same as Chaos2Part_DamagePlayerOnContact.
 */
void Chaos2Shot_DamagePlayerOnContact(struct EwramData_EntityData *entity)
{
    Entity_DamagePlayerOnContact(entity, 0, 0, 0);
}

/**
 * @brief A6FC0 | Switch to CHAOS2_PART_STATE_CONTACT with a 60 frame timer, set hidden
 * and play sound 0x67.
 */
void Chaos2SummonedPart_OnContact(struct EwramData_EntityData *entity)
{
    entity->state = CHAOS2_PART_STATE_CONTACT;
    entity->subState = 0;
    entity->timer = 0x3C;
    entity->hidden = 1;
    PlaySong(0x67);
}

/**
 * @brief A6FE4 | Follow enemyTarget at the offset 0x4F8/0x4FC, which itself
 * moves with velocity and acceleration; delete when the timer ends.
 */
void Chaos2Spark_Update(struct EwramData_EntityData *entity)
{
    struct EwramData_EntityData **target = &gEwramData->playerState.enemyTarget;

    entity->posX.whole = (*target)->posX.whole + entity->ext.chaosShot.offsetX;
    entity->posY.whole = (*target)->posY.whole + entity->ext.chaosShot.offsetY;
    entity->velX.whole += entity->accelX.whole;
    entity->velY.whole += entity->accelY.whole;
    entity->ext.chaosShot.offsetX += entity->velX.whole;
    entity->ext.chaosShot.offsetY += entity->velY.whole;
    Anim_Update(entity);
    if ((s8)--entity->timer <= 0)
        EntityDelete(entity);
}

/**
 * @brief A7044 | Same as Chaos2Part_DamagePlayerOnContact.
 */
void Chaos2SnakeHead_DamagePlayerOnContact(struct EwramData_EntityData *entity)
{
    Entity_DamagePlayerOnContact(entity, 0, 0, 0);
}

/**
 * @brief A7070 | Same as Chaos2Part_DamagePlayerOnContact.
 */
void Chaos2SnakeSegment_DamagePlayerOnContact(struct EwramData_EntityData *entity)
{
    Entity_DamagePlayerOnContact(entity, 0, 0, 0);
}

/**
 * @brief A709C | Player_ApplyContactDamage with (attack, 0x10, 0, 1) at the
 * entity position.
 */
void Chaos2SnakeShot_DamagePlayerOnContact(struct EwramData_EntityData *entity)
{
    struct PlayerContactDamage contactDamage;

    contactDamage.attack = entity->attack;
    contactDamage.attributes = 0x10;
    contactDamage.unused = 0;
    contactDamage.reaction = 1;
    contactDamage.sourceX = entity->posX.whole;
    contactDamage.sourceY = entity->posY.whole;
    Player_ApplyContactDamage(&contactDamage);
}

/**
 * @brief A70CC | Delete the entity when animDone is set, else animate it.
 */
void Chaos2Effect_Update(struct EwramData_EntityData *entity)
{
    if (entity->animDone)
        EntityDelete(entity);
    else
        Anim_Update(entity);
}

/**
 * @brief A70F0 | Move by the velocity; once outside the screen (margin set 2)
 * release the affine slot in affineIndex and delete the entity.
 */
void Chaos2Shard_Update(struct EwramData_EntityData *entity)
{
    entity->posX.whole += entity->velX.whole;
    entity->posY.whole += entity->velY.whole;
    if (EntityIsOutsideScreen(entity, 2))
    {
        ObjAffine_Free(entity->affineIndex);
        EntityDelete(entity);
    }
}

/* Chaos second form: load graphics, palettes and animation data. */

u8 EnemyChaos2Create(struct EwramData_EntityData *entity)
{
    struct ChaosData *data = (struct ChaosData *)entity->ext.chaos.data.ptr;
    s32 graphics = ObjGfx_LoadResource(sChaos2Gfx, 0);
    if (graphics < 0)
        return 0;
    {
        entity->basePalette = ObjPalette_FindOrLoadVariant(sChaosPalette, 0);
        data->graphics = graphics;
        data->palette = ObjPalette_FindOrLoadVariant(sChaosPalette, 2);
        data->palette2 = ObjPalette_FindOrLoadVariant(sChaosPalette, 3);
        Chaos_StartPaletteSequence(entity, sChaos2PaletteSequence0);
        Sprite_Attach(entity, sChaos2SpriteSheet, graphics, entity->basePalette);
        entity->drawFunc = Sprite_DrawEntity;
        return 1;
    }
}

void Chaos2_UpdateIdle(struct EwramData_EntityData *entity)
{
}
