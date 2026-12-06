/*
 * sSomaRedSoulInfo: generated from the ROM (struct fields that are zero are
 * left out).
 */
#include "types.h"
#include "red_soul_skills_shared.h"

void SkillWingedSkeletonUse(struct EwramData_EntityData *entity);
void SkillBatUse(struct EwramData_EntityData *entity);
void Skill_Skeleton_ZombieSoldier_RockArmor_WaiterSkeleton_GiantSkeleton_BomberArmor_Use(struct EwramData_EntityData *entity);
void SkillMermanUse(struct EwramData_EntityData *entity);
void SkillAxeArmorUse(struct EwramData_EntityData *entity);
void SkillSkullArcherUse(struct EwramData_EntityData *entity);
void SkillKillerFishUse(struct EwramData_EntityData *entity);
void SkillBlueCrowUse(struct EwramData_EntityData *entity);
void SkillGhostUse(struct EwramData_EntityData *entity);
void SkillSirenUse(struct EwramData_EntityData *entity);
void SkillTinyDevilUse(struct EwramData_EntityData *entity);
void SkillDurgaUse(struct EwramData_EntityData *entity);
void SkillStudentWitchUse(struct EwramData_EntityData *entity);
void SkillArachneUse(struct EwramData_EntityData *entity);
void SkillFleamanUse(struct EwramData_EntityData *entity);
void Skill_EvilButcher_Ripper_Use(struct EwramData_EntityData *entity);
void SkillAltairUse(struct EwramData_EntityData *entity);
void SkillCockatriceUse(struct EwramData_EntityData *entity);
void SkillWerewolfUse(struct EwramData_EntityData *entity);
void SkillHarpyUse(struct EwramData_EntityData *entity);
void SkillUneUse(struct EwramData_EntityData *entity);
void SkillNeedlesUse(struct EwramData_EntityData *entity);
void SkillManEaterUse(struct EwramData_EntityData *entity);
void SkillUkobackUse(struct EwramData_EntityData *entity);
void SkillFishHeadUse(struct EwramData_EntityData *entity);
void SkillDiscArmorUse(struct EwramData_EntityData *entity);
void SkillNightmareUse(struct EwramData_EntityData *entity);
void SkillSlimeUse(struct EwramData_EntityData *entity);
void SkillDryadUse(struct EwramData_EntityData *entity);
void Skill_Werejaguar_Weretiger_Use(struct EwramData_EntityData *entity);
void SkillBiphronUse(struct EwramData_EntityData *entity);
void SkillMandragoraUse(struct EwramData_EntityData *entity);
void SkillBeamSkeletonUse(struct EwramData_EntityData *entity);
void SkillSkullMillioneUse(struct EwramData_EntityData *entity);
void SkillGladiatorUse(struct EwramData_EntityData *entity);
void SkillDemonLordUse(struct EwramData_EntityData *entity);
void SkillFlameDemonUse(struct EwramData_EntityData *entity);
void SkillLightningDollUse(struct EwramData_EntityData *entity);
void SkillValkyrieUse(struct EwramData_EntityData *entity);
void SkillRedMinotaurUse(struct EwramData_EntityData *entity);
void SkillLegionUse(struct EwramData_EntityData *entity);
void SkillBaloreUse(struct EwramData_EntityData *entity);
void SkillKillerDollUse(struct EwramData_EntityData *entity);
void SkillNemesisUse(struct EwramData_EntityData *entity);
void SkillKillerMantleUse(struct EwramData_EntityData *entity);
void SkillKyomaDemonUse(struct EwramData_EntityData *entity);
void SkillChronomageUse(struct EwramData_EntityData *entity);

const struct RedSoulInfo sSomaRedSoulInfo[] = {
    [0] = {
    },
    [1] = {
        .updateFunc = SkillWingedSkeletonUse,
        .mpCost = 12,
        .activeEntityLimit = 6,
        .baseAttack = 45,
        .attackAttributes = 0x1,
    },
    [2] = {
        .updateFunc = SkillBatUse,
        .mpCost = 5,
        .activeEntityLimit = 3,
        .baseAttack = 60,
    },
    [3] = {
        .updateFunc = Skill_Skeleton_ZombieSoldier_RockArmor_WaiterSkeleton_GiantSkeleton_BomberArmor_Use,
        .mpCost = 8,
        .activeEntityLimit = 3,
        .baseAttack = 75,
        .param = 3,
    },
    [4] = {
        .updateFunc = SkillMermanUse,
        .mpCost = 14,
        .activeEntityLimit = 1,
        .baseAttack = 65,
        .attackAttributes = 0x4,
    },
    [5] = {
        .updateFunc = SkillAxeArmorUse,
        .mpCost = 22,
        .activeEntityLimit = 3,
        .baseAttack = 60,
        .attackAttributes = 0x1,
        .param = 6,
    },
    [6] = {
        .updateFunc = SkillSkullArcherUse,
        .mpCost = 8,
        .activeEntityLimit = 4,
        .baseAttack = 80,
        .attackAttributes = 0x1,
    },
    [7] = {
        .updateFunc = SkillKillerFishUse,
        .mpCost = 16,
        .activeEntityLimit = 3,
        .baseAttack = 180,
        .attackAttributes = 0x1,
    },
    [8] = {
        .updateFunc = SkillBlueCrowUse,
        .mpCost = 10,
        .activeEntityLimit = 3,
        .baseAttack = 65,
    },
    [9] = {
        .updateFunc = Skill_Skeleton_ZombieSoldier_RockArmor_WaiterSkeleton_GiantSkeleton_BomberArmor_Use,
        .mpCost = 14,
        .activeEntityLimit = 3,
        .baseAttack = 100,
        .attackAttributes = 0x2,
        .param = 5,
    },
    [10] = {
        .updateFunc = SkillGhostUse,
        .mpCost = 16,
        .activeEntityLimit = 2,
        .baseAttack = 65,
        .attackAttributes = 0x20,
    },
    [11] = {
        .updateFunc = SkillSirenUse,
        .mpCost = 10,
        .activeEntityLimit = 8,
        .baseAttack = 60,
        .attackAttributes = 0x80,
    },
    [12] = {
        .updateFunc = SkillTinyDevilUse,
        .mpCost = 18,
        .activeEntityLimit = 1,
        .baseAttack = 70,
        .attackAttributes = 0x1,
    },
    [13] = {
        .updateFunc = SkillDurgaUse,
        .mpCost = 20,
        .activeEntityLimit = 3,
        .baseAttack = 90,
        .attackAttributes = 0x1,
    },
    [14] = {
        .updateFunc = Skill_Skeleton_ZombieSoldier_RockArmor_WaiterSkeleton_GiantSkeleton_BomberArmor_Use,
        .mpCost = 22,
        .activeEntityLimit = 2,
        .baseAttack = 120,
    },
    [15] = {
        .updateFunc = SkillStudentWitchUse,
        .mpCost = 20,
        .activeEntityLimit = 5,
        .baseAttack = 65,
    },
    [16] = {
        .updateFunc = SkillArachneUse,
        .mpCost = 15,
        .activeEntityLimit = 2,
        .baseAttack = 87,
        .param = 6,
    },
    [17] = {
        .updateFunc = SkillFleamanUse,
        .mpCost = 15,
        .activeEntityLimit = 3,
        .baseAttack = 75,
    },
    [18] = {
        .updateFunc = Skill_EvilButcher_Ripper_Use,
        .mpCost = 5,
        .activeEntityLimit = 5,
        .baseAttack = 55,
        .attackAttributes = 0x1,
    },
    [19] = {
        .updateFunc = Skill_Skeleton_ZombieSoldier_RockArmor_WaiterSkeleton_GiantSkeleton_BomberArmor_Use,
        .mpCost = 30,
        .activeEntityLimit = 1,
        .baseAttack = 60,
        .param = 1,
    },
    [20] = {
        .updateFunc = SkillAltairUse,
        .mpCost = 22,
        .activeEntityLimit = 3,
        .baseAttack = 95,
    },
    [21] = {
        .updateFunc = SkillArachneUse,
        .mpCost = 20,
        .activeEntityLimit = 5,
        .baseAttack = 110,
        .param = 7,
    },
    [22] = {
        .updateFunc = SkillCockatriceUse,
        .mpCost = 24,
        .activeEntityLimit = 1,
        .baseAttack = 134,
        .attackAttributes = 0x100,
    },
    [23] = {
        .updateFunc = SkillWerewolfUse,
        .mpCost = 28,
        .activeEntityLimit = 3,
        .baseAttack = 70,
        .attackAttributes = 0x2,
    },
    [24] = {
        .updateFunc = SkillHarpyUse,
        .mpCost = 25,
        .activeEntityLimit = 1,
        .baseAttack = 100,
        .attackAttributes = 0x1,
        .param = 2,
    },
    [25] = {
        .updateFunc = SkillUneUse,
        .mpCost = 20,
        .activeEntityLimit = 5,
        .baseAttack = 85,
    },
    [26] = {
        .updateFunc = SkillNeedlesUse,
        .mpCost = 15,
        .activeEntityLimit = 5,
        .baseAttack = 90,
        .attackAttributes = 0x1,
    },
    [27] = {
        .updateFunc = SkillManEaterUse,
        .mpCost = 22,
        .activeEntityLimit = 5,
        .baseAttack = 108,
        .attackAttributes = 0x4,
    },
    [28] = {
        .updateFunc = SkillUkobackUse,
        .mpCost = 12,
        .activeEntityLimit = 5,
        .baseAttack = 130,
        .attackAttributes = 0x2,
    },
    [29] = {
        .updateFunc = SkillFishHeadUse,
        .mpCost = 18,
        .activeEntityLimit = 3,
        .baseAttack = 115,
        .attackAttributes = 0x2,
    },
    [30] = {
        .updateFunc = SkillDiscArmorUse,
        .mpCost = 34,
        .activeEntityLimit = 1,
        .baseAttack = 150,
        .attackAttributes = 0x1,
    },
    [31] = {
        .updateFunc = SkillNightmareUse,
        .mpCost = 30,
        .activeEntityLimit = 2,
        .baseAttack = 228,
        .attackAttributes = 0x2,
    },
    [32] = {
        .updateFunc = SkillSlimeUse,
        .mpCost = 20,
        .activeEntityLimit = 2,
        .baseAttack = 140,
    },
    [33] = {
        .updateFunc = SkillDryadUse,
        .mpCost = 33,
        .activeEntityLimit = 1,
        .baseAttack = 59,
    },
    [34] = {
        .updateFunc = Skill_EvilButcher_Ripper_Use,
        .mpCost = 35,
        .activeEntityLimit = 3,
        .baseAttack = 65,
        .attackAttributes = 0x1,
        .param = 1,
    },
    [35] = {
        .updateFunc = Skill_Werejaguar_Weretiger_Use,
        .castAnimKind = 2,
        .mpCost = 40,
        .activeEntityLimit = 1,
        .baseAttack = 260,
        .param = 1,
    },
    [36] = {
        .updateFunc = Skill_Werejaguar_Weretiger_Use,
        .castAnimKind = 1,
        .mpCost = 40,
        .activeEntityLimit = 1,
        .baseAttack = 280,
    },
    [37] = {
        .updateFunc = SkillBiphronUse,
        .mpCost = 35,
        .activeEntityLimit = 1,
        .baseAttack = 85,
        .attackAttributes = 0x2,
    },
    [38] = {
        .updateFunc = SkillMandragoraUse,
        .mpCost = 110,
        .activeEntityLimit = 1,
        .baseAttack = 400,
        .attackAttributes = 0x2,
    },
    [39] = {
        .updateFunc = SkillBeamSkeletonUse,
        .mpCost = 28,
        .activeEntityLimit = 2,
        .baseAttack = 180,
        .attackAttributes = 0x2,
    },
    [40] = {
        .updateFunc = SkillSkullMillioneUse,
        .mpCost = 25,
        .activeEntityLimit = 1,
        .baseAttack = 180,
        .attackAttributes = 0x41,
    },
    [41] = {
        .updateFunc = Skill_Skeleton_ZombieSoldier_RockArmor_WaiterSkeleton_GiantSkeleton_BomberArmor_Use,
        .mpCost = 19,
        .activeEntityLimit = 1,
        .baseAttack = 163,
        .param = 4,
    },
    [42] = {
        .updateFunc = SkillGladiatorUse,
        .mpCost = 30,
        .activeEntityLimit = 2,
        .baseAttack = 182,
        .attackAttributes = 0x1,
    },
    [43] = {
        .updateFunc = SkillDemonLordUse,
        .mpCost = 38,
        .activeEntityLimit = 2,
        .baseAttack = 200,
        .attackAttributes = 0x2,
    },
    [44] = {
        .updateFunc = SkillFlameDemonUse,
        .mpCost = 44,
        .activeEntityLimit = 1,
        .baseAttack = 124,
        .attackAttributes = 0x2,
    },
    [45] = {
        .updateFunc = SkillLightningDollUse,
        .mpCost = 46,
        .activeEntityLimit = 1,
        .baseAttack = 196,
        .attackAttributes = 0x8,
    },
    [46] = {
        .updateFunc = SkillValkyrieUse,
        .mpCost = 50,
        .activeEntityLimit = 1,
        .baseAttack = 300,
        .attackAttributes = 0x20,
    },
    [47] = {
        .updateFunc = Skill_Skeleton_ZombieSoldier_RockArmor_WaiterSkeleton_GiantSkeleton_BomberArmor_Use,
        .mpCost = 80,
        .activeEntityLimit = 2,
        .baseAttack = 420,
        .attackAttributes = 0x2,
        .param = 2,
    },
    [48] = {
        .updateFunc = SkillRedMinotaurUse,
        .mpCost = 150,
        .activeEntityLimit = 1,
        .baseAttack = 760,
        .attackAttributes = 0x1,
    },
    [49] = {
        .updateFunc = SkillLegionUse,
        .mpCost = 66,
        .activeEntityLimit = 1,
        .baseAttack = 320,
        .attackAttributes = 0x10,
    },
    [50] = {
        .updateFunc = SkillBaloreUse,
        .castAnimKind = 3,
        .mpCost = 120,
        .activeEntityLimit = 1,
        .baseAttack = 660,
    },
    [51] = {
        .updateFunc = SkillKillerDollUse,
        .mpCost = 20,
        .activeEntityLimit = 1,
    },
    [52] = {
        .updateFunc = SkillNemesisUse,
        .mpCost = 65,
        .activeEntityLimit = 1,
    },
    [53] = {
        .updateFunc = SkillKillerMantleUse,
        .mpCost = 19,
        .activeEntityLimit = 1,
        .baseAttack = 199,
        .attackAttributes = 0x800,
    },
    [54] = {
        .updateFunc = SkillKyomaDemonUse,
        .mpCost = 80,
        .activeEntityLimit = 1,
        .baseAttack = 1,
    },
    [55] = {
        .updateFunc = SkillChronomageUse,
        .mpCost = 96,
        .activeEntityLimit = 1,
        .param = 300,
    },
};
