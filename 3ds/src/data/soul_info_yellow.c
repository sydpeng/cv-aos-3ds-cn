/*
 * sYellowSoulInfo: generated from the ROM (struct fields that are zero are
 * left out).
 */
#include "types.h"
#include "data/data_0E0B68.h"

void Skill_Undine_Skula_ZombieOfficer_IronGolem_DeadWarrior_PeepingEye_Succubus_FleshGolem_Tsuchinoko_Erinys_Mimic_ArcDemon_Use(struct EwramData_EntityData *entity);
void SkillGiantWormUse(struct EwramData_EntityData *entity);
void SkillWoodenGolemUse(struct EwramData_EntityData *entity);
void SkillZombieUse(struct EwramData_EntityData *entity);
void SkillLubicantUse(struct EwramData_EntityData *entity);
void SkillHeadhunterUse(struct EwramData_EntityData *entity);
void SkillBasiliskUse(struct EwramData_EntityData *entity);
void Skill_PoisonWorm_Ectoplasm_Gargoyle_Use(struct EwramData_EntityData *entity);
void Skill_SkeletonKnight_Minotaur_Golem_Triton_WhiteDragon_Quezlcoatl_Gorgon_DeadCrusader_RedCrow_Lilith_Bael_Stolas_GhostDancer_Gremlin_Use(struct EwramData_EntityData *entity);
void YellowSoul_DoubleAttackOrDefense(struct EwramData_EntityData *entity);

const struct YellowSoulInfo sYellowSoulInfo[] = {
    [0] = {
    },
    [1] = {
        .updateFunc = Skill_Undine_Skula_ZombieOfficer_IronGolem_DeadWarrior_PeepingEye_Succubus_FleshGolem_Tsuchinoko_Erinys_Mimic_ArcDemon_Use,
        .effectValue = 0x4000,
    },
    [2] = {
        .updateFunc = Skill_Undine_Skula_ZombieOfficer_IronGolem_DeadWarrior_PeepingEye_Succubus_FleshGolem_Tsuchinoko_Erinys_Mimic_ArcDemon_Use,
        .effectValue = 0x8000,
    },
    [3] = {
        .updateFunc = Skill_Undine_Skula_ZombieOfficer_IronGolem_DeadWarrior_PeepingEye_Succubus_FleshGolem_Tsuchinoko_Erinys_Mimic_ArcDemon_Use,
        .effectValue = 0x400000,
    },
    [4] = {
        .updateFunc = Skill_Undine_Skula_ZombieOfficer_IronGolem_DeadWarrior_PeepingEye_Succubus_FleshGolem_Tsuchinoko_Erinys_Mimic_ArcDemon_Use,
        .effectValue = 0x20000,
    },
    [5] = {
        .updateFunc = Skill_Undine_Skula_ZombieOfficer_IronGolem_DeadWarrior_PeepingEye_Succubus_FleshGolem_Tsuchinoko_Erinys_Mimic_ArcDemon_Use,
        .effectValue = 0x800000,
    },
    [6] = {
        .updateFunc = Skill_Undine_Skula_ZombieOfficer_IronGolem_DeadWarrior_PeepingEye_Succubus_FleshGolem_Tsuchinoko_Erinys_Mimic_ArcDemon_Use,
        .effectValue = 0x1000000,
    },
    [7] = {
        .updateFunc = Skill_Undine_Skula_ZombieOfficer_IronGolem_DeadWarrior_PeepingEye_Succubus_FleshGolem_Tsuchinoko_Erinys_Mimic_ArcDemon_Use,
        .effectValue = 0x10000,
    },
    [8] = {
        .updateFunc = Skill_Undine_Skula_ZombieOfficer_IronGolem_DeadWarrior_PeepingEye_Succubus_FleshGolem_Tsuchinoko_Erinys_Mimic_ArcDemon_Use,
        .effectValue = 0x100000,
    },
    [9] = {
        .updateFunc = Skill_Undine_Skula_ZombieOfficer_IronGolem_DeadWarrior_PeepingEye_Succubus_FleshGolem_Tsuchinoko_Erinys_Mimic_ArcDemon_Use,
        .effectValue = 0x200000,
    },
    [10] = {
        .updateFunc = SkillGiantWormUse,
    },
    [11] = {
        .updateFunc = SkillWoodenGolemUse,
    },
    [12] = {
        .updateFunc = SkillZombieUse,
        .allowUnforcedRestart = 1,
    },
    [13] = {
        .updateFunc = SkillLubicantUse,
        .allowUnforcedRestart = 1,
    },
    [14] = {
        .updateFunc = SkillHeadhunterUse,
        .allowUnforcedRestart = 1,
    },
    [15] = {
        .updateFunc = SkillBasiliskUse,
        .allowUnforcedRestart = 1,
    },
    [16] = {
        .updateFunc = Skill_Undine_Skula_ZombieOfficer_IronGolem_DeadWarrior_PeepingEye_Succubus_FleshGolem_Tsuchinoko_Erinys_Mimic_ArcDemon_Use,
        .effectValue = 0x2000000,
    },
    [17] = {
        .updateFunc = Skill_Undine_Skula_ZombieOfficer_IronGolem_DeadWarrior_PeepingEye_Succubus_FleshGolem_Tsuchinoko_Erinys_Mimic_ArcDemon_Use,
        .effectValue = 0x40000,
    },
    [18] = {
        .updateFunc = Skill_Undine_Skula_ZombieOfficer_IronGolem_DeadWarrior_PeepingEye_Succubus_FleshGolem_Tsuchinoko_Erinys_Mimic_ArcDemon_Use,
        .effectValue = 0x80000,
    },
    [19] = {
        .updateFunc = Skill_PoisonWorm_Ectoplasm_Gargoyle_Use,
        .effectValue = 0x40,
    },
    [20] = {
        .updateFunc = Skill_PoisonWorm_Ectoplasm_Gargoyle_Use,
        .effectValue = 0x80,
    },
    [21] = {
        .updateFunc = Skill_PoisonWorm_Ectoplasm_Gargoyle_Use,
        .effectValue = 0x100,
    },
    [22] = {
        .updateFunc = Skill_SkeletonKnight_Minotaur_Golem_Triton_WhiteDragon_Quezlcoatl_Gorgon_DeadCrusader_RedCrow_Lilith_Bael_Stolas_GhostDancer_Gremlin_Use,
        .allowUnforcedRestart = 1,
        .effectValue = 0x4,
    },
    [23] = {
        .updateFunc = Skill_SkeletonKnight_Minotaur_Golem_Triton_WhiteDragon_Quezlcoatl_Gorgon_DeadCrusader_RedCrow_Lilith_Bael_Stolas_GhostDancer_Gremlin_Use,
        .allowUnforcedRestart = 1,
        .effectValue = 0x8,
    },
    [24] = {
        .updateFunc = Skill_SkeletonKnight_Minotaur_Golem_Triton_WhiteDragon_Quezlcoatl_Gorgon_DeadCrusader_RedCrow_Lilith_Bael_Stolas_GhostDancer_Gremlin_Use,
        .allowUnforcedRestart = 1,
        .effectValue = 0xC,
    },
    [25] = {
        .updateFunc = Skill_SkeletonKnight_Minotaur_Golem_Triton_WhiteDragon_Quezlcoatl_Gorgon_DeadCrusader_RedCrow_Lilith_Bael_Stolas_GhostDancer_Gremlin_Use,
        .allowUnforcedRestart = 1,
        .effectValue = 0x10,
    },
    [26] = {
        .updateFunc = Skill_SkeletonKnight_Minotaur_Golem_Triton_WhiteDragon_Quezlcoatl_Gorgon_DeadCrusader_RedCrow_Lilith_Bael_Stolas_GhostDancer_Gremlin_Use,
        .allowUnforcedRestart = 1,
        .effectParam = 0x1,
        .effectValue = 0x4,
    },
    [27] = {
        .updateFunc = Skill_SkeletonKnight_Minotaur_Golem_Triton_WhiteDragon_Quezlcoatl_Gorgon_DeadCrusader_RedCrow_Lilith_Bael_Stolas_GhostDancer_Gremlin_Use,
        .allowUnforcedRestart = 1,
        .effectParam = 0x1,
        .effectValue = 0x8,
    },
    [28] = {
        .updateFunc = Skill_SkeletonKnight_Minotaur_Golem_Triton_WhiteDragon_Quezlcoatl_Gorgon_DeadCrusader_RedCrow_Lilith_Bael_Stolas_GhostDancer_Gremlin_Use,
        .allowUnforcedRestart = 1,
        .effectParam = 0x1,
        .effectValue = 0xC,
    },
    [29] = {
        .updateFunc = Skill_SkeletonKnight_Minotaur_Golem_Triton_WhiteDragon_Quezlcoatl_Gorgon_DeadCrusader_RedCrow_Lilith_Bael_Stolas_GhostDancer_Gremlin_Use,
        .allowUnforcedRestart = 1,
        .effectParam = 0x1,
        .effectValue = 0x10,
    },
    [30] = {
        .updateFunc = Skill_SkeletonKnight_Minotaur_Golem_Triton_WhiteDragon_Quezlcoatl_Gorgon_DeadCrusader_RedCrow_Lilith_Bael_Stolas_GhostDancer_Gremlin_Use,
        .allowUnforcedRestart = 1,
        .effectParam = 0x2,
        .effectValue = 0x4,
    },
    [31] = {
        .updateFunc = Skill_SkeletonKnight_Minotaur_Golem_Triton_WhiteDragon_Quezlcoatl_Gorgon_DeadCrusader_RedCrow_Lilith_Bael_Stolas_GhostDancer_Gremlin_Use,
        .allowUnforcedRestart = 1,
        .effectParam = 0x2,
        .effectValue = 0x8,
    },
    [32] = {
        .updateFunc = Skill_SkeletonKnight_Minotaur_Golem_Triton_WhiteDragon_Quezlcoatl_Gorgon_DeadCrusader_RedCrow_Lilith_Bael_Stolas_GhostDancer_Gremlin_Use,
        .allowUnforcedRestart = 1,
        .effectParam = 0x2,
        .effectValue = 0xC,
    },
    [33] = {
        .updateFunc = Skill_SkeletonKnight_Minotaur_Golem_Triton_WhiteDragon_Quezlcoatl_Gorgon_DeadCrusader_RedCrow_Lilith_Bael_Stolas_GhostDancer_Gremlin_Use,
        .allowUnforcedRestart = 1,
        .effectParam = 0x2,
        .effectValue = 0x10,
    },
    [34] = {
        .updateFunc = Skill_SkeletonKnight_Minotaur_Golem_Triton_WhiteDragon_Quezlcoatl_Gorgon_DeadCrusader_RedCrow_Lilith_Bael_Stolas_GhostDancer_Gremlin_Use,
        .allowUnforcedRestart = 1,
        .effectParam = 0x3,
        .effectValue = 0x4,
    },
    [35] = {
        .updateFunc = Skill_SkeletonKnight_Minotaur_Golem_Triton_WhiteDragon_Quezlcoatl_Gorgon_DeadCrusader_RedCrow_Lilith_Bael_Stolas_GhostDancer_Gremlin_Use,
        .allowUnforcedRestart = 1,
        .effectParam = 0x3,
        .effectValue = 0x8,
    },
    [36] = {
        .updateFunc = YellowSoul_DoubleAttackOrDefense,
    },
    [37] = {
        .updateFunc = YellowSoul_DoubleAttackOrDefense,
        .effectValue = 0x1,
    },
};
