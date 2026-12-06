/*
 * sBlueSoulInfo: generated from the ROM (struct fields that are zero are left
 * out).
 */
#include "types.h"
#include "data/data_0E0B68.h"

void SkillFlyingArmorUse(struct EwramData_EntityData *entity);
void SkillGiantBatUse(struct EwramData_EntityData *entity);
void SkillBlackPantherUse(struct EwramData_EntityData *entity);
void SkillBuerUse(struct EwramData_EntityData *entity);
void Skill_Witch_GiantGhost_Use(struct EwramData_EntityData *entity);
void SkillFinalGuardUse(struct EwramData_EntityData *entity);
void SkillGreatArmorUse(struct EwramData_EntityData *entity);
void SkillCatoblepasUse(struct EwramData_EntityData *entity);
void SkillBonePillarUse(struct EwramData_EntityData *entity);
void SkillCagnazzoUse(struct EwramData_EntityData *entity);
void SkillBigGolemUse(struct EwramData_EntityData *entity);
void SkillShadowKnightUse(struct EwramData_EntityData *entity);
void SkillCreakingSkullUse(struct EwramData_EntityData *entity);
void SkillMedusaHeadUse(struct EwramData_EntityData *entity);
void SkillPersephoneUse(struct EwramData_EntityData *entity);
void SkillAluraUneUse(struct EwramData_EntityData *entity);
void Skill_Devil_Manticore_Curly_Use(struct EwramData_EntityData *entity);
void SkillSkyFishUse(struct EwramData_EntityData *entity);
void SkillImpUse(struct EwramData_EntityData *entity);
void SkillAlastorUse(struct EwramData_EntityData *entity);
void SkillDeathUse(struct EwramData_EntityData *entity);

const struct BlueSoulInfo sBlueSoulInfo[] = {
    [0] = {
    },
    [1] = {
        .updateFunc = SkillFlyingArmorUse,
        .mpPerSecond = 5,
        .activationFlags = 0x1,
        .effectValue = 0x100,
    },
    [2] = {
        .updateFunc = SkillGiantBatUse,
        .mpPerSecond = 30,
        .activationFlags = 0x2,
    },
    [3] = {
        .updateFunc = SkillBlackPantherUse,
        .mpPerSecond = 2,
        .activationFlags = 0x1,
        .effectValue = 0x400,
    },
    [4] = {
        .updateFunc = SkillBuerUse,
        .mpPerSecond = 5,
        .activationFlags = 0x2,
    },
    [5] = {
        .updateFunc = Skill_Witch_GiantGhost_Use,
        .mpPerSecond = 3,
        .activationFlags = 0x2,
    },
    [6] = {
        .updateFunc = Skill_Witch_GiantGhost_Use,
        .mpPerSecond = 5,
        .activationFlags = 0x2,
        .effectValue = 0x1,
    },
    [7] = {
        .updateFunc = SkillFinalGuardUse,
        .mpPerSecond = 60,
        .activationFlags = 0x1,
    },
    [8] = {
        .updateFunc = SkillGreatArmorUse,
        .mpPerSecond = 60,
        .activationFlags = 0x1,
    },
    [9] = {
        .updateFunc = SkillCatoblepasUse,
        .mpPerSecond = 15,
        .activationFlags = 0x1,
    },
    [10] = {
        .updateFunc = SkillBonePillarUse,
        .mpPerSecond = 30,
        .activationFlags = 0x1,
    },
    [11] = {
        .updateFunc = SkillCagnazzoUse,
        .mpPerSecond = 5,
        .activationFlags = 0x2,
    },
    [12] = {
        .updateFunc = SkillBigGolemUse,
        .mpPerSecond = 5,
        .activationFlags = 0x2,
    },
    [13] = {
        .updateFunc = SkillShadowKnightUse,
        .mpPerSecond = 5,
        .activationFlags = 0x2,
    },
    [14] = {
        .updateFunc = SkillCreakingSkullUse,
        .mpPerSecond = 5,
        .activationFlags = 0x2,
    },
    [15] = {
        .updateFunc = SkillMedusaHeadUse,
        .mpPerSecond = 10,
        .activationFlags = 0x1,
    },
    [16] = {
        .updateFunc = SkillPersephoneUse,
        .mpPerSecond = 15,
        .activationFlags = 0x1,
    },
    [17] = {
        .updateFunc = SkillAluraUneUse,
        .mpPerSecond = 60,
        .activationFlags = 0x1,
    },
    [18] = {
        .updateFunc = Skill_Devil_Manticore_Curly_Use,
        .mpPerSecond = 30,
        .activationFlags = 0x1,
    },
    [19] = {
        .updateFunc = Skill_Devil_Manticore_Curly_Use,
        .mpPerSecond = 30,
        .activationFlags = 0x1,
        .effectValue = 0x1,
    },
    [20] = {
        .updateFunc = Skill_Devil_Manticore_Curly_Use,
        .mpPerSecond = 30,
        .activationFlags = 0x1,
        .effectValue = 0x2,
    },
    [21] = {
        .updateFunc = SkillSkyFishUse,
        .mpPerSecond = 60,
        .activationFlags = 0x1,
    },
    [22] = {
        .updateFunc = SkillImpUse,
        .mpPerSecond = 3,
        .activationFlags = 0x2,
    },
    [23] = {
        .updateFunc = SkillAlastorUse,
        .mpPerSecond = 3,
        .activationFlags = 0x2,
    },
    [24] = {
        .updateFunc = SkillDeathUse,
        .mpPerSecond = 10,
        .activationFlags = 0x2,
    },
};
